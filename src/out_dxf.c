/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2018-2026 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * out_dxf.c: write as Ascii DXF
 * written by Reini Urban
 */

/* Works mostly.
   TODO:
* MIF encodings 2,3,4,6
* down-conversions from unsupported entities on older DXF versions.
  Since r13:
  Entities: LWPOLYLINE, HATCH, SPLINE, LEADER, DIMENSION, MTEXT, IMAGE,
  BLOCK_RECORD. Add CLASSES for those.
*/

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
// #include <math.h>

#define IS_DXF
#include "common.h"
#include "bits.h"
#include "codepages.h"
#include "dwg.h"
#include "decode.h"
#include "classes.h"
#include "dynapi.h"
#include "encode.h"
#include "acds.h"
#include "out_dxf.h"
#include "geom.h"

#define DWG_LOGLEVEL loglevel
#include "logging.h"

/* the current version per spec block */
static unsigned int cur_ver = 0;
/* the type of the object being written, for dxf_write_chunked */
static enum DWG_OBJECT_TYPE cur_type;
static char buf[255];
static BITCODE_BL rcount1, rcount2;
/* the entities skipped, which a pre-R13 DXF does not have */
static unsigned preR13_skipped;
/* The sorted handles of the objects not written to this DXF, as the line
   entities and XRECORDs of a multi-line attribute, see dxf_upgrade_MLATT. */
static BITCODE_RLL *dxf_skip;
static unsigned dxf_num_skip;
static int
dxf_skip_cmp (const void *a, const void *b)
{
  const BITCODE_RLL x = *(const BITCODE_RLL *)a;
  const BITCODE_RLL y = *(const BITCODE_RLL *)b;
  return x < y ? -1 : x > y ? 1 : 0;
}
bool
dxf_skipped (const BITCODE_RLL absref)
{
  return dxf_num_skip && absref
         && bsearch (&absref, dxf_skip, dxf_num_skip, sizeof (BITCODE_RLL),
                     dxf_skip_cmp);
}
/* A pre-R13 DXF of a r13+ drawing: only with the groups of that time */
#define DXF_PRE_R13_FROM_LATER                                                \
  (dat->version < R_13b1 && dat->from_version >= R_13b1)

// imported
#ifndef _DWG_API_H_
Dwg_Object *dwg_obj_generic_to_object (const void *restrict obj,
                                       int *restrict error);
#endif

// private
static int dxf_common_entity_handle_data (Bit_Chain *restrict dat,
                                          const Dwg_Object *restrict obj);
static int dwg_dxf_object (Bit_Chain *restrict dat,
                           const Dwg_Object *restrict obj, int *restrict);
static int dxf_3dsolid (Bit_Chain *restrict dat,
                        const Dwg_Object *restrict obj,
                        Dwg_Entity_3DSOLID *restrict _obj);
static int acsh_dxf_acis (Bit_Chain *restrict dat,
                          const Dwg_Object *restrict obj,
                          const Dwg_Object_ACSH_SWEEP_CLASS *restrict _o,
                          const int path);
static void acsh_acis_copy (Dwg_Entity_3DSOLID *restrict tmp,
                            const Dwg_Object_ACSH_SWEEP_CLASS *restrict _o,
                            const int path);
static void acsh_acis_free_tmp (Dwg_Entity_3DSOLID *restrict tmp);
static void dxf_fixup_string (Bit_Chain *restrict dat,
                              const char *restrict str, const int opts,
                              const int dxf);
static bool dxf_needs_cquote (const char *restrict str);
static void dxf_fixup_T (Bit_Chain *restrict dat, const BITCODE_T restrict s,
                         const int dxf);
static void dxf_fixup_TV (Bit_Chain *restrict dat, const char *restrict str,
                          const BITCODE_RS codepage, const int dxf);
static void dxf_fixup_TU (Bit_Chain *restrict dat,
                          const BITCODE_TU restrict wstr, const int dxf);
static bool dxf_T_begins (const BITCODE_T restrict s, const char c);
static void dxf_CMC (Bit_Chain *restrict dat, Dwg_Color *restrict color,
                     const int dxf, const int opt);

/*--------------------------------------------------------------------------------
 * MACROS
 */

#define ACTION dxf

#define FMT_H "%" PRIX64
#define FIELD(nam, type) VALUE (_obj->nam, type, 0)
#define FIELDG(nam, type, dxf) VALUE (_obj->nam, type, dxf)
#define FIELD_CAST(nam, type, cast, dxf) FIELDG (nam, cast, dxf)
#define FIELD_TRACE(nam, type)
#define SUB_FIELD(o, nam, type, dxf) FIELDG (o.nam, type, dxf)
#define SUB_FIELD_CAST(o, nam, type, cast, dxf) FIELDG (o.nam, cast, dxf)

/* A Dwg_String of any encoding. It is converted to the encoding of the DXF:
   UTF-8 since r2007, else the dat->codepage. */
#define VALUE_T(value, dxf)                                                   \
  {                                                                           \
    dxf_fixup_T (dat, value, dxf);                                            \
  }
#define VALUE_TV(value, dxf) VALUE_T (value, dxf)
#define VALUE_TU(value, dxf) VALUE_T (value, dxf)
#define VALUE_T0(value, dxf)                                                  \
  if (!bit_empty_T (value))                                                   \
  VALUE_T (value, dxf)
#define VALUE_TV0(value, dxf) VALUE_T0 (value, dxf)
/* The codepage of raw single-byte text, which is not a Dwg_String (EED,
   xdata, TF): from r2007+ it is UTF-8, else in the codepage of the drawing. */
#define DXF_TEXT_CODEPAGE                                                     \
  (dat->from_version < R_2007 ? dat->codepage : (BITCODE_RS)CP_UTF8)
// a raw C string in the codepage of the drawing
#define VALUE_TEXT(str, dxf)                                                  \
  {                                                                           \
    dxf_fixup_TV (dat, str, DXF_TEXT_CODEPAGE, dxf);                          \
  }
// a raw UTF-8 C string
#define VALUE_TEXT_U8(str, dxf)                                               \
  {                                                                           \
    dxf_fixup_TV (dat, str, CP_UTF8, dxf);                                    \
  }
// a raw wide string
#define VALUE_TEXT_TU(wstr, dxf)                                              \
  {                                                                           \
    dxf_fixup_TU (dat, wstr, dxf);                                            \
  }
#define VALUE_TVc(cvalue, dxf)                                                \
  {                                                                           \
    dxf_fixup_string (dat, (char *)cvalue "", 1, dxf);                        \
  }
#define VALUE_TFF(str, dxf)                                                   \
  {                                                                           \
    dxf_fixup_string (dat, str, 0, dxf);                                      \
  }
/* NULL payload -> empty chunk, not `size` zeros (GHSA-fxmw-mp89-7g88) */
#define VALUE_BINARY(value, size, dxf)                                        \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        if (!(value) || !(size))                                              \
          {                                                                   \
            GROUP (dxf);                                                      \
            fprintf (dat->fh, "\r\n");                                        \
          }                                                                   \
        else                                                                  \
          {                                                                   \
            for (size_t j = 0; j < (size_t)(size); j++)                       \
              {                                                               \
                if ((j % 127) == 0)                                           \
                  {                                                           \
                    if (j)                                                    \
                      fprintf (dat->fh, "\r\n");                              \
                    GROUP (dxf);                                              \
                  }                                                           \
                fprintf (dat->fh, "%02X", ((unsigned char *)value)[j]);       \
              }                                                               \
            fprintf (dat->fh, "\r\n");                                        \
          }                                                                   \
      }                                                                       \
  }
#define FIELD_BINARY(name, size, dxf)                                         \
  if (dxf)                                                                    \
    VALUE_BINARY (_obj->name, size, dxf)
// R2007+ TABLE cell string values: UTF-16LE bytes, written as DXF 1
#define TABLE_VALUE_SIZE_DXF 0
#define FIELD_TABLE_STRING(nam, size, dxf)                                    \
  if (dxf)                                                                    \
    {                                                                         \
      const BITCODE_BL _tn = (size) / 2;                                      \
      const unsigned char *_tb = (const unsigned char *)_obj->nam;            \
      BITCODE_RS *_tu = (BITCODE_RS *)calloc (_tn + 1, sizeof (BITCODE_RS));  \
      if (_tu)                                                                \
        {                                                                     \
          char *_u8;                                                          \
          for (BITCODE_BL _ti = 0; _tb && _ti < _tn; _ti++)                   \
            _tu[_ti] = (BITCODE_RS)(_tb[2 * _ti] | (_tb[2 * _ti + 1] << 8));  \
          _u8 = bit_TU_to_utf8 ((BITCODE_TU)_tu);                             \
          dxf_fixup_string (dat, _u8, 1, 1);                                  \
          free (_u8);                                                         \
          free (_tu);                                                         \
        }                                                                     \
    }

#define FIELD_VALUE(nam) _obj->nam
#define ANYCODE -1
// the hex code
// clang-format off
#define VALUE_HANDLE(ref, nam, handle_code, dxf)                              \
  if (dxf)                                                                    \
    {                                                                         \
      BITCODE_HV _absref = ref ? ((BITCODE_H)ref)->absolute_ref : 0UL;        \
      /* Some DWGs (e.g. td/2010/ES2_S.dwg) contain broken SORTENTSTABLE      \
         references. Emitting those as DXF handles with value 0 (notably      \
         group codes 331 and 5) produces invalid DXF which then yields        \
         an invalid r2000 DWG on DXF->DWG conversion (invalid handle          \
         0.0.0) and is rejected by ODA. Skip such invalid handle values       \
         instead of exporting explicit zeros.                                 \
       */                                                                     \
      if (!_absref && (dxf == 331 || dxf == 5))                               \
        ;                                                                     \
      else                                                                    \
        fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxf, _absref);              \
    }
// the name in the table, referenced by the handle
// names on: 6 7 8. which else? there are more styles: plot, ...
// rather skip unknown handles
#define FIELD_HANDLE(nam, handle_code, dxf)                                   \
  if (dxf != 0)                                                               \
    { /* For some objects (notably SORTENTSTABLE) a NULL/zero handle          \
         is invalid in DXF. Do not emit explicit 0 for those codes.           \
       */                                                                     \
      if (dxf == 331                                                          \
          && (!_obj->nam || !_obj->nam->obj || !_obj->nam->absolute_ref))     \
        ;                                                                     \
      /* sort_ents (code 5) are sort-order handles, not object references.    \
         They may not resolve to objects, so only check absolute_ref. */      \
      else if (dxf == 5                                                       \
          && (!_obj->nam || !_obj->nam->absolute_ref))                        \
        ;                                                                     \
      else if (!_obj->nam)                                                    \
        fprintf (dat->fh, "%3i\r\n0\r\n", dxf);                               \
      else if (dxf == 6)                                                      \
        FIELD_HANDLE_NAME (nam, dxf, LTYPE)                                   \
      else if (dxf == 2)                                                      \
        FIELD_HANDLE_NAME (nam, dxf, BLOCK_HEADER)                            \
      else if (dxf == 3)                                                      \
        FIELD_HANDLE_NAME (nam, dxf, DIMSTYLE)                                \
      else if (dxf == 7)                                                      \
        FIELD_HANDLE_NAME (nam, dxf, STYLE)                                   \
      else if (dxf == 8)                                                      \
        FIELD_HANDLE_NAME (nam, dxf, LAYER)                                   \
      else if (dat->version >= R_13b1)                                        \
        fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxf,                        \
                 /* sort handles (code 5) use absolute_ref directly */         \
                 (dxf == 5 || _obj->nam->obj)                                  \
                   ? _obj->nam->absolute_ref : 0UL);                           \
    }
// clang-format on
#define SUB_FIELD_HANDLE(o, nam, handle_code, dxf)                            \
  if (dxf != 0)                                                               \
    {                                                                         \
      if (!_obj->o.nam)                                                       \
        fprintf (dat->fh, "%3i\r\n0\r\n", dxf);                               \
      else if (dxf == 6)                                                      \
        SUB_FIELD_HANDLE_NAME (o, nam, dxf, LTYPE)                            \
      else if (dxf == 3)                                                      \
        SUB_FIELD_HANDLE_NAME (o, nam, dxf, DIMSTYLE)                         \
      else if (dxf == 7)                                                      \
        SUB_FIELD_HANDLE_NAME (o, nam, dxf, STYLE)                            \
      else if (dxf == 8)                                                      \
        SUB_FIELD_HANDLE_NAME (o, nam, dxf, LAYER)                            \
      else if (dat->version >= R_13b1)                                        \
        fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxf,                        \
                 _obj->o.nam->obj ? _obj->o.nam->absolute_ref : 0UL);         \
    }
#define FIELD_HANDLE0(nam, handle_code, dxf)                                  \
  if (_obj->nam && _obj->nam->absolute_ref)                                   \
    {                                                                         \
      FIELD_HANDLE (nam, handle_code, dxf);                                   \
    }
#define SUB_FIELD_HANDLE0(o, nam, handle_code, dxf)                           \
  if (_obj->o.nam && _obj->o.nam->absolute_ref)                               \
    {                                                                         \
      SUB_FIELD_HANDLE (o, nam, handle_code, dxf);                            \
    }
#define HEADER_9(nam)                                                         \
  {                                                                           \
    GROUP (9);                                                                \
    fprintf (dat->fh, "$%s\r\n", #nam);                                       \
  }
#define VALUE_H(value, dxf)                                                   \
  if (dxf)                                                                    \
  fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxf, value)
#define HEADER_H(nam, dxf)                                                    \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_HANDLE (dwg->header_vars.nam, nam, 0, dxf);                         \
  }
#define HEADER_H0(nam, dxf)                                                   \
  if (dwg->header_vars.nam && dwg->header_vars.nam->absolute_ref)             \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_H (dwg->header_vars.nam->absolute_ref, dxf);                      \
    }
#define HEADER_VALUE(nam, type, dxf, value)                                   \
  if (dxf)                                                                    \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE (value, type, dxf);                                               \
    }
#define HEADER_VAR(nam, type, dxf)                                            \
  HEADER_VALUE (nam, type, dxf, dwg->header_vars.nam)
// a raw ASCII C string
#define HEADER_VALUE_TEXT(nam, dxf, value)                                    \
  if (dxf)                                                                    \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_TEXT_U8 (value, dxf);                                             \
    }
#define HEADER_VALUE_T(nam, dxf, value)                                       \
  if (dxf)                                                                    \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_T (value, dxf)                                                    \
    }
#define HEADER_VALUE_T0(nam, dxf, value)                                      \
  if (dxf && !bit_empty_T (value))                                            \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_T (value, dxf)                                                    \
    }

#define HEADER_3D(nam)                                                        \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    POINT_3D (nam, header_vars.nam, 10, 20, 30);                              \
  }
#define HEADER_2D(nam)                                                        \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    POINT_2D (nam, header_vars.nam, 10, 20);                                  \
  }
#define HEADER_BLL(nam, dxf)                                                  \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_BLL (dwg->header_vars.nam, dxf);                                    \
  }

#define SECTION(section)                                                      \
  LOG_INFO ("\nSection " #section "\n");                                      \
  fprintf (dat->fh, "  0\r\nSECTION\r\n  2\r\n" #section "\r\n");
#define ENDSEC() fprintf (dat->fh, "  0\r\nENDSEC\r\n")
#define TABLE(table) fprintf (dat->fh, "  0\r\nTABLE\r\n  2\r\n" #table "\r\n")
#define ENDTAB() fprintf (dat->fh, "  0\r\nENDTAB\r\n")
#define RECORD(record) fprintf (dat->fh, "  0\r\n" #record "\r\n")
#define record(record) fprintf (dat->fh, "  0\r\n%s\r\n", record)
#define SUBCLASS(text)                                                        \
  if (dat->version >= R_13b1)                                                 \
    {                                                                         \
      VALUE_TVc (#text, 100);                                                 \
    }

#define GROUP(dxf) fprintf (dat->fh, "%3i\r\n", dxf)
/* avoid empty numbers, and fixup some bad %f GNU/BSD libc formatting */
#define VALUE(value, type, dxf)                                               \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        const char *_fmt = dxf_format (dxf);                                  \
        assert (_fmt);                                                        \
        if (strEQc (_fmt, DXF_FORMAT_FLT))                                    \
          {                                                                   \
            dxf_print_rd (dat, (double)(value), dxf);                         \
          }                                                                   \
        else                                                                  \
          { /* -Wpointer-to-int-cast */                                       \
            const int32_t _si = (int32_t)(intptr_t)(value);                   \
            GROUP (dxf);                                                      \
            GCC46_DIAG_IGNORE (-Wformat-nonliteral)                           \
            snprintf (buf, 255, _fmt, value);                                 \
            GCC46_DIAG_RESTORE                                                \
            if (strEQc (_fmt, "%s") && !*buf)                                 \
              fprintf (dat->fh, "0\r\n");                                     \
            else if (90 <= dxf && dxf < 100)                                  \
              {                                                               \
                fprintf (dat->fh, "%9i\r\n", _si);                            \
              }                                                               \
            else                                                              \
              fprintf (dat->fh, "%s\r\n", buf);                               \
          }                                                                   \
      }                                                                       \
  }

static void
dxf_print_rd (Bit_Chain *dat, BITCODE_RD value, int dxf)
{
  if (dxf)
    {
      char _buf[128];
      char *comma;
      char *s;
      bool add_dot_zero = true;
      fprintf (dat->fh, "%3i\r\n", dxf);
#ifndef DEBUG_CLASSES
      if (bit_isnan (value))
        value = 0.0;
#endif
      snprintf (_buf, 127, DXF_FORMAT_FLT, value);
      comma = strrchr (_buf, '.');
      if (0 && comma) // reduce precision
        {
          size_t k = strlen (_buf);
          if (k > 0 && (_buf[k - 1] == '0' || _buf[k - 1] == ' '))
            for (k--; k > 1 && _buf[k - 1] != '.'
                      && (_buf[k] == '0' || _buf[k] == ' ');
                 k--)
              _buf[k] = '\0';
          // max len 17 after-comma places, resp. 18 with -
          if (value < 0.0)
            _buf[DXF_FLT_MAXLEN + 1] = '\0';
          else
            _buf[DXF_FLT_MAXLEN] = '\0';
          fprintf (dat->fh, "%s\r\n", _buf);
        }
      else
        {
          s = _buf;
          if (*s == '-')
            s++;
          while (*s)
            {
              if (!isdigit ((unsigned char)*s))
                {
                  add_dot_zero = false;
                  break;
                }
              s++;
            }
          if (add_dot_zero)
            strcat (_buf, ".0");
          fprintf (dat->fh, "%s\r\n", _buf);
        }
    }
}
#define VALUE_BSd(value, dxf)                                                 \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        GROUP (dxf);                                                          \
        fprintf (dat->fh, "%6i\r\n", value);                                  \
      }                                                                       \
  }
#define VALUE_RD(value, dxf) dxf_print_rd (dat, value, dxf)
#define VALUE_B(value, dxf)                                                   \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        GROUP (dxf);                                                          \
        if (value == 0)                                                       \
          fprintf (dat->fh, "     0\r\n");                                    \
        else                                                                  \
          fprintf (dat->fh, "     1\r\n");                                    \
      }                                                                       \
  }

// if it's an anonymous BLOCK (starting with *)
// we need to take the BLOCK name instead
#define FIELD_HANDLE_NAME(nam, dxf, table)                                    \
  {                                                                           \
    Dwg_Object_Ref *ref = _obj->nam;                                          \
    Dwg_Object *o = ref ? dwg_ref_object ((Dwg_Data *)dwg, ref) : NULL;       \
    /* GHSA-jcr7-9846-224r: the dxfname alone may be forged (JSON) */         \
    if (o && o->fixedtype == DWG_TYPE_##table && o->dxfname                   \
        && strEQc (o->dxfname, #table))                                       \
      {                                                                       \
        BITCODE_T _name = o->tio.object->tio.table->name;                     \
        if (bit_empty_T (_name))                                              \
          fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, dxf == 8 ? "0" : "");       \
        else                                                                  \
          {                                                                   \
            if (strEQc (#table, "BLOCK_HEADER") && dxf_T_begins (_name, '*')) \
              {                                                               \
                Dwg_Object *bl = dwg_ref_object (                             \
                    (Dwg_Data *)dwg,                                          \
                    o->tio.object->tio.BLOCK_HEADER->block_entity);           \
                if (bl && bl->fixedtype == DWG_TYPE_BLOCK                     \
                    && bl->tio.entity->tio.BLOCK->name)                       \
                  _name = bl->tio.entity->tio.BLOCK->name;                    \
              }                                                               \
            dxf_cvt_tablerecord (dat, o, _name, dxf);                         \
          }                                                                   \
      }                                                                       \
    else if (dat->from_version <= R_12)                                       \
      {                                                                       \
        char *name = dwg_handle_name ((Dwg_Data *)dwg, #table, ref);          \
        if (name && *name)                                                    \
          fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, name);                      \
        else if (dxf == 8)                                                    \
          fprintf (dat->fh, "%3i\r\n0\r\n", dxf);                             \
        else if (dxf == 2 && strEQc (#nam, "DIMSTYLE"))                       \
          fprintf (dat->fh, "%3i\r\n*UNNAMED\r\n", dxf);                      \
        else                                                                  \
          fprintf (dat->fh, "%3i\r\n\r\n", dxf);                              \
        free (name);                                                          \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        VALUE_TFF ((dxf == 8 ? "0" : ""), dxf)                               \
      }                                                                       \
  }
#define SUB_FIELD_HANDLE_NAME(ob, nam, dxf, table)                            \
  {                                                                           \
    Dwg_Object_Ref *ref = _obj->ob.nam;                                       \
    Dwg_Object *o = ref ? dwg_ref_object (dwg, ref) : NULL;                   \
    if (o && o->fixedtype == DWG_TYPE_##table && o->dxfname                   \
        && strEQc (o->dxfname, #table))                                       \
      dxf_cvt_tablerecord (dat, o, o->tio.object->tio.table->name, dxf);      \
    else if (dat->from_version <= R_12)                                       \
      {                                                                       \
        char *name = dwg_handle_name ((Dwg_Data *)dwg, #table, ref);          \
        if (name)                                                             \
          {                                                                   \
            fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, name);                    \
            free (name);                                                      \
          }                                                                   \
        else                                                                  \
          fprintf (dat->fh, "%3i\r\n\r\n", dxf);                              \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        VALUE_TFF ("", dxf)                                                   \
      }                                                                       \
  }
#define HEADER_HANDLE_NAME(nam, dxf, table)                                   \
  HEADER_9 (nam);                                                             \
  FIELD_HANDLE_NAME (nam, dxf, table)
/* Skip entirely when name resolves to empty -- ODA rejects empty record names
 */
#define HEADER_HANDLE_NAME0(nam, dxf, table)                                  \
  {                                                                           \
    Dwg_Object_Ref *_ref0 = _obj->nam;                                        \
    Dwg_Object *_o0                                                           \
        = _ref0 ? dwg_ref_object ((Dwg_Data *)dwg, _ref0) : NULL;            \
    if (_o0 && _o0->fixedtype == DWG_TYPE_##table && _o0->dxfname            \
        && strEQc (_o0->dxfname, #table))                                     \
      {                                                                       \
        BITCODE_T _n0 = _o0->tio.object->tio.table->name;                     \
        if (!bit_empty_T (_n0))                                               \
          {                                                                   \
            HEADER_9 (nam);                                                   \
            dxf_cvt_tablerecord (dat, _o0, _n0, dxf);                         \
          }                                                                   \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        char *_n0 = dwg_handle_name ((Dwg_Data *)dwg, #table, _ref0);         \
        if (_n0 && *_n0)                                                      \
          {                                                                   \
            HEADER_9 (nam);                                                   \
            fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, _n0);                     \
          }                                                                   \
        free (_n0);                                                           \
      }                                                                       \
  }

#define FIELD_DATAHANDLE(nam, code, dxf)                                      \
  {                                                                           \
    Dwg_Object_Ref *ref = _obj->nam;                                          \
    char s[16];                                                               \
    HEADER_9 (nam);                                                           \
    VALUE_H (ref ? ref->handleref.value : 0UL, dxf);                          \
  }

#define HEADER_RC(nam, dxf)                                                   \
  HEADER_9 (nam);                                                             \
  FIELDG (nam, RC, dxf)
#define HEADER_RC0(nam, dxf)                                                  \
  if (FIELD_VALUE (nam))                                                      \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      FIELDG (nam, RC, dxf);                                                  \
    }
#define HEADER_RS(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    FIELDG (nam, RS, dxf);                                                    \
  }
#define HEADER_RSd(nam, dxf)                                                  \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    FIELDG (nam, RSd, dxf);                                                   \
  }
#define HEADER_RS0(nam, dxf)                                                  \
  if (FIELD_VALUE (nam))                                                      \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      FIELDG (nam, RS, dxf);                                                  \
    }
#define HEADER_RD(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    FIELD_RD (nam, dxf);                                                      \
  }
#define HEADER_RL(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    FIELDG (nam, RL, dxf);                                                    \
  }
#define HEADER_RLL(nam, dxf)                                                  \
  HEADER_9 (nam);                                                             \
  FIELDG (nam, RLL, dxf)
#define HEADER_TV(nam, dxf)                                                   \
  HEADER_9 (nam);                                                             \
  VALUE_T (_obj->nam, dxf)
#define HEADER_TU(nam, dxf) HEADER_TV (nam, dxf)
#define HEADER_T(nam, dxf) HEADER_TV (nam, dxf)
#define HEADER_T0(nam, dxf)                                                   \
  if (dxf && !bit_empty_T (_obj->nam))                                        \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_T (_obj->nam, dxf);                                               \
    }
#define HEADER_B(nam, dxf)                                                    \
  HEADER_9 (nam);                                                             \
  FIELD_B (nam, dxf)
#define HEADER_BS(nam, dxf)                                                   \
  HEADER_9 (nam);                                                             \
  FIELDG (nam, BS, dxf)
#define HEADER_BSd(nam, dxf) HEADER_BS (nam, dxf)
#define HEADER_BD(nam, dxf)                                                   \
  HEADER_9 (nam);                                                             \
  FIELD_BD (nam, dxf)
#define HEADER_BL(nam, dxf)                                                   \
  HEADER_9 (nam);                                                             \
  FIELDG (nam, BL, dxf)
#define HEADER_BLd(nam, dxf)                                                  \
  HEADER_9 (nam);                                                             \
  FIELDG (nam, BLd, dxf)

#define VALUE_BB(value, dxf) VALUE (value, RC, dxf)
#define VALUE_3B(value, dxf) VALUE (value, RC, dxf)
#define VALUE_BS(value, dxf) VALUE (value, RS, dxf)
#define VALUE_BL(value, dxf) VALUE (value, BL, dxf)
#define VALUE_BLL(value, dxf) VALUE (value, RLL, dxf)
#define VALUE_BD(value, dxf)                                                  \
  {                                                                           \
    if (dxf >= 50 && dxf < 55)                                                \
      {                                                                       \
        BITCODE_RD _f = rad2deg (value);                                      \
        VALUE_RD (_f, dxf);                                                   \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        VALUE_RD (value, dxf);                                                \
      }                                                                       \
  }
#define VALUE_RC(value, dxf) VALUE (value, RC, dxf)
#define VALUE_RS(value, dxf) VALUE (value, RS, dxf)
#define VALUE_RSd(value, dxf) VALUE (value, RS, dxf)
#define VALUE_RL(value, dxf) VALUE (value, RL, dxf)
#define VALUE_RLd(value, dxf) VALUE (value, RL, dxf)
#define VALUE_RLL(value, dxf) VALUE (value, RLL, dxf)
#define VALUE_RLLd(value, dxf) VALUE (value, RLL, dxf)
#define VALUE_HV(value, dxf) VALUE (value, RLL, dxf)
#define VALUE_RLx(value, dxf) VALUE (value, RL, dxf)
#define VALUE_MC(value, dxf) VALUE (value, MC, dxf)
#define VALUE_MS(value, dxf) VALUE (value, MS, dxf)
#define VALUE_2RD(pt, dxf)                                                    \
  {                                                                           \
    VALUE_RD (pt.x, dxf);                                                     \
    VALUE_RD (pt.y, dxf + 10);                                                \
  }
#define VALUE_3BD(pt, dxf)                                                    \
  {                                                                           \
    VALUE_RD (pt.x, dxf);                                                     \
    VALUE_RD (pt.y, dxf + 10);                                                \
    VALUE_RD (pt.z, dxf + 20);                                                \
  }

#define FIELD_RD(nam, dxf)                                                  \
  {                                                                           \
    if (dxf >= 50 && dxf < 55)                                                \
      {                                                                       \
        BITCODE_RD _f = rad2deg (_obj->nam);                                  \
        VALUE_RD (_f, dxf);                                                   \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        VALUE_RD (_obj->nam, dxf);                                            \
      }                                                                       \
  }
#define FIELD_B(nam, dxf) VALUE_B (_obj->nam, dxf)
#define FIELD_BB(nam, dxf) FIELDG (nam, BB, dxf)
#define FIELD_3B(nam, dxf) FIELDG (nam, 3B, dxf)
#define FIELD_BS(nam, dxf) FIELDG (nam, BS, dxf)
#define FIELD_BSd(nam, dxf) FIELDG (nam, BSd, dxf)
#define FIELD_BL(nam, dxf) FIELDG (nam, BL, dxf)
#define FIELD_BLL(nam, dxf) FIELDG (nam, BLL, dxf)
#define FIELD_BD(nam, dxf) VALUE_BD (_obj->nam, dxf)
#define FIELD_RC(nam, dxf) FIELDG (nam, RC, dxf)
#define FIELD_RS(nam, dxf) FIELDG (nam, RS, dxf)
#define FIELD_RL(nam, dxf) FIELDG (nam, RL, dxf)
#define FIELD_RLL(nam, dxf) FIELDG (nam, RLL, dxf)
#define FIELD_MC(nam, dxf) FIELDG (nam, MC, dxf)
#define FIELD_MS(nam, dxf) FIELDG (nam, MS, dxf)
/* Group codes 310-319 hold binary chunks: hex-encode them. Writing them
   through the string path (VALUE_TEXT) emits the raw bytes (and applies the
   r2007+ codepage conversion to them), producing invalid DXF that readers
   reject, e.g. PROXY_ENTITY.proxy_graphics. */
#define FIELD_TF(nam, len, dxf)                                               \
  {                                                                           \
    if ((dxf) >= 310 && (dxf) <= 319)                                         \
      {                                                                       \
        VALUE_BINARY (_obj->nam, len, dxf)                                    \
      }                                                                       \
    else                                                                      \
      VALUE_TEXT ((const char *)_obj->nam, dxf)                               \
  }
#define FIELD_TFF(nam, len, dxf) VALUE_TEXT ((const char *)_obj->nam, dxf)
#define FIELD_TV(nam, dxf)                                                    \
  if (dxf)                                                                    \
    {                                                                         \
      VALUE_T (_obj->nam, dxf);                                               \
    }
#define FIELD_TU(nam, dxf) FIELD_TV (nam, dxf)
#define FIELD_T(nam, dxf) VALUE_T (_obj->nam, dxf)
#define FIELD_BT(nam, dxf) FIELDG (nam, BT, dxf);
#define FIELD_4BITS(nam, dxf) FIELDG (nam, 4BITS, dxf)
#define FIELD_BE(nam, dxf)                                                    \
  {                                                                           \
    if (dxf                                                                   \
        && !(_obj->nam.x == 0.0 && _obj->nam.y == 0.0 && _obj->nam.z == 1.0)) \
      FIELD_3RD (nam, dxf)                                                    \
  }
// skip if 0
#define FIELD_RD0(nam, dxf) FIELD_BD0 (nam, dxf)
#define FIELD_BD0(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam != 0.0)                                                   \
        FIELD_BD (nam, dxf)                                                   \
    }
// for scale (1.0, 1.0, 1.0) and width_factor
#define FIELD_RD1(nam, dxf) FIELD_BD1 (nam, dxf)
#define FIELD_BD1(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam != 1.0)                                                   \
        FIELD_BD (nam, dxf)                                                   \
    }
