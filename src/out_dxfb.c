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
 * out_dxfb.c: write as Binary DXF
 * written by Reini Urban
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define IS_DXF
#include "common.h"
#include "bits.h"
#include "dwg.h"
#include "decode.h"
#include "classes.h"
#include "dynapi.h"
#include "encode.h"
#include "acds.h"
// #include "decode_r11.h"
#include "out_dxf.h"
#include "geom.h"

#define DWG_LOGLEVEL loglevel
#include "logging.h"

/* the current version per spec block. */
static unsigned int cur_ver = 0;
static char buf[4096];
static BITCODE_BL rcount1, rcount2;
/* the entities skipped, which a pre-R13 DXF does not have */
static unsigned preR13_skipped;
/* A pre-R13 DXF of a r13+ drawing: only with the groups of that time */
#define DXF_PRE_R13_FROM_LATER                                                \
  (dat->version < R_13b1 && dat->from_version >= R_13b1)

// imported
#ifndef _DWG_API_H_
Dwg_Object *dwg_obj_generic_to_object (const void *restrict obj,
                                       int *restrict error);
#endif

// private
static int dxfb_common_entity_handle_data (Bit_Chain *restrict dat,
                                           const Dwg_Object *restrict obj);
static int dwg_dxfb_object (Bit_Chain *restrict dat,
                            const Dwg_Object *restrict obj, int *restrict);
static int dxfb_3dsolid (Bit_Chain *restrict dat,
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
static void dxfb_CMC (Bit_Chain *restrict dat, Dwg_Color *restrict color,
                      const int dxf, const int opt);
static char *dxfb_T_to_text (const Bit_Chain *restrict dat,
                             const BITCODE_T restrict s);
static void dxfb_write_T (Bit_Chain *restrict dat, const BITCODE_T restrict s,
                          const int dxf);
static void dxfb_write_utf8 (Bit_Chain *restrict dat, const char *restrict u8,
                             const int dxf);

/* Binary DXF stores multi-byte values least-significant-byte-first, as the
   bit_read_* readers expect. Write them explicitly LE, independent of the
   host byte order, so the output is identical on big-endian hosts. */
static void
dxfb_write_rs (FILE *fh, const BITCODE_RS s)
{
  const unsigned char b[2]
      = { (unsigned char)(s & 0xff), (unsigned char)((s >> 8) & 0xff) };
  fwrite (b, 2, 1, fh);
}
static void
dxfb_write_rl (FILE *fh, const BITCODE_RL l)
{
  const unsigned char b[4]
      = { (unsigned char)(l & 0xff), (unsigned char)((l >> 8) & 0xff),
          (unsigned char)((l >> 16) & 0xff),
          (unsigned char)((l >> 24) & 0xff) };
  fwrite (b, 4, 1, fh);
}
static void
dxfb_write_rll (FILE *fh, const BITCODE_RLL v)
{
  unsigned char b[8];
  int i;
  for (i = 0; i < 8; i++)
    b[i] = (unsigned char)((v >> (i * 8)) & 0xff);
  fwrite (b, 8, 1, fh);
}
static void
dxfb_write_rd (FILE *fh, const double d)
{
  union
  {
    double d;
    BITCODE_RLL u;
  } u;
  u.d = d;
  dxfb_write_rll (fh, u.u);
}
/*static void dxfb_cvt_tablerecord (Bit_Chain *restrict dat,
                                  const Dwg_Object *restrict obj,
                                  char *restrict name, const int dxf); */

/* The UTF-8 of a UTF-16 string (R2007+ source). Before R2007 the DXF text is
   in the $DWGCODEPAGE, so non-ASCII characters are written as \U+XXXX there.
 */
static char *
dxfb_convert_TU (const Bit_Chain *restrict dat, const BITCODE_TU wstr)
{
  char *u8 = bit_TU_to_utf8 (wstr);
  if (u8 && dat->version < R_2007)
    {
      size_t len = 0, n = 0;
      bool nonascii = false;
      char *d, *e;
      for (const unsigned char *s = (const unsigned char *)u8; *s; s++)
        if (*s >= 0x80)
          {
            nonascii = true;
            break;
          }
      if (!nonascii)
        return u8;
      while (wstr[len])
        len++;
      e = d = (char *)malloc ((7 * len) + 1);
      if (!e)
        return u8;
      for (n = 0; n < len; n++)
        {
          if (wstr[n] < 0x80)
            *d++ = (char)wstr[n];
          else
            d += sprintf (d, "\\U+%04X", (unsigned)wstr[n]);
        }
      *d = '\0';
      free (u8);
      return e;
    }
  return u8;
}

/*--------------------------------------------------------------------------------
 * MACROS
 */

#define ACTION dxfb

#define FMT_H "%" PRIX64
#define FIELD(nam, type)
#define FIELDG(nam, type, dxf)                                                \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_##type (nam, dxf);                                                \
    }
#define SUB_FIELD(o, nam, type, dxf) FIELDG (o.nam, type, dxf)

#define HEADER_VALUE(nam, type, dxf, value)                                   \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        GROUP (9);                                                            \
        fprintf (dat->fh, "$%s%c", #nam, 0);                                  \
        VALUE_##type (value, dxf);                                            \
      }                                                                       \
  }

#define HEADER_VAR(nam, type, dxf)                                            \
  HEADER_VALUE (nam, type, dxf, dwg->header_vars.nam)
#define HEADER_VALUE_TEXT(nam, dxf, value)                                    \
  HEADER_VALUE (nam, TEXT, dxf, value)

#define FIELD_CAST(nam, type, cast, dxf) FIELDG (nam, cast, dxf)
#define SUB_FIELD_CAST(o, nam, type, cast, dxf) FIELDG (o.nam, cast, dxf)
#define FIELD_TRACE(nam, type)
// a raw C string, written as it is
#define VALUE_TEXT(value, dxf)                                                \
  {                                                                           \
    GROUP (dxf);                                                              \
    fprintf (dat->fh, "%s%c", value, 0);                                      \
  }
// a raw UTF-8 C string
#define VALUE_TEXT_U8(value, dxf)                                             \
  {                                                                           \
    dxfb_write_utf8 (dat, value, dxf);                                        \
  }
// a raw wide string
#define VALUE_TEXT_TU(wstr, dxf)                                              \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        char *_u8 = dxfb_convert_TU (dat, wstr);                              \
        GROUP (dxf);                                                          \
        if (_u8)                                                              \
          fprintf (dat->fh, "%s%c", _u8, 0);                                  \
        else                                                                  \
          fprintf (dat->fh, "%c", 0);                                         \
        free (_u8);                                                           \
      }                                                                       \
  }
#define VALUE_TVc(value, dxf) VALUE_TEXT ("" value, dxf)
#define VALUE_TFF(str, dxf) VALUE_TEXT (str, dxf)
/* A Dwg_String of any encoding. It is converted to the encoding of the DXF:
   UTF-8 since r2007, else the dat->codepage. */
#define VALUE_T(value, dxf)                                                   \
  {                                                                           \
    dxfb_write_T (dat, value, dxf);                                           \
  }
#define VALUE_TV(value, dxf) VALUE_T (value, dxf)
#define VALUE_TU(value, dxf) VALUE_T (value, dxf)
#define VALUE_T0(value, dxf)                                                  \
  if (!bit_empty_T (value))                                                   \
  VALUE_T (value, dxf)
#define VALUE_TV0(value, dxf)                                                 \
  {                                                                           \
    VALUE_T0 (value, dxf)                                                     \
  }
#define VALUE_BINARY(value, size, dxf)                                          \
  {                                                                             \
    if (dxf && value && size)                                                   \
    {                                                                           \
      long _len = (long)(size);                                                 \
      const BITCODE_RC *_v = (const BITCODE_RC *)(value);                       \
      do                                                                        \
        {                                                                       \
          BITCODE_RC _l = (BITCODE_RC)(_len > 127 ? 127 : _len < 0 ? 0 : _len); \
          GROUP (dxf);                                                          \
          fwrite (&_l, 1, 1, dat->fh);                                          \
          if (_v && _l)                                                         \
            fwrite (_v, 1, _l, dat->fh);                                        \
          _v += _l;                                                             \
          _len -= _l;                                                           \
        }                                                                       \
      while (_len > 0);                                                         \
    }                                                                           \
  }
#define FIELD_BINARY(name, size, dxf) VALUE_BINARY (_obj->name, size, dxf)
// R2007+ TABLE cell string values: UTF-16LE bytes, written as DXF 1, as in
// out_dxf.c
#define TABLE_VALUE_SIZE_DXF 0
#define FIELD_TABLE_STRING(nam, size, dxf)                                    \
  if (dxf)                                                                    \
    {                                                                         \
      const BITCODE_BL _tn = (size) / 2;                                      \
      const unsigned char *_tb = (const unsigned char *)_obj->nam;            \
      BITCODE_RS *_tu = (BITCODE_RS *)calloc (_tn + 1, sizeof (BITCODE_RS));  \
      if (_tu)                                                                \
        {                                                                     \
          for (BITCODE_BL _ti = 0; _tb && _ti < _tn; _ti++)                   \
            _tu[_ti] = (BITCODE_RS)(_tb[2 * _ti] | (_tb[2 * _ti + 1] << 8));  \
          VALUE_TEXT_TU (_tu, 1);                                             \
          free (_tu);                                                         \
        }                                                                     \
    }

#define FIELD_VALUE(nam) _obj->nam
#define ANYCODE -1
// a null-terminated string of the value as %X
#define VALUE_HANDLE(ref, nam, handle_code, dxf)                              \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        char _s[18];                                                          \
        snprintf (_s, sizeof (_s), FMT_H, ref ? ref->absolute_ref : 0UL);     \
        _s[sizeof (_s) - 1] = '\0';                                           \
        VALUE_TEXT (_s, dxf);                                                 \
      }                                                                       \
  }
// TODO: try to resolve the handle. rather write 0 than in invalid handle:
// if (_obj->nam->obj) ...
#define FIELD_HANDLE(nam, handle_code, dxf)                                   \
  {                                                                           \
    if (dxf == 6)                                                             \
      FIELD_HANDLE_NAME (nam, dxf, LTYPE)                                     \
    else if (dxf == 2)                                                        \
      FIELD_HANDLE_NAME (nam, dxf, BLOCK_HEADER)                              \
    else if (dxf == 3)                                                        \
      FIELD_HANDLE_NAME (nam, dxf, DIMSTYLE)                                  \
    else if (dxf == 7)                                                        \
      FIELD_HANDLE_NAME (nam, dxf, STYLE)                                     \
    else if (dxf == 8)                                                        \
      FIELD_HANDLE_NAME (nam, dxf, LAYER)                                     \
    else                                                                      \
      VALUE_HANDLE (_obj->nam, nam, handle_code, dxf);                        \
  }
#define FIELD_HANDLE0(nam, handle_code, dxf)                                  \
  {                                                                           \
    if (dxf && _obj->nam && _obj->nam->absolute_ref)                          \
      FIELD_HANDLE (nam, handle_code, dxf);                                   \
  }
#define SUB_FIELD_HANDLE(o, nam, handle_code, dxf)                            \
  VALUE_HANDLE (_obj->o.nam, nam, handle_code, dxf)
#define SUB_FIELD_HANDLE0(o, nam, handle_code, dxf)                           \
  {                                                                           \
    if (dxf && _obj->o.nam && _obj->o.nam->absolute_ref)                      \
      VALUE_HANDLE (_obj->o.nam, nam, handle_code, dxf)                       \
  }

#define GROUP(code)                                                           \
  if (dat->version < R_14)                                                    \
    {                                                                         \
      if (code >= 255)                                                        \
        {                                                                     \
          const BITCODE_RS icode = (BITCODE_RS)(code);                        \
          fputc (0xff, dat->fh);                                              \
          dxfb_write_rs (dat->fh, icode);                                     \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          uint8_t icode = (uint8_t)((code) & 0xff);                           \
          fwrite (&icode, 1, 1, dat->fh);                                     \
        }                                                                     \
    }                                                                         \
  else                                                                        \
    {                                                                         \
      const BITCODE_RS icode = (BITCODE_RS)(code);                            \
      dxfb_write_rs (dat->fh, icode);                                         \
    }
// an empty group before r13, as out_dxf.c. E.g. the LTYPE description
#define FIELD_TV(nam, dxf)                                                    \
  if ((_obj->nam != NULL || dat->version < R_13b1) && dxf != 0)               \
    VALUE_T (_obj->nam, dxf)
#define FIELD_TU(nam, dxf) FIELD_TV (nam, dxf)
#define FIELD_T(nam, dxf)                                                     \
  {                                                                           \
    FIELD_TV (nam, dxf)                                                       \
  }
// Group codes 310-319 hold binary chunks of len bytes, not strings
#define FIELD_TF(nam, len, dxf)                                               \
  {                                                                           \
    if ((dxf) >= 310 && (dxf) <= 319)                                         \
      {                                                                       \
        VALUE_BINARY (_obj->nam, len, dxf)                                    \
      }                                                                       \
    else                                                                      \
      VALUE_TEXT (_obj->nam, dxf)                                             \
  }
#define FIELD_TFF(nam, len, dxf) VALUE_TEXT (_obj->nam, dxf)

// skip if 0
#define FIELD_RD0(nam, dxf) FIELD_BD0 (nam, dxf)
#define FIELD_BD0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0.0)                                                     \
      FIELD_BD (nam, dxf)                                                     \
  }
// for scale (1.0, 1.0, 1.0) and width_factor
#define FIELD_RD1(nam, dxf) FIELD_BD1 (nam, dxf)
#define FIELD_BD1(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 1.0)                                                     \
      FIELD_BD (nam, dxf)                                                     \
  }