#define FIELD_BL0(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam != 0)                                                     \
        FIELD_BL (nam, dxf)                                                   \
    }
#define FIELD_BS0(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam != 0)                                                     \
        FIELD_BS (nam, dxf)                                                   \
    }
#define FIELD_BSd0(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam != 0)                                                     \
        FIELD_BSd (nam, dxf)                                                   \
    }
#define FIELD_BS1(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam != 1)                                                     \
        FIELD_BS (nam, dxf)                                                   \
    }
#define FIELD_B0(nam, dxf)                                                    \
  if (dxf)                                                                    \
    {                                                                         \
      if (_obj->nam)                                                          \
        FIELD_B (nam, dxf)                                                    \
    }
#define FIELD_B1(nam, dxf)                                                    \
  if (dxf)                                                                    \
    {                                                                         \
      if (!_obj->nam)                                                         \
        FIELD_B (nam, dxf)                                                    \
    }
#define FIELD_RC0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_RC (nam, dxf)                                                     \
  }
#define FIELD_RS0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_RS (nam, dxf)                                                     \
  }
#define FIELD_RL0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_RL (nam, dxf)                                                     \
  }
#define FIELD_BT0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_BT (nam, dxf)                                                     \
  }
#define FIELD_T0(nam, dxf)                                                    \
  {                                                                           \
    if (!bit_empty_T (_obj->nam))                                             \
      VALUE_T (_obj->nam, dxf)                                                \
  }
// a double stored as string
#define FIELD_D2T(nam, dxf)                                                   \
  {                                                                           \
    char *_text = bit_T_to_utf8 (_obj->nam);                                  \
    VALUE_RD (_text ? strtod (_text, NULL) : 0.0, dxf);                       \
    bit_free_T_utf8 (_text, _obj->nam);                                       \
  }
#define FIELD_TV0(nam, dxf) VALUE_TV0 (_obj->nam, dxf)
#define SUB_FIELD_BL0(o, nam, dxf)                                            \
  {                                                                           \
    if (_obj->o.nam != 0)                                                     \
      SUB_FIELD_BL (o, nam, dxf)                                              \
  }

#define FIELD_DD(nam, _default, dxf) FIELD_BD (nam, dxf)
#define FIELD_2DD(nam, def, dxf)                                              \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_DD (nam.x, FIELD_VALUE (def.x), dxf);                             \
      FIELD_DD (nam.y, FIELD_VALUE (def.y), dxf + 10);                        \
    }
#define FIELD_3DD(nam, def, dxf)                                              \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_DD (nam.x, FIELD_VALUE (def.x), dxf);                             \
      FIELD_DD (nam.y, FIELD_VALUE (def.y), dxf + 10);                        \
      FIELD_DD (nam.z, FIELD_VALUE (def.z), dxf + 20);                        \
    }
#define FIELD_2RD(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 10);                                             \
    }
#define FIELD_2RD0(nam, dxf)                                                  \
  if (dxf && _obj->nam.x != 0.0 && _obj->nam.y != 0.0)                        \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 10);                                             \
    }
#define FIELD_2BD(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_BD (nam.x, dxf);                                                  \
      FIELD_BD (nam.y, dxf + 10);                                             \
    }
#define FIELD_2BD_1(nam, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_BD (nam.x, dxf);                                                  \
      FIELD_BD (nam.y, dxf + 1);                                              \
    }
#define FIELD_3RD(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 10);                                             \
      FIELD_RD (nam.z, dxf + 20);                                             \
    }
#define FIELD_3BD(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_BD (nam.x, dxf);                                                  \
      FIELD_BD (nam.y, dxf + 10);                                             \
      FIELD_BD (nam.z, dxf + 20);                                             \
    }
#define FIELD_3BD_1(nam, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_BD (nam.x, dxf);                                                  \
      FIELD_BD (nam.y, dxf + 1);                                              \
      FIELD_BD (nam.z, dxf + 2);                                              \
    }
#define FIELD_3DPOINT(nam, dxf) FIELD_3BD (nam, dxf)

#define FIELD_CMC(color, dxf) dxf_CMC (dat, (Dwg_Color *)&_obj->color, dxf, 0)
#define SUB_FIELD_CMC(o, color, dxf)                                          \
  dxf_CMC (dat, (Dwg_Color *)&_obj->o.color, dxf, 0)
#define FIELD_CMC0(color, dxf) dxf_CMC (dat, (Dwg_Color *)&_obj->color, dxf, 1)
#define HEADER_CMC(nam, dxf)                                                  \
  HEADER_9 (nam);                                                             \
  VALUE_RS (dwg->header_vars.nam.index, dxf)

#define HEADER_TIMEBLL(nam, dxf)                                              \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    FIELD_TIMEBLL (nam, dxf);                                                 \
  }
#define FIELD_TIMEBLL(nam, dxf)                                               \
  GROUP (dxf);                                                                \
  fprintf (dat->fh, "%.09f\r\n", _obj->nam.value)

#define POINT_3D(nam, var, c1, c2, c3)                                        \
  {                                                                           \
    VALUE_RD (dwg->var.x, c1);                                                \
    VALUE_RD (dwg->var.y, c2);                                                \
    VALUE_RD (dwg->var.z, c3);                                                \
  }
#define POINT_2D(nam, var, c1, c2)                                            \
  {                                                                           \
    VALUE_RD (dwg->var.x, c1);                                                \
    VALUE_RD (dwg->var.y, c2);                                                \
  }

// FIELD_VECTOR_N(nam, type, size):
// reads data of the type indicated by 'type' 'size' times and stores
// it all in the vector called 'nam'.
#define FIELD_VECTOR_N(nam, type, size, dxf)                                  \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; vcount++)                   \
        {                                                                     \
          VALUE_##type (_obj->nam[vcount], dxf);                              \
        }                                                                     \
    }
#define FIELD_VECTOR_N1(nam, type, size, dxf)                                 \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      int _dxf = dxf;                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; _dxf++, vcount++)           \
        {                                                                     \
          VALUE_##type (_obj->nam[vcount], _dxf);                             \
        }                                                                     \
    }
#ifndef FIELD_VECTOR_TS
#  define FIELD_VECTOR_TS(nam, type, size, dxf) FIELD_VECTOR_T (nam, type, size, dxf)
#endif
#define FIELD_VECTOR_T(nam, type, size, dxf)                                  \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        VALUE_T (_obj->nam[vcount], dxf);                                     \
    }

#define FIELD_VECTOR(nam, type, size, dxf)                                    \
  FIELD_VECTOR_N (nam, type, _obj->size, dxf)

#define FIELD_2RD_VECTOR(nam, size, dxf)                                      \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_2RD (nam[vcount], dxf);                                       \
        }                                                                     \
    }

#define FIELD_2DD_VECTOR(nam, size, dxf)                                      \
  FIELD_2RD (nam[0], dxf);                                                    \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 1; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_2DD (nam[vcount], nam[vcount - 1], dxf);                      \
        }                                                                     \
    }

#define FIELD_3DPOINT_VECTOR(nam, size, dxf)                                  \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_3DPOINT (nam[vcount], dxf);                                   \
        }                                                                     \
    }

#define VALUE_HANDLE_N(hdlptr, nam, vcount, handle_code, dxf)                 \
  if (dxf && hdlptr && size)                                                  \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; vcount++)                   \
        {                                                                     \
          VALUE_HANDLE (hdlptr[vcount], nam, handle_code, dxf);               \
        }                                                                     \
    }
#define FIELD_HANDLE_N(nam, size, handle_code, dxf)                           \
  VALUE_HANDLE (_obj->nam, nam, handle_code, dxf)
#define HANDLE_VECTOR_N(nam, size, code, dxf)                                 \
  if (dxf && _obj->nam && size)                                               \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; vcount++)                   \
        {                                                                     \
          FIELD_HANDLE (nam[vcount], code, dxf);                              \
        }                                                                     \
    }

#define HANDLE_VECTOR(nam, sizefield, code, dxf)                              \
  HANDLE_VECTOR_N (nam, FIELD_VALUE (sizefield), code, dxf)

#define FIELD_NUM_INSERTS(num_inserts, type, dxf)                             \
  FIELDG (num_inserts, type, dxf)

#define FIELD_XDATA(nam, size)                                                \
  dxf_write_xdata (dat, obj, _obj->nam, _obj->size)

#define _XDICOBJHANDLE(code)                                                  \
  if (dat->version >= R_13b1 && obj->tio.object->xdicobjhandle                \
      && obj->tio.object->xdicobjhandle->absolute_ref)                        \
    {                                                                         \
      fprintf (dat->fh, "102\r\n{ACAD_XDICTIONARY\r\n");                      \
      VALUE_HANDLE (obj->tio.object->xdicobjhandle, xdicobjhandle, code,      \
                    360);                                                     \
      fprintf (dat->fh, "102\r\n}\r\n");                                      \
    }
#define _REACTORS(code)                                                       \
  if (dat->version >= R_13b1 && obj->tio.object->num_reactors                 \
      && obj->tio.object->reactors)                                           \
    {                                                                         \
      fprintf (dat->fh, "102\r\n{ACAD_REACTORS\r\n");                         \
      for (vcount = 0; vcount < obj->tio.object->num_reactors; vcount++)      \
        { /* soft ptr */                                                      \
          VALUE_HANDLE (obj->tio.object->reactors[vcount], reactors, code,    \
                        330);                                                 \
        }                                                                     \
      fprintf (dat->fh, "102\r\n}\r\n");                                      \
    }
#define ENT_REACTORS(code)                                                    \
  if (dat->version >= R_13b1 && _obj->num_reactors && _obj->reactors)         \
    {                                                                         \
      fprintf (dat->fh, "102\r\n{ACAD_REACTORS\r\n");                         \
      for (vcount = 0; vcount < _obj->num_reactors; vcount++)                 \
        {                                                                     \
          VALUE_HANDLE (_obj->reactors[vcount], reactors, code, 330);         \
        }                                                                     \
      fprintf (dat->fh, "102\r\n}\r\n");                                      \
    }
#define REACTORS(code)
#define XDICOBJHANDLE(code)
#define ENT_XDICOBJHANDLE(code)                                               \
  if (dat->version >= R_13b1 && obj->tio.entity->xdicobjhandle                \
      && obj->tio.entity->xdicobjhandle->absolute_ref                         \
      && !dxf_skipped (obj->tio.entity->xdicobjhandle->absolute_ref))         \
    {                                                                         \
      fprintf (dat->fh, "102\r\n{ACAD_XDICTIONARY\r\n");                      \
      VALUE_HANDLE (obj->tio.entity->xdicobjhandle, xdicobjhandle, code,      \
                    360);                                                     \
      fprintf (dat->fh, "102\r\n}\r\n");                                      \
    }
#define BLOCK_NAME(nam, dxf) dxf_cvt_blockname (dat, _obj->nam, dxf)

#define COMMON_ENTITY_HANDLE_DATA
#define SECTION_STRING_STREAM
#define START_STRING_STREAM
#define END_STRING_STREAM
#define START_HANDLE_STREAM