#define FIELD_BL0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_BL (nam, dxf)                                                     \
  }
#define SUB_FIELD_BL0(o, nam, dxf)                                            \
  {                                                                           \
    if (_obj->o.nam != 0)                                                     \
      SUB_FIELD_BL (o, nam, dxf)                                              \
  }
#define FIELD_BS0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_BS (nam, dxf)                                                     \
  }
#define FIELD_BSd0(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 0)                                                       \
      FIELD_BSd (nam, dxf)                                                     \
  }
#define FIELD_BS1(nam, dxf)                                                   \
  {                                                                           \
    if (_obj->nam != 1)                                                       \
      FIELD_BS (nam, dxf)                                                     \
  }
#define FIELD_B0(nam, dxf)                                                    \
  {                                                                           \
    if (_obj->nam)                                                            \
      FIELD_B (nam, dxf)                                                      \
  }
#define FIELD_B1(nam, dxf)                                                    \
  {                                                                           \
    if (!_obj->nam)                                                           \
      FIELD_B (nam, dxf)                                                      \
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
  if (!bit_empty_T (_obj->nam))                                               \
    {                                                                         \
      FIELD_T (nam, dxf)                                                      \
    }
#define FIELD_TV0(nam, dxf) VALUE_TV0 (_obj->nam, dxf)
// a double stored as string
#define FIELD_D2T(nam, dxf)                                                   \
  {                                                                           \
    char *_text = bit_T_to_utf8 (_obj->nam);                                  \
    VALUE_RD (_text ? strtod (_text, NULL) : 0.0, dxf);                       \
    bit_free_T_utf8 (_text, _obj->nam);                                       \
  }

#define HEADER_TV(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_T (dwg->header_vars.nam, dxf);                                      \
  }
#define HEADER_TU(nam, dxf) HEADER_TV (nam, dxf)
#define HEADER_T(nam, dxf) HEADER_TV (nam, dxf)
#define HEADER_T0(nam, dxf)                                                   \
  if (dxf && !bit_empty_T (_obj->nam))                                        \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_T (_obj->nam, dxf);                                               \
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
#define SECTION(token)                                                        \
  VALUE_TEXT ("SECTION", 0);                                                  \
  VALUE_TEXT (#token, 2)
#define ENDSEC() VALUE_TEXT ("ENDSEC", 0)
#define TABLE(token)                                                          \
  VALUE_TEXT ("TABLE", 0);                                                    \
  VALUE_TEXT (#token, 2)
#define ENDTAB() VALUE_TEXT ("ENDTAB", 0)
#define RECORD(token) VALUE_TEXT (#token, 0)
#define RECORDs(record) VALUE_TEXT (_XSTR (record), 0)
#define SUBCLASS(text)                                                        \
  if (dat->version >= R_13b1)                                                 \
      VALUE_TEXT (#text, 100)

/*
#define VALUE(code, value) \
  { \
    GCC30_DIAG_IGNORE (-Wformat-nonliteral) \
    snprintf (buf, 4096, "%3i\n%s\n", code, dxfb_format (code)); \
    fprintf(dat->fh, buf, value); \
    GCC_DIAG_RESTORE \
  }
 */

#define FIELD_HANDLE_N(nam, vcount, handle_code, dxf)                         \
  FIELD_HANDLE (nam, handle_code, dxf)

#define FIELD_B(nam, dxf) FIELD_RC (nam, dxf)
#define FIELD_BB(nam, dxf) FIELD_RC (nam, dxf)
#define FIELD_3B(nam, dxf) FIELD_RC (nam, dxf)
#define FIELD_BS(nam, dxf) FIELD_RS (nam, dxf)
#define FIELD_BSd(nam, dxf) FIELD_RS (nam, dxf)
#define FIELD_BL(nam, dxf) FIELD_RL (nam, dxf)
#define HEADER_BLL(nam, dxf) HEADER_RLL (nam, dxf)
#define FIELD_BD(nam, dxf) FIELD_RD (nam, dxf)

#define HEADER_9(nam)                                                         \
  {                                                                           \
    GROUP (9);                                                                \
    fprintf (dat->fh, "$%s%c", #nam, 0);                                      \
  }
#define VALUE(value, type, dxf) VALUE_##type (value, dxf)
#define VALUE_B(value, dxf) VALUE_INT (value, dxf)
#define VALUE_BB(value, dxf) VALUE_INT (value, dxf)
#define VALUE_3B(value, dxf) VALUE_INT (value, dxf)
#define VALUE_RCs(value, dxf) VALUE_INT (value, dxf)
#define VALUE_BS(value, dxf) VALUE_INT (value, dxf)
#define VALUE_BL(value, dxf) VALUE_INT (value, dxf)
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
// before r13 by the type of the group: e.g. the 67 is an int16
#define VALUE_RC(value, dxf)                                                  \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        if (((dxf) >= 280 && (dxf) <= 289)                                    \
            || (dat->version < R_13b1                                         \
                && dwg_resbuf_value_type (dxf) == DWG_VT_INT16))              \
          {                                                                     \
            const BITCODE_RS _s = (BITCODE_RS)(BITCODE_RC)(value);            \
            GROUP (dxf);                                                        \
            dxfb_write_rs (dat->fh, _s);                                      \
          }                                                                     \
        else                                                                  \
          {                                                                   \
            BITCODE_RC _c = (BITCODE_RC)(value);                              \
            GROUP (dxf);                                                      \
            fwrite (&_c, 1, 1, dat->fh);                                      \
          }                                                                   \
      }                                                                       \
  }
#define VALUE_RS(value, dxf)                                                  \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        const BITCODE_RS _s = (BITCODE_RS)(value);                            \
        GROUP (dxf);                                                          \
        dxfb_write_rs (dat->fh, _s);                                          \
      }                                                                       \
  }
#define VALUE_RSd(value, dxf) VALUE_RS (value, dxf)
#define VALUE_BSd(value, dxf) VALUE_RS (value, dxf)
#define VALUE_RL(value, dxf)                                                  \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        const BITCODE_RL _s = (BITCODE_RL)value;                              \
        GROUP (dxf);                                                          \
        dxfb_write_rl (dat->fh, _s);                                          \
      }                                                                       \
  }
#define VALUE_RLd(value, dxf) VALUE_RL (value, dxf)
#define VALUE_RLL(value, dxf)                                                 \
  {                                                                           \
    if (dxf)                                                                  \
      {                                                                       \
        const BITCODE_RLL _s = (BITCODE_RLL)value;                            \
        GROUP (dxf);                                                          \
        dxfb_write_rll (dat->fh, _s);                                         \
      }                                                                       \
  }
#define VALUE_BLL(value, dxf) VALUE_RLL (value, dxf)
// most DXFB FIELD_RC are written as int16 actually
// we need to check dwg_resbuf_value_type()
#define FIELD_RC(nam, dxf) VALUE_INT (_obj->nam, dxf)
#define VALUE_INT(value, dxf)                                                 \
  {                                                                           \
    if (dxf != 0)                                                             \
      switch (dwg_resbuf_value_type (dxf))                                    \
        {                                                                     \
        case DWG_VT_BOOL:                                                     \
          VALUE_RC (value, dxf);                                              \
          break;                                                              \
        case DWG_VT_INT8:                                                     \
        case DWG_VT_INT16:                                                    \
          VALUE_RS (value, dxf);                                              \
          break;                                                              \
        case DWG_VT_INT32:                                                    \
          VALUE_RL (value, dxf);                                              \
          break;                                                              \
        case DWG_VT_INT64:                                                    \
          VALUE_RLL (value, dxf);                                             \
          break;                                                              \
        case DWG_VT_STRING:                                                   \
        case DWG_VT_POINT3D:                                                  \
        case DWG_VT_REAL:                                                     \
        case DWG_VT_BINARY:                                                   \
        case DWG_VT_HANDLE:                                                   \
        case DWG_VT_OBJECTID:                                                 \
        case DWG_VT_INVALID:                                                  \
        default:                                                              \
          LOG_ERROR ("Unhandled VALUE_INT code %d", dxf);                     \
        }                                                                     \
  }

#define VALUE_3BD(value, dxf)                                                 \
  {                                                                           \
    VALUE_RD (value.x, dxf);                                                  \
    VALUE_RD (value.y, dxf + 10);                                             \
    VALUE_RD (value.z, dxf + 20);                                             \
  }
#define HEADER_RC(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_INT (dwg->header_vars.nam, dxf);                                    \
  }
#define HEADER_RC0(nam, dxf)                                                  \
  if (dwg->header_vars.nam)                                                   \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_INT (dwg->header_vars.nam, dxf);                                  \
    }
#define HEADER_RS0(nam, dxf)                                                  \
  if (dwg->header_vars.nam)                                                   \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_RS (dwg->header_vars.nam, dxf);                                   \
    }
#define HEADER_B(nam, dxf) HEADER_RC (nam, dxf)
#define FIELD_RS(nam, dxf) VALUE_INT (_obj->nam, dxf)
#define HEADER_RS(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_RS (dwg->header_vars.nam, dxf);                                     \
  }
#define HEADER_RSd(nam, dxf)                                                  \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_RSd (dwg->header_vars.nam, dxf);                                    \
  }
#define VALUE_RD(value, dxf)                                                  \
  {                                                                           \
    if (dxf)                                                                  \
    {                                                                         \
      const double d = (value);                                               \
      GROUP (dxf);                                                            \
      dxfb_write_rd (dat->fh, d);                                             \
    }                                                                         \
  }
#define FIELD_RD(nam, dxf) VALUE_BD (_obj->nam, dxf)
#define HEADER_RD(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_BD (dwg->header_vars.nam, dxf);                                     \
  }

#define FIELD_RL(nam, dxf) VALUE_INT (_obj->nam, dxf)
#define HEADER_RL(nam, dxf)                                                   \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_INT (dwg->header_vars.nam, dxf);                                    \
  }

#define HEADER_B(nam, dxf) HEADER_RC (nam, dxf)
#define HEADER_BS(nam, dxf) HEADER_RS (nam, dxf)
#define HEADER_BSd(nam, dxf) HEADER_RS (nam, dxf)
#define HEADER_BD(nam, dxf) HEADER_RD (nam, dxf)
#define HEADER_BL(nam, dxf) HEADER_RL (nam, dxf)
#define HEADER_BLd(nam, dxf) HEADER_RL (nam, dxf)

#define FIELD_DATAHANDLE(nam, code, dxf)                                      \
  {                                                                           \
    Dwg_Object_Ref *ref = _obj->nam;                                          \
    HEADER_9 (nam);                                                           \
    VALUE_H (ref ? ref->handleref.value : 0UL, dxf);                          \
  }
// I would rather assume 8-byte LE
#define VALUE_H(value, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      char _s[18];                                                            \
      snprintf (_s, sizeof (_s), FMT_H, (BITCODE_RLL)(value));                \
      _s[sizeof (_s) - 1] = '\0';                                             \
      VALUE_TEXT (_s, dxf);                                                   \
    }
#define HEADER_H(nam, dxf)                                                    \
  if (dxf)                                                                    \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_HANDLE (dwg->header_vars.nam, nam, 0, dxf);                       \
    }
#define HEADER_H0(nam, dxf)                                                   \
  if (dxf && dwg->header_vars.nam && dwg->header_vars.nam->absolute_ref)      \
    {                                                                         \
      HEADER_9 (nam);                                                         \
      VALUE_H (dwg->header_vars.nam->absolute_ref, dxf);                      \
    }

#define HANDLE_NAME(nam, code, table)                                         \
  VALUE_HANDLE_NAME (dwg->header_vars.nam, dxf, table)
// TODO: convert STANDARD to Standard?
#define VALUE_HANDLE_NAME(value, dxf, table)                                  \
  {                                                                           \
    Dwg_Object_Ref *ref = value;                                              \
    if (dat->version < R_13b1) /* as out_dxf.c */                             \
      {                                                                       \
        Dwg_Object *_o = ref ? dwg_ref_object ((Dwg_Data *)dwg, ref) : NULL;  \
        if (_o && _o->supertype == DWG_SUPERTYPE_OBJECT                       \
            && _o->fixedtype == DWG_TYPE_##table && _o->tio.object            \
            && _o->tio.object->tio.table)                                     \
          dxfb_preR13_record_name (dat, _o, _o->tio.object->tio.table->name,  \
                                   dxf);                                      \
        else                                                                  \
          dxfb_preR13_index_name (dat, (Dwg_Data *)dwg, ref, #table, dxf);    \
      }                                                                       \
    else                                                                      \
      {                                                                       \
        if (ref && obj && obj->parent                                         \
            && (!ref->obj || ref->obj->supertype != DWG_SUPERTYPE_OBJECT      \
                || ref->obj->fixedtype != DWG_TYPE_##table))                  \
          ref->obj = dwg_resolve_handle (obj->parent, ref->absolute_ref);     \
        if (ref && ref->obj && ref->obj->supertype == DWG_SUPERTYPE_OBJECT    \
            && ref->obj->fixedtype == DWG_TYPE_##table)                       \
          VALUE_T (ref->obj->tio.object->tio.table->name, dxf)                \
        else                                                                  \
          VALUE_TEXT (dxf == 8 ? "0" : "", dxf)                               \
      }                                                                       \
  }
#define FIELD_HANDLE_NAME(nam, dxf, table)                                    \
  VALUE_HANDLE_NAME (_obj->nam, dxf, table)
#define SUB_FIELD_HANDLE_NAME(ob, nam, dxf, table)                            \
  VALUE_HANDLE_NAME (_obj->ob.nam, dxf, table)
#define HEADER_HANDLE_NAME(nam, dxf, table)                                   \
  HEADER_9 (nam);                                                             \
  VALUE_HANDLE_NAME (dwg->header_vars.nam, dxf, table)
/* For binary DXF, empty names are acceptable (no "Empty Record name" error).
   Not before r13: skipped there, as out_dxf.c does. */
#define HEADER_HANDLE_NAME0(nam, dxf, table)                                  \
  if (dat->version < R_13b1)                                                  \
    {                                                                         \
      Dwg_Object_Ref *_ref0 = dwg->header_vars.nam;                           \
      Dwg_Object *_o0 = _ref0 ? dwg_ref_object (dwg, _ref0) : NULL;           \
      if (_o0 && _o0->supertype == DWG_SUPERTYPE_OBJECT                       \
          && _o0->fixedtype == DWG_TYPE_##table && _o0->tio.object            \
          && _o0->tio.object->tio.table)                                      \
        {                                                                     \
          if (!bit_empty_T (_o0->tio.object->tio.table->name))                \
            {                                                                 \
              HEADER_9 (nam);                                                 \
              dxfb_cvt_tablerecord (dat, _o0,                                 \
                                    _o0->tio.object->tio.table->name, dxf);   \
            }                                                                 \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          char *_n0 = dwg_handle_name (dwg, #table, _ref0);                   \
          if (_n0 && *_n0)                                                    \
            {                                                                 \
              HEADER_9 (nam);                                                 \
              VALUE_TEXT (_n0, dxf);                                          \
            }                                                                 \
          free (_n0);                                                         \
        }                                                                     \
    }                                                                         \
  else                                                                        \
    {                                                                         \
      HEADER_HANDLE_NAME (nam, dxf, table);                                   \
    }

#define FIELD_BLL(nam, dxf)                                                   \
  {                                                                           \
    if (dxf)                                                                  \
    {                                                                         \
      BITCODE_BLL s = _obj->nam;                                              \
      GROUP (dxf);                                                            \
      if (dwg_resbuf_value_type (dxf) == DWG_VT_INT32)                        \
        {                                                                     \
          const BITCODE_RL _s = (BITCODE_RL)s;                                \
          dxfb_write_rl (dat->fh, _s);                                        \
        }                                                                     \
      else                                                                    \
        dxfb_write_rll (dat->fh, (BITCODE_RLL)s);                             \
    }                                                                         \
  }
#define FIELD_RLL(nam, dxf) FIELD_BLL (nam, dxf)
#define FIELD_HV(nam, dxf) FIELD_BLL (nam, dxf)
#define HEADER_RLL(nam, dxf)                                                  \
  {                                                                           \
    GROUP (9);                                                                \
    fprintf (dat->fh, "$%s%c", #nam, 0);                                      \
    FIELD_BLL (nam, dxf);                                                     \
  }

#define FIELD_MC(nam, dxf) FIELD_RC (nam, dxf)
#define FIELD_MS(nam, dxf) FIELD_RS (nam, dxf)
#define FIELD_BT(nam, dxf) FIELD_BD (nam, dxf);
#define FIELD_4BITS(nam, dxf) FIELD_RC (nam, dxf)
#define FIELD_BE(nam, dxf)                                                    \
  {                                                                           \
    if (dxf                                                                   \
        && !(_obj->nam.x == 0.0 && _obj->nam.y == 0.0 && _obj->nam.z == 1.0)) \
      FIELD_3RD (nam, dxf)                                                    \
  }
#define FIELD_DD(nam, _default, dxf) FIELD_RD (nam, dxf)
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
  if (dxf && (_obj->nam.x != 0.0 || _obj->nam.y != 0.0))                      \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 10);                                             \
    }
#define FIELD_2BD(nam, dxf) FIELD_2RD (nam, dxf)
#define FIELD_2BD_1(nam, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 1);                                              \
    }
#define FIELD_3RD(nam, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 10);                                             \
      FIELD_RD (nam.z, dxf + 20);                                             \
    }
#define FIELD_3BD(nam, dxf) FIELD_3RD (nam, dxf)
#define FIELD_3BD_1(nam, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      FIELD_RD (nam.x, dxf);                                                  \
      FIELD_RD (nam.y, dxf + 1);                                              \
      FIELD_RD (nam.z, dxf + 2);                                              \
    }
#define FIELD_3DPOINT(nam, dxf) FIELD_3RD (nam, dxf)
#define FIELD_CMC(color, dxf) dxfb_CMC (dat, (Dwg_Color *)&_obj->color, dxf, 0)
#define SUB_FIELD_CMC(o, color, dxf)                                          \
  dxfb_CMC (dat, (Dwg_Color *)&_obj->o.color, dxf, 0)
#define FIELD_CMC0(color, dxf) dxfb_CMC (dat, (Dwg_Color *)&_obj->color, dxf, 1)
#define HEADER_CMC(nam, dxf)                                                  \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    VALUE_RS (dwg->header_vars.nam.index, dxf);                               \
  }
#define HEADER_TIMEBLL(nam, dxf)                                              \
  {                                                                           \
    HEADER_9 (nam);                                                           \
    FIELD_TIMEBLL (nam, dxf);                                                 \
  }
#define FIELD_TIMEBLL(nam, dxf) VALUE_RD (_obj->nam.value, dxf)

// FIELD_VECTOR_N(nam, type, size):
// reads data of the type indicated by 'type' 'size' times and stores
// it all in the vector called 'nam'.
#define FIELD_VECTOR_N(nam, type, size, dxf)                                  \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; vcount++)                   \
        VALUE (_obj->nam[vcount], type, dxf);                                 \
    }
// with the DXF group incremented, as in out_dxf.c
#define FIELD_VECTOR_N1(nam, type, size, dxf)                                 \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      int _dxf = dxf;                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; _dxf++, vcount++)           \
        VALUE (_obj->nam[vcount], type, _dxf);                                \
    }
#ifndef FIELD_VECTOR_TS
#  define FIELD_VECTOR_TS(nam, type, size, dxf) FIELD_VECTOR_T (nam, type, size, dxf)
#endif
#define FIELD_VECTOR_T(nam, type, size, dxf)                                  \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        VALUE_T (_obj->nam[vcount], dxf)                                      \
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

#define HANDLE_VECTOR_N(nam, size, code, dxf)                                 \
  if (dxf && _obj->nam)                                                       \
    {                                                                         \
      for (vcount = 0; vcount < (BITCODE_BL)size; vcount++)                   \
        {                                                                     \
          FIELD_HANDLE_N (nam[vcount], vcount, code, dxf);                    \
        }                                                                     \
    }

#define HANDLE_VECTOR(nam, sizefield, code, dxf)                              \
  HANDLE_VECTOR_N (nam, FIELD_VALUE (sizefield), code, dxf)

#define FIELD_NUM_INSERTS(num_inserts, type, dxf)                             \
  FIELDG (num_inserts, type, dxf)

#define FIELD_XDATA(nam, size)                                                \
  dxfb_write_xdata (dat, obj, _obj->nam, _obj->size)

#define _XDICOBJHANDLE(code)                                                  \
  if (dat->version >= R_13b1 && obj->tio.object->xdicobjhandle                \
      && obj->tio.object->xdicobjhandle->absolute_ref)                        \
    {                                                                         \
      VALUE_TEXT ("{ACAD_XDICTIONARY", 102);                                  \
      VALUE_HANDLE (obj->tio.object->xdicobjhandle, xdicobjhandle, code,      \
                    360);                                                     \
      VALUE_TEXT ("}", 102);                                                  \
    }
#define _REACTORS(code)                                                       \
  if (dat->version >= R_13b1 && obj->tio.object->num_reactors                 \
      && obj->tio.object->reactors)                                           \
    {                                                                         \
      VALUE_TEXT ("{ACAD_REACTORS", 102)                                      \
      for (vcount = 0; vcount < obj->tio.object->num_reactors; vcount++)      \
        {                                                                     \
          VALUE_HANDLE (obj->tio.object->reactors[vcount], reactors, code,    \
                        330);                                                 \
        }                                                                     \
      VALUE_TEXT ("}", 102)                                                   \
    }
#define ENT_REACTORS(code)                                                    \
  if (dat->version >= R_13b1 && _obj->num_reactors && _obj->reactors)         \
    {                                                                         \
      VALUE_TEXT ("{ACAD_REACTORS", 102)                                      \
      for (vcount = 0; vcount < _obj->num_reactors; vcount++)                 \
        {                                                                     \
          VALUE_HANDLE (_obj->reactors[vcount], reactors, code, 330);         \
        }                                                                     \
      VALUE_TEXT ("}", 102)                                                   \
    }

#define REACTORS(code)
#define XDICOBJHANDLE(code)
#define ENT_XDICOBJHANDLE(code)                                               \
  if (dat->version >= R_13b1 && obj->tio.entity->xdicobjhandle                \
      && obj->tio.entity->xdicobjhandle->absolute_ref                         \
      && !dxf_skipped (obj->tio.entity->xdicobjhandle->absolute_ref))         \
    {                                                                         \
      VALUE_TEXT ("{ACAD_XDICTIONARY", 102);                                  \
      VALUE_HANDLE (obj->tio.entity->xdicobjhandle, xdicobjhandle, code,      \
                    360);                                                     \
      VALUE_TEXT ("}", 102);                                                  \
    }
#define BLOCK_NAME(nam, dxf) dxfb_cvt_blockname (dat, _obj->nam, dxf)

#define COMMON_ENTITY_HANDLE_DATA
#define SECTION_STRING_STREAM
#define START_STRING_STREAM
#define END_STRING_STREAM
#define START_HANDLE_STREAM

/* The text of a string in the encoding of the DXF: UTF-8 since r2007, else
   in the dat->codepage, with all not representable chars as \U+XXXX.
   Free it with bit_free_T_utf8 (). */
static char *
dxfb_T_to_text (const Bit_Chain *restrict dat, const BITCODE_T restrict s)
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
      // plain ASCII needs no codepage. And without a codepage \U+XXXX is
      // valid for every codepage
      if (!nonascii || dat->codepage == CP_UTF8)
        return dxfb_convert_TU (dat, wstr);
    }
  return bit_T_to_TV (s, dat->codepage);
}

/* A string of any encoding. */
static void
dxfb_write_T (Bit_Chain *restrict dat, const BITCODE_T restrict s,
              const int dxf)
{
  char *text;
  if (!dxf)
    return;
  text = dxfb_T_to_text (dat, s);
  GROUP (dxf);
  if (text)
    fprintf (dat->fh, "%s%c", text, 0);
  else
    fprintf (dat->fh, "%c", 0);
  bit_free_T_utf8 (text, s);
}

/* A raw UTF-8 C string, which is not a Dwg_String. */
static void
dxfb_write_utf8 (Bit_Chain *restrict dat, const char *restrict u8,
                 const int dxf)
{
  if (u8 && dat->version < R_2007 && bit_TF_contains_high (u8, strlen (u8)))
    {
      BITCODE_T s = bit_utf8_to_T (u8);
      dxfb_write_T (dat, s, dxf);
      free (s);
    }
  else
    VALUE_TEXT (u8, dxf)
}