// The strcmp is being optimized away at compile-time!
// https://godbolt.org/g/AqkhwL
#define DWG_ENTITY(token)                                                     \
  static int dwg_dxf_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,   \
                                        Bit_Chain *str_dat,                   \
                                        const Dwg_Object *restrict obj);      \
  static int dwg_dxf_##token (Bit_Chain *restrict dat,                        \
                              const Dwg_Object *restrict obj)                 \
  {                                                                           \
    int error = 0;                                                            \
    const Dwg_Data *dwg = obj->parent;                                        \
    Bit_Chain *hdl_dat = dat;                                                 \
    Bit_Chain *str_dat = dat;                                                 \
    Dwg_PreR13_Fields saved = { NULL, 0.0, 0.0, 0, 0 };                       \
    if (obj->fixedtype != DWG_TYPE_##token)                                   \
      {                                                                       \
        LOG_ERROR ("Invalid type 0x%x, expected 0x%x %s", obj->fixedtype,     \
                   DWG_TYPE_##token, #token);                                 \
        return DWG_ERR_INVALIDTYPE;                                           \
      }                                                                       \
    if (!obj->tio.entity || !obj->tio.entity->tio.token)                      \
      {                                                                       \
        LOG_WARN ("Incomplete %s " FORMAT_HV ", skipping", #token,            \
                  obj->handle.value);                                         \
        return DWG_ERR_INVALIDTYPE;                                           \
      }                                                                       \
    if (dxf_skipped (obj->handle.value))                                      \
      return 0;                                                               \
    cur_type = obj->fixedtype;                                                \
    if (strEQc (#token, "GEOPOSITIONMARKER"))                                 \
      RECORD (POSITIONMARKER);                                                \
    else if (dat->version < R_13b1 && strlen (#token) == 10                   \
             && strEQc (#token, "LWPOLYLINE"))                                \
      RECORD (POLYLINE);                                                      \
    else if (strlen (#token) > 10 && !memcmp (#token, "DIMENSION_", 10))      \
      RECORD (DIMENSION);                                                     \
    else if (strlen (#token) > 9 && !memcmp (#token, "POLYLINE_", 9))         \
      RECORD (POLYLINE);                                                      \
    else if (strlen (#token) > 7 && !memcmp (#token, "VERTEX_", 7))           \
      RECORD (VERTEX);                                                        \
    else if (strEQc (#token, "MINSERT"))                                      \
      RECORD (INSERT);                                                        \
    else if (strlen (#token) > 3 && !memcmp (#token, "_3D", 3))               \
      record (obj->dxfname);                                                  \
    else if (obj->type >= 498 && obj->dxfname)                                \
      record (obj->dxfname);                                                  \
    else                                                                      \
      RECORD (token);                                                         \
    LOG_INFO ("Entity " #token "\n");                                         \
    if (obj->handle.value)                                                    \
      LOG_TRACE ("handle: " FORMAT_H "\n", ARGS_H (obj->handle));             \
    if (dat->version > R_11 || dwg->header_vars.HANDLING)                     \
      {                                                                       \
        if (!obj->handle.value)                                               \
          dxf_fixup_zero_handle (obj);                                        \
        fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", 5, obj->handle.value);      \
      }                                                                       \
    /* the optional pre-R13 fields, which a later entity has not */           \
    if (DXF_PRE_R13_FROM_LATER)                                               \
      dwg_preR13_entity_from_later ((Dwg_Object *)obj, dat->version, &saved); \
    error |= dxf_common_entity_handle_data (dat, obj);                        \
    error |= dwg_dxf_##token##_private (dat, hdl_dat, str_dat, obj);          \
    error |= dxf_write_eed (dat, obj->tio.object);                            \
    if (DXF_PRE_R13_FROM_LATER)                                               \
      dwg_preR13_entity_restore ((Dwg_Object *)obj, &saved);                  \
    return error;                                                             \
  }                                                                           \
  static int dwg_dxf_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,   \
                                        Bit_Chain *str_dat,                   \
                                        const Dwg_Object *restrict obj)       \
  {                                                                           \
    int error = 0;                                                            \
    BITCODE_BL vcount, rcount3, rcount4;                                      \
    Dwg_Data *dwg = obj->parent;                                              \
    Dwg_Entity_##token *_obj = obj->tio.entity->tio.token;                    \
    Dwg_Object_Entity *_ent = obj->tio.entity;

#define DWG_ENTITY_END                                                        \
  return error;                                                               \
  }

#define DWG_OBJECT(token)                                                     \
  static int dwg_dxf_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,   \
                                        Bit_Chain *str_dat,                   \
                                        const Dwg_Object *restrict obj);      \
  static int dwg_dxf_##token (Bit_Chain *restrict dat,                        \
                              const Dwg_Object *restrict obj)                 \
  {                                                                           \
    int error = 0;                                                            \
    Bit_Chain *hdl_dat = dat, *str_dat = dat;                                 \
    LOG_INFO ("Object " #token "\n");                                         \
    if (obj->fixedtype != DWG_TYPE_##token)                                   \
      {                                                                       \
        LOG_ERROR ("Invalid type 0x%x, expected 0x%x %s", obj->fixedtype,     \
                   DWG_TYPE_##token, #token);                                 \
        return DWG_ERR_INVALIDTYPE;                                           \
      }                                                                       \
    if (!obj->tio.object || !obj->tio.object->tio.token)                      \
      {                                                                       \
        LOG_WARN ("Incomplete %s " FORMAT_HV ", skipping", #token,            \
                  obj->handle.value);                                         \
        return DWG_ERR_INVALIDTYPE;                                           \
      }                                                                       \
    if (dxf_skipped (obj->handle.value))                                      \
      return 0;                                                               \
    cur_type = obj->fixedtype;                                                \
    PRE (R_14)                                                                \
    {                                                                         \
      if (obj->fixedtype == DWG_TYPE_PLACEHOLDER)                             \
        return 0;                                                             \
    }                                                                         \
    if (!dwg_obj_is_control (obj))                                            \
      {                                                                       \
        if (obj->fixedtype == DWG_TYPE_TABLE)                                 \
          ;                                                                   \
        else if (obj->type >= 500 && obj->dxfname)                            \
          fprintf (dat->fh, "  0\r\n%s\r\n", obj->dxfname);                   \
        else if (obj->fixedtype == DWG_TYPE_PLACEHOLDER)                      \
          RECORD (ACDBPLACEHOLDER);                                           \
        else if (obj->fixedtype == DWG_TYPE_PROXY_OBJECT)                     \
          RECORD (ACAD_PROXY_OBJECT);                                         \
        else if (obj->fixedtype != DWG_TYPE_BLOCK_HEADER)                     \
          RECORD (token);                                                     \
                                                                              \
        SINCE (R_13b1)                                                        \
        {                                                                     \
          BITCODE_BL vcount;                                                  \
          const int dxf = obj->fixedtype == DWG_TYPE_DIMSTYLE ? 105 : 5;      \
          if (!obj->handle.value)                                             \
            dxf_fixup_zero_handle (obj);                                      \
          VALUE_H (obj->handle.value, dxf);                                   \
          _XDICOBJHANDLE (3);                                                 \
          _REACTORS (4);                                                      \
        }                                                                     \
        SINCE (R_13b1)                                                        \
        {                                                                     \
          VALUE_HANDLE (obj->tio.object->ownerhandle, ownerhandle, 3, 330);   \
          LOG_TRACE ("ownerhandle: " FORMAT_HV " [330]\n",                    \
                     obj->tio.object->ownerhandle ?                           \
                     obj->tio.object->ownerhandle->absolute_ref : 0UL);       \
        }                                                                     \
      }                                                                       \
    if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)                                   \
      {                                                                       \
        if (dwg_obj_is_table (obj))                                           \
          {                                                                   \
            char *_name = NULL;                                               \
            int _isnew = 0;                                                   \
            dwg_dynapi_entity_utf8text (obj->tio.object->tio.token,           \
                                        obj->name, "name", &_name, &_isnew,   \
                                        NULL);                                \
            LOG_TRACE ("handle: " FORMAT_H ", name: %s\n",                    \
                       ARGS_H (obj->handle), _name ? _name : "");             \
            if (_isnew)                                                       \
              free (_name);                                                   \
          }                                                                   \
        else                                                                  \
          {                                                                   \
            LOG_TRACE ("handle: " FORMAT_H "\n", ARGS_H (obj->handle));       \
          }                                                                   \
      }                                                                       \
    error |= dwg_dxf_##token##_private (dat, hdl_dat, str_dat, obj);          \
    /* no extended data at the pre-R13 table records */                       \
    if (!DXF_PRE_R13_FROM_LATER)                                              \
      error |= dxf_write_eed (dat, obj->tio.object);                          \
    return error;                                                             \
  }                                                                           \
  static int dwg_dxf_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,   \
                                        Bit_Chain *str_dat,                   \
                                        const Dwg_Object *restrict obj)       \
  {                                                                           \
    int error = 0;                                                            \
    BITCODE_BL vcount, rcount3, rcount4;                                      \
    Dwg_Data *dwg = obj->parent;                                              \
    Dwg_Object_##token *_obj = obj->tio.object->tio.token;

// then 330, SUBCLASS

#define DWG_OBJECT_END                                                        \
  return error;                                                               \
  }

#undef DXF_3DSOLID
#define DXF_3DSOLID dxf_3dsolid (dat, obj, (Dwg_Entity_3DSOLID *)_obj);

// Skip index 256 bylayer
// 257 is for method c8 NONE. Which index is for ByBlock? index 0
// If the dxf code is 90-99 rather emit the rgb only
static void
dxf_CMC (Bit_Chain *restrict dat, Dwg_Color *restrict color, const int dxf,
         const int opt)
{
  if (dat->version >= R_2004)
    {
      if (dat->from_version < R_2004)
        bit_upconvert_CMC (dat, color);
      // 90-99 is the RGB, 176-178 of DIMSTYLE the color index only
      if (dxf >= 90 && dxf < 100)
        {
          VALUE_RLd (color->rgb, dxf);
          return;
        }
      else if (color->method == 0xc3)
        {
          if (abs (color->index) > 0 && abs (color->index) < 256)
            {
              VALUE_RSd (color->index, dxf);
            }
          else
            {
              // FIXME wrong for color off
              VALUE_RS (color->rgb & 0xff, dxf);
            }
          return;
        }
      else if (color->method == 0xc8)
        {
          VALUE_RS (257, dxf);
          return;
        }
      if (!opt || color->index || color->method == 0xc1)
        {
          // ByLayer without an index (e.g. from the BS of an ACSH history
          // node) is 256, not the 0 ByBlock
          VALUE_RSd (!color->index && color->method == 0xc0 ? 256
                                                            : color->index,
                     dxf);
        }
      if (color->method != 0xc2 || dxf > 67)
        return;
      // 420 is a 24bit RGB. AutoCAD writes the method-less value.
      VALUE_RL ((BITCODE_RL)(color->rgb & 0x00FFFFFF), dxf + 420 - 62);
      if (color->flag & 2 && color->book_name)
        {
          char name[256];
          char *u8 = bit_T_to_utf8 (color->book_name);
          if (u8)
            {
              strncpy (name, u8, 127);
              name[127] = '\0';
            }
          else
            name[0] = '\0';
          bit_free_T_utf8 (u8, color->book_name);
          u8 = bit_T_to_utf8 (color->name);
          if (u8)
            {
              // a wide book_name without text had no delimiter
              if (*name || !T_IS_TU (color->book_name))
                strcat (name, "$");
              strncat (name, u8, 127);
            }
          bit_free_T_utf8 (u8, color->name);
          VALUE_TEXT_U8 (name, dxf + 430 - 62);
        }
      else if (color->flag & 1 && color->name)
        {
          VALUE_T (color->name, dxf + 430 - 62);
        }
      else if (color->flag)
        {
          VALUE_TFF ("UNNAMED", dxf + 430 - 62);
        }
    }
  else
    {
      bit_downconvert_CMC (dat, color);
      VALUE_RSd (color->index, dxf);
    }
}

// Also decodes old Asian MIF \M+nyyyy sequences to \U+xxxx
static char *
cquote (char *restrict dest, const size_t len, const char *restrict src)
{
  char c;
  char *d = dest;
  const char *dend = dest + len;
  const char *send = src + strlen (src);
  char *s = (char *)src;
  while ((s < send) && (c = *s++) && dest < dend)
    {
      // Caret-encode every C0 control byte (< 0x20) except tab, which
      // AutoCAD itself still writes literally. \n => ^J and \r => ^M are
      // just two instances of the general rule ('^' + (c + 0x40));
      // decoder over-reads can leave any other control byte (ETX, DC1,
      // ...) embedded in a string, and even one raw byte < 0x20 desyncs
      // the tag/value line stream for every DXF reader.
      if ((unsigned char)c < 0x20 && c != '\t' && dest + 1 < dend)
        {
          *dest++ = '^';
          *dest++ = (char)(c + 0x40);
        }
      // a literal caret as "^ ", as AutoCAD and ODA write it
      else if (c == '^' && dest + 1 < dend)
        {
          *dest++ = '^';
          *dest++ = ' ';
        }
      // Convert Asian MIF \M+nxxxx to \U+xxxx
      // 1: 932 ShiftJIS
      // 2: 950 BIG5
      // 3: 949 Wansung
      // 4: 1361 JOHAB
      // 5: 936 Simplified Chinese
      // See
      // https://docs.intellicad.org/files/oda/2021_11/oda_drawings_docs/frames.html?frmname=topic&frmfile=FontHandling.html
      // s is past the backslash: s[2] is n, s[3..6] the hex code.
      else if (c == '\\' && dest + 7 < dend && s + 6 < send
               && memBEGINc (s, "M+") && s[2] >= '1' && s[2] <= '5'
               && isxdigit ((unsigned char)s[3])
               && isxdigit ((unsigned char)s[4])
               && isxdigit ((unsigned char)s[5])
               && isxdigit ((unsigned char)s[6]))
        {
          const Dwg_Codepage mif_tbl[]
              = { CP_UNDEFINED, CP_ANSI_932,  CP_ANSI_950,
                  CP_ANSI_949,  CP_ANSI_1361, CP_ANSI_936 };
          unsigned int x = 0;
          uint32_t uc;
          sscanf (&s[3], "%4X", &x);
          uc = (uint32_t)dwg_codepage_uwc (mif_tbl[s[2] - '0'], (uint16_t)x);
          if (uc)
            {
              snprintf (dest, dend - dest, "\\U+%04X", uc);
              dest += 7;
              s += 7;
            }
          else // not in that codepage: keep the MIF code as it is
            *dest++ = c;
        }
      else
        *dest++ = c;
    }
  // Terminate after the LAST BYTE WRITTEN. Callers strlen() this buffer, so
  // a NUL only at its end makes every byte the quoting did not reach part of
  // the string -- uninitialized heap, for a buffer sized 2x the input.
  if (dest >= dend)
    dest = d + len - 1;
  *dest = '\0';
  d[len - 1] = '\0'; // add final delim, skipped above
  return d;
}

// True if str has anything cquote() needs to rewrite: a raw C0 control
// byte (tab excepted) that would desync the tag/value stream if written
// as-is, or an old-style Asian MIF \M+nyyyy escape that needs conversion
// to \U+xxxx.
static bool
dxf_needs_cquote (const char *restrict str)
{
  if (!str)
    return false;
  for (const unsigned char *s = (const unsigned char *)str; *s; s++)
    {
      if ((*s < 0x20 && *s != '\t') || *s == '^')
        return true;
      if (*s == '\\' && s[1] == 'M' && s[2] == '+')
        return true;
    }
  return false;
}

/*
   Splits overlong (len>250) values into dxf+2 continuation lines (e.g.
   301 -> 303, matching AutoCAD's own GEODATA continuations) ending with
   group dxf for the final chunk. A chunk boundary never lands inside a
   trailing \U+XXXX escape.
   Only TFF sets opts=0, TV and TU to 1.
   If opts 1 and the string needs it (see dxf_needs_cquote): roundtrip
   through UTF-16 first (expands \U+/\M+, flushes out whatever an
   invalid UTF-8 over-read decodes to), then caret-quote the result:
     ^X for every C0 control byte except tab, e.g. \n => ^J, \r => ^M
     \M+xxxxx => \U+XXXX (shift-jis and friends)
*/
/* Objects can arrive from partial decodes with handle 0, which readers
   reject outright ("Invalid handle 0"), killing the whole file. Assign a
   fresh unique handle at write time instead. */
static BITCODE_RLL
dxf_fixup_zero_handle (const Dwg_Object *restrict obj)
{
  static BITCODE_RLL last = 0;
  Dwg_Object *o = (Dwg_Object *)obj;
  Dwg_Data *dwg = obj->parent;
  BITCODE_RLL next = dwg_next_handle (dwg);
  // dwg_next_handle returns the last non-zero object handle + 1, which is
  // not the highest handle. A handle-0 object landing on an existing handle
  // corrupts the DXF (GH #1356), so start from the real highest handle.
  BITCODE_RLL max_hdl = 0;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    if (dwg->object[i].handle.value > max_hdl)
      max_hdl = dwg->object[i].handle.value;
  for (BITCODE_BL i = 0; i < dwg->num_object_refs; i++)
    {
      const Dwg_Object_Ref *ref = dwg->object_ref[i];
      if (ref && ref->absolute_ref > max_hdl)
        max_hdl = ref->absolute_ref;
    }
  if (next <= max_hdl)
    next = max_hdl + 1;
  if (next <= last)
    next = last + 1;
  last = next;
  o->handle.value = next;
  return next;
}

static void
dxf_fputs_escaped (Bit_Chain *restrict dat, const char *restrict s,
                   const size_t len)
{
  for (size_t i = 0; i < len; i++)
    {
      const unsigned char c = (unsigned char)s[i];
      if (c < 0x20 && c != '\t')
        {
          fputc ('^', dat->fh);
          fputc (c + 0x40, dat->fh);
        }
      else
        fputc (c, dat->fh);
    }
  fputs ("\r\n", dat->fh);
}

/* Splits str (len bytes, no embedded NUL) into <=250-byte DXF value
   lines: group dxf for the final chunk, dxf+2 for every earlier one.
   Since r2007 only the groups with such a continuation are split, the
   MTEXT 1 and the GEODATA 301. AutoCAD writes the others as one line,
   and the readers drop a group 3 before the TEXT 1 (GH #1731).
   Never cuts a chunk boundary through a trailing \U+XXXX escape: some
   readers (e.g. ezdxf) parse escapes per chunk rather than after
   reassembly, so a chunk ending in "...\U+" leaves them trying to parse
   an empty hex number and crashing. For r2007+ (UTF-8) output it also
   never starts a chunk with a multi-byte sequence continuation byte
   10xxxxxx, as readers decode each line on their own and a lone such
   byte is invalid UTF-8. Every chunk is routed through dxf_fputs_escaped
   as the last line of defense against a raw control byte reaching the
   file. */
static void
dxf_write_chunked (Bit_Chain *restrict dat, const char *restrict str,
                   size_t len, const int dxf)
{
  const size_t max = dat->version < R_2007
                             || (dxf == 1 && cur_type == DWG_TYPE_MTEXT)
                             || (dxf == 301 && cur_type == DWG_TYPE_GEODATA)
                         ? 250
                         : len;
  // A value that quoted away to nothing still needs its group written.
  // Emitting no code at all shifts every following tag in the file.
  if (!len)
    {
      GROUP (dxf);
      fputs ("\r\n", dat->fh);
      return;
    }
  while (len > 0)
    {
      size_t chunk = len > max ? max : len;
      if (chunk < len) // more to come: don't split a trailing \U+XXXX
        {
          size_t min;
          if (dat->version >= R_2007)
            {
              // r2007+ values are UTF-8: don't cut inside a multi-byte
              // sequence, readers decode each chunk line on their own
              // (e.g. ezdxf) and a lone 10xxxxxx byte is invalid UTF-8.
              // Sequences are <= 4 bytes, so back up at most 3.
              size_t c = chunk;
              while (c > chunk - 4 && c > 0
                     && ((unsigned char)str[c] & 0xC0) == 0x80)
                c--;
              if (c > 0)
                chunk = c;
            }
          min = chunk > 6 ? chunk - 6 : 0;
          for (size_t i = min; i < chunk; i++)
            {
              if (str[i] == '\\')
                {
                  chunk = i;
                  break;
                }
            }
        }
      GROUP (chunk < len ? dxf + 2 : dxf);
      dxf_fputs_escaped (dat, str, chunk);
      str += chunk;
      len -= chunk;
    }
}

/* Like bit_embed_TU, but writes U+0080-U+00FF as \U+XXXX too, not as one
   raw byte: that byte is invalid UTF-8 in a r2007+ DXF, and another
   character (or half of one) in a r2000-r2004 DXF in an Asian codepage.
   (GH #1497) */
static char *
dxf_embed_TU (const BITCODE_TU restrict wstr)
{
  size_t len = 0, i;
  char *str, *d;
  if (!wstr)
    return NULL;
  while (wstr[len])
    len++;
  d = str = (char *)malloc ((7 * len) + 1);
  if (!str)
    return NULL;
  for (i = 0; i < len; i++)
    {
      if (wstr[i] < 0x80)
        *d++ = (char)wstr[i];
      else
        d += sprintf (d, "\\U+%04X", (unsigned)wstr[i]);
    }
  *d = '\0';
  return str;
}

static void
dxf_fixup_string (Bit_Chain *restrict dat, const char *restrict str,
                  const int opts, const int dxf)
{
  if (!dxf)
    return;
  if (str && *str)
    {
      if (opts && dxf_needs_cquote (str))
        {
          char *cstr, *ubuf;
          BITCODE_TU wstr;
          size_t emblen, qlen;

          // Roundtrip through UTF-16 first (this is where \U+ and \M+
          // get expanded, and where an invalid UTF-8 byte sequence left
          // by a decoder over-read gets flushed out into whatever code
          // units it decodes to), and only THEN caret-quote the result.
          // Quoting before this roundtrip is pointless: bit_embed_TU
          // re-emits every code point < 0x100 -- control bytes included
          // -- as a single raw byte, silently undoing any quoting done
          // beforehand.
          wstr = bit_utf8_to_TU ((char *)str, 0);
          ubuf = dxf_embed_TU (wstr);
          free (wstr);
          if (!ubuf)
            {
              LOG_ERROR ("Out of memory");
              return;
            }

          emblen = strlen (ubuf);
          cstr = malloc ((2 * emblen) + 1);
          if (!cstr)
            {
              LOG_ERROR ("Out of memory");
              free (ubuf);
              return;
            }
          qlen = strlen (cquote (cstr, (2 * emblen) + 1, ubuf));
          free (ubuf);
          if (qlen > 250)
            LOG_TRACE ("Split overlong string");
          dxf_write_chunked (dat, cstr, qlen, dxf);
          free (cstr);
        }
      else // TFF, or an opts=1 string clean enough to need no quoting
        dxf_write_chunked (dat, str, strlen (str), dxf);
    }
  else
    fprintf (dat->fh, "%3d\r\n\r\n", dxf);
}

/* A UTF-16 string (from a R2007+ source). The DXF before R2007 has the text
   in the $DWGCODEPAGE, so write all non-ASCII characters as \U+XXXX there,
   which is valid for every code page. */
static void
dxf_fixup_TU (Bit_Chain *restrict dat, const BITCODE_TU restrict wstr,
              const int dxf)
{
  char *u8;
  if (!dxf)
    return;
  u8 = bit_TU_to_utf8 (wstr);
  if (u8 && dat->version < R_2007)
    {
      bool nonascii = false;
      for (const unsigned char *s = (const unsigned char *)u8; *s; s++)
        if (*s >= 0x80)
          {
            nonascii = true;
            break;
          }
      if (nonascii)
        {
          char *e = dxf_embed_TU (wstr);
          if (e)
            {
              dxf_fixup_string (dat, e, 1, dxf);
              free (e);
              free (u8);
              return;
            }
        }
    }
  dxf_fixup_string (dat, u8, 1, dxf);
  if (u8 && u8 != (char *)wstr)
    free (u8);
}

/* If the string starts with this ASCII char */
static bool
dxf_T_begins (const BITCODE_T restrict s, const char c)
{
  if (!s || !s->len)
    return false;
  return T_IS_TU (s) ? T_TU (s)[0] == (BITCODE_RS)c : s->str[0] == c;
}

/* The text of a string in the encoding of the DXF: UTF-8 since r2007, else
   in the dat->codepage, with all not representable chars as \U+XXXX.
   Free it with bit_free_T_utf8 (). */
static char *
dxf_T_to_text (const Bit_Chain *restrict dat, const BITCODE_T restrict s)
{
  if (dat->version >= R_2007)
    return bit_T_to_utf8 (s);
  if (T_IS_TU (s))
    {
      const BITCODE_TU wstr = T_TU (s);
      bool nonascii = false;
      for (BITCODE_TU w = wstr; *w; w++)
        if (*w >= 0x80)
          {
            nonascii = true;
            break;
          }
      // plain ASCII needs no codepage
      if (!nonascii)
        return bit_TU_to_utf8 (wstr);
      // without a codepage: \U+XXXX is valid for every codepage
      if (dat->codepage == CP_UTF8)
        return dxf_embed_TU (wstr);
    }
  return bit_T_to_TV (s, dat->codepage);
}

/* A string of any encoding. */
static void
dxf_fixup_T (Bit_Chain *restrict dat, const BITCODE_T restrict s,
             const int dxf)
{
  char *str;
  if (!dxf)
    return;
  str = dxf_T_to_text (dat, s);
  // The quoting needs UTF-8, it writes all non-ASCII chars as \U+XXXX
  if (str && dat->version < R_2007 && dxf_needs_cquote (str))
    {
      bit_free_T_utf8 (str, s);
      str = bit_T_to_utf8 (s);
    }
  dxf_fixup_string (dat, str, 1, dxf);
  bit_free_T_utf8 (str, s);
}

/* Raw single-byte text in the given codepage, which is not a Dwg_String:
   EED, xdata, TF, names from the API. */
static void
dxf_fixup_TV (Bit_Chain *restrict dat, const char *restrict str,
              const BITCODE_RS codepage, const int dxf)
{
  if (!dxf)
    return;
  if (str && (dat->version >= R_2007 || dxf_needs_cquote (str)))
    {
      char *u8 = bit_TV_to_utf8 (str, codepage);
      dxf_fixup_string (dat, u8 ? u8 : str, 1, dxf);
      if (u8 && u8 != str)
        free (u8);
    }
  else if (!str || codepage == dat->codepage
           || !bit_TF_contains_high (str, strlen (str)))
    dxf_fixup_string (dat, str, 1, dxf);
  else // into the codepage of the DXF
    {
      BITCODE_T s = bit_TV_to_T (str, codepage);
      dxf_fixup_T (dat, s, dxf);
      free (s);
    }
}

static int
dxf_write_eed (Bit_Chain *restrict dat, const Dwg_Object_Object *restrict obj)
{
  int error = 0;
  Dwg_Data *dwg = obj->dwg;
  for (BITCODE_BL i = 0; i < obj->num_eed; i++)
    {
      const Dwg_Eed *_obj = &obj->eed[i];
      if (_obj->size && dat->from_version >= R_13b1)
        {
          // name of APPID
          Dwg_Object *appid = dwg_resolve_handle (dwg, _obj->handle.value);
          if (appid && appid->fixedtype == DWG_TYPE_APPID)
            VALUE_T (appid->tio.object->tio.APPID->name, 1001)
          else
            VALUE_TFF ("ACAD", 1001);
        }
      if (_obj->data)
        {
          const Dwg_Eed_Data *data = _obj->data;
          const int dxf = data->code + 1000;
          switch (data->code)
            {
            case 0:
              if (!data->u.eed_0.length)
                fprintf (dat->fh, "1000\r\n\r\n");
              else if (data->u.eed_0.is_tu)
                VALUE_TEXT_TU ((BITCODE_TU)data->u.eed_0_r2007.string, 1000)
              else
                VALUE_TEXT (data->u.eed_0.string, 1000)
              break;
            case 1:
              // r11/r12: the appid index. Emitted as the 1001 app name;
              // the APPID handle only exists r13+
              if (dat->from_version < R_13b1)
                {
                  Dwg_Object *appid = NULL;
                  Dwg_Object *ctrl
                      = dwg_get_first_object (dwg, DWG_TYPE_APPID_CONTROL);
                  if (ctrl && ctrl->tio.object)
                    {
                      Dwg_Object_APPID_CONTROL *_c
                          = ctrl->tio.object->tio.APPID_CONTROL;
                      if (_c->entries
                          && data->u.eed_1.appid_index < _c->num_entries
                          && _c->entries[data->u.eed_1.appid_index])
                        appid = dwg_resolve_handle (
                            dwg, _c->entries[data->u.eed_1.appid_index]
                                     ->absolute_ref);
                    }
                  if (appid && appid->fixedtype == DWG_TYPE_APPID)
                    VALUE_T (appid->tio.object->tio.APPID->name, 1001)
                  else
                    VALUE_TFF ("ACAD", 1001);
                }
              break;
            case 2:
              if (data->u.eed_2.close)
                VALUE_TFF ("}", 1002)
              else
                VALUE_TFF ("{", 1002)
              break;
            case 3:
              {
                // 1003 is the layer NAME
                Dwg_Object *layer
                    = dwg_resolve_handle (dwg, data->u.eed_3.layer);
                char *lname = NULL;
                int isnew = 0;
                if (layer && layer->tio.object
                    && layer->fixedtype == DWG_TYPE_LAYER)
                  dwg_dynapi_entity_utf8text (layer->tio.object->tio.LAYER,
                                              layer->name, "name", &lname,
                                              &isnew, NULL);
                if (lname && *lname)
                  {
                    VALUE_TEXT_U8 (lname, dxf);
                    if (isnew)
                      free (lname);
                  }
                else
                  {
                    if (isnew)
                      free (lname);
                    GROUP (dxf);
                    fprintf (dat->fh, "\r\n");
                  }
                break;
              }
            case 4:
              VALUE_BINARY (data->u.eed_4.data, data->u.eed_4.length, dxf);
              break;
            case 5:
              VALUE_H (data->u.eed_5.entity, dxf);
              break; // not in DXF
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
              VALUE_3BD (data->u.eed_10.point, dxf);
              break;
            case 40:
            case 41:
            case 42:
              VALUE_RD (data->u.eed_40.real, dxf);
              break;
            case 70:
              /* 1070 is a signed int16, and dxf_format() already says so
                 ("%6i"). The field is unsigned, so without the cast every
                 negative is zero-extended and printed as its unsigned
                 complement: -6700 comes out as 58836. */
              VALUE_RSd ((int16_t)data->u.eed_70.rs, dxf);
              break;
            case 71:
              /* likewise 1071, a signed int32 */
              VALUE_RLd ((int32_t)data->u.eed_71.rl, dxf);
              break;
            default: // no value: the format might be a string
              LOG_WARN ("Unknown EED code %d skipped", data->code);
            }
        }
    }
  return error;
}

/* If the name contains "$0$"
 */
bool
dxf_is_xrefdep_name (Bit_Chain *restrict dat, const BITCODE_T name)
{
  if (T_IS_TU (name))
    {
      BITCODE_TU wstr = T_TU (name);
      // Always convert to UTF-8 first. The "$0$" marker is ASCII and cannot
      // collide with UTF-8 continuation bytes, so this matches the previous
      // native wcsstr() path on all platforms.  GH #655.
      bool result;
      char *u8 = bit_TU_to_utf8 (wstr);
      if (u8 && *u8 && strstr (&u8[1], "$0$"))
        result = true;
      else
        result = false;
      if (u8)
        free (u8);
      return result;
    }
  else
    {
      if (!bit_empty_T (name) && strstr (&name->str[1], "$0$"))
        return true;
      else
        return false;
    }
}

/* Whether the entity is in paper space, DXF 67 1. entmode 1 entities are,
   and entities with entmode 0 owned by the paper space block record (as in
   r2004+, or the BLOCK and ENDBLK of it). The ATTRIB, VERTEX and SEQEND are
   owned by their INSERT or POLYLINE, so they follow it. Compare the owners
   by handle: the refs need not be the same. Also in the plugins. */
int
dxf_is_paperspace (const Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  const Dwg_Object_Entity *ent = obj->tio.entity;
  const Dwg_Object_Ref *ps;
  const Dwg_Object *owner;
  BITCODE_RLL owner_ref;

  if (obj->supertype != DWG_SUPERTYPE_ENTITY || !ent)
    return 0;
  if (ent->entmode == 1)
    return 1;
  if (ent->entmode != 0 || !ent->ownerhandle
      || !ent->ownerhandle->absolute_ref)
    return 0;
  owner_ref = ent->ownerhandle->absolute_ref;
  ps = dwg_paper_space_ref (dwg);
  if (ps && ps->absolute_ref == owner_ref)
    return 1;
  if (!(is_attrib_vertex (obj->fixedtype)
        || obj->fixedtype == DWG_TYPE_SEQEND))
    return 0;
  owner = dwg_resolve_handle_silent (dwg, owner_ref);
  if (!owner || owner == obj || owner->supertype != DWG_SUPERTYPE_ENTITY
      || !owner->tio.entity || !is_insert_polyline (owner->fixedtype))
    return 0;
  if (owner->tio.entity->entmode == 1)
    return 1;
  return owner->tio.entity->entmode == 0 && owner->tio.entity->ownerhandle
         && ps
         && owner->tio.entity->ownerhandle->absolute_ref == ps->absolute_ref;
}

/* Layer names with active dependent xref have a name like "REF|name",
   or "REF|REFNAME$0$name" name.
   Otherwise we get Layer name with vertical bar is not marked dependent
   (gh44-error_2013)
 */
bool
dxf_has_xrefdep_vertbar (Bit_Chain *restrict dat, const BITCODE_T name)
{
  if (T_IS_TU (name))
    {
      BITCODE_TU wstr = T_TU (name);
      // Always convert to UTF-8 first. The "|" marker is ASCII and cannot
      // collide with UTF-8 continuation bytes, so this matches the previous
      // native wcschr() path on all platforms.  GH #655.
      bool result;
      char *u8 = bit_TU_to_utf8 (wstr);
      if (u8 && *u8 && strchr (&u8[1], '|'))
        result = true;
      else
        result = false;
      if (u8)
        free (u8);
      return result;
    }
  else
    {
      if (!bit_empty_T (name) && strchr (&name->str[1], '|'))
        return true;
      else
        return false;
    }
}

bool
dxf_has_STYLE_eed (Bit_Chain *restrict dat,
                   const Dwg_Object_Object *restrict obj)
{
  bool result = false;
  // bool has_acadappid = false;
  Dwg_Data *dwg = obj->dwg;
  for (BITCODE_BL i = 0; i < obj->num_eed; i++)
    {
      const Dwg_Eed *_obj = &obj->eed[i];
      if (_obj->size)
        {
          // check for APPID ACAD and first data to be a string 0. TODO 2nd to
          // be 71
          Dwg_Object *appid = dwg_resolve_handle (dwg, _obj->handle.value);
          if (appid && appid->fixedtype == DWG_TYPE_APPID
              && bit_eq_T (appid->tio.object->tio.APPID->name, "ACAD"))
            {
              // has_acadappid = true;
              if (_obj->data && _obj->data->code == 0)
                return true;
            }
        }
    }
  return result;
}

/* The color of an entity which is a color book entry: its handle refers to a
   DBCOLOR object. AutoCAD writes the 24bit RGB as 420 and "BOOK$NAME" as 430
   instead of the handle. Sets rgb and the name, which is empty without a
   name, and returns true for a DBCOLOR with an RGB color. */
bool
dxf_book_color (Bit_Chain *restrict dat, const Dwg_Data *restrict dwg,
                const BITCODE_H ref, BITCODE_BL *restrict rgb,
                char *restrict name, const size_t size)
{
  const Dwg_Object *obj = ref ? dwg_ref_object ((Dwg_Data *)dwg, ref) : NULL;
  const Dwg_Color *color;
  BITCODE_T parts[2];
  int i;

  *name = '\0';
  if (!obj || obj->fixedtype != DWG_TYPE_DBCOLOR || !obj->tio.object
      || !obj->tio.object->tio.DBCOLOR)
    return false;
  color = &obj->tio.object->tio.DBCOLOR->color;
  if (color->method != 0xc2)
    return false;
  *rgb = color->rgb & 0x00ffffff;
  parts[0] = (color->flag & 2) ? color->book_name : NULL;
  parts[1] = (color->flag & 3) ? color->name : NULL;
  for (i = 0; i < 2; i++)
    {
      char *u8;
      if (!parts[i])
        continue;
      u8 = bit_T_to_utf8 (parts[i]);
      if (u8 && *u8)
        {
          if (*name)
            strncat (name, "$", size - strlen (name) - 1);
          strncat (name, u8, size - strlen (name) - 1);
        }
      bit_free_T_utf8 (u8, parts[i]);
    }
  return true;
}

GCC30_DIAG_IGNORE (-Wformat-nonliteral)
static int
dxf_write_xdata (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                 Dwg_Resbuf *restrict rbuf, BITCODE_BL size)
{
  Dwg_Resbuf *tmp;
  int i;

  while (rbuf)
    {
      const char *fmt;
      short type;
      int dxftype = rbuf->type;

      fmt = dxf_format (rbuf->type);
      type = dwg_resbuf_value_type (rbuf->type);
      dxftype = (rbuf->type > 1000 || obj->fixedtype == DWG_TYPE_XRECORD)
                    ? rbuf->type
                    : rbuf->type + 1000;
      if (obj->fixedtype == DWG_TYPE_XRECORD && dxftype >= 80 && dxftype < 90)
        {
          fmt = "(unknown code)";
          type = DWG_VT_INVALID;
        }

      if (strEQc (fmt, "(unknown code)"))
        {
          if (type == DWG_VT_INVALID)
            {
              LOG_WARN ("Invalid xdata code %d", dxftype);
            }
          else
            {
              LOG_WARN ("Unknown xdata code %d => %d", dxftype,
                        (BITCODE_BL)type);
            }
        }

      tmp = rbuf->nextrb;
      switch (type)
        {
        case DWG_VT_STRING:
          if (rbuf->value.str.is_tu) // in the width it is stored in
            {
              VALUE_TEXT_TU (rbuf->value.str.u.wdata, dxftype);
            }
          else
            {
              VALUE_TEXT (rbuf->value.str.u.data, dxftype);
            }
          break;
        case DWG_VT_REAL:
          VALUE_RD (rbuf->value.dbl, dxftype);
          break;
        case DWG_VT_BOOL:
        case DWG_VT_INT8:
          VALUE_RC (rbuf->value.i8, dxftype);
          break;
        case DWG_VT_INT16:
          VALUE_RSd (rbuf->value.i16, dxftype);
          break;
        case DWG_VT_INT32:
          VALUE_RLd (rbuf->value.i32, dxftype);
          break;
        case DWG_VT_INT64:
          VALUE_RLLd (rbuf->value.i64, dxftype);
          break;
        case DWG_VT_POINT3D:
          VALUE_RD (rbuf->value.pt[0], dxftype);
          VALUE_RD (rbuf->value.pt[1], dxftype + 10);
          VALUE_RD (rbuf->value.pt[2], dxftype + 20);
          break;
        case DWG_VT_BINARY:
          VALUE_BINARY (rbuf->value.str.u.data, rbuf->value.str.size, dxftype);
          break;
        case DWG_VT_HANDLE:
        case DWG_VT_OBJECTID:
          fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxftype,
                   rbuf->value.absref);
          break;
        case DWG_VT_INVALID:
          break; // skip
        default:
          fprintf (dat->fh, "%3i\r\n\r\n", dxftype);
          break;
        }
      rbuf = tmp;
    }
  return 0;
}

/* A proxy made from a DXF (from_dxf) holds the DXF groups of its object,
   not the DWG data of the class. Write the object back as it was, by the
   DXF name of its class: as ACAD_PROXY_OBJECT with this data nobody could
   read it.
 */
static int
dxf_proxy_from_dxf (Bit_Chain *restrict dat, const Dwg_Object *restrict obj)
{
  const Dwg_Data *dwg = obj->parent;
  const bool is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;
  const BITCODE_BL class_id
      = is_entity ? obj->tio.entity->tio.PROXY_ENTITY->class_id
                  : obj->tio.object->tio.PROXY_OBJECT->class_id;
  const Dwg_Class *klass;
  Dwg_Resbuf *rbuf, *rb;
  BITCODE_BL vcount;
  int error = 0;

  if (class_id < 500 || class_id - 500 >= dwg->num_classes)
    return DWG_ERR_UNHANDLEDCLASS;
  klass = &dwg->dwg_class[class_id - 500];
  if (!klass->dxfname || !*klass->dxfname)
    return DWG_ERR_UNHANDLEDCLASS;
  rbuf = dwg_decode_proxy_dxf (obj, &error);
  if (error)
    return DWG_ERR_UNHANDLEDCLASS;

  LOG_INFO ("%s %s from the DXF proxy\n", is_entity ? "Entity" : "Object",
            klass->dxfname);
  fprintf (dat->fh, "  0\r\n%s\r\n", klass->dxfname);
  if (!obj->handle.value)
    dxf_fixup_zero_handle (obj);
  fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", 5, obj->handle.value);
  if (is_entity)
    error |= dxf_common_entity_handle_data (dat, obj);
  else
    {
      _XDICOBJHANDLE (3);
      _REACTORS (4);
      VALUE_HANDLE (obj->tio.object->ownerhandle, ownerhandle, 3, 330);
    }
  for (rb = rbuf; rb; rb = rb->nextrb)
    {
      const int dxf = rb->type;
      switch (dwg_proxy_dxf_value_type (rb->type))
        {
        case DWG_VT_STRING:
          if (rb->value.str.is_tu) // in the width it is stored in
            {
              VALUE_TEXT_TU (rb->value.str.u.wdata, dxf);
            }
          else
            {
              VALUE_TEXT (rb->value.str.u.data, dxf);
            }
          break;
        case DWG_VT_REAL:
          VALUE_RD (rb->value.dbl, dxf);
          break;
        case DWG_VT_BOOL:
        case DWG_VT_INT8:
          VALUE_RC (rb->value.i8, dxf);
          break;
        case DWG_VT_INT16:
          VALUE_RSd (rb->value.i16, dxf);
          break;
        case DWG_VT_INT32:
          VALUE_RLd (rb->value.i32, dxf);
          break;
        case DWG_VT_INT64:
          VALUE_RLLd (rb->value.i64, dxf);
          break;
        case DWG_VT_POINT3D:
          VALUE_RD (rb->value.pt[0], dxf);
          VALUE_RD (rb->value.pt[1], dxf + 10);
          VALUE_RD (rb->value.pt[2], dxf + 20);
          break;
        case DWG_VT_BINARY:
          VALUE_BINARY (rb->value.str.u.data, rb->value.str.size, dxf);
          break;
        case DWG_VT_HANDLE:
        case DWG_VT_OBJECTID:
          fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxf, rb->value.absref);
          break;
        case DWG_VT_INVALID:
        default:
          break;
        }
    }
  dwg_free_proxy_dxf (rbuf);
  error |= dxf_write_eed (dat, obj->tio.object);
  return error;
}

// r2000+ converts STANDARD to Standard, BYLAYER to ByLayer, BYBLOCK to ByBlock
static void
dxf_cvt_tablerecord (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                     const BITCODE_T restrict s, const int dxf)
{
  if (obj && obj->supertype == DWG_SUPERTYPE_OBJECT && s != NULL)
    {
      char *text = dxf_T_to_text (dat, s);
      const char *value = text ? text : "";
      if (dat->from_version >= R_2000 && dat->version < R_2000)
        { // upcase. convert the other way round, from newer to older
          if (strEQc (value, "Standard"))
            fprintf (dat->fh, "%3i\r\nSTANDARD\r\n", dxf);
          else if (strEQc (value, "ByLayer"))
            fprintf (dat->fh, "%3i\r\nBYLAYER\r\n", dxf);
          else if (strEQc (value, "ByBlock"))
            fprintf (dat->fh, "%3i\r\nBYBLOCK\r\n", dxf);
          else if (strEQc (value, "*Active"))
            fprintf (dat->fh, "%3i\r\n*ACTIVE\r\n", dxf);
          else
            fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, value);
        }
      else
        { // downcase some standard names, only when converting from
          // pre-R2000. A newer drawing may really have "STANDARD".
          if (dat->from_version && dat->from_version < R_2000
              && dat->version >= R_2000 && strEQc (value, "STANDARD"))
            fprintf (dat->fh, "%3i\r\nStandard\r\n", dxf);
          else if (dat->from_version && dat->from_version < R_2000
                   && dat->version >= R_2000 && strEQc (value, "BYLAYER"))
            fprintf (dat->fh, "%3i\r\nByLayer\r\n", dxf);
          else if (dat->from_version && dat->from_version < R_2000
                   && dat->version >= R_2000 && strEQc (value, "BYBLOCK"))
            fprintf (dat->fh, "%3i\r\nByBlock\r\n", dxf);
          else if (dat->from_version && dat->from_version < R_2000
                   && dat->version >= R_2000 && strEQc (value, "*ACTIVE"))
            fprintf (dat->fh, "%3i\r\n*Active\r\n", dxf);
          else
            fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, value);
        }
      bit_free_T_utf8 (text, s);
    }
  else
    {
      fprintf (dat->fh, "%3i\r\n\r\n", dxf);
    }
}

/* mspace and pspace blocks are named $MODEL_SPACE / $PAPER_SPACE in pre-r13
   DXF, and *Model_Space / *Paper_Space in r13+ DXF.
   The name depends on the DXF version being written, not on where the
   drawing came from.  Accept the DWG forms *MODEL_SPACE / *PAPER_SPACE
   (pre-r13) as well.
   TODO: Better use proper EXTNAMES
 */
static void
dxf_cvt_blockname (Bit_Chain *restrict dat, const BITCODE_T restrict s,
                   const int dxf)
{
  static int gensym = 0;
  char *name = dxf_T_to_text (dat, s);
  if (!name || !*name)
    {
      fprintf (dat->fh, "%3i\r\n*U%i\r\n", dxf, gensym++);
      bit_free_T_utf8 (name, s);
      return;
    }
  if (dat->version < R_13b1) // pre-r13 DXF
    {
      if (strEQc (name, "$MODEL_SPACE") || strEQc (name, "*MODEL_SPACE")
          || strEQc (name, "*Model_Space"))
        fprintf (dat->fh, "%3i\r\n$MODEL_SPACE\r\n", dxf);
      else if (strEQc (name, "$PAPER_SPACE") || strEQc (name, "*PAPER_SPACE")
               || strEQc (name, "*Paper_Space"))
        fprintf (dat->fh, "%3i\r\n$PAPER_SPACE\r\n", dxf);
      else if (strlen (name) >= 12
               && (!memcmp (name, "*Paper_Space", 12)
                   || !memcmp (name, "$PAPER_SPACE", 12)))
        fprintf (dat->fh, "%3i\r\n$PAPER_SPACE%s\r\n", dxf, &name[12]);
      else
        fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, name);
    }
  else // r13+ DXF
    {
      if (strEQc (name, "$MODEL_SPACE") || strEQc (name, "*MODEL_SPACE"))
        fprintf (dat->fh, "%3i\r\n*Model_Space\r\n", dxf);
      else if (strEQc (name, "$PAPER_SPACE") || strEQc (name, "*PAPER_SPACE"))
        fprintf (dat->fh, "%3i\r\n*Paper_Space\r\n", dxf);
      else if (strlen (name) >= 12
               && (!memcmp (name, "$PAPER_SPACE", 12)
                   || !memcmp (name, "*PAPER_SPACE", 12)))
        fprintf (dat->fh, "%3i\r\n*Paper_Space%s\r\n", dxf, &name[12]);
      else
        fprintf (dat->fh, "%3i\r\n%s\r\n", dxf, name);
    }
  bit_free_T_utf8 (name, s);
}

#define START_OBJECT_HANDLE_STREAM

// Handle 5 written here first
#define COMMON_TABLE_CONTROL_FLAGS                                            \
  if (ctrl)                                                                   \
    {                                                                         \
      SINCE (R_13b1)                                                          \
      {                                                                       \
        VALUE_H (ctrl->handle.value, 5);                                      \
        _XDICOBJHANDLE (3);                                                   \
        _REACTORS (4);                                                        \
      }                                                                       \
      SINCE (R_14)                                                            \
      {                                                                       \
        VALUE_HANDLE (ctrl->tio.object->ownerhandle, ownerhandle, 3, 330);    \
      }                                                                       \
    }                                                                         \
  SINCE (R_13b1)                                                              \
  {                                                                           \
    VALUE_TVc ("AcDbSymbolTable", 100);                                       \
  }

// clang-format off
#define COMMON_TABLE_FLAGS(acdbname)                                          \
  SINCE (R_13b1)                                                              \
  {                                                                           \
    VALUE_TVc ("AcDbSymbolTableRecord", 100);                                 \
    VALUE_TVc ("AcDb" #acdbname "TableRecord", 100);                          \
  }                                                                           \
  if (strEQc (#acdbname, "Block") && dat->version >= R_13b1)                  \
    {                                                                         \
      Dwg_Object *blk = dwg_ref_object (                                      \
          dwg, ((Dwg_Object_BLOCK_HEADER *)_obj)->block_entity);              \
      /* a pre-R13 BLOCK has no numbered name, as *D1 */                      \
      if (blk && blk->fixedtype == DWG_TYPE_BLOCK                             \
          && dat->from_version >= R_13b1)                                     \
        {                                                                     \
          Dwg_Entity_BLOCK *_blk = blk->tio.entity->tio.BLOCK;                \
          VALUE_T (_blk->name, 2)                                             \
        }                                                                     \
      else if (_obj->name)                                                    \
        {                                                                     \
          VALUE_T (_obj->name, 2)                                             \
        }                                                                     \
      else                                                                    \
        VALUE_TVc ("*", 2)                                                    \
    } /* Empty name with xref shape names */                                  \
  else if (strEQc (#acdbname, "TextStyle") && _obj->flag & 1                  \
           && dxf_is_xrefdep_name (dat, _obj->name))                          \
    VALUE_TVc ("", 2)                                                         \
  else if (_obj->name)                                                        \
    dxf_cvt_tablerecord (dat, obj, _obj->name, 2);                            \
  else                                                                        \
    VALUE_TVc ("*", 2)                                                        \
  if (strEQc (#acdbname, "Layer") && dat->version >= R_2000)                  \
    { /* Mask off plotflag and linewt. */                                     \
      /* Don't keep bit 16 when not xrefdep like "XREF|name" */               \
      BITCODE_RC _flag = _obj->flag & ~0x3e0;                                 \
      if (_flag & 0x10 && !dxf_has_xrefdep_vertbar (dat, _obj->name))         \
        _flag &= ~0x10;                                                       \
      VALUE_RC (_flag, 70);                                                   \
    }                                                                         \
  else if (strEQc (#acdbname, "Block") && dat->version >= R_2000)             \
    /* skip 70 for AcDbBlockTableRecord here. done in AcDbBlockBegin */       \
    ;                                                                         \
  else                                                                        \
    { /* mask off 64, the loaded bit 6, since >= r13 */                       \
      SINCE (R_13b1)                                                          \
        _obj->flag &= ~64;                                                    \
      VALUE_RC (_obj->flag, 70);                                              \
    }
// clang-format on

// unused
#define LAYER_TABLE_FLAGS(acdbname)                                           \
  SINCE (R_13b1)                                                              \
  {                                                                           \
    VALUE_TVc ("AcDbSymbolTableRecord", 100);                                 \
    VALUE_TVc ("AcDb" #acdbname "TableRecord", 100);                          \
  }                                                                           \
  if (_obj->name)                                                             \
    dxf_cvt_tablerecord (dat, obj, _obj->name, 2);                            \
  FIELD_RS (flag, 70)

#ifdef DWG_PLUGIN_SPEC
#  include DWG_PLUGIN_SPEC
#else

#  ifndef DISABLE_DXF

#    include "dwg.spec"
#    include "dwg2.spec"

#  endif

#endif /* DWG_PLUGIN_SPEC */

#ifndef DISABLE_DXF
#  ifndef DWG_PLUGIN_SPEC

static int
new_encr_sat_data_line (Dwg_Entity_3DSOLID *restrict _obj, Bit_Chain *dest,
                        unsigned int i)
{
#    if 0
  if (i + 1 >= _obj->num_blocks)
  {
    _obj->encr_sat_data
        = realloc (_obj->encr_sat_data, (i + 2) * sizeof (char *));
    _obj->block_size
        = realloc (_obj->block_size, (i + 2) * sizeof (BITCODE_BL));
    _obj->num_blocks = i + 1;
  }
  // fresh, the dest buf is too large
  _obj->encr_sat_data[i] = calloc (dest->byte + 2, 1);
  // ensure proper eol, dxf out relies on that.
  bit_write_TF (dest, (BITCODE_TF) "\n\000", 2);
  memcpy (_obj->encr_sat_data[i], dest->chain, dest->byte);
  _obj->block_size[i] = dest->byte - 1; // dont count the final 0
  bit_set_position (dest, 0);
  i++;
#    endif
  // ensure proper eol, dxf out relies on that
  bit_write_TF (dest, (BITCODE_TF) "\n", 1);
  return i;
}

// TODO SAT_enum

// logical values are class-specific, and must be strings.
static const char *
SAT_boolean (const char *act_record, bool value)
{
  static int argc = 0;
  if (!strEQc (act_record, "varblendsplsur") && !strEQc (act_record, "face")
      && !strEQc (act_record, "bdy_geom"))
    argc = 0;

  if (strEQc (act_record, "sphere") || strEQc (act_record, "plane")
      || strEQc (act_record, "stripc") || strEQc (act_record, "torus"))
    return !value ? "forward_v" : "reverse_v";
  else if (strEQc (act_record, "spline") || strEQc (act_record, "edge")
           || strEQc (act_record, "meshsurf") || strEQc (act_record, "pcurve")
           || strEQc (act_record, "intcurve"))
    return !value ? "forward" : "reversed";
  else if (strEQc (act_record, "surfcur") || strEQc (act_record, "bldcur")
           || strEQc (act_record, "parcur") || strEQc (act_record, "projcur")
           || strEQc (act_record, "perspsil"))
    return !value ? "surf2" : "surf1";
  else if (strEQc (act_record, "sweepsur"))
    return !value ? "normal" : "angled";
  else if (strEQc (act_record, "var_cross_section"))
    return value ? "radius" : "no_radius";
  else if (strEQc (act_record, "var_radius"))
    return value ? "uncalibrated" : "calibrated";
  else if (strEQc (act_record, "wire"))
    return value ? "in" : "out";
  else if (strEQc (act_record, "adv_var_blend"))
    return !value ? "sharp" : "smooth";
  else if (strEQc (act_record, "attrib_fhlhead"))
    return !value ? "invalid" : "valid";
  else if (strEQc (act_record, "attrib_fhlplist")
           || strEQc (act_record, "attrib_fhl_slist"))
    return !value ? "invisible" : "visible";
  else if (strEQc (act_record, "bl_ent_ent") || strEQc (act_record, "bl_inst"))
    return !value ? "unset" : "set";

  // TODO orthosur undocumented
  // now the few classes with mult. locical args
  else if (strEQc (act_record, "face"))
    {
      if (!argc)
        {
          argc++;
          return !value ? "forward" : "reversed";
        }
      else if (argc == 1)
        {
          argc++;
          return !value ? "single" : "double";
        }
      else
        {
          argc = 0;
          return !value ? "out" : "in";
        }
    }
  else if (strEQc (act_record, "varblendsplsur"))
    {
      if (!argc)
        {
          argc++;
          return !value ? "concave" : "convex";
        }
      else
        {
          argc = 0;
          return !value ? "rb_snapshot" : "rb_envelope";
        }
    }
  else if (strEQc (act_record, "attrib_var_blend"))
    {
      if (!argc)
        {
          argc++;
          return value ? "uncalibrated" : "calibrated";
        }
      else if (argc == 1)
        {
          argc++;
          return !value ? "one_radius" : "two_radii";
        }
      else
        {
          argc = 0;
          return !value ? "forward" : "reversed";
        }
    }
  else if (strEQc (act_record, "bdy_geom"))
    {
      if (!argc)
        {
          argc++;
          return value ? "non_cross" : "cross";
        }
      else
        {
          argc++;
          return !value ? "non_smooth" : "smooth";
        }
    }
  else
    return value ? "I" : "F";
}

/* Converts v2 SAB acis_data in-place to SAT v1 encr_sat_data[].
   Sets dxf_sab_converted to 1, denoting that encr_sat_data is NOT the
   encrypted acis_data anymore, rather the converted from SAB for DXF.
*/
EXPORT int
dwg_convert_SAB_to_SAT1 (Dwg_Entity_3DSOLID *restrict _obj)
{
  Bit_Chain dest = { 0 };
  Bit_Chain src = { 0 };
  unsigned int i = 0, num_blocks = 2;
  BITCODE_RC c;
  char *p = (char *)&_obj->acis_data[15];
  // char *end, *dest, *enddest;
  int64_t size;
  BITCODE_RL version, num_records, num_entities, has_history;
  // char *product_string, *acis_version, *date;
  BITCODE_RD num_mm_units, resabs, resnor;
  // Note that r2013+ has ASM data instead.
  // const char enddata[] = "\016\003End\016\002of\016\004ACIS\r\004data";
  // const char enddata1[] = "\016\003End\016\002of\016\003ASM\r\004data";
  int l = 0;
  int skip_hist = 0;
  char act_record[80] = { 0 };
  int error;
  // We need dwg->header.version for the target ACIS version.
  const Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  const Dwg_Data *dwg = obj ? obj->parent : NULL;
  Dwg_Version_Type dwg_version = dwg ? dwg->header.version : R_2000;
  // Hack: For DXF dont write n the AcDs vs format. No history, no ASM, early
  // versions.
#    ifndef CAN_ACIS_IN_DS_DATA
  if (dwg_version >= R_2013)
    dwg_version = R_2004;
#    endif

  if (_obj->num_blocks)
    num_blocks = _obj->num_blocks;
  if (!_obj->block_size)
    _obj->block_size = (BITCODE_BL *)calloc (num_blocks, sizeof (BITCODE_BL));
  if (!_obj->encr_sat_data)
    _obj->encr_sat_data = (char **)calloc (num_blocks, sizeof (char *));

  _obj->_dxf_sab_converted = 1;
  if (!_obj->sab_size)
    _obj->sab_size = _obj->block_size[0];
  // end = &p[_obj->sab_size];

  if (!_obj->acis_data || _obj->sab_size < sizeof ("ACIS BinaryFile") - 1
      || memcmp (_obj->acis_data, "ACIS BinaryFile", 15))
    {
      LOG_ERROR ("acis_data is not a SAB 2 'ACIS BinaryFile'");
      _obj->num_blocks = 0;
      _obj->encr_sat_data[0] = NULL;
      return 1;
    }
  // dest = &_obj->encr_sat_data[0][0];
  // enddest = &dest[size];
  bit_chain_alloc (&dest);
  src.chain = &_obj->acis_data[15];
  src.size = _obj->sab_size - 15;

// header only
#    define SAB_RD(key)                                                         \
    c = bit_read_RC (&src); /* 6 */                                           \
    LOG_HANDLE (#key " [%d] ", c);                                            \
    key = bit_read_RD (&src);                                                 \
    dest.byte += sprintf ((char *)&dest.chain[dest.byte], "%.17g ", key);     \
    LOG_TRACE ("%.17g ", key)
// record variant
#    define SAB_RD1()                                                           \
    {                                                                         \
      double f = bit_read_RD (&src);                                          \
      int s;                                                                  \
      if (dest.byte + 32 >= dest.size)                                        \
        bit_chain_alloc (&dest);                                              \
      if (l + 26 > 255)                                                       \
        {                                                                     \
          bit_write_TF (&dest, (BITCODE_TF) "\n", 1);                         \
          LOG_TRACE ("Split overlong SAT line\n");                            \
          l = 0;                                                              \
        }                                                                     \
      s = sprintf ((char *)&dest.chain[dest.byte], "%.17g ", f);                 \
      dest.byte += s;                                                         \
      l += s;                                                                 \
      LOG_TRACE ("%.17g ", f);                                                   \
    }
// key is ignored here. header only
#    define SAB_T(key)                                                          \
    {                                                                         \
      unsigned len;                                                           \
      int s;                                                                  \
      c = bit_read_RC (&src);                                                 \
      LOG_HANDLE (#key " [%d] ", c);                                          \
      len = bit_read_RC (&src);                                               \
      if (src.byte + len > src.size)                                          \
        {                                                                     \
          LOG_ERROR ("Invalid SAB " #key " len=%u", len);                     \
          bit_chain_free (&dest);                                             \
          _obj->num_blocks = 0;                                               \
          _obj->encr_sat_data[0] = NULL;                                      \
          return 1;                                                           \
        }                                                                     \
      s = sprintf ((char *)&dest.chain[dest.byte], "%u ", len & 0xFF);        \
      dest.byte += s;                                                         \
      l += s;                                                                 \
      LOG_TRACE ("%u %.*s ", len, (int)len, &src.chain[src.byte]);            \
      bit_write_TF (&dest, &src.chain[src.byte], len);                        \
      bit_write_TF (&dest, (BITCODE_TF) " ", 1);                              \
      l += len + 1;                                                           \
      src.byte += len;                                                        \
    }
#    define SAB_TF(x)                                                           \
    if (l + sizeof (x) > 255)                                                 \
      {                                                                       \
        bit_write_TF (&dest, (BITCODE_TF) "\n", 1);                           \
        LOG_TRACE ("Split overlong SAT line\n");                              \
        l = 0;                                                                \
      }                                                                       \
    bit_write_TF (&dest, (BITCODE_TF)x, sizeof (x) - 1);                      \
    bit_write_TF (&dest, (BITCODE_TF) " ", 1);                                \
    l += sizeof (x);                                                          \
    LOG_TRACE ("%s ", x)
#    define SAB_TV(x)                                                           \
    if (l + strlen (x) > 255)                                                 \
      {                                                                       \
        bit_write_TF (&dest, (BITCODE_TF) "\n", 1);                           \
        LOG_TRACE ("Split overlong SAT line\n");                              \
        l = 0;                                                                \
      }                                                                       \
    bit_write_TF (&dest, (BITCODE_TF)x, strlen (x));                          \
    bit_write_TF (&dest, (BITCODE_TF) " ", 1);                                \
    l += ((strlen (x) + 1) & 0xFFFFFFFF);                                     \
    LOG_TRACE ("%s ", x)

  // create the two vectors encr_sat_data[] and block_size[] on the fly from
  // the SAB http://paulbourke.net/dataformats/sat/sat.pdf
  /* ACIS BinaryFile [64 81 6x0[ [2 7x0]
     "\a\020Autodesk AutoCAD\a\024ASM 223.0.1.1930 OSX\a\030Mon Jun 18 11:09:32
     2018\006" 6x0 16 63 "\006\215\355\265\240\367ư>"
     "\006\273\275\327\331\337|\333= "\r\tasmheader"
     \f\377\377\377\377\004\377\377\377\377\a\f223.0.1.1930\021 \r\004body
     \f\377\377\377\377\004\377\377\377\377\f\377\377\377\377\f\002"
   */
  version = bit_read_RL (&src);
  num_records = bit_read_RL (&src);  // if 0 until end marker. total
  num_entities = bit_read_RL (&src); // named top in the ACIS docs
  has_history = bit_read_RL (&src);  // named as flags in the ACIS docs
  LOG_TRACE ("%d %d %d %d \n", version, num_records, num_entities,
             has_history);
#    ifndef CAN_ACIS_HISTORY
  if (dwg_version < R_2010)
    has_history = 0; // FIXME: need to delete all
                     // persubent-acadSolidHistory-attrib lines then.
#    endif
  if (dwg_version >= R_2013)
    version = 21800;
  else if (dwg_version >= R_2010)
    version = 21500;
  else if (dwg_version >= R_2007)
    version = 21200;
  else if (dwg_version >= R_2004)
    version = 20800;
  else if (dwg_version >= R_2000)
    version = 400;
  else if (dwg_version < R_2000)
    version = 106;
  dest.byte += sprintf ((char *)dest.chain, "%d %d %d %d ", version,
                        num_records, num_entities, has_history);
  LOG_TRACE ("=> %d %d %d %d \n", version, num_records, num_entities,
             has_history);
  i = new_encr_sat_data_line (_obj, &dest, i);

  SAB_T (product_string)
  SAB_T (acis_version)
  SAB_T (date)
  i = new_encr_sat_data_line (_obj, &dest, i);
  LOG_TRACE ("\n");

  SAB_RD (num_mm_units);
  SAB_RD (resabs);
  SAB_RD (resnor);
  i = new_encr_sat_data_line (_obj, &dest, i);
  LOG_TRACE ("\n");

  c = bit_read_RC (&src); // type tag
  while (src.byte < src.size)
    {
      LOG_HANDLE ("[%d] ", c);
      switch (c)
        {
        // check size, realloc encr_sat_data[i], set dest
        case 17: //  # end of record
          if (dest.byte + 2 >= dest.size)
            bit_chain_alloc (&dest);
          if (skip_hist && !has_history)
            {
              // delete any persubent-acadSolidHistory-attrib line
              char *s = strrchr ((char *)dest.chain, '#');
              int diff = s ? (char *)&dest.chain[dest.byte] - s : 0;
              if (diff > 0 && dest.chain[dest.byte - diff + 1] == '\n')
                {
                  dest.byte -= (diff - 2);
                }
              LOG_TRACE ("# --deleted--\n");
            }
          else
            {
              int s = sprintf ((char *)&dest.chain[dest.byte], "#\n");
              dest.byte += s;
              l += s;
              LOG_TRACE ("#\n");
            }
          // i = new_encr_sat_data_line (_obj, &dest, i);
          l = 0;
          skip_hist = 0;
          break;
        case 13: // ident
          _obj->encr_sat_data[i] = (char *)dest.chain;
          // fallthru
        case 7:  // char len
        case 14: // subident
          {
            int len = bit_read_RC (&src);
            if (len == 0 || src.byte + len > src.size)
              {
                LOG_ERROR ("Invalid SAB len=%d [RC]", len);
                bit_chain_free (&dest);
                _obj->num_blocks = 0;
                _obj->encr_sat_data[0] = NULL;
                return 1;
              }
            if (dest.byte + len + 4 >= dest.size)
              bit_chain_alloc (&dest);
            if (c == 7 && i < 3)
              {
                int s = sprintf ((char *)&dest.chain[dest.byte], "%d ", len);
                dest.byte += s;
                l += s;
                LOG_TRACE ("%d ", len);
              }
            LOG_TRACE ("%.*s%s", len, &src.chain[src.byte],
                       c == 14 ? "-" : " ");
#    ifndef CAN_ACIS_IN_DS_DATA
            // fixup End-of-ASM-data => End-of-ACIS-data if >= r2013
            // downconvert ASM (AcDs) to ACIS for DXF
            if (len == 3 && c == 14
                && !memcmp (&src.chain[src.byte], "ASM", 3))
              {
                LOG_TRACE ("=>ACIS-");
                skip_hist = 1;
                bit_write_TF (&dest, (BITCODE_TF) "ACIS", 4);
              }
            else
#    endif
              bit_write_TF (&dest, &src.chain[src.byte], len);
#    ifndef CAN_ACIS_HISTORY
            if (c == 14 && len == strlen ("acadSolidHistory")
                && !memcmp (&src.chain[src.byte], "acadSolidHistory", len))
              {
                skip_hist = 1; // skip the whole line
              }
#    endif
            if (c == 13 && len < 80)
              {
                memcpy (act_record, &src.chain[src.byte], len);
                // to find identifier-specific true/false strings
                act_record[len] = '\0';
              }
            // TODO Begin-of-ACIS-History-Data => new line
            // TODO End-of-ACIS-History-Section => new line
            // if (has_history && c == 13 && len = 4 && memBEGINc
            // (&src.chain[src.byte], "Data"))
            //  i = new_encr_sat_data_line (_obj, &dest, i);
            src.byte += len;
            if (c == 14)
              bit_write_TF (&dest, (BITCODE_TF) "-", 1);
            else
              bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l++;
            break;
          }
        case 8: // short len
          {
            BITCODE_RS len = bit_read_RS (&src);
            if (src.byte + len > src.size)
              {
                LOG_ERROR ("Invalid SAB");
                bit_chain_free (&dest);
                _obj->num_blocks = 0;
                _obj->encr_sat_data[0] = NULL;
                return 1;
              }
            if (dest.byte + len + 1 >= dest.size)
              bit_chain_alloc (&dest);
            LOG_TRACE ("%.*s%s", (int)len, &src.chain[src.byte], " ");
            bit_write_TF (&dest, &src.chain[src.byte], len);
            src.byte += len;
            bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l += len + 1;
            break;
          }
        case 9: // long len
          {
            BITCODE_RL len = bit_read_RL (&src);
            if (src.byte + len > src.size)
              {
                LOG_ERROR ("Invalid SAB");
                bit_chain_free (&dest);
                _obj->num_blocks = 0;
                _obj->encr_sat_data[0] = NULL;
                return 1;
              }
            if (dest.byte + len + 2 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + len > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            LOG_TRACE ("%.*s%s", (int)len, &src.chain[src.byte], " ");
            bit_write_TF (&dest, &src.chain[src.byte], len);
            src.byte += len;
            bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l += len + 1;
            break;
          }
        case 10: // 0 byte TRUE
          {
            const char *s = SAT_boolean (act_record, 1);
            SAB_TV (s);
          }
          break;
        case 11: // 0 byte FALSE
          {
            const char *s = SAT_boolean (act_record, 0);
            SAB_TV (s);
          }
          break;
        case 15: // 0 byte subtype start
          SAB_TF ("{");
          break;
        case 16: // 1 byte subtype end
          SAB_TF ("}");
          LOG_HANDLE ("[%c] ", src.chain[src.byte]);
          // src.byte++;
          break;
        case 2: // char constant
          {
            int s;
            int8_t ll = (int8_t)bit_read_RC (&src);
            if (l + 3 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            // "-128 " and the NUL
            if (dest.byte + 8 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "%" PRId8 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%" PRId8 " ", ll);
          }
          break;
        case 3: // short constant
          {
            int s;
            int16_t ll = (int16_t)bit_read_RS (&src);
            if (dest.byte + 8 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "%" PRId16 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%" PRId16 " ", ll);
          }
          break;
        case 4:  // long constant
        case 21: // enum value. See GH jmplonka/InventorLoader:Acis.py
          {
            int s;
            BITCODE_RLd ll = (BITCODE_RLd)bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "$%" PRId32 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("$%" PRId32 " ", ll);
          }
          break;
        case 5: // float constant
          {
            int s;
            float f = bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + 16 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            s = sprintf ((char *)&dest.chain[dest.byte], "%g ", (double)f);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%g ", (double)f);
          }
          break;
        case 12: // 4 byte pointer index
          {
            int s;
            BITCODE_RLd ll = (BITCODE_RLd)bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + 6 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            s = sprintf ((char *)&dest.chain[dest.byte], "$%" PRId32 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("$%" PRId32 " ", ll);
          }
          break;
        case 19: // 3x double-float position
        case 20: // 3x double-float vector
          SAB_RD1 ();
          SAB_RD1 ();
          // fallthru
        case 6: // 8 byte double-float, e.g. in the 2nd header line
          SAB_RD1 ();
          break;
        // case 22:  // U-V-Vector
        //   break;
        case 23: // int64
          {
            int s;
            int64_t i64 = (int64_t)bit_read_RLL (&src);
            if (dest.byte + 21 >= dest.size)
              bit_chain_alloc (&dest);
          again_23:
            if (l + 20 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            s = snprintf ((char *)&dest.chain[dest.byte],
                          dest.size - dest.byte, "$%" PRId64 " ", i64);
            if (dest.size - dest.byte == (long unsigned)s)
              {
                LOG_WARN ("Buffer overflow in dwg_convert_SAB_to_SAT1");
                bit_chain_alloc (&dest);
                goto again_23;
              }
            dest.byte += s;
            l += s;
            LOG_TRACE ("$%" PRId64 " ", i64);
          }
          break;
        default:
          LOG_ERROR ("Unknown SAB tag %d", c);
        }
      c = bit_read_RC (&src);
    }

  // if (c != 17) // last line didn't end with #, but End-of-ACIS-data or
  // End-of-ASM-data
  //   i = new_encr_sat_data_line (_obj, &dest, i);
  num_blocks = _obj->num_blocks = 1;
  // Nope, keep it. Teigha always adds it, ASM not.
  // if (strEQc((char*)&dest.chain[dest.byte-17], "End-of-ACIS-data "))
  //  dest.byte -= 17;
  bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
  size = (int64_t)dest.byte; // total size
  {
    size_t off = 0;
    while (size > 4096)
      { // chunks of 4096
        if (i >= num_blocks)
          {
            _obj->block_size = (BITCODE_BL *)realloc (
                _obj->block_size, (i + 2) * sizeof (BITCODE_BL));
            _obj->encr_sat_data = (char **)realloc (
                _obj->encr_sat_data, (i + 1) * sizeof (char **));
            num_blocks = i + 1;
          }
        _obj->encr_sat_data[i] = (char *)calloc (4096, 1);
        memcpy (_obj->encr_sat_data[i], &dest.chain[off], 4096);
        _obj->block_size[i] = 4096;
        LOG_TRACE ("block_size[%d] = 4096\n", i);
        i++;
        size -= 4096;
        off += 4096;
      }
    // and the smaller rest
    if (i >= num_blocks)
      {
        _obj->block_size = (BITCODE_BL *)realloc (
            _obj->block_size, (i + 2) * sizeof (BITCODE_BL));
        _obj->encr_sat_data = (char **)realloc (_obj->encr_sat_data,
                                                (i + 1) * sizeof (char **));
        num_blocks = i + 1;
      }
    _obj->encr_sat_data[i] = (char *)calloc (size + 1, 1); // shrink it
    memcpy (_obj->encr_sat_data[i], &dest.chain[off], size);
    _obj->block_size[i] = (BITCODE_BL)(size & 0xFFFFFFFF);
    LOG_TRACE ("block_size[%d] = %" PRId64 "\n", i, size);
  }
  bit_chain_free (&dest);
  LOG_TRACE ("\n");
  _obj->acis_empty = 0;
  _obj->version = 1; // conversion complete

  if (i + 2 >= num_blocks)
    _obj->block_size = (BITCODE_BL *)realloc (_obj->block_size,
                                              (i + 2) * sizeof (BITCODE_BL));
  // the final "smaller rest" block was written at index i without
  // incrementing i, so the count is i + 1 (block_size[num_blocks] == 0
  // terminator). Without the +1 the last block is dropped; for a small
  // single-block SAT that drops all data (num_blocks == 0) and produces an
  // empty, invalid ACIS body (ODA "General modeling failure").
  _obj->num_blocks = i + 1;
  _obj->block_size[i + 1] = 0;
  // free_3dsolid iterates i <= num_blocks (inclusive) and dereferences
  // encr_sat_data[num_blocks], so give it a matching NULL-terminated slot
  // (block_size[] above already has its 0 terminator at the same index).
  _obj->encr_sat_data
      = (char **)realloc (_obj->encr_sat_data, (i + 2) * sizeof (char *));
  if (_obj->encr_sat_data)
    _obj->encr_sat_data[i + 1] = NULL;
  return 0;
}

/* Add history_id for old version 1 SAT if there's one */
static void
dxf_check_history_id (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                      Dwg_Entity_3DSOLID *restrict _obj)
{
  if (!_obj->history_id || !_obj->history_id->absolute_ref)
    {
      Dwg_Data *dwg = obj->parent;
      Dwg_Handle *hdl = NULL;
      if (_obj->history_id)
        { /* Avoid NULL HDL */
          Dwg_Object *o = dwg_ref_object (dwg, _obj->history_id);
          if (o)
            hdl = &o->handle;
        }
      if (!hdl)
        /* FIXME Just take the first HISTORY_CLASS
           TODO Check HISTORY_CLASS.owner (2, 360) */
        hdl = dwg_find_first_type_handle (dwg, DWG_TYPE_ACSH_HISTORY_CLASS);
      if (hdl)
        {
          const BITCODE_RLL value = hdl->value;
          /* a decoded NULL handle belongs to the entity, not to the dwg */
          if (_obj->history_id && !_obj->history_id->handleref.is_global)
            free (_obj->history_id);
          _obj->history_id = dwg_add_handleref (dwg, 4, value, obj);
        }
      if (_obj->history_id)
        LOG_TRACE ("Empty %s.history_id => " FORMAT_REF "\n", obj->name,
                   ARGS_REF (_obj->history_id));
      else
        LOG_WARN ("Empty %s.history_id\n", obj->name);
    }
}

static int
dxf_3dsolid (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
             Dwg_Entity_3DSOLID *restrict _obj)
{
  BITCODE_BL i;
  int error = 0;

  COMMON_ENTITY_HANDLE_DATA; // dummy
  if (dwg_obj_get_sab (obj, NULL, NULL))
    {
      // since r2013 the SAB data is in the ACDSDATA section, with this handle
      if (dat->version >= R_2013)
        return error;
      // the ASM SAB cannot be converted to the SAT of the older versions
      if (_obj->sab_size >= 4 && !memcmp (_obj->acis_data, "ASM ", 4))
        {
          LOG_WARN ("%s.acis_data not written, the ASM SAB cannot be "
                    "converted to SAT",
                    obj->name);
          return error;
        }
    }
  FIELD_B0 (acis_empty, 290);
  if (!FIELD_VALUE (acis_empty))
    {
      FIELD_B (unknown, 0);
      if (FIELD_VALUE (version) == 2)
        {
          BITCODE_RC *acis_data;
          LOG_TRACE ("Convert SAB ACIS BinaryFile v2 to encrypted SAT v1\n");
          error |= dwg_convert_SAB_to_SAT1 (_obj);

          for (i = 0; i < FIELD_VALUE (num_blocks); i++)
            {
              // here idx is just local, always starting at 0. ignored
              int idx = 0;
              BITCODE_BL len = FIELD_VALUE (block_size[i]);
              char *ptr;
              if ((BITCODE_BLd)len < 0)
                {
                  LOG_ERROR ("Invalid %s.block_size[%u] " FORMAT_BL, obj->name,
                             (unsigned)i, len);
                  return DWG_ERR_VALUEOUTOFBOUNDS;
                }
              ptr = dwg_encrypt_SAT1 (
                  len, (BITCODE_RC *)_obj->encr_sat_data[i], &idx);

              free (_obj->encr_sat_data[i]);
              _obj->encr_sat_data[i] = ptr;
            }
          _obj->version = 1; // conversion complete
        }
      FIELD_BS (version, 70); // always 1
      for (i = 0; i < FIELD_VALUE (num_blocks); i++)
        {
          char *s = FIELD_VALUE (encr_sat_data[i]);
          // FIXME
          // only DXF 1, always keep len <255
          // int len = _obj->_dxf_sab_converted ? FIELD_VALUE (block_size[i]) :
          // strlen (s);
          // the block is a string, an imported size may be larger
          int len = s && _obj->block_size
                        ? (int)strnlen (s, FIELD_VALUE (block_size[i]))
                        : 0;
          while (len > 0)
            {
              char *n = strchr (s, '\n');
              int l = len > 255 ? 255 : len;
              char *caret = strchr (s, '^');
              if (n && (n - s < len))
                {
                  l = n - s;
                }
              if (l)
                {
                  GROUP (1);
                  // replace "^" by "^ "
                  while (caret && caret < n)
                    {
                      int lc = caret - s;
                      fprintf (dat->fh, "%.*s^ ", lc, s);
                      lc++;
                      l -= lc;
                      len -= lc;
                      s += lc;
                      caret = l > 1 ? strchr (s, '^') : NULL;
                    }
                  if (l > 255)
                    LOG_ERROR ("Overlong SAT line \"%s\" len=%d", s, l);
                  if (s[l - 1] == '\r')
                    fprintf (dat->fh, "%.*s\n", l, s);
                  else
                    fprintf (dat->fh, "%.*s\r\n", l, s);
                  l++;
                  len -= l;
                  s += l;
                }
              else
                {
                  len--;
                  s++;
                }
            }
        }
    }
  dxf_check_history_id (dat, obj, _obj);
  // the rest is done in COMMON_3DSOLID in the spec.
  return error;
}

/* The ACIS of the sweep entity (path 0) or the path entity (path 1) of an
   ACSH_SWEEP_CLASS or ACSH_EXTRUSION_CLASS, as the 3DSOLID does. */
static int
acsh_dxf_acis (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
               const Dwg_Object_ACSH_SWEEP_CLASS *restrict _o, const int path)
{
  Dwg_Object fake = *obj;
  Dwg_Object_Entity ent;
  Dwg_Entity_3DSOLID tmp;
  int error;

  acsh_acis_copy (&tmp, _o, path);
  memset (&ent, 0, sizeof (ent));
  ent.tio._3DSOLID = (Dwg_Entity__3DSOLID *)&tmp;
  fake.supertype = DWG_SUPERTYPE_ENTITY;
  fake.tio.entity = &ent;
  error = dxf_3dsolid (dat, &fake, &tmp);
  acsh_acis_free_tmp (&tmp);
  return error;
}

/* Whether the CLASSES section skips this class. */
static int
dxf_class_skipped (const Bit_Chain *restrict dat,
                   const Dwg_Class *restrict klass)
{
  // some classes are now builtin
  return !klass->dxfname
         || (dat->version >= R_2004
             && (strEQc (klass->dxfname, "ACDBPLACEHOLDER")
                 || strEQc (klass->dxfname, "LAYOUT")));
}

/* The number of a class in the written CLASSES section, which skips some
   classes and numbers the rest from 500 on read. */
static BITCODE_BL
dxf_class_number (const Bit_Chain *restrict dat, const Dwg_Data *restrict dwg,
                  const BITCODE_BL type)
{
  BITCODE_BL j, num = 500;
  if (type < 500 || type - 500 >= dwg->num_classes)
    return type;
  for (j = 0; j < type - 500; j++)
    if (!dxf_class_skipped (dat, &dwg->dwg_class[j]))
      num++;
  return num;
}

/* Append bits, most significant first. */
static void
dxf_put_bits (unsigned char *restrict buffer, size_t *restrict pos,
              const unsigned value, const int nbits)
{
  int i;
  for (i = nbits - 1; i >= 0; i--, (*pos)++)
    if ((value >> i) & 1)
      buffer[*pos / 8] |= (unsigned char)(0x80 >> (*pos % 8));
}

/* The r2007+ data of a proxy entity ends with a string stream of its own,
   which ODA needs to read it: the TU "cn:" and the C++ class name, its size
   in bits as RS, and the has_strings bit. The data of an unknown class has
   none, its own has_strings bit is the last bit of its data. Returns the data
   with this stream appended and its size in bits, or NULL to keep the data. */
static unsigned char *
dxf_proxy_string_stream (const Bit_Chain *restrict dat,
                         const Dwg_Data *restrict dwg,
                         const Dwg_Class *restrict klass,
                         const unsigned char *restrict data,
                         const size_t numbits, size_t *restrict poutbits)
{
  char *name, *cppname;
  BITCODE_TU wname;
  size_t len, i, pos, sbits;
  unsigned char *out;

  if (!klass || !klass->cppname || dat->version < R_2007
      || dwg->header.from_version < R_2007)
    return NULL;
  cppname = bit_T_to_utf8 (klass->cppname);
  if (!cppname)
    return NULL;
  name = (char *)malloc (strlen (cppname) + 4);
  if (!name)
    {
      bit_free_T_utf8 (cppname, klass->cppname);
      return NULL;
    }
  strcpy (name, "cn:");
  strcat (name, cppname);
  bit_free_T_utf8 (cppname, klass->cppname);
  wname = bit_utf8_to_TU (name, 0);
  free (name);
  if (!wname)
    return NULL;
  len = bit_wcs2len (wname);
  // BS length, RS size
  sbits = (len < 256 ? 10 : 18) + len * 16;
  if (len > 0xffff || sbits > 0xffff)
    {
      free (wname);
      return NULL;
    }
  *poutbits = numbits + sbits + 16 + 1;
  out = (unsigned char *)calloc ((*poutbits + 7) / 8, 1);
  if (!out)
    {
      free (wname);
      return NULL;
    }
  memcpy (out, data, (numbits + 7) / 8);
  pos = numbits;
  if (len < 256)
    {
      dxf_put_bits (out, &pos, 1, 2);
      dxf_put_bits (out, &pos, (unsigned)len, 8);
    }
  else
    {
      dxf_put_bits (out, &pos, 0, 2);
      dxf_put_bits (out, &pos, (unsigned)len, 16);
    }
  for (i = 0; i < len; i++)
    {
      dxf_put_bits (out, &pos, wname[i] & 0xff, 8);
      dxf_put_bits (out, &pos, wname[i] >> 8, 8);
    }
  dxf_put_bits (out, &pos, (unsigned)(sbits & 0xff), 8);
  dxf_put_bits (out, &pos, (unsigned)(sbits >> 8), 8);
  dxf_put_bits (out, &pos, 1, 1);
  free (wname);
  return out;
}

/* Emit an ACAD_PROXY_ENTITY for a class we cannot parse: the record name,
 * the common entity data (including the proxy graphics in the preview,
 * groups 92/310), and the proxy class markers. ODA-based converters do the
 * same, so viewers draw the geometry even without the object enabler. */
static int
dxf_write_unknown_entity (Bit_Chain *restrict dat,
                          const Dwg_Object *restrict obj)
{
  const Dwg_Data *dwg = obj->parent;
  Dwg_Class *klass = NULL;
  int cidx = (int)obj->type - 500;
  int error = 0;

  if (cidx >= 0 && cidx < (int)dwg->num_classes)
    klass = &dwg->dwg_class[cidx];

  fprintf (dat->fh, "%3i\r\n%s\r\n", 0, "ACAD_PROXY_ENTITY");
  if (dat->version > R_11 || dwg->header_vars.HANDLING)
    {
      if (!obj->handle.value)
        dxf_fixup_zero_handle (obj);
      fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", 5, obj->handle.value);
    }
  error |= dxf_common_entity_handle_data (dat, obj);
  // The AcDbProxyEntity subclass: 90=498, 91=class id (500 + the class
  // index), 95=version, 70=0, then the graphics 92/310 and the data 93/310.
  fprintf (dat->fh, "%3i\r\n%s\r\n", 100, "AcDbProxyEntity");
  fprintf (dat->fh, "%3i\r\n%9li\r\n", 90, 498L);
  fprintf (dat->fh, "%3i\r\n%9li\r\n", 91,
           klass ? (long)dxf_class_number (dat, dwg, obj->type) : 0L);
  // Group 95 must be decimal: dxf_read_rl parses it decimal, a hex value
  // desyncs the reader.
  fprintf (dat->fh, "%3i\r\n%9li\r\n", 95,
           klass ? (long)((BITCODE_BL)klass->maint_version << 8
                          | (BITCODE_BL)klass->dwg_version)
                 : 0L);
  fprintf (dat->fh, "%3i\r\n%6i\r\n", 70, 0);
  if (obj->tio.entity->preview_exists && obj->tio.entity->preview
      && obj->tio.entity->preview_size)
    {
      fprintf (dat->fh, "%3i\r\n%9lu\r\n", 92,
               (unsigned long)obj->tio.entity->preview_size);
      VALUE_BINARY (obj->tio.entity->preview, obj->tio.entity->preview_size,
                    310);
    }
  // The class data bits (after the common entity data until the handle
  // stream), as the proxy data 93/310. The unknown_bits are the whole rest
  // of the object. Only its last partial byte is packed LSB-first, the data
  // has the unused bits of its last byte zeroed.
  // the bits from the start of the class data to the handle stream
  if (obj->unknown_bits
      && (size_t)obj->num_unknown_bits + obj->bitsize > (size_t)obj->size * 8)
    {
      const size_t numbits = (size_t)obj->num_unknown_bits + obj->bitsize
                             - (size_t)obj->size * 8;
      const size_t bytes = (numbits + 7) / 8;
      const size_t avail = (obj->num_unknown_bits + 7) / 8;
      if (bytes && bytes <= avail)
        {
          unsigned char *data = (unsigned char *)malloc (bytes);
          if (data)
            {
              size_t outbits = numbits;
              size_t outbytes = bytes;
              unsigned char *out;
              memcpy (data, obj->unknown_bits, bytes);
              if (bytes - 1 == obj->num_unknown_bits / 8
                  && obj->num_unknown_bits % 8)
                {
                  unsigned char b = data[bytes - 1], r = 0;
                  for (int k = 0; k < 8; k++)
                    r |= ((b >> k) & 1) << (7 - k);
                  data[bytes - 1] = r;
                }
              if (numbits % 8)
                data[bytes - 1] &= (unsigned char)(0xFF << (8 - numbits % 8));
              out = dxf_proxy_string_stream (dat, dwg, klass, data, numbits,
                                             &outbits);
              if (out)
                {
                  free (data);
                  data = out;
                  outbytes = (outbits + 7) / 8;
                }
              fprintf (dat->fh, "%3i\r\n%9lu\r\n", 93, (unsigned long)outbits);
              VALUE_BINARY (data, outbytes, 310);
              free (data);
            }
          // the object handle stream after the class data, as the proxy
          // object ids: 330 soft pointer, 340 hard pointer, 350 soft owner,
          // 360 hard owner
          {
            unsigned char *all = (unsigned char *)malloc (avail);
            if (all)
              {
                Bit_Chain hb;
                memset (&hb, 0, sizeof (hb));
                memcpy (all, obj->unknown_bits, avail);
                if (obj->num_unknown_bits % 8)
                  {
                    unsigned char b = all[avail - 1], r = 0;
                    for (int k = 0; k < 8; k++)
                      r |= ((b >> k) & 1) << (7 - k);
                    all[avail - 1] = r;
                  }
                hb.chain = all;
                hb.size = avail;
                hb.byte = numbits / 8;
                hb.bit = (unsigned char)(numbits % 8);
                hb.version = hb.from_version = dat->from_version;
                while (hb.byte * 8 + hb.bit < obj->num_unknown_bits)
                  {
                    Dwg_Handle h;
                    BITCODE_RLL absref;
                    int dxfcode;
                    if (bit_read_H (&hb, &h))
                      break;
                    switch (h.code)
                      {
                      case 2:
                        dxfcode = 350;
                        absref = h.value;
                        break;
                      case 3:
                        dxfcode = 360;
                        absref = h.value;
                        break;
                      case 5:
                        dxfcode = 340;
                        absref = h.value;
                        break;
                      case 6:
                        dxfcode = 330;
                        absref = obj->handle.value + 1;
                        break;
                      case 8:
                        dxfcode = 330;
                        absref = obj->handle.value - 1;
                        break;
                      case 10:
                        dxfcode = 330;
                        absref = obj->handle.value + h.value;
                        break;
                      case 12:
                        dxfcode = 330;
                        absref = obj->handle.value - h.value;
                        break;
                      default: // 4
                        dxfcode = 330;
                        absref = h.value;
                      }
                    fprintf (dat->fh, "%3i\r\n" FMT_H "\r\n", dxfcode,
                             (BITCODE_RLL)absref);
                  }
                free (all);
              }
          }
        }
    }
  fprintf (dat->fh, "%3i\r\n%9i\r\n", 94, 0);
  error |= dxf_write_eed (dat, obj->tio.object);
  return error;
}

/* returns 0 on success
 */
static int
dwg_dxf_variable_type (const Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                       Dwg_Object *restrict obj)
{
  int i;
  Dwg_Class *klass;
  int is_entity;

  i = obj->type - 500;
  if (i < 0 || i >= dwg->num_classes)
    return DWG_ERR_INVALIDTYPE;
  if (obj->fixedtype == DWG_TYPE_UNKNOWN_ENT)
    {
      // Emit an ACAD_PROXY_ENTITY: the common entity data (including the
      // proxy graphics) and the proxy class markers.
      return dxf_write_unknown_entity (dat, obj);
    }
  if (obj->fixedtype == DWG_TYPE_UNKNOWN_OBJ)
    return DWG_ERR_UNHANDLEDCLASS;

  klass = &dwg->dwg_class[i];
  if (!klass || !klass->dxfname)
    return DWG_ERR_INTERNALERROR;
  is_entity = dwg_class_is_entity (klass);
  // Only when converting a newer drawing. A R13/R14 drawing may have classes
  // of newer AutoCAD, which are kept.
  if (dat->version < R_2000 && dwg->header.from_version > dat->version)
    {
      // keep only: IMAGE, LWPOLYLINE, HATCH
      if (is_entity && strNE (klass->dxfname, "IMAGE")
          && strNEc (klass->dxfname, "LWPOLYLINE")
          && strNEc (klass->dxfname, "HATCH"))
        {
          LOG_WARN ("Skip %s", klass->dxfname);
          return DWG_ERR_UNHANDLEDCLASS;
        }
      // keep only: DICTIONARYVAR, MATERIAL, RASTERVARIABLES, IMAGEDEF,
      // IMAGEDEF_REACTOR, XRECORD, IDBUFFER
      else if (!is_entity && strNEc (klass->dxfname, "DICTIONARYVAR")
               && strNEc (klass->dxfname, "MATERIAL")
               && strNEc (klass->dxfname, "RASTERVARIABLES")
               && strNEc (klass->dxfname, "IDBUFFER")
               && strNEc (klass->dxfname, "IMAGEDEF")
               && strNEc (klass->dxfname, "IMAGEDEF_REACTOR")
               && strNEc (klass->dxfname, "XRECORD"))
        {
          LOG_WARN ("Skip %s", klass->dxfname);
          return DWG_ERR_UNHANDLEDCLASS;
        }
    }

    // if (!is_entity)
    //  fprintf(dat->fh, "  0\r\n%s\r\n", dxfname);

    // clang-format off
  #include "classes.inc"
  // clang-format on

  return DWG_ERR_UNHANDLEDCLASS;
}

/* process unsorted vertices until SEQEND. A pre-R13 target uses the vertex
   list if there is one, else the links. */
#    define decl_dxf_process_VERTEX(token)                                      \
    static int dxf_process_VERTEX_##token (Bit_Chain *restrict dat,           \
                                           const Dwg_Object *restrict obj,    \
                                           int *restrict i)                   \
    {                                                                         \
      int error = 0;                                                          \
      Dwg_Entity_POLYLINE_##token *_obj                                       \
        = obj->tio.entity->tio.POLYLINE_##token;                              \
      const int chain = dat->version < R_13b1                                 \
                            ? !(_obj->num_owned && _obj->vertex)              \
                            : (dat->version <= R_2000 && _obj->first_vertex   \
                               && _obj->last_vertex);                         \
      if (chain)                                                              \
      {                                                                       \
        Dwg_Object *last_vertex                                               \
            = _obj->last_vertex ? _obj->last_vertex->obj : NULL;              \
        Dwg_Object *o = _obj->first_vertex ? _obj->first_vertex->obj : NULL;  \
        if (!o || !last_vertex)                                               \
          return DWG_ERR_INVALIDHANDLE;                                       \
        if (o->fixedtype == DWG_TYPE_VERTEX_##token)                          \
          error |= dwg_dxf_VERTEX_##token (dat, o);                           \
        *i = *i + 1;                                                          \
        for (BITCODE_BL n = 0; o != last_vertex && n < obj->parent->num_objects; \
             n++)                                                             \
          {                                                                   \
            const Dwg_Object_Entity *ent                                      \
                = o->supertype == DWG_SUPERTYPE_ENTITY ? o->tio.entity : NULL; \
            Dwg_Object *next = NULL;                                          \
            if (ent && !ent->nolinks && ent->next_entity                      \
                && ent->next_entity->absolute_ref)                            \
              next = dwg_resolve_handle (obj->parent,                         \
                                         ent->next_entity->absolute_ref);     \
            if (!next)                                                        \
              next = dwg_next_object (o);                                     \
            o = next;                                                         \
            if (!o)                                                           \
              return DWG_ERR_INVALIDHANDLE;                                   \
            if (o->fixedtype == DWG_TYPE_SEQEND)                              \
              break;                                                          \
            if (strEQc (#token, "PFACE")                                      \
                && o->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE)                \
              {                                                               \
                error |= dwg_dxf_VERTEX_PFACE_FACE (dat, o);                  \
              }                                                               \
            else if (o->fixedtype == DWG_TYPE_VERTEX_##token)                 \
              {                                                               \
                error |= dwg_dxf_VERTEX_##token (dat, o);                     \
              }                                                               \
            *i = *i + 1;                                                      \
          }                                                                   \
        o = _obj->seqend ? _obj->seqend->obj : NULL;                          \
        if (o && o->fixedtype == DWG_TYPE_SEQEND)                             \
          error |= dwg_dxf_SEQEND (dat, o);                                   \
        *i = *i + 1;                                                          \
      }                                                                       \
      else                                                                    \
      {                                                                       \
        Dwg_Object *o;                                                        \
        for (BITCODE_BL j = 0; j < _obj->num_owned; j++)                      \
          {                                                                   \
            o = _obj->vertex && _obj->vertex[j] ? _obj->vertex[j]->obj        \
                                                : NULL;                       \
            if (strEQc (#token, "PFACE") && o                                 \
                && o->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE)                \
              {                                                               \
                error |= dwg_dxf_VERTEX_PFACE_FACE (dat, o);                  \
              }                                                               \
            else if (o && o->fixedtype == DWG_TYPE_VERTEX_##token)            \
              {                                                               \
                error |= dwg_dxf_VERTEX_##token (dat, o);                     \
              }                                                               \
          }                                                                   \
        o = _obj->seqend ? _obj->seqend->obj : NULL;                          \
        if (o && o->fixedtype == DWG_TYPE_SEQEND)                             \
          error |= dwg_dxf_SEQEND (dat, o);                                   \
        *i = *i + _obj->num_owned + 1;                                        \
      }                                                                       \
      return error;                                                           \
    }

// clang-format off
decl_dxf_process_VERTEX (2D)
decl_dxf_process_VERTEX (3D)
decl_dxf_process_VERTEX (MESH)
decl_dxf_process_VERTEX (PFACE)
// clang-format on

/* process if seqend before attribs. A pre-R13 target uses the attribs list
   if there is one. Follow the entity links to the last attrib. The SEQEND may
   lie between the attribs. Without links the next object is next. */
#    define decl_dxf_process_INSERT(token)                                      \
    static int dxf_process_##token (Bit_Chain *restrict dat,                  \
                                    const Dwg_Object *restrict obj,           \
                                    int *restrict i)                          \
    {                                                                         \
      int error = 0;                                                          \
      Dwg_Entity_##token *_obj = obj->tio.entity->tio.token;                  \
                                                                              \
      if (!_obj->has_attribs)                                                 \
        return 0;                                                             \
      if (dat->version < R_13b1 ? !(_obj->num_owned && _obj->attribs)         \
                                : (dat->version <= R_2000                     \
                                   && _obj->first_attrib                      \
                                   && _obj->last_attrib))                     \
      {                                                                       \
        Dwg_Object *last_attrib                                               \
            = _obj->last_attrib ? _obj->last_attrib->obj : NULL;              \
        Dwg_Object *o = _obj->first_attrib ? _obj->first_attrib->obj : NULL;  \
        /* the ATTRIBs of a pre-R13 drawing follow the INSERT without        \
           links, the caller writes them. Skipping one lost the first. */    \
        if ((!o || !last_attrib) && dat->from_version < R_13b1)               \
          return 0;                                                           \
        if (!o || !last_attrib)                                               \
          {                                                                   \
            error |= DWG_ERR_INVALIDHANDLE;                                   \
            goto attribs_seqend;                                              \
          }                                                                   \
        if (o->fixedtype == DWG_TYPE_ATTRIB)                                  \
          error |= dwg_dxf_ATTRIB (dat, o);                                   \
        *i = *i + 1;                                                          \
        for (BITCODE_BL n = 0; o != last_attrib && n < obj->parent->num_objects; \
             n++)                                                             \
          {                                                                   \
            const Dwg_Object_Entity *ent                                      \
                = o->supertype == DWG_SUPERTYPE_ENTITY ? o->tio.entity : NULL; \
            Dwg_Object *next = NULL;                                          \
            if (ent && !ent->nolinks && ent->next_entity                      \
                && ent->next_entity->absolute_ref)                            \
              next = dwg_resolve_handle (obj->parent,                         \
                                         ent->next_entity->absolute_ref);     \
            if (!next)                                                        \
              next = dwg_next_object (o);                                     \
            if (!next)                                                        \
              {                                                               \
                error |= DWG_ERR_INVALIDHANDLE;                               \
                goto attribs_seqend;                                          \
              }                                                               \
            o = next;                                                         \
            if (o->fixedtype == DWG_TYPE_ATTRIB)                              \
              error |= dwg_dxf_ATTRIB (dat, o);                               \
            *i = *i + 1;                                                      \
          }                                                                   \
      attribs_seqend:                                                         \
        o = _obj->seqend ? _obj->seqend->obj : NULL;                          \
        if (o && o->fixedtype == DWG_TYPE_SEQEND)                             \
          error |= dwg_dxf_SEQEND (dat, o);                                   \
        *i = *i + 1;                                                          \
      }                                                                       \
      else                                                                    \
      {                                                                       \
        Dwg_Object *o;                                                        \
        for (BITCODE_BL j = 0; j < _obj->num_owned; j++)                      \
          {                                                                   \
            o = _obj->attribs && _obj->attribs[j] ? _obj->attribs[j]->obj     \
                                                  : NULL;                     \
            if (o && o->fixedtype == DWG_TYPE_ATTRIB)                         \
              error |= dwg_dxf_ATTRIB (dat, o);                               \
          }                                                                   \
        o = _obj->seqend ? _obj->seqend->obj : NULL;                          \
        if (o && o->fixedtype == DWG_TYPE_SEQEND)                             \
          error |= dwg_dxf_SEQEND (dat, o);                                   \
        *i = *i + _obj->num_owned + 1;                                        \
      }                                                                       \
      return error;                                                           \
    }

    // clang-format off
decl_dxf_process_INSERT (INSERT)
decl_dxf_process_INSERT (MINSERT)
decl_dxf_process_INSERT (ACIDBLOCKREFERENCE)
    // clang-format on

    /* A PARTIAL_VIEWING_INDEX has no DXF fields: as ODA, write it as an
       ACAD_PROXY_OBJECT with its DWG data and the indexed objects. */
    static int dxf_PARTIAL_VIEWING_INDEX_proxy (Bit_Chain *restrict dat,
                                                const Dwg_Object *restrict obj)
{
  const Dwg_Data *dwg = obj->parent;
  const Dwg_Object_PARTIAL_VIEWING_INDEX *_o
      = obj->tio.object->tio.PARTIAL_VIEWING_INDEX;
  const int cidx = (int)obj->type - 500;
  Dwg_Object_PROXY_OBJECT px;
  Dwg_Object_Object oo;
  Dwg_Object o;
  Bit_Chain bits;
  BITCODE_BL j;
  int error;

  if (!_o || cidx < 0 || cidx >= (int)dwg->num_classes)
    return DWG_ERR_INVALIDTYPE;
  memset (&bits, 0, sizeof (bits));
  bits.version = bits.from_version = dat->version;
  bit_chain_init (&bits, 64);
  if (!bits.chain)
    return DWG_ERR_OUTOFMEM;
  // the fields of the spec, in the DWG format
  bit_write_BL (&bits, _o->num_entries);
  if (_o->num_entries)
    bit_write_B (&bits, _o->has_entries);
  memset (&px, 0, sizeof (px));
  if (_o->num_entries && _o->entries)
    {
      px.objids = (BITCODE_H *)calloc (_o->num_entries, sizeof (BITCODE_H));
      if (!px.objids)
        {
          bit_chain_free (&bits);
          return DWG_ERR_OUTOFMEM;
        }
      for (j = 0; j < _o->num_entries; j++)
        {
          bit_write_BD (&bits, _o->entries[j].extents_min.x);
          bit_write_BD (&bits, _o->entries[j].extents_min.y);
          bit_write_BD (&bits, _o->entries[j].extents_min.z);
          bit_write_BD (&bits, _o->entries[j].extents_max.x);
          bit_write_BD (&bits, _o->entries[j].extents_max.y);
          bit_write_BD (&bits, _o->entries[j].extents_max.z);
          if (_o->entries[j].object)
            px.objids[px.num_objids++] = _o->entries[j].object;
        }
    }
  px.parent = &oo;
  px.proxy_id = 499;
  px.class_id = obj->type;
  // The drawing format of the data, the same in all versions. ODA writes and
  // only restores it with the one of r2018, else it stays a proxy.
  {
    const Dwg_Versions *dv = dwg_version_struct (R_2018);
    px.dwg_version = dv ? dv->dwg_version : 0;
    px.maint_version = 0;
  }
  px.version = px.dwg_version;
  px.data = bits.chain;
  px.data_numbits = (BITCODE_BL)bit_position (&bits);
  oo = *obj->tio.object;
  oo.tio.PROXY_OBJECT = &px;
  o = *obj;
  o.tio.object = &oo;
  o.fixedtype = DWG_TYPE_PROXY_OBJECT;
  o.dxfname = (char *)"ACAD_PROXY_OBJECT";
  error = dwg_dxf_PROXY_OBJECT (dat, &o);
  free (px.objids);
  bit_chain_free (&bits);
  return error;
}

static int
dwg_dxf_object (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                int *restrict i)
{
  int error = 0;
  int minimal;
  unsigned int type;

  if (!obj || !obj->parent)
    return DWG_ERR_INTERNALERROR;
  minimal = obj->parent->opts & DWG_OPTS_MINIMAL;
  // Dispatch by the fixedtype, which selects the struct. The type of a
  // pre-R13 entity is its r11 type, and of a class its number.
  type = (unsigned int)obj->fixedtype;
  if ((dat->version < R_13b1
       || (dat->from_version < R_13b1
           && obj->supertype == DWG_SUPERTYPE_ENTITY))
      && obj->type > 127)
    // don't convert deleted entities to DXF
    type = DWG_TYPE_UNUSED;
  // A pre-R13 DXF has only the entities of that time. The MTEXT was
  // converted to TEXT by downconvert_MTEXT().
  if (dat->version < R_13b1 && dat->from_version >= R_13b1
      && obj->supertype == DWG_SUPERTYPE_ENTITY
      && fixedtype_to_r11_type (obj->fixedtype) == DWG_TYPE_UNKNOWN_r11)
    {
      if (obj->fixedtype != DWG_TYPE_MTEXT)
        {
          LOG_INFO ("Skip %s " FORMAT_HV ", not in a pre-R13 DXF\n", obj->name,
                    obj->handle.value);
          preR13_skipped++;
        }
      return 0;
    }

  switch (type)
    {
    case DWG_TYPE_TEXT:
      return dwg_dxf_TEXT (dat, obj);
    case DWG_TYPE_ATTDEF:
      return dwg_dxf_ATTDEF (dat, obj);
    case DWG_TYPE_BLOCK:
      return dwg_dxf_BLOCK (dat, obj);
    case DWG_TYPE_ENDBLK:
      if (dat->version >= R_13b1)
        LOG_WARN ("stale %s subentity", obj->dxfname);
      return 0;
    case DWG_TYPE_SEQEND:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_SEQEND (dat, obj);

    case DWG_TYPE_INSERT:
      error = dwg_dxf_INSERT (dat, obj);
      return error | dxf_process_INSERT (dat, obj, i);
    case DWG_TYPE_MINSERT:
      error = dwg_dxf_MINSERT (dat, obj);
      return error | dxf_process_MINSERT (dat, obj, i);
    case DWG_TYPE_POLYLINE_2D:
      error = dwg_dxf_POLYLINE_2D (dat, obj);
      return error | dxf_process_VERTEX_2D (dat, obj, i);
    case DWG_TYPE_POLYLINE_3D:
      error = dwg_dxf_POLYLINE_3D (dat, obj);
      return error | dxf_process_VERTEX_3D (dat, obj, i);
    case DWG_TYPE_POLYLINE_PFACE:
      error = dwg_dxf_POLYLINE_PFACE (dat, obj);
      return error | dxf_process_VERTEX_PFACE (dat, obj, i);
    case DWG_TYPE_POLYLINE_MESH:
      error = dwg_dxf_POLYLINE_MESH (dat, obj);
      return error | dxf_process_VERTEX_MESH (dat, obj, i);

    case DWG_TYPE_ATTRIB:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_ATTRIB (dat, obj);
    case DWG_TYPE_VERTEX_2D:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_VERTEX_2D (dat, obj);
    case DWG_TYPE_VERTEX_3D:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_VERTEX_3D (dat, obj);
    case DWG_TYPE_VERTEX_MESH:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_VERTEX_MESH (dat, obj);
    case DWG_TYPE_VERTEX_PFACE:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_VERTEX_PFACE (dat, obj);
    case DWG_TYPE_VERTEX_PFACE_FACE:
      if (dat->version >= R_13b1)
        {
          LOG_WARN ("stale %s subentity", obj->dxfname);
          return 0;
        }
      return dwg_dxf_VERTEX_PFACE_FACE (dat, obj);

    case DWG_TYPE_ARC:
      return dwg_dxf_ARC (dat, obj);
    case DWG_TYPE_CIRCLE:
      return dwg_dxf_CIRCLE (dat, obj);
    case DWG_TYPE_LINE:
      return dwg_dxf_LINE (dat, obj);
    case DWG_TYPE_DIMENSION_ORDINATE:
      return dwg_dxf_DIMENSION_ORDINATE (dat, obj);
    case DWG_TYPE_DIMENSION_LINEAR:
      return dwg_dxf_DIMENSION_LINEAR (dat, obj);
    case DWG_TYPE_DIMENSION_ALIGNED:
      return dwg_dxf_DIMENSION_ALIGNED (dat, obj);
    case DWG_TYPE_DIMENSION_ANG3PT:
      return dwg_dxf_DIMENSION_ANG3PT (dat, obj);
    case DWG_TYPE_DIMENSION_ANG2LN:
      return dwg_dxf_DIMENSION_ANG2LN (dat, obj);
    case DWG_TYPE_DIMENSION_RADIUS:
      return dwg_dxf_DIMENSION_RADIUS (dat, obj);
    case DWG_TYPE_DIMENSION_DIAMETER:
      return dwg_dxf_DIMENSION_DIAMETER (dat, obj);
    case DWG_TYPE_POINT:
      return dwg_dxf_POINT (dat, obj);
    case DWG_TYPE__3DFACE:
      return dwg_dxf__3DFACE (dat, obj);
    case DWG_TYPE_SOLID:
      return dwg_dxf_SOLID (dat, obj);
    case DWG_TYPE_TRACE:
      return dwg_dxf_TRACE (dat, obj);
    case DWG_TYPE_SHAPE:
      return dwg_dxf_SHAPE (dat, obj);
    case DWG_TYPE_VIEWPORT:
      return minimal ? 0 : dwg_dxf_VIEWPORT (dat, obj);
    case DWG_TYPE_ELLIPSE:
      return dwg_dxf_ELLIPSE (dat, obj);
    case DWG_TYPE_SPLINE:
      return dwg_dxf_SPLINE (dat, obj);
    case DWG_TYPE_REGION:
      return dwg_dxf_REGION (dat, obj);
    case DWG_TYPE__3DSOLID:
      return dwg_dxf__3DSOLID (dat, obj);
    case DWG_TYPE_BODY:
      return dwg_dxf_BODY (dat, obj);
    case DWG_TYPE_RAY:
      return dwg_dxf_RAY (dat, obj);
    case DWG_TYPE_XLINE:
      return dwg_dxf_XLINE (dat, obj);
    case DWG_TYPE_DICTIONARY:
      return minimal ? 0 : dwg_dxf_DICTIONARY (dat, obj);
    case DWG_TYPE_MTEXT:
      return dwg_dxf_MTEXT (dat, obj);
    case DWG_TYPE_LEADER:
      return dwg_dxf_LEADER (dat, obj);
    case DWG_TYPE_TOLERANCE:
      return dwg_dxf_TOLERANCE (dat, obj);
    case DWG_TYPE_MLINE:
#    if 1 || defined DEBUG_CLASSES
      // TODO: looks good, but acad import crashes
      return dwg_dxf_MLINE (dat, obj);
#    else
      LOG_WARN ("Unhandled Entity MLINE in out_dxf %u/" FORMAT_HV, obj->index,
                obj->handle.value)
      if (0)
        dwg_dxf_MLINE (dat, obj);
      return DWG_ERR_UNHANDLEDCLASS;
#    endif
    case DWG_TYPE_BLOCK_CONTROL:
    case DWG_TYPE_BLOCK_HEADER:
    case DWG_TYPE_LAYER_CONTROL:
    case DWG_TYPE_LAYER:
    case DWG_TYPE_STYLE_CONTROL:
    case DWG_TYPE_STYLE:
    case DWG_TYPE_LTYPE_CONTROL:
    case DWG_TYPE_LTYPE:
    case DWG_TYPE_VIEW_CONTROL:
    case DWG_TYPE_VIEW:
    case DWG_TYPE_UCS_CONTROL:
    case DWG_TYPE_UCS:
    case DWG_TYPE_VPORT_CONTROL:
    case DWG_TYPE_VPORT:
    case DWG_TYPE_APPID_CONTROL:
    case DWG_TYPE_APPID:
    case DWG_TYPE_DIMSTYLE_CONTROL:
    case DWG_TYPE_DIMSTYLE:
    case DWG_TYPE_VX_CONTROL:
    case DWG_TYPE_VX_TABLE_RECORD:
      break;
    case DWG_TYPE_GROUP:
      return dwg_dxf_GROUP (dat, obj);
    case DWG_TYPE_MLINESTYLE:
      if (minimal)
        return 0;
      else
        {
          if (dat->version >= R_2018 && dat->from_version < R_2018)
            dwg_upgrade_MLINESTYLE (obj->parent,
                                    obj->tio.object->tio.MLINESTYLE);
          else if (dat->version < R_2018 && dat->from_version >= R_2018)
            dwg_downgrade_MLINESTYLE (obj->tio.object->tio.MLINESTYLE);
          return dwg_dxf_MLINESTYLE (dat, obj);
        }
    case DWG_TYPE_OLE2FRAME:
      return minimal ? 0 : dwg_dxf_OLE2FRAME (dat, obj);
    case DWG_TYPE_DUMMY:
      return 0;
    case DWG_TYPE_LONG_TRANSACTION:
      return minimal ? 0 : dwg_dxf_LONG_TRANSACTION (dat, obj);
    case DWG_TYPE_LWPOLYLINE:
      return dwg_dxf_LWPOLYLINE (dat, obj);
    case DWG_TYPE_HATCH:
      return dwg_dxf_HATCH (dat, obj);
    case DWG_TYPE_XRECORD:
      return minimal ? 0 : dwg_dxf_XRECORD (dat, obj);
    case DWG_TYPE_PLACEHOLDER:
      return minimal ? 0 : dwg_dxf_PLACEHOLDER (dat, obj);
    case DWG_TYPE_PROXY_ENTITY:
      // from a DXF (70 1): the original entity
      if (obj->tio.entity->tio.PROXY_ENTITY->from_dxf
          && !dxf_proxy_from_dxf (dat, obj))
        return 0;
      // avoid unused warnings
      error |= dwg_dxf_PROXY_ENTITY (dat, obj);
      return DWG_ERR_UNHANDLEDCLASS;
    case DWG_TYPE_PROXY_OBJECT:
      // The data of a proxy from a DXF (70 1) is in the DXF format, which
      // ODA tries to parse as DXF: "premature end of file". Write the
      // original object instead.
      if (obj->tio.object->tio.PROXY_OBJECT->from_dxf)
        return dxf_proxy_from_dxf (dat, obj);
      return dwg_dxf_PROXY_OBJECT (dat, obj);
    case DWG_TYPE_PARTIAL_VIEWING_INDEX:
      return minimal ? 0 : dxf_PARTIAL_VIEWING_INDEX_proxy (dat, obj);
    case DWG_TYPE_OLEFRAME:
      return minimal ? 0 : dwg_dxf_OLEFRAME (dat, obj);
    case DWG_TYPE_VBA_PROJECT:
      return minimal ? 0 : dwg_dxf_VBA_PROJECT (dat, obj);
    case DWG_TYPE_LAYOUT:
      return minimal ? 0 : dwg_dxf_LAYOUT (dat, obj);
    case DWG_TYPE_REPEAT:
      return dwg_dxf_REPEAT (dat, obj);
    case DWG_TYPE_ENDREP:
      return dwg_dxf_ENDREP (dat, obj);
    case DWG_TYPE__3DLINE:
      return dwg_dxf__3DLINE (dat, obj);
    case DWG_TYPE_LOAD:
      (void)dwg_dxf_LOAD;
      LOG_WARN ("LOAD cannot be represented in DXF; external SHX shape names "
                "may be missing");
      return 0;
    case DWG_TYPE_JUMP:
      return dwg_dxf_JUMP (dat, obj);

    default:
      if (obj->type == obj->parent->layout_type)
        {
          return minimal ? 0 : dwg_dxf_LAYOUT (dat, obj);
        }
      else if (obj->fixedtype == DWG_TYPE_TABLESTYLE)
        {
#    if defined DEBUG_CLASSES
          return dwg_dxf_TABLESTYLE (dat, obj);
#    else
          if (dat->version >= R_2000)
            return dwg_dxf_TABLESTYLE (dat, obj);
          else
            {
              LOG_WARN ("Unhandled Object TABLESTYLE in out_dxf %u/" FORMAT_HV,
                        obj->index, obj->handle.value);
              return DWG_ERR_UNHANDLEDCLASS;
            }
#    endif
        }
      else if (obj->fixedtype == DWG_TYPE_ACIDBLOCKREFERENCE)
        {
          // an INSERT with its attribs, but its own class name
          error = dwg_dxf_ACIDBLOCKREFERENCE (dat, obj);
          return error | dxf_process_ACIDBLOCKREFERENCE (dat, obj, i);
        }
      /* > 500 */
      else if ((error
                = dwg_dxf_variable_type (obj->parent, dat, (Dwg_Object *)obj))
               & DWG_ERR_UNHANDLEDCLASS)
        {
          Dwg_Data *dwg = obj->parent;
          int j = obj->type - 500;
          Dwg_Class *klass = NULL;

          if (j >= 0 && j < (int)dwg->num_classes
              && obj->fixedtype < DWG_TYPE_FREED)
            klass = &dwg->dwg_class[j];
          if (!klass)
            {
              LOG_WARN ("Unknown object, skipping eed/reactors/xdic");
              return DWG_ERR_INVALIDTYPE;
            }
          return error;
        }
    }
  return DWG_ERR_UNHANDLEDCLASS;
}

#  endif /* DWG_PLUGIN_SPEC */

static int
dxf_common_entity_handle_data (Bit_Chain *restrict dat,
                               const Dwg_Object *restrict obj)
{
  const Dwg_Data *dwg = obj->parent;
  const Dwg_Object_Entity *_ent = obj->tio.entity;
  const Dwg_Object_Entity *_obj = _ent;
  int error = 0;
  BITCODE_BL vcount = 0;

  // clang-format off
  if (dat->version >= R_13b1)
    {
      #include "common_entity_handle_data.spec"
    }
  #include "common_entity_data.spec"
  // clang-format on

  return error;
}

#  ifndef DWG_PLUGIN_SPEC

RETURNS_NONNULL
const char *
dxf_format (int code)
{
  if (0 <= code && code < 5)
    return "%s";
  if (code == 5 || code == -5)
    return FMT_H;
  if (5 < code && code < 10)
    return "%s";
  if (code < 60)
    return DXF_FORMAT_FLT;
  if (code < 80)
    return "%6i";
  if (80 <= code && code <= 99) // BL int32 lgtm [cpp/constant-comparison]
    return "%9li";
  if (code == 100)
    return "%s";
  if (code == 102)
    return "%s";
  if (code == 105)
    return FMT_H;
  if (110 <= code && code <= 149)
    return DXF_FORMAT_FLT;
  if (160 <= code && code <= 169)
    return "%12li";
  if (170 <= code && code <= 179)
    return "%6i";
  if (210 <= code && code <= 239)
    return DXF_FORMAT_FLT;
  if (270 <= code && code <= 289)
    return "%6i";
  if (290 <= code && code <= 299)
    return "%6i"; // boolean
  if (300 <= code && code <= 319)
    return "%s";
  if (320 <= code && code <= 369)
    return FMT_H;
  if (370 <= code && code <= 389)
    return "%6i";
  if (390 <= code && code <= 399)
    return FMT_H;
  if (400 <= code && code <= 409)
    return "%6i";
  if (410 <= code && code <= 419)
    return "%s";
  if (420 <= code && code <= 429)
    return "%9li"; // int32_t
  if (430 <= code && code <= 439)
    return "%s";
  if (440 <= code && code <= 449)
    return "%9li"; // int32_t
  if (450 <= code && code <= 459)
    return "%12li"; // long
  if (460 <= code && code <= 469)
    return DXF_FORMAT_FLT;
  if (470 <= code && code <= 479)
    return "%s";
  if (480 <= code && code <= 481)
    return FMT_H;
  if (code == 999)
    return "%s";
  if (1000 <= code && code <= 1009)
    return "%s";
  if (1010 <= code && code <= 1059)
    return DXF_FORMAT_FLT;
  if (1060 <= code && code <= 1070)
    return "%6i";
  if (code == 1071)
    /* "%i", not "%li": every caller hands this a 32-bit value (the EED
       field and resbuf's i32), so "%li" read 64 bits of vararg for a
       32-bit argument. */
    return "%9i";
  if (code == 1002) // string => RC
    return "%6i";
  if (code == 1003) // RL layer
    return "%9li";
  if (code > 1000)
    return dxf_format (code - 1000);

  return "(unknown code)";
}

/* num => string. for the reverse see in_dxf.c:dxf_set_DWGCODEPAGE()
 */
RETURNS_NONNULL
const char *
dxf_codepage (BITCODE_RS code, Dwg_Data *dwg)
{
  const char *ret = dwg_codepage_dxfstr ((Dwg_Codepage)code);
  if (dwg->header.from_version <= R_12 && code == 0)
    return "undefined";
  if (!ret)
    {
      if (dwg->header.version >= R_2007)
        return "UTF-8"; // dwg internally: UCS-16, for DXF: UTF-8
      else if (dwg->header.version <= R_12)
        return "undefined";
      else
        return "";
    }
  else
    return ret;
}

// see
// https://www.autodesk.com/techpubs/autocad/acad2000/dxf/header_section_group_codes_dxf_02.htm
GCC30_DIAG_IGNORE (-Wformat-nonliteral)
AFL_GCC_TOOBIG
static int
dxf_header_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *_obj = &dwg->header_vars;
  Dwg_Object *obj = NULL;
  double ms;
  const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  const char *codepage = dxf_codepage (dwg->header.codepage, dwg);
  const BITCODE_RL acadmaintver
      = dxf_acadmaintver (dat->version, dwg->header.maint_version);

  if (!*codepage)
    {
      LOG_WARN ("Unknown codepage %d, assuming ANSI_1252",
                dwg->header.codepage);
    }

    // header_variables_r11.spec is only for DWG
    // clang-format off
#include "header_variables_dxf.spec"
  // clang-format on

  return 0;
}
AFL_GCC_POP

// only called since r2000. but not really needed, unless referenced
static int
dxf_classes_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  BITCODE_BS j;

  SECTION (CLASSES);
  LOG_TRACE ("num_classes: %u\n", dwg->num_classes);
  for (j = 0; j < dwg->num_classes; j++)
    {
      const char *dxfname = dwg->dwg_class[j].dxfname;
      if (dxf_class_skipped (dat, &dwg->dwg_class[j]))
        continue;
      if (strEQc (dxfname, "DATATABLE"))
        dxfname = "ACDBDATATABLE";
      RECORD (CLASS);
      VALUE_TEXT_U8 (dxfname, 1);
      VALUE_T (dwg->dwg_class[j].cppname, 2);
      if (strEQc (dxfname, "SPATIAL_INDEX"))
        VALUE_TFF ("AutoCAD 2000", 3) // special-cased for DXF
      else
        VALUE_T (dwg->dwg_class[j].appname, 3)
      VALUE_RL (dwg->dwg_class[j].proxyflag, 90);
      SINCE (R_2004)
      {
        VALUE_RL (dwg->dwg_class[j].num_instances, 91);
      }
      VALUE_RS (dwg->dwg_class[j].is_zombie, 280); // acad: was-a-zombie
      // Is-an-entity. 1f2 for entities, 1f3 for objects
      VALUE_RS (dwg->dwg_class[j].item_class_id == 0x1F2 ? 1 : 0, 281);
    }
  ENDSEC ();
  return 0;
}

// first pass to adjust num_entries
#    define TABLE_WRITE_FIXUP_NUMENTRIES(name)                                  \
    num_entries = _ctrl->num_entries;                                         \
    _ctrl->num_entries = 0;                                                   \
    for (i = 0; i < num_entries; i++)                                         \
      {                                                                       \
        if (!_ctrl->entries)                                                  \
          break;                                                              \
        if (!_ctrl->entries[i])                                               \
          continue;                                                           \
        obj = dwg_ref_object (dwg, _ctrl->entries[i]);                        \
        if (obj && obj->fixedtype == DWG_TYPE_##name)                         \
          _ctrl->num_entries++;                                               \
      }                                                                       \
    if (_ctrl->num_entries != num_entries)                                    \
      LOG_TRACE ("num_entries: %u -> %u\n", (unsigned)num_entries,            \
                 (unsigned)_ctrl->num_entries);

// r2.6-r9: LTYPE, LAYER, STYLE, VIEW
// r10: VPORT, LTYPE, LAYER, STYLE, VIEW, UCS
// r11: VPORT, LTYPE, LAYER, STYLE, VIEW, UCS, APPID, DIMSTYLE
// >=r13: VPORT, LTYPE, LAYER, STYLE, VIEW, UCS, APPID, DIMSTYLE, BLOCK_RECORD
// minimal: only LTYPE, LAYER, STYLE, DIMSTYLE and BLOCK_RECORD, which the
// entities refer to. Without them ODA rejects a r13+ DXF.
static int
dxf_tables_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  int error = 0;
  unsigned int i;
  BITCODE_BL vcount;
  BITCODE_BL num_entries;

  SECTION (TABLES);
  SINCE (R_9c1)
  {
    Dwg_Object *ctrl
        = minimal ? NULL : dwg_get_first_object (dwg, DWG_TYPE_VPORT_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.VPORT_CONTROL)
      {
        Dwg_Object_VPORT_CONTROL *_ctrl = ctrl->tio.object->tio.VPORT_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (VPORT);
        // add handle 5 here at first
        COMMON_TABLE_CONTROL_FLAGS;
        // first pass to adjust num_entries
        TABLE_WRITE_FIXUP_NUMENTRIES (VPORT);
        error |= dwg_dxf_VPORT_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        // TODO how far back can DXF read 1000?
        if (dat->version >= R_13b1 && dat->version != dat->from_version
            && dat->from_version >= R_2000)
          {
            /* if saved from newer version, eg. AC1032: */
            VALUE_TVc ("ACAD", 1001) VALUE_TVc ("DbSaveVer", 1000) VALUE_RS (
                dwg->header.dwg_version, 1071); // so that 69 is R_2018
          }
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_VPORT)
              {
                // reordered in the DXF: 2,70,10,11,12,13,14,15,16,...
                // special-cased in the spec
                error |= dwg_dxf_VPORT (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  /* "The LTYPE table always precedes the LAYER table" */
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_LTYPE_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.LTYPE_CONTROL)
      {
        Dwg_Object_LTYPE_CONTROL *_ctrl = ctrl->tio.object->tio.LTYPE_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (LTYPE);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (LTYPE);
        error |= dwg_dxf_LTYPE_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        SINCE (R_12)
        {
          // first the 2 builtin ltypes: ByBlock, ByLayer, which don't count
          // for num_entries
          if ((obj = dwg_ref_object (dwg, dwg->header_vars.LTYPE_BYBLOCK))
              && obj->fixedtype == DWG_TYPE_LTYPE)
            {
              error |= dwg_dxf_LTYPE (dat, obj);
            }
          if ((obj = dwg_ref_object (dwg, dwg->header_vars.LTYPE_BYLAYER))
              && obj->fixedtype == DWG_TYPE_LTYPE)
            {
              error |= dwg_dxf_LTYPE (dat, obj);
            }
        }
        // here LTYPE_CONTINUOUS is already included
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_LTYPE)
              {
                error |= dwg_dxf_LTYPE (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_LAYER_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.LAYER_CONTROL)
      {
        Dwg_Object_LAYER_CONTROL *_ctrl = ctrl->tio.object->tio.LAYER_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (LAYER);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (LAYER);
        error |= dwg_dxf_LAYER_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_LAYER)
              error |= dwg_dxf_LAYER (dat, obj);
            // else if (obj && obj->type == DWG_TYPE_DICTIONARY)
            //  error |= dwg_dxf_DICTIONARY(dat, obj);
          }
        ENDTAB ();
      }
  }
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_STYLE_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.STYLE_CONTROL)
      {
        Dwg_Object_STYLE_CONTROL *_ctrl = ctrl->tio.object->tio.STYLE_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (STYLE);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (STYLE);
        // Exclude empty-named STYLE entries (shape xrefs): ODA rejects empty
        // record names
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries || !_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_STYLE)
              {
                Dwg_Object_STYLE *_style = obj->tio.object->tio.STYLE;
                if (_style->name && bit_empty_T (_style->name))
                  _ctrl->num_entries--;
              }
          }
        error |= dwg_dxf_STYLE_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_STYLE)
              {
                Dwg_Object_STYLE *_style = obj->tio.object->tio.STYLE;
                if (_style->name && bit_empty_T (_style->name))
                  continue;
                error |= dwg_dxf_STYLE (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  {
    Dwg_Object *ctrl
        = minimal ? NULL : dwg_get_first_object (dwg, DWG_TYPE_VIEW_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.VIEW_CONTROL)
      {
        Dwg_Object_VIEW_CONTROL *_ctrl = ctrl->tio.object->tio.VIEW_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (VIEW);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (VIEW);
        error |= dwg_dxf_VIEW_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_VIEW)
              error |= dwg_dxf_VIEW (dat, obj);
          }
        ENDTAB ();
      }
  }
  SINCE (R_9c1)
  {
    Dwg_Object *ctrl
        = minimal ? NULL : dwg_get_first_object (dwg, DWG_TYPE_UCS_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.UCS_CONTROL)
      {
        Dwg_Object_UCS_CONTROL *_ctrl = ctrl->tio.object->tio.UCS_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (UCS);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (UCS);
        error |= dwg_dxf_UCS_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_UCS)
              {
                error |= dwg_dxf_UCS (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  SINCE (R_11b1)
  {
    Dwg_Object *ctrl
        = minimal ? NULL : dwg_get_first_object (dwg, DWG_TYPE_APPID_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.APPID_CONTROL)
      {
        Dwg_Object_APPID_CONTROL *_ctrl = ctrl->tio.object->tio.APPID_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (APPID);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (APPID);
        error |= dwg_dxf_APPID_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_APPID)
              {
                error |= dwg_dxf_APPID (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  SINCE (R_11b1)
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_DIMSTYLE_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.DIMSTYLE_CONTROL)
      {
        Dwg_Object_DIMSTYLE_CONTROL *_ctrl
            = ctrl->tio.object->tio.DIMSTYLE_CONTROL;
        Dwg_Object *obj = ctrl;
        TABLE (DIMSTYLE);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_WRITE_FIXUP_NUMENTRIES (DIMSTYLE);
        error |= dwg_dxf_DIMSTYLE_CONTROL (dat, ctrl);
        _ctrl->num_entries = num_entries;
        // ignoring morehandles
        for (i = 0; i < num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_DIMSTYLE)
              {
                error |= dwg_dxf_DIMSTYLE (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  PRE (R_2004) // nowhere found in DXF's (r11-r2000)
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_VX_CONTROL);
    if (ctrl && 0)
      {
        Dwg_Object_VX_CONTROL *_ctrl = ctrl->tio.object->tio.VX_CONTROL;
        if (_ctrl->num_entries)
          {
            Dwg_Object *obj = ctrl;
            TABLE (VX);
            COMMON_TABLE_CONTROL_FLAGS;
            TABLE_WRITE_FIXUP_NUMENTRIES (VX_TABLE_RECORD);
            error |= dwg_dxf_VX_CONTROL (dat, ctrl);
            _ctrl->num_entries = num_entries;
            for (i = 0; i < num_entries; i++)
              {
                if (!_ctrl->entries)
                  break;
                if (!_ctrl->entries[i])
                  continue;
                obj = dwg_ref_object (dwg, _ctrl->entries[i]);
                if (obj && obj->fixedtype == DWG_TYPE_VX_TABLE_RECORD)
                  {
                    error |= dwg_dxf_VX_TABLE_RECORD (dat, obj);
                  }
              }
            ENDTAB ();
          }
      }
  }

  SINCE (R_13b1)
  {
    Dwg_Object *ctrl, *obj;
    Dwg_Object_BLOCK_CONTROL *_ctrl = dwg_block_control (dwg);
    Dwg_Object_Ref *ref;
    Dwg_Object *mspace = NULL, *pspace = NULL;
    if (!_ctrl)
      {
        LOG_ERROR ("BLOCK_CONTROL missing");
        return DWG_ERR_INVALIDDWG;
      }
    ctrl = dwg_obj_generic_to_object (_ctrl, &error);
    if (!ctrl || ctrl->fixedtype != DWG_TYPE_BLOCK_CONTROL || !ctrl->tio.object
        || !ctrl->tio.object->tio.BLOCK_CONTROL)
      return DWG_ERR_INVALIDDWG;
    // dwg_block_control() is a copy, its entries may be stale
    _ctrl = ctrl->tio.object->tio.BLOCK_CONTROL;

    obj = ctrl;
    TABLE (BLOCK_RECORD);
    COMMON_TABLE_CONTROL_FLAGS;
    error |= dwg_dxf_BLOCK_CONTROL (dat, ctrl);

#    if 0 // unordered pspace
    for (i = 0; i < dwg->num_objects; i++)
      {
        Dwg_Object *hdr = &dwg->object[i];
        if (hdr && hdr->supertype == DWG_SUPERTYPE_OBJECT
            && hdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
          {
            // not necessarily in the same order as DXF, but exhaustive
            RECORD (BLOCK_RECORD);
            error |= dwg_dxf_BLOCK_HEADER (dat, hdr);
          }
      }
#    else
    mspace = dwg_model_space_object (dwg);
    if (!mspace)
      return DWG_ERR_INVALIDDWG;
    RECORD (BLOCK_RECORD);
    error |= dwg_dxf_BLOCK_HEADER (dat, mspace);

    ref = dwg_paper_space_ref (dwg);
    pspace = ref ? dwg_ref_object (dwg, ref) : NULL;
    if (pspace)
      {
        RECORD (BLOCK_RECORD);
        error |= dwg_dxf_BLOCK_HEADER (dat, pspace);
      }

    for (i = 0; i < _ctrl->num_entries; i++)
      {
        if (!_ctrl->entries)
          break;
        if (!_ctrl->entries[i])
          continue;
        obj = dwg_ref_object (dwg, _ctrl->entries[i]);
        if (obj && obj->fixedtype == DWG_TYPE_BLOCK_HEADER && obj != mspace
            && obj != pspace)
          {
            RECORD (BLOCK_RECORD);
            error |= dwg_dxf_BLOCK_HEADER (dat, obj);
          }
      }
#    endif

    ENDTAB ();
  }
  ENDSEC ();
  return 0;
}

static void
dxf_ENDBLK_empty (Bit_Chain *restrict dat, const Dwg_Object *restrict hdr)
{
  // temp. only. not registered in dwg->object[]
  Dwg_Object *obj = (Dwg_Object *)calloc (1, sizeof (Dwg_Object));
  Dwg_Data *dwg = hdr->parent;
  // Dwg_Entity_ENDBLK *_obj;
  obj->parent = dwg;
  obj->index = dwg->num_objects;
  // a real handle: readers reject the 0 that calloc leaves ("Invalid
  // handle 0"), killing the whole file for the sake of a filler ENDBLK
  obj->handle.value = dwg_next_handle (dwg);
  dwg_setup_ENDBLK (obj);
  obj->tio.entity->ownerhandle
      = (BITCODE_H)calloc (1, sizeof (Dwg_Object_Ref));
  obj->tio.entity->ownerhandle->obj = (Dwg_Object *)hdr;
  obj->tio.entity->ownerhandle->handleref = hdr->handle;
  obj->tio.entity->ownerhandle->absolute_ref = hdr->handle.value;
  //_obj = obj->tio.entity->tio.ENDBLK;
  dwg_dxf_ENDBLK (dat, obj);
  free (obj->tio.entity->tio.ENDBLK);
  free (obj->tio.entity->ownerhandle);
  free (obj->tio.entity);
  if (dwg->opts & DWG_OPTS_IN)
    free (obj->dxfname);
  if (dwg->opts & DWG_OPTS_INJSON)
    free (obj->name);
  free (obj);
}

// a BLOCK_HEADER
static int
dxf_block_write (Bit_Chain *restrict dat, const Dwg_Object *restrict hdr,
                 const Dwg_Object *restrict mspace,
                 const Dwg_Object *restrict pspace, int *restrict i)
{
  int error = 0;
  const Dwg_Object_BLOCK_HEADER *restrict _hdr;
  Dwg_Object *restrict obj;
  Dwg_Object *restrict endblk = NULL;
  BITCODE_RLL mspace_ref = mspace ? mspace->handle.value : 0;
  BITCODE_RLL pspace_ref = pspace ? pspace->handle.value : 0;

  // A BLOCK_HEADER reconstructed from JSON or DXF may be incomplete
  // (GHSA-vj62-wp5x-vw7v). Skip just this one.
  if (!hdr || !hdr->parent || !hdr->tio.object
      || !hdr->tio.object->tio.BLOCK_HEADER)
    {
      LOG_WARN ("Incomplete BLOCK_HEADER, skipping");
      return DWG_ERR_INVALIDTYPE;
    }
  _hdr = hdr->tio.object->tio.BLOCK_HEADER;
  obj = get_first_owned_block (hdr);

  if (obj && obj->fixedtype == DWG_TYPE_BLOCK)
    {
      error |= dwg_dxf_object (dat, obj, i);
    }
  else
    {
      SINCE (R_2004)
      {
        // first_owned_block: skip just the broken header (warn): one damaged
        // table entry must not throw away the model space. Same rationale as
        // the get_*_owned_entity skip (PR #1359).
        char *s = bit_T_to_utf8 (_hdr->name);
        LOG_WARN ("BLOCK_HEADER %s first_owned_entity missing, skipping",
                  s ? s : "");
        bit_free_T_utf8 (s, _hdr->name);
      }
    }

  // Skip all *Model_Space and *Paper_Space entities, esp. new ones: UNDERLAY,
  // MULTILEADER, ... They are all under ENTITIES later. But WIPEOUT and
  // VIEWPORT is here. Note: the objects may vary (e.g. example_2000), but the
  // index not.
  if ((hdr == mspace) || (hdr->index == mspace->index))
    obj = NULL;
  else if ((hdr == pspace) || (pspace && hdr->index == pspace->index))
    obj = NULL;
  else
    obj = get_first_owned_entity (hdr); // first_entity or entities[0]

  if (dat->version < R_13b1 && obj)
    {
      // Pre-R13: SEQEND/VERTEX are not in _hdr->entities[].
      // Iterate objects and for each POLYLINE/INSERT directly owned
      // by this block, also write its trailing VERTEX/SEQEND children
      // (which share the same ownerhandle and immediately follow in the
      // object array, as the DXF import places them there).
      Dwg_Data *dwg = hdr->parent;
      BITCODE_RLL hdr_ref = hdr->handle.value;
      for (int j = 0; (BITCODE_BL)j < dwg->num_objects; j++)
        {
          Dwg_Object *o = &dwg->object[j];
          Dwg_Object_Ref *ohdl;
          if (o->supertype != DWG_SUPERTYPE_ENTITY || !o->tio.entity)
            continue;
          if (o->fixedtype == DWG_TYPE_BLOCK
              || o->fixedtype == DWG_TYPE_ENDBLK)
            continue;
          ohdl = o->tio.entity->ownerhandle;
          if (!ohdl || !ohdl->absolute_ref)
            continue;
          if (ohdl->absolute_ref != hdr_ref)
            continue;
          // Directly owned by this block (POLYLINE, INSERT, etc.). With a
          // r13+ drawing they write their sub-entities and advance the
          // index: then the next entity was skipped, and the SEQEND doubled.
          {
            int k = j;
            error |= dwg_dxf_object (dat, o, &k);
          }
          // After a POLYLINE or INSERT of a pre-R13 drawing, also write the
          // trailing VERTEX/ATTRIB/SEQEND that belong to the same block
          // (they have no owner, found by forward scan).
          if (dat->from_version < R_13b1
              && (o->fixedtype == DWG_TYPE_POLYLINE_2D
                  || o->fixedtype == DWG_TYPE_POLYLINE_3D
                  || o->fixedtype == DWG_TYPE_POLYLINE_MESH
                  || o->fixedtype == DWG_TYPE_POLYLINE_PFACE
                  || o->fixedtype == DWG_TYPE_INSERT
                  || o->fixedtype == DWG_TYPE_ACIDBLOCKREFERENCE
                  || o->fixedtype == DWG_TYPE_MINSERT))
            {
              int k = j + 1;
              while ((BITCODE_BL)k < dwg->num_objects)
                {
                  Dwg_Object *child = &dwg->object[k];
                  if (child->fixedtype != DWG_TYPE_VERTEX_2D
                      && child->fixedtype != DWG_TYPE_VERTEX_3D
                      && child->fixedtype != DWG_TYPE_VERTEX_MESH
                      && child->fixedtype != DWG_TYPE_VERTEX_PFACE
                      && child->fixedtype != DWG_TYPE_VERTEX_PFACE_FACE
                      && child->fixedtype != DWG_TYPE_ATTRIB
                      && child->fixedtype != DWG_TYPE_SEQEND)
                    break;
                  error |= dwg_dxf_object (dat, child, &k);
                  j = k; // advance outer index past written children
                  k++;
                }
            }
        }
    }
  else
    {
      while (obj)
        {
          if (obj->supertype == DWG_SUPERTYPE_ENTITY
              && obj->fixedtype != DWG_TYPE_ENDBLK && obj->tio.entity != NULL
              && (obj->tio.entity->entmode != 2
                  || (obj->tio.entity->ownerhandle != NULL
                      && obj->tio.entity->ownerhandle->absolute_ref
                             != mspace_ref
                      && obj->tio.entity->ownerhandle->absolute_ref
                             != pspace_ref)))
            error |= dwg_dxf_object (dat, obj, i);
          obj = get_next_owned_block_entity (hdr, obj); // until last_entity
        }
    }
  endblk = get_last_owned_block (hdr);
  if (endblk)
    {
      error |= dwg_dxf_ENDBLK (dat, endblk);
      LOG_INFO ("\n");
    }
  else
    {
      char *s = bit_T_to_utf8 (_hdr->name);
      LOG_WARN ("Empty ENDBLK for \"%s\" " FORMAT_HV, s ? s : "",
                hdr ? hdr->handle.value : 0);
      bit_free_T_utf8 (s, _hdr->name);
      dxf_ENDBLK_empty (dat, hdr);
      LOG_INFO ("\n");
    }
  return error;
}

static int
dxf_blocks_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  int i;
  Dwg_Object *restrict mspace = dwg_model_space_object (dwg);
  Dwg_Object *restrict pspace = dwg_paper_space_object (dwg);

  if (!mspace)
    return DWG_ERR_UNHANDLEDCLASS;

  // If there's no *Model_Space block skip this BLOCKS section.
  // Or try handle 1F with r2000+, 17 with r14
  // obj = get_first_owned_block(hdr);
  // if (!obj)
  //  obj = dwg_resolve_handle(dwg, dwg->header.version >= R_2000 ? 0x1f :
  //  0x17);
  // if (!obj)
  //  return 1;

  SECTION (BLOCKS);
  /* There may be unconnected pspace blocks (not caught by above),
     such as pspace referred by a LAYOUT or DIMENSION, so for simplicity just
     scan all BLOCK_HEADER's and just skip *Model_Space and *Paper_Space.
     pspace might be NULL. #81 BLOCK_HEADER - LAYOUT - BLOCK - ENDBLK
   */
  for (i = 0; (BITCODE_BL)i < dwg->num_objects; i++)
    {
      const Dwg_Object *restrict obj = &dwg->object[i];
      if (obj->supertype == DWG_SUPERTYPE_OBJECT
          && obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
        {
          // skip *MODEL_SPACE before r11
          if (dat->version < R_11 && obj == mspace)
            ;
          // and the other layouts before r13
          else if (DXF_PRE_R13_FROM_LATER
                   && dwg_is_other_layout_block (obj, pspace))
            {
              LOG_INFO ("Skip the layout block " FORMAT_HV
                        ", not in a pre-R13 DXF\n",
                        obj->handle.value);
            }
          else
            {
              /* dxf_block_write() may advance the index to the last written
                 entity. Use a copy, otherwise all BLOCK_HEADERs between the
                 current one and that entity are skipped, and their blocks are
                 missing in the DXF (e.g. dynamic blocks whose entities are
                 stored later in the object stream). */
              int j = i;
              error |= dxf_block_write (dat, obj, mspace, pspace, &j);
            }
        }
    }

  ENDSEC ();
  return error;
}

static int
dxf_entities_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  Dwg_Object *restrict ms = dwg_model_space_object (dwg);
  Dwg_Object *restrict ps = dwg_paper_space_object (dwg);
  Dwg_Object *obj;
  if (!ms)
    return DWG_ERR_INVALIDDWG;

  SECTION (ENTITIES);
  if (dat->from_version < R_13b1)
    {
      // Pre-R13: iterate all objects in file order. SEQEND and VERTEX are
      // not in _hdr->entities[] but their owner is INSERT/POLYLINE, not ms/ps.
      // owner->obj may be NULL (not yet resolved), compare absolute_ref.
      BITCODE_RLL ms_ref = ms ? ms->handle.value : 0;
      BITCODE_RLL ps_ref = ps ? ps->handle.value : 0;
      for (int i = 0; (BITCODE_BL)i < dwg->num_objects; i++)
        {
          Dwg_Object *o = &dwg->object[i];
          Dwg_Object_Ref *ohdl;
          if (o->supertype != DWG_SUPERTYPE_ENTITY || !o->tio.entity)
            continue;
          if (o->fixedtype == DWG_TYPE_BLOCK
              || o->fixedtype == DWG_TYPE_ENDBLK)
            continue;
          // JUMP is not an entity but a "resume reading at this offset" marker
          // of the R11 entity sections, and it carries no drawing data. DXF
          // has no such record, and JUMP has no ownerhandle, so the branch
          // below would emit it into mspace and break the
          // POLYLINE-VERTEX-SEQEND sequence for conformant readers. decode.c
          // already keeps JUMP out of the block header entity list for the
          // same reason.
          if (o->fixedtype == DWG_TYPE_JUMP)
            continue;
          ohdl = o->tio.entity->ownerhandle;
          if (!ohdl || !ohdl->absolute_ref)
            {
              // VERTEX/SEQEND/ATTRIB of polylines and inserts have no owner
              // in pre-R13 files. Find it by searching backwards, then they
              // go where their owner goes: not into ENTITIES for block
              // entities.
              if (is_attrib_vertex (o->fixedtype)
                  || o->fixedtype == DWG_TYPE_SEQEND)
                {
                  Dwg_Object *parent = NULL;
                  for (int k = i - 1; k >= 0; k--)
                    {
                      Dwg_Object *_o = &dwg->object[k];
                      if (is_insert_polyline (_o->fixedtype))
                        {
                          parent = _o;
                          break;
                        }
                    }
                  if (parent && parent->tio.entity)
                    {
                      Dwg_Object_Ref *phdl = parent->tio.entity->ownerhandle;
                      if (phdl && phdl->absolute_ref
                          && phdl->absolute_ref != ms_ref
                          && phdl->absolute_ref != ps_ref)
                        continue; // owned by a block
                      if (!phdl || !phdl->absolute_ref)
                        {
                          // ownerless parent: mspace/pspace only
                          const BITCODE_RC em = parent->tio.entity->entmode;
                          if (em != 1 && em != 2)
                            continue;
                        }
                    }
                }
              error |= dwg_dxf_object (dat, o, &i); // assume ms
              continue;
            }
          if (ohdl->absolute_ref == ms_ref || ohdl->absolute_ref == ps_ref)
            {
              error |= dwg_dxf_object (dat, o, &i); // directly in ms/ps
              continue;
            }
          // Check if owner is an entity (SEQEND/VERTEX owned by
          // INSERT/POLYLINE) by resolving it and checking its owner's
          // absolute_ref.
          {
            Dwg_Object *owner_obj
                = dwg_resolve_handle (dwg, ohdl->absolute_ref);
            if (owner_obj && owner_obj->supertype == DWG_SUPERTYPE_ENTITY
                && owner_obj->tio.entity)
              {
                ohdl = owner_obj->tio.entity->ownerhandle;
                if (ohdl
                    && (ohdl->absolute_ref == ms_ref
                        || ohdl->absolute_ref == ps_ref))
                  error |= dwg_dxf_object (dat, o, &i); // sub-entity in ms
              }
            // else: skip (block entity owned by a different block)
          }
        }
    }
  else
    {
      // R13+: use owned-entity linked list (ATTRIB/VERTEX accessed via owner's
      // first_attrib/first_vertex pointers, not via the entity chain).
      obj = get_first_owned_entity (ms); // first_entity or entities[0]
      while (obj)
        {
          int i = obj->index;
          error |= dwg_dxf_object (dat, obj, &i);
          obj = get_next_owned_block_entity (ms, obj); // until last_entity
        }
      if (ps)
        {
          obj = get_first_owned_entity (ps);
          while (obj)
            {
              int i = obj->index;
              error |= dwg_dxf_object (dat, obj, &i);
              obj = get_next_owned_block_entity (ps, obj);
            }
        }
    }
  ENDSEC ();
  return error;
}

static void
dxf_skip_add (const BITCODE_RLL absref)
{
  BITCODE_RLL *s;
  if (!absref)
    return;
  s = (BITCODE_RLL *)realloc (dxf_skip,
                              (dxf_num_skip + 1) * sizeof (BITCODE_RLL));
  if (!s)
    return;
  dxf_skip = s;
  dxf_skip[dxf_num_skip++] = absref;
}

static BITCODE_T
dxf_resbuf_T (const Dwg_Data *restrict dwg, const Dwg_Resbuf *restrict rb)
{
  if (!rb->value.str.u.data)
    return NULL;
  if (rb->value.str.is_tu)
    return bit_TU_to_T (rb->value.str.u.wdata);
  return bit_TV_to_T (rb->value.str.u.data, dwg->header.codepage);
}

/* Appends the string of rb to s, frees s. A text over 250 chars comes as
   group 3 chunks, and the rest as group 1. */
static BITCODE_T
dxf_resbuf_append_T (const Dwg_Data *restrict dwg, BITCODE_T s,
                     const Dwg_Resbuf *restrict rb)
{
  BITCODE_T add = dxf_resbuf_T (dwg, rb);
  BITCODE_T r = NULL;
  char *u1, *u2, *u;
  if (!s || !add)
    return s ? s : add;
  u1 = bit_T_to_utf8 (s);
  u2 = bit_T_to_utf8 (add);
  if (u1 && u2
      && (u = (char *)malloc (strlen (u1) + strlen (u2) + 1)))
    {
      strcpy (u, u1);
      strcat (u, u2);
      r = bit_utf8_to_T (u);
      free (u);
    }
  bit_free_T_utf8 (u1, s);
  bit_free_T_utf8 (u2, add);
  free (add);
  if (!r)
    return s;
  free (s);
  return r;
}

/* Since r2018 an ATTRIB or ATTDEF can have multiple lines, with an embedded
   MTEXT. Saved to an earlier version AutoCAD writes the first line as single
   line attribute with the tag TAG_001, each further line as one more
   (TAG_002, ...), and the r2018 data in the XRECORD ACAD_MLATT of its
   extension dictionary: 70 mtext_type, 70 0, 70 number of the further lines,
   a 340 for each, 40, 2 the tag, 1 "Embedded Object", and the MTEXT groups.
   And the XRECORD ACAD_XREC_ROUNDTRIP. For a r2018+ DXF assemble the
   attribute as ODA does, and skip the further lines and the XRECORDs, and
   the dictionary when it has nothing else (GH #1687). */
#    define UPGRADE_MLATT(token, textfield)                                       \
  static void dxf_upgrade_MLATT_##token (Dwg_Data *restrict dwg,              \
                                         Dwg_Object *restrict obj)            \
  {                                                                           \
    Dwg_Entity_##token *_obj = obj->tio.entity->tio.token;                    \
    const BITCODE_H xdic = obj->tio.entity->xdicobjhandle;                    \
    Dwg_Object *dict, *xrec;                                                  \
    Dwg_Object_DICTIONARY *_dict;                                             \
    BITCODE_H mlatt, roundtrip;                                               \
    const Dwg_Resbuf *rb;                                                     \
    int n70 = 0, n10 = 0, n40 = 0, n71 = 0;                                   \
    BITCODE_RC mtext_type = 0;                                                \
    BITCODE_T tag = NULL, text = NULL, chunks = NULL;                         \
    Dwg_AcDbMTextObjectEmbedded *m;                                           \
    double dy;                                                                \
                                                                              \
    if (!_obj || _obj->mtext_type > 1 || !xdic || !xdic->absolute_ref)        \
      return;                                                                 \
    m = &_obj->mtext;                                                         \
    dict = dwg_resolve_handle_silent (dwg, xdic->absolute_ref);               \
    if (!dict || dict->fixedtype != DWG_TYPE_DICTIONARY                       \
        || !dict->tio.object->tio.DICTIONARY)                                 \
      return;                                                                 \
    mlatt = dwg_find_dicthandle (dwg, xdic, "ACAD_MLATT");                    \
    if (!mlatt || !mlatt->absolute_ref)                                       \
      return;                                                                 \
    xrec = dwg_resolve_handle_silent (dwg, mlatt->absolute_ref);              \
    if (!xrec || xrec->fixedtype != DWG_TYPE_XRECORD                          \
        || !xrec->tio.object->tio.XRECORD)                                    \
      return;                                                                 \
    /* check it first, then change the attribute */                           \
    for (rb = xrec->tio.object->tio.XRECORD->xdata; rb; rb = rb->nextrb)      \
      {                                                                       \
        if (rb->type == 70 && n70++ == 0)                                     \
          mtext_type = (BITCODE_RC)rb->value.i16;                             \
        else if (rb->type == 2 && !tag)                                       \
          tag = dxf_resbuf_T (dwg, rb);                                       \
        else if (rb->type == 3 && tag && !text)                               \
          chunks = dxf_resbuf_append_T (dwg, chunks, rb);                     \
        else if (rb->type == 1 && tag && !text                                \
                 && !(rb->value.str.is_tu                                     \
                          ? bit_eq_TU ("Embedded Object",                     \
                                       rb->value.str.u.wdata)                 \
                          : rb->value.str.u.data                              \
                                && !strcmp (rb->value.str.u.data,             \
                                            "Embedded Object")))              \
          {                                                                   \
            text = dxf_resbuf_append_T (dwg, chunks, rb);                     \
            chunks = NULL;                                                    \
          }                                                                   \
      }                                                                       \
    free (chunks);                                                            \
    if (mtext_type < 2 || !tag || !text)                                      \
      {                                                                       \
        free (tag);                                                           \
        free (text);                                                          \
        return;                                                               \
      }                                                                       \
    LOG_TRACE ("Upgrade the multi-line %s " FORMAT_HV " from ACAD_MLATT\n",   \
               obj->name, obj->handle.value);                                 \
    _obj->mtext_type = mtext_type;                                            \
    m->extrusion = _obj->extrusion;                                           \
    m->x_axis_dir.x = cos (_obj->rotation);                                   \
    m->x_axis_dir.y = sin (_obj->rotation);                                   \
    m->x_axis_dir.z = 0.0;                                                    \
    m->text_height = _obj->height;                                            \
    m->style = _obj->style;                                                   \
    m->attachment = 1;                                                        \
    m->flow_dir = 5;                                                          \
    m->linespace_style = 1;                                                   \
    m->linespace_factor = 1.0;                                                \
    /* as AutoCAD r2018 writes it: with the 70 1 ... 71 0 groups */           \
    m->is_not_annotative = 1;                                                 \
    m->default_flag = 1;                                                      \
    m->column_type = 0;                                                       \
    n70 = 0;                                                                  \
    for (rb = xrec->tio.object->tio.XRECORD->xdata; rb; rb = rb->nextrb)      \
      {                                                                       \
        switch (rb->type)                                                     \
          {                                                                   \
          case 70:                                                            \
            n70++;                                                            \
            break;                                                            \
          case 340:                                                           \
            if (n70 == 3)                                                     \
              dxf_skip_add (rb->value.absref);                                \
            break;                                                            \
          case 10:                                                            \
            if (!n10++)                                                       \
              {                                                               \
                m->ins_pt.x = rb->value.pt[0];                                \
                m->ins_pt.y = rb->value.pt[1];                                \
                m->ins_pt.z = rb->value.pt[2];                                \
              }                                                               \
            break;                                                            \
          case 40:                                                            \
            /* the first 40 is the one of the attribute */                    \
            if (n40++ == 1)                                                   \
              m->text_height = rb->value.dbl;                                 \
            break;                                                            \
          case 41:                                                            \
            m->rect_width = rb->value.dbl;                                    \
            break;                                                            \
          case 46:                                                            \
            m->rect_height = rb->value.dbl;                                   \
            break;                                                            \
          case 71:                                                            \
            if (!n71++)                                                       \
              m->attachment = rb->value.i16;                                  \
            break;                                                            \
          case 72:                                                            \
            m->flow_dir = rb->value.i16;                                      \
            break;                                                            \
          case 73:                                                            \
            m->linespace_style = rb->value.i16;                               \
            break;                                                            \
          case 44:                                                            \
            m->linespace_factor = rb->value.dbl;                              \
            break;                                                            \
          default:                                                            \
            break;                                                            \
          }                                                                   \
      }                                                                       \
    free (m->text);                                                           \
    m->text = text;                                                           \
    free (_obj->textfield);                                                   \
    _obj->textfield = bit_dup_T (text);                                       \
    free (_obj->tag);                                                         \
    _obj->tag = tag;                                                          \
    /* the alignment of the MTEXT attachment: top, middle, bottom row */      \
    if (m->attachment < 1 || m->attachment > 9)                               \
      m->attachment = 1;                                                      \
    _obj->horiz_alignment = (m->attachment - 1) % 3;                          \
    _obj->vert_alignment = 3 - (m->attachment - 1) / 3;                       \
    dy = _obj->vert_alignment == 3   ? m->text_height                         \
         : _obj->vert_alignment == 2 ? m->text_height / 2.0                   \
                                     : 0.0;                                   \
    _obj->alignment_pt.x = m->ins_pt.x;                                       \
    _obj->alignment_pt.y = m->ins_pt.y;                                       \
    _obj->ins_pt.x = m->ins_pt.x + dy * sin (_obj->rotation);                 \
    _obj->ins_pt.y = m->ins_pt.y - dy * cos (_obj->rotation);                 \
    /* skip the XRECORDs, and the dictionary when it has nothing else */      \
    dxf_skip_add (mlatt->absolute_ref);                                       \
    roundtrip = dwg_find_dicthandle (dwg, xdic, "ACAD_XREC_ROUNDTRIP");       \
    if (roundtrip)                                                            \
      dxf_skip_add (roundtrip->absolute_ref);                                 \
    _dict = dict->tio.object->tio.DICTIONARY;                                 \
    if (_dict->numitems == 1U + (roundtrip ? 1U : 0U))                        \
      dxf_skip_add (xdic->absolute_ref);                                      \
  }

UPGRADE_MLATT (ATTRIB, text_value)
UPGRADE_MLATT (ATTDEF, default_value)

void
dxf_skip_free (void)
{
  free (dxf_skip);
  dxf_skip = NULL;
  dxf_num_skip = 0;
}

void
dxf_upgrade_MLATT (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  dxf_skip_free ();
  if (dat->version < R_2018 || dat->from_version >= R_2018
      || dat->from_version < R_2000)
    return;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        continue;
      if (obj->fixedtype == DWG_TYPE_ATTRIB)
        dxf_upgrade_MLATT_ATTRIB (dwg, obj);
      else if (obj->fixedtype == DWG_TYPE_ATTDEF)
        dxf_upgrade_MLATT_ATTDEF (dwg, obj);
    }
  if (dxf_num_skip)
    qsort (dxf_skip, dxf_num_skip, sizeof (BITCODE_RLL), dxf_skip_cmp);
}

// check for valid ownerhandle. set to 0 if not
int
dxf_validate_DICTIONARY (Dwg_Object *obj)
{
  Dwg_Object_Ref *ownerhandle = obj->tio.object->ownerhandle;
  if (ownerhandle && !dwg_ref_object (obj->parent, ownerhandle))
    {
      LOG_INFO ("Wrong DICTIONARY.ownerhandle " FORMAT_HV "\n",
                ownerhandle->absolute_ref);
      ownerhandle->absolute_ref = 0;
      return 0;
    }
  return 1;
}

static int
dxf_objects_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  int i = 0;
  Dwg_Object *nod;

  SECTION (OBJECTS);
  // The NOD (Named Object Dict) must be always the very first OBJECT,
  // not just DICTIONARY. And not the first DICTIONARY, which may be an
  // extension dictionary.
  nod = dwg_find_nod (dwg);
  if (nod)
    error |= dwg_dxf_object (dat, nod, &i);
  for (i = 0; (BITCODE_BL)i < dwg->num_objects; i++)
    {
      const Dwg_Object *restrict obj = &dwg->object[i];
      if (obj == nod)
        continue;
      // LAYOUTPRINTCONFIG is an entity class without a block, written
      // as OBJECT
      if ((obj->supertype == DWG_SUPERTYPE_OBJECT
           && obj->fixedtype != DWG_TYPE_BLOCK_HEADER
           && !dwg_obj_is_control (obj))
          || obj->fixedtype == DWG_TYPE_LAYOUTPRINTCONFIG)
        error |= dwg_dxf_object (dat, obj, &i);
    }
  ENDSEC ();
  return error;
}

// The constant part of the ACDSDATA section, as AutoCAD writes it: the
// versions and the 6 schemas, with the schema indices 0 AcDb_Thumbnail_Schema,
// 1 AcDb3DSolid_ASM_Data and 4 built-in. Pairs of group code and value.
static const struct
{
  int code;
  const char *value;
} acds_schema_dxf[] = {
  { 70, "2" },
  { 71, "2" },
  { 0, "ACDSSCHEMA" },
  { 90, "0" },
  { 1, "AcDb_Thumbnail_Schema" },
  { 2, "AcDbDs::ID" },
  { 280, "10" },
  { 91, "8" },
  { 2, "Thumbnail_Data" },
  { 280, "15" },
  { 91, "0" },
  { 101, "ACDSRECORD" },
  { 95, "0" },
  { 90, "2" },
  { 2, "AcDbDs::TreatedAsObjectData" },
  { 280, "1" },
  { 291, "1" },
  { 101, "ACDSRECORD" },
  { 95, "0" },
  { 90, "3" },
  { 2, "AcDbDs::Legacy" },
  { 280, "1" },
  { 291, "1" },
  { 101, "ACDSRECORD" },
  { 1, "AcDbDs::ID" },
  { 90, "4" },
  { 2, "AcDs:Indexable" },
  { 280, "1" },
  { 291, "1" },
  { 101, "ACDSRECORD" },
  { 1, "AcDbDs::ID" },
  { 90, "5" },
  { 2, "AcDbDs::HandleAttribute" },
  { 280, "7" },
  { 282, "1" },
  { 0, "ACDSSCHEMA" },
  { 90, "1" },
  { 1, "AcDb3DSolid_ASM_Data" },
  { 2, "AcDbDs::ID" },
  { 280, "10" },
  { 91, "8" },
  { 2, "ASM_Data" },
  { 280, "15" },
  { 91, "0" },
  { 101, "ACDSRECORD" },
  { 95, "1" },
  { 90, "2" },
  { 2, "AcDbDs::TreatedAsObjectData" },
  { 280, "1" },
  { 291, "1" },
  { 101, "ACDSRECORD" },
  { 95, "1" },
  { 90, "3" },
  { 2, "AcDbDs::Legacy" },
  { 280, "1" },
  { 291, "1" },
  { 101, "ACDSRECORD" },
  { 1, "AcDbDs::ID" },
  { 90, "4" },
  { 2, "AcDs:Indexable" },
  { 280, "1" },
  { 291, "1" },
  { 101, "ACDSRECORD" },
  { 1, "AcDbDs::ID" },
  { 90, "5" },
  { 2, "AcDbDs::HandleAttribute" },
  { 280, "7" },
  { 282, "1" },
  { 0, "ACDSSCHEMA" },
  { 90, "2" },
  { 1, "AcDbDs::TreatedAsObjectDataSchema" },
  { 2, "AcDbDs::TreatedAsObjectData" },
  { 280, "1" },
  { 91, "0" },
  { 0, "ACDSSCHEMA" },
  { 90, "3" },
  { 1, "AcDbDs::LegacySchema" },
  { 2, "AcDbDs::Legacy" },
  { 280, "1" },
  { 91, "0" },
  { 0, "ACDSSCHEMA" },
  { 90, "4" },
  { 1, "AcDbDs::IndexedPropertySchema" },
  { 2, "AcDs:Indexable" },
  { 280, "1" },
  { 91, "0" },
  { 0, "ACDSSCHEMA" },
  { 90, "5" },
  { 1, "AcDbDs::HandleAttributeSchema" },
  { 2, "AcDbDs::HandleAttribute" },
  { 280, "7" },
  { 91, "1" },
  { 284, "1" },
};

// New ACDSDATA r2013+ section: the constant ACDSSCHEMA elements, and the
// ACDSRECORDs with the SAB data of the ACIS entities. The entities have no
// data then. Also the other records read, i.e. the thumbnail.
static int
dxf_acds_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  unsigned num, i;
  AcDs_Rec *rec = acds_collect_records (dwg, &num);
  if (!rec)
    return 0;
  SECTION (ACDSDATA);
  for (i = 0; i < sizeof (acds_schema_dxf) / sizeof (acds_schema_dxf[0]); i++)
    {
      GROUP (acds_schema_dxf[i].code);
      fprintf (dat->fh, "%s\r\n", acds_schema_dxf[i].value);
    }
  for (i = 0; i < num; i++)
    {
      RECORD (ACDSRECORD);
      GROUP (90);
      fprintf (dat->fh, "%u\r\n", (unsigned)rec[i].schidx);
      GROUP (2);
      fprintf (dat->fh, "AcDbDs::ID\r\n");
      GROUP (280);
      fprintf (dat->fh, "10\r\n");
      GROUP (320);
      fprintf (dat->fh, "%llX\r\n", (unsigned long long)rec[i].handle);
      GROUP (2);
      fprintf (dat->fh, "%s\r\n",
               rec[i].schidx == ACDS_SCHEMA_THUMBNAIL ? "Thumbnail_Data"
                                                      : "ASM_Data");
      GROUP (280);
      fprintf (dat->fh, "15\r\n");
      GROUP (94);
      fprintf (dat->fh, "%" PRIuSIZE "\r\n", rec[i].size);
      VALUE_BINARY (rec[i].data, rec[i].size, 310);
    }
  ENDSEC ();
  free (rec);
  return 0;
}

GCC30_DIAG_IGNORE (-Wformat-nonliteral)
// TODO: Beware, there's also a new ACDSDATA section, with ACDSSCHEMA elements
// and the Thumbnail_Data (per block?)
static int
dxf_thumbnail_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  const Dwg_Chain *pic = &dwg->thumbnail;
  const size_t size = dwg_thumbnail_payload_size (pic);
  if (size > 10)
    {
      SECTION (THUMBNAILIMAGE);
      VALUE_RL (size, 90);
      VALUE_BINARY (pic->chain + pic->byte, size, 310);
      ENDSEC ();
    }
  return 0;
}

AFL_GCC_TOOBIG
EXPORT int
dwg_write_dxf (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  int error;
  bool repeat_blocks;
  // struct Dwg_Header *obj = &dwg->header;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (dat->from_version == R_INVALID)
    dat->from_version = dwg->header.from_version;
  error = upgrade_REPEAT (dwg, dat, &repeat_blocks);
  if (error)
    return error;
  dxf_upgrade_MLATT (dat, dwg);
  // the pre-R13 output walks BLOCK_HEADER.entities, and has no LWPOLYLINE
  // and MTEXT
  preR13_skipped = 0;
  if (dat->from_version >= R_13b1 && dat->version < R_13b1)
    {
      // every r13+ entity has a handle
      dwg->header_vars.HANDLING = 1;
      error = fill_owned_entities (dwg);
      if (error < DWG_ERR_CRITICAL)
        error = downconvert_LWPOLYLINE (dwg);
      if (error < DWG_ERR_CRITICAL)
        error = downconvert_MTEXT (dwg);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }
  // R2004+ walks the lists of the owned entities, R13-R2000 has the chains
  else if (dat->from_version >= R_13b1 && dat->from_version <= R_2000
           && dat->version >= R_2004)
    {
      error = list_owned_entities (dwg);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }
  // The text of a DXF before r2007 is in the codepage of the drawing, the
  // $DWGCODEPAGE: the strings are converted to it.
  dat->codepage = dwg->header.codepage;
  // Propagate the input-format flags, the specs check them.
  dat->opts |= dwg->opts & DWG_OPTS_IN;
  if (dwg->dirty_refs)
    dwg_resolve_objectrefs_silent (dwg);
  if (dwg->header.version <= R_2000 && dwg->header.from_version > R_2000)
    dwg_fixup_BLOCKS_entities (dwg);

  VALUE_TEXT_U8 (dwg_api_package_string (), 999);

  // A minimal header requires only $ACADVER, $HANDSEED, and then ENTITIES
  // see https://pythonhosted.org/ezdxf/dxfinternals/filestructure.html
  // But a r13+ DXF needs the TABLES the entities refer to.
  dxf_header_write (dat, dwg);

  if (minimal && !repeat_blocks && dat->version >= R_13b1)
    {
      if (dxf_tables_write (dat, dwg) >= DWG_ERR_CRITICAL)
        goto fail;
    }
  else if (!minimal || repeat_blocks)
    {
      // if downgraded to r13, but we still have classes, keep the
      // classes. No CLASSES before r13.
      if (dat->version >= R_13b1
          && ((dat->from_version >= R_13b1 && dwg->num_classes)
              || dat->version >= R_2000))
        {
          if (dxf_classes_write (dat, dwg) >= DWG_ERR_CRITICAL)
            goto fail;
        }
      SINCE (R_2_20)
      {
        if (dxf_tables_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
        if (dxf_blocks_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
      }
    }

  if (dxf_entities_write (dat, dwg) >= DWG_ERR_CRITICAL)
    goto fail;

  if (!minimal)
    {
      SINCE (R_13b1)
      {
        if (dxf_objects_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
      }
      SINCE (R_2013)
      {
        if (dxf_acds_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
      }
      SINCE (R_2000b)
      {
        if (dxf_thumbnail_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
      }
    }
  RECORD (EOF);
  if (preR13_skipped)
    LOG_WARN ("%u entities skipped, which a pre-R13 DXF does not have",
              preR13_skipped);
  dxf_skip_free ();
  return 0;
fail:
  dxf_skip_free ();
  return 1;
}
AFL_GCC_POP

#  endif /* DWG_PLUGIN_SPEC */

#endif // DISABLE_DXF
#undef IS_PRINT
#undef IS_DXF