// Skip index 256 bylayer
// 257 is for method c8 NONE. Which index is for ByBlock?
// If the dxf code is 90-99 rather emit the rgb only
static void
dxfb_CMC (Bit_Chain *restrict dat, Dwg_Color *restrict color, const int dxf,
          const int opt)
{
  if (dat->version >= R_2004)
    {
      if (dat->from_version < R_2004)
        bit_upconvert_CMC (dat, color);
      if (dxf >= 90 && dxf <= 99)
        {
          VALUE_RL (color->rgb, dxf);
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
      if (!opt || color->index)
        {
          VALUE_RSd (color->index, dxf);
        }
      if (color->method != 0xc2)
        return;
      VALUE_RL (color->rgb, dxf + 420 - 62);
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
      if (dxf >= 90 && dxf <= 99)
        {
          VALUE_RL ((BITCODE_RL)color->index, dxf);
        }
      else
        {
          VALUE_RSd (color->index, dxf);
        }
    }
}

// Defined by the spec (DWG_OBJECT TABLECONTENT), which is now always active;
// forward-declare for the R2010+ TABLE path below.
static int dwg_dxfb_TABLECONTENT (Bit_Chain *restrict dat,
                                  const Dwg_Object *restrict obj);
#ifdef DWG_PLUGIN_SPEC
/* not in a plugin, and never called there */
static int
dwg_dxfb_TABLECONTENT (Bit_Chain *restrict dat, const Dwg_Object *restrict obj)
{
  (void)dat;
  (void)obj;
  return DWG_ERR_UNHANDLEDCLASS;
}
#endif

#define DWG_ENTITY(token)                                                     \
  static int dwg_dxfb_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,  \
                                         Bit_Chain *str_dat,                  \
                                         const Dwg_Object *restrict obj);     \
  static int dwg_dxfb_##token (Bit_Chain *restrict dat,                       \
                               const Dwg_Object *restrict obj)                \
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
    if (strEQc (#token, "GEOPOSITIONMARKER"))                                 \
      RECORD (POSITIONMARKER)                                                 \
    else if (dat->version < R_13b1 && strlen (#token) == 10                   \
             && strEQc (#token, "LWPOLYLINE"))                                \
      RECORD (POLYLINE)                                                       \
    else if (strlen (#token) > 10 && !memcmp (#token, "DIMENSION_", 10))      \
      RECORD (DIMENSION)                                                      \
    else if (strlen (#token) > 9 && !memcmp (#token, "POLYLINE_", 9))         \
      RECORD (POLYLINE)                                                       \
    else if (strlen (#token) > 7 && !memcmp (#token, "VERTEX_", 7))           \
      RECORD (VERTEX)                                                         \
    else if (strEQc (#token, "MINSERT"))                                      \
      RECORD (INSERT)                                                         \
    else if (dat->version >= R_2010 && strEQc (#token, "TABLE"))              \
      {                                                                       \
        RECORD (ACAD_TABLE);                                                  \
        return dwg_dxfb_TABLECONTENT (dat, obj);                              \
      }                                                                       \
    else if (strlen (#token) > 3 && !memcmp (#token, "_3D", 3))               \
      VALUE_TEXT (obj->dxfname, 0)                                            \
    else if (obj->type >= 498 && obj->dxfname)                                \
      VALUE_TEXT (obj->dxfname, 0)                                            \
    else                                                                      \
      RECORD (token);                                                         \
    LOG_INFO ("Entity " #token ":\n");                                        \
    if (dat->version > R_11 || dwg->header_vars.HANDLING)                     \
    {                                                                         \
      LOG_TRACE ("Entity handle: " FORMAT_H "\n", ARGS_H (obj->handle));      \
      VALUE_H (obj->handle.value, 5);                                         \
    }                                                                         \
    /* the optional pre-R13 fields, which a later entity has not */           \
    if (DXF_PRE_R13_FROM_LATER)                                               \
      dwg_preR13_entity_from_later ((Dwg_Object *)obj, dat->version, &saved); \
    error |= dxfb_common_entity_handle_data (dat, obj);                       \
    error |= dwg_dxfb_##token##_private (dat, hdl_dat, str_dat, obj);         \
    error |= dxfb_write_eed (dat, obj->tio.object);                           \
    if (DXF_PRE_R13_FROM_LATER)                                               \
      dwg_preR13_entity_restore ((Dwg_Object *)obj, &saved);                  \
    return error;                                                             \
  }                                                                           \
  static int dwg_dxfb_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,  \
                                         Bit_Chain *str_dat,                  \
                                         const Dwg_Object *restrict obj)      \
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
  static int dwg_dxfb_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,  \
                                         Bit_Chain *str_dat,                  \
                                         const Dwg_Object *restrict obj);     \
  static int dwg_dxfb_##token (Bit_Chain *restrict dat,                       \
                               const Dwg_Object *restrict obj)                \
  {                                                                           \
    BITCODE_BL vcount;                                                        \
    int error = 0;                                                            \
    Bit_Chain *str_dat = dat;                                                 \
    Bit_Chain *hdl_dat = dat;                                                 \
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
          VALUE_TEXT (obj->dxfname, 0)                                        \
        else if (obj->fixedtype == DWG_TYPE_PLACEHOLDER)                      \
          RECORD (ACDBPLACEHOLDER)                                            \
        else if (obj->fixedtype == DWG_TYPE_PROXY_OBJECT)                     \
          RECORD (ACAD_PROXY_OBJECT)                                          \
        else if (obj->fixedtype != DWG_TYPE_BLOCK_HEADER)                     \
          RECORD (token);                                                     \
        SINCE (R_13b1)                                                        \
        {                                                                     \
          const int dxf = obj->fixedtype == DWG_TYPE_DIMSTYLE ? 105 : 5;      \
          VALUE_H (obj->handle.value, dxf);                                   \
          _XDICOBJHANDLE (3);                                                 \
          _REACTORS (4);                                                      \
        }                                                                     \
        SINCE (R_13b1)                                                        \
        {                                                                     \
          VALUE_HANDLE (obj->tio.object->ownerhandle, ownerhandle, 3, 330);   \
          LOG_TRACE ("ownerhandle: " FORMAT_HV " [330]\n",                    \
                     obj->tio.object->ownerhandle                             \
                        ? obj->tio.object->ownerhandle->absolute_ref          \
                        : 0UL);                                              \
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
            LOG_TRACE ("Object handle: " FORMAT_H ", name: %s\n",             \
                       ARGS_H (obj->handle), _name ? _name : "");             \
            if (_isnew)                                                       \
              free (_name);                                                   \
          }                                                                   \
        else                                                                  \
          LOG_TRACE ("Object handle: " FORMAT_H "\n", ARGS_H (obj->handle));  \
      }                                                                       \
    error |= dwg_dxfb_##token##_private (dat, hdl_dat, str_dat, obj);         \
    /* no extended data at the pre-R13 table records */                       \
    if (!DXF_PRE_R13_FROM_LATER)                                              \
      error |= dxfb_write_eed (dat, obj->tio.object);                         \
    return error;                                                             \
  }                                                                           \
  static int dwg_dxfb_##token##_private (Bit_Chain *dat, Bit_Chain *hdl_dat,  \
                                         Bit_Chain *str_dat,                  \
                                         const Dwg_Object *restrict obj)      \
  {                                                                           \
    int error = 0;                                                            \
    BITCODE_BL vcount, rcount3, rcount4;                                      \
    Dwg_Data *dwg = obj->parent;                                              \
    Dwg_Object_##token *_obj = obj->tio.object->tio.token;

// then 330, SUBCLASS

#define DWG_OBJECT_END                                                        \
  return error;                                                               \
  }

static int
dxfb_write_eed (Bit_Chain *restrict dat, const Dwg_Object_Object *restrict obj)
{
  int error = 0;
  Dwg_Data *dwg = obj->dwg;
  for (BITCODE_BL i = 0; i < obj->num_eed; i++)
    {
      const Dwg_Eed *_obj = &obj->eed[i];
      if (_obj->size)
        {
          // name of APPID
          Dwg_Object *appid = dwg_resolve_handle (dwg, _obj->handle.value);
          if (appid && appid->fixedtype == DWG_TYPE_APPID)
            VALUE_T (appid->tio.object->tio.APPID->name, 1001)
          else
            VALUE_TFF ("ACAD", 1001)
        }
      if (_obj->data)
        {
          const Dwg_Eed_Data *data = _obj->data;
          const int dxf = data->code + 1000;
          switch (data->code)
            {
            case 0:
              if (data->u.eed_0.is_tu) // in the width it is stored in
                VALUE_TEXT_TU ((BITCODE_TU)data->u.eed_0_r2007.string, 1000)
              else
                VALUE_TEXT (data->u.eed_0.string, 1000)
              break;
            case 2:
              if (data->u.eed_2.close)
                VALUE_TFF ("}", 1002)
              else
                VALUE_TFF ("{", 1002)
              break;
            case 3:
              GROUP (dxf);
              fprintf (dat->fh, "%9lu\r\n",
                       (unsigned long)data->u.eed_3.layer);
              // VALUE_RLL (data->u.eed_3.layer, dxf);
              break;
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
              VALUE_RS (data->u.eed_70.rs, dxf);
              break;
            case 71:
              VALUE_RL (data->u.eed_71.rl, dxf);
              break;
            default:
              VALUE_RC (0, dxf);
            }
        }
    }
  return error;
}

static void
dxfb_write_xdata (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                  Dwg_Resbuf *restrict rbuf, BITCODE_BL size)
{
  Dwg_Resbuf *tmp;
  int i;

  while (rbuf)
    {
      // const char* fmt = dxf_format(rbuf->type);
      short type = dwg_resbuf_value_type (rbuf->type);
      int dxftype = (rbuf->type > 1000 || obj->fixedtype == DWG_TYPE_XRECORD)
                        ? rbuf->type
                        : rbuf->type + 1000;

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
          VALUE_RS (rbuf->value.i16, dxftype);
          break;
        case DWG_VT_INT32:
          VALUE_RL (rbuf->value.i32, dxftype);
          break;
        case DWG_VT_INT64:
          VALUE_RLL (rbuf->value.i64, dxftype);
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
          VALUE_H (rbuf->value.absref, dxftype);
          break;
        case DWG_VT_INVALID:
        default:
          // fprintf(dat->fh, "");
          break;
        }
      rbuf = tmp;
    }
}

#undef DXF_3DSOLID
#define DXF_3DSOLID dxfb_3dsolid (dat, obj, (Dwg_Entity_3DSOLID *)_obj);

// r13+ converts STANDARD to Standard, BYLAYER to ByLayer, BYBLOCK to ByBlock
static void
dxfb_cvt_tablerecord (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
                      const BITCODE_T restrict s, const int dxf)
{
  char *name = obj && obj->supertype == DWG_SUPERTYPE_OBJECT
                   ? dxfb_T_to_text (dat, s)
                   : NULL;
  if (name)
    {
      if (dat->from_version >= R_13b1 && dat->version < R_13b1)
        { // convert the other way round, from newer to older
          if (strEQc (name, "Standard"))
            VALUE_TEXT ("STANDARD", dxf)
          else if (strEQc (name, "ByLayer"))
            VALUE_TEXT ("BYLAYER", dxf)
          else if (strEQc (name, "ByBlock"))
            VALUE_TEXT ("BYBLOCK", dxf)
          else if (strEQc (name, "*Active"))
            VALUE_TEXT ("*ACTIVE", dxf)
          else
            VALUE_TEXT (name, dxf)
        }
      else
        { // convert some standard names
          if (dat->version >= R_2000 && strEQc (name, "STANDARD"))
            VALUE_TEXT ("Standard", dxf)
          else if (dat->version >= R_2000 && strEQc (name, "BYLAYER"))
            VALUE_TEXT ("ByLayer", dxf)
          else if (dat->version >= R_2000 && strEQc (name, "BYBLOCK"))
            VALUE_TEXT ("ByBlock", dxf)
          else if (dat->version >= R_2000 && strEQc (name, "*ACTIVE"))
            VALUE_TEXT ("*Active", dxf)
          else
            VALUE_TEXT (name, dxf)
        }
      bit_free_T_utf8 (name, s);
    }
  else
    {
      VALUE_TEXT ("", dxf)
    }
}

/* pre-r13 mspace and pspace blocks have different names:
 *Model_Space => $MODEL_SPACE
 *Paper_Space => $PAPER_SPACE
 */
static void
dxfb_cvt_blockname (Bit_Chain *restrict dat, const BITCODE_T restrict s,
                    const int dxf)
{
  char *name = dxfb_T_to_text (dat, s);
  if (!name)
    {
      VALUE_TEXT ("", dxf)
      return;
    }
  if (dat->version < R_13b1) // a pre-r13 DXF, from any version as out_dxf.c
    {
      static int gensym = 0;
      if (!*name)
        {
          GROUP (dxf);
          fprintf (dat->fh, "*U%i%c", gensym++, 0);
        }
      else if (strEQc (name, "$MODEL_SPACE") || strEQc (name, "*MODEL_SPACE")
               || strEQc (name, "*Model_Space"))
        VALUE_TEXT ("$MODEL_SPACE", dxf)
      else if (strEQc (name, "$PAPER_SPACE") || strEQc (name, "*PAPER_SPACE")
               || strEQc (name, "*Paper_Space"))
        VALUE_TEXT ("$PAPER_SPACE", dxf)
      else if (strlen (name) >= 12
               && (!memcmp (name, "*Paper_Space", 12)
                   || !memcmp (name, "$PAPER_SPACE", 12)))
        {
          GROUP (dxf);
          fprintf (dat->fh, "$PAPER_SPACE%s%c", &name[12], 0);
        }
      else
        VALUE_TEXT (name, dxf)
    }
  else if (dat->version == dat->from_version) // no conversion
    {
      VALUE_TEXT (name, dxf)
    }
  else if (dat->version
           >= R_13b1 /*&& dat->from_version < R_13b1*/) // to newer
    {
      // memcmp needs 12 chars. GHSA-2p3w-mf62-7p5g
      if (strlen (name) < 12)
        VALUE_TEXT (name, dxf)
      else if (strEQc (name, "$MODEL_SPACE"))
        VALUE_TEXT ("*Model_Space", dxf)
      else if (strEQc (name, "$PAPER_SPACE"))
        VALUE_TEXT ("*Paper_Space", dxf)
      else if (!memcmp (name, "$PAPER_SPACE", sizeof ("$PAPER_SPACE") - 1))
        {
          GROUP (dxf);
          fprintf (dat->fh, "*Paper_Space%s%c", &name[12], 0);
        }
      else
        VALUE_TEXT (name, dxf)
    }
  bit_free_T_utf8 (name, s);
}

/* The name of a table record in a pre-R13 DXF, as out_dxf.c writes it. An
   anonymous block has its full name only in the BLOCK entity. */
static void
dxfb_preR13_record_name (Bit_Chain *restrict dat, const Dwg_Object *restrict o,
                         BITCODE_T name, const int dxf)
{
  if (bit_empty_T (name))
    {
      VALUE_TEXT (dxf == 8 ? "0" : "", dxf)
      return;
    }
  if (o->fixedtype == DWG_TYPE_BLOCK_HEADER
      && o->tio.object->tio.BLOCK_HEADER->block_entity)
    {
      char *s = bit_T_to_utf8 (name);
      const bool is_anon = s && *s == '*';
      bit_free_T_utf8 (s, name);
      if (is_anon)
        {
          const Dwg_Object *bl = dwg_ref_object (
              o->parent, o->tio.object->tio.BLOCK_HEADER->block_entity);
          if (bl && bl->fixedtype == DWG_TYPE_BLOCK && bl->tio.entity
              && bl->tio.entity->tio.BLOCK && bl->tio.entity->tio.BLOCK->name)
            name = bl->tio.entity->tio.BLOCK->name;
        }
    }
  dxfb_cvt_tablerecord (dat, o, name, dxf);
}

/* Or of a ref which does not resolve: with a pre-R13 drawing by the index in
   the table. */
static void
dxfb_preR13_index_name (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                        const BITCODE_H ref, const char *restrict table,
                        const int dxf)
{
  char *name
      = dat->from_version <= R_12 ? dwg_handle_name (dwg, table, ref) : NULL;
  if (name && *name)
    VALUE_TEXT (name, dxf)
  else if (dxf == 8)
    VALUE_TEXT ("0", dxf)
  else if (dxf == 2 && dat->from_version <= R_12 && strEQc (table, "DIMSTYLE"))
    VALUE_TEXT ("*UNNAMED", dxf)
  else
    VALUE_TEXT ("", dxf)
  free (name);
}

#define START_OBJECT_HANDLE_STREAM

// Handle 5 written here first
#define COMMON_TABLE_CONTROL_FLAGS                                            \
  if (ctrl)                                                                   \
    {                                                                         \
      SINCE (R_13b1)                                                          \
      {                                                                       \
        BITCODE_BL vcount;                                                    \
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
    VALUE_TEXT ("AcDbSymbolTable", 100);                                      \
  }

// clang-format off
#define COMMON_TABLE_FLAGS(acdbname)                                          \
  SINCE (R_13b1)                                                              \
  {                                                                           \
    VALUE_TEXT ("AcDbSymbolTableRecord", 100)                                 \
    VALUE_TEXT ("AcDb" #acdbname "TableRecord", 100)                          \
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
        VALUE_TEXT ("*", 2)                                                   \
    } /* Empty name with xref shape names */                                  \
  else if (strEQc (#acdbname, "TextStyle") && _obj->flag & 1                  \
           && dxf_is_xrefdep_name (dat, _obj->name))                          \
    VALUE_TEXT ("", 2)                                                        \
  else if (_obj->name)                                                        \
    dxfb_cvt_tablerecord (dat, obj, _obj->name, 2);                           \
  else                                                                        \
    VALUE_TEXT ("*", 2)                                                       \
  if (strEQc (#acdbname, "Layer") && dat->version >= R_2000)                  \
    { /* Mask off plotflag and linewt. */                                     \
      BITCODE_RS _flag = _obj->flag & ~0x3e0;                                 \
      if (_flag & 0x10 && !dxf_has_xrefdep_vertbar (dat, _obj->name))         \
        _flag &= ~0x10;                                                       \
      VALUE_RS (_flag, 70);                                                   \
    }                                                                         \
  else if (strEQc (#acdbname, "Block") && dat->version >= R_2000)             \
    ; /* skip 70 for AcDbBlockTableRecord done in AcDbBlockBegin */           \
  else                                                                        \
    { /* mask off 64, the loaded bit 6 */                                     \
      SINCE (R_13b1)                                                          \
        _obj->flag &= ~64;                                                    \
      VALUE_RS (_obj->flag, 70);                                              \
    }
// clang-format off

#define LAYER_TABLE_FLAGS(acdbname)                                           \
  SINCE (R_13b1)                                                              \
  {                                                                           \
    VALUE_TEXT ("AcDbSymbolTableRecord", 100)                                 \
    VALUE_TEXT ("AcDb" #acdbname "TableRecord", 100)                          \
  }                                                                           \
  if (_obj->name)                                                             \
    dxfb_cvt_tablerecord (dat, obj, _obj->name, 2);                           \
  FIELD_RS (flag, 70)

#ifdef DWG_PLUGIN_SPEC
#  include DWG_PLUGIN_SPEC
#else

#ifndef DISABLE_DXF

#  include "dwg.spec"
#  include "dwg2.spec"

#endif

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
  error = dxfb_3dsolid (dat, &fake, &tmp);
  acsh_acis_free_tmp (&tmp);
  return error;
}

static int
dxfb_3dsolid (Bit_Chain *restrict dat, const Dwg_Object *restrict obj,
              Dwg_Entity_3DSOLID *restrict _obj)
{
  BITCODE_BL i;
  int error = 0;

  if (dwg_obj_get_sab (obj, NULL, NULL))
    {
      int is_asm;
      // since r2013 the SAB data is in the ACDSDATA section, with this handle
      if (dat->version >= R_2013)
        return error;
      // the ASM SAB cannot be converted to the SAT of the older versions
      if (dwg_sab_magic_len (_obj->acis_data, _obj->sab_size, &is_asm)
          && is_asm)
        {
          LOG_WARN ("%s.acis_data not written, the ASM SAB cannot be "
                    "converted to SAT",
                    obj->name);
          return error;
        }
    }
  FIELD_B (acis_empty, 0);
  if (!FIELD_VALUE (acis_empty))
    {
      FIELD_B (unknown, 0);
      FIELD_BS (version, 70);
      if (FIELD_VALUE (version) == 1)
        {
          for (i = 0; i < FIELD_VALUE (num_blocks); i++)
            {
              char *s = FIELD_VALUE (encr_sat_data[i]);
              // the block is a string, an imported size may be larger
              int len = s && _obj->block_size
                            ? (int)strnlen (s, FIELD_VALUE (block_size[i]))
                            : 0;
              while (len > 0)
                {
                  char *n = strchr (s, '\n');
                  int l = len > 255 ? 255 : len;
                  if (n && ((long)(n - s) < (long)len))
                    {
                      l = n - s;
                    }
                  if (l)
                    {
                      GROUP (1);
                      fwrite (s, 1, l, dat->fh);
                      fprintf (dat->fh, "%c", '\0');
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
          // LOG_TRACE("acis_data [1]:\n%s\n", FIELD_VALUE (acis_data));
        }
      else // if (FIELD_VALUE(version)==2)
        // must use ASCII out
        {
          LOG_ERROR (
              "ACIS BinaryFile v2 not yet supported. Use ASCII output.");
        }
    }
  return error;
}

/* returns 0 on success
 */
static int
dwg_dxfb_variable_type (const Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                        Dwg_Object *restrict obj)
{
  int i;
  Dwg_Class *klass;
  int is_entity;

  i = obj->type - 500;
  if (i < 0 || i >= dwg->num_classes)
    return DWG_ERR_INVALIDTYPE;
  if (obj->fixedtype == DWG_TYPE_UNKNOWN_ENT
      || obj->fixedtype == DWG_TYPE_UNKNOWN_OBJ)
    return DWG_ERR_UNHANDLEDCLASS;

  klass = &dwg->dwg_class[i];
  if (!klass || !klass->dxfname)
    return DWG_ERR_INTERNALERROR;
  // almost always false
  is_entity = dwg_class_is_entity (klass);
  if (dat->version < R_2000)
    {
      // keep only: IMAGE, LWPOLYLINE, HATCH
      if (is_entity && strNE (klass->dxfname, "IMAGE")
          && strNEc (klass->dxfname, "LWPOLYLINE")
          && strNEc (klass->dxfname, "HATCH"))
        {
          LOG_WARN ("Skip %s\n", klass->dxfname);
          return DWG_ERR_UNHANDLEDCLASS;
        }
      // keep only: DICTIONARYVAR, MATERIAL, RASTERVARIABLES, IMAGEDEF_REACTOR,
      // XRECORD
      else if (!is_entity && strNEc (klass->dxfname, "DICTIONARYVAR")
               && strNEc (klass->dxfname, "MATERIAL")
               && strNEc (klass->dxfname, "RASTERVARIABLES")
               && strNEc (klass->dxfname, "IDBUFFER")
               && strNEc (klass->dxfname, "IMAGEDEF_REACTOR")
               && strNEc (klass->dxfname, "XRECORD"))
        {
          LOG_WARN ("Skip %s\n", klass->dxfname);
          return DWG_ERR_UNHANDLEDCLASS;
        }
    }

    // clang-format off
  #include "classes.inc"
  // clang-format on

  return DWG_ERR_UNHANDLEDCLASS;
}

/* The VERTEXes or ATTRIBs and the SEQEND of a POLYLINE or INSERT in a
   pre-R13 DXF, as out_dxf.c: by the list of r2004+ if there is one, else by
   the links from the first to the last. A pre-R13 drawing has neither, its
   sub-entities follow the owner and are written by the caller. */
static int
dxfb_preR13_subentities (Bit_Chain *restrict dat,
                         const Dwg_Object *restrict obj,
                         const BITCODE_H *restrict list,
                         const BITCODE_BL num_owned, const BITCODE_H first,
                         const BITCODE_H last, const BITCODE_H seqend,
                         int *restrict i)
{
  int error = 0;
  Dwg_Data *dwg = obj->parent;
  Dwg_Object *o;
  if (num_owned && list)
    {
      for (BITCODE_BL j = 0; j < num_owned; j++)
        {
          o = list[j] ? dwg_ref_object (dwg, list[j]) : NULL;
          if (o && is_attrib_vertex (o->fixedtype))
            {
              int k = (int)o->index;
              error |= dwg_dxfb_object (dat, o, &k);
            }
        }
      *i = *i + num_owned + 1;
    }
  else
    {
      Dwg_Object *last_obj = last ? dwg_ref_object (dwg, last) : NULL;
      o = first ? dwg_ref_object (dwg, first) : NULL;
      if (!o || !last_obj)
        return 0;
      for (BITCODE_BL n = 0; n < dwg->num_objects; n++)
        {
          const Dwg_Object_Entity *ent
              = o->supertype == DWG_SUPERTYPE_ENTITY ? o->tio.entity : NULL;
          Dwg_Object *next = NULL;
          if (o->fixedtype == DWG_TYPE_SEQEND)
            break;
          if (is_attrib_vertex (o->fixedtype))
            {
              int k = (int)o->index;
              error |= dwg_dxfb_object (dat, o, &k);
            }
          *i = *i + 1;
          if (o == last_obj)
            break;
          if (ent && !ent->nolinks && ent->next_entity
              && ent->next_entity->absolute_ref)
            next = dwg_resolve_handle (dwg, ent->next_entity->absolute_ref);
          if (!next)
            next = dwg_next_object (o);
          if (!next)
            {
              error |= DWG_ERR_INVALIDHANDLE;
              break;
            }
          o = next;
        }
      *i = *i + 1;
    }
  o = seqend ? dwg_ref_object (dwg, seqend) : NULL;
  if (o && o->fixedtype == DWG_TYPE_SEQEND)
    {
      int k = (int)o->index;
      error |= dwg_dxfb_object (dat, o, &k);
    }
  return error;
}

/* process unsorted vertices */
#  define decl_dxfb_process_VERTEX(token)                                       \
  static int dxfb_process_VERTEX_##token (Bit_Chain *restrict dat,            \
                                          const Dwg_Object *restrict obj,     \
                                          int *restrict i)                    \
  {                                                                           \
    int error = 0;                                                            \
    Dwg_Entity_POLYLINE_##token *_obj                                         \
        = obj->tio.entity->tio.POLYLINE_##token;                              \
    const int chain                                                           \
        = dat->version >= R_13b1 && dat->version <= R_2000                    \
          && _obj->first_vertex && _obj->last_vertex;                         \
    if (dat->version < R_13b1)                                                \
      return dxfb_preR13_subentities (dat, obj, _obj->vertex,                 \
                                      _obj->num_owned, _obj->first_vertex,    \
                                      _obj->last_vertex, _obj->seqend, i);    \
                                                                              \
    if (chain)                                                                \
    {                                                                         \
      Dwg_Object *last_vertex                                                 \
          = _obj->last_vertex ? _obj->last_vertex->obj : NULL;                \
      Dwg_Object *o = _obj->first_vertex ? _obj->first_vertex->obj : NULL;    \
      if (!o || !last_vertex)                                                 \
        return DWG_ERR_INVALIDHANDLE;                                         \
      if (o->fixedtype == DWG_TYPE_VERTEX_##token)                            \
        error |= dwg_dxfb_VERTEX_##token (dat, o);                            \
      *i = *i + 1;                                                            \
      do                                                                      \
        {                                                                     \
          o = dwg_next_object (o);                                            \
          if (!o)                                                             \
            return DWG_ERR_INVALIDHANDLE;                                     \
          if (strEQc (#token, "PFACE")                                        \
              && o->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE)                  \
            {                                                                 \
              error |= dwg_dxfb_VERTEX_PFACE_FACE (dat, o);                   \
            }                                                                 \
          else if (o->fixedtype == DWG_TYPE_VERTEX_##token)                   \
            {                                                                 \
              error |= dwg_dxfb_VERTEX_##token (dat, o);                      \
            }                                                                 \
          *i = *i + 1;                                                        \
        }                                                                     \
      while (o->fixedtype != DWG_TYPE_SEQEND && o != last_vertex);            \
      o = _obj->seqend ? _obj->seqend->obj : NULL;                            \
      if (o && o->fixedtype == DWG_TYPE_SEQEND)                               \
        error |= dwg_dxfb_SEQEND (dat, o);                                    \
      *i = *i + 1;                                                            \
    }                                                                         \
    if (!chain && dat->version >= R_13b1)                                     \
    {                                                                         \
      Dwg_Object *o;                                                          \
      for (BITCODE_BL j = 0; j < _obj->num_owned; j++)                        \
        {                                                                     \
          o = _obj->vertex && _obj->vertex[j] ? _obj->vertex[j]->obj : NULL;  \
          if (strEQc (#token, "PFACE") && o                                   \
              && o->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE)                  \
            {                                                                 \
              error |= dwg_dxfb_VERTEX_PFACE_FACE (dat, o);                   \
            }                                                                 \
          else if (o && o->fixedtype == DWG_TYPE_VERTEX_##token)              \
            {                                                                 \
              error |= dwg_dxfb_VERTEX_##token (dat, o);                      \
            }                                                                 \
        }                                                                     \
      o = _obj->seqend ? _obj->seqend->obj : NULL;                            \
      if (o && o->fixedtype == DWG_TYPE_SEQEND)                               \
        error |= dwg_dxfb_SEQEND (dat, o);                                    \
      *i = *i + _obj->num_owned + 1;                                          \
    }                                                                         \
    return error;                                                             \
  }

// clang-format off
decl_dxfb_process_VERTEX (2D)
decl_dxfb_process_VERTEX (3D)
decl_dxfb_process_VERTEX (MESH)
decl_dxfb_process_VERTEX (PFACE)
// clang-format on

/* process seqend before attribs */
#  define decl_dxfb_process_INSERT(token)                                       \
  static int dxfb_process_##token (Bit_Chain *restrict dat,                   \
                                   const Dwg_Object *restrict obj,            \
                                   int *restrict i)                           \
  {                                                                           \
    int error = 0;                                                            \
    Dwg_Entity_##token *_obj = obj->tio.entity->tio.token;                    \
    const int chain                                                           \
        = dat->version >= R_13b1 && dat->version <= R_2000 && _obj->first_attrib \
          && _obj->last_attrib;                                               \
    if (!_obj->has_attribs)                                                   \
      return 0;                                                               \
    if (dat->version < R_13b1)                                                \
      return dxfb_preR13_subentities (dat, obj, _obj->attribs,                \
                                      _obj->num_owned, _obj->first_attrib,    \
                                      _obj->last_attrib, _obj->seqend, i);    \
                                                                              \
    if (chain)                                                                \
    {                                                                         \
      Dwg_Object *last_attrib                                                 \
          = _obj->last_attrib ? _obj->last_attrib->obj : NULL;                \
      Dwg_Object *o = _obj->first_attrib ? _obj->first_attrib->obj : NULL;    \
      if (!o || !last_attrib)                                                 \
        return DWG_ERR_INVALIDHANDLE;                                         \
      if (o->fixedtype == DWG_TYPE_ATTRIB)                                    \
        error |= dwg_dxfb_ATTRIB (dat, o);                                    \
      *i = *i + 1;                                                            \
      do                                                                      \
        {                                                                     \
          o = dwg_next_object (o);                                            \
          if (!o)                                                             \
            return DWG_ERR_INVALIDHANDLE;                                     \
          if (o->fixedtype == DWG_TYPE_ATTRIB)                                \
            error |= dwg_dxfb_ATTRIB (dat, o);                                \
          *i = *i + 1;                                                        \
        }                                                                     \
      while (o->fixedtype == DWG_TYPE_ATTRIB && o != last_attrib);            \
      o = _obj->seqend ? _obj->seqend->obj : NULL;                            \
      if (o && o->fixedtype == DWG_TYPE_SEQEND)                               \
        error |= dwg_dxfb_SEQEND (dat, o);                                    \
      *i = *i + 1;                                                            \
    }                                                                         \
    if (!chain && dat->version >= R_13b1)                                     \
    {                                                                         \
      Dwg_Object *o;                                                          \
      for (BITCODE_BL j = 0; j < _obj->num_owned; j++)                        \
        {                                                                     \
          o = _obj->attribs && _obj->attribs[j] ? _obj->attribs[j]->obj       \
                                                : NULL;                       \
          if (o && o->fixedtype == DWG_TYPE_ATTRIB)                           \
            error |= dwg_dxfb_ATTRIB (dat, o);                                \
        }                                                                     \
      o = _obj->seqend ? _obj->seqend->obj : NULL;                            \
      if (o && o->fixedtype == DWG_TYPE_SEQEND)                               \
        error |= dwg_dxfb_SEQEND (dat, o);                                    \
      *i = *i + _obj->num_owned + 1;                                          \
    }                                                                         \
    return error;                                                             \
  }

    // clang-format off
decl_dxfb_process_INSERT (INSERT)
decl_dxfb_process_INSERT (MINSERT)
decl_dxfb_process_INSERT (ACIDBLOCKREFERENCE)

    // clang-format on
    static int dwg_dxfb_object (Bit_Chain *restrict dat,
                                const Dwg_Object *restrict obj,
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

  // no deleted entities of a pre-R13 drawing, as out_dxf.c
  if (dat->version < R_13b1 && obj->supertype == DWG_SUPERTYPE_ENTITY
      && obj->type > 127)
    return 0;
  switch (type)
    {
    case DWG_TYPE_TEXT:
      return dwg_dxfb_TEXT (dat, obj);
    case DWG_TYPE_ATTDEF:
      return dwg_dxfb_ATTDEF (dat, obj);
    case DWG_TYPE_BLOCK:
      return dwg_dxfb_BLOCK (dat, obj);
    case DWG_TYPE_ENDBLK:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return 0; // dwg_dxfb_ENDBLK(dat, obj);
    case DWG_TYPE_SEQEND:
      if (dat->version < R_13b1) // as out_dxf.c
        return dwg_dxfb_SEQEND (dat, obj);
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return 0; // dwg_dxfb_SEQEND(dat, obj);

    case DWG_TYPE_INSERT:
      error = dwg_dxfb_INSERT (dat, obj);
      return error | dxfb_process_INSERT (dat, obj, i);
    case DWG_TYPE_MINSERT:
      error = dwg_dxfb_MINSERT (dat, obj);
      return error | dxfb_process_MINSERT (dat, obj, i);
    case DWG_TYPE_POLYLINE_2D:
      error = dwg_dxfb_POLYLINE_2D (dat, obj);
      return error | dxfb_process_VERTEX_2D (dat, obj, i);
    case DWG_TYPE_POLYLINE_3D:
      error = dwg_dxfb_POLYLINE_3D (dat, obj);
      return error | dxfb_process_VERTEX_3D (dat, obj, i);
    case DWG_TYPE_POLYLINE_PFACE:
      error = dwg_dxfb_POLYLINE_PFACE (dat, obj);
      return error | dxfb_process_VERTEX_PFACE (dat, obj, i);
    case DWG_TYPE_POLYLINE_MESH:
      error = dwg_dxfb_POLYLINE_MESH (dat, obj);
      return error | dxfb_process_VERTEX_MESH (dat, obj, i);

    case DWG_TYPE_ATTRIB:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return dwg_dxfb_ATTRIB (dat, obj);
    case DWG_TYPE_VERTEX_2D:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return dwg_dxfb_VERTEX_2D (dat, obj);
    case DWG_TYPE_VERTEX_3D:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return dwg_dxfb_VERTEX_3D (dat, obj);
    case DWG_TYPE_VERTEX_MESH:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return dwg_dxfb_VERTEX_MESH (dat, obj);
    case DWG_TYPE_VERTEX_PFACE:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return dwg_dxfb_VERTEX_PFACE (dat, obj);
    case DWG_TYPE_VERTEX_PFACE_FACE:
      LOG_WARN ("stale %s subentity", obj->dxfname);
      return dwg_dxfb_VERTEX_PFACE_FACE (dat, obj);

    case DWG_TYPE_ARC:
      return dwg_dxfb_ARC (dat, obj);
    case DWG_TYPE_CIRCLE:
      return dwg_dxfb_CIRCLE (dat, obj);
    case DWG_TYPE_LINE:
      return dwg_dxfb_LINE (dat, obj);
    case DWG_TYPE_DIMENSION_ORDINATE:
      return dwg_dxfb_DIMENSION_ORDINATE (dat, obj);
    case DWG_TYPE_DIMENSION_LINEAR:
      return dwg_dxfb_DIMENSION_LINEAR (dat, obj);
    case DWG_TYPE_DIMENSION_ALIGNED:
      return dwg_dxfb_DIMENSION_ALIGNED (dat, obj);
    case DWG_TYPE_DIMENSION_ANG3PT:
      return dwg_dxfb_DIMENSION_ANG3PT (dat, obj);
    case DWG_TYPE_DIMENSION_ANG2LN:
      return dwg_dxfb_DIMENSION_ANG2LN (dat, obj);
    case DWG_TYPE_DIMENSION_RADIUS:
      return dwg_dxfb_DIMENSION_RADIUS (dat, obj);
    case DWG_TYPE_DIMENSION_DIAMETER:
      return dwg_dxfb_DIMENSION_DIAMETER (dat, obj);
    case DWG_TYPE_POINT:
      return dwg_dxfb_POINT (dat, obj);
    case DWG_TYPE__3DFACE:
      return dwg_dxfb__3DFACE (dat, obj);
    case DWG_TYPE_SOLID:
      return dwg_dxfb_SOLID (dat, obj);
    case DWG_TYPE_TRACE:
      return dwg_dxfb_TRACE (dat, obj);
    case DWG_TYPE_SHAPE:
      return dwg_dxfb_SHAPE (dat, obj);
    case DWG_TYPE_VIEWPORT:
      return minimal ? 0 : dwg_dxfb_VIEWPORT (dat, obj);
    case DWG_TYPE_ELLIPSE:
      return dwg_dxfb_ELLIPSE (dat, obj);
    case DWG_TYPE_SPLINE:
      return dwg_dxfb_SPLINE (dat, obj);
    case DWG_TYPE_REGION:
      return dwg_dxfb_REGION (dat, obj);
    case DWG_TYPE__3DSOLID:
      return dwg_dxfb__3DSOLID (dat, obj);
    case DWG_TYPE_BODY:
      return dwg_dxfb_BODY (dat, obj);
    case DWG_TYPE_RAY:
      return dwg_dxfb_RAY (dat, obj);
    case DWG_TYPE_XLINE:
      return dwg_dxfb_XLINE (dat, obj);
    case DWG_TYPE_DICTIONARY:
      return minimal ? 0 : dwg_dxfb_DICTIONARY (dat, obj);
    case DWG_TYPE_MTEXT:
      return dwg_dxfb_MTEXT (dat, obj);
    case DWG_TYPE_LEADER:
      return dwg_dxfb_LEADER (dat, obj);
    case DWG_TYPE_TOLERANCE:
      return dwg_dxfb_TOLERANCE (dat, obj);
    case DWG_TYPE_MLINE:
#  if 1 || defined DEBUG_CLASSES
      // TODO: looks good, but acad import crashes
      return dwg_dxfb_MLINE (dat, obj);
#  else
      LOG_WARN ("Unhandled Entity MLINE in out_dxfb %u/" FMT_H, obj->index,
                obj->handle.value)
      if (0)
        // bypass -Wunused-function
        dwg_dxfb_MLINE (dat, obj);
      return DWG_ERR_UNHANDLEDCLASS;
#  endif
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
    /* no dxf */
    case DWG_TYPE_VX_TABLE_RECORD:
      LOG_INSANE ("Skip table %s in OBJECTS\n", obj->name);
      break;
    /* preR13: no dxfb */
    case DWG_TYPE_REPEAT:
      return dwg_dxfb_REPEAT (dat, obj);
    case DWG_TYPE_ENDREP:
      return dwg_dxfb_ENDREP (dat, obj);
    case DWG_TYPE__3DLINE:
      return dwg_dxfb__3DLINE (dat, obj);
    case DWG_TYPE_LOAD:
      (void)dwg_dxfb_LOAD;
      LOG_WARN ("LOAD cannot be represented in DXF; external SHX shape names "
                "may be missing");
      return 0;
    case DWG_TYPE_JUMP:
      return dwg_dxfb_JUMP (dat, obj);

    case DWG_TYPE_GROUP:
      return dwg_dxfb_GROUP (dat, obj);
    case DWG_TYPE_MLINESTYLE:
      return minimal ? 0 : dwg_dxfb_MLINESTYLE (dat, obj);
    case DWG_TYPE_OLE2FRAME:
      return minimal ? 0 : dwg_dxfb_OLE2FRAME (dat, obj);
    case DWG_TYPE_DUMMY:
      return 0;
    case DWG_TYPE_LONG_TRANSACTION:
      return minimal ? 0 : dwg_dxfb_LONG_TRANSACTION (dat, obj);
    case DWG_TYPE_LWPOLYLINE:
      return dwg_dxfb_LWPOLYLINE (dat, obj);
    case DWG_TYPE_HATCH:
      return dwg_dxfb_HATCH (dat, obj);
    case DWG_TYPE_XRECORD:
      return minimal ? 0 : dwg_dxfb_XRECORD (dat, obj);
    case DWG_TYPE_PLACEHOLDER:
      return minimal ? 0 : dwg_dxfb_PLACEHOLDER (dat, obj);
    case DWG_TYPE_PROXY_ENTITY:
      return minimal ? 0 : dwg_dxfb_PROXY_ENTITY (dat, obj);
    case DWG_TYPE_OLEFRAME:
      return minimal ? 0 : dwg_dxfb_OLEFRAME (dat, obj);
    case DWG_TYPE_VBA_PROJECT:
      if (!minimal)
        {
          LOG_ERROR ("Unhandled Object VBA_PROJECT");
          // dwg_dxfb_VBA_PROJECT(dat, obj);
          return DWG_ERR_UNHANDLEDCLASS;
        }
      return 0;
    case DWG_TYPE_LAYOUT:
      return minimal ? 0 : dwg_dxfb_LAYOUT (dat, obj);
    default:
      if (obj->type == obj->parent->layout_type)
        {
          return minimal ? 0 : dwg_dxfb_LAYOUT (dat, obj);
        }
      else if (obj->fixedtype == DWG_TYPE_ACIDBLOCKREFERENCE)
        {
          // an INSERT with its attribs, but its own class name
          error = dwg_dxfb_ACIDBLOCKREFERENCE (dat, obj);
          return error | dxfb_process_ACIDBLOCKREFERENCE (dat, obj, i);
        }
      /* > 500 */
      else if (DWG_ERR_UNHANDLEDCLASS
               & (error = dwg_dxfb_variable_type (obj->parent, dat,
                                                  (Dwg_Object *)obj)))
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

#endif /* DWG_PLUGIN_SPEC */

static int
dxfb_common_entity_handle_data (Bit_Chain *restrict dat,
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

#ifndef DWG_PLUGIN_SPEC

// see
// https://www.autodesk.com/techpubs/autocad/acad2000/dxf/header_section_group_codes_dxf_02.htm
AFL_GCC_TOOBIG
static int
dxfb_header_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *_obj = &dwg->header_vars;
  Dwg_Object *obj = NULL;
  double ms;
  const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  const char *codepage = dxf_codepage (dwg->header.codepage, dwg);
  const BITCODE_RL acadmaintver
      = dxf_acadmaintver (dat->version, dwg->header.maint_version);

  if (dwg->header.codepage != 30 && dwg->header.codepage != 29
      && dwg->header.codepage != 0 && dwg->header.version < R_2007)
    {
      // some asian or eastern-european codepage
      // see
      // https://github.com/mozman/ezdxf/blob/master/docs/source/dxfinternals/fileencoding.rst
      LOG_WARN ("Unknown codepage %d, assuming ANSI_1252",
                dwg->header.codepage);
    }

    // clang-format off
  #include "header_variables_dxf.spec"
  // clang-format on

  return 0;
}
AFL_GCC_POP

static int
dxfb_classes_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  BITCODE_BS j;

  SECTION (CLASSES);
  LOG_TRACE ("num_classes: %u\n", dwg->num_classes);
  for (j = 0; j < dwg->num_classes; j++)
    {
      const char *dxfname = dwg->dwg_class[j].dxfname;
      if (!dxfname)
        continue;
      // some classes are now builtin
      if (dat->version >= R_2004
          && (strEQc (dxfname, "ACDBPLACEHOLDER")
              || strEQc (dxfname, "LAYOUT")))
        continue;
      if (strEQc (dxfname, "DATATABLE"))
        dxfname = "ACDBDATATABLE";
      RECORD (CLASS);
      VALUE_TEXT_U8 (dxfname, 1);
      VALUE_T (dwg->dwg_class[j].cppname, 2);
      if (strEQc (dxfname, "SPATIAL_INDEX"))
        VALUE_TFF ("AutoCAD 2000", 3)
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

/* The number of the records of a table which are written to a pre-R13 DXF,
   as out_dxf.c: only the valid entries, and no STYLE without a name. */
static BITCODE_BL
dxfb_preR13_num_entries (Dwg_Data *restrict dwg, const BITCODE_H *entries,
                         const BITCODE_BL num_entries,
                         const Dwg_Object_Type type)
{
  BITCODE_BL n = 0;
  for (BITCODE_BL i = 0; entries && i < num_entries; i++)
    {
      const Dwg_Object *obj
          = entries[i] ? dwg_ref_object (dwg, entries[i]) : NULL;
      if (!obj || obj->type != type || !obj->tio.object)
        continue;
      if (type == DWG_TYPE_STYLE && obj->tio.object->tio.STYLE
          && obj->tio.object->tio.STYLE->name
          && bit_empty_T (obj->tio.object->tio.STYLE->name))
        continue;
      n++;
    }
  return n;
}

// The CONTROL of a table, before r13 with the number of the written records
#  define TABLE_CONTROL(token)                                                  \
  {                                                                           \
    const BITCODE_BL _num_entries = _ctrl->num_entries;                       \
    PRE (R_13b1)                                                              \
    {                                                                         \
      _ctrl->num_entries = dxfb_preR13_num_entries (                          \
          dwg, _ctrl->entries, _num_entries, DWG_TYPE_##token);               \
    }                                                                         \
    error |= dwg_dxfb_##token##_CONTROL (dat, ctrl);                          \
    _ctrl->num_entries = _num_entries;                                        \
  }

// minimal: only LTYPE, LAYER, STYLE, DIMSTYLE and BLOCK_RECORD, which the
// entities refer to. Without them ODA rejects a r13+ DXF.
static int
dxfb_tables_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  int error = 0;
  unsigned int i;

  SECTION (TABLES);
  SINCE (R_9c1)
  {
    Dwg_Object *ctrl
        = minimal ? NULL : dwg_get_first_object (dwg, DWG_TYPE_VPORT_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.VPORT_CONTROL)
      {
        Dwg_Object *obj = ctrl;
        Dwg_Object_VPORT_CONTROL *_ctrl = ctrl->tio.object->tio.VPORT_CONTROL;
        TABLE (VPORT);
        // add handle 5 here at first
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (VPORT);
        // TODO how far back can DXF read 1000?
        if (dat->version >= R_13b1 && dat->version != dat->from_version
            && dat->from_version >= R_2000)
          {
            /* if saved from newer version, eg. AC1032: */
            VALUE_TEXT ("ACAD", 1001);
            VALUE_TEXT ("DbSaveVer", 1000);
            VALUE_RS (dwg->header.dwg_version, 1071); // so that 69 is R_2018
          }
        for (i = 0; i < _ctrl->num_entries; i++)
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
                error |= dwg_dxfb_VPORT (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_LTYPE_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.LTYPE_CONTROL)
      {
        Dwg_Object *obj = ctrl;
        Dwg_Object_LTYPE_CONTROL *_ctrl = ctrl->tio.object->tio.LTYPE_CONTROL;
        TABLE (LTYPE);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (LTYPE);
        // first the 2 builtin ltypes: ByBlock, ByLayer
        SINCE (R_12)
        {
          if ((obj = dwg_ref_object (dwg, dwg->header_vars.LTYPE_BYBLOCK)))
            {
              dwg_dxfb_LTYPE (dat, obj);
            }
          if ((obj = dwg_ref_object (dwg, dwg->header_vars.LTYPE_BYLAYER)))
            {
              error |= dwg_dxfb_LTYPE (dat, obj);
            }
        }
        // here LTYPE_CONTINUOUS is already included
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_LTYPE)
              {
                error |= dwg_dxfb_LTYPE (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_LAYER_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.LAYER_CONTROL)
      {
        Dwg_Object *obj = ctrl;
        Dwg_Object_LAYER_CONTROL *_ctrl = ctrl->tio.object->tio.LAYER_CONTROL;
        TABLE (LAYER);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (LAYER);
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_LAYER)
              {
                error |= dwg_dxfb_LAYER (dat, obj);
                // else if (obj && obj->type == DWG_TYPE_DICTIONARY)
                //  error |= dwg_dxfb_DICTIONARY(dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  {
    Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_STYLE_CONTROL);
    if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.STYLE_CONTROL)
      {
        Dwg_Object *obj = ctrl;
        Dwg_Object_STYLE_CONTROL *_ctrl = ctrl->tio.object->tio.STYLE_CONTROL;
        TABLE (STYLE);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (STYLE);
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_STYLE)
              {
                // no empty record names before r13 (shape xrefs), as
                // out_dxf.c
                PRE (R_13b1)
                {
                  Dwg_Object_STYLE *_style = obj->tio.object->tio.STYLE;
                  if (_style->name && bit_empty_T (_style->name))
                    continue;
                }
                error |= dwg_dxfb_STYLE (dat, obj);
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
        Dwg_Object *obj = ctrl;
        Dwg_Object_VIEW_CONTROL *_ctrl = ctrl->tio.object->tio.VIEW_CONTROL;
        TABLE (VIEW);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (VIEW);
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_VIEW)
              error |= dwg_dxfb_VIEW (dat, obj);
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
        Dwg_Object *obj = ctrl;
        Dwg_Object_UCS_CONTROL *_ctrl = ctrl->tio.object->tio.UCS_CONTROL;
        TABLE (UCS);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (UCS);
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_UCS)
              {
                error |= dwg_dxfb_UCS (dat, obj);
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
        Dwg_Object *obj = ctrl;
        Dwg_Object_APPID_CONTROL *_ctrl = ctrl->tio.object->tio.APPID_CONTROL;
        TABLE (APPID);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (APPID);
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_APPID)
              {
                error |= dwg_dxfb_APPID (dat, obj);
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
        Dwg_Object *obj = ctrl;
        Dwg_Object_DIMSTYLE_CONTROL *_ctrl
            = ctrl->tio.object->tio.DIMSTYLE_CONTROL;
        TABLE (DIMSTYLE);
        COMMON_TABLE_CONTROL_FLAGS;
        TABLE_CONTROL (DIMSTYLE);
        // ignoring morehandles
        for (i = 0; i < _ctrl->num_entries; i++)
          {
            if (!_ctrl->entries)
              break;
            if (!_ctrl->entries[i])
              continue;
            obj = dwg_ref_object (dwg, _ctrl->entries[i]);
            if (obj && obj->fixedtype == DWG_TYPE_DIMSTYLE)
              {
                error |= dwg_dxfb_DIMSTYLE (dat, obj);
              }
          }
        ENDTAB ();
      }
  }
  // fool the warnings. this table is nowhere to be found in the wild. maybe
  // pre-R11
  if (0)
    {
      Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_VX_CONTROL);
      Dwg_Object_VX_CONTROL *_ctrl
          = ctrl && ctrl->tio.object ? ctrl->tio.object->tio.VX_CONTROL : NULL;
      if (_ctrl && ctrl->fixedtype == DWG_TYPE_VX_CONTROL)
        {
          Dwg_Object *obj = ctrl;
          TABLE (VX_TABLE_RECORD);
          COMMON_TABLE_CONTROL_FLAGS;
          error |= dwg_dxfb_VX_CONTROL (dat, ctrl);
          for (i = 0; i < _ctrl->num_entries; i++)
            {
              if (!_ctrl->entries)
                break;
              if (!_ctrl->entries[i])
                continue;
              obj = dwg_ref_object (dwg, _ctrl->entries[i]);
              if (obj && obj->fixedtype == DWG_TYPE_VX_TABLE_RECORD)
                {
                  RECORD (VX_TABLE_RECORD);
                  error |= dwg_dxfb_VX_TABLE_RECORD (dat, obj);
                }
            }
          ENDTAB ();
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
    error |= dwg_dxfb_BLOCK_CONTROL (dat, ctrl);

#  if 0
    for (i = 0; i < dwg->num_objects; i++)
      {
        Dwg_Object *hdr = &dwg->object[i];
        if (hdr && hdr->supertype == DWG_SUPERTYPE_OBJECT
            && hdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
          {
            RECORD (BLOCK_RECORD);
            error |= dwg_dxfb_BLOCK_HEADER (dat, hdr);
          }
      }
#  else
    mspace = dwg_model_space_object (dwg);
    if (!mspace)
      return DWG_ERR_INVALIDDWG;
    RECORD (BLOCK_RECORD);
    if (mspace->tio.object && mspace->tio.object->tio.BLOCK_HEADER)
      error |= dwg_dxfb_BLOCK_HEADER (dat, mspace);
    ref = dwg_paper_space_ref (dwg);
    pspace = ref ? dwg_ref_object (dwg, ref) : NULL;
    if (pspace && pspace->tio.object && pspace->tio.object->tio.BLOCK_HEADER)
      {
        RECORD (BLOCK_RECORD);
        error |= dwg_dxfb_BLOCK_HEADER (dat, pspace);
      }
    for (i = 0; i < _ctrl->num_entries; i++)
      {
        if (!_ctrl->entries)
          break;
        if (!_ctrl->entries[i])
          continue;
        obj = dwg_ref_object (dwg, _ctrl->entries[i]);
        if (obj && obj->fixedtype == DWG_TYPE_BLOCK_HEADER && obj->tio.object
            && obj->tio.object->tio.BLOCK_HEADER && obj != mspace
            && obj != pspace)
          {
            RECORD (BLOCK_RECORD);
            error |= dwg_dxfb_BLOCK_HEADER (dat, obj);
          }
      }
#  endif

    ENDTAB ();
  }

  ENDSEC ();
  return 0;
}

static void
dxfb_ENDBLK_empty (Bit_Chain *restrict dat, const Dwg_Object *restrict hdr)
{
  Dwg_Object *obj = (Dwg_Object *)calloc (1, sizeof (Dwg_Object));
  obj->parent = hdr->parent;
  obj->index = obj->parent->num_objects;
  dwg_setup_ENDBLK (obj);
  obj->tio.entity->ownerhandle
      = (Dwg_Object_Ref *)calloc (1, sizeof (Dwg_Object_Ref));
  obj->tio.entity->ownerhandle->obj = (Dwg_Object *)hdr;
  obj->tio.entity->ownerhandle->handleref = hdr->handle;
  obj->tio.entity->ownerhandle->absolute_ref = hdr->handle.value;
  dwg_dxfb_ENDBLK (dat, obj);
  free (obj->tio.entity->tio.ENDBLK);
  free (obj->tio.entity->ownerhandle);
  free (obj->tio.entity);
  if (obj->parent->opts & DWG_OPTS_IN)
    free (obj->dxfname);
  if (obj->parent->opts & DWG_OPTS_INJSON)
    free (obj->name);
  free (obj);
}

static int
dxfb_block_write (Bit_Chain *restrict dat, const Dwg_Object *restrict hdr,
                  const Dwg_Object *restrict mspace,
                  const Dwg_Object *restrict pspace, int *restrict i)
{
  int error = 0;
  Dwg_Object *restrict obj;
  const Dwg_Object_BLOCK_HEADER *restrict _hdr;
  Dwg_Object *restrict endblk;
  Dwg_Data *dwg;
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
  dwg = hdr->parent;
  obj = get_first_owned_block (hdr); // BLOCK

  if (obj && obj->fixedtype == DWG_TYPE_BLOCK)
    {
      error |= dwg_dxfb_object (dat, obj, i);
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
  // MULTILEADER, ... They are all under ENTITIES later. Note: the objects may
  // vary (e.g. example_2000), but the index not
  if ((hdr == mspace) || (hdr->index == mspace->index))
    obj = NULL;
  else if ((hdr == pspace) || (pspace && hdr->index == pspace->index))
    obj = NULL;
  else
    obj = get_first_owned_entity (hdr); // first_entity
  if (dat->version < R_13b1 && obj)
    {
      // Pre-R13, as out_dxf.c: SEQEND/VERTEX are not in _hdr->entities[].
      // Iterate the objects, and with each POLYLINE/INSERT directly owned by
      // this block also write its trailing VERTEX/ATTRIB/SEQEND children.
      const BITCODE_RLL hdr_ref = hdr->handle.value;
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
          if (!ohdl || !ohdl->absolute_ref || ohdl->absolute_ref != hdr_ref)
            continue;
          {
            // the POLYLINE and INSERT of a r13+ drawing write their
            // sub-entities and advance the index
            int k = j;
            error |= dwg_dxfb_object (dat, o, &k);
          }
          if (dat->from_version < R_13b1 && is_insert_polyline (o->fixedtype))
            {
              int k = j + 1;
              while ((BITCODE_BL)k < dwg->num_objects)
                {
                  Dwg_Object *child = &dwg->object[k];
                  if (!is_attrib_vertex (child->fixedtype)
                      && child->fixedtype != DWG_TYPE_SEQEND)
                    break;
                  error |= dwg_dxfb_object (dat, child, &k);
                  j = k; // advance past the written children
                  k++;
                }
            }
        }
    }
  else
    while (obj)
      {
        if (obj->supertype == DWG_SUPERTYPE_ENTITY
            && obj->fixedtype != DWG_TYPE_ENDBLK && obj->tio.entity != NULL
            && (obj->tio.entity->entmode != 2
                || (obj->tio.entity->ownerhandle != NULL
                    && obj->tio.entity->ownerhandle->absolute_ref != mspace_ref
                    && obj->tio.entity->ownerhandle->absolute_ref
                           != pspace_ref)))
          error |= dwg_dxfb_object (dat, obj, i);
        obj = get_next_owned_block_entity (hdr, obj); // until last_entity
      }
  endblk = get_last_owned_block (hdr);
  if (endblk)
    error |= dwg_dxfb_ENDBLK (dat, endblk);
  else
    {
      char *s = bit_T_to_utf8 (_hdr->name);
      LOG_WARN ("Empty ENDBLK for \"%s\" " FORMAT_HV, s ? s : "",
                hdr ? hdr->handle.value : 0);
      bit_free_T_utf8 (s, _hdr->name);
      dxfb_ENDBLK_empty (dat, hdr);
    }
  return error;
}

static int
dxfb_blocks_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  int i = 0;
  Dwg_Object *restrict mspace = dwg_model_space_object (dwg);
  Dwg_Object *restrict pspace = dwg_paper_space_object (dwg);

  if (!mspace)
    return DWG_ERR_UNHANDLEDCLASS;

  SECTION (BLOCKS);
  /* There may be unconnected blocks (not caught by above),
     such as pspace referred by a LAYOUT or DIMENSION, so for simplicity just
     scan all BLOCK_HEADER's and just skip *Model_Space and *Paper_Space.
     pspace might be NULL.
   */
  {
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
                /* Pass a copy of the loop index: dxfb_block_write() advances
                   it past the sub-entities of the INSERTs and POLYLINEs it
                   writes, which is right for the ENTITIES walk but here
                   skips the BLOCK_HEADERs that follow, and their bodies
                   never reach the output (GH #1409). */
                int j = i;
                error |= dxfb_block_write (dat, obj, mspace, pspace, &j);
              }
          }
      }
  }

  ENDSEC ();
  return error;
}

static int
dxfb_entities_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  Dwg_Object *restrict ms = dwg_model_space_object (dwg);
  Dwg_Object *restrict ps = dwg_paper_space_object (dwg);
  Dwg_Object *obj;
  if (!ms)
    return DWG_ERR_INVALIDDWG;

  SECTION (ENTITIES);
  if (dat->from_version < R_13b1 && dat->version < R_13b1)
    {
      // Pre-R13, as out_dxf.c: all objects in file order. SEQEND and VERTEX
      // are not in _hdr->entities[], their owner is the INSERT/POLYLINE.
      const BITCODE_RLL ms_ref = ms->handle.value;
      const BITCODE_RLL ps_ref = ps ? ps->handle.value : 0;
      for (int i = 0; (BITCODE_BL)i < dwg->num_objects; i++)
        {
          Dwg_Object *o = &dwg->object[i];
          Dwg_Object_Ref *ohdl;
          if (o->supertype != DWG_SUPERTYPE_ENTITY || !o->tio.entity)
            continue;
          // a JUMP is no entity, only a marker of the R11 entity sections
          if (o->fixedtype == DWG_TYPE_BLOCK || o->fixedtype == DWG_TYPE_ENDBLK
              || o->fixedtype == DWG_TYPE_JUMP)
            continue;
          ohdl = o->tio.entity->ownerhandle;
          if (!ohdl || !ohdl->absolute_ref)
            {
              // VERTEX/SEQEND/ATTRIB have no owner in pre-R13 files. They go
              // where the previous POLYLINE or INSERT goes: not into
              // ENTITIES with a block entity.
              if (is_attrib_vertex (o->fixedtype)
                  || o->fixedtype == DWG_TYPE_SEQEND)
                {
                  Dwg_Object *parent = NULL;
                  for (int k = i - 1; k >= 0; k--)
                    {
                      if (is_insert_polyline (dwg->object[k].fixedtype))
                        {
                          parent = &dwg->object[k];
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
              error |= dwg_dxfb_object (dat, o, &i); // assume ms
              continue;
            }
          if (ohdl->absolute_ref == ms_ref || ohdl->absolute_ref == ps_ref)
            {
              error |= dwg_dxfb_object (dat, o, &i); // directly in ms/ps
              continue;
            }
          // a sub-entity of an INSERT/POLYLINE in ms/ps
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
                  error |= dwg_dxfb_object (dat, o, &i);
              }
          }
        }
    }
  else
    {
      // First mspace
      obj = get_first_owned_entity (ms); // first_entity or entities[0]
      while (obj)
        {
          int i = obj->index;
          error |= dwg_dxfb_object (dat, obj, &i);
          obj = get_next_owned_block_entity (ms, obj); // until last_entity
        }
      // Then all pspace entities. just filter out other BLOCKS entities
      if (ps)
        {
          obj = get_first_owned_entity (ps);
          while (obj)
            {
              int i = obj->index;
              error |= dwg_dxfb_object (dat, obj, &i);
              obj = get_next_owned_block_entity (ps, obj);
            }
        }
    }
  ENDSEC ();
  return error;
}

static int
dxfb_objects_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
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
    error |= dwg_dxfb_object (dat, nod, &i);
  for (i = 0; (BITCODE_BL)i < dwg->num_objects; i++)
    {
      const Dwg_Object *restrict obj = &dwg->object[i];
      if (obj == nod)
        continue;
      if (obj->supertype == DWG_SUPERTYPE_OBJECT
          && obj->fixedtype != DWG_TYPE_BLOCK_HEADER
          && !dwg_obj_is_control (obj))
        error |= dwg_dxfb_object (dat, obj, &i);
    }
  ENDSEC ();
  return error;
}

// The constant part of the ACDSDATA section, as AutoCAD writes it: the
// versions and the 6 schemas, with the schema indices 0 AcDb_Thumbnail_Schema,
// 1 AcDb3DSolid_ASM_Data and 4 built-in. Pairs of group code and value.
// same as in out_dxf.c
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

// one value of the constant schema, by the binary type of the group code
static void
dxfb_acds_value (Bit_Chain *restrict dat, const int code,
                 const char *restrict value)
{
  switch (dwg_resbuf_value_type (code))
    {
    case DWG_VT_STRING:
      VALUE_TEXT (value, code);
      break;
    case DWG_VT_INT32:
      VALUE_RL (atol (value), code);
      break;
    case DWG_VT_INT16:
      VALUE_RS (atoi (value), code);
      break;
    default: // 280-289 and bool
      VALUE_RC (atoi (value), code);
      break;
    }
}

// the ACDSDATA r2013+ section, as in out_dxf.c
static int
dxfb_acds_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  unsigned num, i;
  AcDs_Rec *rec = acds_collect_records (dwg, &num);
  if (!rec)
    return 0;
  SECTION (ACDSDATA);
  for (i = 0; i < sizeof (acds_schema_dxf) / sizeof (acds_schema_dxf[0]); i++)
    dxfb_acds_value (dat, acds_schema_dxf[i].code, acds_schema_dxf[i].value);
  for (i = 0; i < num; i++)
    {
      char hdl[20];
      RECORD (ACDSRECORD);
      VALUE_RL (rec[i].schidx, 90);
      VALUE_TEXT ("AcDbDs::ID", 2);
      VALUE_RC (10, 280);
      snprintf (hdl, sizeof (hdl), "%llX", (unsigned long long)rec[i].handle);
      VALUE_TEXT (hdl, 320);
      VALUE_TEXT (rec[i].schidx == ACDS_SCHEMA_THUMBNAIL ? "Thumbnail_Data"
                                                         : "ASM_Data",
                  2);
      VALUE_RC (15, 280);
      VALUE_RL (rec[i].size, 94);
      VALUE_BINARY (rec[i].data, rec[i].size, 310);
    }
  ENDSEC ();
  free (rec);
  return 0;
}

static int
dxfb_thumbnail_write (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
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

int
dwg_write_dxfb (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  bool repeat_blocks;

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
  // the r2007+ DIMSTYLE fields and their r2000-r2004 EED (GH #223)
  dwg_convert_DIMSTYLE_vars (dwg, dat->from_version, dat->version);
  // The text of a DXF before r2007 is in the codepage of the drawing, the
  // $DWGCODEPAGE: the strings are converted to it.
  dat->codepage = dwg->header.codepage;
  // Propagate the input-format flags, the specs check them.
  dat->opts |= dwg->opts & DWG_OPTS_IN;
  if (dwg->header.version <= R_2000 && dwg->header.from_version > R_2000)
    dwg_fixup_BLOCKS_entities (dwg);
  dwg_resolve_objectrefs_silent (dwg);

  fprintf (dat->fh, "AutoCAD Binary DXF\r\n%c%c", 0x1a, 0);
  // VALUE_TEXT (dwg_api_package_string (), 999); // not used in binary DXF

  // a minimal header requires only $ACADVER, $HANDSEED, and then ENTITIES
  // see https://pythonhosted.org/ezdxf/dxfinternals/filestructure.html
  // But a r13+ DXF needs the TABLES the entities refer to.
  dxfb_header_write (dat, dwg);

  if (minimal && !repeat_blocks && dat->version >= R_13b1)
    {
      if (dxfb_tables_write (dat, dwg) >= DWG_ERR_CRITICAL)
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
          if (dxfb_classes_write (dat, dwg) >= DWG_ERR_CRITICAL)
            goto fail;
        }

      if (dxfb_tables_write (dat, dwg) >= DWG_ERR_CRITICAL)
        goto fail;

      if (dxfb_blocks_write (dat, dwg) >= DWG_ERR_CRITICAL)
        goto fail;
    }

  if (dxfb_entities_write (dat, dwg) >= DWG_ERR_CRITICAL)
    goto fail;

  if (!minimal)
    {
      SINCE (R_13b1)
      {
        if (dxfb_objects_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
      }
      SINCE (R_2013)
      {
        if (dxfb_acds_write (dat, dwg) >= DWG_ERR_CRITICAL)
          goto fail;
      }
      SINCE (R_2000b)
      {
        if (dxfb_thumbnail_write (dat, dwg) >= DWG_ERR_CRITICAL)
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

/* Dispatch to the impl on the type dynamically */
int
dwg_dxfb_subent (Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,
                 Dwg_Object *restrict obj)
{

#  undef DWG_ENTITY
#  undef DWG_OBJECT
#  define DISPATCH_TYPE(ENT, TOKEN)                                             \
  case DWG_TYPE_##TOKEN:                                                      \
    return dwg_dxfb_##TOKEN##_impl (dat, hdl_dat, str_dat,                    \
                                    obj->tio.ENT->tio.TOKEN);
#  define DWG_ENTITY(name) DISPATCH_TYPE (entity, name)
#  define DWG_OBJECT(name) DISPATCH_TYPE (object, name)

  switch (obj->fixedtype)
    {
// clang-format off
    #include "objects.inc"
    // clang-format on
    case DWG_TYPE_FREED:
      break;
    case DWG_TYPE_UNUSED:
    case DWG_TYPE_ACDSRECORD:
    case DWG_TYPE_ACDSSCHEMA:
    case DWG_TYPE_NPOCOLLECTION:
    case DWG_TYPE_POINTCLOUD:
    case DWG_TYPE_RAPIDRTRENDERENVIRONMENT:
    case DWG_TYPE_XREFPANELOBJECT:
    default:
      LOG_ERROR ("Unhandled subent %s, fixedtype %d in objects.inc",
                 dwg_type_name (obj->fixedtype), (int)obj->fixedtype);
    }

#  undef DWG_ENTITY
#  undef DWG_OBJECT

  return DWG_ERR_UNHANDLEDCLASS;
}

#  undef IS_PRINT
#  undef IS_DXF

#endif /* DWG_PLUGIN_SPEC */
