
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
 * in_dxf.c: read ascii and binary DXF
 * written by Reini Urban
 */

#include "config.h"
#ifdef __STDC_ALLOC_LIB__
#  define __STDC_WANT_LIB_EXT2__ 1 /* for strdup */
#else
#  define _USE_BSD 1
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <limits.h>
#include <errno.h>
// #include <ctype.h>
#include <math.h>
// strings.h or string.h
#ifdef AX_STRCASECMP_HEADER
#  include AX_STRCASECMP_HEADER
#endif

#define IS_INDXF
#include "common.h"
#include "importer.h"
#include "codepages.h"
#include "bits.h"
#include "dwg.h"
#include "out_dxf.h"
#include "decode.h"
#include "encode.h"
#include "dynapi.h"
#include "hash.h"
#include "classes.h"
#include "free.h"
#include "geom.h"

#define DWG_LOGLEVEL loglevel
#include "logging.h"

#include "in_dxf.h"

#ifndef _DWG_API_H_
// dwg_api.h is too big
Dwg_Object *dwg_obj_generic_to_object (const void *restrict obj,
                                       int *restrict error);
#endif
// from dwg_api.c
Dwg_Object_DICTIONARY *
dwg_add_DICTIONARY (Dwg_Data *restrict dwg,
                    const char *restrict name, /* the NOD entry */
                    const char *restrict text, /* maybe NULL */
                    const BITCODE_RLL absolute_ref);
Dwg_Object_VX_TABLE_RECORD *
dwg_add_VX (Dwg_Data *restrict dwg,
            const char *restrict name /* maybe NULL */);
Dwg_Object_BLOCK_HEADER *dwg_add_BLOCK_HEADER (Dwg_Data *restrict dwg,
                                               const char *restrict name);
EXPORT int dwg_complete_Document (Dwg_Data *restrict dwg,
                                  const int header_vars);
Dwg_Object_LAYER *dwg_add_LAYER (Dwg_Data *restrict dwg,
                                 const char *restrict name);
Dwg_Object_DBCOLOR *dwg_add_DBCOLOR (Dwg_Data *restrict dwg,
                                     const Dwg_Color *restrict color);
// from dwg.c
BITCODE_RLL
dwg_new_handseed (Dwg_Data *restrict dwg);
BITCODE_H
dwg_find_tablehandle_silent (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table);

/* the current version per spec block */
static unsigned int cur_ver = 0;
static char buf[4096];
static long start, end; // stream offsets
static array_hdls *header_hdls = NULL;
static array_hdls *eed_hdls = NULL;
// the slot a 1001 reserved for its group's first value (see add_eed)
static Dwg_Object *appid_obj = NULL;
static int appid_slot = 0;
static array_hdls *obj_hdls = NULL;

// static long num_dxf_objs;  // how many elements are added
// static long size_dxf_objs; // how many elements are allocated
// static Dxf_Objs *dxf_objs;

/* The dynapi setters copy f->size bytes from the value. The DXF integers are
   stored in the pair as int, long or 64bit, so on a big-endian host the
   first bytes are the wrong ones for a 1 or 2 byte field. Narrow it. */
#ifdef WORDS_BIGENDIAN
static const void *
dxf_val (Dxf_Pair *restrict pair, const size_t size)
{
  static union
  {
    uint8_t c;
    uint16_t s;
    uint32_t l;
    uint64_t ll;
  } u;
  uint64_t v;
  if (!size)
    return &pair->value;
  switch (pair->type)
    {
    case DWG_VT_INT64:
      v = pair->value.rll;
      break;
    case DWG_VT_INT32:
      v = (uint64_t)(int64_t)pair->value.l;
      break;
    case DWG_VT_BOOL:
    case DWG_VT_INT8:
    case DWG_VT_INT16:
      v = (uint64_t)(int64_t)pair->value.i;
      break;
    default:
      return &pair->value;
    }
  if (size == 1)
    {
      u.c = (uint8_t)v;
      return &u.c;
    }
  if (size == 2)
    {
      u.s = (uint16_t)v;
      return &u.s;
    }
  if (size == 4)
    {
      u.l = (uint32_t)v;
      return &u.l;
    }
  u.ll = v;
  return &u.ll;
}
static size_t
dxf_fsize (const char *name, const char *field)
{
  const Dwg_DYNAPI_field *f = dwg_dynapi_entity_field (name, field);
  return f && !f->is_malloc ? f->size : 0;
}
static size_t
dxf_subsize (const char *subclass, const char *field)
{
  const Dwg_DYNAPI_field *f = dwg_dynapi_subclass_field (subclass, field);
  return f && !f->is_malloc ? f->size : 0;
}
#else
#  define dxf_val(pair, size) ((const void *)&(pair)->value)
#  define dxf_fsize(name, field) 0
#  define dxf_subsize(subclass, field) 0
#endif

/* An array COUNT read from the input, where each element needs at least
   one more byte of input: false if the rest cannot hold it. */
static bool
dxf_count_ok (const Bit_Chain *restrict dat, const uint64_t count)
{
  return count == 0
         || (dat->byte < dat->size && count <= dat->size - dat->byte);
}

#define EXPECT_DXF(nam, field, dxf)                                           \
  if (pair == NULL || pair->code != dxf)                                      \
    {                                                                         \
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s", nam,       \
                 pair ? pair->code : -1, dxf, #field);                        \
      return pair;                                                            \
    }
#define EXPECT_INT_DXF(field, dxf, _type)                                     \
  EXPECT_DXF (obj->name, #field, dxf);                                        \
  dwg_dynapi_entity_set_value (o, obj->name, field,                           \
                               dxf_val (pair, dxf_fsize (obj->name, field)),  \
                               1);                                            \
  LOG_TRACE ("%s.%s = %d [" #_type " %d]\n", obj->name, field, pair->value.i, \
             pair->code);                                                     \
  dxf_free_pair (pair);                                                       \
  pair = NULL;
#define EXPECT_UINT_DXF(field, dxf, _type)                                    \
  EXPECT_DXF (obj->name, #field, dxf);                                        \
  if (pair->value.l < 0)                                                      \
    {                                                                         \
      LOG_ERROR ("%s: Unexpected DXF value %ld for %s code %d", obj->name,    \
                 pair ? pair->value.l : 0, #field, dxf);                      \
      return pair;                                                            \
    }                                                                         \
  dwg_dynapi_entity_set_value (o, obj->name, field,                           \
                               dxf_val (pair, dxf_fsize (obj->name, field)),  \
                               1);                                            \
  LOG_TRACE ("%s.%s = %d [" #_type " %d]\n", obj->name, field, pair->value.i, \
             pair->code);                                                     \
  dxf_free_pair (pair);                                                       \
  pair = NULL
#define EXPECT_DBL_DXF(field, dxf, _type)                                     \
  EXPECT_DXF (obj->name, #field, dxf);                                        \
  dwg_dynapi_entity_set_value (o, obj->name, field, &pair->value, 1);         \
  LOG_TRACE ("%s.%s = %f [" #_type " %d]\n", obj->name, field, pair->value.d, \
             pair->code);                                                     \
  dxf_free_pair (pair);                                                       \
  pair = NULL
#define EXPECT_H_DXF(field, htype, dxf, _type)                                \
  EXPECT_DXF (obj->name, #field, dxf);                                        \
  if (pair->value.h)                                                          \
    {                                                                         \
      BITCODE_H hdl = dwg_add_handleref (dwg, htype, pair->value.h, obj);     \
      dwg_dynapi_entity_set_value (o, obj->name, field, &hdl, 1);             \
      LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n", obj->name, field,         \
                 ARGS_REF (hdl), pair->code);                                 \
    }                                                                         \
  dxf_free_pair (pair);                                                       \
  pair = NULL
#define EXPECT_T_DXF(field, dxf)                                              \
  EXPECT_DXF (obj->name, #field, dxf);                                        \
  if (pair->value.s.ptr)                                                      \
    {                                                                         \
      DXF_SET_T (obj->parent, pair->value.s.ptr, dwg_dynapi_entity_set_value, \
                 o, obj->name, field);                                        \
      LOG_TRACE ("%s.%s = \"%s\" [T %d]\n", obj->name, field, pair->value.s.ptr,\
                 pair->code);                                                 \
    }                                                                         \
  dxf_free_pair (pair);                                                       \
  pair = NULL

#define SUB_FIELD_VALUE(sub, nam) o->sub.nam
#define EXPECT_SUB_INT_DXF(sub, field, dxf, _type)                            \
  EXPECT_DXF (obj->name, field, dxf);                                         \
  dwg_dynapi_subclass_set_value (dwg, o, f->type, field,                      \
                                 dxf_val (pair, dxf_subsize (f->type, field)),\
                                 1);                                          \
  LOG_TRACE ("%s.%s.%s = %d [" #_type " %d]\n", obj->name, sub, field,        \
             pair->value.i, pair->code);                                      \
  dxf_free_pair (pair);                                                       \
  pair = NULL;
#define EXPECT_SUB_UINT_DXF(sub, field, dxf, _type)                           \
  EXPECT_DXF (obj->name, field, dxf);                                         \
  if (pair->value.l < 0)                                                      \
    {                                                                         \
      LOG_ERROR ("%s: Unexpected DXF value %ld for %s.%s code %d", obj->name, \
                 pair ? pair->value.l : 0, sub, field, dxf);                  \
      return pair;                                                            \
    }                                                                         \
  dwg_dynapi_subclass_set_value (dwg, o, #_type, field, &pair->value, 1);     \
  LOG_TRACE ("%s.%s.%s = %ld [" #_type " %d]\n", obj->name, sub, field,       \
             pair->value.l, pair->code);                                      \
  dxf_free_pair (pair);                                                       \
  pair = NULL;
#define EXPECT_SUB_DBL_DXF(sub, field, dxf, _type)                            \
  EXPECT_DXF (obj->name, field, dxf);                                         \
  dwg_dynapi_subclass_set_value (dwg, o, #_type, #field, &pair->value, 1);    \
  LOG_TRACE ("%s.%s.%s = %g [%s %d]\n", obj->name, sub, field, pair->value.d, \
             #_type, pair->code);                                             \
  dxf_free_pair (pair);                                                       \
  pair = NULL;
#define EXPECT_SUB_H_DXF(sub, field, htype, dxf, _type)                       \
  EXPECT_DXF (obj->name, field, dxf);                                         \
  if (pair->value.h)                                                          \
    {                                                                         \
      BITCODE_H hdl = dwg_add_handleref (dwg, htype, pair->value.h, obj);     \
      dwg_dynapi_subclass_set_value (dwg, o, f->type, field, &hdl, 1);        \
      LOG_TRACE ("%s.%s.%s = " FORMAT_REF " [H %d]\n", obj->name, sub, field, \
                 ARGS_REF (hdl), pair->code);                                 \
    }                                                                         \
  dxf_free_pair (pair);                                                       \
  pair = NULL
#define EXPECT_SUB_T_DXF(sub, field, dxf, _type)                              \
  EXPECT_DXF (obj->name, field, dxf);                                         \
  if (pair->value.s.ptr)                                                      \
    {                                                                         \
      DXF_SET_T (dwg, pair->value.s.ptr, dwg_dynapi_subclass_set_value, dwg,  \
                 o, _type, field);                                            \
      LOG_TRACE ("%s.%s.%s = \"%s\" [T %d]\n", obj->name, sub, field,         \
                 pair->value.s.ptr, pair->code);                              \
    }                                                                         \
  dxf_free_pair (pair);                                                       \
  pair = NULL

// stricter ordering for special subclasses:
#define FIELD_B(field, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_INT_DXF (#field, dxf, B);                                        \
    }
#define SUB_FIELD_B(sub, field, dxf)                                          \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_INT_DXF (#sub, #field, dxf, B);                              \
    }
#define FIELD_RC(field, dxf)                                                  \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_INT_DXF (#field, dxf, RC);                                       \
    }
#define FIELD_BS(field, dxf)                                                  \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_INT_DXF (#field, dxf, BS);                                       \
    }
#define FIELD_BLd(field, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_INT_DXF (#field, dxf, BLd);                                      \
    }
#define SUB_FIELD_BLd(sub, field, dxf)                                        \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_INT_DXF (#sub, #field, dxf, BLd);                            \
    }
#define FIELD_BL(field, dxf)                                                  \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_UINT_DXF (#field, dxf, BL);                                      \
    }
#define SUB_FIELD_BL(sub, field, dxf)                                         \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_UINT_DXF (#sub, #field, dxf, BL);                            \
    }
#define FIELD_BD(field, dxf)                                                  \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DBL_DXF (#field, dxf, BD);                                       \
    }
#define FIELD_BD0(field, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      pos = dat->byte;                                                        \
      pair = dxf_read_pair (dat);                                             \
      if (pair && pair->code == dxf)                                          \
        {                                                                     \
          EXPECT_DBL_DXF (#field, dxf, BD);                                   \
        }                                                                     \
      else                                                                    \
        dat->byte = pos;                                                      \
    }
#define FIELD_BL0(field, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      pos = dat->byte;                                                        \
      pair = dxf_read_pair (dat);                                             \
      if (pair && pair->code == dxf)                                          \
        {                                                                     \
          EXPECT_UINT_DXF (#field, dxf, BL);                                  \
        }                                                                     \
      else                                                                    \
        dat->byte = pos;                                                      \
    }
#define FIELD_3BD(field, dxf)                                                 \
  if (dxf)                                                                    \
    {                                                                         \
      BITCODE_3BD pt;                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DXF (obj->name, #field, dxf);                                    \
      pt.x = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DXF (obj->name, #field, dxf + 10);                               \
      pt.y = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DXF (obj->name, #field, dxf + 20);                               \
      pt.z = pair->value.d;                                                   \
      dwg_dynapi_entity_set_value (o, obj->name, #field, &pt, 1);             \
      LOG_TRACE ("%s.%s = (%f, %f, %f) [3BD %d]\n", obj->name, #field, pt.x,  \
                 pt.y, pt.z, pair->code - 20);                                \
      dxf_free_pair (pair);                                                   \
    }
#define FIELD_3BD_1(field, dxf)                                               \
  if (dxf)                                                                    \
    {                                                                         \
      BITCODE_3BD pt;                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DXF (obj->name, #field, dxf);                                    \
      pt.x = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DXF (obj->name, #field, dxf + 1);                                \
      pt.y = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_DXF (obj->name, #field, dxf + 2);                                \
      pt.z = pair->value.d;                                                   \
      dwg_dynapi_entity_set_value (o, obj->name, #field, &pt, 1);             \
      LOG_TRACE ("%s.%s = (%f, %f, %f) [3BD_1 %d]\n", obj->name, #field,      \
                 pt.x, pt.y, pt.z, pair->code - 2);                           \
      dxf_free_pair (pair);                                                   \
    }
#define SUB_FIELD_BD(sub, field, dxf, _type)                                  \
  if (dxf)                                                                    \
    {                                                                         \
      BITCODE_BD pt;                                                          \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_DBL_DXF (sub, field, dxf, RD);                               \
      pt = pair->value.d;                                                     \
      dxf_free_pair (pair);                                                   \
    }
#define SUB_FIELD_2BD(sub, field, dxf)                                        \
  if (dxf)                                                                    \
    {                                                                         \
      BITCODE_2BD pt;                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_DBL_DXF (sub, field.x, dxf, RD);                             \
      pt.x = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_DBL_DXF (sub, field.y, dxf + 10, RD);                        \
      pt.y = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
    }
#define SUB_FIELD_3BD(sub, field, dxf)                                        \
  if (dxf)                                                                    \
    {                                                                         \
      BITCODE_3BD pt;                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_DBL_DXF (sub, field.x, dxf, RD);                             \
      pt.x = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_DBL_DXF (sub, field.y, dxf + 10, RD);                        \
      pt.y = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
                                                                              \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_DBL_DXF (sub, field.z, dxf + 20, RD);                        \
      pt.z = pair->value.d;                                                   \
      dxf_free_pair (pair);                                                   \
    }
#define FIELD_HANDLE(field, code, dxf)                                        \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_H_DXF (#field, code, dxf, H);                                    \
    }
#define SUB_FIELD_HANDLE(sub, field, code, dxf)                               \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_H_DXF (#sub, #field, code, dxf, H);                          \
    }
#define FIELD_T(field, dxf)                                                   \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_T_DXF (#field, dxf);                                             \
    }
#define SUB_FIELD_T(sub, field, dxf)                                          \
  if (dxf)                                                                    \
    {                                                                         \
      pair = dxf_read_pair (dat);                                             \
      EXPECT_SUB_T_DXF (#sub, #field, dxf, "T");                              \
    }
#define FIELD_CMC(field, dxf) dxf_read_CMC (dwg, dat, &o->field, #field, dxf)
// Not only since R_2004: a DXF writer that keeps an object it does not
// know (e.g. ezdxf saving a 2018 drawing as R2000) passes its colors on.
// dxf_read_CMC backs up when the color is not there.
#define FIELD_CMC2004(field, dxf) FIELD_CMC (field, dxf)
#ifndef SKIP_INVALID_DXF
#  define HANDLE_INVALID(kind)                                                \
    LOG_WARN ("DXF line %" PRIuSIZE                                           \
              ": Failed to process %s in %s - SKIPPING",                      \
              dat->lineno, dxfname, #kind);                                   \
    free (dxfname);                                                           \
    obj->invalid = 1;                                                         \
    for (;;)                                                                  \
      {                                                                       \
        pair = dxf_read_pair (dat);                                           \
        DXF_CHECK_EOF;                                                        \
        if (pair == NULL || pair->code == 0)                                  \
          {                                                                   \
            break;                                                            \
          }                                                                   \
        dxf_free_pair (pair);                                                 \
      }
#else
#  define HANDLE_INVALID(kind)                                                \
    LOG_WARN ("DXF line %" PRIuSIZE ": Failed to process %s in %s",           \
              dat->lineno, dxfname, #kind);                                   \
    free (dxfname);                                                           \
    obj->invalid = 1;                                                         \
    return DWG_ERR_INVALIDDWG;
#endif

static void *
xcalloc (size_t n, size_t s)
{
  void *p;
  if ((n * s) > INT32_MAX)
    goto err;
  p = calloc (n, s);
  if (!p)
    {
    err:
      LOG_ERROR ("Out of memory with calloc %ld * %ld\n", (long)n, (long)s);
      return NULL;
    }
  return p;
}

#ifndef DISABLE_DXF

static void
free_GEODATA_geomesh_pts (Dwg_Object_GEODATA *restrict geodata)
{
  if (!geodata)
    return;

  free (geodata->geomesh_pts);
  geodata->geomesh_pts = NULL;
  geodata->num_geomesh_pts = 0;
}

static void
free_GEODATA_geomesh_faces (Dwg_Object_GEODATA *restrict geodata)
{
  if (!geodata)
    return;

  free (geodata->geomesh_faces);
  geodata->geomesh_faces = NULL;
  geodata->num_geomesh_faces = 0;
}

static void
free_TABLEGEOMETRY_cells (Dwg_Object_TABLEGEOMETRY *restrict tablegeometry)
{
  BITCODE_BL i;

  if (!tablegeometry || !tablegeometry->cells)
    return;

  for (i = 0; i < tablegeometry->num_cells; i++)
    {
      free (tablegeometry->cells[i].geometry);
      tablegeometry->cells[i].geometry = NULL;
      tablegeometry->cells[i].num_geometry = 0;
    }
  free (tablegeometry->cells);
  tablegeometry->cells = NULL;
  tablegeometry->num_cells = 0;
}

/* With mips32 -O2 inline would fail. */
static void
dxf_skip_ws (Bit_Chain *dat)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (is_binary)
    return;
  if (dat->byte >= dat->size)
    return;
  // clang-format off
  for (; (!dat->chain[dat->byte] ||
          dat->chain[dat->byte] == ' ' ||
          dat->chain[dat->byte] == '\t' ||
          dat->chain[dat->byte] == '\r');
       )
    // clang-format on
    {
      dat->byte++;
      if (dat->byte >= dat->size)
        return;
    }
}

#  define SAFER_STRTOL(num, rettype, ret)                                     \
    if (dat->byte + 3 >= dat->size                                            \
        || !memchr (&dat->chain[dat->byte], '\n', dat->size - dat->byte))     \
      {                                                                       \
        LOG_ERROR ("Premature DXF end");                                      \
        dat->byte = dat->size;                                                \
        return (rettype)ret;                                                  \
      }                                                                       \
    errno = 0;                                                                \
    /* not strtol: a 160 group needs 64 bits also with a 32bit long */        \
    num = strtoll ((char *)&dat->chain[dat->byte], &endptr, 10);              \
    if (endptr)                                                               \
      {                                                                       \
        if (endptr == (char *)&dat->chain[dat->byte])                         \
          {                                                                   \
            LOG_ERROR ("Expected DXF integer value");                         \
            dat->byte = dat->size;                                            \
            return (rettype)ret;                                              \
          }                                                                   \
        dat->byte += (unsigned char *)endptr - &dat->chain[dat->byte];        \
      }                                                                       \
    while (dat->byte < dat->size                                             \
           && (dat->chain[dat->byte] == ' '                                  \
               || dat->chain[dat->byte] == '\t'))                            \
      dat->byte++;                                                           \
    if (errno == ERANGE)                                                      \
      return (rettype)num;                                                    \
    if (dat->byte + 1 >= dat->size)                                           \
    return (rettype)num

static BITCODE_RC
dxf_read_rc (Bit_Chain *dat)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (is_binary)
    {
      return bit_read_RC (dat);
    }
  else
    {
      char *endptr;
      long num;
      // avoid overflow over dat->size
      SAFER_STRTOL (num, BITCODE_RC, 0);
      if (dat->chain[dat->byte] == '\r')
        dat->byte++;
      if (dat->chain[dat->byte] == '\n')
        dat->byte++;
      else
        {
          LOG_ERROR ("%s: \\n missing after %ld (at %" PRIuSIZE ")",
                     __FUNCTION__, num, dat->byte);
          dat->byte = dat->size;
        }
      if (num > UINT8_MAX)
        {
          LOG_ERROR ("%s: RC overflow %ld (at %" PRIuSIZE ")", __FUNCTION__,
                     num, dat->byte);
          dat->byte = dat->size;
        }
      return (BITCODE_RC)num;
    }
}

static BITCODE_RS
dxf_read_rs (Bit_Chain *dat)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (is_binary)
    {
      return bit_read_RS (dat);
    }
  else
    {
      char *endptr;
      long num;
      SAFER_STRTOL (num, BITCODE_RS, 0);
      if (dat->chain[dat->byte] == '\r')
        dat->byte++;
      if (dat->chain[dat->byte] == '\n')
        dat->byte++;
      else
        {
          LOG_ERROR ("%s: \\n missing after %ld (at %" PRIuSIZE ")",
                     __FUNCTION__, num, dat->byte);
          dat->byte = dat->size;
        }
      if (num > UINT16_MAX)
        {
          LOG_ERROR ("%s: RS overflow %ld (at %" PRIuSIZE ")", __FUNCTION__,
                     num, dat->byte);
          dat->byte = dat->size;
        }
      return (BITCODE_RS)num;
    }
}

static BITCODE_RL
dxf_read_rl (Bit_Chain *dat)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (is_binary)
    {
      return bit_read_RL (dat);
    }
  else
    {
      char *endptr;
      long num;
      // avoid overflow over dat->size
      SAFER_STRTOL (num, BITCODE_RL, 0);
      if (dat->chain[dat->byte] == '\r')
        dat->byte++;
      if (dat->chain[dat->byte] == '\n')
        dat->byte++;
      else
        {
          LOG_ERROR ("%s: \\n missing after %ld (at %" PRIuSIZE ")",
                     __FUNCTION__, num, dat->byte);
          dat->byte = dat->size;
        }
      /*
      if (num > (long)0xffffffff)
        LOG_ERROR ("%s: RL overflow %ld (at %" PRIuSIZE ")", __FUNCTION__, num,
                   dat->byte);
      */
      return (BITCODE_RL)num;
    }
}

static BITCODE_RLL
dxf_read_rll (Bit_Chain *dat)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (is_binary)
    {
      return bit_read_RLL (dat);
    }
  else
    {
      char *endptr;
      BITCODE_RLL num;
      // avoid overflow over dat->size (need final "  0\nEOF")
      SAFER_STRTOL (num, BITCODE_RLL, 0UL);
      if (dat->chain[dat->byte] == '\r')
        dat->byte++;
      if (dat->chain[dat->byte] == '\n')
        dat->byte++;
      else
        {
          LOG_ERROR ("%s: \\n missing after %ld (at %" PRIuSIZE ")",
                     __FUNCTION__, (long)num, dat->byte);
          num = 0UL;
          dat->byte = dat->size;
        }
      return num;
    }
}

static BITCODE_RD
dxf_read_rd (Bit_Chain *dat)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (is_binary)
    {
      return bit_read_RD (dat);
    }
  else
    {
      char *str, *endptr;
      BITCODE_RD num;
      dxf_skip_ws (dat);
      str = (char *)&dat->chain[dat->byte];
      // avoid overflow over dat->size
      if (dat->byte + 6 >= dat->size
          || !memchr (str, '\n', dat->size - dat->byte - 6))
        {
          LOG_ERROR ("Premature DXF end");
          dat->byte = dat->size;
          return (double)NAN;
        }
      else
        num = strtod (str, &endptr);
      if (endptr)
        dat->byte += endptr - str;
      if (errno == ERANGE)
        return (double)NAN;
      return num;
    }
}

// Target (dynapi) expects UTF8 strings.
// Unicode strings are UTF-8 with quoted \\U+
// Convert old asian MIF \\M+nxxxx to this \\U+XXXX repr. also.
static void
dxf_read_string (Bit_Chain *dat, char **string)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (dat->byte >= dat->size)
    return;
  if (is_binary)
    {
#  if 1
      size_t size = strlen ((char *)&dat->chain[dat->byte]) + 1;
      if (!string)
        {
          strncpy (buf, (char *)&dat->chain[dat->byte], 4095);
          if (size > 4095)
            buf[4095] = '\0';
        }
      else
        {
          *string = !*string ? (char *)malloc (size)
                             : (char *)realloc (*string, size);
          if (!*string)
            {
              LOG_ERROR ("Out of memory");
              return;
            }
          strcpy (*string, (char *)&dat->chain[dat->byte]);
        }
      dat->byte += size;
#  else
      size_t size = sscanf ((char *)&dat->chain[dat->byte], "%s", (char *)buf);
      buf[4095] = '\0';
      if (size != EOF)
        // FIXME: TFv fixed size strings
        size = strlen (buf) + 1;
      dat->byte += size;
      if (!string)
        {
          if (size > 4096)
            return;
          return; // ignore, just advanced dat
        }
      *string
          = !*string ? (char *)malloc (size) : (char *)realloc (*string, size);
      if (!*string)
        {
          LOG_ERROR ("Out of memory");
          return;
        }
      strcpy (*string, buf);
#  endif
    }
  else
    {
      int i;
      // Do not skip leading whitespace here: dxf_read_rs already consumed the
      // group-code line incl. its newline, so we are positioned at the start
      // of the value line, and leading spaces in a string value are
      // significant (e.g. an MTEXT continuation chunk that begins with a
      // space).
      if (dat->byte >= dat->size
          || !memchr (&dat->chain[dat->byte], '\n', dat->size - dat->byte))
        return;
      for (i = 0;
           dat->byte < dat->size && dat->chain[dat->byte] != '\n' && i < 4096;
           dat->byte++)
        {
          char *s = (char *)&dat->chain[dat->byte];
          // Compare the 3 bytes directly: memBEGINc would strlen() the whole
          // remaining multi-MB buffer for EVERY character of EVERY string,
          // making DXF import quadratic in file size (a 19 MB DXF "hangs").
          if (dat->byte + 3 < dat->size && s[0] == '\\' && s[1] == 'M'
              && s[2] == '+' && s[3] >= '1' && s[3] <= '5')
            {
              const Dwg_Codepage mif_tbl[]
                  = { CP_UNDEFINED, CP_ANSI_932,  CP_ANSI_950,
                      CP_ANSI_949,  CP_ANSI_1361, CP_ANSI_936 };
              int n;
              Dwg_Codepage cp;
              sscanf (&s[3], "%d", &n);
              if (n >= 1 && n <= 5)
                {
                  uint16_t x = 0;
                  uint32_t uc;
                  cp = mif_tbl[n];
                  sscanf (&s[4], "%4hX", &x);
                  uc = dwg_codepage_uwc (cp, x);
                  snprintf (&buf[i], 4096 - i, "\\U+%04X", uc);
                  i += 7;
                  dat->byte += 7;
                }
            }
          // reverse cquote(): embedded LF/CR are written as ^J / ^M
          else if (s[0] == '^' && s[1] == 'J' && dat->byte + 1 < dat->size)
            {
              buf[i++] = '\n';
              dat->byte++;
            }
          else if (s[0] == '^' && s[1] == 'M' && dat->byte + 1 < dat->size)
            {
              buf[i++] = '\r';
              dat->byte++;
            }
          else
            buf[i++] = *s;
        }
      if (dat->byte >= dat->size || i >= 4096)
        {
          // callers with string == NULL read buf directly
          buf[i < 4096 ? i : 4095] = '\0';
          return;
        }
      if (i && buf[i - 1] == '\r')
        buf[i - 1] = '\0';
      else
        buf[i] = '\0';
      dat->byte++;

      // dxf_skip_ws (dat);
      if (!string)
        return; // ignore, just advanced dat
      if (!*string)
        *string = (char *)malloc (strlen (buf) + 1);
      else
        *string = (char *)realloc (*string, strlen (buf) + 1);
      if (!*string)
        {
          LOG_ERROR ("Out of memory");
          return;
        }
      strcpy (*string, buf);
    }
}

// read dat into string.
// Target value is an uppercase hex string.
// ASCII DXF stores this as HEX; DXFB stores length + raw bytes.
static void
dxf_read_binary (Bit_Chain *dat, char **string, BITCODE_BL *len)
{
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  unsigned char *dst;
  if (dat->byte >= dat->size)
    return;
  if (!is_binary)
    {
      // adds lines of 310 hex chars to *string
      const char *nl = (const char *)memchr (&dat->chain[dat->byte], '\n',
                                             dat->size - dat->byte);
      size_t slen = nl ? (size_t)(nl - (char *)&dat->chain[dat->byte])
                       : dat->size - dat->byte;
      size_t size;
      size_t read;
      if (slen && dat->chain[dat->byte + slen - 1] == '\r')
        slen--;
      size = slen / 2;
      if (dat->byte + slen > dat->size)
        {
          LOG_ERROR ("Premature DXF end in binary value");
          dat->byte = dat->size;
          return;
        }
      dst = string && *string ? (unsigned char *)realloc (*string, size + 1)
                              : (unsigned char *)malloc (size + 1);
      if (!dst)
        {
          LOG_ERROR ("Out of memory");
          dat->byte = dat->size;
          return;
        }

      LOG_TRACE ("binary[%" PRIuSIZE "]: ", size);
      if ((read = in_hex2bin (dst, (char *)&dat->chain[dat->byte], size))
          != size)
        LOG_ERROR ("in_hex2bin read only %" PRIuSIZE " of %" PRIuSIZE, read,
                   size);
      dat->byte += slen;
      if (nl)
        dat->byte++; // skip \n

      dst[read] = '\0';
      if (string)
        {
          *string = (char *)dst;
          *len += (BITCODE_BL)(read & 0xFFFFFFFF);
        }
      return;
    }
  else // binary
    {
      const BITCODE_RC size = bit_read_RC (dat); // line by line only
      if (dat->byte + size > dat->size)
        {
          LOG_ERROR ("Premature DXFB end in binary value");
          dat->byte = dat->size;
          return;
        }
      dst = string && *string ? (unsigned char *)realloc (*string, size + 1)
                              : (unsigned char *)malloc (size + 1);
      if (!dst)
        {
          LOG_ERROR ("Out of memory");
          dat->byte = dat->size;
          return;
        }
      memcpy (dst, &dat->chain[dat->byte], size);
      dat->byte += size;

      dst[size] = '\0';
      if (string)
        {
          *string = (char *)dst;
          *len += size;
        }
    }
}

/* The last pair read by dxf_read_pair, while it is not freed. The add_*
   readers return NULL on an error with the pair they hold, so the caller
   frees it with dxf_free_last_pair. */
static Dxf_Pair *dxf_last_pair = NULL;

static void
dxf_free_pair (Dxf_Pair *pair)
{
  if (!pair)
    return;
  if (pair == dxf_last_pair)
    dxf_last_pair = NULL;
  if (pair->type == DWG_VT_STRING || pair->type == DWG_VT_BINARY)
    {
      free (pair->value.s.ptr);
      pair->value.s.ptr = NULL;
    }
  else if (pair->code == 0 || pair->code == 2)
    {
      free (pair->value.s.ptr);
      pair->value.s.ptr = NULL;
    }
  free (pair);
  pair = NULL;
}

static void
dxf_free_last_pair (void)
{
  dxf_free_pair (dxf_last_pair);
}

/* Returns the pair of a reader, or frees the one a failed reader still holds
 */
static Dxf_Pair *
dxf_return_pair (Dxf_Pair *pair)
{
  if (!pair)
    dxf_free_last_pair ();
  return pair;
}

// The index of the POLYLINE_2D of the VERTEX being read, or 0.
static BITCODE_BL dxf_polyline_2d = 0;

static Dxf_Pair *ATTRIBUTE_MALLOC
dxf_read_pair_1 (Bit_Chain *dat)
{
  Dxf_Pair *pair = (Dxf_Pair *)xcalloc (1, sizeof (Dxf_Pair));
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  if (!pair)
    return NULL;
  /* Pre-R14 binary EOF uses a one-byte code followed by "EOF\0". */
  if (dat->size - dat->byte < (is_binary && dat->version < R_14 ? 5u : 6u))
    {
    err:
      LOG_ERROR ("Unexpected DXF end-of-file");
      free (pair);
      return NULL;
    }
  if (is_binary)
    LOG_HANDLE ("%4zx: ", dat->byte);
  else
    dat->lineno += 2;
  // pre-R14 binary DXF uses 1-byte group codes (0xFF prefix for codes >= 255)
  if (is_binary && dat->version < R_14)
    {
      BITCODE_RC c = bit_read_RC (dat);
      if (c == 0xff)
        pair->code = (short)bit_read_RS (dat);
      else
        pair->code = (short)c;
    }
  else
    pair->code = (short)dxf_read_rs (dat);
  if (dat->size - dat->byte < 4) // at least EOF\n
    goto err;
  pair->type = dwg_resbuf_value_type (pair->code);
  switch (pair->type)
    {
    case DWG_VT_STRING:
      dxf_read_string (dat, &pair->value.s.ptr);
      if (!pair->value.s.ptr && pair->code != 0)
        pair->value.s.ptr = (char *)calloc (1, 1);
      if (!pair->value.s.ptr)
        {
          LOG_ERROR ("Out of memory");
          dxf_free_pair (pair);
          return NULL;
        }
      LOG_TRACE ("  dxf (%d, \"%s\")\n", (int)pair->code, pair->value.s.ptr);
      // The text is kept unconverted here, see dxf_add_T.
      if (dat->from_version <= R_12 && pair->code == 2 && pair->value.s.ptr
          && pair->value.s.ptr[0] == '$')
        {
          // AutoCAD R12 DXFs name the layout blocks $MODEL_SPACE and
          // $PAPER_SPACE; every matcher downstream knows only the r13+
          // spellings, so such drawings imported with an unfiled model
          // space and every entity unreachable.
          if (!strcasecmp (pair->value.s.ptr + 1, "MODEL_SPACE"))
            {
              free (pair->value.s.ptr);
              pair->value.s.ptr = strdup ("*Model_Space");
            }
          else if (!strcasecmp (pair->value.s.ptr + 1, "PAPER_SPACE"))
            {
              free (pair->value.s.ptr);
              pair->value.s.ptr = strdup ("*Paper_Space");
            }
        }
      break;
    case DWG_VT_BOOL:
      pair->value.i = dxf_read_rc (dat);
      LOG_TRACE ("  dxf (%d, %d)\n", (int)pair->code, pair->value.i);
      break;
    case DWG_VT_INT8:
      // binary DXF uses int16 for codes 280-289, not int8
      if (is_binary)
        pair->value.i = dxf_read_rs (dat);
      else
        pair->value.i = dxf_read_rc (dat);
      LOG_TRACE ("  dxf (%d, %d)\n", (int)pair->code, pair->value.i);
      break;
    case DWG_VT_INT16:
      pair->value.i = dxf_read_rs (dat);
      LOG_TRACE ("  dxf (%d, %d)\n", (int)pair->code, pair->value.i);
      break;
    case DWG_VT_INT32:
      pair->value.l = dxf_read_rl (dat);
      LOG_TRACE ("  dxf (%d, %ld)\n", (int)pair->code, pair->value.l);
      break;
    case DWG_VT_INT64:
      pair->value.rll = dxf_read_rll (dat);
      LOG_TRACE ("  dxf (%d, " FORMAT_RLL ")\n", (int)pair->code,
                 pair->value.rll);
      break;
    case DWG_VT_REAL:
    case DWG_VT_POINT3D:
      dxf_skip_ws (dat);
      pair->value.d = dxf_read_rd (dat);
      LOG_TRACE ("  dxf (%d, %f)\n", pair->code, pair->value.d);
      break;
    case DWG_VT_BINARY:
      dxf_read_binary (dat, &pair->value.s.ptr, &pair->value.s.len);
      if (!pair->value.s.ptr)
        {
          pair->value.s.ptr = (char *)calloc (1, 1);
          pair->value.s.len = 0;
        }
      if (!pair->value.s.ptr)
        {
          LOG_ERROR ("Out of memory");
          dxf_free_pair (pair);
          return NULL;
        }
      // TODO trace as hex
      LOG_TRACE ("  dxf (%d, %s)\n", (int)pair->code, pair->value.s.ptr);
      break;
    case DWG_VT_HANDLE:
    case DWG_VT_OBJECTID:
      // BINARY: hex string without len
      dxf_read_string (dat, NULL);
      sscanf (buf, FORMAT_HV, &pair->value.h);
      LOG_TRACE ("  dxf (%d, " FORMAT_HV ")\n", (int)pair->code,
                 pair->value.h);
      break;
    case DWG_VT_INVALID:
    default:
      LOG_ERROR ("Invalid DXF group code: %d", pair->code);
      dxf_free_pair (pair);
      return NULL;
    }
  return pair;
}

static Dxf_Pair *
dxf_read_pair (Bit_Chain *dat)
{
  Dxf_Pair *pair = dxf_read_pair_1 (dat);
  dxf_last_pair = pair;
  return pair;
}

/* Sets a text field via one of the dwg_dynapi_*_set_value setters (given
   without its final value and is_utf8 args), tagged as the DXF encoding.  */
#  define DXF_SET_T(_dwg, str, setter, ...)                                  \
    do                                                                        \
      {                                                                       \
        const char *_s = (str);                                               \
        if (DXF_IS_UTF8 (_dwg))                                               \
          setter (__VA_ARGS__, &_s, 1);                                       \
        else                                                                  \
          {                                                                   \
            BITCODE_T _t = bit_TV_to_T (_s, (_dwg)->header.codepage);         \
            setter (__VA_ARGS__, &_t, 0);                                     \
            free (_t);                                                        \
          }                                                                   \
      }                                                                       \
    while (0)

/* A DXF text as UTF-8, as the name lookups need it.
   Returns s or a new string: free it with dxf_free_utf8 (u8, s).  */
static char *
dxf_to_utf8 (const Dwg_Data *restrict dwg, const char *restrict s)
{
  char *u8;
  // plain ASCII, without \U+XXXX
  if (!s || (!strchr (s, '\\') && !bit_TF_contains_high (s, strlen (s))))
    return (char *)s;
  u8 = bit_TV_to_utf8 (s, DXF_CODEPAGE (dwg));
  return u8 ? u8 : (char *)s;
}
#  define dxf_free_utf8(u8, s)                                               \
    do                                                                        \
      {                                                                       \
        if ((u8) != (s))                                                      \
          free (u8);                                                          \
      }                                                                       \
    while (0)

/* The raw strings (EED, xdata) are not self-describing, they are stored in
   the encoding of the target version: UTF-16 with r2007+, else in the
   codepage. Here for a r2007+ DXF (UTF-8) and a pre-r2007 target.
   Unrepresentable chars degrade to \U+XXXX as AutoCAD does.
   Returns s or a new string: free it with dxf_free_utf8 (tv, s).  */
static char *
dxf_to_TV (const Dwg_Data *restrict dwg, const char *restrict s)
{
  size_t len, size;
  char *tv;
  if (!s || dwg->header.from_version < R_2007 || dwg->header.version < R_11
      || dwg->header.version >= R_2007 || !dwg->header.codepage
      || dwg->header.codepage == CP_UTF16
      || !bit_TF_contains_high (s, strlen (s)))
    return (char *)s;
  len = strlen (s);
  size = len * 4 + 8;
  tv = (char *)malloc (size);
  if (!tv)
    return (char *)s;
  while (!bit_utf8_to_TV (tv, (const unsigned char *)s, size, len, 0,
                          dwg->header.codepage))
    {
      char *tmp;
      size *= 2;
      tmp = (char *)realloc (tv, size);
      if (!tmp)
        {
          free (tv);
          return (char *)s;
        }
      tv = tmp;
    }
  return tv;
}

/* Search the table for a name of the DXF */
static BITCODE_H
dxf_find_tablehandle_silent (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table)
{
  char *u8 = dxf_to_utf8 (dwg, name);
  BITCODE_H ref = dwg_find_tablehandle_silent (dwg, u8, table);
  dxf_free_utf8 (u8, name);
  return ref;
}

/* The table names found for the layer, linetype, style... of each entity.
   dwg_find_tablehandle reads the name of every table entry for each lookup,
   which made the import quadratic (GH #1701). Only exact matches are kept,
   which a later entry of the import cannot change. Cleared for each import
   in dxf_free_hdls. */
typedef struct
{
  const char *table;
  char *name;
  BITCODE_RLL absref;
  BITCODE_RS r11_idx;
} Dxf_Tblcache;
static Dxf_Tblcache *tblcache;
static uint32_t tblcache_size; // a power of 2, or 0
static uint32_t tblcache_num;

static void
tblcache_free (void)
{
  for (uint32_t i = 0; i < tblcache_size; i++)
    free (tblcache[i].name);
  free (tblcache);
  tblcache = NULL;
  tblcache_size = tblcache_num = 0;
}

static uint32_t
tblcache_hash (const char *restrict table, const char *restrict name)
{
  uint32_t h = 2166136261u; // FNV-1a
  for (; *table; table++)
    h = (h ^ (unsigned char)*table) * 16777619u;
  for (; *name; name++)
    h = (h ^ (unsigned char)*name) * 16777619u;
  return h;
}

static Dxf_Tblcache *
tblcache_find (const char *restrict table, const char *restrict name)
{
  uint32_t i;
  if (!tblcache_size)
    return NULL;
  for (i = tblcache_hash (table, name) & (tblcache_size - 1); tblcache[i].name;
       i = (i + 1) & (tblcache_size - 1))
    if (strEQ (tblcache[i].name, name) && strEQ (tblcache[i].table, table))
      return &tblcache[i];
  return NULL;
}

static void
tblcache_add (const char *restrict table, const char *restrict name,
              const BITCODE_RLL absref, const BITCODE_RS r11_idx)
{
  uint32_t i;
  if (2 * (tblcache_num + 1) > tblcache_size)
    {
      const uint32_t old_size = tblcache_size;
      Dxf_Tblcache *old = tblcache;
      const uint32_t size = old_size ? 2 * old_size : 256;
      Dxf_Tblcache *new_cache
          = (Dxf_Tblcache *)calloc (size, sizeof (Dxf_Tblcache));
      if (!new_cache)
        return;
      tblcache = new_cache;
      tblcache_size = size;
      for (uint32_t j = 0; j < old_size; j++)
        if (old[j].name)
          {
            for (i = tblcache_hash (old[j].table, old[j].name) & (size - 1);
                 tblcache[i].name; i = (i + 1) & (size - 1))
              ;
            tblcache[i] = old[j];
          }
      free (old);
    }
  for (i = tblcache_hash (table, name) & (tblcache_size - 1); tblcache[i].name;
       i = (i + 1) & (tblcache_size - 1))
    ;
  tblcache[i].name = strdup (name);
  if (!tblcache[i].name)
    return;
  tblcache[i].table = table;
  tblcache[i].absref = absref;
  tblcache[i].r11_idx = r11_idx;
  tblcache_num++;
}

/* dxf_find_tablehandle_silent with the cache, for the absolute ref and
   r11_idx of the found entry only. */
static int
dxf_find_tablehandle_cached (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table,
                             BITCODE_RLL *restrict absrefp,
                             BITCODE_RS *restrict r11_idxp)
{
  BITCODE_H ref;
  Dwg_Object *o;
  Dxf_Tblcache *c;
  if (!name)
    return 0;
  c = tblcache_find (table, name);
  if (c)
    {
      *absrefp = c->absref;
      *r11_idxp = c->r11_idx;
      return 1;
    }
  ref = dxf_find_tablehandle_silent (dwg, name, table);
  if (!ref)
    return 0;
  *absrefp = ref->absolute_ref;
  *r11_idxp = ref->r11_idx;
  // cache only the exact match, the one of the DXF name
  o = dwg_resolve_handle_silent (dwg, ref->absolute_ref);
  if (o && o->supertype == DWG_SUPERTYPE_OBJECT && o->tio.object
      && o->tio.object->tio.APPID)
    {
      char *hdlname = NULL;
      int isnew = 0;
      char *u8 = dxf_to_utf8 (dwg, name);
      if (dwg_dynapi_entity_utf8text (o->tio.object->tio.APPID, o->name,
                                      "name", &hdlname, &isnew, NULL)
          && hdlname && u8 && strEQ (hdlname, u8))
        tblcache_add (table, name, ref->absolute_ref, ref->r11_idx);
      if (isnew)
        free (hdlname);
      dxf_free_utf8 (u8, name);
    }
  return 1;
}

/* Compares a text field case-insensitive to an ASCII name */
static int
dxf_caseeq_T (const BITCODE_T restrict s, const char *restrict ascii)
{
  char *u8;
  int result;
  if (!s)
    return 0;
  if (!T_IS_TU (s))
    return !strcasecmp (s->str, ascii);
  u8 = bit_T_to_utf8 (s);
  result = u8 && !strcasecmp (u8, ascii);
  bit_free_T_utf8 (u8, s);
  return result;
}

#  define DXF_CHECK_EOF                                                       \
    if (dat->byte >= dat->size || (pair == NULL)                              \
        || (pair->code == 0 && !pair->value.s.ptr)                                \
        || (pair->code == 0 && strEQc (pair->value.s.ptr, "EOF")))                \
      {                                                                       \
        if (pair)                                                             \
          dxf_free_pair (pair);                                               \
        pair = NULL;                                                          \
        return 1;                                                             \
      }
#  define DXF_RETURN_EOF(what)                                                \
    if (dat->byte >= dat->size || (pair == NULL)                              \
        || (pair->code == 0 && !pair->value.s.ptr)                                \
        || (pair->code == 0 && strEQc (pair->value.s.ptr, "EOF")))                \
      {                                                                       \
        if (pair)                                                             \
          dxf_free_pair (pair);                                               \
        pair = NULL;                                                          \
        return what;                                                          \
      }
#  define DXF_BREAK_EOF                                                       \
    if (dat->byte >= dat->size || (pair == NULL)                              \
        || (pair->code == 0 && !pair->value.s.ptr)                                \
        || (pair->code == 0 && strEQc (pair->value.s.ptr, "EOF")))                \
    break

static Dxf_Pair *
dxf_skip_comment (Bit_Chain *dat, Dxf_Pair *pair)
{
  while (pair != NULL && pair->code == 999)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      DXF_RETURN_EOF (pair);
    }
  return pair;
}

/*--------------------------------------------------------------------------------
 * MACROS
 */

#  define ACTION indxf
// #define IS_ENCODER
// #define IS_DXF

/* Store all handle fieldnames and string values into this flexarray.
   We need strdup'd copies, the dxf input will be freed.
 */
array_hdls *
array_push (array_hdls *restrict hdls, const char *restrict field,
            const char *restrict name, const int code)
{
  uint32_t i = hdls->nitems;
  if (i >= hdls->size)
    {
      hdls->size += 16;
      hdls = (array_hdls *)realloc (
          hdls, 8 + (hdls->size * sizeof (struct array_hdl)));
      if (!hdls)
        {
          LOG_ERROR ("Out of memory");
          return NULL;
        }
      // memset (hdls, 0, 8 + (hdls->size * sizeof (struct array_hdl));
    }
  hdls->nitems = i + 1;
  hdls->items[i].field = strdup (field);
  hdls->items[i].name = strdup (name);
  hdls->items[i].code = code;
  return hdls;
}

array_hdls *
new_array_hdls (uint32_t size)
{
  array_hdls *hdls
      = (array_hdls *)xcalloc (1, 8 + size * sizeof (struct array_hdl));
  if (!hdls)
    return NULL;
  hdls->size = size;
  return hdls;
}

/* Frees the postponed names. NULL is fine, a repeated call too. */
void
free_array_hdls (array_hdls *hdls)
{
  if (!hdls)
    return;
  for (uint32_t i = 0; i < hdls->nitems; i++)
    {
      free (hdls->items[i].field);
      free (hdls->items[i].name);
    }
  free (hdls);
}

/* All the postponed names of an import, on every exit of it. */
static void
dxf_free_hdls (void)
{
  free_array_hdls (header_hdls);
  free_array_hdls (eed_hdls);
  free_array_hdls (obj_hdls);
  header_hdls = eed_hdls = obj_hdls = NULL;
  tblcache_free ();
}

/* Forgets the postponed names of a dropped object, the last one: its index
   is free again, for the next object or none. */
static void
dxf_drop_object_names (const BITCODE_RL objid)
{
  while (obj_hdls && obj_hdls->nitems
         && obj_hdls->items[obj_hdls->nitems - 1].code == (int)objid)
    {
      obj_hdls->nitems--;
      free (obj_hdls->items[obj_hdls->nitems].field);
      free (obj_hdls->items[obj_hdls->nitems].name);
    }
}

#  define DXF_CHECK_ENDSEC                                                    \
    if (pair != NULL                                                          \
        && (dat->byte >= dat->size || (pair->code == 0 && !pair->value.s.ptr)     \
            || (pair->code == 0 && strEQc (pair->value.s.ptr, "ENDSEC"))))        \
    return 0
#  define DXF_BREAK_ENDSEC                                                    \
    if (pair != NULL                                                          \
        && (dat->byte >= dat->size || (pair->code == 0 && !pair->value.s.ptr)     \
            || (pair->code == 0 && strEQc (pair->value.s.ptr, "ENDSEC"))))        \
    break
#  define DXF_RETURN_ENDSEC(what)                                             \
    if (pair != NULL                                                          \
        && (dat->byte >= dat->size || (pair->code == 0 && !pair->value.s.ptr)     \
            || (pair->code == 0 && strEQc (pair->value.s.ptr, "ENDSEC"))))        \
      {                                                                       \
        dxf_free_pair (pair);                                                 \
        return what;                                                          \
      }

static Dxf_Pair *
dxf_expect_code (Bit_Chain *restrict dat, Dxf_Pair *restrict pair, int code)
{
  while (pair != NULL && pair->code != code)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      pair = dxf_skip_comment (dat, pair);
      DXF_RETURN_EOF (pair);
      if (pair && pair->code != code)
        {
          LOG_ERROR ("Expecting DXF code %d, got %d (at %" PRIuSIZE ")", code,
                     pair->code, dat->byte);
        }
    }
  return pair;
}

static int
matches_type (Dxf_Pair *restrict pair, const Dwg_DYNAPI_field *restrict f)
{
  switch (pair->type)
    {
    case DWG_VT_STRING:
      if (f->is_string)
        return 1;
      if (f->type[0] == 'H')
        return 1; // handles can be just names
      break;
    case DWG_VT_INT64:
      // BLL or RLL
      if (f->size == 8 && f->type[1] == 'L' && f->type[2] == 'L')
        return 1;
      // fall through
    case DWG_VT_INT32:
      // BL or RL
      if (f->size == 4 && f->type[1] == 'L')
        return 1;
      // fall through
    case DWG_VT_INT16:
      // BS or RS or CMC
      if (f->size == 2 && f->type[1] == 'S')
        return 1;
      if (strEQc (f->type, "CMC"))
        return 1;
      if (strEQc (f->type, "BSd"))
        return 1;
      // fall through
    case DWG_VT_INT8:
      if (strEQc (f->type, "RC"))
        return 1;
      // fall through
    case DWG_VT_BOOL:
      if (strEQc (f->type, "B"))
        return 1;
      break;
    case DWG_VT_REAL:
      // BD or RD
      if (f->size == 8 && f->type[1] == 'D')
        return 1;
      if (strEQc (f->type, "TIMEBLL"))
        return 1;
      break;
    case DWG_VT_POINT3D:
      // 3BD or 3RD or 3DPOINT or BE
      if (f->size == 24 && (f->type[0] == '3' || strEQc (f->type, "BE")))
        return 1;
      // accept 2BD or 2RD or 2DPOINT also
      if (f->size == 16 && f->type[0] == '2')
        return 1;
      break;
    case DWG_VT_BINARY:
      if (f->is_string)
        return 1;
      break;
    case DWG_VT_HANDLE:
    case DWG_VT_OBJECTID:
      if (f->type[0] == 'H')
        return 1;
      break;
    case DWG_VT_INVALID:
    default:
      LOG_ERROR ("Invalid DXF group code: %d", pair->code);
    }
  return 0;
}

/* Also used by in_json */
const Dwg_DYNAPI_field *
find_numfield (const Dwg_DYNAPI_field *restrict fields,
               const char *restrict key)
{
  const Dwg_DYNAPI_field *f;
  char s[80];
  strcpy (s, "num_");
  strcat (s, key);
  // see gen-dynapi.pl:1102
  if (strEQc (key, "attribs"))
    strcpy (s, "num_owned");
  else if (strEQc (key, "attribs"))
    strcpy (s, "num_owned");
  else if (strEQc (key, "items"))
    strcpy (s, "numitems");
  else if (strEQc (key, "texts"))
    strcpy (s, "numitems");
  else if (strEQc (key, "itemhandles"))
    strcpy (s, "numitems");
  else if (strEQc (key, "shorts"))
    strcpy (s, "num_hdls");
  else if (strEQc (key, "exprs"))
    strcpy (s, "numelems");
  else if (strEQc (key, "lut"))
    strcpy (s, "numcols");
  else if (strEQc (key, "entities"))
    strcpy (s, "num_owned");
  else if (strEQc (key, "sort_ents"))
    strcpy (s, "num_ents");
  else if (strEQc (key, "attr_def_id"))
    strcpy (s, "num_attr_defs");
  else if (strEQc (key, "layer_entries"))
    strcpy (s, "num_entries");
  else if (strEQc (key, "readdeps"))
    strcpy (s, "num_deps");
  else if (strEQc (key, "writedeps"))
    strcpy (s, "num_deps");
  else if (strEQc (key, "encr_sat_data"))
    strcpy (s, "num_blocks");
  else if (strEQc (key, "styles")) // conflicts? only for LTYPE
    strcpy (s, "num_dashes");
  else if (strEQc (key, "cellstyle.borders"))
    strcpy (s, "cellstyle.num_borders");
  else if (strEQc (key, "segs") || strEQc (key, "polyline_paths"))
    strcpy (s, "num_segs_or_paths");
  else if (strEQc (key, "txt.col_sizes"))
    strcpy (s, "txt.num_col_sizes");
  else if (strEQc (key, "row_heights"))
    strcpy (s, "num_rows");
  else if (strEQc (key, "col_widths"))
    strcpy (s, "num_cols");
search:
  for (f = &fields[0]; f->name; f++)
    {
      if (strEQ (s, f->name))
        return f;
      // but not HATCH
      else if (strEQc (key, "dashes") && strEQc (f->type, "Dwg_LTYPE_dash*"))
        {
          strcpy (s, "numdashes");
          goto search;
        }
    }
  // or num_owner
  if (strEQc (key, "vertex"))
    {
      strcpy (s, "num_owned");
      goto search;
    }
  // there are two of them
  if (strEQc (key, "paths") && strNE (s, "num_segs_or_paths"))
    {
      strcpy (s, "num_segs_or_paths");
      goto search;
    }
  return NULL;
}

/* convert to flag */
BITCODE_RC
dxf_find_lweight (const int16_t lw)
{
  // See acdb.h: 100th of a mm, enum of
  const int lweights[] = { 0,
                           5,
                           9,
                           13,
                           15,
                           18,
                           20,
                           25,
                           30,
                           35,
                           40,
                           50,
                           53,
                           60,
                           70,
                           80,
                           90,
                           100,
                           106,
                           120,
                           140,
                           158,
                           200,
                           211,
                           /*illegal/reserved:*/ 0,
                           0,
                           0,
                           0,
                           0,
                           /*29:*/ -1, // BYLAYER
                           -2,         // BYBLOCK
                           -3 };       // BYLWDEFAULT
  for (int i = 0; i < 32; i++)
    {
      if (lweights[i] == lw)
        return i;
    }
  return 0;
}

// Set a CMC color from a DXF color index, computing proper method and rgb
// for use with CMTC fields (stored in R_2004 CMC format even in pre-R_2004
// files).
static void
dxf_set_CMC_index (BITCODE_CMC *restrict color, const int index)
{
  color->index = index;
  if (index == 0)
    {
      color->method = 0xc1;
      color->rgb = 0xc1000000;
    } // ByBlock
  else if (index == 256)
    {
      color->method = 0xc0;
      color->rgb = 0xc0000000;
    } // ByLayer. 0xc2 is a true color, here with the rgb 0.
  else if (index == 257)
    {
      color->method = 0xc8;
      color->rgb = 0xc8000000;
    } // None
  else
    {
      color->method = 0xc3;
      color->rgb = 0xc3000000 | (index & 0xff);
    }
}

// A DXF color value is either an index (<= 257) or a full CMC rgb with the
// method in the high byte (e.g. 0xc0000000 ByLayer), written as signed int.
static void
dxf_set_CMC_value (BITCODE_CMC *restrict color, const BITCODE_BL value)
{
  if (value > 257)
    {
      color->index = 256;
      color->rgb = value;
      color->method = (BITCODE_RC)(value >> 24);
    }
  else
    dxf_set_CMC_index (color, (int)value);
}

// DXF 420: a 24bit true color with an empty method byte, which is the method
// 0xc2. 0 is an invalid method the encoder discards, losing the color.
// A value which has its method (e.g. 0xc3000007, from DXF 90-99 or JSON)
// keeps it.
static void
dxf_set_CMC_rgb (BITCODE_CMC *restrict color, const BITCODE_BL value)
{
  color->rgb = value;
  color->method = (BITCODE_RC)(value >> 24);
  if (!color->method)
    {
      color->method = 0xc2;
      color->rgb |= 0xc2000000;
    }
}

// DXF 440, the transparency: the method in the high byte (1 ByBlock, 2 an
// alpha value), and the alpha value in the low byte.
static void
dxf_set_CMC_alpha (BITCODE_CMC *restrict color, const BITCODE_BL value)
{
  color->alpha_raw = value;
  color->alpha_type = (BITCODE_BB)(value >> 24);
  color->alpha = (BITCODE_RC)(value & 0xff);
}

// DXF 430: "book$name", or just the name. The DWG has the book_name and the
// name apart (flags 2 and 1), only DXF joins them with a $.
static void
dxf_set_CMC_name (const Dwg_Data *restrict dwg, BITCODE_CMC *restrict color,
                  char *restrict str)
{
  char *sep = str ? strchr (str, '$') : NULL;
  free (color->name); // a repeated 430
  free (color->book_name);
  color->name = color->book_name = NULL;
  color->flag &= ~3;
  if (!str)
    return;
  if (sep)
    {
      *sep = '\0';
      color->book_name = dxf_add_T (dwg, str);
      color->name = dxf_add_T (dwg, sep + 1);
      *sep = '$';
      color->flag |= 3;
    }
  else
    {
      color->name = dxf_add_T (dwg, str);
      color->flag |= 1;
    }
}

// The optional rgb, name and alpha (420, 430, 440) after the index of a CMC
// field, e.g. DXF 62 or 63. Backs up at a pair which is not for this color.
static int
dxf_read_CMC (const Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
              BITCODE_CMC *restrict color, const char *fieldname,
              const int dxf)
{
  int error = 1;
  int first = 1;
  size_t pos = bit_position (dat);
  Dxf_Pair *pair = dxf_read_pair (dat);
  if (!color || pair == NULL)
    {
      LOG_ERROR ("empty CMC field %s", fieldname);
      return 1;
    }
  while (pair)
    {
      if (first && (pair->code < 90 || pair->code > 99) && dxf == pair->code)
        {
          dxf_set_CMC_value (color, (BITCODE_BL)pair->value.l);
          LOG_TRACE ("%s.index = %d [%s %d]\n", fieldname, color->index, "CMC",
                     pair->code);
        }
      else if (pair->code == (dxf + 420 - 62)) // truecolor
        {
          dxf_set_CMC_rgb (color, pair->value.u);
          LOG_TRACE ("%s.rgb = 0x%08x [%s %d]\n", fieldname, color->rgb, "CMC",
                     pair->code);
        }
      else if (pair->code == (dxf + 430 - 62)) // name
        {
          dxf_set_CMC_name (dwg, color, pair->value.s.ptr);
          LOG_TRACE ("%s.name = %s [%s %d]\n", fieldname, pair->value.s.ptr,
                     "CMC", pair->code);
        }
      else if (pair->code == (dxf + 440 - 62)) // alpha
        {
          LOG_WARN ("%s.alpha %ld ignored [%s %d]", fieldname, pair->value.l,
                    "CMC", pair->code);
        }
      else
        break;
      error = 0;
      first = 0;
      dxf_free_pair (pair);
      pos = bit_position (dat);
      pair = dxf_read_pair (dat);
    }
  dxf_free_pair (pair);
  if (error)
    LOG_TRACE ("no optional CMC, backup\n");
  bit_set_position (dat, pos);
  return error;
}

static void dxf_set_DWGCODEPAGE (Bit_Chain *dat, Dwg_Data *dwg);

/* A julian date as days and milliseconds. A number which is no date has
   none: it does not fit. */
static void
dxf_set_TIMEBLL (BITCODE_TIMEBLL *restrict date, const double value)
{
  date->value = value;
  date->days = 0;
  date->ms = 0;
  if (value >= 0.0 && value < 4294967296.0)
    {
      date->days = (BITCODE_BL)trunc (value);
      date->ms = (BITCODE_BL)(86400000.0 * (value - date->days));
    }
}

static int
dxf_header_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *_obj = &dwg->header_vars;
  Dwg_Object *obj = NULL;
  const int is_binary = dat->opts & DWG_OPTS_DXFB;
  // const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  int i = 0;
  Dxf_Pair *pair;

  // defaults, not often found in a DXF
  _obj->ISOLINES = 4;
  _obj->TEXTQLTY = 50;
  _obj->FACETRES = 0.5;

  // here SECTION (HEADER) was already consumed
  // read the first group 9, $field pair
  pair = dxf_read_pair (dat);
  while (pair != NULL && pair->code == 9 && pair->value.s.ptr)
    {
      char field[80];
      strncpy (field, pair->value.s.ptr, 79);
      field[79] = '\0';
      i = 0;

      // now read the code, value pair. for points it may be multiple (index i)
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      if (!pair)
        {
          pair = dxf_read_pair (dat);
          if (!pair)
            return 1;
        }
      DXF_BREAK_ENDSEC;
    next_hdrvalue:
      if (pair->code == 1 && strEQc (field, "$ACADVER")
          && pair->value.s.ptr != NULL)
        {
          int vi; // C++ quirks
          const char *version = pair->value.s.ptr;
          dat->from_version = dwg->header.from_version
              = dwg_version_hdr_type (version);
          LOG_TRACE ("HEADER.from_version = %s,\tdat->from_version = %s\n",
                     dwg_version_codes (dwg->header.from_version),
                     dwg_version_codes (dat->from_version));
          if (dat->from_version == R_INVALID)
            {
              LOG_ERROR ("Invalid HEADER: 9 %s, 1 %s", field, version);
              dxf_free_pair (pair);
              return DWG_ERR_INVALIDDWG;
            }
          // currently we can only encode DWGs to r13-r2000, but DXF's to
          // almost everything.
          if (dwg->header.from_version >= R_13b1
              && dwg->header.from_version <= R_2000)
            dwg->header.version = dat->version = dwg->header.from_version;
          LOG_TRACE ("HEADER.version = %s,\tdat->version = %s\n",
                     dwg_version_codes (dwg->header.version),
                     dwg_version_codes (dat->version));
        }
      else if (field[0] == '$')
        {
          const Dwg_DYNAPI_field *f = dwg_dynapi_header_field (&field[1]);
          if (!f)
            {
              if (pair->code == 40 && strEQc (field, "$3DDWFPREC"))
                {
                  LOG_TRACE ("HEADER.%s [%s %d]\n", &field[1], "BD",
                             pair->code);
                  dwg->header_vars._3DDWFPREC = pair->value.d;
                }

#  define SUMMARY_T(name)                                                     \
    (pair->code == 1 && strEQc (field, "$" #name) && pair->value.s.ptr != NULL)   \
    {                                                                         \
      LOG_TRACE ("SUMMARY.%s = %s [T16 1]\n", &field[1], pair->value.s.ptr);      \
      free (dwg->summaryinfo.name); /* a repeated 9 */                        \
      dwg->summaryinfo.name = dxf_add_T (dwg, pair->value.s.ptr);                 \
    }

              // clang-format off
              else if SUMMARY_T (TITLE)
              else if SUMMARY_T (AUTHOR)
              else if SUMMARY_T (SUBJECT)
              else if SUMMARY_T (KEYWORDS)
              else if SUMMARY_T (COMMENTS)
              else if SUMMARY_T (LASTSAVEDBY)
              else if (pair->code == 1
                       && strEQc (field, "$CUSTOMPROPERTYTAG")
                       && pair->value.s.ptr != NULL)
                // clang-format on
                {
                  BITCODE_BL j = dwg->summaryinfo.num_props;
                  dwg->summaryinfo.num_props++;
                  dwg->summaryinfo.props
                      = (Dwg_SummaryInfo_Property *)realloc (
                          dwg->summaryinfo.props,
                          (j + 1) * sizeof (Dwg_SummaryInfo_Property));
                  memset (dwg->summaryinfo.props + j, 0,
                          sizeof (Dwg_SummaryInfo_Property));
                  LOG_TRACE ("SUMMARY.props[%u].tag = %s [TU16 1]\n", j,
                             pair->value.s.ptr);
                  dwg->summaryinfo.props[j].tag
                      = dxf_add_T (dwg, pair->value.s.ptr);
                }
              else if (pair->code == 1 && strEQc (field, "$CUSTOMPROPERTY")
                       && pair->value.s.ptr != NULL && dwg->summaryinfo.props
                       && dwg->summaryinfo.num_props > 0)
                {
                  BITCODE_BL j = dwg->summaryinfo.num_props - 1;
                  LOG_TRACE ("SUMMARY.props[%u].value = %s [TU16 1]\n", j,
                             pair->value.s.ptr);
                  free (dwg->summaryinfo.props[j].value); // a repeated 1
                  dwg->summaryinfo.props[j].value
                      = dxf_add_T (dwg, pair->value.s.ptr);
                }
              else
                LOG_ERROR ("skipping HEADER: 9 %s, unknown field with code %d",
                           field, pair->code);
            }
          else if (!matches_type (pair, f) && strNE (field, "$XCLIPFRAME")
                   && strNE (field, "$OSMODE") && strNE (field, "$TIMEZONE"))
            {
              // XCLIPFRAME is 280 RC or 290 B in dynapi.
              // TIMEZONE is BLd (signed)
              LOG_ERROR (
                  "skipping HEADER: 9 %s, wrong type code %d <=> field %s",
                  field, pair->code, f->type);
            }
          else if (pair->type == DWG_VT_POINT3D)
            {
              BITCODE_3BD pt = { 0.0, 0.0, 0.0 };
              if (i)
                dwg_dynapi_header_value (dwg, &field[1], &pt, NULL);
              if (i == 0)
                pt.x = pair->value.d;
              else if (i == 1)
                pt.y = pair->value.d;
              else if (i == 2)
                pt.z = pair->value.d;
              if (i > 2)
                {
                  LOG_ERROR ("skipping HEADER: 9 %s, too many point elements",
                             field);
                }
              else
                {
                  // yes, set it 2-3 times
                  LOG_TRACE ("HEADER.%s [%s %d][%d] = %f\n", &field[1],
                             f->type, pair->code, i, pair->value.d);
                  dwg_dynapi_header_set_value (dwg, &field[1], &pt, 1);
                  i++;
                }
            }
          else if (pair->type == DWG_VT_STRING && strEQc (f->type, "H"))
            {
              char *key, *str;
              if (pair->value.s.ptr && strlen (pair->value.s.ptr))
                {
                  LOG_TRACE ("HEADER.%s %s [%s %d] later\n", &field[1],
                             pair->value.s.ptr, f->type, (int)pair->code);
                  // name (which table?) => handle
                  // needs to be postponed, because we don't have the tables
                  // yet.
                  header_hdls = array_push (header_hdls, &field[1],
                                            pair->value.s.ptr, pair->code);
                }
              else
                {
                  BITCODE_H hdl = dwg_add_handleref (dwg, 5, 0, NULL);
                  LOG_TRACE ("HEADER.%s NULL 5 [H %d]\n", &field[1],
                             pair->code);
                  dwg_dynapi_header_set_value (dwg, &field[1], &hdl, 1);
                }
            }
          else if (strEQc (f->type, "H"))
            {
              BITCODE_H hdl;
              hdl = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
              LOG_TRACE ("HEADER.%s " FORMAT_HV " [H %d]\n", &field[1],
                         pair->value.h, pair->code);
              dwg_dynapi_header_set_value (dwg, &field[1], &hdl, 1);
            }
          else if (strEQc (f->type, "CMC"))
            {
              BITCODE_CMC color = { 0 };
              if (pair->code <= 70 || pair->code > 99)
                {
                  LOG_TRACE ("HEADER.%s.index %d [CMC %d]\n", &field[1],
                             pair->value.i, pair->code);
                  dxf_set_CMC_index (&color, pair->value.i);
                  dwg_dynapi_header_set_value (dwg, &field[1], &color, 0);
                }
            }
          else if (pair->type == DWG_VT_REAL && strEQc (f->type, "TIMEBLL"))
            {
              static BITCODE_TIMEBLL date = { 0, 0, 0 };
              dxf_set_TIMEBLL (&date, pair->value.d);
              LOG_TRACE ("HEADER.%s %.09f (" FORMAT_BL ", " FORMAT_BL
                         ") [TIMEBLL %d]\n",
                         &field[1], date.value, date.days, date.ms,
                         pair->code);
              dwg_dynapi_header_set_value (dwg, &field[1], &date, 0);
            }
          else if (pair->type == DWG_VT_STRING)
            {
              LOG_TRACE ("HEADER.%s [%s %d]\n", &field[1], f->type,
                         pair->code);
              DXF_SET_T (dwg, pair->value.s.ptr, dwg_dynapi_header_set_value,
                         dwg, &field[1]);
              // the encoding of all the following texts
              if (strEQc (field, "$DWGCODEPAGE"))
                dxf_set_DWGCODEPAGE (dat, dwg);
            }
          else if (pair->type == DWG_VT_INT16 && strEQc (field, "$TIMEZONE"))
            {
              // the signed BLd, the 16bit group value is unsigned
              BITCODE_BLd tz = (BITCODE_BLd)(int16_t)pair->value.i;
              LOG_TRACE ("HEADER.%s " FORMAT_BLd " [BLd %d]\n", &field[1], tz,
                         pair->code);
              dwg_dynapi_header_set_value (dwg, &field[1], &tz, 1);
            }
          else if (pair->type == DWG_VT_REAL && pair->code >= 50
                   && pair->code <= 54)
            {
              /* DXF angles are in degrees, the DWG fields in radians. */
              const double ang = deg2rad (pair->value.d);
              LOG_TRACE ("HEADER.%s = %f [%s %d]\n", &field[1], ang, f->type,
                         pair->code);
              dwg_dynapi_header_set_value (dwg, &field[1], &ang, 0);
            }
          else
            {
              LOG_TRACE ("HEADER.%s [%s %d]\n", &field[1], f->type,
                         pair->code);
              dwg_dynapi_header_set_value (
                  dwg, &field[1], dxf_val (pair, f->is_malloc ? 0 : f->size),
                  1);
            }
        }
      else
        {
          LOG_ERROR ("skipping HEADER: 9 %s, missing the $", field);
        }

      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      if (!pair)
        {
          pair = dxf_read_pair (dat);
          if (!pair)
            return 1;
        }
      DXF_BREAK_ENDSEC;
      if (pair->code != 9 /* && pair->code != 0 */)
        goto next_hdrvalue; // for mult. 10,20,30 values
    }
  if (pair)
    dxf_free_pair (pair);

  // Variables where 0 is invalid. Other DXF writers omit them (FreeCAD omits
  // $TEXTSIZE and $DIMTXT), and 0 gives texts with height 0.
  if (_obj->TEXTSIZE == 0.0)
    _obj->TEXTSIZE = 0.2;
  if (_obj->DIMTXT == 0.0)
    _obj->DIMTXT = 0.18;
  if (_obj->LTSCALE == 0.0)
    _obj->LTSCALE = 1.0;
  if (_obj->CELTSCALE == 0.0)
    _obj->CELTSCALE = 1.0;
  if (_obj->DIMLFAC == 0.0)
    _obj->DIMLFAC = 1.0;
  if (_obj->DIMTFAC == 0.0)
    _obj->DIMTFAC = 1.0;
  if (_obj->DIMALTF == 0.0)
    _obj->DIMALTF = 25.4;
  // not in the DXF. AutoCAD writes 100 in every r2010+ DWG
  if (_obj->DIMMZF == 0.0)
    _obj->DIMMZF = 100.0;
  if (_obj->DIMALTMZF == 0.0)
    _obj->DIMALTMZF = 100.0;

  VERSIONS (R_13, R_14)
  {
    _obj->unit1_ratio = 412148564080.0; // m to ??
    _obj->unit2_ratio = 6.162483e-14;
    _obj->unit3_ratio = 1.62263e+13;
    _obj->unit4_ratio = 2.63294e+26;
    _obj->unit1_name = dwg_add_u8_input (dwg, "meter");
    _obj->unit2_name = dwg_add_u8_input (dwg, "inch");
    _obj->unit3_name = dwg_add_u8_input (dwg, "inch");
    _obj->unit4_name = dwg_add_u8_input (dwg, "sq inch");
  }
  SINCE (R_2000b)
  {
    BITCODE_BSd celweight = dxf_revcvt_lweight (_obj->CELWEIGHT);
    // clang-format off
    _obj->FLAGS = (celweight & 0x1f)       |
          (_obj->ENDCAPS     ? 0x60   : 0) |
          (_obj->JOINSTYLE   ? 0x180  : 0) |
          (_obj->LWDISPLAY   ? 0 : 0x200)  |
          (_obj->XEDIT       ? 0 : 0x400)  |
          (_obj->EXTNAMES    ? 0x800  : 0) |
          (_obj->PSTYLEMODE  ? 0x2000 : 0) |
          (_obj->OLESTARTUP  ? 0x4000 : 0);
    // clang-format on
    LOG_TRACE ("HEADER.%s => 0x%x\n", "FLAGS", (unsigned)_obj->FLAGS);
    dwg->Template.MEASUREMENT = _obj->MEASUREMENT;
    LOG_TRACE ("TEMPLATE.MEASUREMENT = HEADER.MEASUREMENT %d\n",
               (int)_obj->MEASUREMENT);
  }

  return 0;
}

/* The handles of the objects in the DXF, from a quick scan before it is
   read.  The importer adds some objects by itself: the *Model_Space
   BLOCK_HEADER, the BLOCK_CONTROL of a r12 DXF, the controls of tables
   without a handle, ...  These must not get the handle of a DXF object, also
   not of one which is read later.  GH #1641 */
static struct _dxf_handles
{
  BITCODE_RLL mspace; // of the BLOCK_RECORD *Model_Space, or 0
  BITCODE_RLL max;    // the highest one
  uint64_t low;       // bitset of the ones below 64
} dxf_hdls;

/* The group at p of an ASCII or binary DXF: its code, and its value if it is
   a string or handle, unconverted.  Returns the position of the next group,
   or NULL at the end. */
static const unsigned char *
dxf_scan_pair (const Bit_Chain *restrict dat, const unsigned char *p,
               int *restrict codep, const char **restrict valuep,
               size_t *restrict lenp)
{
  const unsigned char *const chain_end = dat->chain + dat->size;
  const unsigned char *eol;
  size_t size;
  int code = 0;

  *lenp = 0;
  *valuep = (const char *)p;
  if (!(dat->opts & DWG_OPTS_DXFB))
    {
      // the group code line, after blank lines as with strtol
      while (p < chain_end
             && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n'))
        p++;
      if (p >= chain_end)
        return NULL;
      if (*p < '0' || *p > '9')
        code = -1;
      while (p < chain_end && *p >= '0' && *p <= '9' && code < 10000)
        code = (code * 10) + (*p++ - '0');
      eol = (const unsigned char *)memchr (p, '\n', chain_end - p);
      if (!eol)
        return NULL;
      p = eol + 1;
      // the value line
      eol = (const unsigned char *)memchr (p, '\n', chain_end - p);
      size = eol ? (size_t)(eol - p) : (size_t)(chain_end - p);
      *codep = code;
      *valuep = (const char *)p;
      *lenp = size && p[size - 1] == '\r' ? size - 1 : size;
      return eol ? eol + 1 : chain_end;
    }
  // binary, as in dxf_read_pair_1. Before r14 with 1-byte group codes
  if (p >= chain_end)
    return NULL;
  if (dat->version < R_14 && *p != 0xff)
    code = *p++;
  else
    {
      if (dat->version < R_14)
        p++; // the 0xff
      if (chain_end - p < 2)
        return NULL;
      code = (short)(p[0] | (p[1] << 8));
      p += 2;
    }
  *codep = code;
  switch (dwg_resbuf_value_type ((short)code))
    {
    case DWG_VT_STRING:
    case DWG_VT_HANDLE:
    case DWG_VT_OBJECTID:
      eol = (const unsigned char *)memchr (p, '\0', chain_end - p);
      if (!eol)
        return NULL;
      *valuep = (const char *)p;
      *lenp = (size_t)(eol - p);
      return eol + 1;
    case DWG_VT_BOOL:
      size = 1;
      break;
    case DWG_VT_INT8:
    case DWG_VT_INT16:
      size = 2;
      break;
    case DWG_VT_INT32:
      size = 4;
      break;
    case DWG_VT_INT64:
    case DWG_VT_REAL:
    case DWG_VT_POINT3D:
      size = 8;
      break;
    case DWG_VT_BINARY:
      if (p >= chain_end)
        return NULL;
      size = 1 + (size_t)*p;
      break;
    case DWG_VT_INVALID:
    default:
      return NULL;
    }
  if ((size_t)(chain_end - p) < size)
    return NULL;
  return p + size;
}

/* Sets dxf_hdls: which handles the objects of the DXF have, and with it the
   one of the BLOCK_RECORD *Model_Space.  The generated *Model_Space starts
   with this handle, and not with 0x1F which another table record, such as
   the LAYER table, may have in the DXF.  A BLOCK_RECORD with 1F is taken as
   the *Model_Space when none has this name: it may be named *U, with the
   name in its xdata. */
static void
dxf_scan_handles (const Bit_Chain *restrict dat)
{
  const unsigned char *p;
  const char *value;
  size_t len;
  int code;
  BITCODE_RLL rec_hdl = 0;
  int is_block_record = 0;
  int is_dimstyle = 0;
  int is_ms = 0;
  int is_var = 0;
  int is_1f_block_record = 0;

  memset (&dxf_hdls, 0, sizeof (dxf_hdls));
  if (!dat->chain || dat->size < 32 || dat->byte >= dat->size)
    return;
  if (!(dat->opts & DWG_OPTS_DXFB)
      && !memcmp (dat->chain, "AutoCAD Binary DXF", 18))
    return;
  p = &dat->chain[dat->byte];
  while ((p = dxf_scan_pair (dat, p, &code, &value, &len)))
    {
      if (code == 0)
        {
          if (is_block_record && is_ms && rec_hdl && !dxf_hdls.mspace)
            dxf_hdls.mspace = rec_hdl;
          // a new record
          is_block_record = len == 12 && !memcmp (value, "BLOCK_RECORD", 12);
          is_dimstyle = len == 8 && !memcmp (value, "DIMSTYLE", 8);
          is_ms = 0;
          is_var = 0;
          rec_hdl = 0;
        }
      else if (code == 9) // a HEADER variable: 5 is the $HANDSEED
        is_var = 1;
      else if (code == (is_dimstyle ? 105 : 5) && !is_var)
        {
          BITCODE_RLL hdl = 0;
          size_t i = 0;
          int too_wide = 0;
          // as hex, as read with sscanf
          while (i < len && (value[i] == ' ' || value[i] == '\t'))
            i++;
          for (; i < len; i++)
            {
              const char c = value[i];
              unsigned digit;
              if (c >= '0' && c <= '9')
                digit = (unsigned)(c - '0');
              else if (c >= 'A' && c <= 'F')
                digit = (unsigned)(c - 'A' + 10);
              else if (c >= 'a' && c <= 'f')
                digit = (unsigned)(c - 'a' + 10);
              else
                break;
              if (hdl >> 60) // more than 64 bit
                {
                  too_wide = 1;
                  break;
                }
              hdl = (hdl << 4) | digit;
            }
          // a pair holds no wider handle
          if (!hdl || too_wide)
            continue;
          if (hdl > dxf_hdls.max)
            dxf_hdls.max = hdl;
          if (hdl < 64)
            dxf_hdls.low |= UINT64_C (1) << hdl;
          if (is_block_record && !rec_hdl)
            {
              rec_hdl = hdl;
              if (hdl == 0x1F)
                is_1f_block_record = 1;
            }
        }
      else if (code == 2 && is_block_record && len == 12
               && !strncasecmp (value, "*Model_Space", 12))
        is_ms = 1;
    }
  if (!dxf_hdls.mspace && is_1f_block_record)
    dxf_hdls.mspace = 0x1F;
  LOG_TRACE ("DXF handles: max " FORMAT_HV ", *Model_Space " FORMAT_HV "\n",
             dxf_hdls.max, dxf_hdls.mspace);
}

/* The next free handle for an object which the importer adds by itself:
   above the handles of all DXF objects, also of the ones not yet read. */
static BITCODE_RLL
dxf_next_handle (const Dwg_Data *restrict dwg)
{
  const BITCODE_RLL next = dwg_next_handle (dwg);
  return next > dxf_hdls.max ? next : dxf_hdls.max + 1;
}

/* The usual handle for such an object, if no DXF object has it. */
static BITCODE_RLL
dxf_free_handle (const Dwg_Data *restrict dwg, const unsigned usual)
{
  if (usual < 64 && !(dxf_hdls.low & (UINT64_C (1) << usual)))
    return usual;
  return dxf_next_handle (dwg);
}

static void
dxf_set_default_DWGCODEPAGE (Bit_Chain *dat, Dwg_Data *dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  Dwg_Header *hdr = &dwg->header;
  const char *cp_str;

  if (vars->DWGCODEPAGE)
    return;
  if (hdr->version < R_2007)
    {
      cp_str = "ANSI_1252";
      hdr->codepage = CP_ANSI_1252;
    }
  else
    {
      cp_str = "UTF-16";
      hdr->codepage = CP_UTF16;
    }
  vars->DWGCODEPAGE = dwg_add_u8_input (dwg, cp_str);
  LOG_TRACE ("default HEADER.codepage = %d [%s]\n", hdr->codepage, cp_str);
  dat->codepage = hdr->codepage;
}

static void
dxf_set_DWGCODEPAGE (Bit_Chain *dat, Dwg_Data *dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  Dwg_Header *hdr = &dwg->header;
  char *cp_str;

  // the name is ASCII
  cp_str = bit_T_to_utf8 (vars->DWGCODEPAGE);
  if (!cp_str)
    return;
  // r11 usually has "undefined"
  if (hdr->from_version <= R_12 && strEQc (cp_str, "undefined"))
    hdr->codepage = CP_UNDEFINED;
  else
    {
      hdr->codepage = dwg_codepage_int (cp_str);
      if (hdr->codepage == CP_UNDEFINED)
        {
          LOG_ERROR ("Invalid DWGCODEPAGE %s", cp_str);
        }
      else
        {
          LOG_TRACE ("HEADER.codepage = %u [%s]\n", hdr->codepage, cp_str);
          dat->codepage = hdr->codepage;
        }
    }
  bit_free_T_utf8 (cp_str, vars->DWGCODEPAGE);
}

static void
dxf_fixup_header (Bit_Chain *dat, Dwg_Data *dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  Dwg_Header *hdr = &dwg->header;
  const struct dwg_versions *_verp;
  // Dwg_AuxHeader *aux = &dwg->auxheader;
  LOG_TRACE ("dxf_fixup_header\n");
  if (dwg->header.version == R_INVALID)
    dwg->header.version = dwg->header.from_version != R_INVALID
                              ? dwg->header.from_version
                              : R_2000;
  if (dwg->header.from_version == R_INVALID)
    dwg->header.from_version = R_11;
  if (dat->version == R_INVALID)
    dat->version = dwg->header.version;
  _verp = dwg_version_struct (dwg->header.version);
  if (vars->HANDSEED)
    {
      // not a handle of the DXF: the objects added here take the next ones
      if (dxf_hdls.max && vars->HANDSEED->absolute_ref <= dxf_hdls.max)
        {
          LOG_WARN ("Invalid HEADER.HANDSEED " FORMAT_HV
                    " <= max handle " FORMAT_HV,
                    vars->HANDSEED->absolute_ref, dxf_hdls.max);
          // a new ref: the DXF object with this handle shares the old one
          vars->HANDSEED = NULL;
          vars->HANDSEED = dwg_add_handleref (dwg, 0, dxf_hdls.max + 1, NULL);
        }
      vars->HANDSEED->handleref.code = 0;
    }
  if (vars->DWGCODEPAGE)
    dxf_set_DWGCODEPAGE (dat, dwg);
  else
    dxf_set_default_DWGCODEPAGE (dat, dwg);

  if (_verp)
    {
      hdr->dwg_version = _verp->dwg_version;
      hdr->maint_rel_version = _verp->maint_rel_version;
    }
  hdr->zero_one_or_three = 1;
  if (hdr->version > R_2000)
    hdr->zero_one_or_three = 3;
  if (hdr->version <= R_14)
    {
      hdr->maint_rel_version = 0x0;
      if (hdr->version < R_13b1)
        hdr->dwg_version = 0x0;
      if (hdr->version == R_13 && vars->PROXYGRAPHICS > 0)
        {
          hdr->dwg_version = R_13c3;
          hdr->maint_rel_version = 0x5;
        }
    }
  else if (hdr->version <= R_2000)
    {
      hdr->maint_rel_version = 0xf; // 0x6 - 0xf
      hdr->thumbnail_address = 220;
    }
  // maint_version controls whether bitsize_hi is written in section headers
  // (maint_version > 3). All R_2004+ files need this.
  // $ACADMAINTVER is stored in header_vars, copy to file header.
  if (!hdr->maint_version)
    hdr->maint_version
        = vars->ACADMAINTVER ? vars->ACADMAINTVER : hdr->dwg_version;

  if (hdr->version >= R_2000 || !hdr->app_dwg_version)
    hdr->app_dwg_version = hdr->dwg_version;

  if (!vars->FINGERPRINTGUID)
    vars->FINGERPRINTGUID
        = dwg_add_u8_input (dwg, "{00000000-0000-0000-0000-000000000000}");
  if (!vars->VERSIONGUID)
    vars->VERSIONGUID = dwg_add_u8_input (
        dwg, dwg->header.from_version >= R_2007
                 ? "{A6BF05D3-02A0-4EB8-9AEE-9443625E66B6}"
                 : "{DE6A95C3-2D01-4A77-AC28-3C42FCFFF657}"); // R_2000
}

/* Before the first section after HEADER, or without any HEADER.
   A DXF without HEADER has no $ACADVER and $HANDSEED. It is an r11/r12 DXF,
   unless it comes with a BLOCK_RECORD table (r13 and later).
   Without $HANDSEED the handles of generated objects, such as a
   BLOCK_HEADER for a BLOCK without BLOCK_RECORD, started at the highest
   handle read so far, the handle of an entity following later in the DXF. */
static void
dxf_prepare_sections (Bit_Chain *dat, Dwg_Data *dwg, const int seen_header,
                      const int has_block_record)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;

  if (!seen_header)
    {
      dat->from_version = dwg->header.from_version
          = has_block_record ? R_2000 : R_11;
      LOG_TRACE ("No HEADER: from_version = %s\n",
                 dwg_version_codes (dwg->header.from_version));
      dxf_fixup_header (dat, dwg);
    }
  if (!vars->HANDSEED)
    {
      const BITCODE_RLL max_hdl = dxf_hdls.max;
      if (max_hdl)
        {
          vars->HANDSEED = dwg_add_handleref (dwg, 0, max_hdl + 1, NULL);
          LOG_TRACE ("HEADER.HANDSEED = " FORMAT_REF " (max handle)\n",
                     ARGS_REF (vars->HANDSEED));
        }
    }
  // R11/R12 DXF has no BLOCK_RECORD table. Create BLOCK_CONTROL
  // before the sections are read, since it is the expected ownerhandle of
  // the model-space BLOCK_HEADER added at startup. Also without a TABLES
  // section.
  if (dwg->header.from_version <= R_12
      && !dwg->header_vars.BLOCK_CONTROL_OBJECT)
    {
      Dwg_Object *obj;
      Dwg_Object_LTYPE_CONTROL *_obj = NULL;
      char *dxfname = strdup ((char *)"BLOCK_CONTROL");
      Dwg_Object_BLOCK_CONTROL *_bctrl;
      Dwg_Object *mspace;
      BITCODE_H ref;
      // 1, if no table record or entity of the DXF has it
      const BITCODE_RLL ctrl_hdl = dxf_free_handle (dwg, 1);
      NEW_OBJECT (dwg, obj);
      ADD_OBJECT1 (BLOCK_CONTROL, LTYPE_CONTROL);
      obj->tio.object->is_xdic_missing = 1;
      dwg_add_handle (&obj->handle, 0, ctrl_hdl, obj);
      LOG_TRACE ("BLOCK_CONTROL.handle = (0.%d." FORMAT_HV ")\n",
                 obj->handle.size, obj->handle.value);
      dwg->header_vars.BLOCK_CONTROL_OBJECT
          = dwg_add_handleref (dwg, 3, ctrl_hdl, obj);
      LOG_TRACE ("HEADER.BLOCK_CONTROL_OBJECT = " FORMAT_REF "\n",
                 ARGS_REF (dwg->header_vars.BLOCK_CONTROL_OBJECT));
      // Register the initial *Model_Space BLOCK_HEADER (object[0])
      // as model_space (not in entries[] — only user blocks go
      // there)
      _bctrl = obj->tio.object->tio.BLOCK_CONTROL;
      mspace = &dwg->object[0];
      _bctrl->model_space
          = dwg_add_handleref (dwg, 3, mspace->handle.value, obj);
      dwg->header_vars.BLOCK_RECORD_MSPACE = _bctrl->model_space;
      LOG_TRACE ("BLOCK_CONTROL.model_space = " FORMAT_REF "\n",
                 ARGS_REF (_bctrl->model_space));
      // Fix up ownerhandle of initial BLOCK_HEADER → BLOCK_CONTROL
      mspace->tio.object->ownerhandle
          = dwg_add_handleref (dwg, 4, ctrl_hdl, NULL);
    }
}

static int
dxf_classes_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  BITCODE_BL i;
  Dxf_Pair *pair = dxf_read_pair (dat);
  Dwg_Class *klass, *classes;
  const int is_binary = dat->opts & DWG_OPTS_DXFB;

  while (pair)
    { // read next class
      // add class (see decode)
      i = dwg->num_classes;
      // also with a repeated CLASSES section without a class so far
      classes = (Dwg_Class *)realloc (dwg->dwg_class,
                                      (i + 1) * sizeof (Dwg_Class));
      if (!classes)
        {
          LOG_ERROR ("Out of memory");
          dxf_free_pair (pair);
          return DWG_ERR_OUTOFMEM;
        }
      dwg->dwg_class = classes;
    restart:
      klass = &dwg->dwg_class[i];
      memset (klass, 0, sizeof (Dwg_Class));
      if (pair != NULL && pair->code == 0 && pair->value.s.ptr
          && (strEQc (pair->value.s.ptr, "CLASS")
              || strEQc (pair->value.s.ptr, "ENDSEC")))
        {
          if (strEQc (pair->value.s.ptr, "ENDSEC"))
            {
              dxf_free_pair (pair);
              return 0;
            }
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          if (!pair)
            return 1;
        }
      else
        {
          LOG_ERROR ("2 CLASSES must be followed by 0 CLASS or ENDSEC");
          dxf_free_pair (pair);
          return DWG_ERR_INVALIDDWG;
        }
      klass->number = 500 + i;
      while (pair != NULL && pair->code != 0)
        { // read until next 0 CLASS
          switch (pair->code)
            {
            case 1:
              if (pair->value.s.ptr)
                {
                  const char *n = strEQc (pair->value.s.ptr, "ACDBDATATABLE")
                                      ? "DATATABLE"
                                      : pair->value.s.ptr;
                  if (klass->dxfname)
                    {
                      LOG_ERROR ("Group 1 for CLASS %s already read",
                                 klass->dxfname);
                      break;
                    }
                  STRADD_TV (klass->dxfname, n);
                  if (dat->version >= R_2007)
                    klass->dxfname_u = bit_utf8_to_TU ((char *)n, 0);
                  LOG_TRACE ("CLASS[%d].dxfname = %s [TV 1]\n", i, n);
                }
              break;
            case 2:
              if (klass->cppname)
                {
                  LOG_ERROR ("Group 2 for CLASS %s already read",
                             klass->dxfname);
                  break;
                }
              klass->cppname = dxf_add_T (dwg, pair->value.s.ptr);
              LOG_TRACE ("CLASS[%d].cppname = %s [T 2]\n", i,
                         pair->value.s.ptr);
              break;
            case 3:
              if (klass->appname)
                {
                  LOG_ERROR ("Group 3 for CLASS %s already read",
                             klass->dxfname);
                  break;
                }
              klass->appname = dxf_add_T (dwg, pair->value.s.ptr);
              LOG_TRACE ("CLASS[%d].appname = %s [T 3]\n", i,
                         pair->value.s.ptr);
              break;
            case 90:
              klass->proxyflag = pair->value.l;
              LOG_TRACE ("CLASS[%d].proxyflag = %ld [BS 90]\n", i,
                         pair->value.l);
              break;
            case 91:
              klass->num_instances = pair->value.l;
              LOG_TRACE ("CLASS[%d].num_instances = %ld [BL 91]\n", i,
                         pair->value.l);
              break;
            case 280: // ie was_proxy
              klass->is_zombie = (BITCODE_B)pair->value.i;
              LOG_TRACE ("CLASS[%d].is_zombie = %d [B 280]\n", i,
                         pair->value.i);
              break;
            case 281: // ie is_entity
              // 1f2 for entities, 1f3 for objects
              klass->item_class_id = pair->value.i ? 0x1f2 : 0x1f3;
              LOG_TRACE ("CLASS[%d].item_class_id = 0x%x [BSx 281] (%s)\n", i,
                         klass->item_class_id,
                         pair->value.i ? "is_entity" : "is_object");
              break;
            default:
              LOG_WARN ("Unknown DXF code for class[%d].%d", i, pair->code);
              break;
            }
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          if (!pair)
            {
              pair = dxf_read_pair (dat);
              if (!pair)
                {
                  // not counted
                  free (klass->dxfname);
                  free (klass->dxfname_u);
                  free (klass->cppname);
                  free (klass->appname);
                  memset (klass, 0, sizeof (Dwg_Class));
                  return 1;
                }
            }
        }
      if (klass->dxfname && klass->cppname && klass->appname
          && klass->item_class_id)
        {
          dwg->num_classes++;
          DXF_RETURN_ENDSEC (0)
        }
      else
        {
          // incomplete, not counted
          free (klass->dxfname);
          free (klass->dxfname_u);
          free (klass->cppname);
          free (klass->appname);
          memset (klass, 0, sizeof (Dwg_Class));
          DXF_RETURN_ENDSEC (0);
          goto restart; // without alloc
        }
    }
  dxf_free_pair (pair);
  return 0;
}

static void
add_eed (Dwg_Object *restrict obj, const char *restrict name,
         Dxf_Pair *restrict pair)
{
  int code, j;
  unsigned size = 0;
  int i, prev = 0;
  Dwg_Eed *eed;
  Dwg_Data *dwg = obj->parent;

  i = obj->tio.object->num_eed; // same layout for Object and Entity
  eed = obj->tio.object->eed;

  // new eed pair
  if (pair->code < 1020 || pair->code > 1035) // no followup y and z pairs
    {
      if (i || eed)
        {
          eed = (Dwg_Eed *)realloc (eed, (i + 1) * sizeof (Dwg_Eed));
          if (!eed)
            {
              LOG_ERROR ("Out of memory");
              dwg_free_eed (obj);
              return;
            }
          // A 1001 just filled slot i with its APPID handle and gave the
          // slot back for its first value: keep that handle.
          if (i && !(appid_obj == obj && appid_slot == i))
            memset (&eed[i], 0, sizeof (Dwg_Eed));
        }
      else
        {
          eed = (Dwg_Eed *)xcalloc (1, sizeof (Dwg_Eed));
          if (!eed)
            {
              LOG_ERROR ("Out of memory");
              dwg_free_eed (obj);
              return;
            }
        }
      obj->tio.object->eed = eed;
      obj->tio.object->num_eed++;
      appid_obj = NULL;
    }
  else // add to old eed
    i--;
  // search for previous size index
  for (j = i; j >= 0; j--)
    if (eed[j].handle.code)
      {
        prev = j;
        break;
      }
  if (!(prev >= 0 && prev <= i))
    {
      LOG_ERROR ("Invalid EED, no prev %d size 1000 code", prev);
      dwg_free_eed (obj);
      return;
    }
  assert (prev >= 0 && prev <= i);
  code = pair->code - 1000; // 1000
  if (code < 0 || code >= 1000)
    {
      LOG_ERROR ("Invalid DXF code %d", pair->code);
      dwg_free_eed (obj);
      return;
    }
  assert (code >= 0 && code < 100);
  LOG_TRACE ("EED[%d] code: %d ", i, code);
  switch (code)
    {
    case 0:
      {
        // not self-describing: in the encoding of the target version
        const char *src = pair->value.s.ptr;
        char *str = dwg->header.version < R_2007 ? dxf_to_TV (dwg, src)
                                                 : dxf_to_utf8 (dwg, src);
        int len = str ? strlen (str) & INT_MAX : 0;
        if (dwg->header.version < R_2007)
          {
            /* code [RC] + len [RS] + cp [RS] + str[len] */
            size = 1 + 2 + 2 + len;
            eed[i].data = (Dwg_Eed_Data *)xcalloc (
                1, MAX (size + 1, sizeof (Dwg_Eed_Data)));
            if (!eed[i].data)
              {
                LOG_ERROR ("Out of memory");
                dxf_free_utf8 (str, src);
                dwg_free_eed (obj);
                return;
              }
            eed[i].data->code = code; // 1000
            eed[i].data->u.eed_0.length = len & 0xFFFF;
            eed[i].data->u.eed_0.is_tu = 0;
            eed[i].data->u.eed_0.codepage = dwg->header.codepage;
            if (len && len < 256)
              {
                LOG_TRACE ("string: \"%s\" [TV %d]\n", str, size - 1);
                // FIXME buffer overflow with dwgwrite example_2010.dxf
                memcpy (eed[i].data->u.eed_0.string, str, len + 1);
              }
          }
        else
          {
            /* code [RC] + length [RS] + 2*len [TU] */
            if (str && len < 32767)
              {
                BITCODE_TU tu = bit_utf8_to_TU (str, 0);
                len = bit_wcs2len (tu) & 0x0FFFFFFF;
                size = 1 + 2 + 2 + (len * 2); // now with padding
                eed[i].data = (Dwg_Eed_Data *)xcalloc (
                    1, MAX (size + 2, sizeof (Dwg_Eed_Data)));
                if (!eed[i].data)
                  {
                    LOG_ERROR ("Out of memory");
                    free (tu);
                    dxf_free_utf8 (str, src);
                    dwg_free_eed (obj);
                    return;
                  }
                eed[i].data->code = code;
                eed[i].data->u.eed_0_r2007.length = len & 0xFFFF;
                eed[i].data->u.eed_0.is_tu = 1;
                LOG_TRACE ("wstring: \"%s\" [TU %d]\n", str, len);
                if (len)
                  memcpy (eed[i].data->u.eed_0_r2007.string, tu,
                          2 * (len + 1));
                free (tu);
              }
          }
        eed[i].size += size;
        dxf_free_utf8 (str, src);
      }
      break;
    // 1001 is the name of the APPID handle, not part of size nor data
    case 1:
      obj->tio.object->num_eed--;
      prev = i;
      appid_obj = obj;
      appid_slot = i;
      if (!pair->value.s.ptr || !*pair->value.s.ptr)
        {
          LOG_ERROR ("Invalid empty DXF code 1001");
          dwg_free_eed (obj);
          return;
        }
      // ACAD is 5.1.12 in files AutoCAD writes, but not in every DXF
      // (ezdxf puts it at 2A): trust the APPID table when it has one.
      if (strEQc (pair->value.s.ptr, "ACAD")
          && !dwg_find_tablehandle_silent (dwg, "ACAD", "APPID"))
        {
          dwg_add_handle (&eed[i].handle, 5, 0x12, NULL);
          LOG_TRACE ("handle: 5.1.12 [H] for APPID.%s\n", pair->value.s.ptr);
        }
      else
        {
          // search name in APPID table (if already added)
          BITCODE_H hdl;
          hdl = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "APPID");
          if (hdl)
            {
              memcpy (&eed[i].handle, &hdl->handleref, sizeof (Dwg_Handle));
              eed[i].handle.code = 5;
              LOG_TRACE ("handle: " FORMAT_HV " [H] for APPID.%s\n",
                         hdl->absolute_ref, pair->value.s.ptr);
            }
          // needs to be postponed, because we don't have the tables yet
          else
            {
              char idx[12];
              snprintf (idx, 12, "%d", obj->index);
              eed[i].handle.code = 5;
              eed_hdls = array_push (eed_hdls, idx, pair->value.s.ptr, i);
              LOG_TRACE ("handle: ? [H} for APPID.%s later\n",
                         pair->value.s.ptr);
            }
        }
      break;
    case 2: // 1002 . "{" => 0, or 1002 . "}" => 1
      /* code [RC] + close [RC] */
      size = 1 + 1;
      eed[i].data
          = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
      if (!eed[i].data)
        {
          LOG_ERROR ("Out of memory");
          dwg_free_eed (obj);
          return;
        }
      eed[i].data->code = code;
      eed[i].data->u.eed_2.close = strEQc (pair->value.s.ptr, "{") ? 0 : 1;
      LOG_TRACE ("close: %d\n", eed[i].data->u.eed_2.close);
      eed[i].size += size;
      break;
    case 4:
      {
        // BINARY
        const size_t blen = pair->value.s.len;
        const size_t cblen = blen > 0xff ? 0xff : blen;
        if (blen > 0xff)
          LOG_WARN ("EED binary data too long: %" PRIuSIZE " > 255, "
                    "truncating",
                    blen);
        /* code [RC] + len+0 + length [RC] */
        size = 1 + (cblen & INT_MAX) + 1 + 1;
        eed[i].data
            = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
        if (!eed[i].data)
          {
            LOG_ERROR ("Out of memory");
            dwg_free_eed (obj);
            return;
          }
        eed[i].data->code = code; // 1004
        eed[i].data->u.eed_4.length = cblen & 0xFF;
        LOG_TRACE ("binary[%" PRIuSIZE "]: ", cblen);
        memcpy (eed[i].data->u.eed_4.data, pair->value.s.ptr, cblen);
        eed[i].size += size;
      }
      break;
    case 10: // DWG_VT_POINT3D
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
      /* code [RC] + 3*RD */
      size = 1 + (3 * 8);
      eed[i].data
          = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
      if (!eed[i].data)
        {
          LOG_ERROR ("Out of memory");
          dwg_free_eed (obj);
          return;
        }
      eed[i].data->code = code;
      eed[i].data->u.eed_10.point.x = pair->value.d;
      eed[i].size += size;
      break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
      if (i < 0)
        return;
      if (!eed[i].data || eed[i].data->code != code - 10)
        {
          LOG_ERROR ("Wrong EED DXF code %d, expected %d", code + 1000,
                     eed[i].data ? eed[i].data->code + 1010 : 1020);
          return;
        }
      eed[i].data->u.eed_10.point.y = pair->value.d;
      break;
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
      if (i < 0)
        return;
      if (!eed[i].data || eed[i].data->code != code - 20)
        {
          LOG_ERROR ("Wrong EED DXF code %d, expected %d", code + 1000,
                     eed[i].data ? eed[i].data->code + 1020 : 1030);
          return;
        }
      eed[i].data->u.eed_10.point.z = pair->value.d;
      LOG_TRACE ("3dpoint: (%f,%f,%f)\n", eed[i].data->u.eed_10.point.x,
                 eed[i].data->u.eed_10.point.y, pair->value.d);
      break;
    case 40:
    case 41:
    case 42:
      /* code [RC] + RD */
      size = 1 + 8;
      eed[i].data
          = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
      if (!eed[i].data)
        {
          LOG_ERROR ("Out of memory");
          dwg_free_eed (obj);
          return;
        }
      eed[i].data->code = code; // 1071
      eed[i].data->u.eed_40.real = pair->value.d;
      LOG_TRACE ("real: %f\n", pair->value.d);
      eed[i].size += size;
      break;
    case 70:
      /* code [RC] + RS */
      size = 1 + 2;
      eed[i].data
          = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
      if (!eed[i].data)
        {
          LOG_ERROR ("Out of memory");
          dwg_free_eed (obj);
          return;
        }
      eed[i].data->code = code; // 1071
      eed[i].data->u.eed_70.rs = pair->value.i;
      LOG_TRACE ("short: %d\n", pair->value.i);
      eed[i].size += size;
      break;
    case 71:
      /* code [RC] + RL */
      size = 1 + 4;
      eed[i].data
          = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
      if (!eed[i].data)
        {
          LOG_ERROR ("Out of memory");
          dwg_free_eed (obj);
          return;
        }
      eed[i].data->code = code; // 1071
      eed[i].data->u.eed_71.rl = pair->value.l;
      LOG_TRACE ("long: %ld\n", pair->value.l);
      eed[i].size += size;
      break;
    case 3:
      {
        // LAYER NAME (1003). Stored as the layer handle (RLL).
        BITCODE_H hdl;
        /* code [RC] + RLL */
        size = 1 + 8;
        eed[i].data
            = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
        if (!eed[i].data)
          {
            LOG_ERROR ("Out of memory");
            dwg_free_eed (obj);
            return;
          }
        eed[i].data->code = code; // 1003
        hdl = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "LAYER");
        if (hdl)
          eed[i].data->u.eed_3.layer = hdl->absolute_ref;
        else
          {
            LOG_WARN ("EED 1003: layer %s not found", pair->value.s.ptr);
            eed[i].data->u.eed_3.layer = 0;
          }
        LOG_TRACE ("layer: " FORMAT_HV " [RLL] for %s\n",
                   eed[i].data->u.eed_3.layer, pair->value.s.ptr);
        eed[i].size += size;
        break;
      }
    case 5:
      {
        // HANDLE (absref)
        const char *pos = pair->value.s.ptr;
        BITCODE_RLL l = 0;
        /* code [RC] + RLL */
        size = 1 + 8;
        eed[i].data
            = (Dwg_Eed_Data *)xcalloc (1, MAX (size, sizeof (Dwg_Eed_Data)));
        if (!eed[i].data)
          {
            LOG_ERROR ("Out of memory");
            dwg_free_eed (obj);
            return;
          }
        eed[i].data->code = code; // 1005
        sscanf (pos, FORMAT_HV, &l);
        eed[i].data->u.eed_5.entity = l;
        LOG_TRACE ("entity: " FORMAT_HV " [RLL]\n", l);
        eed[i].size += size;
        break;
      }
    default:
      LOG_ERROR ("Not yet implemented EED[%d] code %d", i, pair->code);
    }
  // new size block or not?
  if (!eed[i].handle.code)
    {
      // add to prev. size
      if (i != prev)
        {
          eed[prev].size += eed[i].size;
          eed[i].size = 0;
        }
      LOG_TRACE ("EED[%d] size: %d\n", prev, eed[prev].size);
    }
  else if (eed[i].size)
    LOG_TRACE ("EED[%d] size: %d\n", i, eed[i].size);
  return;
}

// A field with a DXF code >= 1000, like the 3BD 1010 and 1011 of the BLOCK*
// parameters, is no EED, as long as there was no 1001 before.
static int
dxf_is_field_code1000 (const Dwg_Object *restrict obj, const int code)
{
  const Dwg_DYNAPI_field *f;
  const Dwg_DYNAPI_field *fields;
  if (obj->supertype != DWG_SUPERTYPE_OBJECT || !obj->tio.object
      || obj->tio.object->num_eed || obj->tio.object->eed)
    return 0;
  fields = dwg_dynapi_entity_fields (obj->name);
  if (!fields)
    return 0;
  for (f = &fields[0]; f->name; f++)
    {
      if (f->dxf < 1000)
        continue;
      if (f->dxf == code)
        return 1;
      if ((strEQc (f->type, "3BD") || strEQc (f->type, "3RD")
           || strEQc (f->type, "3DPOINT"))
          && (f->dxf + 10 == code || f->dxf + 20 == code))
        return 1;
      if ((strEQc (f->type, "2BD") || strEQc (f->type, "2RD")
           || strEQc (f->type, "2DPOINT"))
          && f->dxf + 10 == code)
        return 1;
    }
  return 0;
}

int
is_table_name (const char *restrict name)
{
  return strEQc (name, "LTYPE") || strEQc (name, "VPORT")
         || strEQc (name, "VPORT") || strEQc (name, "APPID")
         || strEQc (name, "BLOCK") || strEQc (name, "LAYER")
         || strEQc (name, "DIMSTYLE") || strEQc (name, "STYLE")
         || strEQc (name, "VIEW") || strEQc (name, "VX")
         || strEQc (name, "UCS") || strEQc (name, "BLOCK_RECORD")
         || strEQc (name, "BLOCK_HEADER");
}

#  define CHK_dashes(i, array)                                                \
    if (i < 0 || i >= (int)o->num##array || !o->array)                        \
      return NULL;                                                            \
    assert (o->array);                                                        \
    assert (i >= 0 && i < (int)o->num##array)
#  define CHK_array(i, array)                                                 \
    if (i < 0 || i >= (int)o->num_##array || !o->array)                       \
      return NULL;                                                            \
    assert (o->array);                                                        \
    assert (i >= 0 && i < (int)o->num_##array)

static void
free_LTYPE_dashes (Dwg_Object_LTYPE *restrict ltype)
{
  int i;

  if (!ltype)
    return;

  if (ltype->dashes)
    {
      for (i = 0; i < (int)ltype->numdashes; i++)
        {
          free (ltype->dashes[i].text);
          ltype->dashes[i].text = NULL;
        }
      free (ltype->dashes);
      ltype->dashes = NULL;
    }
  free (ltype->strings_area);
  ltype->strings_area = NULL;
  ltype->numdashes = 0;
  ltype->has_strings_area = 0;
}

static Dxf_Pair *
add_LTYPE_dashes (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                  Dxf_Pair *restrict pair)
{
  Dwg_Object_LTYPE *o = obj->tio.object->tio.LTYPE;
  Dwg_Data *dwg = obj->parent;
  int num_dashes = (int)o->numdashes;
  int is_tu = 0;
  unsigned dash_i = 0;

  free_LTYPE_dashes (o);
  o->numdashes = (BITCODE_RC)num_dashes;
  o->dashes
      = (Dwg_LTYPE_dash *)xcalloc (o->numdashes, sizeof (Dwg_LTYPE_dash));
  if (!o->dashes)
    {
      o->numdashes = 0;
      return NULL;
    }
  for (int j = -1; j < num_dashes;)
    {
      if (!pair || pair->code == 0)
        return pair;
      else if (pair->code == 49)
        {
          j++;
          CHK_dashes (j, dashes);
          o->dashes[j].length = pair->value.d;
          LOG_TRACE ("LTYPE.dashes[%d].length = %f [BD 49]\n", j,
                     pair->value.d);
          PRE (R_13b1)
          {
            o->pattern_len += pair->value.d;
          }
        }
      else if (pair->code == 74)
        {
          CHK_dashes (j, dashes);
          o->dashes[j].shape_flag = pair->value.i;
          LOG_TRACE ("LTYPE.dashes[%d].shape_flag = %d [BS 74]\n", j,
                     pair->value.i);
          if (o->dashes[j].shape_flag & 2)
            o->has_strings_area = 1;
        }
      else if (pair->code == 75)
        {
          if (j < 0)
            j++;
          CHK_dashes (j, dashes);
          o->dashes[j].complex_shapecode = pair->value.i;
          LOG_TRACE ("LTYPE.dashes[%d].complex_shapecode = %d [BS 75]\n", j,
                     pair->value.i);
        }
      else if (pair->code == 340)
        {
          if (j < 0)
            j++;
          CHK_dashes (j, dashes);
          o->dashes[j].style
              = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
          LOG_TRACE ("LTYPE.dashes[%d].style = " FORMAT_REF " [H 340]\n", j,
                     ARGS_REF (o->dashes[j].style));
        }
      else if (pair->code == 44)
        {
          CHK_dashes (j, dashes);
          o->dashes[j].x_offset = pair->value.d;
          LOG_TRACE ("LTYPE.dashes[%d].x_offset = %f [BD 44]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 45)
        {
          CHK_dashes (j, dashes);
          o->dashes[j].y_offset = pair->value.d;
          LOG_TRACE ("LTYPE.dashes[%d].y_offset = %f [BD 45]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 46)
        {
          CHK_dashes (j, dashes);
          o->dashes[j].scale = pair->value.d;
          LOG_TRACE ("LTYPE.dashes[%d].scale = %f [BD 46]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 50)
        {
          CHK_dashes (j, dashes);
          o->dashes[j].rotation = deg2rad (pair->value.d);
          LOG_TRACE ("LTYPE.dashes[%d].rotation = %f [BD 50]\n", j,
                     o->dashes[j].rotation);
        }
      else if (pair->code == 9)
        {
          size_t strings_size, needed;
          is_tu = obj->parent->header.version >= R_2007;
          CHK_dashes (j, dashes);
          free (o->dashes[j].text);
          o->dashes[j].text = NULL;
          o->dashes[j].text = dxf_add_T (obj->parent, pair->value.s.ptr);
          LOG_TRACE ("LTYPE.dashes[%d].text = %s [T 9]\n", j,
                     pair->value.s.ptr);
          // write into strings_area. Always with the r2007+ size, as the
          // writers size it by their version, not by ours.
          strings_size = is_tu ? 512 : 256;
          if (!o->strings_area)
            o->strings_area = (BITCODE_TF)xcalloc (512, 1);
          if (!o->strings_area)
            goto skip_overflow;
          if (is_tu)
            {
              // the r2007+ area is TU
              BITCODE_TU wstr = bit_T_to_TU (o->dashes[j].text);
              if (!wstr)
                goto skip_overflow;
              needed = (bit_wcs2len (wstr) * 2) + 2;
              if (dash_i + needed > strings_size)
                {
                  LOG_WARN ("LTYPE strings_area overflow, truncating");
                  free (wstr);
                  goto skip_overflow;
                }
              bit_wcs2cpy ((BITCODE_TU)&o->strings_area[dash_i], wstr);
              free (wstr);
              dash_i += (unsigned)needed;
            }
          else
            {
              // the pre-r2007 area is TV, in the codepage
              char *tv = bit_T_to_TV (o->dashes[j].text,
                                      obj->parent->header.codepage);
              if (!tv)
                goto skip_overflow;
              needed = strlen (tv) + 1;
              if (dash_i + needed > strings_size)
                {
                  LOG_WARN ("LTYPE strings_area overflow, truncating");
                  bit_free_T_utf8 (tv, o->dashes[j].text);
                  goto skip_overflow;
                }
              strcpy ((char *)&o->strings_area[dash_i], tv);
              bit_free_T_utf8 (tv, o->dashes[j].text);
              dash_i += (unsigned)needed;
            }
        skip_overflow:;
        }
      else
        break; // not a Dwg_LTYPE_dash

      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

static Dxf_Pair *
add_MLINESTYLE_lines (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                      Dxf_Pair *restrict pair)
{
  int num_lines = pair->value.i;
  Dwg_Object_MLINESTYLE *o = obj->tio.object->tio.MLINESTYLE;
  Dwg_Data *dwg = obj->parent;
  free (o->lines);
  o->lines = NULL;
  o->num_lines = num_lines;
  LOG_TRACE ("MLINESTYLE.num_lines = %d [RC 71]\n", num_lines);
  o->lines = (Dwg_MLINESTYLE_line *)xcalloc (num_lines,
                                             sizeof (Dwg_MLINESTYLE_line));
  if (!o->lines)
    {
      o->num_lines = 0;
      return NULL;
    }

  for (int j = -1; j < (int)num_lines;)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code == 0)
        return pair;
      else if (pair->code == 49)
        {
          j++;
          CHK_array (j, lines);
          o->lines[j].offset = pair->value.d;
          LOG_TRACE ("MLINESTYLE.lines[%d].offset = %f [BD 49]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 62)
        {
          if (j < 0)
            j++;
          CHK_array (j, lines);
          dxf_set_CMC_index (&o->lines[j].color, pair->value.i);
          LOG_TRACE ("MLINESTYLE.lines[%d].color.index = %d [CMC 62]\n", j,
                     pair->value.i);
        }
      else if (pair->code == 420)
        {
          if (j < 0)
            j++;
          CHK_array (j, lines);
          dxf_set_CMC_rgb (&o->lines[j].color, pair->value.u);
          LOG_TRACE ("MLINESTYLE.lines[%d].color.rgb = %08X [CMC 420]\n", j,
                     pair->value.u);
        }
      else if (pair->code == 6)
        {
          if (j < 0)
            j++;
          CHK_array (j, lines);
          o->lines[j].lt_index = 0;
          o->lines[j].lt_ltype = NULL;
          if (strEQc (pair->value.s.ptr, "BYLAYER")
              || strEQc (pair->value.s.ptr, "ByLayer"))
            {
              // TODO SHRT_MAX, but should be -1 really
              o->lines[j].lt_index = 32767;
              LOG_TRACE ("MLINESTYLE.lines[%d].lt_index = -1 [BSd 6]\n", j);
              if (dwg->header.from_version >= R_2018)
                goto mline_hdl;
            }
          else if (strEQc (pair->value.s.ptr, "BYBLOCK")
                   || strEQc (pair->value.s.ptr, "ByBlock"))
            {
              o->lines[j].lt_index = 32766;
              LOG_TRACE ("MLINESTYLE.lines[%d].lt_index = -2 [BSd 6]\n", j);
              if (dwg->header.from_version >= R_2018)
                goto mline_hdl;
            }
          else if (strEQc (pair->value.s.ptr, "CONTINUOUS")
                   || strEQc (pair->value.s.ptr, "Continuous"))
            {
              o->lines[j].lt_index = 0;
              LOG_TRACE ("MLINESTYLE.lines[%d].lt_index = 0 [BSd 6]\n", j);
              if (dwg->header.from_version >= R_2018)
                goto mline_hdl;
            }
          else // lookup on LTYPE_CONTROL list
          mline_hdl:
            {
              BITCODE_H hdl;
              o->lines[j].lt_index
                  = (BITCODE_BSd)strtol (pair->value.s.ptr, NULL, 10);
              if (o->lines[j].lt_index)
                LOG_TRACE ("MLINESTYLE.lines[%d].lt_index = %d [BSd 6]\n", j,
                           (int)o->lines[j].lt_index);
              if ((hdl = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr,
                                                      "LTYPE")))
                {
                  hdl->handleref.code = 5;
                  o->lines[j].lt_ltype = hdl;
                  LOG_TRACE ("MLINESTYLE.lines[%d].lt_ltype %s => " FORMAT_REF
                             " [H 6]\n",
                             j, pair->value.s.ptr, ARGS_REF (hdl));
                }
            }
        }
      else
        break; // not a Dwg_MLINESTYLE_line
    }
  return pair;
}

static void
free_LWPOLYLINE_data (Dwg_Entity_LWPOLYLINE *restrict lwpolyline)
{
  if (!lwpolyline)
    return;

  free (lwpolyline->points);
  lwpolyline->points = NULL;
  lwpolyline->num_points = 0;
  free (lwpolyline->bulges);
  lwpolyline->bulges = NULL;
  lwpolyline->num_bulges = 0;
  free (lwpolyline->vertexids);
  lwpolyline->vertexids = NULL;
  lwpolyline->num_vertexids = 0;
  free (lwpolyline->widths);
  lwpolyline->widths = NULL;
  lwpolyline->num_widths = 0;
}

static Dxf_Pair *
new_LWPOLYLINE (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                Dxf_Pair *restrict pair)
{
  BITCODE_BL num_points = pair->value.u;
  Dwg_Entity_LWPOLYLINE *o = obj->tio.entity->tio.LWPOLYLINE;
  int j = -1;

  free_LWPOLYLINE_data (o);
  if (!dxf_count_ok (dat, num_points))
    {
      LOG_ERROR ("Invalid LWPOLYLINE.num_points %u", num_points);
      dxf_free_pair (pair);
      return NULL;
    }
  o->num_points = num_points;
  LOG_TRACE ("LWPOLYLINE.num_points = %u [BS 90]\n", num_points);
  o->points = (BITCODE_2RD *)xcalloc (num_points, sizeof (BITCODE_2RD));
  if (!o->points)
    {
      o->num_points = 0;
      return NULL;
    }

  while (pair != NULL && pair->code != 0)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code == 0)
        {
          // LOG_INFO ("LWPOLYLINE.flag = %d [BS 70]\n", o->flag);
          return pair;
        }
      else if (pair->code == 43)
        {
          o->const_width = pair->value.d;
          if (pair->value.d != 0.0)
            o->flag |= 4;
          LOG_TRACE ("LWPOLYLINE.const_width = %f [BD 43]\n", pair->value.d);
        }
      else if (pair->code == 70)
        {
          // Only the closed (1 => 512) and plinegen (128 => 256) bits. The
          // other flag bits are set by the other groups, in any order.
          o->flag = (o->flag & ~(512 | 256)) | ((pair->value.i & 1) ? 512 : 0)
                    | ((pair->value.i & 128) ? 256 : 0);
          LOG_TRACE ("LWPOLYLINE.flag = %d [BS 70]\n", o->flag);
        }
      else if (pair->code == 38)
        {
          o->elevation = pair->value.d;
          if (pair->value.d != 0.0)
            o->flag |= 8;
          LOG_TRACE ("LWPOLYLINE.elevation = %f [38 BD]\n", pair->value.d);
        }
      else if (pair->code == 39)
        {
          o->thickness = pair->value.d;
          if (pair->value.d != 0.0)
            o->flag |= 2;
          LOG_TRACE ("LWPOLYLINE.thickness = %f [BD 39]\n", pair->value.d);
        }
      else if (pair->code == 210)
        {
          o->extrusion.x = pair->value.d;
        }
      else if (pair->code == 220)
        {
          o->extrusion.y = pair->value.d;
        }
      else if (pair->code == 230)
        {
          o->extrusion.z = pair->value.d;
          if (o->extrusion.x == 0.0 && o->extrusion.y == 0.0)
            o->extrusion.z = (o->extrusion.z <= 0.0) ? -1.0 : 1.0;
          if (o->extrusion.x != 0.0 || o->extrusion.y != 0.0
              || o->extrusion.z != 1.0)
            o->flag |= 1;
          LOG_TRACE ("LWPOLYLINE.extrusion = (%f, %f, %f) [BE 210]\n",
                     o->extrusion.x, o->extrusion.y, o->extrusion.z);
        }
      else if (pair->code == 10)
        {
          j++; // we always start with 10 (I hope)

#  define CHK_points                                                          \
    if (j < 0 || j >= (int)o->num_points || !o->points)                       \
      return NULL;                                                            \
    assert (o->points);                                                       \
    assert (o->num_points > 0);                                               \
    assert (j >= 0 && j < (int)o->num_points)

          CHK_points;
          o->points[j].x = pair->value.d;
        }
      else if (pair->code == 20)
        {
          CHK_points;
          LOG_TRACE ("LWPOLYLINE.points[%d] = (%f, %f) [2RD 10]\n", j,
                     o->points[j].x, pair->value.d);
          o->points[j].y = pair->value.d;
        }
      else if (pair->code == 42)
        {
          if (!o->num_bulges)
            {
              o->bulges
                  = (BITCODE_BD *)xcalloc (num_points, sizeof (BITCODE_BD));
              if (!o->bulges)
                {
                  o->num_bulges = 0;
                  return NULL;
                }
              o->num_bulges = num_points;
              o->flag |= 16;
            }
          CHK_array (j, bulges);
          o->bulges[j] = pair->value.d;
          LOG_TRACE ("LWPOLYLINE.bulges[%d] = %f [BD 42]\n", j, pair->value.d);
        }
      else if (pair->code == 91)
        {
          if (!o->vertexids)
            {
              o->vertexids
                  = (BITCODE_BL *)xcalloc (num_points, sizeof (BITCODE_BL));
              if (!o->vertexids)
                {
                  o->num_vertexids = 0;
                  return NULL;
                }
              o->num_vertexids = num_points;
              o->flag |= 1024; // has vertex ids
            }
          CHK_array (j, vertexids);
          o->vertexids[j] = pair->value.i;
          LOG_TRACE ("LWPOLYLINE.vertexids[%d] = %d [BL 91]\n", j,
                     pair->value.i);
        }
      else if (pair->code == 40 || pair->code == 41) // not const_width
        {
          // the first 40 or 41 allocates: a vertex with no width writes none
          if (!o->num_widths)
            {
              o->widths = (Dwg_LWPOLYLINE_width *)xcalloc (
                  num_points, sizeof (Dwg_LWPOLYLINE_width));
              if (!o->widths)
                {
                  o->num_widths = 0;
                  return NULL;
                }
              o->flag |= 32; // has widths. 4 is const_width
              o->num_widths = num_points;
            }
          CHK_array (j, widths);
          if (pair->code == 40)
            o->widths[j].start = pair->value.d;
          else
            o->widths[j].end = pair->value.d;
          LOG_TRACE ("LWPOLYLINE.widths[%d].%s = %f [BD %d]\n", j,
                     pair->code == 40 ? "start" : "end", pair->value.d,
                     pair->code);
        }
      else if (pair->code >= 1000 && pair->code < 1999)
        {
          add_eed (obj, "LWPOLYLINE", pair);
        }
      else
        {
          LOG_ERROR ("Invalid DXF code %d for %s", pair->code, "LWPOLYLINE");
          return NULL;
        }
    }
  return pair;
}
#  undef CHK_points

// only code 1
static Dxf_Pair *
add_3DSOLID_encr (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                  Dxf_Pair *restrict pair)
{
  Dwg_Entity_3DSOLID *o = obj->tio.entity->tio._3DSOLID;
  size_t i = 0;
  size_t total = 0;
  // a repeated run of the codes 1 and 3 replaces the previous data
  if (o->encr_sat_data)
    for (BITCODE_BL b = 0; b < o->num_blocks; b++)
      free (o->encr_sat_data[b]);
  free (o->encr_sat_data);
  free (o->block_size);
  free (o->acis_data);
  o->encr_sat_data = NULL;
  o->block_size = NULL;
  o->acis_data = NULL;
  o->num_blocks = 1;
  o->encr_sat_data = (char **)xcalloc (2, sizeof (char *));
  if (!o->encr_sat_data)
    {
      o->num_blocks = 0;
      return NULL;
    }
  o->encr_sat_data[0] = NULL;
  o->block_size = (BITCODE_BL *)xcalloc (2, sizeof (BITCODE_BL));
  if (!o->block_size)
    {
      o->num_blocks = 0;
      return NULL;
    }

  while (pair != NULL && (pair->code == 1 || pair->code == 3))
    {
      size_t len;
      if (!pair->value.s.ptr)
        {
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          continue;
        }
      len = strlen (pair->value.s.ptr) + 1; // + the \n
      if (len > 100000)                     // chunked into blocks of size 4096
        {
          LOG_ERROR ("Overlarge DXF string len %" PRIuSIZE ": %s", len,
                     pair->value.s.ptr);
          return NULL;
        }
      if (!total || !o->encr_sat_data[0])
        {
          total = len;
          o->encr_sat_data[0] = (char *)malloc (total + 1); // + the \0
          if (!o->encr_sat_data[0])
            {
              LOG_ERROR ("Out of memory");
              return NULL;
            }
          // memcpy (o->encr_sat_data[0], pair->value.s.ptr, len + 1);
          strcpy ((char *)o->encr_sat_data[0], pair->value.s.ptr);
        }
      else
        {
          total += len;
          o->encr_sat_data[0]
              = (char *)realloc (o->encr_sat_data[0], total + 1);
          if (!o->encr_sat_data[0])
            {
              LOG_ERROR ("Out of memory");
              return NULL;
            }
          strcat ((char *)o->encr_sat_data[0], pair->value.s.ptr);
        }
      if (pair->code == 1)
        {
          strcat ((char *)o->encr_sat_data[0], "\n");
          // For the replacement of "^ " with "^" see below
          i++;
        }

      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  LOG_TRACE ("%s.block_size[0]: %" PRIuSIZE "\n", obj->name, total);

  if (o->version == 1)
    {
      int idx = 0;
      o->unknown = 1; // ??
      o->acis_data = (BITCODE_RC *)xcalloc (1, total + 1);
      if (!o->acis_data)
        return NULL;
      for (i = 0; i < total; i++)
        {
          if (o->encr_sat_data[0][i] == '^' && i + 1 < total
              && o->encr_sat_data[0][i + 1] == ' ')
            {
              o->acis_data[idx++] = 'A';
              i++;
            }
          else if (o->encr_sat_data[0][i] <= 32)
            o->acis_data[idx++] = o->encr_sat_data[0][i];
          else
            o->acis_data[idx++] = 159 - o->encr_sat_data[0][i];
        }
      o->acis_data[idx] = '\0';
      LOG_TRACE ("%s.acis_data:\n%s\n", obj->name, o->acis_data);
      // The DXF has the SAT version of the source DWG (ASM 20800, ..), but
      // inline SAT v1 in a DWG is ACIS 4.0 (400), as AutoCAD and ODA read it.
      {
        char *sp = strchr ((char *)o->acis_data, ' ');
        long sat_version = strtol ((char *)o->acis_data, NULL, 10);
        // strtol skips leading white space: a blank at the start makes sp
        // shorter than 3, and the memmove would then grow the string past the
        // buffer. GHSA-6c66-qgw3-83w8
        if (sat_version > 400 && sp && sp - (char *)o->acis_data >= 3
            && sp - (char *)o->acis_data <= 6 && o->acis_data[0] >= '0'
            && o->acis_data[0] <= '9')
          {
            memmove (o->acis_data + 3, sp, strlen (sp) + 1);
            memcpy (o->acis_data, "400", 3);
            idx = (int)strlen ((char *)o->acis_data);
            LOG_TRACE ("%s.acis_data version %ld => 400\n", obj->name,
                       sat_version);
          }
      }
      // The DXF text is encrypted differently ("^ " for 'A', lines <= 255).
      // The DWG has the encrypted SAT v1 in blocks of 4096 bytes.
      {
        BITCODE_BL nb = (BITCODE_BL)((idx + 4095) / 4096);
        BITCODE_BL off = 0;
        int eidx = 0;
        char **blocks = (char **)xcalloc (nb + 1, sizeof (char *));
        BITCODE_BL *sizes
            = (BITCODE_BL *)xcalloc (nb + 1, sizeof (BITCODE_BL));
        if (!blocks || !sizes)
          {
            free (blocks);
            free (sizes);
            return NULL;
          }
        for (BITCODE_BL b = 0; b < nb; b++)
          {
            sizes[b]
                = (BITCODE_BL)idx - off > 4096 ? 4096 : (BITCODE_BL)idx - off;
            blocks[b] = dwg_encrypt_SAT1 (sizes[b], &o->acis_data[off], &eidx);
            off += sizes[b];
          }
        free (o->encr_sat_data[0]);
        free (o->encr_sat_data);
        free (o->block_size);
        o->encr_sat_data = blocks;
        o->block_size = sizes;
        o->num_blocks = nb;
      }
    }

  return pair;
}

static Dxf_Pair *
add_MESH (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
          Dxf_Pair *restrict pair)
{
  Dwg_Entity_MESH *o = obj->tio.entity->tio.MESH;
  int j = 0;
  int vector = 0;
  int k = -1;         // the current subent override
  int p = -1;         // its current prop
  int want_value = 0; // the value of a prop of type 2 follows

  // valid entry code: 91, the subdivision level
  if (pair->code == 91)
    {
      o->num_subdiv_vertex = pair->value.u;
      LOG_TRACE ("MESH.num_subdiv_vertex = %u [BL 91]\n", pair->value.u);
    }

  while (pair->code != 0)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);

      if (pair == NULL || pair->code == 0)
        return pair;
      // a count: each item needs a pair
      if (((vector != 96 && pair->code >= 92 && pair->code <= 95)
           || (vector == 95 && pair->code == 90))
          && pair->value.u > dat->size - dat->byte)
        {
          LOG_ERROR ("Invalid MESH count %u [BL %d]", pair->value.u,
                     pair->code);
          pair->value.u = 0;
        }
      if (vector == 96 && pair->code == 91)
        {
          k++;
          p = -1;
          want_value = 0;
          if (k >= (int)o->num_subent_overrides)
            goto mesh_error;
          o->subent_overrides[k].parent = o;
          o->subent_overrides[k].subent = pair->value.u;
          LOG_TRACE ("MESH.subent_overrides[%d].subent = %u [BL 91]\n", k,
                     pair->value.u);
        }
      else if (vector == 96 && pair->code == 92)
        {
          Dwg_MESH_subent_override *ov;
          if (k < 0 || k >= (int)o->num_subent_overrides || pair->value.u > 4)
            goto mesh_error;
          ov = &o->subent_overrides[k];
          free (ov->props);
          ov->props = NULL;
          ov->num_props = pair->value.u;
          LOG_TRACE ("MESH.subent_overrides[%d].num_props = %u [BL 92]\n", k,
                     pair->value.u);
          if (ov->num_props)
            {
              ov->props = (Dwg_MESH_subent_prop *)xcalloc (
                  ov->num_props, sizeof (Dwg_MESH_subent_prop));
              if (!ov->props)
                {
                  ov->num_props = 0;
                  return NULL;
                }
            }
        }
      else if (vector == 96
               && (pair->code == 62 || pair->code == 420 || pair->code == 330))
        {
          Dwg_MESH_subent_prop *pr;
          if (k < 0 || k >= (int)o->num_subent_overrides || p < 0
              || p >= (int)o->subent_overrides[k].num_props)
            goto mesh_error;
          pr = &o->subent_overrides[k].props[p];
          if (pair->code == 62)
            {
              pr->color.index = pair->value.i;
              LOG_TRACE ("MESH.subent_overrides[%d].props[%d].color.index = "
                         "%d [CMC 62]\n",
                         k, p, pair->value.i);
            }
          else if (pair->code == 420)
            {
              pr->color.rgb = pair->value.u;
              pr->color.method = 0xc2;
              LOG_TRACE ("MESH.subent_overrides[%d].props[%d].color.rgb = "
                         "0x%x [CMC 420]\n",
                         k, p, pair->value.u);
            }
          else
            {
              pr->material
                  = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
              LOG_TRACE (
                  "MESH.subent_overrides[%d].props[%d].material = " FORMAT_REF
                  " [H 330]\n",
                  k, p, ARGS_REF (pr->material));
            }
        }
      else if (pair->code == 92)
        {
          j = 0;
          vector = pair->code;
          free (o->vertex);
          o->vertex = NULL;
          o->num_vertex = pair->value.u;
          LOG_TRACE ("MESH.num_vertex = %u [BL 92]\n", pair->value.u);
          if (pair->value.u)
            {
              o->vertex = (BITCODE_3BD *)xcalloc (o->num_vertex,
                                                  sizeof (BITCODE_3BD));
              if (!o->vertex)
                {
                  o->num_vertex = 0;
                  return NULL;
                }
            }
        }
      else if (pair->code == 93)
        {
          j = 0;
          vector = pair->code;
          free (o->faces);
          o->faces = NULL;
          o->num_faces = pair->value.u;
          LOG_TRACE ("MESH.num_faces = %u [BL %d]\n", pair->value.u,
                     pair->code);
          if (pair->value.u)
            {
              o->faces
                  = (BITCODE_BL *)xcalloc (o->num_faces, sizeof (BITCODE_BL));
              if (!o->faces)
                {
                  o->num_faces = 0;
                  return NULL;
                }
            }
        }
      else if (pair->code == 94)
        {
          j = 0;
          vector = pair->code;
          free (o->edges);
          o->edges = NULL;
          o->num_edges = pair->value.u;
          LOG_TRACE ("MESH.num_edges = %u [BL %d]\n", pair->value.u,
                     pair->code);
          if (pair->value.u) // from face - to face
            {
              o->edges = (Dwg_MESH_edge *)xcalloc (o->num_edges,
                                                   sizeof (Dwg_MESH_edge));
              if (!o->edges)
                {
                  o->num_edges = 0;
                  return NULL;
                }
            }
        }
      else if (pair->code == 95)
        {
          j = 0;
          vector = pair->code;
          free (o->crease);
          o->crease = NULL;
          o->num_crease = pair->value.u;
          LOG_TRACE ("MESH.num_crease = %u [BL %d]\n", pair->value.u,
                     pair->code);
          if (pair->value.u)
            {
              o->crease
                  = (BITCODE_BD *)xcalloc (o->num_crease, sizeof (BITCODE_BD));
              if (!o->crease)
                {
                  o->num_crease = 0;
                  return NULL;
                }
            }
        }
      else if (pair->code == 10)
        {
          if (vector == 92)
            {
              CHK_array (j, vertex);
              o->vertex[j].x = pair->value.d;
            }
          else
            goto mesh_error;
        }
      else if (pair->code == 20)
        {
          if (vector == 92)
            {
              CHK_array (j, vertex);
              o->vertex[j].y = pair->value.d;
            }
          else
            goto mesh_error;
        }
      else if (pair->code == 30)
        {
          if (vector == 92)
            {
              CHK_array (j, vertex);
              o->vertex[j].z = pair->value.d;
              LOG_TRACE ("MESH.vertex[%d] = (%f, %f, %f) [3BD 10]\n", j,
                         o->vertex[j].x, o->vertex[j].y, o->vertex[j].z);
              j++;
            }
          else
            goto mesh_error;
        }
      else if (pair->code == 90)
        {
          if (vector == 93)
            {
              CHK_array (j, faces);
              o->faces[j] = pair->value.u;
              LOG_TRACE ("MESH.faces[%d] = %u [BL %d]\n", j, pair->value.u,
                         pair->code);
              j++;
            }
          else if (vector == 94)
            {
              int i = j / 2;
              CHK_array (i, edges);
              assert (j < (int)(2 * o->num_edges));
              if (j % 2 == 0)
                {
                  o->edges[i].idxfrom = pair->value.u;
                }
              else
                {
                  o->edges[i].idxto = pair->value.u;
                  LOG_TRACE ("MESH.edges[%d] = (%u, %u) [2BL %d]\n", i,
                             o->edges[i].idxfrom, pair->value.u, pair->code);
                }
              j++;
            }
          else if (vector == 95)
            {
              // after the creases: the subent overrides
              vector = 96;
              k = -1;
              if (o->subent_overrides) // repeated after a second 95
                {
                  BITCODE_BL n;
                  for (n = 0; n < o->num_subent_overrides; n++)
                    free (o->subent_overrides[n].props);
                  free (o->subent_overrides);
                  o->subent_overrides = NULL;
                }
              o->num_subent_overrides = pair->value.u;
              LOG_TRACE ("MESH.num_subent_overrides = %u [BL %d]\n",
                         pair->value.u, pair->code);
              if (pair->value.u)
                {
                  o->subent_overrides = (Dwg_MESH_subent_override *)xcalloc (
                      o->num_subent_overrides,
                      sizeof (Dwg_MESH_subent_override));
                  if (!o->subent_overrides)
                    {
                      o->num_subent_overrides = 0;
                      return NULL;
                    }
                }
            }
          else if (vector == 96 && k >= 0 && k < (int)o->num_subent_overrides
                   && o->subent_overrides[k].props)
            {
              Dwg_MESH_subent_override *ov = &o->subent_overrides[k];
              if (want_value && p >= 0 && p < (int)ov->num_props)
                {
                  ov->props[p].value = pair->value.u;
                  LOG_TRACE ("MESH.subent_overrides[%d].props[%d].value = %u "
                             "[BL %d]\n",
                             k, p, pair->value.u, pair->code);
                  want_value = 0;
                }
              else if (p + 1 < (int)ov->num_props)
                {
                  p++;
                  ov->props[p].parent = ov;
                  ov->props[p].type = pair->value.u;
                  want_value = pair->value.u == 2;
                  LOG_TRACE ("MESH.subent_overrides[%d].props[%d].type = %u "
                             "[BL %d]\n",
                             k, p, pair->value.u, pair->code);
                }
              else
                goto mesh_error;
            }
          else
            goto mesh_error;
        }
      else if (pair->code == 140)
        {
          if (vector == 95)
            {
              CHK_array (j, crease);
              o->crease[j] = pair->value.d;
              LOG_TRACE ("MESH.crease[%d] = %f [BD %d]\n", j, pair->value.d,
                         pair->code);
              j++;
            }
          else
            goto mesh_error;
        }
      else if (pair->code >= 1000 && pair->code < 1999)
        {
          add_eed (obj, "MESH", pair);
        }
      else
        {
        mesh_error:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "MESH");
        }
    }
  return pair;
}

// Sets the weight of the control point l of the spline edge k of the path
// j of a HATCH.  Returns 0 if there is no such control point.
static int
hatch_spline_weight (Dwg_Entity_HATCH *o, const int j, const int k,
                     const int l, const double weight)
{
  Dwg_HATCH_PathSeg *seg;
  if (j < 0 || j >= (int)o->num_paths || !o->paths || !o->paths[j].segs
      || k < 0 || k >= (int)o->paths[j].num_segs_or_paths)
    return 0;
  seg = &o->paths[j].segs[k];
  if (seg->curve_type != 4 || l < 0 || l >= (int)seg->num_control_points
      || !seg->control_points)
    return 0;
  seg->control_points[l].weight = weight;
  return 1;
}

static Dxf_Pair *
add_HATCH (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
           Dxf_Pair *restrict pair)
{
  BITCODE_BL num_paths; // 91
  Dwg_Entity_HATCH *o = obj->tio.entity->tio.HATCH;
  int is_plpath = 0;
  int j = -1;
  int k = -1;
  int l = -1;
  int knots_left = 0; // spline knots pending; they precede rational weights
  int fit_read = 0;   // the 97 of the fit points of this spline edge is read
  int hdl_idx = -1;
  bool next_330_boundary_handles = false;

  // a repeated count would overwrite its array.
#  define HATCH_ONCE(ptr)                                                     \
    if (ptr)                                                                  \
      {                                                                       \
        LOG_ERROR ("Repeated HATCH %s", #ptr);                                \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }
  // the number of paths is only limited by the input, each path needs a
  // pair at least.
  if (pair->code == 91
          ? (dat->byte >= dat->size || pair->value.u > dat->size - dat->byte)
          : (pair->code == 93 && pair->value.u > 10000))
    {
      LOG_ERROR ("Invalid HATCH %d count %u", pair->code, pair->value.u);
      dxf_free_pair (pair);
      return NULL;
    }
  // valid entry codes
  if (pair->code == 91)
    {
      HATCH_ONCE (o->paths);
      o->num_paths = pair->value.u;
      LOG_TRACE ("HATCH.num_paths = %u [BS 91]\n", o->num_paths);
      o->paths
          = (Dwg_HATCH_Path *)xcalloc (o->num_paths, sizeof (Dwg_HATCH_Path));
      if (!o->paths)
        {
          o->num_paths = 0;
          dxf_free_pair (pair);
          return NULL;
        }
    }
  else if (pair->code == 78)
    {
      HATCH_ONCE (o->deflines);
      o->num_deflines = pair->value.l;
      LOG_TRACE ("HATCH.num_deflines = %ld [BS 78]\n", pair->value.l);
      o->deflines = (Dwg_HATCH_DefLine *)xcalloc (pair->value.l,
                                                  sizeof (Dwg_HATCH_DefLine));
      if (!o->deflines)
        {
          o->num_deflines = 0;
          dxf_free_pair (pair);
          return NULL;
        }
    }
  if (pair->code == 453)
    {
      HATCH_ONCE (o->colors);
      o->num_colors = pair->value.l;
      LOG_TRACE ("HATCH.num_colors = %ld [BL 453]\n", pair->value.l);
      o->colors = (Dwg_HATCH_Color *)xcalloc (pair->value.l,
                                              sizeof (Dwg_HATCH_Color));
      if (!o->colors)
        {
          o->num_colors = 0;
          dxf_free_pair (pair);
          return NULL;
        }
    }

  while (pair->code != 0)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);

      if (pair == NULL || pair->code == 0 || pair->code == 75)
        return pair;
      else if (pair->code == 92)
        {
          j++;

#  define CHK_paths                                                           \
    if (!o->paths || j < 0 || j >= (int)o->num_paths)                         \
      {                                                                       \
        LOG_ERROR ("HATCH no paths or wrong j %u\n", j);                      \
        if (o->paths)                                                         \
          {                                                                   \
            free (o->paths);                                                  \
            o->paths = NULL;                                                  \
          }                                                                   \
        o->num_paths = 0;                                                     \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (o->paths);                                                        \
    assert (j >= 0);                                                          \
    assert (j < (int)o->num_paths)

          CHK_paths;
          // the flag selects the segs or polyline_paths array, also to free
          HATCH_ONCE (o->paths[j].segs);
          HATCH_ONCE (o->paths[j].polyline_paths);
          o->paths[j].flag = pair->value.u;
          LOG_TRACE ("HATCH.paths[%d].flag = %u [BL 92]\n", j, pair->value.u);
          is_plpath = pair->value.u & 2;
          // has_derived is the OR of every path flag's 0x4 bit (the decoder
          // computes it that way); a plain '=' left it holding only the last
          // path's bit, so the encoder skipped pixel_size while the reader
          // expected it -> misaligned num_seeds and an unreadable HATCH.
          o->has_derived |= (pair->value.u & 4) ? 1 : 0;
          LOG_TRACE ("HATCH.has_derived = %d [B 0]\n", o->has_derived);
        }
      else if (pair->code == 93)
        {
          CHK_paths;
          if (pair->value.u > 10000)
            {
              LOG_ERROR ("Invalid HATCH.paths[%d].num_segs_or_paths %u", j,
                         pair->value.u);
              dxf_free_pair (pair);
              return NULL;
            }
          HATCH_ONCE (o->paths[j].segs);
          HATCH_ONCE (o->paths[j].polyline_paths);
          o->paths[j].num_segs_or_paths = pair->value.u;
          LOG_TRACE ("HATCH.paths[%d].num_segs_or_paths = %u [BL 93]\n", j,
                     pair->value.u);
          k = -1;
          is_plpath = o->paths[j].flag & 2;
          if (pair->value.u && !is_plpath)
            { /* segs */
              o->paths[j].segs = (Dwg_HATCH_PathSeg *)xcalloc (
                  pair->value.u, sizeof (Dwg_HATCH_PathSeg));
              if (!o->paths[j].segs)
                {
                  o->paths[j].num_segs_or_paths = 0;
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
          else if (pair->value.u)
            { /* polyline path */
              HATCH_ONCE (o->paths[j].polyline_paths);
              o->paths[j].polyline_paths = (Dwg_HATCH_PolylinePath *)xcalloc (
                  pair->value.u, sizeof (Dwg_HATCH_PolylinePath));
              if (!o->paths[j].polyline_paths)
                {
                  o->paths[j].num_segs_or_paths = 0;
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
        }
      else if (pair->code == 72)
        {
          CHK_paths;
#  define CHK_segs                                                            \
    if (!o->paths[j].segs || k < 0                                            \
        || k >= (int)o->paths[j].num_segs_or_paths)                           \
      {                                                                       \
        LOG_ERROR ("HATCH no paths[%d].segs or wrong k %d\n", j, k);          \
        if (o->paths && o->paths[j].segs)                                     \
          {                                                                   \
            free (o->paths[j].segs);                                          \
            o->paths[j].segs = NULL;                                          \
          }                                                                   \
        o->paths[j].num_segs_or_paths = 0;                                    \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (o->paths[j].segs);                                                \
    assert (k >= 0);                                                          \
    assert (k < (int)o->paths[j].num_segs_or_paths)

          if (!is_plpath)
            {
              k++;
              fit_read = 0;
              CHK_segs;
              if (j < (int)o->num_paths)
                {
                  o->paths[j].segs[k].curve_type = pair->value.i;
                  LOG_TRACE (
                      "HATCH.paths[%d].segs[%d].curve_type = %d [RC 72]\n", j,
                      k, pair->value.i);
                }
            }
          else
            {
              o->paths[j].bulges_present = pair->value.i;
              LOG_TRACE ("HATCH.paths[%d].bulges_present = %d [RC 72]\n", j,
                         pair->value.i);
            }
        }
      else if (pair->code == 73 && is_plpath && pair->value.i)
        {
          CHK_paths;
          o->paths[j].closed = pair->value.i;
          LOG_TRACE ("HATCH.paths[%d].closed = %d [RC 73]\n", j,
                     pair->value.i);
        }
      else if (pair->code == 94 && !is_plpath && pair->value.l)
        {
          CHK_paths;
          CHK_segs;
          o->paths[j].segs[k].degree = pair->value.l;
          LOG_TRACE ("HATCH.paths[%d].segs[%d].degree = %ld [BL 94]\n", j, k,
                     pair->value.l);
        }
      else if (pair->code == 74 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          o->paths[j].segs[k].is_periodic = pair->value.i;
          LOG_TRACE ("HATCH.paths[%d].segs[%d].is_periodic = %d [B 74]\n", j,
                     k, pair->value.i);
        }
      else if (pair->code == 95 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          HATCH_ONCE (o->paths[j].segs[k].knots);
          o->paths[j].segs[k].num_knots = pair->value.l;
          knots_left = (int)pair->value.l;
          LOG_TRACE ("HATCH.paths[%d].segs[%d].num_knots = %ld [BL 95]\n", j,
                     k, pair->value.l);
          o->paths[j].segs[k].knots
              = (double *)xcalloc (pair->value.l, sizeof (double));
          if (!o->paths[j].segs[k].knots)
            {
              o->paths[j].segs[k].num_knots = 0;
              dxf_free_pair (pair);
              return NULL;
            }
          l = -1;
        }
      else if (pair->code == 96 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          HATCH_ONCE (o->paths[j].segs[k].control_points);
          o->paths[j].segs[k].num_control_points = pair->value.l;
          LOG_TRACE (
              "HATCH.paths[%d].segs[%d].num_control_points = %ld [BL 96]\n", j,
              k, pair->value.l);
          o->paths[j].segs[k].control_points
              = (Dwg_HATCH_ControlPoint *)xcalloc (
                  pair->value.l, sizeof (Dwg_HATCH_ControlPoint));
          if (!o->paths[j].segs[k].control_points)
            {
              o->paths[j].segs[k].num_control_points = 0;
              dxf_free_pair (pair);
              return NULL;
            }
          l = -1;
        }
      else if (pair->code == 10 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 1: /* LINE */
              o->paths[j].segs[k].first_endpoint.x = pair->value.d;
              // LOG_TRACE ("HATCH.paths[%d].segs[%d].first_endpoint.x = %f [10
              // 2BD]\n",
              //           j, k, pair->value.d);
              break;
            case 2: /* CIRCULAR ARC */
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].center.x = pair->value.d;
              // LOG_TRACE ("HATCH.paths[%d].segs[%d].center.x = %f [10
              // 2BD]\n",
              //           j, k, pair->value.d);
              break;
            case 4: /* SPLINE */
              l++;

#  define CHK_control_points                                                  \
    if (!o->paths[j].segs || l < 0                                            \
        || l >= (int)o->paths[j].segs[k].num_control_points)                  \
      {                                                                       \
        LOG_ERROR ("HATCH no paths[%d].segs or "                              \
                   "wrong l %d control_points index\n",                       \
                   j, l);                                                     \
        if (!o->paths[j].segs)                                                \
          o->paths[j].num_segs_or_paths = 0;                                  \
        else                                                                  \
          {                                                                   \
            free (o->paths[j].segs[k].control_points);                        \
            o->paths[j].segs[k].control_points = NULL;                        \
            o->paths[j].segs[k].num_control_points = 0;                       \
          }                                                                   \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (l >= 0);                                                          \
    assert (l < (int)o->paths[j].segs[k].num_control_points)

#  define CHK_fitpts                                                          \
    if (!o->paths[j].segs || l < 0                                            \
        || !o->paths[j].segs[k].fitpts                                        \
        || l >= (int)o->paths[j].segs[k].num_fitpts)                          \
      {                                                                       \
        LOG_ERROR ("HATCH no paths[%d].segs or "                              \
                   "wrong l %d fitpts index\n",                               \
                   j, l);                                                     \
        o->paths[j].segs[k].num_fitpts = 0;                                   \
        free(o->paths[j].segs[k].fitpts);                                     \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (l >= 0);                                                          \
    assert (l < (int)o->paths[j].segs[k].num_fitpts)

              CHK_control_points;
              o->paths[j].segs[k].control_points[l].point.x = pair->value.d;
              // LOG_TRACE
              // ("HATCH.paths[%d].segs[%d].control_points[%d].point.x = %f [10
              // 2BD]\n",
              //           j, k, l, pair->value.d);
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 11 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 1: /* LINE */
              o->paths[j].segs[k].second_endpoint.x = pair->value.d;
              // LOG_TRACE ("HATCH.paths[%d].segs[%d].second_endpoint.x = %f
              // [2BD 11]\n",
              //           j, k, pair->value.d);
              break;
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].endpoint.x = pair->value.d;
              // LOG_TRACE ("HATCH.paths[%d].segs[%d].endpoint.x = %f [
              // 2BD 11]\n",
              //           j, k, pair->value.d);
              break;
            case 4: /* SPLINE */
              l++;
              CHK_fitpts;
              o->paths[j].segs[k].fitpts[l].x = pair->value.d;
              // LOG_TRACE ("HATCH.paths[%d].segs[%d].fitpts[%d].x = %f [
              // 2RD 11]\n",
              //           j, k, l, pair->value.d);
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 20 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 1: /* LINE */
              o->paths[j].segs[k].first_endpoint.y = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].first_endpoint = (%f, %f) "
                         "[2RD 10]\n",
                         j, k, o->paths[j].segs[k].first_endpoint.x,
                         pair->value.d);
              break;
            case 2: /* CIRCULAR ARC */
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].center.y = pair->value.d;
              LOG_TRACE (
                  "HATCH.paths[%d].segs[%d].center = (%f, %f) [2RD 10]\n", j,
                  k, o->paths[j].segs[k].center.x, pair->value.d);
              break;
            case 4: /* SPLINE */
              CHK_control_points;
              o->paths[j].segs[k].control_points[l].point.y = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].control_points[%d].point = "
                         "(%f, %f) [2RD 10]\n",
                         j, k, l,
                         o->paths[j].segs[k].control_points[l].point.x,
                         pair->value.d);
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 21 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 1: /* LINE */
              o->paths[j].segs[k].second_endpoint.y = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].second_endpoint = (%f, %f) "
                         "[2RD 11]\n",
                         j, k, o->paths[j].segs[k].second_endpoint.x,
                         pair->value.d);
              break;
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].endpoint.y = pair->value.d;
              LOG_TRACE (
                  "HATCH.paths[%d].segs[%d].endpoint = (%f, %f) [2RD 11]\n", j,
                  k, o->paths[j].segs[k].endpoint.x, pair->value.d);
              break;
            case 4: /* SPLINE */
              CHK_fitpts;
              o->paths[j].segs[k].fitpts[l].y = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].fitpts[%d].y = (%f, %f) "
                         "[2RD 11]\n",
                         j, k, l, o->paths[j].segs[k].fitpts[l].x,
                         pair->value.d);
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 12 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          if (o->paths[j].segs[k].curve_type == 4)
            {
              o->paths[j].segs[k].start_tangent.x = pair->value.d;
            }
          else
            goto unknown_HATCH;
        }
      else if (pair->code == 22 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          if (o->paths[j].segs[k].curve_type == 4)
            {
              o->paths[j].segs[k].start_tangent.y = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].start_tangent = (%f, %f) "
                         "[2RD 12]\n",
                         j, k, o->paths[j].segs[k].start_tangent.x,
                         pair->value.d);
            }
          else
            goto unknown_HATCH;
        }
      else if (pair->code == 13 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          if (o->paths[j].segs[k].curve_type == 4)
            {
              o->paths[j].segs[k].end_tangent.x = pair->value.d;
            }
          else
            goto unknown_HATCH;
        }
      else if (pair->code == 23 && !is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_segs;
          if (o->paths[j].segs[k].curve_type == 4)
            {
              o->paths[j].segs[k].end_tangent.y = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].end_tangent = (%f, %f) "
                         "[2RD 13]\n",
                         j, k, o->paths[j].segs[k].end_tangent.x,
                         pair->value.d);
            }
          else
            goto unknown_HATCH;
        }
      else if (pair->code == 40 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 2: /* CIRCULAR ARC */
              o->paths[j].segs[k].radius = pair->value.d;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].radius = %f [BD 40]\n", j,
                         k, pair->value.d);
              break;
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].minor_major_ratio = pair->value.d;
              LOG_TRACE (
                  "HATCH.paths[%d].segs[%d].minor_major_ratio = %f [BD 40]\n",
                  j, k, pair->value.d);
              break;
            case 4: /* SPLINE */
              // A rational spline stores its knots (num_knots of them) BEFORE
              // the per-control-point weights. The weights are DXF code 42,
              // but LibreDWG wrote them as 40 before, so after the knots a
              // 40 is still read as a weight. While
              // knots remain, code 40 is a knot even when is_rational is set;
              // keying only on is_rational sent every knot after the first to
              // the weight branch, corrupting the knots and overrunning the
              // control-point array ("wrong l N control_points index").
              if (knots_left <= 0 && l >= 0 && o->paths[j].segs[k].is_rational)
                {
                  CHK_control_points;
                  o->paths[j].segs[k].control_points[l].weight = pair->value.d;
                  LOG_TRACE ("HATCH.paths[%d].segs[%d].control_points[%d]."
                             "weight = %f [BD 40]\n",
                             j, k, l, pair->value.d);
                }
              else
                {
#  define CHK_knots                                                           \
    if (!o->paths[j].segs || !o->paths[j].segs[k].knots || l < 0              \
        || l >= (int)o->paths[j].segs[k].num_knots)                           \
      {                                                                       \
        LOG_ERROR ("HATCH no paths[%d].segs[%d].knots or "                    \
                   "wrong l %d knots index\n",                                \
                   j, k, l);                                                  \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (l >= 0);                                                          \
    assert (l < (int)o->paths[j].segs[k].num_knots)

                  l++;
                  CHK_knots;
                  o->paths[j].segs[k].knots[l] = pair->value.d;
                  knots_left--;
                  LOG_TRACE (
                      "HATCH.paths[%d].segs[%d].knots[%d] = %f [BD 40]\n", j,
                      k, l, pair->value.d);
                  if (l == (int)o->paths[j].segs[k].num_knots - 1) // last 40
                    l = -1;
                }
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 50 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 2: /* CIRCULAR ARC */
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].start_angle = deg2rad (pair->value.d);
              // DXF has the polar angle of an elliptic arc, DWG the
              // parameter
              if (o->paths[j].segs[k].curve_type == 3)
                o->paths[j].segs[k].start_angle = ellipse_param_of_angle (
                    o->paths[j].segs[k].start_angle,
                    o->paths[j].segs[k].minor_major_ratio);
              LOG_TRACE ("HATCH.paths[%d].segs[%d].start_angle = %f [BD 50]\n",
                         j, k, pair->value.d);
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 51 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 2: /* CIRCULAR ARC */
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].end_angle = deg2rad (pair->value.d);
              // DXF has the polar angle of an elliptic arc, DWG the
              // parameter
              if (o->paths[j].segs[k].curve_type == 3)
                o->paths[j].segs[k].end_angle = ellipse_param_of_angle (
                    o->paths[j].segs[k].end_angle,
                    o->paths[j].segs[k].minor_major_ratio);
              LOG_TRACE ("HATCH.paths[%d].segs[%d].end_angle = %f [BD 51]\n",
                         j, k, pair->value.d);
              break;
            default:
              LOG_WARN ("Unhandled HATCH.paths[%d].segs[%d].curve_type %d "
                        "for DXF %d",
                        j, k, o->paths[j].segs[k].curve_type, pair->code);
            }
        }
      else if (pair->code == 73 && !is_plpath)
        {
          CHK_paths;
          CHK_segs;
          switch (o->paths[j].segs[k].curve_type)
            {
            case 2: /* CIRCULAR ARC */
            case 3: /* ELLIPTICAL ARC */
              o->paths[j].segs[k].is_ccw = pair->value.i;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].is_ccw = %d [B 73]\n", j, k,
                         pair->value.i);
              break;
            default: // SPLINE 4
              o->paths[j].segs[k].is_rational = pair->value.i;
              LOG_TRACE ("HATCH.paths[%d].segs[%d].is_rational = %d [B 73]\n",
                         j, k, pair->value.i);
            }
        }
      else if (pair->code == 10 && is_plpath && !o->num_seeds)
        {
          k++;
          CHK_paths;

#  define CHK_polyline_paths                                                  \
    if (!o->paths[j].polyline_paths || k < 0                                  \
        || k >= (int)o->paths[j].num_segs_or_paths)                           \
      {                                                                       \
        LOG_ERROR ("HATCH no paths[%d].polyline_paths or wrong k %d\n", j,    \
                   k);                                                        \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (o->paths[j].polyline_paths);                                      \
    assert (k >= 0);                                                          \
    assert (k < (int)o->paths[j].num_segs_or_paths)

          CHK_polyline_paths;
          o->paths[j].polyline_paths[k].point.x = pair->value.d;
          // LOG_TRACE ("HATCH.paths[%d].polyline_paths[%d].point.x = %f [BD 10
          // ]\n",
          //           j, k, pair->value.d);
        }
      else if (pair->code == 20 && is_plpath && !o->num_seeds)
        {
          CHK_paths;
          CHK_polyline_paths;
          o->paths[j].polyline_paths[k].point.y = pair->value.d;
          LOG_TRACE (
              "HATCH.paths[%d].polyline_paths[%d].point = (%f, %f) [2RD 10]\n",
              j, k, o->paths[j].polyline_paths[k].point.x, pair->value.d);
        }
      else if (pair->code == 42 && is_plpath)
        {
          CHK_paths;
          CHK_polyline_paths;
          o->paths[j].polyline_paths[k].bulge = pair->value.d;
          LOG_TRACE ("HATCH.paths[%d].polyline_paths[%d].bulge = %f [BD 42]\n",
                     j, k, pair->value.d);
        }
      else if (pair->code == 42 && !is_plpath)
        {
          // the weight of the last control point of a spline edge, DXF
          // code 42 as Autodesk documents it.  LibreDWG wrote it as 40
          // before, which is still read below, after the knots.  Elsewhere
          // it is only warned about, as an unknown code was before.
          if (!fit_read && knots_left <= 0
              && hatch_spline_weight (o, j, k, l, pair->value.d))
            {
              LOG_TRACE ("HATCH.paths[%d].segs[%d].control_points[%d]."
                         "weight = %f [BD 42]\n",
                         j, k, l, pair->value.d);
            }
          else
            LOG_WARN ("Ignored HATCH weight %f [42] outside the control "
                      "points of a spline edge",
                      pair->value.d);
        }
      else if (pair->code == 97 && !is_plpath)
        {
          CHK_paths;
          // 97 is the number of fit points of a spline edge, written since
          // R2010, or else with fit points only, once per edge; else, after
          // the last edge, the number of boundary handles
          // a path without edges (no 93) has no segs to look at
          if (k < 0 || !o->paths[j].segs
              || k >= (int)o->paths[j].num_segs_or_paths
              || o->paths[j].segs[k].curve_type != 4 || fit_read
              || (dat->from_version < R_2010
                  && o->paths[j].segs[k].num_control_points))
            {
              next_330_boundary_handles = true;
              if (pair->value.l < 0 || pair->value.l > 10000) /* as the spec */
                {
                  LOG_ERROR (
                      "Invalid HATCH.paths[%d].num_boundary_handles %ld", j,
                      pair->value.l);
                  dxf_free_pair (pair);
                  return NULL;
                }
              HATCH_ONCE (o->paths[j].boundary_handles);
              o->paths[j].num_boundary_handles = pair->value.l;
              // o->num_boundary_handles += pair->value.l;
              // each path carries its own handle list; without this reset
              // the 330s of every path after the first were rejected,
              // leaving num_boundary_handles set with a NULL array - which
              // the encoder then turns into a short handle stream,
              // corrupting the rest of the HATCH (pattern lost)
              hdl_idx = -1;
              LOG_TRACE (
                  "HATCH.paths[%d].num_boundary_handles = %ld [BL 97]\n", j,
                  pair->value.l);
              k = 0;
            }
          else
            {
              CHK_segs;
              next_330_boundary_handles = false;
              fit_read = 1;
              HATCH_ONCE (o->paths[j].segs[k].fitpts);
              o->paths[j].segs[k].num_fitpts = pair->value.l;
              l = -1; // reset fitpts index
              LOG_TRACE (
                  "HATCH.paths[%d].segs[%d].num_fitpts  = %ld [BL 97]\n", j, k,
                  pair->value.l);
              if (pair->value.l > 0)
                {
                  o->paths[j].segs[k].fitpts = (BITCODE_2RD *)xcalloc (
                      pair->value.l, sizeof (BITCODE_2RD));
                  if (!o->paths[j].segs[k].fitpts)
                    {
                      o->paths[j].segs[k].num_fitpts = 0;
                      dxf_free_pair (pair);
                      return NULL;
                    }
                }
            }
        }
      else if (pair->code == 97 && is_plpath)
        {
          CHK_paths;
          if (pair->value.l < 0 || pair->value.l > 10000) /* as the spec */
            {
              LOG_ERROR ("Invalid HATCH.paths[%d].num_boundary_handles %ld", j,
                         pair->value.l);
              dxf_free_pair (pair);
              return NULL;
            }
          HATCH_ONCE (o->paths[j].boundary_handles);
          o->paths[j].num_boundary_handles = pair->value.l;
          next_330_boundary_handles = true;
          // o->num_boundary_handles += pair->value.l;
          hdl_idx = -1; // see the non-polyline 97 handler above
          LOG_TRACE (
              "HATCH.paths[%d].num_boundary_handles = %ld [BL 97] (1)\n", j,
              pair->value.l);
          k = 0;
        }
      else if (pair->code == 78)
        {
          HATCH_ONCE (o->deflines);
          o->num_deflines = pair->value.l;
          LOG_TRACE ("HATCH.num_deflines = %ld [BS 78]\n", pair->value.l);
          o->deflines = (Dwg_HATCH_DefLine *)xcalloc (
              pair->value.l, sizeof (Dwg_HATCH_DefLine));
          if (!o->deflines)
            {
              o->num_deflines = 0;
              dxf_free_pair (pair);
              return NULL;
            }
          j = -1;
        }
      else if (pair->code == 53 && o->num_deflines)
        {
          j++;

#  define CHK_deflines                                                        \
    if (!o->deflines || j < 0 || j >= (int)o->num_deflines)                   \
      {                                                                       \
        LOG_ERROR ("HATCH no deflines or wrong j %d", j);                     \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (j >= 0);                                                          \
    assert (j < (int)o->num_deflines)

          CHK_deflines;
          o->deflines[j].angle = deg2rad (pair->value.d);
          LOG_TRACE ("HATCH.deflines[%d].angle = %f [BD 53]\n", j,
                     o->deflines[j].angle);
        }
      else if (pair->code == 43 && o->num_deflines)
        {
          CHK_deflines;
          o->deflines[j].pt0.x = pair->value.d;
          LOG_TRACE ("HATCH.deflines[%d].pt0.x = %f [BD 43]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 44 && o->num_deflines)
        {
          CHK_deflines;
          o->deflines[j].pt0.y = pair->value.d;
          LOG_TRACE ("HATCH.deflines[%d].pt0.y = %f [BD 44]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 45 && o->num_deflines)
        {
          CHK_deflines;
          o->deflines[j].offset.x = pair->value.d;
          LOG_TRACE ("HATCH.deflines[%d].offset.x = %f [BD 45]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 46 && o->num_deflines)
        {
          CHK_deflines;
          o->deflines[j].offset.y = pair->value.d;
          LOG_TRACE ("HATCH.deflines[%d].offset.y = %f [BD 46]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 79 && o->num_deflines)
        {
          CHK_deflines;
          HATCH_ONCE (o->deflines[j].dashes);
          o->deflines[j].num_dashes = pair->value.u;
          LOG_TRACE ("HATCH.deflines[%d].num_dashes = %u [BS 79]\n", j,
                     pair->value.u);
          if (pair->value.u)
            {
              o->deflines[j].dashes
                  = (BITCODE_BD *)xcalloc (pair->value.u, sizeof (BITCODE_BD));
              if (!o->deflines[j].dashes)
                {
                  o->deflines[j].num_dashes = 0;
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
          k = -1;
        }
      else if (pair->code == 49 && o->num_deflines && j >= 0)
        {
          CHK_deflines;
          if (!o->deflines[j].dashes)
            {
              LOG_ERROR ("DXF 79 num_dashes missing for HATCH.dashes 49");
              goto unknown_HATCH;
            }
          k++;
          if (!o->deflines[j].dashes || k < 0
              || k >= (int)o->deflines[j].num_dashes)
            {
              LOG_ERROR ("add_HATCH dashes");
              dxf_free_pair (pair);
              return NULL;
            }
          assert (k >= 0);
          assert (k < (int)o->deflines[j].num_dashes);
          o->deflines[j].dashes[k] = pair->value.d;
          LOG_TRACE ("HATCH.deflines[%d].dashes[%d] = %f [BD 49]\n", j, k,
                     pair->value.d);
        }
      else if (pair->code == 47)
        {
          o->pixel_size = pair->value.d;
          LOG_TRACE ("HATCH.pixel_size = %f [BD 47]\n", pair->value.d);
        }
      else if (pair->code == 98)
        {
          HATCH_ONCE (o->seeds);
          o->num_seeds = pair->value.u;
          LOG_TRACE ("HATCH.num_seeds = %u [BL 98]\n", pair->value.u);
          if (pair->value.u)
            {
              o->seeds = (BITCODE_2RD *)xcalloc (pair->value.u,
                                                 sizeof (BITCODE_2RD));
              if (!o->seeds)
                {
                  o->num_seeds = 0;
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
          k = -1;
        }
      else if (pair->code == 10 && o->num_seeds)
        {
          k++;

#  define CHK_seeds                                                           \
    if (!o->seeds || k < 0 || k >= (int)o->num_seeds)                         \
      {                                                                       \
        LOG_ERROR ("HATCH no seeds or wrong k %d", k);                        \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (k >= 0);                                                          \
    assert (k < (int)o->num_seeds)

          CHK_seeds;
          o->seeds[k].x = pair->value.d;
          // LOG_TRACE ("HATCH.seeds[%d].x = %f [10 2RD]\n",
          //           k, pair->value.d);
        }
      else if (pair->code == 20 && o->num_seeds)
        {
          CHK_seeds;
          o->seeds[k].y = pair->value.d;
          LOG_TRACE ("HATCH.seeds[%d] = (%f, %f) [2RD 10]\n", k, o->seeds[k].x,
                     pair->value.d);
        }
      else if (pair->code == 330 && next_330_boundary_handles && j >= 0
               && j < (int)o->num_paths && o->paths[j].num_boundary_handles
               && (hdl_idx + 1) < (int)o->paths[j].num_boundary_handles)
        {
          BITCODE_H ref
              = dwg_add_handleref (obj->parent, 4, pair->value.h, obj);
          CHK_paths;
          hdl_idx++;
          // allocated once with the final count of the 97, guarded above
          if (!o->paths[j].boundary_handles)
            o->paths[j].boundary_handles = (BITCODE_H *)xcalloc (
                o->paths[j].num_boundary_handles, sizeof (BITCODE_H));
          LOG_TRACE ("HATCH.paths[%d].num_boundary_handles = %u\n", j,
                     (unsigned)o->paths[j].num_boundary_handles);
          if (!o->paths[j].boundary_handles)
            {
              o->paths[j].num_boundary_handles = 0;
              LOG_ERROR ("! HATCH.paths[%d].boundary_handles", j);
              dxf_free_pair (pair);
              return NULL;
            }
          o->paths[j].boundary_handles[hdl_idx] = ref;
          LOG_TRACE ("HATCH.paths[%d].boundary_handles[%d] = " FORMAT_REF
                     " [H 330]\n",
                     j, hdl_idx, ARGS_REF (ref));
        }
      else if (pair->code == 453)
        {
          HATCH_ONCE (o->colors);
          o->num_colors = pair->value.u;
          LOG_TRACE ("HATCH.num_colors = %u [BL 453]\n", pair->value.u);
          if (pair->value.u)
            {
              o->colors = (Dwg_HATCH_Color *)xcalloc (
                  pair->value.u, sizeof (Dwg_HATCH_Color));
              if (!o->colors)
                {
                  o->num_colors = 0;
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
          j = -1;
        }
      else if (pair->code == 463 && o->num_colors)
        {
          j++;
          if (!o->colors || j < 0 || j >= (int)o->num_colors)
            {
              LOG_ERROR ("HATCH.colors DXF %hd", pair->code);
              dxf_free_pair (pair);
              return NULL;
            }
          assert (j >= 0);
          assert (j < (int)o->num_colors);
          o->colors[j].shift_value = pair->value.d;
          LOG_TRACE ("HATCH.colors[%d].shift_value = %f [BD 463]\n", j,
                     pair->value.d);
        }
      else if (pair->code == 63 && o->num_colors)
        {
          if (!o->colors || j < 0 || j >= (int)o->num_colors)
            {
              LOG_ERROR ("HATCH.colors DXF %hd", pair->code);
              dxf_free_pair (pair);
              return NULL;
            }
          assert (j < (int)o->num_colors);
          dxf_set_CMC_index (&o->colors[j].color, pair->value.i);
          LOG_TRACE ("HATCH.colors[%d].color.index = %u [CMC 63]\n", j,
                     pair->value.i);
        }
      else if (pair->code == 421 && o->num_colors)
        {
          if (!o->colors || j < 0 || j >= (int)o->num_colors)
            {
              LOG_ERROR ("HATCH.colors DXF %hd", pair->code);
              dxf_free_pair (pair);
              return NULL;
            }
          assert (j >= 0);
          assert (j < (int)o->num_colors);
          dxf_set_CMC_rgb (&o->colors[j].color, pair->value.u);
          LOG_TRACE ("HATCH.colors[%d].color.rgb = %08X [CMC 421]\n", j,
                     pair->value.u);
        }
      else if (pair->code == 431 && o->num_colors)
        {
          if (!o->colors || j < 0 || j >= (int)o->num_colors)
            {
              LOG_ERROR ("HATCH.colors DXF %hd", pair->code);
              dxf_free_pair (pair);
              return NULL;
            }
          assert (j >= 0);
          assert (j < (int)o->num_colors);
          dxf_set_CMC_name (obj->parent, &o->colors[j].color,
                            pair->value.s.ptr);
          LOG_TRACE ("HATCH.colors[%d].color.name = %s [CMC 431]\n", j,
                     pair->value.s.ptr);
        }
      else if (pair->code == 470)
        {
          DXF_SET_T (obj->parent, pair->value.s.ptr,
                     dwg_dynapi_entity_set_value, o, "HATCH", "gradient_name");
          LOG_TRACE ("HATCH.gradient_name = %s [T 470]\n", pair->value.s.ptr);
        }
      else if (pair->code == 450)
        {
          o->is_gradient_fill = pair->value.u;
          LOG_TRACE ("HATCH.is_gradient_fill = %u [BL 450]\n", pair->value.u);
        }
      else if (pair->code == 451)
        {
          o->reserved = pair->value.u;
          LOG_TRACE ("HATCH.reserved = %u [BL 451]\n", pair->value.u);
        }
      else if (pair->code == 460)
        {
          // already in radians, unlike the 52 and 53
          o->gradient_angle = pair->value.d;
          LOG_TRACE ("HATCH.gradient_angle = %f [BD 460]\n", pair->value.d);
        }
      else if (pair->code == 461)
        {
          o->gradient_shift = pair->value.d;
          LOG_TRACE ("HATCH.gradient_shift = %f [BD 461]\n", pair->value.d);
        }
      else if (pair->code == 452)
        {
          o->single_color_gradient = pair->value.u;
          LOG_TRACE ("HATCH.single_color_gradient = %u [BL 452]\n",
                     pair->value.u);
        }
      else if (pair->code == 462)
        {
          o->gradient_tint = pair->value.d;
          LOG_TRACE ("HATCH.gradient_tint = %f [BD 462]\n", pair->value.d);
        }
      else if (pair->code >= 1000 && pair->code < 1999)
        {
          add_eed (obj, "HATCH", pair);
        }
      else
        {
        unknown_HATCH:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "HATCH");
        }
    }
  return pair;
}
#  undef HATCH_ONCE
#  undef CHK_paths
#  undef CHK_polyline_paths
#  undef CHK_deflines
#  undef CHK_seeds

/* The MPOLYGON from its 91 on: the polyline loops, the pattern, the
   degenerate loops and the gradient. The loops start with the 92 as ODA
   writes them, or with the 73 without it. Returns the pair with code 0. */
static Dxf_Pair *
add_MPOLYGON (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
              Dxf_Pair *restrict pair)
{
  Dwg_Entity_MPOLYGON *o = obj->tio.entity->tio.MPOLYGON;
  Dwg_MPOLYGON_Loop *loops = NULL; // the current list
  BITCODE_BL num_loops = 0;
  Dwg_MPOLYGON_Loop *lp = NULL; // the current loop
  int j = -1;                   // its index
  int k = -1;                   // the current vertex or dash
  int have_92 = 0;              // the 92 started this loop
  int c = -1;                   // the current gradient color

  // a repeated count would overwrite its array
#  define MPOLYGON_ONCE(ptr)                                                  \
    if (ptr)                                                                  \
      {                                                                       \
        LOG_ERROR ("Repeated MPOLYGON %s", #ptr);                             \
        goto error;                                                           \
      }
  // each list element needs a pair at least
#  define MPOLYGON_COUNT(n)                                                   \
    if (dat->byte >= dat->size || (n) > dat->size - dat->byte)                \
      {                                                                       \
        LOG_ERROR ("Invalid MPOLYGON count %u [%d]", (unsigned)(n),          \
                   pair->code);                                               \
        goto error;                                                           \
      }

  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 91:
        case 99:
          {
            const BITCODE_BL n = pair->value.u;
            MPOLYGON_COUNT (n);
            if (pair->code == 91)
              {
                MPOLYGON_ONCE (o->loops);
              }
            else
              {
                MPOLYGON_ONCE (o->degenerate_loops);
              }
            loops = n ? (Dwg_MPOLYGON_Loop *)xcalloc (
                            n, sizeof (Dwg_MPOLYGON_Loop))
                      : NULL;
            if (n && !loops)
              goto error;
            if (pair->code == 91)
              {
                o->num_loops = n;
                o->loops = loops;
              }
            else
              {
                o->num_degenerate_loops = n;
                o->degenerate_loops = loops;
              }
            num_loops = n;
            for (BITCODE_BL i = 0; i < n; i++)
              loops[i].parent = o;
            lp = NULL;
            j = -1;
            have_92 = 0;
            LOG_TRACE ("MPOLYGON.num_%sloops = %u [BL %d]\n",
                       pair->code == 99 ? "degenerate_" : "", n, pair->code);
          }
          break;
        case 92: // the path type, not stored
        case 73:
          if (pair->code == 73 && have_92)
            have_92 = 0; // the 92 started this loop already
          else
            {
              if (j + 1 >= (int)num_loops)
                {
                  LOG_ERROR ("Too many MPOLYGON loops %d", j + 2);
                  goto error;
                }
              lp = &loops[++j];
              k = -1;
              have_92 = pair->code == 92;
            }
          if (pair->code == 73)
            {
              lp->closed = pair->value.i ? 1 : 0;
              LOG_TRACE ("MPOLYGON.loops[%d].closed = %d [B 73]\n", j,
                         lp->closed);
            }
          break;
        case 74:
          if (!lp)
            goto unknown;
          lp->unknown_b74 = pair->value.i ? 1 : 0;
          LOG_TRACE ("MPOLYGON.loops[%d].unknown_b74 = %d [B 74]\n", j,
                     lp->unknown_b74);
          break;
        case 72:
          if (!lp)
            goto unknown;
          lp->bulges_present = pair->value.i ? 1 : 0;
          LOG_TRACE ("MPOLYGON.loops[%d].bulges_present = %d [B 72]\n", j,
                     lp->bulges_present);
          break;
        case 93:
          if (!lp)
            goto unknown;
          MPOLYGON_ONCE (lp->verts);
          MPOLYGON_COUNT (pair->value.u);
          lp->num_verts = pair->value.u;
          if (lp->num_verts)
            {
              lp->verts = (Dwg_MPOLYGON_Vertex *)xcalloc (
                  lp->num_verts, sizeof (Dwg_MPOLYGON_Vertex));
              if (!lp->verts)
                {
                  lp->num_verts = 0;
                  goto error;
                }
              for (BITCODE_BL i = 0; i < lp->num_verts; i++)
                lp->verts[i].parent = lp;
            }
          k = -1;
          LOG_TRACE ("MPOLYGON.loops[%d].num_verts = %u [BL 93]\n", j,
                     lp->num_verts);
          break;
        case 10:
          if (!lp || k + 1 >= (int)lp->num_verts)
            goto unknown;
          lp->verts[++k].point.x = pair->value.d;
          break;
        case 20:
          if (!lp || k < 0)
            goto unknown;
          lp->verts[k].point.y = pair->value.d;
          LOG_TRACE ("MPOLYGON.loops[%d].verts[%d].point = (%f, %f) [2RD "
                     "10]\n",
                     j, k, lp->verts[k].point.x, pair->value.d);
          break;
        case 42:
          if (!lp || k < 0)
            goto unknown;
          lp->verts[k].bulge = pair->value.d;
          LOG_TRACE ("MPOLYGON.loops[%d].verts[%d].bulge = %f [BD 42]\n", j, k,
                     pair->value.d);
          break;
        case 76:
          o->pattern_type = (BITCODE_BS)pair->value.i;
          LOG_TRACE ("MPOLYGON.pattern_type = %d [BS 76]\n", pair->value.i);
          break;
        case 52:
          o->angle = deg2rad (pair->value.d);
          LOG_TRACE ("MPOLYGON.angle = %f [BD 52]\n", o->angle);
          break;
        case 41:
          o->scale_spacing = pair->value.d;
          LOG_TRACE ("MPOLYGON.scale_spacing = %f [BD 41]\n", pair->value.d);
          break;
        case 77:
          o->double_flag = pair->value.i ? 1 : 0;
          LOG_TRACE ("MPOLYGON.double_flag = %d [B 77]\n", o->double_flag);
          break;
        case 78:
          MPOLYGON_ONCE (o->deflines);
          MPOLYGON_COUNT (pair->value.u);
          o->num_deflines = (BITCODE_BS)pair->value.u;
          if (o->num_deflines)
            {
              o->deflines = (Dwg_HATCH_DefLine *)xcalloc (
                  o->num_deflines, sizeof (Dwg_HATCH_DefLine));
              if (!o->deflines)
                {
                  o->num_deflines = 0;
                  goto error;
                }
            }
          j = -1;
          lp = NULL;
          LOG_TRACE ("MPOLYGON.num_deflines = %u [BS 78]\n", o->num_deflines);
          break;
        case 53:
          if (j + 1 >= (int)o->num_deflines)
            goto unknown;
          j++;
          k = -1;
          o->deflines[j].angle = deg2rad (pair->value.d);
          LOG_TRACE ("MPOLYGON.deflines[%d].angle = %f [BD 53]\n", j,
                     o->deflines[j].angle);
          break;
        case 43:
        case 44:
        case 45:
        case 46:
          if (!o->deflines || j < 0)
            goto unknown;
          if (pair->code == 43)
            o->deflines[j].pt0.x = pair->value.d;
          else if (pair->code == 44)
            o->deflines[j].pt0.y = pair->value.d;
          else if (pair->code == 45)
            o->deflines[j].offset.x = pair->value.d;
          else
            o->deflines[j].offset.y = pair->value.d;
          LOG_TRACE ("MPOLYGON.deflines[%d] = %f [BD %d]\n", j, pair->value.d,
                     pair->code);
          break;
        case 79:
          if (!o->deflines || j < 0)
            goto unknown;
          MPOLYGON_ONCE (o->deflines[j].dashes);
          MPOLYGON_COUNT (pair->value.u);
          o->deflines[j].num_dashes = (BITCODE_BS)pair->value.u;
          if (o->deflines[j].num_dashes)
            {
              o->deflines[j].dashes = (BITCODE_BD *)xcalloc (
                  o->deflines[j].num_dashes, sizeof (BITCODE_BD));
              if (!o->deflines[j].dashes)
                {
                  o->deflines[j].num_dashes = 0;
                  goto error;
                }
            }
          k = -1;
          LOG_TRACE ("MPOLYGON.deflines[%d].num_dashes = %u [BS 79]\n", j,
                     o->deflines[j].num_dashes);
          break;
        case 49:
          if (!o->deflines || j < 0 || k + 1 >= (int)o->deflines[j].num_dashes)
            goto unknown;
          o->deflines[j].dashes[++k] = pair->value.d;
          LOG_TRACE ("MPOLYGON.deflines[%d].dashes[%d] = %f [BD 49]\n", j, k,
                     pair->value.d);
          break;
        case 63: // the pattern color, or a gradient color after its 463
          if (c >= 0)
            dxf_set_CMC_index (&o->colors[c].color, pair->value.i);
          else
            dxf_set_CMC_index (&o->pattern_color, pair->value.i);
          LOG_TRACE ("MPOLYGON.%s.index = %d [CMC 63]\n",
                     c >= 0 ? "colors[].color" : "pattern_color",
                     pair->value.i);
          break;
        case 421:
          if (c >= 0)
            dxf_set_CMC_rgb (&o->colors[c].color, pair->value.u);
          else
            dxf_set_CMC_rgb (&o->pattern_color, pair->value.u);
          LOG_TRACE ("MPOLYGON.%s.rgb = %08X [CMC 421]\n",
                     c >= 0 ? "colors[].color" : "pattern_color",
                     pair->value.u);
          break;
        case 431:
          if (c >= 0)
            dxf_set_CMC_name (obj->parent, &o->colors[c].color,
                              pair->value.s.ptr);
          else
            dxf_set_CMC_name (obj->parent, &o->pattern_color,
                              pair->value.s.ptr);
          LOG_TRACE ("MPOLYGON.%s.name = %s [CMC 431]\n",
                     c >= 0 ? "colors[].color" : "pattern_color",
                     pair->value.s.ptr);
          break;
        case 11:
          o->offset_vector.x = pair->value.d;
          break;
        case 21:
          o->offset_vector.y = pair->value.d;
          LOG_TRACE ("MPOLYGON.offset_vector = (%f, %f) [2RD 11]\n",
                     o->offset_vector.x, pair->value.d);
          break;
        case 450:
          o->is_gradient_fill = pair->value.u;
          LOG_TRACE ("MPOLYGON.is_gradient_fill = %u [BL 450]\n",
                     pair->value.u);
          break;
        case 451:
          o->reserved = pair->value.u;
          LOG_TRACE ("MPOLYGON.reserved = %u [BL 451]\n", pair->value.u);
          break;
        case 452:
          o->single_color_gradient = pair->value.u;
          LOG_TRACE ("MPOLYGON.single_color_gradient = %u [BL 452]\n",
                     pair->value.u);
          break;
        case 453:
          MPOLYGON_ONCE (o->colors);
          MPOLYGON_COUNT (pair->value.u);
          o->num_colors = pair->value.u;
          if (o->num_colors)
            {
              o->colors = (Dwg_HATCH_Color *)xcalloc (
                  o->num_colors, sizeof (Dwg_HATCH_Color));
              if (!o->colors)
                {
                  o->num_colors = 0;
                  goto error;
                }
            }
          LOG_TRACE ("MPOLYGON.num_colors = %u [BL 453]\n", o->num_colors);
          break;
        case 460: // in radians, unlike the 52 and 53
          o->gradient_angle = pair->value.d;
          LOG_TRACE ("MPOLYGON.gradient_angle = %f [BD 460]\n",
                     o->gradient_angle);
          break;
        case 461:
          o->gradient_shift = pair->value.d;
          LOG_TRACE ("MPOLYGON.gradient_shift = %f [BD 461]\n", pair->value.d);
          break;
        case 462:
          o->gradient_tint = pair->value.d;
          LOG_TRACE ("MPOLYGON.gradient_tint = %f [BD 462]\n", pair->value.d);
          break;
        case 463:
          if (c + 1 >= (int)o->num_colors)
            goto unknown;
          o->colors[++c].shift_value = pair->value.d;
          LOG_TRACE ("MPOLYGON.colors[%d].shift_value = %f [BD 463]\n", c,
                     pair->value.d);
          break;
        case 470:
          DXF_SET_T (obj->parent, pair->value.s.ptr,
                     dwg_dynapi_entity_set_value, o, "MPOLYGON",
                     "gradient_name");
          LOG_TRACE ("MPOLYGON.gradient_name = %s [T 470]\n",
                     pair->value.s.ptr);
          c = -1; // a 63 after it is the pattern color again
          break;
        default:
          if (pair->code >= 1000 && pair->code < 1999)
            {
              add_eed (obj, "MPOLYGON", pair);
              break;
            }
        unknown:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "MPOLYGON");
          break;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
error:
  dxf_free_pair (pair);
  return NULL;
}
#  undef MPOLYGON_ONCE
#  undef MPOLYGON_COUNT

/* The AnnotContext of the MULTILEADER and of the MLEADEROBJECTCONTEXTDATA */
static Dwg_MLEADER_AnnotContext *
mleader_ctx (const Dwg_Object *restrict obj)
{
  if (obj->fixedtype == DWG_TYPE_MLEADEROBJECTCONTEXTDATA)
    return &obj->tio.object->tio.MLEADEROBJECTCONTEXTDATA->ctx;
  return &obj->tio.entity->tio.MULTILEADER->ctx;
}

static Dxf_Pair *
add_MULTILEADER_lines (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                       Dxf_Pair *restrict pair, Dwg_LEADER_Node *lnode)
{
  if (!lnode)
    {
      LOG_ERROR ("MULTILEADER_lines");
      dxf_free_pair (pair);
      return NULL;
    }
  if (pair->code == 304 && strEQc (pair->value.s.ptr, "LEADER_LINE{"))
    {
      int i = (int)lnode->num_lines, j = -1, k = -1, line_finished = 0;
      Dwg_LEADER_Line *lines = (Dwg_LEADER_Line *)realloc (
          lnode->lines, (lnode->num_lines + 1) * sizeof (Dwg_LEADER_Line));
      if (!lines)
        {
          LOG_ERROR ("MULTILEADER.node.lines");
          dxf_free_pair (pair);
          return NULL;
        }
      lnode->lines = lines;
      memset (&lines[i], 0, sizeof (Dwg_LEADER_Line));
      lnode->num_lines++;

      // lines and breaks
      while (pair->code != 305 && pair->code != 0)
        {
          Dwg_LEADER_Line *lline = &lnode->lines[i];
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          if (!pair)
            return NULL;
          switch (pair->code)
            {
            case 10:
              if (line_finished)
                {
                  Dwg_LEADER_Line *more = (Dwg_LEADER_Line *)realloc (
                      lnode->lines,
                      (lnode->num_lines + 1) * sizeof (Dwg_LEADER_Line));
                  if (!more)
                    {
                      LOG_ERROR ("MULTILEADER.node.lines");
                      dxf_free_pair (pair);
                      return NULL;
                    }
                  lnode->lines = more;
                  i = (int)lnode->num_lines++;
                  lline = &more[i];
                  memset (lline, 0, sizeof (*lline));
                  j = k = -1;
                  line_finished = 0;
                }
              {
                BITCODE_3BD *points = (BITCODE_3BD *)realloc (
                    lline->points, (lline->num_points + 1) * sizeof (*points));
                if (!points)
                  {
                    LOG_ERROR ("MULTILEADER.leaders[].lines[].points");
                    dxf_free_pair (pair);
                    return NULL;
                  }
                lline->points = points;
                j++;
                lline->num_points++;
                memset (&lline->points[j], 0, sizeof (BITCODE_3BD));
              }
              lline->points[j].x = pair->value.d;
              LOG_TRACE ("%s.leaders[].lines[%d].points[%d].x = %f [BD %d]\n",
                         obj->name, i, j, pair->value.d, pair->code);
              break;
            case 20:
#  define CHK_points                                                          \
    if (j < 0 || j >= (int)lline->num_points)                                 \
      {                                                                       \
        LOG_ERROR ("MULTILEADER wrong j %d points index", j);                 \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (j >= 0 && j < (int)lline->num_points)

#  define CHK_breaks                                                          \
    if (k < 0 || k >= (int)lline->num_breaks)                                 \
      {                                                                       \
        LOG_ERROR ("MULTILEADER wrong k %d breaks index", j);                 \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }                                                                       \
    assert (k >= 0 && k < (int)lline->num_breaks)

              CHK_points;
              lline->points[j].y = pair->value.d;
              LOG_TRACE ("%s.leaders[].lines[%d].points[%d].y = %f [BD %d]\n",
                         obj->name, i, j, pair->value.d, pair->code);
              break;
            case 30:
              CHK_points;
              lline->points[j].z = pair->value.d;
              LOG_TRACE ("%s.leaders[].lines[%d].points[%d].z = %f [BD %d]\n",
                         obj->name, i, j, pair->value.d, pair->code);
              break;
            case 11:
              CHK_points;
              {
                Dwg_LEADER_Break *breaks = (Dwg_LEADER_Break *)realloc (
                    lline->breaks, (k + 2) * sizeof (Dwg_LEADER_Break));
                if (!breaks)
                  {
                    LOG_ERROR ("MULTILEADER.leaders[].lines[].breaks");
                    dxf_free_pair (pair);
                    return NULL;
                  }
                lline->breaks = breaks;
              }
              k++;
              lline->num_breaks = k + 1;
              memset (&lline->breaks[k], 0, sizeof (Dwg_LEADER_Break));
              lline->breaks[k].start.x = pair->value.d;
              LOG_TRACE (
                  "%s.leaders[].lines[%d].breaks[%d].start.x = %f [3BD %d]\n",
                  obj->name, i, k, pair->value.d, pair->code);
              break;
            case 21:
              CHK_breaks;
              lline->breaks[k].start.y = pair->value.d;
              LOG_TRACE (
                  "%s.leaders[].lines[%d].breaks[%d].start.y = %f [3BD %d]\n",
                  obj->name, i, k, pair->value.d, pair->code);
              break;
            case 31:
              CHK_breaks;
              lline->breaks[k].start.z = pair->value.d;
              LOG_TRACE (
                  "%s.leaders[].lines[%d].breaks[%d].start.z = %f [3BD %d]\n",
                  obj->name, i, k, pair->value.d, pair->code);
              break;
            case 12:
              CHK_breaks;
              lline->breaks[k].end.x = pair->value.d;
              LOG_TRACE (
                  "%s.leaders[].lines[%d].breaks[%d].end.x = %f [3BD %d]\n",
                  obj->name, i, k, pair->value.d, pair->code);
              break;
            case 22:
              CHK_breaks;
              lline->breaks[k].end.y = pair->value.d;
              LOG_TRACE (
                  "%s.leaders[].lines[%d].breaks[%d].end.y = %f [3BD %d]\n",
                  obj->name, i, k, pair->value.d, pair->code);
              break;
            case 32:
              CHK_breaks;
              lline->breaks[k].end.z = pair->value.d;
              LOG_TRACE (
                  "%s.leaders[].lines[%d].breaks[%d].end.z = %f [3BD %d]\n",
                  obj->name, i, k, pair->value.d, pair->code);
              break;
            case 91:
              lline->line_index = pair->value.u;
              line_finished = 1;
              LOG_TRACE ("%s.leaders[].lines[%d].line_index = %u [BL %d]\n",
                         obj->name, i, pair->value.u, pair->code);
              break;
            case 170:
              lline->type = pair->value.i;
              LOG_TRACE ("%s.leaders[].lines[%d].line_index = %d [BS %d]\n",
                         obj->name, i, pair->value.i, pair->code);
              break;
            case 92:
              if (pair->value.u > 256)
                {
                  lline->color.index = 256;
                  lline->color.rgb = pair->value.u;
                  lline->color.method = pair->value.u >> 0x18;
                  LOG_TRACE (
                      "%s.leaders[].lines[%d].color.rgb = %08X [CMC %d]\n",
                      obj->name, i, pair->value.u, pair->code);
                }
              else
                {
                  dxf_set_CMC_index (&lline->color, pair->value.i);
                  LOG_TRACE (
                      "%s.leaders[].lines[%d].color.index = %d [CMC %d]\n",
                      obj->name, i, pair->value.i, pair->code);
                }
              break;
            case 171:
              // the raw value, as written by out_dxf (e.g. -2 byblock)
              lline->linewt = (BITCODE_BLd)(int16_t)pair->value.i;
              LOG_TRACE ("%s.leaders[].lines[%d].linewt = %d [BL %d]\n",
                         obj->name, i, lline->linewt, pair->code);
              break;
            case 40:
              lline->arrow_size = pair->value.d;
              LOG_TRACE ("%s.leaders[].lines[%d].arrow_size = %f [BD %d]\n",
                         obj->name, i, pair->value.d, pair->code);
              break;
            case 340:
              lline->ltype
                  = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
              LOG_TRACE ("%s.leaders[].lines[%d].ltype = " FORMAT_REF
                         " [H %d]\n",
                         obj->name, i, ARGS_REF (lline->ltype), pair->code);
              break;
            case 341:
              lline->arrow_handle
                  = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
              LOG_TRACE ("%s.leaders[].lines[%d].arrow_handle = " FORMAT_REF
                         " [H %d]\n",
                         obj->name, i, ARGS_REF (lline->arrow_handle),
                         pair->code);
              break;
            case 93:
              lline->flags = pair->value.i;
              LOG_TRACE ("%s.leaders[].lines[%d].flags = %d [BL %d]\n",
                         obj->name, i, pair->value.i, pair->code);
              break;
            case 271:
              lnode->attach_dir = pair->value.i;
              LOG_TRACE ("%s.leaders[].attach_dir = %d [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 305: // end
              break;
            default:
              LOG_ERROR (
                  "Unknown DXF code %d for MULTILEADER.leaders[].lines[%d]",
                  pair->code, i);
              return pair;
            }
        }
    }
  if (!lnode->num_lines)
    {
      free (lnode->lines);
      lnode->lines = NULL;
    }
  return pair;
}

#  undef CHK_points
#  undef CHK_breaks

static Dxf_Pair *
add_MULTILEADER_leaders (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                         Dxf_Pair *restrict pair)
{
  if (pair != NULL && pair->code == 302
      && strEQc (pair->value.s.ptr, "LEADER{"))
    {
      int i, j = -1;
      Dwg_MLEADER_AnnotContext *ctx = mleader_ctx (obj);
      i = (int)ctx->num_leaders - 1;
      while (pair != NULL && pair->code != 303 && pair->code != 0)
        {
          Dwg_LEADER_Node *lnode = i >= 0 ? &ctx->leaders[i] : NULL;
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          if (!pair)
            return NULL;
          if (!lnode && pair->code != 290 && pair->code != 304
              && pair->code != 303)
            {
              LOG_ERROR ("Missing MULTILEADER.LEADER{ 290 start");
              return pair;
            }
          switch (pair->code)
            {
            case 290:
              i++;
              ctx->num_leaders = i + 1;
              LOG_TRACE ("%s.ctx.num_leaders = %d\n", obj->name, i + 1);
              ctx->leaders = (Dwg_LEADER_Node *)realloc (
                  ctx->leaders, (i + 1) * sizeof (Dwg_LEADER_Node));
              if (!ctx->leaders)
                return NULL;
              memset (&ctx->leaders[i], 0, sizeof (Dwg_LEADER_Node));
              j = -1; // the breaks of this leader node
              ctx->leaders[i].has_lastleaderlinepoint = pair->value.i;
              LOG_TRACE (
                  "%s.ctx.leaders[%d].has_lastleaderlinepoint = %d [B %d]\n",
                  obj->name, i, pair->value.i, pair->code);
              break;
            case 291:
              lnode->has_dogleg = pair->value.i;
              LOG_TRACE ("%s.ctx.leaders[%d].has_dogleg = %d [B %d]\n",
                         obj->name, i, pair->value.i, pair->code);
              break;
            case 90:
              lnode->branch_index = pair->value.u;
              LOG_TRACE ("%s.ctx.leaders[%d].branch_index = %u [BL %d]\n",
                         obj->name, i, pair->value.u, pair->code);
              break;
            case 271:
              lnode->attach_dir = pair->value.i;
              LOG_TRACE ("%s.ctx.leaders[%d].branch_index = %d [BS %d]\n",
                         obj->name, i, pair->value.i, pair->code);
              break;
            case 40:
              lnode->dogleg_length = pair->value.d;
              LOG_TRACE ("%s.ctx.leaders[%d].dogleg_length = %f [BD %d]\n",
                         obj->name, i, pair->value.d, pair->code);
              break;
            case 10:
              lnode->lastleaderlinepoint.x = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.leaders[%d].lastleaderlinepoint.x = %f [3BD %d]\n",
                  obj->name, i, pair->value.d, pair->code);
              break;
            case 20:
              lnode->lastleaderlinepoint.y = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.leaders[%d].lastleaderlinepoint.y = %f [3BD %d]\n",
                  obj->name, i, pair->value.d, pair->code);
              break;
            case 30:
              lnode->lastleaderlinepoint.z = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.leaders[%d].lastleaderlinepoint.z = %f [BD %d]\n",
                  obj->name, i, pair->value.d, pair->code);
              break;
            case 11:
              if (lnode->has_dogleg)
                {
                  lnode->dogleg_vector.x = pair->value.d;
                  LOG_TRACE (
                      "%s.ctx.leaders[%d].dogleg_vector.x = %f [3BD %d]\n",
                      obj->name, i, pair->value.d, pair->code);
                }
              else
                {
                  Dwg_LEADER_Break *breaks;
                  j = (int)lnode->num_breaks;
                  breaks = (Dwg_LEADER_Break *)realloc (
                      lnode->breaks, (j + 1) * sizeof (Dwg_LEADER_Break));
                  if (!breaks)
                    return NULL;
                  lnode->breaks = breaks;
                  memset (&breaks[j], 0, sizeof (Dwg_LEADER_Break));
                  lnode->num_breaks = j + 1;
                  LOG_TRACE ("%s.leaders[%d].num_breaks = %d\n", obj->name, i,
                             j + 1);
                  lnode->breaks[j].start.x = pair->value.d;
                  LOG_TRACE (
                      "%s.ctx.leaders[%d].breaks[%d].start.x = %f [3BD %d]\n",
                      obj->name, i, j, pair->value.d, pair->code);
                }
              break;
            case 21:
              if (lnode->has_dogleg)
                {
                  lnode->dogleg_vector.y = pair->value.d;
                  LOG_TRACE (
                      "%s.ctx.leaders[%d].dogleg_vector.y = %f [3BD %d]\n",
                      obj->name, i, pair->value.d, pair->code);
                }
              else
                {
#  define CHK_breaks                                                          \
    if (j < 0 || j >= (int)lnode->num_breaks)                                 \
      return NULL;                                                            \
    assert (j >= 0 && j < (int)lnode->num_breaks)

                  CHK_breaks;
                  lnode->breaks[j].start.y = pair->value.d;
                  LOG_TRACE (
                      "%s.ctx.leaders[%d].breaks[%d].start.y = %f [3BD %d]\n",
                      obj->name, i, j, pair->value.d, pair->code);
                }
              break;
            case 31:
              if (lnode->has_dogleg)
                {
                  lnode->dogleg_vector.z = pair->value.d;
                  LOG_TRACE (
                      "%s.ctx.leaders[%d].dogleg_vector.z = %f [3BD %d]\n",
                      obj->name, i, pair->value.d, pair->code);
                }
              else
                {
                  CHK_breaks;
                  lnode->breaks[j].start.z = pair->value.d;
                  LOG_TRACE (
                      "%s.ctx.leaders[%d].breaks[%d].start.z = %f [3BD %d]\n",
                      obj->name, i, j, pair->value.d, pair->code);
                }
              break;
            case 12:
              CHK_breaks;
              lnode->breaks[j].end.x = pair->value.d;
              LOG_TRACE ("%s.ctx.leaders[%d].breaks[%d].end.x = %f [3BD %d]\n",
                         obj->name, i, j, pair->value.d, pair->code);
              break;
            case 22:
              CHK_breaks;
              lnode->breaks[j].end.y = pair->value.d;
              LOG_TRACE ("%s.ctx.leaders[%d].breaks[%d].end.y = %f [3BD %d]\n",
                         obj->name, i, j, pair->value.d, pair->code);
              break;
            case 32:
              CHK_breaks;
              lnode->breaks[j].end.z = pair->value.d;
              LOG_TRACE ("%s.ctx.leaders[%d].breaks[%d].end.z = %f [3BD %d]\n",
                         obj->name, i, j, pair->value.d, pair->code);
              break;
            case 304:
              if (strEQc (pair->value.s.ptr, "LEADER_LINE{"))
                pair = add_MULTILEADER_lines (obj, dat, pair, lnode);
              break;
            case 303: // end
              break;
            default:
              LOG_ERROR ("Unknown DXF code %d for MULTILEADER.leaders[]",
                         pair->code);
              return pair;
            }
        }
    }
  return pair;
}
#  undef CHK_breaks

static Dxf_Pair *
add_MULTILEADER (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                 Dxf_Pair *restrict pair)
{
  int i = -1, j = -1;

  // the MLEADEROBJECTCONTEXTDATA has no CONTEXT_DATA{ wrapper
  if ((pair->code == 300 && strEQc (pair->value.s.ptr, "CONTEXT_DATA{"))
      || obj->fixedtype == DWG_TYPE_MLEADEROBJECTCONTEXTDATA)
    {
      // const Dwg_DYNAPI_field *fields
      // = dwg_dynapi_subclass_fields ("MLEADER_AnnotContext");
      Dwg_MLEADER_AnnotContext *ctx = mleader_ctx (obj);
      while (pair != NULL && pair->code != 301 && pair->code != 0)
        {
          switch (pair->code)
            {
            case 300:
              break;
            case 40:
              ctx->scale_factor = pair->value.d;
              LOG_TRACE ("%s.ctx.scale = %f [BD %d]\n", obj->name,
                         pair->value.d, pair->code);
              break;
            case 10:
              ctx->content_base.x = pair->value.d;
              break;
            case 20:
              ctx->content_base.y = pair->value.d;
              break;
            case 30:
              ctx->content_base.z = pair->value.d;
              LOG_TRACE ("%s.ctx.content_base = (%f, %f, %f) [10 3BD]\n",
                         obj->name, ctx->content_base.x, ctx->content_base.y,
                         ctx->content_base.z);
              break;
            case 41:
              ctx->text_height = pair->value.d;
              LOG_TRACE ("%s.ctx.text_height = %f [BD %d]\n", obj->name,
                         pair->value.d, pair->code);
              break;
            case 140:
              ctx->arrow_size = pair->value.d;
              LOG_TRACE ("%s.ctx.arrow_size = %f [BD %d]\n", obj->name,
                         pair->value.d, pair->code);
              break;
            case 145:
              ctx->landing_gap = pair->value.d;
              LOG_TRACE ("%s.ctx.landing_gap = %f [BD %d]\n", obj->name,
                         pair->value.d, pair->code);
              break;
            case 174:
              ctx->text_left = pair->value.i;
              LOG_TRACE ("%s.ctx.text_left = %d [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 175:
              ctx->text_right = pair->value.i;
              LOG_TRACE ("%s.ctx.text_right = %d [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 176:
              ctx->text_angletype = pair->value.i;
              LOG_TRACE ("%s.ctx.text_angletype = %d [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 177:
              ctx->text_alignment = pair->value.i;
              LOG_TRACE ("%s.ctx.text_alignment = %d [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 290:
              // content is a union: never select txt while blk is, nor
              // deselect it once its fields may be set
              if (pair->value.i ? ctx->has_content_blk : ctx->has_content_txt)
                goto unknown_mleader;
              ctx->has_content_txt = pair->value.i;
              LOG_TRACE ("%s.ctx.has_content_txt = %d [B %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 302:
              if (strEQc (pair->value.s.ptr, "LEADER{"))
                pair = add_MULTILEADER_leaders (obj, dat, pair);
              break;
            case 304:
              if (ctx->has_content_txt)
                {
                  if (ctx->has_content_blk)
                    goto unknown_mleader;
                  free (ctx->content.txt.default_text); // a repeated 304
                  ctx->content.txt.default_text
                      = dxf_add_T (obj->parent, pair->value.s.ptr);
                  LOG_TRACE ("%s.ctx.content.txt.default_text = %s [%d T]\n",
                             obj->name, pair->value.s.ptr, pair->code);
                }
              break;
            case 340:
              if (ctx->has_content_txt)
                {
                  if (ctx->has_content_blk)
                    goto unknown_mleader;
                  ctx->content.txt.style
                      = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
                  LOG_TRACE ("%s.ctx.content.txt.style = " FORMAT_REF
                             " [%d H]\n",
                             obj->name, ARGS_REF (ctx->content.txt.style),
                             pair->code);
                }
              break;
            case 11:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.normal.x = pair->value.d;
              break;
            case 21:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.normal.y = pair->value.d;
              break;
            case 31:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.normal.z = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.normal = (%f, %f, %f) [11 3BD]\n",
                         obj->name, ctx->content.txt.normal.x,
                         ctx->content.txt.normal.y, ctx->content.txt.normal.z);
              break;
            case 12:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.location.x = pair->value.d;
              break;
            case 22:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.location.y = pair->value.d;
              break;
            case 32:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.location.z = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.content.txt.location = (%f, %f, %f) [12 3BD]\n",
                  obj->name, ctx->content.txt.location.x,
                  ctx->content.txt.location.y, ctx->content.txt.location.z);
              break;
            case 13:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.direction.x = pair->value.d;
              break;
            case 23:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.direction.y = pair->value.d;
              break;
            case 33:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.direction.z = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.content.txt.direction = (%f, %f, %f) [13 3BD]\n",
                  obj->name, ctx->content.txt.direction.x,
                  ctx->content.txt.direction.y, ctx->content.txt.direction.z);
              break;
            case 42:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.rotation = deg2rad (pair->value.d);
              LOG_TRACE ("%s.ctx.content.txt.rotation = %f [BD %d]\n",
                         obj->name, ctx->content.txt.rotation, pair->code);
              break;
            case 43:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.width = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.width = %f [BD %d]\n", obj->name,
                         pair->value.d, pair->code);
              break;
            case 44:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.height = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.height = %f [BD %d]\n", obj->name,
                         pair->value.d, pair->code);
              break;
            case 45:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.line_spacing_factor = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.content.txt.line_spacing_factor = %f [BD %d]\n",
                  obj->name, pair->value.d, pair->code);
              break;
            case 170:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.line_spacing_style = pair->value.i;
              LOG_TRACE (
                  "%s.ctx.content.txt.line_spacing_style = %d [BS %d]\n",
                  obj->name, pair->value.i, pair->code);
              break;
            case 171:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.alignment = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.alignment = %d [BS %d]\n",
                         obj->name, pair->value.i, pair->code);
              break;
            case 172:
              if (!ctx->has_content_txt)
                break;
              ctx->content.txt.flow = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.flow = %d [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 90:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              dxf_set_CMC_value (&ctx->content.txt.color, pair->value.u);
              LOG_TRACE ("%s.ctx.content.txt.color.rgb = 0x%08x [CMC %d]\n",
                         obj->name, pair->value.u, pair->code);
              break;
            case 91:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              dxf_set_CMC_value (&ctx->content.txt.bg_color, pair->value.u);
              LOG_TRACE ("%s.ctx.content.txt.bg_color.rgb = 0x%08x [CMC %d]\n",
                         obj->name, pair->value.u, pair->code);
              break;
            case 141:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.bg_scale = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.bg_scale = %f [BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 142:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.col_width = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.col_width = %f [BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 143:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.col_gutter = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.col_gutter = %f [BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 92:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.bg_transparency = pair->value.u;
              LOG_TRACE ("%s.ctx.content.txt.bg_transparency = %u [BL %d]\n",
                         obj->name, pair->value.u, pair->code);
              break;
            case 291:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.is_bg_fill = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.is_bg_fill = %i [B %d]\n",
                         obj->name, pair->value.i, pair->code);
              break;
            case 292:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.is_bg_mask_fill = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.is_bg_mask_fill = %i [B %d]\n",
                         obj->name, pair->value.i, pair->code);
              break;
            case 293:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.is_height_auto = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.is_height_auto = %i [B %d]\n",
                         obj->name, pair->value.i, pair->code);
              break;
            case 294:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.is_col_flow_reversed = pair->value.i;
              LOG_TRACE (
                  "%s.ctx.content.txt.is_col_flow_reversed = %i [B %d]\n",
                  obj->name, pair->value.i, pair->code);
              break;
            case 295:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.word_break = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.word_break = %i [B %d]\n",
                         obj->name, pair->value.i, pair->code);
              break;
            case 173:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              ctx->content.txt.col_type = pair->value.i;
              LOG_TRACE ("%s.ctx.content.txt.col_type = %d [BS %d]\n",
                         obj->name, pair->value.i, pair->code);
              break;
            case 144:
              if (!ctx->has_content_txt)
                goto unknown_mleader;
              i++;
              ctx->content.txt.num_col_sizes = i + 1;
              ctx->content.txt.col_sizes = (double *)realloc (
                  ctx->content.txt.col_sizes, (i + 1) * sizeof (double));
              ctx->content.txt.col_sizes[i] = pair->value.d;
              LOG_TRACE ("%s.ctx.content.txt.col_sizes[%d] = %f [BD %d]\n",
                         obj->name, i, pair->value.d, pair->code);
              break;
            case 296:
              // and the same for blk (296 0 follows txt content)
              if (pair->value.i ? ctx->has_content_txt : ctx->has_content_blk)
                goto unknown_mleader;
              ctx->has_content_blk = pair->value.i;
              LOG_TRACE ("%s.ctx.has_content_blk = %i [B %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 14: // has_block
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.normal.x = pair->value.d;
              LOG_TRACE ("%s.ctx.content.blk.normal.x = %f [3BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 24:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.normal.y = pair->value.d;
              LOG_TRACE ("%s.ctx.content.blk.normal.y = %f [3BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 34:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.normal.z = pair->value.d;
              LOG_TRACE ("%s.ctx.content.blk.normal.z = %f [3BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 341:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              // absolute, as in the DWG of the object
              ctx->content.blk.block_table = dwg_add_handleref (
                  obj->parent, 4, pair->value.h,
                  obj->fixedtype == DWG_TYPE_MLEADEROBJECTCONTEXTDATA ? NULL
                                                                      : obj);
              LOG_TRACE ("%s.ctx.content.blk.block_table = " FORMAT_REF
                         " [%d H]\n",
                         obj->name, ARGS_REF (ctx->content.blk.block_table),
                         pair->code);
              break;
            case 15:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.location.x = pair->value.d;
              break;
            case 25:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.location.y = pair->value.d;
              break;
            case 35:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.location.z = pair->value.d;
              LOG_TRACE (
                  "%s.ctx.content.blk.location = (%f, %f, %f) [3BD %d]\n",
                  obj->name, ctx->content.blk.location.x,
                  ctx->content.blk.location.y, ctx->content.blk.location.z,
                  pair->code);
              break;
            case 16: // has_block
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.scale.x = pair->value.d;
              break;
            case 26:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.scale.y = pair->value.d;
              break;
            case 36:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.scale.z = pair->value.d;
              LOG_TRACE ("%s.ctx.content.blk.scale = (%f, %f, %f) [3BD %d]\n",
                         obj->name, ctx->content.blk.scale.x,
                         ctx->content.blk.scale.y, ctx->content.blk.scale.z,
                         pair->code);
              break;
            case 46:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              ctx->content.blk.rotation = deg2rad (pair->value.d);
              LOG_TRACE ("%s.ctx.content.blk.rotation = %f [BD %d]\n",
                         obj->name, pair->value.d, pair->code);
              break;
            case 93:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              if (pair->value.u > 257)
                {
                  ctx->content.blk.color.index = 256;
                  ctx->content.blk.color.rgb = pair->value.u;
                  ctx->content.blk.color.method = pair->value.u >> 0x18;
                  LOG_TRACE (
                      "%s.leaders[].lines[%d].color.rgb = %08X [CMC %d]\n",
                      obj->name, i, pair->value.u, pair->code);
                }
              else
                {
                  dxf_set_CMC_index (&ctx->content.blk.color, pair->value.i);
                  LOG_TRACE (
                      "%s.leaders[].lines[%d].color.index = %d [CMC %d]\n",
                      obj->name, i, pair->value.i, pair->code);
                }
              break;
            case 47:
              if (!ctx->has_content_blk)
                goto unknown_mleader;
              j++;
              if (!j)
                {
                  ctx->content.blk.transform
                      = (double *)xcalloc (16, sizeof (double));
                  if (!ctx->content.blk.transform)
                    {
                      return NULL;
                    }
                }
              if (j >= 16)
                {
                  LOG_ERROR ("Too many %s.ctx.content.blk.transform[%d] "
                             "groups 47, max 16",
                             obj->name, j);
                  free (ctx->content.blk.transform);
                  ctx->content.blk.transform = NULL;
                  return NULL;
                }
              ctx->content.blk.transform[j] = pair->value.d;
              LOG_TRACE ("%s.ctx.content.blk.transform[%d] = %f [BD %d]\n",
                         obj->name, j, pair->value.d, pair->code);
              break;
            case 110:
              ctx->base.x = pair->value.d;
              break;
            case 120:
              ctx->base.y = pair->value.d;
              break;
            case 130:
              ctx->base.z = pair->value.d;
              LOG_TRACE ("%s.ctx.base = (%f, %f, %f) [3BD %d]\n", obj->name,
                         ctx->base.x, ctx->base.y, ctx->base.z, pair->code);
              break;
            case 111:
              ctx->base_dir.x = pair->value.d;
              break;
            case 121:
              ctx->base_dir.y = pair->value.d;
              break;
            case 131:
              ctx->base_dir.z = pair->value.d;
              LOG_TRACE ("%s.ctx.base = (%f, %f, %f) [3BD %d]\n", obj->name,
                         ctx->base_dir.x, ctx->base_dir.y, ctx->base_dir.z,
                         pair->code);
              break;
            case 112:
              ctx->base_vert.x = pair->value.d;
              break;
            case 122:
              ctx->base_vert.y = pair->value.d;
              break;
            case 132:
              ctx->base_vert.z = pair->value.d;
              LOG_TRACE ("%s.ctx.base = (%f, %f, %f) [3BD %d]\n", obj->name,
                         ctx->base_vert.x, ctx->base_vert.y, ctx->base_vert.z,
                         pair->code);
              break;
            case 297:
              ctx->is_normal_reversed = pair->value.i;
              LOG_TRACE ("%s.ctx.is_normal_reversed = %i [B %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 273:
              ctx->text_top = pair->value.i;
              LOG_TRACE ("%s.ctx.text_top = %i [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;
            case 272:
              ctx->text_bottom = pair->value.i;
              LOG_TRACE ("%s.ctx.text_bottom = %i [BS %d]\n", obj->name,
                         pair->value.i, pair->code);
              break;

            case 301: // end ctx
              return pair;
            default:
            unknown_mleader:
              LOG_ERROR ("Unknown DXF code %d for %s", pair->code,
                         "MULTILEADER");
            }
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
        }
    }
  return pair;
}

// returns with pair if not found, or NULL on error.
// For geomesh_pts (num 93, 13, 14) and geomesh_faces (num 96, 97-99), and
// for the layout of class version 1 (DXF until r2007): some fields have
// other codes, the mesh points are at 12 and 13, and the civil data follow
// the faces, from a marker at 3 to one at 4, with another 93 and 14.
static Dxf_Pair *
add_GEODATA (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
             Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_GEODATA *o = obj->tio.object->tio.GEODATA;
  int i = -1;
  int src = 13;       // the code of the source points
  bool civil = false; // in the civil data

// a field which only this layout has at this code, else search the field
#  define GEODATA_FIELD(cond, field, val, fmt)                                \
    if (!(cond))                                                              \
      return pair;                                                            \
    o->field = pair->value.val;                                               \
    LOG_TRACE ("%s." #field " = " fmt " [%d]\n", obj->name, pair->value.val,  \
               pair->code);                                                   \
    break
#  define CHK_geomesh_pts                                                     \
    if (i < 0 || i >= (int)o->num_geomesh_pts || !o->geomesh_pts)             \
      return NULL;                                                            \
    assert (i >= 0 && i < (int)o->num_geomesh_pts)

  while (pair != NULL)
    {
      const bool v1 = o->class_version == 1;
      switch (pair->code)
        {
        case 42:
          // Only class version 1 has it. Older versions wrote this layout
          // with the class version of the source, and the mesh points at
          // 13 and 14.
          if (!v1)
            {
              o->class_version = 1;
              o->ref_pt.x = o->unit_scale_horiz;
              o->ref_pt.y = o->unit_scale_vert;
            }
          GEODATA_FIELD (1, ref_pt.z, d, "%f");
        case 40:
          GEODATA_FIELD (v1, ref_pt.x, d, "%f");
        case 41:
          GEODATA_FIELD (v1, ref_pt.y, d, "%f");
        // the obs_pt, else the ref_pt. Not y and z of a ref_pt at 11, 12, 13
        case 11:
          if (v1)
            {
              GEODATA_FIELD (1, obs_pt.x, d, "%f");
            }
          GEODATA_FIELD (1, ref_pt.x, d, "%f");
        case 21:
          if (v1)
            {
              GEODATA_FIELD (1, obs_pt.y, d, "%f");
            }
          GEODATA_FIELD (1, ref_pt.y, d, "%f");
        case 31:
          if (v1)
            {
              GEODATA_FIELD (1, obs_pt.z, d, "%f");
            }
          GEODATA_FIELD (1, ref_pt.z, d, "%f");
        case 43:
          GEODATA_FIELD (1, scale_vec.x, d, "%f");
        case 44:
          GEODATA_FIELD (1, scale_vec.y, d, "%f");
        case 45:
          GEODATA_FIELD (1, scale_vec.z, d, "%f");
        case 46:
          GEODATA_FIELD (1, unit_scale_horiz, d, "%f");
        case 52:
          o->north_dir_angle_rad = deg2rad (pair->value.d);
          LOG_TRACE ("%s.north_dir_angle_rad = %f [BD 52]\n", obj->name,
                     o->north_dir_angle_rad);
          break;
        case 3:
          if (!pair->value.s.ptr
              || strNE (pair->value.s.ptr, "CIVIL3D_DATA_BEGIN"))
            return pair;
          civil = true;
          o->has_civil_data = 1;
          break;
        case 4:
          if (!civil)
            return pair;
          civil = false;
          break;
        case 292:
          GEODATA_FIELD (civil, obsolete_false, i, "%d");
        case 15:
          GEODATA_FIELD (civil, ref_pt2d.x, d, "%f");
        case 25:
          GEODATA_FIELD (civil, ref_pt2d.y, d, "%f");
        case 94:
          GEODATA_FIELD (civil, unknown2, u, "%u");
        case 293:
          GEODATA_FIELD (civil, unknown_b, i, "%d");
        case 16:
          GEODATA_FIELD (civil, zero1.x, d, "%f");
        case 26:
          GEODATA_FIELD (civil, zero1.y, d, "%f");
        case 17:
          GEODATA_FIELD (civil, zero2.x, d, "%f");
        case 27:
          GEODATA_FIELD (civil, zero2.y, d, "%f");
        case 54: // in degrees
          GEODATA_FIELD (civil, north_dir_angle_deg, d, "%f");
        case 140:
          GEODATA_FIELD (civil, north_dir_angle_rad, d, "%f");
        case 95:
          GEODATA_FIELD (civil, scale_est, u, "%u");
        case 141:
          GEODATA_FIELD (civil, user_scale_factor, d, "%f");
        case 294:
          GEODATA_FIELD (civil, do_sea_level_corr, i, "%d");
        case 142:
          GEODATA_FIELD (civil, sea_level_elev, d, "%f");
        case 143:
          GEODATA_FIELD (civil, coord_proj_radius, d, "%f");
        case 93:
          if (civil)
            {
              GEODATA_FIELD (1, unknown1, u, "%u");
            }
          i = -1;
          free_GEODATA_geomesh_pts (o);
          o->num_geomesh_pts = pair->value.u;
          o->geomesh_pts = (Dwg_GEODATA_meshpt *)xcalloc (
              pair->value.u, sizeof (Dwg_GEODATA_meshpt));
          if (!o->geomesh_pts && o->num_geomesh_pts)
            return NULL;
          LOG_TRACE ("%s.num_geomesh_pts = %u [BL %d]\n", obj->name,
                     pair->value.u, pair->code);
          break;
        case 96:
          i = -1;
          free_GEODATA_geomesh_faces (o);
          o->num_geomesh_faces = pair->value.u;
          o->geomesh_faces = (Dwg_GEODATA_meshface *)xcalloc (
              pair->value.u, sizeof (Dwg_GEODATA_meshface));
          if (!o->geomesh_faces && o->num_geomesh_faces)
            return NULL;
          LOG_TRACE ("%s.num_geomesh_faces = %u [BL %d]\n", obj->name,
                     pair->value.u, pair->code);
          break;
        case 12:
          if (!v1)
            {
              GEODATA_FIELD (1, north_dir.x, d, "%f");
            }
          src = 12;
          i++;
          CHK_geomesh_pts;
          o->geomesh_pts[i].source_pt.x = pair->value.d;
          break;
        case 22:
          if (!v1)
            {
              GEODATA_FIELD (1, north_dir.y, d, "%f");
            }
          CHK_geomesh_pts;
          o->geomesh_pts[i].source_pt.y = pair->value.d;
          LOG_TRACE ("%s.geomesh_pts[%d] = (%f, %f) [2RD %d]\n", obj->name, i,
                     o->geomesh_pts[i].source_pt.x, pair->value.d, 12);
          break;
        case 13:
          if (src == 12)
            {
              CHK_geomesh_pts;
              o->geomesh_pts[i].dest_pt.x = pair->value.d;
              break;
            }
          i++;
          CHK_geomesh_pts;
          o->geomesh_pts[i].source_pt.x = pair->value.d;
          break;
        case 23:
          CHK_geomesh_pts;
          if (src == 12)
            {
              o->geomesh_pts[i].dest_pt.y = pair->value.d;
              LOG_TRACE ("%s.geomesh_pts[%d].dest_pt = (%f, %f) [2RD %d]\n",
                         obj->name, i, o->geomesh_pts[i].dest_pt.x,
                         pair->value.d, 13);
              break;
            }
          o->geomesh_pts[i].source_pt.y = pair->value.d;
          LOG_TRACE ("%s.geomesh_pts[%d] = (%f, %f) [2RD %d]\n", obj->name, i,
                     o->geomesh_pts[i].source_pt.x, pair->value.d, 13);
          break;
        case 14:
          if (civil) // (y, x) of the ref_pt. also as 15
            {
              GEODATA_FIELD (1, ref_pt2d.x, d, "%f");
            }
          CHK_geomesh_pts;
          o->geomesh_pts[i].dest_pt.x = pair->value.d;
          break;
        case 24:
          if (civil)
            {
              GEODATA_FIELD (1, ref_pt2d.y, d, "%f");
            }
          CHK_geomesh_pts;
          o->geomesh_pts[i].dest_pt.y = pair->value.d;
          LOG_TRACE ("%s.geomesh_pts[%d].dest_pt = (%f, %f) [2RD %d]\n",
                     obj->name, i, o->geomesh_pts[i].dest_pt.x, pair->value.d,
                     14);
          break;
        case 97:
          i++;
#  define CHK_geomesh_faces                                                   \
    if (i < 0 || i >= (int)o->num_geomesh_faces || !o->geomesh_faces)         \
      return NULL;                                                            \
    assert (o->geomesh_faces);                                                \
    assert (i >= 0 && i < (int)o->num_geomesh_faces)

          CHK_geomesh_faces;
          o->geomesh_faces[i].face1 = pair->value.u;
          break;
        case 98:
          CHK_geomesh_faces;
          o->geomesh_faces[i].face2 = pair->value.u;
          break;
        case 99:
          CHK_geomesh_faces;
          o->geomesh_faces[i].face3 = pair->value.u;
          LOG_TRACE ("%s.geomesh_faces[%d] = (%u, %u, %u) [3*BL %d]\n",
                     obj->name, i, o->geomesh_faces[i].face1,
                     o->geomesh_faces[i].face2, pair->value.u, 97);
          break;
        case 0:
        default:
          return pair;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}
#  undef CHK_geomesh_pts
#  undef CHK_geomesh_faces
#  undef GEODATA_FIELD

// read the DATATABLE columns (92 type, 2 name) with the cells of the column,
// triggered on the first 92 within AcDbDataTable. A cell is 93 (long),
// 40 (double), 3 (string), 10, 20, 30 (point) or 360 (handle), by the type.
// Returns the pair which ends it.
static Dxf_Pair *
add_AcDbDataTable (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                   Dxf_Pair *restrict pair)
{
  Dwg_Object_DATATABLE *o = obj->tio.object->tio.DATATABLE;
  Dwg_Data *dwg = obj->parent;
  long c = -1;
  unsigned long r = 0;
  Dwg_DATATABLE_row *cell;

  if (o->cols || !o->num_cols || o->num_cols > 0xffff
      || (uint64_t)o->num_cols * o->num_rows > 0x1000000)
    return pair;
  o->cols = (Dwg_DATATABLE_column *)xcalloc (o->num_cols,
                                             sizeof (Dwg_DATATABLE_column));
  if (!o->cols)
    return pair;
  while (pair && pair->code != 0)
    {
      if (pair->code == 100)
        break;
      if (pair->code == 92)
        {
          if (++c >= (long)o->num_cols)
            break;
          o->cols[c].parent = o;
          o->cols[c].type = pair->value.u;
          o->cols[c].rows = o->num_rows
                                ? (Dwg_DATATABLE_row *)xcalloc (
                                      o->num_rows, sizeof (Dwg_DATATABLE_row))
                                : NULL;
          r = 0;
          LOG_TRACE ("%s.cols[%ld].type = %u [BL 92]\n", obj->name, c,
                     o->cols[c].type);
        }
      else if (c < 0)
        break;
      else if (pair->code == 2)
        {
          free (o->cols[c].text); // a repeated 2
          o->cols[c].text
              = dxf_add_T (dwg, pair->value.s.ptr ? pair->value.s.ptr : "");
          LOG_TRACE ("%s.cols[%ld].text = %s [T 2]\n", obj->name, c,
                     pair->value.s.ptr ? pair->value.s.ptr : "");
        }
      else if (!o->cols[c].rows)
        break;
      else
        {
          // a point is 3 pairs: the row advances with the z
          cell = r < o->num_rows ? &o->cols[c].rows[r] : NULL;
          if (!cell)
            break;
          cell->parent = &o->cols[c];
          switch (pair->code)
            {
            case 93:
              cell->value.data_long = pair->value.u;
              r++;
              break;
            case 40:
              cell->value.data_double = pair->value.d;
              r++;
              break;
            case 3:
              cell->value.data_string = dxf_add_T (
                  dwg, pair->value.s.ptr ? pair->value.s.ptr : "");
              r++;
              break;
            case 10:
              cell->value.data_3dpoint.x = pair->value.d;
              break;
            case 20:
              cell->value.data_3dpoint.y = pair->value.d;
              break;
            case 30:
              cell->value.data_3dpoint.z = pair->value.d;
              r++;
              break;
            case 360:
              cell->value.data_handle
                  = dwg_add_handleref (dwg, 3, pair->value.h, obj);
              r++;
              break;
            default:
              LOG_WARN ("Unhandled %s.cols[%ld] DXF code %d", obj->name, c,
                        pair->code);
              break;
            }
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

// returns with 0
// subclass for multiple objects.
// Only handle conflicts?, codes with multiple keys.
// 1, 309
// read the repeated TABLE cells (pre-R2010 AcDbTable) into o->cells.
// Triggered on the first cell type (171) within the AcDbTable subclass.
// Consumes the whole cell run; returns the pair that ends it (93/94/95/96,
// the next 100 subclass, or NULL if all cells were consumed).
static Dxf_Pair *
add_AcDbTableCells (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                    Dxf_Pair *restrict pair)
{
  Dwg_Entity_TABLE *o = obj->tio.entity->tio.TABLE;
  Dwg_Data *dwg = obj->parent;
  unsigned long i = 0;
  unsigned long num_cells = 0;
  int in_value = 0; // in the R2007+ CELL_VALUE block

  if (o->num_rows && o->num_cols)
    num_cells = (unsigned long)o->num_rows * o->num_cols;
  if (num_cells > 0 && !o->cells)
    {
      o->cells
          = (Dwg_TABLE_Cell *)xcalloc (num_cells, sizeof (Dwg_TABLE_Cell));
      if (!o->cells)
        return pair;
      o->num_cells = num_cells;
    }

  while (pair && pair->code != 0)
    {
      // end of the cell run: only the next subclass or entity ends it.
      // 93/94/95/96 are consumed by the generic loop as table-level
      // override flags before the cells, and 93/94/95/90 also occur inside
      // each cell's value block (301..304) and border data, so they must
      // NOT terminate the run.
      if (pair->code == 100)
        break;
      if (pair->code == 171)
        {
          if (i >= num_cells)
            break;
          o->cells[i].parent = o;
          o->cells[i].type = pair->value.u;
          LOG_TRACE ("%s.cells[%lu].type = %d [BS %d]\n", obj->name, i,
                     o->cells[i].type, pair->code);
          i++;
          in_value = 0;
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          continue;
        }
      if (i == 0)
        break;
      if (pair->code == 301 && pair->value.s.ptr
          && strEQc (pair->value.s.ptr, "CELL_VALUE"))
        in_value = 1;
      else if (pair->code == 304)
        in_value = 0;
      else if (in_value)
        {
          // the cell value: only its numbers and its text
          Dwg_TABLE_Cell *c = &o->cells[i - 1];
          switch (pair->code)
            {
            case 90:
              c->value.data_type = pair->value.u;
              break;
            case 91:
              c->value.data_long = pair->value.u;
              break;
            case 93:
              c->value.format_flags = pair->value.u;
              break;
            case 140:
              c->value.data_double = pair->value.d;
              break;
            case 1:
              free (c->text_value); // a repeated 1
              c->text_value = dxf_add_T (dwg, pair->value.s.ptr);
              break;
            case 302: // the formatted value
              if (bit_empty_T (c->text_value) && pair->value.s.ptr
                  && *pair->value.s.ptr)
                {
                  free (c->text_value);
                  c->text_value = dxf_add_T (dwg, pair->value.s.ptr);
                }
              break;
            default:
              break;
            }
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          continue;
        }
      {
        Dwg_TABLE_Cell *c = &o->cells[i - 1];
        switch (pair->code)
          {
          case 63:
          case 64:
          case 65:
          case 66:
          case 68:
          case 69:
            {
              // the cell override colors, by ACI
              Dwg_Color *color = pair->code == 63   ? &c->bg_color
                                 : pair->code == 64 ? &c->content_color
                                 : pair->code == 65 ? &c->right_grid_color
                                 : pair->code == 66 ? &c->bottom_grid_color
                                 : pair->code == 68 ? &c->left_grid_color
                                                    : &c->top_grid_color;
              const int index = pair->value.i;
              color->index = (BITCODE_BSd)index;
              color->method = index == 256   ? 0xc0
                              : index == 0   ? 0xc1
                              : index == 257 ? 0xc8
                                             : 0xc3;
              color->rgb = ((BITCODE_BL)color->method << 24)
                           | (color->method == 0xc3 ? (index & 0xff) : 0);
            }
            break;
          case 421:
          case 422:
          case 423:
          case 424:
            {
              // the truecolor of the 63, 64, 65, 66 colors
              Dwg_Color *color = pair->code == 421   ? &c->bg_color
                                 : pair->code == 422 ? &c->content_color
                                 : pair->code == 423 ? &c->right_grid_color
                                                     : &c->bottom_grid_color;
              color->method = 0xc2;
              color->rgb = 0xc2000000 | (pair->value.u & 0xffffff);
            }
            break;
          case 7:
            if (pair->value.s.ptr && *pair->value.s.ptr)
              {
                BITCODE_H ref = dxf_find_tablehandle_silent (
                    dwg, pair->value.s.ptr, "STYLE");
                if (ref)
                  c->text_style
                      = dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);
              }
            break;
          case 172:
            c->flags = pair->value.u;
            break;
          case 173:
            c->is_merged_value = pair->value.u;
            break;
          case 174:
            c->is_autofit_flag = pair->value.u;
            break;
          case 175:
            c->merged_width_flag = pair->value.u;
            break;
          case 176:
            c->merged_height_flag = pair->value.u;
            break;
          case 177: // pre-R2007: 16 bit signed
            c->cell_flag_override = pair->value.u & 0xffff;
            if (c->cell_flag_override)
              c->additional_data_flag = 1;
            break;
          case 178:
            c->virtual_edge_flag = pair->value.u;
            if (c->virtual_edge_flag)
              c->additional_data_flag = 1;
            break;
          case 91: // R2007+: 32 bit
            c->cell_flag_override = pair->value.u;
            if (c->cell_flag_override)
              c->additional_data_flag = 1;
            break;
          case 90:
          case 92:
          case 93:
          case 94:
          case 95:
          case 62:
          case 40:
          case 300:
          case 301:
          case 302:
          case 304:
          case 309:
            // cell value block (301..304) and border/grid data ride along;
            // not modelled individually, but must be consumed to stay in sync
            break;
          case 145:
            c->rotation = pair->value.d;
            break;
          case 140:
            c->text_height = pair->value.d;
            break;
          case 170:
            c->cell_alignment = pair->value.u;
            break;
          case 283:
            c->bg_fill_none = pair->value.u;
            break;
          case 279:
            c->top_grid_linewt = pair->value.u;
            break;
          case 289:
            c->top_visibility = pair->value.u;
            break;
          case 275:
            c->right_grid_linewt = pair->value.u;
            break;
          case 285:
            c->right_visibility = pair->value.u;
            break;
          case 276:
            c->bottom_grid_linewt = pair->value.u;
            break;
          case 286:
            c->bottom_visibility = pair->value.u;
            break;
          case 278:
            c->left_grid_linewt = pair->value.u;
            break;
          case 288:
            c->left_visibility = pair->value.u;
            break;
          case 344:
            c->text_style = dwg_add_handleref (dwg, 3, pair->value.h, NULL);
            break;
          case 340:
            c->block_handle = dwg_add_handleref (dwg, 3, pair->value.h, NULL);
            break;
          case 144:
            c->block_scale = pair->value.d;
            break;
          case 1:
            free (c->text_value); // a repeated 1
            c->text_value = dxf_add_T (dwg, pair->value.s.ptr);
            break;
          default:
            return pair;
          }
      }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

static Dxf_Pair *
add_CellStyle (Dwg_Object *restrict obj, Dwg_CellStyle *o, const char *key,
               Bit_Chain *restrict dat, Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  BITCODE_H hdl;
  enum
  {
    NONE,
    TABLEFORMAT,
    CONTENTFORMAT,
    CELLMARGIN,
    GRIDFORMAT,
    CELLSTYLE
  } mode;
  int i = -1, j = -1;
  int grid = -1;
  mode = NONE;

  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 0:
          break;
        case 1:
          if (strEQc (pair->value.s.ptr, "TABLEFORMAT_BEGIN"))
            mode = TABLEFORMAT;
          else if (strEQc (pair->value.s.ptr, "CONTENTFORMAT_BEGIN"))
            mode = CONTENTFORMAT;
          else if (strEQc (pair->value.s.ptr, "CELLMARGIN_BEGIN"))
            mode = CELLMARGIN;
          else if (strEQc (pair->value.s.ptr, "GRIDFORMAT_BEGIN"))
            mode = GRIDFORMAT;
          else if (strEQc (pair->value.s.ptr, "CELLSTYLE_BEGIN"))
            {
              dxf_free_pair (pair);
              return dxf_read_pair (dat);
            }
          else
            goto unknown_default;
          break;
        case 300:
          if (mode == CONTENTFORMAT)
            {
              free (o->content_format.value_format_string); // a repeated 300
              o->content_format.value_format_string
                  = dxf_add_T (obj->parent, pair->value.s.ptr);
              LOG_TRACE (
                  "%s.%s.content_format.value_format_string = \"%s\" [T %d]\n",
                  obj->name, key, pair->value.s.ptr, pair->code);
            }
          else if (mode == TABLEFORMAT)
            {
              if (!strEQc (pair->value.s.ptr, "CONTENTFORMAT"))
                goto unknown_default;
            }
          else if (mode == CELLSTYLE)
            return pair;
          else
            goto unknown_default;
          break;
        case 301:
          // ignore MARGIN
          if (!strEQc (pair->value.s.ptr, "MARGIN"))
            goto unknown_default;
          break;
        case 302:
          // ignore GRIDFORMAT
          if (!strEQc (pair->value.s.ptr, "GRIDFORMAT"))
            goto unknown_default;
          break;
        case 309:
          if (strEQc (pair->value.s.ptr, "TABLEFORMAT_END")
              || strEQc (pair->value.s.ptr, "CELLSTYLE_END"))
            {
              mode = NONE;
              // the table content reader continues with the next marker
              if (obj->fixedtype == DWG_TYPE_TABLECONTENT)
                {
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
          else if (strEQc (pair->value.s.ptr, "CONTENTFORMAT_END")
                   || strEQc (pair->value.s.ptr, "CELLMARGIN_END")
                   || strEQc (pair->value.s.ptr, "GRIDFORMAT_END"))
            mode = TABLEFORMAT;
          else
            goto unknown_default;
          break;
        case 90:
          if (mode == TABLEFORMAT)
            {
              o->type = pair->value.u;
              LOG_TRACE ("%s.%s.type = " FORMAT_BL " [BL %d]\n", obj->name,
                         key, pair->value.u, pair->code);
            }
          else if (mode == CONTENTFORMAT)
            {
              o->content_format.property_override_flags = pair->value.u;
              LOG_TRACE (
                  "%s.%s.content_format.property_override_flags = " FORMAT_BLx
                  " [BLx %d]\n",
                  obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].border_overrides = pair->value.u;
              LOG_TRACE ("%s.%s.borders[%d].border_overrides = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, grid, pair->value.u, pair->code);
            }
          else if (mode == CELLSTYLE)
            return pair;
          else if (mode == NONE)
            return pair;
          else
            goto unknown_default;
          break;
        case 91:
          if (mode == TABLEFORMAT)
            {
              o->property_override_flags = pair->value.u;
              LOG_TRACE ("%s.%s.property_override_flags = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == CONTENTFORMAT)
            {
              o->content_format.property_flags = pair->value.u;
              LOG_TRACE ("%s.%s.content_format.property_flags = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].border_type = pair->value.u;
              LOG_TRACE ("%s.%s.borders[%d].border_type = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, grid, pair->value.u, pair->code);
            }
          else if (mode == CELLSTYLE)
            return pair;
          else if (mode == NONE)
            return pair;
          else
            goto unknown_default;
          break;
        case 92:
          if (mode == TABLEFORMAT)
            {
              o->merge_flags = pair->value.u;
              LOG_TRACE ("%s.%s.merge_flags = " FORMAT_BLx " [BLx %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == CONTENTFORMAT)
            {
              o->content_format.value_data_type = pair->value.u;
              LOG_TRACE ("%s.%s.content_format.value_data_type = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].linewt = pair->value.i;
              LOG_TRACE ("%s.%s.borders[%d].linewt = %d [BSd %d]\n", obj->name,
                         key, grid, pair->value.i, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 93:
          if (mode == TABLEFORMAT)
            {
              o->content_layout = pair->value.u;
              LOG_TRACE ("%s.%s.content_layout = " FORMAT_BL " [BL %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == CONTENTFORMAT)
            {
              o->content_format.value_unit_type = pair->value.u;
              LOG_TRACE ("%s.%s.content_format.value_unit_type = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].visible = pair->value.i;
              LOG_TRACE ("%s.%s.borders[%d].visible = %d [BL %d]\n", obj->name,
                         key, grid, pair->value.i, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 94:
          if (mode == TABLEFORMAT)
            {
              if (!dxf_count_ok (dat, pair->value.u))
                {
                  LOG_ERROR ("Invalid %s.%s.num_borders %u", obj->name, key,
                             (unsigned)pair->value.u);
                  return NULL;
                }
              o->num_borders = pair->value.u;
              j = 0;
              LOG_TRACE ("%s.%s.num_borders = " FORMAT_BL " [BL %d]\n",
                         obj->name, key, pair->value.u, pair->code);
              free (o->borders); // a repeated 94
              o->borders = (Dwg_GridFormat *)xcalloc (o->num_borders,
                                                      sizeof (Dwg_GridFormat));
              if (!o->borders)
                {
                  o->num_borders = 0;
                  return NULL;
                }
            }
          else if (mode == CONTENTFORMAT)
            {
              o->content_format.cell_alignment = pair->value.u;
              LOG_TRACE ("%s.%s.content_format.cell_alignment = " FORMAT_BL
                         " [BL %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 95:
          if (mode == TABLEFORMAT)
            {
              grid++;
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].index_mask = pair->value.u;
              LOG_TRACE ("%s.%s.borders[%d].index_mask = " FORMAT_BLx
                         " [BLx %d]\n",
                         obj->name, key, grid, pair->value.u, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 62:
          if (mode == TABLEFORMAT)
            {
              dxf_set_CMC_index (&o->bg_color, pair->value.i);
              LOG_TRACE ("%s.%s.bg_color = %08x [CMTC %d]\n", obj->name, key,
                         o->bg_color.rgb, pair->code);
            }
          else if (mode == CONTENTFORMAT)
            {
              dxf_set_CMC_index (&o->content_format.content_color,
                                 pair->value.i);
              LOG_TRACE (
                  "%s.%s.content_format.content_color = %08x [CMTC %d]\n",
                  obj->name, key, o->content_format.content_color.rgb,
                  pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              dxf_set_CMC_index (&o->borders[grid].color, pair->value.i);
              LOG_TRACE ("%s.%s.borders[%d].color = %08x [CMTC %d]\n",
                         obj->name, key, grid, o->borders[grid].color.rgb,
                         pair->code);
            }
          else
            goto unknown_default;
          break;
        case 40:
          if (mode == CELLMARGIN)
            {
              i++;
              switch (i)
                {
                case 0:
                  o->vert_margin = pair->value.d;
                  LOG_TRACE ("%s.%s.vert_margin = %f [BD %d]\n", obj->name,
                             key, pair->value.d, pair->code);
                  break;
                case 1:
                  o->horiz_margin = pair->value.d;
                  LOG_TRACE ("%s.%s.horiz_margin = %f [BD %d]\n", obj->name,
                             key, pair->value.d, pair->code);
                  break;
                case 2:
                  o->bottom_margin = pair->value.d;
                  LOG_TRACE ("%s.%s.bottom_margin = %f [BD %d]\n", obj->name,
                             key, pair->value.d, pair->code);
                  break;
                case 3:
                  o->right_margin = pair->value.d;
                  LOG_TRACE ("%s.%s.right_margin = %f [BD %d]\n", obj->name,
                             key, pair->value.d, pair->code);
                  break;
                case 4:
                  o->margin_horiz_spacing = pair->value.d;
                  LOG_TRACE ("%s.%s.margin_horiz_spacing = %f [BD %d]\n",
                             obj->name, key, pair->value.d, pair->code);
                  break;
                case 5:
                  o->margin_vert_spacing = pair->value.d;
                  LOG_TRACE ("%s.%s.margin_vert_spacing = %f [BD %d]\n",
                             obj->name, key, pair->value.d, pair->code);
                  break;
                default:
                  LOG_ERROR ("Invalid CELLMARGIN 40 index %d", i);
                  goto unknown_default;
                }
            }
          else if (mode == CONTENTFORMAT)
            {
              o->content_format.rotation = pair->value.d;
              LOG_TRACE ("%s.%s.content_format.rotation = %f [BD %d]\n",
                         obj->name, key, pair->value.d, pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].double_line_spacing = pair->value.d;
              LOG_TRACE (
                  "%s.%s.borders[%d].double_line_spacing = %f [BD %d]\n",
                  obj->name, key, grid, pair->value.d, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 140:
          if (mode == CONTENTFORMAT)
            {
              o->content_format.block_scale = pair->value.d;
              LOG_TRACE ("%s.%s.content_format.block_scale = %f [BD %d]\n",
                         obj->name, key, pair->value.d, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 144:
          if (mode == CONTENTFORMAT)
            {
              o->content_format.text_height = pair->value.d;
              LOG_TRACE ("%s.%s.content_format.text_height = %f [BD %d]\n",
                         obj->name, key, pair->value.d, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 170:
          if (mode == TABLEFORMAT)
            {
              o->data_flags = pair->value.u;
              LOG_TRACE ("%s.%s.data_flags = 0x%x [BSx %d]\n", obj->name, key,
                         pair->value.u, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 171:
          if (mode == TABLEFORMAT)
            {
              o->margin_override_flags = pair->value.u;
              LOG_TRACE ("%s.%s.margin_override_flags = 0x%x [BSx %d]\n",
                         obj->name, key, pair->value.u, pair->code);
            }
          else
            goto unknown_default;
          break;
        case 340:
          if (mode == CONTENTFORMAT)
            {
              o->content_format.text_style
                  = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
              LOG_TRACE ("%s.%s.content_format.text_style = " FORMAT_REF
                         " [H 5 %d]\n",
                         obj->name, key,
                         ARGS_REF (o->content_format.text_style), pair->code);
            }
          else if (mode == GRIDFORMAT)
            {
              if (grid < 0 || grid >= (int)o->num_borders)
                return NULL;
              o->borders[grid].ltype
                  = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
              LOG_TRACE ("%s.%s.borders[%d].ltype = " FORMAT_REF " [H 5 %d]\n",
                         obj->name, key, grid,
                         ARGS_REF (o->borders[grid].ltype), pair->code);
            }
          else
            goto unknown_default;
          break;
        default:
        unknown_default:
          LOG_ERROR ("Unknown DXF code %d for %s.%s", pair->code, obj->name,
                     key);
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

// returns with 0
// The rowstyle's six borders are named struct members, in the order used by
// the DXF border codes (top, horizontal-inside, bottom, left, vertical-inside,
// right).
static Dwg_TABLESTYLE_border *
tablestyle_rowstyle_border (Dwg_TABLESTYLE_rowstyle *restrict rs, int j)
{
  switch (j)
    {
    case 0:
      return &rs->top_border;
    case 1:
      return &rs->hor_border;
    case 2:
      return &rs->bot_border;
    case 3:
      return &rs->left_border;
    case 4:
      return &rs->vert_border;
    case 5:
      return &rs->right_border;
    default:
      return NULL;
    }
}

static Dxf_Pair *
add_TABLESTYLE (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_TABLESTYLE *o = obj->tio.object->tio.TABLESTYLE;
  BITCODE_H hdl;
  int i = -1, j;
  // pointers into the three embedded rowstyles, so writes persist. DXF order
  // matches the spec: data (0), title (1), header (2).
  Dwg_TABLESTYLE_rowstyle *rowstyles[3]
      = { &o->data_rowstyle, &o->title_rowstyle, &o->header_rowstyle };
  Dwg_TABLESTYLE_border *border;

#  define CHK_rowstyles                                                       \
    if (i < 0 || i >= 3)                                                      \
      {                                                                       \
        dxf_free_pair (pair);                                                 \
        return NULL;                                                          \
      }

  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 0:
          break;
        case 7:
          i++;
          CHK_rowstyles;
          hdl = find_tablehandle (dwg, pair);
          if (!hdl)
            {
              dxf_free_pair (pair);
              return NULL;
            }
          rowstyles[i]->text_style = hdl;
          LOG_TRACE ("%s.rowstyles[%d].text_style = " FORMAT_REF " [H %d]\n",
                     obj->name, i, ARGS_REF (hdl), pair->code);
          break;
        case 140:
          CHK_rowstyles;
          rowstyles[i]->text_height = pair->value.d;
          LOG_TRACE ("%s.rowstyles[%d].text_height = %f [BD %d]\n", obj->name,
                     i, pair->value.d, pair->code);
          break;
        case 170:
          CHK_rowstyles;
          rowstyles[i]->text_alignment = pair->value.i;
          LOG_TRACE ("%s.rowstyles[%d].text_alignment = " FORMAT_BS
                     " [BS %d]\n",
                     obj->name, i, rowstyles[i]->text_alignment, pair->code);
          break;
        case 62:
          CHK_rowstyles;
          dxf_set_CMC_index (&rowstyles[i]->text_color, pair->value.i);
          LOG_TRACE ("%s.rowstyles[%d].text_color.index = %d [CMC %d]\n",
                     obj->name, i, pair->value.i, pair->code);
          break;
        case 63:
          CHK_rowstyles;
          dxf_set_CMC_index (&rowstyles[i]->fill_color, pair->value.i);
          LOG_TRACE ("%s.rowstyles[%d].fill_color.index = %d [CMC %d]\n",
                     obj->name, i, pair->value.i, pair->code);
          break;
        case 283:
          CHK_rowstyles;
          rowstyles[i]->has_bgcolor = pair->value.i;
          LOG_TRACE ("%s.rowstyles[%d].has_bgcolor = %d [B %d]\n", obj->name,
                     i, pair->value.i, pair->code);
          break;
        case 90:
          CHK_rowstyles;
          rowstyles[i]->data_type = pair->value.i;
          LOG_TRACE ("%s.rowstyles[%d].data_type = %d [BL %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          break;
        case 91:
          CHK_rowstyles;
          rowstyles[i]->unit_type = pair->value.i;
          LOG_TRACE ("%s.rowstyles[%d].unit_type = %d [BL %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          break;
        case 1:
          CHK_rowstyles;
          free (rowstyles[i]->format_string); // a repeated 1
          rowstyles[i]->format_string = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.rowstyles[%d].format_string = %s [T %d]\n", obj->name,
                     i, pair->value.s.ptr, pair->code);
          break;
        case 274:
        case 275:
        case 276:
        case 277:
        case 278:
        case 279:
          CHK_rowstyles;
          j = pair->code - 274;
          border = tablestyle_rowstyle_border (rowstyles[i], j);
          border->linewt
              = (int16_t)pair->value.i; // raw: -2 ByBlock, -3 ByLayer
          LOG_TRACE ("%s.rowstyles[%d].borders[%d].linewt = " FORMAT_RSd
                     " [BSd %d]\n",
                     obj->name, i, j, border->linewt, pair->code);
          break;
        case 284:
        case 285:
        case 286:
        case 287:
        case 288:
        case 289:
          CHK_rowstyles;
          j = pair->code - 284;
          border = tablestyle_rowstyle_border (rowstyles[i], j);
          border->visible = pair->value.i;
          LOG_TRACE ("%s.rowstyles[%d].borders[%d].visible = %d [B %d]\n",
                     obj->name, i, j, pair->value.i, pair->code);
          break;
        case 64:
        case 65:
        case 66:
        case 67:
        case 68:
        case 69:
          CHK_rowstyles;
          j = pair->code - 64;
          border = tablestyle_rowstyle_border (rowstyles[i], j);
          dxf_set_CMC_index (&border->color, pair->value.i);
          LOG_TRACE (
              "%s.rowstyles[%d].borders[%d].color.index = %d [CMC %d]\n",
              obj->name, i, j, pair->value.i, pair->code);
          break;
        // true-color (RGB) counterparts of the 62..69 index colors, DXF
        // adds 358 to the index code (62->420, 63->421, 64..69->422..427)
        case 420:
          CHK_rowstyles;
          dxf_set_CMC_rgb (&rowstyles[i]->text_color, pair->value.u);
          LOG_TRACE ("%s.rowstyles[%d].text_color.rgb = %08X [CMC %d]\n",
                     obj->name, i, pair->value.u, pair->code);
          break;
        case 421:
          CHK_rowstyles;
          dxf_set_CMC_rgb (&rowstyles[i]->fill_color, pair->value.u);
          LOG_TRACE ("%s.rowstyles[%d].fill_color.rgb = %08X [CMC %d]\n",
                     obj->name, i, pair->value.u, pair->code);
          break;
        case 422:
        case 423:
        case 424:
        case 425:
        case 426:
        case 427:
          CHK_rowstyles;
          j = pair->code - 422;
          border = tablestyle_rowstyle_border (rowstyles[i], j);
          dxf_set_CMC_rgb (&border->color, pair->value.u);
          LOG_TRACE (
              "%s.rowstyles[%d].borders[%d].color.rgb = %08X [CMC %d]\n",
              obj->name, i, j, pair->value.u, pair->code);
          break;
        default:
          if (is_type_stable (obj->fixedtype))
            LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "TABLESTYLE");
          else
            LOG_WARN ("Unknown DXF code %d for %s", pair->code, "TABLESTYLE");
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
#  undef CHK_rowstyles
  return pair;
}

// returns with 0
static Dxf_Pair *
add_TABLEGEOMETRY_Cell (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                        Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_TABLEGEOMETRY *o = obj->tio.object->tio.TABLEGEOMETRY;
  BITCODE_H hdl;
  BITCODE_BL num_cells = o->num_cells;
  int i = -1, j = -1;

  if (num_cells < 1)
    {
      free_TABLEGEOMETRY_cells (o);
      return NULL;
    }
  // the spec limits these, and frees nothing above
  if (num_cells > 10000 || o->numrows > 5000 || o->numcols > 5000)
    {
      LOG_ERROR ("Invalid TABLEGEOMETRY num_cells %u, numrows %u, numcols %u",
                 num_cells, o->numrows, o->numcols);
      free_TABLEGEOMETRY_cells (o);
      o->num_cells = 0;
      return NULL;
    }

  free_TABLEGEOMETRY_cells (o);
  o->cells = (Dwg_TABLEGEOMETRY_Cell *)xcalloc (
      num_cells, sizeof (Dwg_TABLEGEOMETRY_Cell));
  if (!o->cells)
    {
      o->num_cells = 0;
      return NULL;
    }
  o->num_cells = num_cells;

  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 0:
          break;
        case 93:
          i++; // the first
#  define CHK_cells                                                           \
    if (i < 0 || i >= (int)num_cells || !o->cells)                            \
      return NULL;                                                            \
    assert (i >= 0 && i < (int)num_cells);                                    \
    assert (o->cells)

          CHK_cells;
          o->cells[i].geom_data_flag = pair->value.i;
          LOG_TRACE ("%s.cells[%d].geom_data_flag = " FORMAT_BL " [BL %d]\n",
                     obj->name, i, o->cells[i].geom_data_flag, pair->code);
          break;
        case 40:
          CHK_cells;
          o->cells[i].width_w_gap = pair->value.d;
          LOG_TRACE ("%s.cells[%d].width_w_gap = %f [BD %d]\n", obj->name, i,
                     pair->value.d, pair->code);
          break;
        case 41:
          CHK_cells;
          o->cells[i].height_w_gap = pair->value.d;
          LOG_TRACE ("%s.cells[%d].height_w_gap = %f [BD %d]\n", obj->name, i,
                     pair->value.d, pair->code);
          break;
        case 330:
          CHK_cells;
          hdl = find_tablehandle (dwg, pair);
          if (hdl)
            {
              if (hdl->handleref.code != 4) // turn the 5 into a 4
                o->cells[i].tablegeometry
                    = dwg_add_handleref (dwg, 4, hdl->handleref.value, NULL);
              else
                o->cells[i].tablegeometry = hdl;
            }
          else
            o->cells[i].tablegeometry = dwg_add_handleref (dwg, 4, 0, NULL);
          LOG_TRACE ("%s.cells[%d].tablegeometry = " FORMAT_REF " [H %d]\n",
                     obj->name, i, ARGS_REF (o->cells[i].tablegeometry),
                     pair->code);
          break;
        case 94:
          CHK_cells;
          free (o->cells[i].geometry);
          o->cells[i].geometry = NULL;
          if (pair->value.u > 10000)
            {
              LOG_ERROR ("Invalid TABLEGEOMETRY.cells[%d].num_geometry %u", i,
                         pair->value.u);
              o->cells[i].num_geometry = 0;
              return NULL;
            }
          o->cells[i].num_geometry = pair->value.i;
          LOG_TRACE ("%s.cells[%d].num_geometry = " FORMAT_BL " [BL %d]\n",
                     obj->name, i, o->cells[i].num_geometry, pair->code);
          o->cells[i].geometry = (Dwg_CellContentGeometry *)xcalloc (
              pair->value.i, sizeof (Dwg_CellContentGeometry));
          if (!o->cells[i].geometry)
            {
              o->cells[i].num_geometry = 0;
              return NULL;
            }
          j = -1;
          break;
        case 10:
          CHK_cells;
          j++;

#  define CHK_geometry                                                        \
    if (j < 0 || j >= (int)o->cells[i].num_geometry || !o->cells[i].geometry) \
      return NULL;                                                            \
    assert (j >= 0 && j < (int)o->cells[i].num_geometry);                     \
    assert (o->cells[i].geometry)

          CHK_geometry;
          o->cells[i].geometry[j].dist_top_left.x = pair->value.d;
          LOG_TRACE (
              "%s.cells[%d].geometry[%d].dist_top_left.x = %f [BD %d]\n",
              obj->name, i, j, pair->value.d, pair->code);
          break;
        case 20:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].dist_top_left.y = pair->value.d;
          break;
        case 30:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].dist_top_left.z = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].dist_top_left = ( %f, %f, %f) "
                     "[3BD 10]\n",
                     obj->name, i, j, o->cells[i].geometry[j].dist_top_left.x,
                     o->cells[i].geometry[j].dist_top_left.y, pair->value.d);
          break;
        case 11:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].dist_center.x = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].dist_center.x = %f [BD %d]\n",
                     obj->name, i, j, pair->value.d, pair->code);
          break;
        case 21:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].dist_center.y = pair->value.d;
          break;
        case 31:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].dist_center.z = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].dist_center = ( %f, %f, %f) "
                     "[3BD 10]\n",
                     obj->name, i, j, o->cells[i].geometry[j].dist_center.x,
                     o->cells[i].geometry[j].dist_center.y, pair->value.d);
          break;
        case 43:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].content_width = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].content_width = %f [BD %d]\n",
                     obj->name, i, j, pair->value.d, pair->code);
          break;
        case 44:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].content_height = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].content_height = %f [BD %d]\n",
                     obj->name, i, j, pair->value.d, pair->code);
          break;
        case 45:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].width = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].width = %f [BD %d]\n",
                     obj->name, i, j, pair->value.d, pair->code);
          break;
        case 46:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].height = pair->value.d;
          LOG_TRACE ("%s.cells[%d].geometry[%d].height = %f [BD %d]\n",
                     obj->name, i, j, pair->value.d, pair->code);
          break;
        case 95:
          CHK_cells;
          CHK_geometry;
          o->cells[i].geometry[j].flags = pair->value.i;
          LOG_TRACE ("%s.cells[%d].geometry[%d].flags = %d [BL %d]\n",
                     obj->name, i, j, pair->value.i, pair->code);
          break;
        default:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "TABLESTYLE");
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

#  undef CHK_cells
#  undef CHK_geometry

// starts with 1, 71 or 75. The 90/70 and the dimension 330 are handled
// before (generic fields and case 330).
static Dxf_Pair *
add_DIMASSOC (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
              Dxf_Pair *restrict pair)
{
  Dwg_Object_DIMASSOC *o = obj->tio.object->tio.DIMASSOC;
  Dwg_Data *dwg = obj->parent;
  int i = -1;
  o->ref = (Dwg_DIMASSOC_Ref *)xcalloc (6, sizeof (Dwg_DIMASSOC_Ref));
  if (!o->ref)
    {
      return NULL;
    }

  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 0:
          break;
        case 71: // rotated_type, once before the refs
          o->rotated_type = pair->value.i;
          LOG_TRACE ("%s.rotated_type = %d [RC %d]\n", obj->name,
                     pair->value.i, pair->code);
          break;
        case 1:
          if (strNE (pair->value.s.ptr, "AcDbOsnapPointRef"))
            {
              LOG_ERROR ("Invalid DIMASSOC subclass %s", pair->value.s.ptr);
              return pair;
            }
          // sequential fill: one slot per ref, companions included
          i++;
          if (i > 5)
            {
              LOG_ERROR ("Invalid DIMASSOC_Ref index %d", i);
              return pair;
            }
          o->ref[i].classname = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.ref[%d].classname = %s [T %d]\n", obj->name, i,
                     pair->value.s.ptr, pair->code);
          break;
        case 72:
          if (i < 0)
            break;
          o->ref[i].osnap_type = pair->value.i;
          LOG_TRACE ("%s.ref[%d].osnap_type = %d [RC %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          break;
        case 331:
          {
            BITCODE_BS n;
            if (i < 0)
              break;
            n = o->ref[i].num_xrefs;
            o->ref[i].xrefs = (BITCODE_H *)realloc (
                o->ref[i].xrefs, (n + 1) * sizeof (BITCODE_H));
            if (!o->ref[i].xrefs)
              return NULL;
            o->ref[i].xrefs[n]
                = dwg_add_handleref (dwg, 4, pair->value.h, obj);
            LOG_TRACE ("%s.ref[%d].xrefs[%d] = " FORMAT_REF " [H* %d]\n",
                       obj->name, i, n, ARGS_REF (o->ref[i].xrefs[n]),
                       pair->code);
            o->ref[i].num_xrefs++;
          }
          break;
        case 73:
          if (i < 0)
            break;
          o->ref[i].main_subent_type = pair->value.i;
          LOG_TRACE ("%s.ref[%d].main_subent_type = %d [BS %d]\n", obj->name,
                     i, pair->value.i, pair->code);
          break;
        case 91:
          if (i < 0)
            break;
          o->ref[i].main_gsmarker = pair->value.i;
          LOG_TRACE ("%s.ref[%d].main_gsmarker = %d [BL %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          break;
        case 301:
          {
            BITCODE_BS n;
            if (i < 0)
              break;
            n = o->ref[i].num_xrefpaths;
            o->ref[i].xrefpaths = (BITCODE_T *)realloc (
                o->ref[i].xrefpaths, (n + 1) * sizeof (BITCODE_T));
            if (!o->ref[i].xrefpaths)
              return NULL;
            o->ref[i].xrefpaths[n] = dxf_add_T (dwg, pair->value.s.ptr);
            LOG_TRACE ("%s.ref[%d].xrefpaths[%d] = %s [T %d]\n", obj->name, i,
                       n, pair->value.s.ptr, pair->code);
            o->ref[i].num_xrefpaths++;
          }
          break;
        case 332:
          {
            BITCODE_BL n;
            if (i < 0)
              break;
            n = o->ref[i].num_intsectobj;
            o->ref[i].intsectobj = (BITCODE_H *)realloc (
                o->ref[i].intsectobj, (n + 1) * sizeof (BITCODE_H));
            if (!o->ref[i].intsectobj)
              return NULL;
            o->ref[i].intsectobj[n]
                = dwg_add_handleref (dwg, 5, pair->value.h, obj);
            LOG_TRACE ("%s.ref[%d].intsectobj[%d] = " FORMAT_REF " [H %d]\n",
                       obj->name, i, n, ARGS_REF (o->ref[i].intsectobj[n]),
                       pair->code);
            o->ref[i].num_intsectobj++;
          }
          break;
        case 74: // intersec_subent_type, no count in the DXF
          if (i < 0)
            break;
          o->ref[i].intersec_subent_type = pair->value.i;
          LOG_TRACE ("%s.ref[%d].intersec_subent_type = %d [BS %d]\n",
                     obj->name, i, pair->value.i, pair->code);
          break;
        case 92:
          if (i < 0)
            break;
          o->ref[i].intersec_gsmarker = pair->value.i;
          LOG_TRACE ("%s.ref[%d].intersec_gsmarker = %d [BL %d]\n", obj->name,
                     i, pair->value.i, pair->code);
          break;
        case 302:
          {
            BITCODE_BS n;
            if (i < 0)
              break;
            n = o->ref[i].num_intersec_xrefpaths;
            o->ref[i].intersec_xrefpaths = (BITCODE_T *)realloc (
                o->ref[i].intersec_xrefpaths, (n + 1) * sizeof (BITCODE_T));
            if (!o->ref[i].intersec_xrefpaths)
              return NULL;
            o->ref[i].intersec_xrefpaths[n]
                = dxf_add_T (dwg, pair->value.s.ptr);
            LOG_TRACE ("%s.ref[%d].intersec_xrefpaths[%d] = %s [T %d]\n",
                       obj->name, i, n, pair->value.s.ptr, pair->code);
            o->ref[i].num_intersec_xrefpaths++;
          }
          break;
        case 75:
          if (i < 0)
            break;
          o->ref[i].has_lastpt_ref = pair->value.i;
          LOG_TRACE ("%s.ref[%d].has_lastpt_ref = %d [B %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          break;
        case 40:
          if (i < 0)
            break;
          o->ref[i].osnap_dist = pair->value.d;
          LOG_TRACE ("%s.ref[%d].osnap_dist = %f [BD %d]\n", obj->name, i,
                     pair->value.d, pair->code);
          break;
        case 10:
          if (i < 0)
            break;
          o->ref[i].osnap_pt.x = pair->value.d;
          break;
        case 20:
          if (i < 0)
            break;
          o->ref[i].osnap_pt.y = pair->value.d;
          break;
        case 30:
          if (i < 0)
            break;
          o->ref[i].osnap_pt.z = pair->value.d;
          LOG_TRACE ("%s.ref[%d].osnap_pt = (%f, %f, %f) [3BD 10]\n",
                     obj->name, i, o->ref[i].osnap_pt.x, o->ref[i].osnap_pt.y,
                     pair->value.d);
          break;
        default:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "DIMASSOC");
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

// starting with 90 or 8
static Dxf_Pair *
add_LAYER_entry (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                 Dxf_Pair *restrict pair)
{
  Dwg_Object_LAYER_INDEX *o = obj->tio.object->tio.LAYER_INDEX;
  Dwg_Data *dwg = obj->parent;
  int i = 0;
  // a repeated run replaces the previous entries
  for (BITCODE_BL e = 0; o->entries && e < o->num_entries; e++)
    free (o->entries[e].name);
  free (o->entries);
  o->entries = (Dwg_LAYER_entry *)xcalloc (1, sizeof (Dwg_LAYER_entry));
  o->num_entries = 1;
  if (!o->entries)
    {
      o->num_entries = 0;
      return NULL;
    }
  if (pair->code == 90 && !pair->value.i)
    {
      LOG_TRACE ("skip first %s.entries[%d].numlayers = %d [BL %d]\n",
                 obj->name, i, pair->value.i, pair->code);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 0:
          break;
        case 8:
          free (o->entries[i].name);
          o->entries[i].name = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.entries[%d].name = %s [T %d]\n", obj->name, i,
                     pair->value.s.ptr, pair->code);
          break;
        case 360:
          o->entries[i].handle
              = dwg_add_handleref (dwg, 5, pair->value.h, obj);
          LOG_TRACE ("%s.entries[%d].handle = " FORMAT_REF " [H %d]\n",
                     obj->name, i, ARGS_REF (o->entries[i].handle),
                     pair->code);
          break;
        case 90:
          o->entries[i].numlayers = pair->value.i;
          LOG_TRACE ("%s.entries[%d].numlayers = %d [BL %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          o->num_entries++;
          i++;
          o->entries = (Dwg_LAYER_entry *)realloc (
              o->entries, o->num_entries * sizeof (Dwg_LAYER_entry));
          if (!o->entries)
            {
              o->num_entries = 0;
              return NULL;
            }
          else
            {
              memset (&o->entries[o->num_entries - 1], 0,
                      sizeof (Dwg_LAYER_entry));
            }
          break;
        default:
          for (BITCODE_BL e = 0; e < o->num_entries; e++)
            free (o->entries[e].name);
          free (o->entries);
          o->entries = NULL;
          o->num_entries = 0;
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, "LAYER_INDEX");
          return NULL;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  // the last entry is the one not closed by a 90
  free (o->entries[o->num_entries - 1].name);
  o->entries[o->num_entries - 1].name = NULL;
  o->num_entries--;
  LOG_TRACE ("%s.num_entries = %d [BL]\n", obj->name, o->num_entries);
  return pair;
}

static void add_EVALVARIANT_value (Dwg_Data *restrict dwg,
                                   Dxf_Pair *restrict pair,
                                   Dwg_EvalVariant *value);

// the pair is the EvalVariant.code 70, which is consumed
static Dxf_Pair *
add_EVALVARIANT_70 (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                    Dxf_Pair *restrict pair, Dwg_EvalVariant *value)
{
  value->code = pair->value.i;
  LOG_TRACE ("%s.%s = %d [BL %d]\n", "EvalVariant", "code", pair->value.i,
             pair->code);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  if (!pair || pair->code == 0)
    return pair;
  // u is a union, selected by code as in AcDbEvalVariant_fields
  if (!value->code || pair->code != value->code)
    {
      if (value->code) // code 0 is followed by the 309 NULL marker
        LOG_ERROR ("Invalid EvalVariant DXF code %d, expected %d", pair->code,
                   value->code);
      dxf_free_pair (pair);
      return NULL;
    }
  add_EVALVARIANT_value (dwg, pair, value);
  return NULL;
}

// the value pair with the DXF code value->code, which is consumed
static void
add_EVALVARIANT_value (Dwg_Data *restrict dwg, Dxf_Pair *restrict pair,
                       Dwg_EvalVariant *value)
{
  switch (dwg_resbuf_value_type (value->code))
    {
    case DWG_VT_REAL:
      value->u.bd = pair->value.d;
      LOG_TRACE ("%s.%s = %f [BD %d]\n", "EvalVariant", "value", pair->value.d,
                 pair->code);
      break;
    case DWG_VT_INT32:
      value->u.bl = pair->value.u;
      LOG_TRACE ("%s.%s = %u [BL %d]\n", "EvalVariant", "value", pair->value.u,
                 pair->code);
      break;
    case DWG_VT_INT16:
      value->u.bs = pair->value.i;
      LOG_TRACE ("%s.%s = %d [BS %d]\n", "EvalVariant", "value", pair->value.i,
                 pair->code);
      break;
    case DWG_VT_INT8:
      value->u.rc = pair->value.i;
      LOG_TRACE ("%s.%s = %d [RC %d]\n", "EvalVariant", "value", pair->value.i,
                 pair->code);
      break;
    case DWG_VT_STRING:
      value->u.text = dxf_add_T (dwg, pair->value.s.ptr);
      LOG_TRACE ("%s.%s = %s [T %d]\n", "EvalVariant", "value",
                 pair->value.s.ptr, pair->code);
      break;
    case DWG_VT_HANDLE:
      value->u.handle = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
      LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n", "EvalVariant", "value",
                 ARGS_REF (value->u.handle), pair->code);
      break;
    case DWG_VT_BINARY:
    case DWG_VT_OBJECTID:
    case DWG_VT_POINT3D:
    case DWG_VT_INVALID:
    case DWG_VT_INT64:
    case DWG_VT_BOOL:
    default:
      LOG_ERROR ("Invalid EvalVariant.value.type %d", pair->code);
      break;
    }
  dxf_free_pair (pair);
}

static Dxf_Pair *
add_EVALVARIANT (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                 Dwg_EvalVariant *value)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  // AutoCAD writes just the value, with the code as its DXF code
  if (pair && pair->code != 70)
    switch (dwg_resbuf_value_type (pair->code))
      {
      case DWG_VT_REAL:
      case DWG_VT_INT32:
      case DWG_VT_INT16:
      case DWG_VT_INT8:
      case DWG_VT_STRING:
        value->code = pair->code;
        LOG_TRACE ("%s.%s = %d [BL]\n", "EvalVariant", "code", value->code);
        add_EVALVARIANT_value (dwg, pair, value);
        return NULL;
      default:
        break;
      }
  EXPECT_DXF ("EvalVariant", code, 70);
  return add_EVALVARIANT_70 (dwg, dat, pair, value);
}

static int
add_VALUEPARAMs (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                 Dwg_VALUEPARAM *value)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 90)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                 "VALUEPARAM", pair ? pair->code : -1, 90, "class_version");
      if (pair)
        dxf_free_pair (pair);
      return 0;
    }
  value->class_version = pair->value.u;
  LOG_TRACE ("%s.%s = %d [BL %d]\n", "VALUEPARAM", "class_version",
             pair->value.i, pair->code);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 1)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                 "VALUEPARAM", pair ? pair->code : -1, 1, "name");
      if (pair)
        dxf_free_pair (pair);
      return 0;
    }
  value->name = dxf_add_T (dwg, pair->value.s.ptr);
  LOG_TRACE ("%s.%s = %s [BL %d]\n", "VALUEPARAM", "name", pair->value.s.ptr,
             pair->code);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 90)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                 "VALUEPARAM", pair ? pair->code : -1, 90, "unit_type");
      if (pair)
        dxf_free_pair (pair);
      return 0;
    }
  value->unit_type = pair->value.u;
  LOG_TRACE ("%s.%s = %d [BL %d]\n", "VALUEPARAM", "unit_type", pair->value.i,
             pair->code);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 90)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                 "VALUEPARAM", pair ? pair->code : -1, 90, "num_vars");
      if (pair)
        dxf_free_pair (pair);
      return 0;
    }
  if (!dxf_count_ok (dat, pair->value.u))
    {
      LOG_ERROR ("Invalid %s.num_vars %u", "VALUEPARAM",
                 (unsigned)pair->value.u);
      dxf_free_pair (pair);
      return 0;
    }
  value->num_vars = pair->value.u;
  LOG_TRACE ("%s.%s = %d [BL %d]\n", "VALUEPARAM", "num_vars", pair->value.i,
             pair->code);
  dxf_free_pair (pair);
  value->vars = (Dwg_VALUEPARAM_vars *)xcalloc (value->num_vars,
                                                sizeof (Dwg_VALUEPARAM_vars));
  if (!value->vars)
    {
      value->num_vars = 0;
      return 0;
    }
  for (unsigned j = 0; j < value->num_vars; j++)
    {
      pair = add_EVALVARIANT (dwg, dat, &value->vars[j].value);
      if (pair)
        {
          dxf_free_pair (pair);
          return 0;
        }
      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code != 330)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                     "VALUEPARAM", pair ? pair->code : -1, 330, "handle");
          if (pair)
            dxf_free_pair (pair);
          return 0;
        }
      value->vars[j].handle = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
      LOG_TRACE ("%s.vars[%u].handle = " FORMAT_REF " [H %d]\n", "VALUEPARAM",
                 j, ARGS_REF (value->vars[j].handle), pair->code);
      dxf_free_pair (pair);
    }
  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 330)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                 "VALUEPARAM", pair ? pair->code : -1, 330,
                 "controlled_objdep");
      if (pair)
        dxf_free_pair (pair);
      return 0;
    }
  value->controlled_objdep = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
  LOG_TRACE ("%s.controlled_objdep = " FORMAT_REF " [H %d]\n", "VALUEPARAM",
             ARGS_REF (value->controlled_objdep), pair->code);
  dxf_free_pair (pair);
  return 1;
}

static Dxf_Pair *
add_EVAL_Edge (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
               Dxf_Pair *restrict pair)
{
  Dwg_Object_EVALUATION_GRAPH *o = obj->tio.object->tio.EVALUATION_GRAPH;
  Dwg_Data *dwg = obj->parent;
  int i = -1;
  o->edges = (Dwg_EVAL_Edge *)xcalloc (1, sizeof (Dwg_EVAL_Edge));
  o->num_edges = 0;
  if (!o->edges)
    return NULL;

  while (pair != NULL && pair->code == 92)
    {
      i++;
      o->edges = (Dwg_EVAL_Edge *)realloc (o->edges,
                                           (i + 1) * sizeof (Dwg_EVAL_Edge));
      if (!o->edges)
        {
          o->num_edges = 0;
          return NULL;
        }
      o->num_edges++;
      o->edges[i].id = pair->value.i; // 92
      LOG_TRACE ("%s.edges[%d].id = %d [BL %d]\n", obj->name, i, pair->value.i,
                 pair->code);
      dxf_free_pair (pair);

      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 93)
        {
          LOG_ERROR ("Unknown DXF code %d for %s", pair ? pair->code : -1,
                     obj->name);
          return pair;
        }
      o->edges[i].nextid = pair->value.i; // 93
      LOG_TRACE ("%s.edges[%d].nextid = %d [BL %d]\n", obj->name, i,
                 pair->value.i, pair->code);
      dxf_free_pair (pair);

      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 94)
        {
          LOG_ERROR ("Unknown DXF code %d for %s", pair ? pair->code : -1,
                     obj->name);
          return pair;
        }
      o->edges[i].incoming_edge = pair->value.i; // 94
      LOG_TRACE ("%s.edges[%d].incoming_edge = %d [BL %d]\n", obj->name, i,
                 pair->value.i, pair->code);
      dxf_free_pair (pair);

      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 91)
        {
          LOG_ERROR ("Unknown DXF code %d for %s", pair ? pair->code : -1,
                     obj->name);
          return pair;
        }
      o->edges[i].source_node = pair->value.i; // 91
      LOG_TRACE ("%s.edges[%d].source_node = %d [BL %d]\n", obj->name, i,
                 pair->value.i, pair->code);
      dxf_free_pair (pair);

      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 91)
        {
          LOG_ERROR ("Unknown DXF code %d for %s", pair ? pair->code : -1,
                     obj->name);
          return pair;
        }
      o->edges[i].destination_node = pair->value.i; // 91
      LOG_TRACE ("%s.edges[%d].destination_node = %d [BL %d]\n", obj->name, i,
                 pair->value.i, pair->code);
      dxf_free_pair (pair);

      for (int j = 0; j < 5; j++)
        {
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 92)
            {
              LOG_ERROR ("Unknown DXF code %d for %s", pair ? pair->code : -1,
                         obj->name);
              return pair;
            }
          o->edges[i].out_edge[j] = pair->value.i; // 92
          LOG_TRACE ("%s.edges[%d].out_edge[%d] = %d [BL %d]\n", obj->name, i,
                     j, pair->value.i, pair->code);
          dxf_free_pair (pair);
        }

      pair = dxf_read_pair (dat);
    }
  LOG_TRACE ("%s.num_edges = %d [BL]\n", obj->name, o->num_edges);
  return pair;
}

/* Starts with first AcDbEvalGraph 91. FIXME edges */
static Dxf_Pair *
add_EVAL_Node (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
               Dxf_Pair *restrict pair)
{
  Dwg_Object_EVALUATION_GRAPH *o = obj->tio.object->tio.EVALUATION_GRAPH;
  Dwg_Data *dwg = obj->parent;
  int i = -1, j = 0;
  o->nodes = NULL;
  o->num_nodes = 0;
  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 91:
          {
            Dwg_EVAL_Node *nodes;
            if (i == INT_MAX - 1
                || (size_t)(i + 2) > (size_t)-1 / sizeof (Dwg_EVAL_Node))
              {
                dxf_free_pair (pair);
                return NULL;
              }
            nodes = (Dwg_EVAL_Node *)realloc (
                o->nodes, (size_t)(i + 2) * sizeof (Dwg_EVAL_Node));
            if (!nodes)
              {
                dxf_free_pair (pair);
                return NULL;
              }
            o->nodes = nodes;
            i++;
            memset (&o->nodes[i], 0, sizeof (Dwg_EVAL_Node));
            o->num_nodes = i + 1;
            o->nodes[i].id = pair->value.i;
            LOG_TRACE ("%s.nodes[%d].id = %d [BL %d]\n", obj->name, i,
                       pair->value.i, pair->code);
            j = 0;
            break;
          }
        case 93:
          o->nodes[i].edge_flags = pair->value.i;
          LOG_TRACE ("%s.nodes[%d].edge_flags = %d [BL %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          break;
        case 95:
          o->nodes[i].nextid = pair->value.i;
          if (pair->value.i != 32)
            LOG_WARN ("%s.nodes[%d].nextid = %d [BL %d] != 32", obj->name, i,
                      pair->value.i, pair->code);
          else
            LOG_TRACE ("%s.nodes[%d].nextid = %d [BL %d]\n", obj->name, i,
                       pair->value.i, pair->code);
          break;
        case 360:
          o->nodes[i].evalexpr
              = dwg_add_handleref (dwg, 3, pair->value.h, obj);
          LOG_TRACE ("%s.nodes[%d].evalexpr = " FORMAT_REF " [H %d]\n",
                     obj->name, i, ARGS_REF (o->nodes[i].evalexpr),
                     pair->code);
          break;
        case 92:
          if (j > 3) // 0 - 3
            {        // list of edges
              return add_EVAL_Edge (obj, dat, pair);
            }
          o->nodes[i].node[j] = pair->value.i;
          LOG_TRACE ("%s.nodes[%d].edge[%d] = %d [BL %d]\n", obj->name, i, j,
                     pair->value.i, pair->code);
          j++;
          break;
        default:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code, obj->name);
          dxf_free_pair (pair);
          return NULL;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  LOG_TRACE ("%s.num_nodes = %d [BL]\n", obj->name, o->num_nodes);
  return pair;
}

// the count follows its array: a re-read (repeated 100 AcDbAssocAction
// or AcDbAssocNetwork) frees the list it replaces, as the spec's free
// would
static void
free_ASSOCNETWORK_lists (Dwg_Object_ASSOCNETWORK *o)
{
  if (o->actions)
    {
      for (BITCODE_BL i = 0; i < o->num_actions; i++)
        if (o->actions[i].dep && !o->actions[i].dep->handleref.is_global)
          free (o->actions[i].dep);
      free (o->actions);
    }
  o->actions = NULL;
  o->num_actions = 0;
  if (o->owned_actions)
    {
      for (BITCODE_BL i = 0; i < o->num_owned_actions; i++)
        if (o->owned_actions[i] && !o->owned_actions[i]->handleref.is_global)
          free (o->owned_actions[i]);
      free (o->owned_actions);
    }
  o->owned_actions = NULL;
  o->num_owned_actions = 0;
}

// the count follows its array: a re-read frees the lists it replaces,
// as the spec's free would
static void
free_ASSOCACTION_lists (Dwg_Object_ASSOCACTION *o)
{
  if (o->deps)
    {
      for (BITCODE_BL i = 0; i < o->num_deps; i++)
        if (o->deps[i].dep && !o->deps[i].dep->handleref.is_global)
          free (o->deps[i].dep);
      free (o->deps);
    }
  o->deps = NULL;
  o->num_deps = 0;
  if (o->owned_params)
    {
      for (BITCODE_BL i = 0; i < o->num_owned_params; i++)
        if (o->owned_params[i] && !o->owned_params[i]->handleref.is_global)
          free (o->owned_params[i]);
      free (o->owned_params);
    }
  o->owned_params = NULL;
  o->num_owned_params = 0;
  if (o->values)
    {
      for (BITCODE_BL i = 0; i < o->num_values; i++)
        {
          if (o->values[i].name)
            free (o->values[i].name);
          o->values[i].name = NULL;
          if (o->values[i].vars)
            {
              for (BITCODE_BL j = 0; j < o->values[i].num_vars; j++)
                if (dwg_resbuf_value_type (o->values[i].vars[j].value.code)
                        == DWG_VT_STRING
                    && o->values[i].vars[j].value.u.text)
                  free (o->values[i].vars[j].value.u.text);
              free (o->values[i].vars);
              o->values[i].vars = NULL;
            }
          o->values[i].num_vars = 0;
        }
      free (o->values);
    }
  o->values = NULL;
  o->num_values = 0;
}

static Dxf_Pair *
add_ASSOCNETWORK (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                  Dxf_Pair *restrict pair)
{
  Dwg_Object_ASSOCNETWORK *o = obj->tio.object->tio.ASSOCNETWORK;
  Dwg_Data *dwg = obj->parent;
  BITCODE_BL num;
  BITCODE_H *hv = NULL;
  Dwg_ASSOCACTION_Deps *deps;

  if (pair == NULL || pair->code != 90)
    return pair;
  EXPECT_INT_DXF ("network_version", 90, BS);
  FIELD_BL (network_action_index, 90);
  free_ASSOCNETWORK_lists (o); // a re-read replaces both lists

  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 90)
    return pair;
  if (!dxf_count_ok (dat, pair->value.u))
    return pair;
  num = pair->value.u;
  LOG_TRACE ("%s.num_actions = %d [BL %d]\n", obj->name, num, pair->code);
  dxf_free_pair (pair);
  deps = (Dwg_ASSOCACTION_Deps *)xcalloc (num, sizeof (Dwg_ASSOCACTION_Deps));
  if (!deps)
    num = 0;
  for (BITCODE_BL i = 0; i < num; i++)
    {
      int code;
      pair = dxf_read_pair (dat);
      if (!pair)
        {
          num = i; // set the count to the elements read
          o->actions = deps;
          o->num_actions = num;
          return NULL;
        }
      if (pair->code != 360 && pair->code != 330)
        {
          // the list ended early: keep the elements read, and return
          // the pair to new_object
          num = i;
          o->actions = deps;
          o->num_actions = num;
          return pair;
        }
      deps[i].is_owned = pair->code == 360;
      code = deps[i].is_owned ? DWG_HDL_HARDOWN : DWG_HDL_SOFTPTR;
      deps[i].dep = dwg_add_handleref (dwg, code, pair->value.h, obj);
      LOG_TRACE ("%s.actions[%u] = " FORMAT_REF " [H %d]\n", obj->name, i,
                 ARGS_REF (deps[i].dep), pair->code);
      dxf_free_pair (pair);
      pair = NULL;
    }
  o->actions = deps;
  o->num_actions = num;

  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 90)
    return pair;
  if (!dxf_count_ok (dat, pair->value.u))
    return pair;
  num = pair->value.u;
  LOG_TRACE ("%s.num_owned_actions = %d [BL %d]\n", obj->name, num,
             pair->code);
  dxf_free_pair (pair);
  hv = (BITCODE_H *)xcalloc (num, sizeof (BITCODE_H));
  if (!hv)
    num = 0;
  for (BITCODE_BL i = 0; i < num; i++)
    {
      pair = dxf_read_pair (dat);
      if (!pair)
        {
          num = i;
          o->owned_actions = hv;
          o->num_owned_actions = num;
          return NULL;
        }
      if (pair->code != 330)
        {
          // the list ended early: keep the elements read, and return
          // the pair to new_object
          num = i;
          o->owned_actions = hv;
          o->num_owned_actions = num;
          return pair;
        }
      hv[i] = dwg_add_handleref (dwg, 4, pair->value.h, obj);
      LOG_TRACE ("%s.owned_actions[%u] = " FORMAT_REF " [H %d]\n", obj->name,
                 i, ARGS_REF (hv[i]), pair->code);
      dxf_free_pair (pair);
      pair = NULL;
    }
  o->owned_actions = hv;
  o->num_owned_actions = num;
  return NULL;
}

// An empty list is not kept, it is only freed by its count.
static void *
dxf_keep_list (void *restrict list, const BITCODE_BL num)
{
  if (!num)
    {
      free (list);
      return NULL;
    }
  return list;
}

// with ASSOC2DCONSTRAINTGROUP, ASSOCNETWORK, ASSOCACTION
static Dxf_Pair *
add_ASSOCACTION (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                 Dxf_Pair *restrict pair)
{
  Dwg_Object_ASSOCACTION *o = obj->tio.object->tio.ASSOCACTION;
  Dwg_Data *dwg = obj->parent;
  BITCODE_BL num;
  BITCODE_H *hv = NULL;
  Dwg_VALUEPARAM *values = NULL;
  Dwg_ASSOCACTION_Deps *deps;
  unsigned class_version;

  if (pair == NULL || pair->code != 90)
    return pair;
  class_version = pair->value.u;
  EXPECT_INT_DXF ("class_version", 90, BS);
  FIELD_BL (geometry_status, 90);
  FIELD_HANDLE (owningnetwork, 4, 330);
  FIELD_HANDLE (actionbody, 3, 360);
  FIELD_BL (action_index, 90);
  FIELD_BL (max_assoc_dep_index, 90);
  free_ASSOCACTION_lists (o); // a re-read replaces all three lists

  pair = dxf_read_pair (dat);
  if (pair == NULL || pair->code != 90)
    return pair;
  if (!dxf_count_ok (dat, pair->value.u))
    return pair;
  num = pair->value.u;
  LOG_TRACE ("%s.num_deps = %d [BL %d]\n", obj->name, num, pair->code);
  dxf_free_pair (pair);
  deps = (Dwg_ASSOCACTION_Deps *)xcalloc (num, sizeof (Dwg_ASSOCACTION_Deps));
  if (!deps)
    num = 0;
  for (BITCODE_BL i = 0; i < num; i++)
    {
      int code;
      pair = dxf_read_pair (dat);
      if (!pair)
        {
          num = i; // set the count to the elements read
          o->deps = (Dwg_ASSOCACTION_Deps *)dxf_keep_list (deps, num);
          o->num_deps = num;
          return NULL;
        }
      if (pair->code != 360 && pair->code != 330)
        {
          // the list ended early: keep the elements read, and return
          // the pair to new_object
          num = i;
          o->deps = (Dwg_ASSOCACTION_Deps *)dxf_keep_list (deps, num);
          o->num_deps = num;
          return pair;
        }
      deps[i].is_owned = pair->code == 360;
      code = deps[i].is_owned ? DWG_HDL_HARDOWN : DWG_HDL_SOFTPTR;
      deps[i].dep = dwg_add_handleref (dwg, code, pair->value.h, obj);
      LOG_TRACE ("%s.deps[%u] = " FORMAT_REF " [H %d]\n", obj->name, i,
                 ARGS_REF (deps[i].dep), pair->code);
      dxf_free_pair (pair);
      pair = NULL;
    }
  o->deps = (Dwg_ASSOCACTION_Deps *)dxf_keep_list (deps, num);
  o->num_deps = num;

  if (class_version > 1)
    {
      // AcDbAssocAction_fields writes a 90 0 before num_owned_params
      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code != 90)
        return pair;
      LOG_TRACE ("%s: skip 90 0 before num_owned_params\n", obj->name);
      dxf_free_pair (pair);

      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code != 90)
        return pair;
      if (!dxf_count_ok (dat, pair->value.u))
        return pair;
      num = pair->value.u;
      LOG_TRACE ("%s.num_owned_params = %d [BL %d]\n", obj->name, num,
                 pair->code);
      dxf_free_pair (pair);
      hv = (BITCODE_H *)xcalloc (num, sizeof (BITCODE_H));
      if (!hv)
        num = 0;
      for (BITCODE_BL i = 0; i < num; i++)
        {
          pair = dxf_read_pair (dat);
          if (!pair)
            {
              num = i;
              o->owned_params = (BITCODE_H *)dxf_keep_list (hv, num);
              o->num_owned_params = num;
              return NULL;
            }
          // the owned params are 360 handles
          if (pair->code != 360)
            {
              // the list ended early: keep the elements read, and
              // return the pair to new_object
              num = i;
              o->owned_params = (BITCODE_H *)dxf_keep_list (hv, num);
              o->num_owned_params = num;
              return pair;
            }
          hv[i] = dwg_add_handleref (dwg, 3, pair->value.h, obj);
          LOG_TRACE ("%s.owned_params[%u] = " FORMAT_REF " [H %d]\n",
                     obj->name, i, ARGS_REF (hv[i]), pair->code);
          dxf_free_pair (pair);
          pair = NULL;
        }
      o->owned_params = (BITCODE_H *)dxf_keep_list (hv, num);
      o->num_owned_params = num;

      // AcDbAssocAction_fields writes a 90 0 before num_values
      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code != 90)
        return pair;
      LOG_TRACE ("%s: skip 90 0 before num_values\n", obj->name);
      dxf_free_pair (pair);

      pair = dxf_read_pair (dat);
      if (pair == NULL || pair->code != 90)
        return pair;
      if (!dxf_count_ok (dat, pair->value.u))
        return pair;
      num = pair->value.u;
      LOG_TRACE ("%s.num_values = %d [BL %d]\n", obj->name, num, pair->code);
      dxf_free_pair (pair);
      values = (Dwg_VALUEPARAM *)xcalloc (num, sizeof (Dwg_VALUEPARAM));
      if (!values)
        num = 0;
      for (BITCODE_BL i = 0; i < num; i++)
        {
          if (!add_VALUEPARAMs (dwg, dat, &values[i]))
            {
              // the value ended early: keep the elements read
              num = i;
              o->values = (Dwg_VALUEPARAM *)dxf_keep_list (values, num);
              o->num_values = num;
              return NULL;
            }
        }
      o->values = (Dwg_VALUEPARAM *)dxf_keep_list (values, num);
      o->num_values = num;
    }

  return NULL;
}

static Dxf_Pair *
add_RENDERENVIRONMENT (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_RENDERENVIRONMENT *o = obj->tio.object->tio.RENDERENVIRONMENT;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_RC r, g, b;

  FIELD_BL (class_version, 90);
  FIELD_B (fog_enabled, 290);
  FIELD_B (fog_background_enabled, 290);
  FIELD_RC (fog_color_r, 280);
  FIELD_RC (fog_color_g, 280);
  FIELD_RC (fog_color_b, 280);
  FIELD_BD (fog_density_near, 40); /* default 100.0 (opaque fog) */
  FIELD_BD (fog_density_far, 40);
  /* default 100.0 (at the far clipping plane) */
  FIELD_BD (fog_distance_near, 40);
  FIELD_BD (fog_distance_far, 40);
  FIELD_B (environ_image_enabled, 290);
  FIELD_T (environ_image_filename, 1);
  return NULL;
}
static Dxf_Pair *
add_RENDERSETTINGS (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_RENDERSETTINGS *o = obj->tio.object->tio.RENDERSETTINGS;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (class_version, 90);
  FIELD_T (name, 1);
  FIELD_B (materials_enabled, 290);
  FIELD_B (texture_sampling, 290);
  FIELD_B (backfaces_enabled, 290);
  FIELD_B (shadows_enabled, 290);
  FIELD_T (preview_image_file_name, 1);
  FIELD_T (description, 1);
  FIELD_BL (display_index, 90);
  SINCE (R_2013)
  {
    FIELD_B (is_predefined, 290);
  }
  return NULL;
}

static Dxf_Pair *
add_RENDERGLOBAL (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_RENDERGLOBAL *o = obj->tio.object->tio.RENDERGLOBAL;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (class_version, 90);
  FIELD_BL (procedure, 90);   /*!< 0 view, 1 crop, 2 selection */
  FIELD_BL (destination, 90); /*!< 0 window, 1 viewport */
  FIELD_B (save_enabled, 290);
  FIELD_T (save_filename, 1);
  FIELD_BL (image_width, 90);
  FIELD_BL (image_height, 90);
  FIELD_B (predef_presets_first, 290);
  FIELD_B (highlevel_info, 290);
  return NULL;
}

static Dxf_Pair *
add_RENDERENTRY (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_RENDERENTRY *o = obj->tio.object->tio.RENDERENTRY;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (class_version, 90);
  FIELD_T (image_file_name, 1);
  FIELD_T (preset_name, 1);
  FIELD_T (view_name, 1);
  FIELD_BL (dimension_x, 90);
  FIELD_BL (dimension_y, 90);
  FIELD_BS (start_year, 70);
  FIELD_BS (start_month, 70);
  FIELD_BS (start_day, 70);
  FIELD_BS (start_hour, 70);
  FIELD_BS (start_minute, 70);
  FIELD_BS (start_second, 70);
  FIELD_BS (start_msec, 70);
  FIELD_BS (end_year, 70);
  FIELD_BS (end_month, 70);
  FIELD_BS (end_day, 70);
  FIELD_BS (end_hour, 70);
  FIELD_BS (end_minute, 70);
  FIELD_BS (end_second, 70);
  FIELD_BS (end_msec, 70);
  FIELD_BD (render_time, 40);
  FIELD_BL (memory_amount, 90);
  FIELD_BL (material_count, 90);
  FIELD_BL (light_count, 90);
  FIELD_BL (triangle_count, 90);
  FIELD_BL (display_index, 90);
  return NULL;
}

/* The AcDbMentalRayRenderSettings subclass: its 90, 70, 40 and 290 codes
   are not unique, so by the order. */
static Dxf_Pair *
add_MENTALRAYRENDERSETTINGS (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_RENDERSETTINGS *o = obj->tio.object->tio.RENDERSETTINGS;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (mr_version, 90);
  FIELD_BL (sampling_min, 90);
  FIELD_BL (sampling_max, 90);
  FIELD_BL (sampling_mr_filter, 70);
  FIELD_BD (sampling_filter1, 40);
  FIELD_BD (sampling_filter2, 40);
  FIELD_BD (sampling_contrast_color1, 40);
  FIELD_BD (sampling_contrast_color2, 40);
  FIELD_BD (sampling_contrast_color3, 40);
  FIELD_BD (sampling_contrast_color4, 40);
  FIELD_BL (shadow_mode, 70);
  FIELD_B (shadow_maps_enabled, 290);
  FIELD_B (ray_tracing_enabled, 290);
  FIELD_BL (ray_trace_depth1, 90);
  FIELD_BL (ray_trace_depth2, 90);
  FIELD_BL (ray_trace_depth3, 90);
  FIELD_B (global_illumination_enabled, 290);
  FIELD_BL (gi_sample_count, 90);
  FIELD_B (gi_sample_radius_enabled, 290);
  FIELD_BD (gi_sample_radius, 40);
  FIELD_BL (gi_photons_per_light, 90);
  FIELD_BL (photon_trace_depth1, 90);
  FIELD_BL (photon_trace_depth2, 90);
  FIELD_BL (photon_trace_depth3, 90);
  FIELD_B (final_gathering_enabled, 290);
  FIELD_BL (fg_ray_count, 90);
  FIELD_B (fg_sample_radius_state1, 290);
  FIELD_B (fg_sample_radius_state2, 290);
  FIELD_B (fg_sample_radius_state3, 290);
  FIELD_BD (fg_sample_radius1, 40);
  FIELD_BD (fg_sample_radius2, 40);
  FIELD_BD (light_luminance_scale, 40);
  FIELD_BL (diagnostics_mode, 70);
  FIELD_BL (diagnostics_grid_mode, 70);
  FIELD_BD (diagnostics_grid_float, 40);
  FIELD_BL (diagnostics_photon_mode, 70);
  FIELD_BL (diagnostics_bsp_mode, 70);
  FIELD_B (export_mi_enabled, 290);
  FIELD_T (export_mi_file_name, 1);
  FIELD_BL (tile_size, 90);
  FIELD_BL (tile_order, 70);
  FIELD_BL (memory_limit, 90);
  FIELD_B (diagnostics_samples_mode, 290);
  FIELD_BD (energy_multiplier, 40);
  return NULL;
}

/* The AcDbRapidRTRenderSettings subclass, by the order. */
static Dxf_Pair *
add_RAPIDRTRENDERSETTINGS (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_RENDERSETTINGS *o = obj->tio.object->tio.RENDERSETTINGS;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (rapidrt_version, 90);
  FIELD_BL (render_target, 70);
  FIELD_BL (render_level, 90);
  FIELD_BL (render_time, 90);
  FIELD_BL (lighting_model, 70);
  FIELD_BL (filter_type, 70);
  FIELD_BD (filter_width, 40);
  FIELD_BD (filter_height, 40);
  FIELD_B (is_predefined, 290);
  return NULL;
}

#  define FIELD_VALUE(n) o->n

// more Dynblocks:
static Dxf_Pair *
add_AcDbBlockParameter (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKALIGNMENTGRIP *o = obj->tio.object->tio.BLOCKALIGNMENTGRIP;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  // SUBCLASS (AcDbBlockParameter);
  FIELD_B (show_properties, 280);
  FIELD_B (chain_actions, 281);
  return NULL;
}
#  if 0
static Dxf_Pair *
add_AcDbBlockGrip (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKALIGNMENTGRIP *o = obj->tio.object->tio.BLOCKALIGNMENTGRIP;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  // SUBCLASS (AcDbBlockGrip)
  FIELD_BL (bg_bl91, 91);
  FIELD_BL (bg_bl92, 92);
  FIELD_3BD (bg_location, 1010);
  FIELD_B (bg_insert_cycling, 280);
  FIELD_BLd (bg_insert_cycling_weight, 93);
  return NULL;
}
#  endif
static Dxf_Pair *
add_AcDbBlockGripExpr (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKALIGNMENTGRIP *o = obj->tio.object->tio.BLOCKALIGNMENTGRIP;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  // SUBCLASS (AcDbBlockGripExpr)
  FIELD_BL (grip_type, 91); /* ?? */
  FIELD_T (grip_expr, 300)
  return NULL;
}
// also for BLOCKLINEARGRIP
static Dxf_Pair *
add_BLOCKALIGNMENTGRIP (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKALIGNMENTGRIP *o = obj->tio.object->tio.BLOCKALIGNMENTGRIP;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  FIELD_3BD_1 (orientation, 140);
  return NULL;
}
static Dxf_Pair *
add_BLOCKFLIPGRIP (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKFLIPGRIP *o = obj->tio.object->tio.BLOCKFLIPGRIP;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  FIELD_3BD_1 (orientation, 140);
  FIELD_BL (combined_state, 93);
  return NULL;
}

static Dxf_Pair *
read_PERSUBENTMGR_vector (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                          BITCODE_BL *count, BITCODE_BL **values)
{
  Dxf_Pair *pair = dxf_read_pair (dat);

  EXPECT_DXF (obj->name, "vector count", 90);
  if (pair->value.l < 0 || pair->value.u > dat->size)
    {
      LOG_ERROR ("Invalid %s vector count %ld", obj->name, pair->value.l);
      return pair;
    }
  free (*values);
  *values = NULL;
  *count = pair->value.u;
  if (*count)
    {
      *values = (BITCODE_BL *)xcalloc (*count, sizeof (BITCODE_BL));
      if (!*values)
        {
          *count = 0;
          return pair;
        }
    }
  dxf_free_pair (pair);
  for (BITCODE_BL i = 0; i < *count; i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, "vector item", 90);
      (*values)[i] = pair->value.u;
      dxf_free_pair (pair);
    }
  return NULL;
}

static Dxf_Pair *
add_PERSUBENTMGR (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                  Dxf_Pair *restrict pair)
{
  Dwg_Object_PERSUBENTMGR *o = obj->tio.object->tio.PERSUBENTMGR;
  Dwg_Data *dwg = obj->parent;

  EXPECT_UINT_DXF ("class_version", 90, BL);
  FIELD_BL (unknown_0, 90);
  FIELD_BL (unknown_2, 90);
  FIELD_BL (last_step_id, 90);
  if (o->records)
    {
      for (BITCODE_BL i = 0; i < o->num_records; i++)
        {
          free (o->records[i].history_ids);
          free (o->records[i].data_values);
        }
      free (o->records);
      o->records = NULL;
    }
  FIELD_BL (num_records, 90);
  if (o->num_records > dat->size)
    {
      LOG_ERROR ("Invalid %s.num_records %u", obj->name, o->num_records);
      o->num_records = 0;
      return dxf_read_pair (dat);
    }
  if (o->num_records)
    {
      o->records = (Dwg_PERSUBENTMGR_Record *)xcalloc (
          o->num_records, sizeof (Dwg_PERSUBENTMGR_Record));
      if (!o->records)
        {
          o->num_records = 0;
          return dxf_read_pair (dat);
        }
    }
  for (BITCODE_BL i = 0; i < o->num_records; i++)
    {
      Dwg_PERSUBENTMGR_Record *record = &o->records[i];
      record->parent = o;
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, "record type", 90);
      record->record_type = pair->value.u;
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, "record unknown_bl", 90);
      record->unknown_bl = pair->value.u;
      dxf_free_pair (pair);
      pair = read_PERSUBENTMGR_vector (obj, dat, &record->num_history_ids,
                                       &record->history_ids);
      if (pair)
        return pair;
      pair = read_PERSUBENTMGR_vector (obj, dat, &record->num_data_values,
                                       &record->data_values);
      if (pair)
        return pair;
    }
  return read_PERSUBENTMGR_vector (obj, dat, &o->num_history_ids,
                                   &o->history_ids);
}

static BITCODE_TF dxf_read_binary_chunks (Bit_Chain *restrict dat,
                                          Dxf_Pair **restrict ppair,
                                          const int code,
                                          size_t *restrict plen);

/* One AcDbBreakPointRef pair into REF, a Dwg_BREAKDATA_pointref or a
   Dwg_Object_BREAKPOINTREF with the same members. RES is 1 when consumed,
   0 for an unknown code, -1 on OOM with the pair freed. */
#  define BREAKPOINTREF_PAIR(ref, res)                                          \
  res = 1;                                                                    \
  switch (pair->code)                                                         \
    {                                                                         \
    case 71:                                                                  \
      ref->point_type = (BITCODE_BS)pair->value.i;                            \
      break;                                                                  \
    case 72:                                                                  \
      ref->unknown72 = (BITCODE_BS)pair->value.i;                             \
      break;                                                                  \
    case 91:                                                                  \
      ref->line_index = (BITCODE_BLd)pair->value.l;                           \
      break;                                                                  \
    case 10:                                                                  \
      ref->break_point.x = pair->value.d;                                     \
      break;                                                                  \
    case 20:                                                                  \
      ref->break_point.y = pair->value.d;                                     \
      break;                                                                  \
    case 30:                                                                  \
      ref->break_point.z = pair->value.d;                                     \
      break;                                                                  \
    case 11:                                                                  \
      ref->break_point2.x = pair->value.d;                                    \
      break;                                                                  \
    case 21:                                                                  \
      ref->break_point2.y = pair->value.d;                                    \
      break;                                                                  \
    case 31:                                                                  \
      ref->break_point2.z = pair->value.d;                                    \
      break;                                                                  \
    case 331:                                                                 \
      {                                                                       \
        BITCODE_H *_ids = (BITCODE_H *)realloc (                              \
            ref->ids, (ref->num_ids + 1) * sizeof (BITCODE_H));               \
        if (!_ids)                                                            \
          {                                                                   \
            dxf_free_pair (pair);                                             \
            res = -1;                                                         \
            break;                                                            \
          }                                                                   \
        ref->ids = _ids;                                                      \
        ref->ids[ref->num_ids]                                                \
            = dwg_add_handleref (dwg, 4, pair->value.h, NULL);                \
        ref->num_ids++;                                                       \
      }                                                                       \
      break;                                                                  \
    case 73:                                                                  \
      ref->subent_type = pair->value.u;                                       \
      break;                                                                  \
    case 92:                                                                  \
      ref->subent_index = pair->value.u;                                      \
      break;                                                                  \
    default:                                                                  \
      res = 0;                                                                \
    }

/* AcDbBreakData: flag 70, dimref 330, num_pointrefs 90 and the embedded
   AcDbBreakPointRef: 71, 72, 91, 10, 11 and the subent path 331*, 73, 92.
   PAIR is the first pair after the subclass marker. Returns the next pair
   after the object, the 0, or NULL on OOM. */
static Dxf_Pair *
add_BREAKDATA (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
               Dxf_Pair *restrict pair)
{
  Dwg_Object_BREAKDATA *o = obj->tio.object->tio.BREAKDATA;
  Dwg_Data *dwg = obj->parent;
  Dwg_BREAKDATA_pointref *ref = NULL;
  BITCODE_BL n = 0;

  while (pair && pair->code != 0)
    {
      switch (pair->code)
        {
        case 70:
          o->flag = (BITCODE_BS)pair->value.i;
          LOG_TRACE ("%s.flag = %d [BS 70]\n", obj->name, pair->value.i);
          break;
        case 330:
          o->dimref = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
          LOG_TRACE ("%s.dimref = " FORMAT_REF " [H 330]\n", obj->name,
                     ARGS_REF (o->dimref));
          break;
        case 90:
          if (pair->value.u > 0xFFFF || o->pointrefs || n)
            {
              LOG_ERROR ("Invalid %s.num_pointrefs %u", obj->name,
                         (unsigned)pair->value.u);
              return pair;
            }
          o->num_pointrefs = pair->value.u;
          if (o->num_pointrefs)
            {
              o->pointrefs = (Dwg_BREAKDATA_pointref *)xcalloc (
                  o->num_pointrefs, sizeof (Dwg_BREAKDATA_pointref));
              if (!o->pointrefs)
                {
                  o->num_pointrefs = 0;
                  dxf_free_pair (pair);
                  return NULL;
                }
            }
          LOG_TRACE ("%s.num_pointrefs = %u [BL 90]\n", obj->name,
                     (unsigned)o->num_pointrefs);
          break;
        case 100: // AcDbBreakPointRef: the next pointref
          if (n >= o->num_pointrefs)
            {
              LOG_ERROR ("%s: too many pointrefs", obj->name);
              return pair;
            }
          ref = &o->pointrefs[n++];
          ref->parent = o;
          ref->line_index = -1;
          break;
        default:
          {
            int res;
            if (!ref)
              return pair;
            BREAKPOINTREF_PAIR (ref, res);
            if (res < 0)
              return NULL;
            if (!res)
              return pair;
            LOG_TRACE ("%s.pointrefs[%u]: %d [%d]\n", obj->name, n - 1,
                       pair->value.i, pair->code);
          }
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  if (n != o->num_pointrefs)
    {
      LOG_WARN ("%s: %u of %u pointrefs", obj->name, (unsigned)n,
                (unsigned)o->num_pointrefs);
      o->num_pointrefs = n;
    }
  return pair;
}

/* AcDbBreakPointRef as object: 71, 72, 91, 10, 11 and the subent path
   331*, 73, 92. PAIR is the first pair after the subclass marker. Returns
   the next pair after the object, the 0, or NULL on OOM. */
static Dxf_Pair *
add_BREAKPOINTREF (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                   Dxf_Pair *restrict pair)
{
  Dwg_Object_BREAKPOINTREF *ref = obj->tio.object->tio.BREAKPOINTREF;
  Dwg_Data *dwg = obj->parent;
  int res;

  ref->line_index = -1;
  while (pair && pair->code != 0)
    {
      BREAKPOINTREF_PAIR (ref, res);
      if (res < 0)
        return NULL;
      if (!res)
        return pair;
      LOG_TRACE ("%s: %d [%d]\n", obj->name, pair->value.i, pair->code);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

/* AcDbSpatialIndex: the bounding box as 6 40, num_hdls 90 with its 330,
   tree_size 90, the tree_data 310 chunks and the END marker 1.
   PAIR is the first pair after the subclass marker. NULL for success. */
static Dxf_Pair *
add_SPATIAL_INDEX (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                   Dxf_Pair *restrict pair)
{
  Dwg_Object_SPATIAL_INDEX *o = obj->tio.object->tio.SPATIAL_INDEX;
  Dwg_Data *dwg = obj->parent;
  BITCODE_BD *box[6];
  size_t len = 0;

  box[0] = &o->maxx_minx.x;
  box[1] = &o->maxx_minx.y;
  box[2] = &o->maxy_miny.x;
  box[3] = &o->maxy_miny.y;
  box[4] = &o->maxz_minz.x;
  box[5] = &o->maxz_minz.y;
  for (unsigned i = 0; i < 6; i++)
    {
      if (i)
        pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, "bounding box", 40);
      *box[i] = pair->value.d;
      LOG_TRACE ("%s.box[%u] = %f [BD 40]\n", obj->name, i, pair->value.d);
      dxf_free_pair (pair);
    }
  FIELD_BL (num_hdls, 90);
  free (o->hdls);
  o->hdls = NULL;
  if (o->num_hdls > 0xFFFFFF)
    {
      LOG_ERROR ("Invalid %s.num_hdls %u", obj->name, (unsigned)o->num_hdls);
      o->num_hdls = 0;
    }
  if (o->num_hdls)
    {
      o->hdls = (BITCODE_H *)xcalloc (o->num_hdls, sizeof (BITCODE_H));
      if (!o->hdls)
        {
          o->num_hdls = 0;
          return NULL;
        }
      for (unsigned i = 0; i < o->num_hdls; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, "hdls", 330);
          o->hdls[i] = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
          LOG_TRACE ("%s.hdls[%u] = " FORMAT_REF " [H 330]\n", obj->name, i,
                     ARGS_REF (o->hdls[i]));
          dxf_free_pair (pair);
        }
    }
  FIELD_BL (tree_size, 90);
  free (o->tree_data);
  {
    Dxf_Pair *next = dxf_read_pair (dat);
    o->tree_data = dxf_read_binary_chunks (dat, &next, 310, &len);
    pair = next;
  }
  if (!o->tree_data)
    {
      o->tree_size = 0;
      return pair;
    }
  if (len != o->tree_size)
    {
      LOG_WARN ("%s.tree_size %u != %" PRIuSIZE " bytes of tree_data",
                obj->name, (unsigned)o->tree_size, len);
      o->tree_size = (BITCODE_BL)len;
    }
  LOG_TRACE ("%s.tree_data: %" PRIuSIZE " bytes [TF 310]\n", obj->name, len);
  // not stored in DXF
  o->binary_size = 0;
  EXPECT_DXF (obj->name, "END ACDBSPATIALINDEX BINARY DATA", 1);
  dxf_free_pair (pair);
  return NULL;
}

static Dxf_Pair *
add_ASSOCPERSSUBENTMANAGER (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                            Dxf_Pair *restrict pair)
{
  Dwg_Object_ASSOCPERSSUBENTMANAGER *o
      = obj->tio.object->tio.ASSOCPERSSUBENTMANAGER;
  Dwg_Data *dwg = obj->parent;

  EXPECT_UINT_DXF ("class_version", 90, BL);
  FIELD_BL (naming_version, 90);
  FIELD_BL (unknown_0, 90);
  FIELD_BL (unknown_2, 90);

  FIELD_BL (last_step_id, 90);
  FIELD_BL (num_records, 90);
  FIELD_BL (num_steps, 90);
  free (o->steps);
  o->steps = NULL;
  if (o->num_steps > 0)
    {
      o->steps = (BITCODE_BL *)xcalloc (o->num_steps, sizeof (BITCODE_BL));
      if (!o->steps)
        {
          o->num_steps = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_steps; i++)
        {
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 90)
            return pair;
          o->steps[i] = pair->value.u;
          LOG_TRACE ("%s.steps[%d] = %u [BL %d]\n", obj->name, i,
                     pair->value.u, pair->code);
          dxf_free_pair (pair);
        }
    }

  FIELD_BL (num_subents, 90);
  free (o->subents);
  o->subents = NULL;
  if (o->num_subents > 0)
    {
      o->subents = (BITCODE_BL *)xcalloc (o->num_subents, sizeof (BITCODE_BL));
      if (!o->subents)
        {
          o->num_subents = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_subents; i++)
        {
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 90)
            return pair;
          o->subents[i] = pair->value.u;
          LOG_TRACE ("%s.subents[%d] = %u [BL %d]\n", obj->name, i,
                     pair->value.u, pair->code);
          dxf_free_pair (pair);
        }
    }

  // only with the version 2, the 290 with every version
  if (o->class_version == 2)
    {
      FIELD_BL (num_used_ids, 90);
    }

  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 290)
    return pair;
  o->is_created_in_hammer_beta2 = pair->value.i ? 1 : 0;
  LOG_TRACE ("%s.is_created_in_hammer_beta2 = %d [B %d]\n", obj->name,
             o->is_created_in_hammer_beta2, pair->code);
  dxf_free_pair (pair);
  return NULL;
}

/* read the next pair, expect the DXF code, and set the BL. Returns 1 for a
   failure, with the pair (or NULL at EOF) in failpair. */
static int
dxf_expect_BL (Bit_Chain *restrict dat, const char *restrict name,
               const char *restrict field, const int code,
               BITCODE_BL *restrict value, Dxf_Pair **failpair)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  if (!pair || pair->code != code)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s", name,
                 pair ? pair->code : -1, code, field);
      *failpair = pair;
      return 1;
    }
  *value = pair->value.u;
  LOG_TRACE ("%s.%s = %u [BL %d]\n", name, field, pair->value.u, code);
  dxf_free_pair (pair);
  return 0;
}

/* read the next pair, expect the DXF code, and set the handle with the given
   code as in the DWG, absolute: dwg_add_handleref with an obj would make a
   soft pointer relative. Returns 1 for a failure, with the pair (or NULL at
   EOF) in failpair. */
static int
dxf_expect_H (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
              const char *restrict name, const char *restrict field,
              const int code, const BITCODE_RC hcode, BITCODE_H *restrict hdl,
              Dxf_Pair **failpair)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  if (!pair || pair->code != code)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s", name,
                 pair ? pair->code : -1, code, field);
      *failpair = pair;
      return 1;
    }
  if (pair->value.h)
    {
      *hdl = dwg_add_handleref (dwg, hcode, pair->value.h, NULL);
      LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n", name, field,
                 ARGS_REF (*hdl), code);
    }
  dxf_free_pair (pair);
  return 0;
}

/* read the next pair, expect the DXF code, and set the integer. Returns 1
   for a failure, with the pair (or NULL at EOF) in failpair. */
static int
dxf_expect_int (Bit_Chain *restrict dat, const char *restrict name,
                const char *restrict field, const int code,
                int *restrict value, Dxf_Pair **failpair)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  if (!pair || pair->code != code)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s", name,
                 pair ? pair->code : -1, code, field);
      *failpair = pair;
      return 1;
    }
  *value = pair->value.i;
  LOG_TRACE ("%s.%s = %d [%d]\n", name, field, pair->value.i, code);
  dxf_free_pair (pair);
  return 0;
}

/* The AcDbAssocParamBasedActionBody until r2010, after its subclass. Without
   values the l5 and assocdep follow if has_dep. Returns
   1 for a failure, with the pair (or NULL at EOF) in failpair. */
static int
dxf_read_pab (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
              Dwg_ASSOCPARAMBASEDACTIONBODY *restrict pab, const bool has_dep,
              Dxf_Pair **failpair)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL i;

  if (dxf_expect_BL (dat, obj->name, "pab.version", 90, &pab->version,
                     failpair))
    return 1;
  if (dxf_expect_BL (dat, obj->name, "pab.minor", 90, &pab->minor, failpair))
    return 1;
  if (dxf_expect_BL (dat, obj->name, "pab.num_deps", 90, &pab->num_deps,
                     failpair))
    return 1;
  if (pab->num_deps > 1000)
    {
      LOG_ERROR ("Invalid %s.pab.num_deps %u", obj->name, pab->num_deps);
      pab->num_deps = 0;
      *failpair = NULL;
      return 1;
    }
  if (pab->num_deps)
    {
      pab->deps = (BITCODE_H *)xcalloc (pab->num_deps, sizeof (BITCODE_H));
      if (!pab->deps)
        {
          pab->num_deps = 0;
          *failpair = NULL;
          return 1;
        }
    }
  for (i = 0; i < pab->num_deps; i++)
    {
      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 360)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected 360 for deps",
                     obj->name, pair ? pair->code : -1);
          *failpair = pair;
          return 1;
        }
      pab->deps[i] = dwg_add_handleref (dwg, 3, pair->value.h, NULL);
      LOG_TRACE ("%s.pab.deps[%u] = " FORMAT_REF " [H 360]\n", obj->name, i,
                 ARGS_REF (pab->deps[i]));
      dxf_free_pair (pair);
    }
  if (dxf_expect_BL (dat, obj->name, "pab.l4", 90, &pab->l4, failpair))
    return 1;
  if (dxf_expect_BL (dat, obj->name, "pab.num_values", 90, &pab->num_values,
                     failpair))
    return 1;
  if (pab->num_values > 1000)
    {
      LOG_ERROR ("Invalid %s.pab.num_values %u", obj->name, pab->num_values);
      pab->num_values = 0;
      *failpair = NULL;
      return 1;
    }
  if (pab->num_values)
    {
      BITCODE_BL j;
      pab->values = (Dwg_VALUEPARAM *)xcalloc (pab->num_values,
                                               sizeof (Dwg_VALUEPARAM));
      if (!pab->values)
        {
          pab->num_values = 0;
          *failpair = NULL;
          return 1;
        }
      for (j = 0; j < pab->num_values; j++)
        {
          pab->values[j].parent = obj->tio.object;
          if (!add_VALUEPARAMs (dwg, dat, &pab->values[j]))
            {
              pab->num_values = j + 1; // to free the partial one
              *failpair = NULL;
              return 1;
            }
        }
      return 0;
    }
  if (!has_dep)
    return 0;
  if (dxf_expect_BL (dat, obj->name, "pab.l5", 90, &pab->l5, failpair))
    return 1;
  return dxf_expect_H (dat, dwg, obj->name, "pab.assocdep", 330, 4,
                       &pab->assocdep, failpair);
}

/* ACDBASSOCALIGNEDDIMACTIONBODY and ACDBASSOC3POINTANGULARDIMACTIONBODY,
   with the same layout up to the dimension_node. The first pair is the 90
   after the AcDbAssocActionBody subclass. Until r2010 the
   AcDbAssocParamBasedActionBody follows, since r2013 just the assoc_dep,
   then the own subclass. NULL for success. */
static Dxf_Pair *
add_ASSOCALIGNEDDIMACTIONBODY (Dwg_Object *restrict obj,
                               Bit_Chain *restrict dat, Dxf_Pair *pair)
{
  Dwg_Object_ASSOCALIGNEDDIMACTIONBODY *o
      = obj->tio.object->tio.ASSOCALIGNEDDIMACTIONBODY;
  Dwg_Data *dwg = obj->parent;

  if (!pair || pair->code != 90)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected 90 for aab_version",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  o->aab_version = o->aaab_version = (BITCODE_BS)pair->value.u;
  LOG_TRACE ("%s.aab_version = %u [BS 90]\n", obj->name, pair->value.u);
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  if (pair && pair->code == 100) // r2010: AcDbAssocParamBasedActionBody
    {
      if (!pair->value.s.ptr
          || strNE (pair->value.s.ptr, "AcDbAssocParamBasedActionBody"))
        {
          LOG_ERROR ("%s: Unexpected subclass %s", obj->name,
                     pair->value.s.ptr ? pair->value.s.ptr : "");
          return pair;
        }
      dxf_free_pair (pair);
      if (dxf_read_pab (obj, dat, &o->pab, true, &pair))
        return pair;
    }
  else // r2013+
    {
      // 90 0, 330 assoc_dep
      if (!pair || pair->code != 90)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected 90", obj->name,
                     pair ? pair->code : -1);
          return pair;
        }
      dxf_free_pair (pair);
      if (dxf_expect_H (dat, dwg, obj->name, "assoc_dep", 330, 4,
                        &o->assoc_dep, &pair))
        return pair;
    }
  // the own subclass
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  FIELD_BL (class_version, 90);
  if (dxf_expect_H (dat, dwg, obj->name, "read_node", 330, 4, &o->read_node,
                    &pair))
    return pair;
  if (dxf_expect_H (dat, dwg, obj->name, "dimension_node", 330, 4,
                    &o->dimension_node, &pair))
    return pair;
  if (obj->fixedtype == DWG_TYPE_ASSOC3POINTANGULARDIMACTIONBODY)
    {
      Dwg_Object_ASSOC3POINTANGULARDIMACTIONBODY *_o
          = obj->tio.object->tio.ASSOC3POINTANGULARDIMACTIONBODY;
      if (dxf_expect_H (dat, dwg, obj->name, "assocdep", 330, 4, &_o->assocdep,
                        &pair))
        return pair;
    }
  return NULL;
}

/* the objects with the AcDbAssocPathBasedSurfaceActionBody fields, which are
   in the test data: the others are untested */
static bool
is_ASSOCSURFACEACTIONBODY (const Dwg_Object *obj)
{
  switch (obj->fixedtype)
    {
    case DWG_TYPE_ASSOCBLENDSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCEXTENDSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCEXTRUDEDSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCFILLETSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCLOFTEDSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCNETWORKSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCOFFSETSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCPLANESURFACEACTIONBODY:
    case DWG_TYPE_ASSOCPATCHSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCREVOLVEDSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCSWEPTSURFACEACTIONBODY:
    case DWG_TYPE_ASSOCTRIMSURFACEACTIONBODY:
      return true;
    default:
      return false;
    }
}

/* The ACDBASSOC*SURFACEACTIONBODY objects with the AcDbAssocActionBody,
   AcDbAssocSurfaceActionBody and AcDbAssocPathBasedSurfaceActionBody
   subclasses. The first pair is the 90 after the AcDbAssocActionBody
   subclass. Until r2010 the AcDbAssocParamBasedActionBody follows. The
   fields of the own subclass are set by their DXF code in the dynapi order.
   Returns the next pair, the 0 of the next object. */
static Dxf_Pair *
add_ASSOCSURFACEACTIONBODY (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                            Dxf_Pair *pair)
{
  // the head is the same in all of them
  Dwg_Object_ASSOCEXTRUDEDSURFACEACTIONBODY *o
      = obj->tio.object->tio.ASSOCEXTRUDEDSURFACEACTIONBODY;
  Dwg_ASSOCSURFACEACTIONBODY *sab = &o->sab;
  Dwg_Data *dwg = obj->parent;
  const Dwg_DYNAPI_field *fields = dwg_dynapi_entity_fields (obj->name);
  const Dwg_DYNAPI_field *f;
  unsigned used = 0;
  unsigned short tail = 0xffff;
  int v;

  if (!fields || !pair || pair->code != 90)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected 90 for aab_version",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  o->aab_version = pair->value.u;
  LOG_TRACE ("%s.aab_version = %u [BL 90]\n", obj->name, pair->value.u);
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  if (pair && pair->code == 100 && pair->value.s.ptr
      && strEQc (pair->value.s.ptr, "AcDbAssocParamBasedActionBody"))
    {
      dxf_free_pair (pair);
      if (dxf_read_pab (obj, dat, &o->pab, false, &pair))
        return pair;
      pair = dxf_read_pair (dat);
    }
  if (!pair || pair->code != 100 || !pair->value.s.ptr
      || strNE (pair->value.s.ptr, "AcDbAssocSurfaceActionBody"))
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the "
                 "AcDbAssocSurfaceActionBody subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  if (dxf_expect_BL (dat, obj->name, "sab.version", 90, &sab->version, &pair)
      || dxf_expect_H (dat, dwg, obj->name, "sab.assocdep", 330, 5,
                       &sab->assocdep, &pair)
      || dxf_expect_int (dat, obj->name, "sab.is_semi_assoc", 290, &v, &pair))
    return pair;
  sab->is_semi_assoc = v ? 1 : 0;
  if (dxf_expect_BL (dat, obj->name, "sab.action_step_id", 90,
                     &sab->action_step_id, &pair)
      || dxf_expect_int (dat, obj->name,
                         "sab.has_transform_after_initial_creation", 290, &v,
                         &pair))
    return pair;
  sab->has_transform_after_initial_creation = v ? 1 : 0;
  if (sab->has_transform_after_initial_creation)
    {
      int i;
      free (sab->transform_after_initial_creation);
      sab->transform_after_initial_creation
          = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
      if (!sab->transform_after_initial_creation)
        return NULL;
      for (i = 0; i < 16; i++)
        {
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 40)
            {
              LOG_ERROR ("%s: Unexpected DXF code %d, expected 40 for "
                         "sab.transform_after_initial_creation",
                         obj->name, pair ? pair->code : -1);
              return pair;
            }
          sab->transform_after_initial_creation[i] = pair->value.d;
          LOG_TRACE ("%s.sab.transform_after_initial_creation[%d] = %f "
                     "[BD 40]\n",
                     obj->name, i, pair->value.d);
          dxf_free_pair (pair);
        }
    }
  if (dxf_expect_int (dat, obj->name, "sab.previous_evaluation_status", 70, &v,
                      &pair))
    return pair;
  sab->previous_evaluation_status = (BITCODE_BS)v;
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100 || !pair->value.s.ptr)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  // not with the fillet and the offset surface
  if (strEQc (pair->value.s.ptr, "AcDbAssocPathBasedSurfaceActionBody"))
    {
      dxf_free_pair (pair);
      if (dxf_expect_BL (dat, obj->name, "pbsab_status", 90, &o->pbsab_status,
                         &pair))
        return pair;
      // the own subclass
      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 100)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                     obj->name, pair ? pair->code : -1);
          return pair;
        }
    }
  dxf_free_pair (pair);

  // The own fields start with class_version
  for (f = fields; f->name; f++)
    if (strEQc (f->name, "class_version"))
      {
        tail = f->offset;
        break;
      }
  pair = dxf_read_pair (dat);
  while (pair && pair->code != 0)
    {
      unsigned idx = 0;
      int found = 0;
      for (f = fields; f->name; f++, idx++)
        {
          if (f->offset < tail || f->dxf != pair->code || idx >= 32
              || (used & (1U << idx)))
            continue;
          used |= 1U << idx;
          found = 1;
          if (strEQc (f->type, "2RD") || strEQc (f->type, "3BD"))
            {
              double *pt = (double *)((char *)o + f->offset);
              const int n = *f->type - '0';
              int k;
              pt[0] = pair->value.d;
              for (k = 1; k < n; k++)
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  if (!pair || pair->code != f->dxf + 10 * k)
                    {
                      LOG_ERROR (
                          "%s: Unexpected DXF code %d, expected %d for %s",
                          obj->name, pair ? pair->code : -1, f->dxf + 10 * k,
                          f->name);
                      return pair;
                    }
                  pt[k] = pair->value.d;
                }
              LOG_TRACE ("%s.%s = (%f, %f", obj->name, f->name, pt[0], pt[1]);
              if (n == 3)
                LOG_TRACE (", %f", pt[2]);
              LOG_TRACE (") [%s %d]\n", f->type, f->dxf);
            }
          else
            {
              dwg_dynapi_entity_set_value (o, obj->name, f->name,
                                           dxf_val (pair, f->size), 1);
              LOG_TRACE ("%s.%s = %d [%s %d]\n", obj->name, f->name,
                         pair->value.i, f->type, pair->code);
            }
          break;
        }
      if (!found)
        LOG_WARN ("%s: Unhandled DXF code %d", obj->name, pair->code);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

/* The head of all ASSOC*ACTIONPARAM, the AcDbAssocActionParam subclass which
   was just read: is_r2013 (90), since r2013 the aap_version (90), and the
   name (1). NULL for success. */
static Dxf_Pair *
dxf_read_AcDbAssocActionParam (Dwg_Object *restrict obj,
                               Bit_Chain *restrict dat)
{
  // all the ASSOC*ACTIONPARAM start with the same fields
  void *o = obj->tio.object->tio.ASSOCACTIONPARAM;
  Dxf_Pair *pair;

  FIELD_BS (is_r2013, 90);
  pair = dxf_read_pair (dat);
  if (pair && pair->code == 90) // since r2013
    {
      BITCODE_BL aap_version = pair->value.u;
      dwg_dynapi_entity_set_value (o, obj->name, "aap_version", &aap_version,
                                   1);
      LOG_TRACE ("%s.aap_version = %u [BL 90]\n", obj->name, aap_version);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  EXPECT_T_DXF ("name", 1);
  return NULL;
}

/* The AcDbAssocCompoundActionParam subclass of ASSOCCOMPOUNDACTIONPARAM and
   its children: the subclass marker, acap_version, bs1, num_params (all 90)
   and the params (360). NULL for success. *stop is set when the object ends
   early, with invalid or missing params. */
static Dxf_Pair *
dxf_read_AcDbAssocCompoundActionParam (Dwg_Object *restrict obj,
                                       Bit_Chain *restrict dat,
                                       int *restrict stop)
{
  Dwg_Object_ASSOCCOMPOUNDACTIONPARAM *o
      = obj->tio.object->tio.ASSOCCOMPOUNDACTIONPARAM;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL i;

  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  FIELD_BS (acap_version, 90);
  FIELD_BS (bs1, 90);
  FIELD_BL (num_params, 90);
  free (o->params);
  o->params = NULL;
  if (o->num_params > 5000)
    {
      LOG_ERROR ("Invalid %s.num_params %u", obj->name, o->num_params);
      o->num_params = 0;
      *stop = 1;
      return NULL;
    }
  if (o->num_params)
    {
      o->params = (BITCODE_H *)xcalloc (o->num_params, sizeof (BITCODE_H));
      if (!o->params)
        {
          o->num_params = 0;
          *stop = 1;
          return NULL;
        }
    }
  for (i = 0; i < o->num_params; i++)
    {
      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 360)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected 360 for params",
                     obj->name, pair ? pair->code : -1);
          return pair;
        }
      o->params[i] = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
      LOG_TRACE ("%s.params[%u] = " FORMAT_REF " [H 360]\n", obj->name, i,
                 ARGS_REF (o->params[i]));
      dxf_free_pair (pair);
    }
  return NULL;
}

/* ACDBASSOCCOMPOUNDACTIONPARAM. The AcDbAssocActionParam subclass was just
   read. NULL for success. */
static Dxf_Pair *
add_ASSOCCOMPOUNDACTIONPARAM (Dwg_Object *restrict obj,
                              Bit_Chain *restrict dat)
{
  Dxf_Pair *pair;
  int stop = 0;

  pair = dxf_read_AcDbAssocActionParam (obj, dat);
  if (pair)
    return pair;
  return dxf_read_AcDbAssocCompoundActionParam (obj, dat, &stop);
}

/* The ASSOC*ACTIONPARAM with an AcDbAssocSingleDependencyActionParam
   subclass, which are all in the test data: the AcDbAssocActionParam subclass
   was just read, then the AcDbAssocSingleDependencyActionParam subclass with
   the asdap_class_version (90) and the dep (330), and the own subclass.
   NULL for success. */
static Dxf_Pair *
add_ASSOCSINGLEDEPENDENCYACTIONPARAM (Dwg_Object *restrict obj,
                                      Bit_Chain *restrict dat)
{
  // all the ASSOC*ACTIONPARAM start with the same fields
  void *o = obj->tio.object->tio.ASSOCACTIONPARAM;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  pair = dxf_read_AcDbAssocActionParam (obj, dat);
  if (pair)
    return pair;
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  FIELD_BL (asdap_class_version, 90);
  pair = dxf_read_pair (dat);
  EXPECT_H_DXF ("dep", 4, 330, H);
  // the own subclass
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  switch (obj->fixedtype)
    {
    case DWG_TYPE_ASSOCFACEACTIONPARAM:
      FIELD_BL (class_version, 90);
      FIELD_BL (index, 90);
      break;
    case DWG_TYPE_ASSOCOBJECTACTIONPARAM:
      FIELD_BS (class_version, 90);
      break;
    case DWG_TYPE_ASSOCVERTEXACTIONPARAM:
      FIELD_BL (class_version, 90);
      FIELD_3BD (pt, 10);
      break;
    case DWG_TYPE_ASSOCASMBODYACTIONPARAM:
      FIELD_BL (class_version, 90);
      break;
    default:
      LOG_ERROR ("%s: Unhandled AcDbAssocSingleDependencyActionParam",
                 obj->name);
      break;
    }
  return NULL;
}

/* The child block of the ASSOCPOINTREFACTIONPARAM and
   ASSOCOSNAPPOINTREFACTIONPARAM, after the compound subclass: child_status,
   child_id (90), child_param (330) and with a child_id the h330_2, bl2 (90),
   h330_3. NULL for success. */
static Dxf_Pair *
dxf_read_AcDbAssocCompoundActionParamChild (Dwg_Object *restrict obj,
                                            Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCPOINTREFACTIONPARAM *o
      = obj->tio.object->tio.ASSOCPOINTREFACTIONPARAM;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BS (child_status, 90);
  FIELD_BL (child_id, 90);
  pair = dxf_read_pair (dat);
  EXPECT_H_DXF ("child_param", 3, 330, H);
  if (o->child_id)
    {
      pair = dxf_read_pair (dat);
      EXPECT_H_DXF ("h330_2", 3, 330, H);
      FIELD_BL (bl2, 90);
      pair = dxf_read_pair (dat);
      EXPECT_H_DXF ("h330_3", 3, 330, H);
    }
  return NULL;
}

/* ACDBASSOCOSNAPPOINTREFACTIONPARAM. The AcDbAssocActionParam subclass was
   just read. Then the compound subclass with its child, and the own subclass.
   NULL for success. */
static Dxf_Pair *
add_ASSOCOSNAPPOINTREFACTIONPARAM (Dwg_Object *restrict obj,
                                   Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCOSNAPPOINTREFACTIONPARAM *o
      = obj->tio.object->tio.ASSOCOSNAPPOINTREFACTIONPARAM;
  Dxf_Pair *pair;
  int stop = 0;

  pair = dxf_read_AcDbAssocActionParam (obj, dat);
  if (pair)
    return pair;
  pair = dxf_read_AcDbAssocCompoundActionParam (obj, dat, &stop);
  if (pair || stop)
    return pair;
  pair = dxf_read_AcDbAssocCompoundActionParamChild (obj, dat);
  if (pair)
    return pair;
  // the own subclass
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  FIELD_BS (status, 90);
  FIELD_RC (osnap_mode, 90);
  FIELD_BD (param, 40);
  return NULL;
}

/* ACDBASSOCPOINTREFACTIONPARAM. The AcDbAssocActionParam subclass was just
   read. Then the compound subclass with its child, and the own subclass
   without fields. NULL for success. */
static Dxf_Pair *
add_ASSOCPOINTREFACTIONPARAM (Dwg_Object *restrict obj,
                              Bit_Chain *restrict dat)
{
  Dxf_Pair *pair;
  int stop = 0;

  pair = dxf_read_AcDbAssocActionParam (obj, dat);
  if (pair)
    return pair;
  pair = dxf_read_AcDbAssocCompoundActionParam (obj, dat, &stop);
  if (pair || stop)
    return pair;
  pair = dxf_read_AcDbAssocCompoundActionParamChild (obj, dat);
  if (pair)
    return pair;
  // the own subclass
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  return NULL;
}

/* The BLOCK*CONSTRAINTPARAMETER. The AcDbBlockConstraintParameter subclass
   was just read, with the dependency (330), which is not the ownerhandle.
   NULL for success. */
static Dxf_Pair *
add_BLOCKCONSTRAINTPARAMETER (Dwg_Object *restrict obj,
                              Bit_Chain *restrict dat)
{
  void *o = obj->tio.object->tio.BLOCKLINEARCONSTRAINTPARAMETER;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = dxf_read_pair (dat);

  EXPECT_H_DXF ("dependency", 5, 330, H);
  return NULL;
}

/* BLOCKANGULARCONSTRAINTPARAMETER. The AcDbBlockAngularConstraintParameter
   subclass was just read: expr_name (305), expr_description (306), the
   center_pt (1011) and end_pt (1012), angle (140) and the
   orientation_on_both_grips (280). The value set follows. NULL for
   success. */
static Dxf_Pair *
add_BLOCKANGULARCONSTRAINTPARAMETER (Dwg_Object *restrict obj,
                                     Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKANGULARCONSTRAINTPARAMETER *o
      = obj->tio.object->tio.BLOCKANGULARCONSTRAINTPARAMETER;
  Dxf_Pair *pair;

  pair = dxf_read_pair (dat);
  EXPECT_T_DXF ("expr_name", 305);
  pair = dxf_read_pair (dat);
  EXPECT_T_DXF ("expr_description", 306);
  FIELD_3BD (center_pt, 1011);
  FIELD_3BD (end_pt, 1012);
  FIELD_BD (angle, 140);
  FIELD_B (orientation_on_both_grips, 280);
  return NULL;
}

/* The next pair must have this code, else *pair is the failing one. */
static int
dxf_next (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
          const char *restrict name, const char *restrict field)
{
  *pair = dxf_read_pair (dat);
  if (!*pair || (*pair)->code != code)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s", name,
                 *pair ? (*pair)->code : -1, code, field);
      return 0;
    }
  return 1;
}

/* Reads the 3 pairs code, code+10, code+20 into pt. All pairs are freed. */
static int
dxf_next_xyz (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
              BITCODE_3BD *restrict pt, const char *restrict name,
              const char *restrict field)
{
  int k;
  double v[3];
  for (k = 0; k < 3; k++)
    {
      if (!dxf_next (pair, dat, code + 10 * k, name, field))
        return 0;
      v[k] = (*pair)->value.d;
      dxf_free_pair (*pair);
      *pair = NULL;
    }
  pt->x = v[0];
  pt->y = v[1];
  pt->z = v[2];
  LOG_TRACE ("%s.%s = (%f, %f, %f) [3BD %d]\n", name, field, pt->x, pt->y,
             pt->z, code);
  return 1;
}

/* POINTCLOUD. The AcDbPointCloud subclass was just read. NULL for success. */
static Dxf_Pair *
add_POINTCLOUD (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Entity_POINTCLOUD *o = obj->tio.entity->tio.POINTCLOUD;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i;

  // a re-read replaces the arrays
  if (o->source_files)
    {
      for (i = 0; i < o->num_source_files; i++)
        free (o->source_files[i]);
      free (o->source_files);
      o->source_files = NULL;
      o->num_source_files = 0;
    }
  if (o->clippings)
    {
      for (i = 0; i < o->num_clippings; i++)
        free (o->clippings[i].vertices);
      free (o->clippings);
      o->clippings = NULL;
      o->num_clippings = 0;
    }

#  define NEXT_BD(field, dxf)                                                   \
  if (!dxf_next (&pair, dat, dxf, obj->name, #field))                         \
    return pair;                                                              \
  o->intensity_style.field = pair->value.d;                                   \
  LOG_TRACE ("%s.intensity_style.%s = %f [BD %d]\n", obj->name, #field,       \
             pair->value.d, dxf);                                             \
  dxf_free_pair (pair);                                                       \
  pair = NULL

  FIELD_BS (class_version, 70);
  FIELD_3BD (origin, 10);
  FIELD_T (saved_filename, 1);
  FIELD_BL (num_source_files, 90);
  if (o->num_source_files)
    {
      if (o->num_source_files > 100000)
        {
          LOG_ERROR ("Invalid %s.num_source_files %u", obj->name,
                     o->num_source_files);
          o->num_source_files = 0;
          return NULL;
        }
      o->source_files
          = (BITCODE_T *)xcalloc (o->num_source_files, sizeof (BITCODE_T));
      if (!o->source_files)
        {
          o->num_source_files = 0;
          return NULL;
        }
      for (i = 0; i < o->num_source_files; i++)
        {
          if (!dxf_next (&pair, dat, 2, obj->name, "source_files"))
            return pair;
          o->source_files[i] = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.source_files[%u] = \"%s\" [T 2]\n", obj->name, i,
                     pair->value.s.ptr);
          dxf_free_pair (pair);
          pair = NULL;
        }
    }
  FIELD_3BD (extents_min, 11);
  FIELD_3BD (extents_max, 12);
  // 160 since r2010, before the high and low half as 91 and 92
  pair = dxf_read_pair (dat);
  if (pair && pair->code == 160)
    o->numpoints = pair->value.rll;
  else if (pair && pair->code == 91)
    {
      const uint64_t hi = pair->value.u;
      dxf_free_pair (pair);
      if (!dxf_next (&pair, dat, 92, obj->name, "numpoints"))
        return pair;
      o->numpoints = (hi << 32) | pair->value.u;
    }
  else
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected 160 or 91 for "
                 "numpoints",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  LOG_TRACE ("%s.numpoints = " FORMAT_RLL " [RLL %d]\n", obj->name,
             o->numpoints, pair->code);
  dxf_free_pair (pair);
  pair = NULL;
  FIELD_T (ucs_name, 3);
  FIELD_3BD (ucs_origin, 13);
  FIELD_3BD (ucs_x_dir, 210);
  FIELD_3BD (ucs_y_dir, 211);
  FIELD_3BD (ucs_z_dir, 212);
  if (o->class_version > 1)
    {
      FIELD_HANDLE (pointclouddef, 4, 340);
      FIELD_HANDLE (reactor, 3, 360);
      FIELD_B (show_intensity, 290);
      FIELD_BS (intensity_scheme, 71);
      NEXT_BD (min_intensity, 40);
      NEXT_BD (max_intensity, 41);
      NEXT_BD (intensity_low_treshold, 42);
      NEXT_BD (intensity_high_treshold, 43);
      FIELD_B (show_clipping, 291);
      FIELD_BL (num_clippings, 93);
      if (o->num_clippings > 10000)
        {
          LOG_ERROR ("Invalid %s.num_clippings %u", obj->name,
                     o->num_clippings);
          o->num_clippings = 0;
          return NULL;
        }
      if (o->num_clippings)
        {
          o->clippings = (Dwg_POINTCLOUD_Clippings *)xcalloc (
              o->num_clippings, sizeof (Dwg_POINTCLOUD_Clippings));
          if (!o->clippings)
            {
              o->num_clippings = 0;
              return NULL;
            }
        }
      // the codes 72, 94 and 14 plus the index
      for (i = 0; i < o->num_clippings; i++)
        {
          Dwg_POINTCLOUD_Clippings *c = &o->clippings[i];
          BITCODE_BL j;
          c->parent = o;
          if (!dxf_next (&pair, dat, 72 + (int)i, obj->name, "clippings.type"))
            return pair;
          c->type = (BITCODE_BS)pair->value.i;
          LOG_TRACE ("%s.clippings[%u].type = %d [BS %d]\n", obj->name, i,
                     pair->value.i, pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          c->num_vertices = c->type == 3 ? 0 : 2; // box or rectangle
          if (c->type == 3)                       // polygon
            {
              if (!dxf_next (&pair, dat, 94 + (int)i, obj->name,
                             "clippings.num_vertices"))
                return pair;
              c->num_vertices = pair->value.u;
              dxf_free_pair (pair);
              pair = NULL;
              if (c->num_vertices > 100000)
                {
                  LOG_ERROR ("Invalid %s.clippings.num_vertices %u", obj->name,
                             c->num_vertices);
                  c->num_vertices = 0;
                  return NULL;
                }
            }
          if (c->num_vertices)
            {
              c->vertices = (BITCODE_2RD *)xcalloc (c->num_vertices,
                                                    sizeof (BITCODE_2RD));
              if (!c->vertices)
                {
                  c->num_vertices = 0;
                  return NULL;
                }
            }
          for (j = 0; j < c->num_vertices; j++)
            {
              if (!dxf_next (&pair, dat, 14 + (int)i, obj->name,
                             "clippings.vertices"))
                return pair;
              c->vertices[j].x = pair->value.d;
              dxf_free_pair (pair);
              if (!dxf_next (&pair, dat, 24 + (int)i, obj->name,
                             "clippings.vertices"))
                return pair;
              c->vertices[j].y = pair->value.d;
              LOG_TRACE ("%s.clippings[%u].vertices[%u] = (%f, %f) [2RD "
                         "%d]\n",
                         obj->name, i, j, c->vertices[j].x, c->vertices[j].y,
                         14 + (int)i);
              dxf_free_pair (pair);
              pair = NULL;
            }
        }
    }
#  undef NEXT_BD
  return NULL;
}

/* POINTCLOUDEX. The AcDbPointCloudEx subclass was just read. NULL for
   success. */
static Dxf_Pair *
add_POINTCLOUDEX (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Entity_POINTCLOUDEX *o = obj->tio.entity->tio.POINTCLOUDEX;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i;

  // a re-read replaces the arrays
  if (o->croppings)
    {
      for (i = 0; i < o->num_croppings; i++)
        free (o->croppings[i].pts);
      free (o->croppings);
      o->croppings = NULL;
      o->num_croppings = 0;
    }
  free (o->invisible_scans);
  o->invisible_scans = NULL;
  o->num_invisible_scans = 0;
  free (o->invisible_regions);
  o->invisible_regions = NULL;
  o->num_invisible_regions = 0;

  FIELD_BS (class_version, 70);
  FIELD_3BD (extents_min, 10);
  FIELD_3BD (extents_max, 11);
  FIELD_3BD (ucs_origin, 12);
  FIELD_3BD (ucs_x_dir, 210);
  FIELD_3BD (ucs_y_dir, 211);
  FIELD_3BD (ucs_z_dir, 212);
  FIELD_B (is_locked, 290);
  FIELD_HANDLE (pointclouddefex, 5, 340);
  FIELD_HANDLE (reactor, 3, 360);
  FIELD_T (name, 1);
  FIELD_B (geolocate, 291);
  if (o->geolocate)
    {
      FIELD_T (geo_coordsys_id, 1);
    }
  FIELD_BS (stylization_type, 71);
  FIELD_T (intensity_colorscheme, 1);
  FIELD_T (cur_colorscheme, 1);
  FIELD_T (classification_colorscheme, 1);
  FIELD_BD (elevation_min, 40);
  FIELD_BD (elevation_max, 41);
  FIELD_BL (intensity_min, 90);
  FIELD_BL (intensity_max, 91);
  FIELD_BS (intensity_out_of_range_behavior, 71);
  FIELD_BS (elevation_out_of_range_behavior, 72);
  FIELD_B (elevation_apply_to_fixed_range, 292);
  FIELD_B (intensity_as_gradient, 293);
  FIELD_B (elevation_as_gradient, 294);
  FIELD_B (show_cropping, 295);
  FIELD_BL (num_croppings, 92);
  if (o->num_croppings > 100000)
    {
      LOG_ERROR ("Invalid %s.num_croppings %u", obj->name, o->num_croppings);
      o->num_croppings = 0;
      return NULL;
    }
  if (o->num_croppings)
    {
      o->croppings = (Dwg_POINTCLOUDEX_Croppings *)xcalloc (
          o->num_croppings, sizeof (Dwg_POINTCLOUDEX_Croppings));
      if (!o->croppings)
        {
          o->num_croppings = 0;
          return NULL;
        }
    }
  for (i = 0; i < o->num_croppings; i++)
    {
      Dwg_POINTCLOUDEX_Croppings *c = &o->croppings[i];
      BITCODE_BL j;
      c->parent = o;
      if (!dxf_next (&pair, dat, 280, obj->name, "croppings.type"))
        return pair;
      c->type = pair->value.i;
      dxf_free_pair (pair);
      if (!dxf_next (&pair, dat, 290, obj->name, "croppings.is_inside"))
        return pair;
      c->is_inside = pair->value.i;
      dxf_free_pair (pair);
      if (!dxf_next (&pair, dat, 290, obj->name, "croppings.is_inverted"))
        return pair;
      c->is_inverted = pair->value.i;
      dxf_free_pair (pair);
      pair = NULL;
      if (!dxf_next_xyz (&pair, dat, 13, &c->crop_plane, obj->name,
                         "croppings.crop_plane")
          || !dxf_next_xyz (&pair, dat, 213, &c->crop_x_dir, obj->name,
                            "croppings.crop_x_dir")
          || !dxf_next_xyz (&pair, dat, 213, &c->crop_y_dir, obj->name,
                            "croppings.crop_y_dir"))
        return pair;
      if (!dxf_next (&pair, dat, 93, obj->name, "croppings.num_pts"))
        return pair;
      c->num_pts = pair->value.u;
      dxf_free_pair (pair);
      pair = NULL;
      if (c->num_pts > 1000000)
        {
          LOG_ERROR ("Invalid %s.croppings.num_pts %u", obj->name, c->num_pts);
          c->num_pts = 0;
          return NULL;
        }
      if (c->num_pts)
        {
          c->pts = (BITCODE_3BD *)xcalloc (c->num_pts, sizeof (BITCODE_3BD));
          if (!c->pts)
            {
              c->num_pts = 0;
              return NULL;
            }
        }
      for (j = 0; j < c->num_pts; j++)
        if (!dxf_next_xyz (&pair, dat, 13, &c->pts[j], obj->name,
                           "croppings.pts"))
          return pair;
    }
  // the scans and regions which are switched off
  FIELD_BL (num_invisible_scans, 93);
  if (o->num_invisible_scans > 100000)
    {
      LOG_ERROR ("Invalid %s.num_invisible_scans %u", obj->name,
                 o->num_invisible_scans);
      o->num_invisible_scans = 0;
      return NULL;
    }
  if (o->num_invisible_scans)
    {
      o->invisible_scans
          = (BITCODE_T *)xcalloc (o->num_invisible_scans, sizeof (BITCODE_T));
      if (!o->invisible_scans)
        {
          o->num_invisible_scans = 0;
          return NULL;
        }
    }
  for (i = 0; i < o->num_invisible_scans; i++)
    {
      if (!dxf_next (&pair, dat, 1, obj->name, "invisible_scans"))
        return pair;
      o->invisible_scans[i] = dxf_add_T (dwg, pair->value.s.ptr);
      dxf_free_pair (pair);
      pair = NULL;
    }
  FIELD_BL (num_invisible_regions, 93);
  if (o->num_invisible_regions > 100000)
    {
      LOG_ERROR ("Invalid %s.num_invisible_regions %u", obj->name,
                 o->num_invisible_regions);
      o->num_invisible_regions = 0;
      return NULL;
    }
  if (o->num_invisible_regions)
    {
      o->invisible_regions = (BITCODE_BL *)xcalloc (o->num_invisible_regions,
                                                    sizeof (BITCODE_BL));
      if (!o->invisible_regions)
        {
          o->num_invisible_regions = 0;
          return NULL;
        }
    }
  for (i = 0; i < o->num_invisible_regions; i++)
    {
      if (!dxf_next (&pair, dat, 93, obj->name, "invisible_regions"))
        return pair;
      o->invisible_regions[i] = pair->value.u;
      dxf_free_pair (pair);
      pair = NULL;
    }
  return NULL;
}

/* POINTCLOUDDEF. The AcDbPointCloudDef subclass was just read: the
   numpoints are the 91 (hi) and 92 (lo) pair. NULL for success. */
static Dxf_Pair *
add_POINTCLOUDDEF (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_POINTCLOUDDEF *o = obj->tio.object->tio.POINTCLOUDDEF;
  Dxf_Pair *pair = NULL;
  BITCODE_RLL hi;

  FIELD_BL (class_version, 90);
  FIELD_T (source_filename, 1);
  FIELD_B (is_loaded, 280);
  if (!dxf_next (&pair, dat, 91, obj->name, "numpoints"))
    return pair;
  hi = (BITCODE_RLL)pair->value.u;
  dxf_free_pair (pair);
  if (!dxf_next (&pair, dat, 92, obj->name, "numpoints"))
    return pair;
  o->numpoints = (hi << 32) | (BITCODE_RLL)(pair->value.u & 0xffffffff);
  LOG_TRACE ("%s.numpoints = " FORMAT_RLL " [RLL 91+92]\n", obj->name,
             o->numpoints);
  dxf_free_pair (pair);
  pair = NULL;
  FIELD_3BD (extents_min, 10);
  FIELD_3BD (extents_max, 11);
  return NULL;
}

/* POINTCLOUDDEFEX. The AcDbPointCloudDefEx subclass was just read. NULL for
   success. */
static Dxf_Pair *
add_POINTCLOUDDEFEX (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_POINTCLOUDDEFEX *o = obj->tio.object->tio.POINTCLOUDDEFEX;
  Dxf_Pair *pair = NULL;

  FIELD_BL (class_version, 90);
  FIELD_T (source_filename, 1);
  FIELD_B (is_loaded, 280);
  FIELD_BL (numpoints, 160);
  FIELD_3BD (extents_min, 10);
  FIELD_3BD (extents_max, 11);
  return NULL;
}

/* The ramps of the POINTCLOUDCOLORMAP, num is already read. NULL for
   success. */
static Dxf_Pair *
add_POINTCLOUDCOLORMAP_ramps (Dwg_Object *restrict obj,
                              Bit_Chain *restrict dat, BITCODE_BL num,
                              Dwg_POINTCLOUDCOLORMAP_Ramp **restrict ramps)
{
  Dwg_Object_POINTCLOUDCOLORMAP *o = obj->tio.object->tio.POINTCLOUDCOLORMAP;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i, j;

  if (num > 100000)
    {
      LOG_ERROR ("Invalid %s ramps %u", obj->name, num);
      return NULL;
    }
  if (!num)
    return NULL;
  *ramps = (Dwg_POINTCLOUDCOLORMAP_Ramp *)xcalloc (
      num, sizeof (Dwg_POINTCLOUDCOLORMAP_Ramp));
  if (!*ramps)
    return NULL;
  for (i = 0; i < num; i++)
    {
      Dwg_POINTCLOUDCOLORMAP_Ramp *r = &(*ramps)[i];
      r->parent = o;
      if (o->class_version >= 4)
        {
          if (!dxf_next (&pair, dat, 1, obj->name, "ramp.guid"))
            return pair;
          r->guid = dxf_add_T (dwg, pair->value.s.ptr);
          dxf_free_pair (pair);
        }
      if (!dxf_next (&pair, dat, 70, obj->name, "ramp.class_version"))
        return pair;
      r->class_version = pair->value.i;
      dxf_free_pair (pair);
      if (!dxf_next (&pair, dat, 90, obj->name, "ramp.num_ramps"))
        return pair;
      r->num_ramps = pair->value.u;
      dxf_free_pair (pair);
      pair = NULL;
      if (r->num_ramps > 100000)
        {
          LOG_ERROR ("Invalid %s ramp.num_ramps %u", obj->name, r->num_ramps);
          r->num_ramps = 0;
          return NULL;
        }
      if (r->num_ramps)
        {
          r->ramps = (Dwg_ColorRamp *)xcalloc (r->num_ramps,
                                               sizeof (Dwg_ColorRamp));
          if (!r->ramps)
            {
              r->num_ramps = 0;
              return NULL;
            }
        }
      for (j = 0; j < r->num_ramps; j++)
        {
          Dwg_ColorRamp *c = &r->ramps[j];
          c->parent = r;
          if (o->class_version >= 4)
            {
              if (!dxf_next (&pair, dat, 91, obj->name, "ramps.color"))
                return pair;
              c->color = pair->value.u;
              dxf_free_pair (pair);
              if (!dxf_next (&pair, dat, 290, obj->name, "ramps.visibility"))
                return pair;
              c->visibility = pair->value.i;
              dxf_free_pair (pair);
            }
          else
            {
              if (!dxf_next (&pair, dat, 1, obj->name, "ramps.colorscheme"))
                return pair;
              c->colorscheme = dxf_add_T (dwg, pair->value.s.ptr);
              dxf_free_pair (pair);
            }
          pair = NULL;
        }
      if (o->class_version >= 4)
        {
          if (!dxf_next (&pair, dat, 1, obj->name, "ramp.name"))
            return pair;
          r->name = dxf_add_T (dwg, pair->value.s.ptr);
          dxf_free_pair (pair);
          pair = NULL;
        }
    }
  return NULL;
}

/* POINTCLOUDCOLORMAP. The AcDbPointCloudColorMap subclass was just read.
   NULL for success. */
static Dxf_Pair *
add_POINTCLOUDCOLORMAP (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_POINTCLOUDCOLORMAP *o = obj->tio.object->tio.POINTCLOUDCOLORMAP;
  Dxf_Pair *pair = NULL;

  FIELD_BS (class_version, 70);
  FIELD_T (def_intensity_colorscheme, 1);
  FIELD_T (def_elevation_colorscheme, 1);
  FIELD_T (def_classification_colorscheme, 1);
  FIELD_BL (num_colorramps, 90);
  pair = add_POINTCLOUDCOLORMAP_ramps (obj, dat, o->num_colorramps,
                                       &o->colorramps);
  if (pair)
    return pair;
  FIELD_BL (num_classification_colorramps, 90);
  return add_POINTCLOUDCOLORMAP_ramps (obj, dat,
                                       o->num_classification_colorramps,
                                       &o->classification_colorramps);
}

/* The next pair must be the code with the string marker. */
static int
dxf_next_marker (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
                 const char *restrict name, const char *restrict marker)
{
  if (!dxf_next (pair, dat, code, name, marker))
    return 0;
  if (!(*pair)->value.s.ptr || strcmp ((*pair)->value.s.ptr, marker))
    {
      LOG_ERROR ("%s: Unexpected DXF %d \"%s\", expected \"%s\"", name, code,
                 (*pair)->value.s.ptr ? (*pair)->value.s.ptr : "", marker);
      return 0;
    }
  dxf_free_pair (*pair);
  *pair = NULL;
  return 1;
}

static int
dxf_next_bl (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
             const char *restrict name, const char *restrict field,
             BITCODE_BL *restrict v)
{
  if (!dxf_next (pair, dat, code, name, field))
    return 0;
  *v = (*pair)->value.u;
  LOG_TRACE ("%s.%s = %u [BL %d]\n", name, field, *v, code);
  dxf_free_pair (*pair);
  *pair = NULL;
  return 1;
}

static int
dxf_next_bd (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
             const char *restrict name, const char *restrict field,
             BITCODE_BD *restrict v)
{
  if (!dxf_next (pair, dat, code, name, field))
    return 0;
  *v = (*pair)->value.d;
  LOG_TRACE ("%s.%s = %f [BD %d]\n", name, field, *v, code);
  dxf_free_pair (*pair);
  *pair = NULL;
  return 1;
}

static int
dxf_next_t (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
            Dwg_Data *restrict dwg, const char *restrict name,
            const char *restrict field, BITCODE_T *restrict v)
{
  const char *s;
  if (!dxf_next (pair, dat, code, name, field))
    return 0;
  s = (*pair)->value.s.ptr ? (*pair)->value.s.ptr : "";
  *v = dxf_add_T (dwg, s);
  LOG_TRACE ("%s.%s = \"%s\" [T %d]\n", name, field, s, code);
  dxf_free_pair (*pair);
  *pair = NULL;
  return 1;
}

static int
dxf_next_h (Dxf_Pair **pair, Bit_Chain *restrict dat, int code,
            Dwg_Object *restrict obj, int htype, const char *restrict field,
            BITCODE_H *restrict v)
{
  if (!dxf_next (pair, dat, code, obj->name, field))
    return 0;
  if ((*pair)->value.h)
    {
      *v = dwg_add_handleref (obj->parent, htype, (*pair)->value.h, obj);
      LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n", obj->name, field,
                 ARGS_REF (*v), code);
    }
  dxf_free_pair (*pair);
  *pair = NULL;
  return 1;
}

/* Reads size bytes of 310 chunks. */
static int
dxf_next_binary (Dxf_Pair **pair, Bit_Chain *restrict dat,
                 const char *restrict name, const char *restrict field,
                 BITCODE_BL size, BITCODE_TF *restrict v)
{
  BITCODE_BL got = 0;
  if (size > 0x100000)
    {
      LOG_ERROR ("Invalid %s.%s size %u", name, field, size);
      return 0;
    }
  *v = (BITCODE_TF)xcalloc (size + 1, 1);
  if (!*v)
    return 0;
  while (got < size)
    {
      BITCODE_BL n;
      if (!dxf_next (pair, dat, 310, name, field))
        return 0;
      // the 310 chunks are already decoded from hex
      n = (*pair)->value.s.ptr ? (BITCODE_BL)(*pair)->value.s.len : 0;
      if (n > size - got)
        n = size - got;
      memcpy (&(*v)[got], (*pair)->value.s.ptr, n);
      got += n;
      dxf_free_pair (*pair);
      *pair = NULL;
      if (!n)
        break;
    }
  LOG_TRACE ("%s.%s = %u bytes [TF 310]\n", name, field, got);
  return 1;
}

#  define TC_MARKER(code, marker)                                               \
  if (!dxf_next_marker (&pair, dat, code, obj->name, marker))                 \
  return pair
#  define TC_BL(code, var, field)                                               \
  if (!dxf_next_bl (&pair, dat, code, obj->name, field, &(var)))             \
  return pair
#  define TC_BD(code, var, field)                                               \
  if (!dxf_next_bd (&pair, dat, code, obj->name, field, &(var)))             \
  return pair
#  define TC_T(code, var, field)                                                \
  if (!dxf_next_t (&pair, dat, code, dwg, obj->name, field, &(var)))         \
  return pair
#  define TC_H(code, htype, var, field)                                         \
  if (!dxf_next_h (&pair, dat, code, obj, htype, field, &(var)))             \
  return pair
#  define TC_ALLOC(num, items, type, field)                                     \
  if ((num) > 100000)                                                         \
    {                                                                         \
      LOG_ERROR ("Invalid %s.%s %u", obj->name, field, (unsigned)(num));      \
      (num) = 0;                                                              \
      return NULL;                                                            \
    }                                                                         \
  if (num)                                                                    \
    {                                                                         \
      items = (type *)xcalloc (num, sizeof (type));                           \
      if (!items)                                                             \
        {                                                                     \
          (num) = 0;                                                          \
          return NULL;                                                        \
        }                                                                     \
    }

/* 20.4.99 TABLE value, as written by TABLE_value_fields. r2007+ DXF values
   have the format_flags (93), the unit type, the format string, the value
   string and the ACVALUE_END marker. NULL for success. */
static Dxf_Pair *
add_TABLE_value (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                 Dwg_TABLE_value *restrict v)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  const int r2007 = dat->from_version >= R_2007;

  if (r2007)
    TC_BL (93, v->format_flags, "value.format_flags");
  TC_BL (90, v->data_type, "value.data_type");
  if (!(r2007 && (v->format_flags & 1)))
    switch (v->data_type)
      {
      case 0: /* kUnknown */
      case 1: /* kLong */
        TC_BL (91, v->data_long, "value.data_long");
        break;
      case 2: /* kDouble */
        TC_BD (140, v->data_double, "value.data_double");
        break;
      case 4:   /* kString */
      case 512: /* kGeneral, also written as string */
        if (!dxf_next (&pair, dat, 1, obj->name, "value.data_string"))
          return pair;
        if (v->data_type == 4 && dwg->header.version < R_2007)
          {
            v->data_string
                = dxf_add_T (dwg, pair->value.s.ptr ? pair->value.s.ptr : "");
            LOG_TRACE ("%s.value.data_string = \"%s\" [T %d]\n", obj->name,
                       pair->value.s.ptr ? pair->value.s.ptr : "", 1);
          }
        else if (dwg->header.version >= R_2007)
          {
            // stored as UTF-16LE bytes with the terminating zero
            const char *s = pair->value.s.ptr ? pair->value.s.ptr : "";
            char *u8 = dxf_to_utf8 (dwg, s);
            BITCODE_TU wstr = bit_utf8_to_TU (u8, 0);
            BITCODE_BL i, len = wstr ? (BITCODE_BL)bit_wcs2len (wstr) : 0;
            v->data_size = (len + 1) * 2;
            v->data_date = (BITCODE_TF)xcalloc (v->data_size, 1);
            for (i = 0; v->data_date && i < len; i++)
              {
                v->data_date[2 * i] = (BITCODE_RC)(wstr[i] & 0xff);
                v->data_date[2 * i + 1] = (BITCODE_RC)(wstr[i] >> 8);
              }
            free (wstr);
            dxf_free_utf8 (u8, s);
            if (!v->data_date)
              v->data_size = 0;
            LOG_TRACE ("%s.value.data_date = \"%s\" [TU %d]\n", obj->name, s,
                       1);
          }
        else
          {
            // kGeneral before R2007: the bytes with the terminating zero
            // in the codepage
            const char *s = pair->value.s.ptr ? pair->value.s.ptr : "";
            char *tv = dxf_to_TV (dwg, s);
            v->data_size = (BITCODE_BL)strlen (tv) + 1;
            v->data_date = (BITCODE_TF)xcalloc (v->data_size, 1);
            if (v->data_date)
              memcpy (v->data_date, tv, v->data_size);
            else
              v->data_size = 0;
            dxf_free_utf8 (tv, s);
            LOG_TRACE ("%s.value.data_date = \"%s\" [TF %d]\n", obj->name, s,
                       1);
          }
        dxf_free_pair (pair);
        pair = NULL;
        break;
      case 8: /* kDate */
        TC_BL (92, v->data_size, "value.data_size");
        if (!dxf_next_binary (&pair, dat, obj->name, "value.data_date",
                              v->data_size, &v->data_date))
          return pair;
        break;
      case 16: /* kPoint */
        TC_BL (92, v->data_size, "value.data_size");
        TC_BD (11, v->data_point.x, "value.data_point.x");
        TC_BD (21, v->data_point.y, "value.data_point.y");
        break;
      case 32: /* k3dPoint */
        TC_BL (92, v->data_size, "value.data_size");
        if (!dxf_next_xyz (&pair, dat, 11, (BITCODE_3BD *)&v->data_3dpoint,
                           obj->name, "value.data_3dpoint"))
          return pair;
        break;
      case 64: /* kObjectId */
        TC_H (330, 5, v->data_handle, "value.data_handle");
        break;
      default:
        LOG_ERROR ("Invalid %s.value.data_type %u", obj->name, v->data_type);
        return NULL;
      }
  if (r2007)
    {
      TC_BL (94, v->unit_type, "value.unit_type");
      TC_T (300, v->format_string, "value.format_string");
      if (v->unit_type != 12)
        TC_T (302, v->value_string, "value.value_string");
      TC_MARKER (304, "ACVALUE_END");
    }
  return NULL;
}

/* 301 CUSTOMDATA with the DATAMAP of name/value items. NULL for success. */
static Dxf_Pair *
add_TABLE_customdata (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                      BITCODE_BL *restrict num,
                      Dwg_TABLE_CustomDataItem **restrict items)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i;

  TC_MARKER (301, "CUSTOMDATA");
  TC_MARKER (1, "DATAMAP_BEGIN");
  TC_BL (90, *num, "num_customdata_items");
  TC_ALLOC (*num, *items, Dwg_TABLE_CustomDataItem, "num_customdata_items");
  for (i = 0; i < *num; i++)
    {
      Dwg_TABLE_CustomDataItem *item = &(*items)[i];
      TC_T (300, item->name, "customdata_items.name");
      TC_MARKER (301, "DATAMAP_VALUE");
      pair = add_TABLE_value (obj, dat, &item->value);
      if (pair)
        return pair;
    }
  TC_MARKER (309, "DATAMAP_END");
  return NULL;
}

/* DATALINK. The AcDbDataLink subclass was just read. After the update_status
   follow 94 with the number of linked objects (330), the hardowner (360),
   305 CUSTOMDATA, 1 DATAMAP_BEGIN, 90 num_customdata, the 300 key, 301
   DATAMAP_VALUE and the AcValue of each customdata, and 309 DATAMAP_END.
   NULL for success. */
static Dxf_Pair *
add_DATALINK (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_DATALINK *o = obj->tio.object->tio.DATALINK;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i;

  FIELD_T (data_adapter, 1);
  FIELD_T (description, 300);
  FIELD_T (tooltip, 301);
  FIELD_T (connection_string, 302);
  FIELD_BL (option, 90);
  FIELD_BL (update_option, 91);
  FIELD_BL (flags, 92);
  FIELD_BS (year, 170);
  FIELD_BS (month, 171);
  FIELD_BS (day, 172);
  FIELD_BS (hour, 173);
  FIELD_BS (minute, 174);
  FIELD_BS (seconds, 175);
  FIELD_BS (msec, 176);
  FIELD_BS (path_option, 177);
  FIELD_BL (status_flags, 93);
  FIELD_T (update_status, 304);
  TC_BL (94, o->num_deps, "num_deps");
  TC_ALLOC (o->num_deps, o->deps, BITCODE_H, "num_deps");
  for (i = 0; i < o->num_deps; i++)
    {
      // keep the null handles (330 0) as in the DWG, which has all of them
      if (!dxf_next (&pair, dat, 330, obj->name, "deps"))
        return pair;
      o->deps[i] = dwg_add_handleref (dwg, 4, pair->value.h, obj);
      LOG_TRACE ("%s.deps[%u] = " FORMAT_REF " [H 330]\n", obj->name, i,
                 ARGS_REF (o->deps[i]));
      dxf_free_pair (pair);
      pair = NULL;
    }
  TC_H (360, DWG_HDL_HARDOWN, o->hardowner, "hardowner");
  TC_MARKER (305, "CUSTOMDATA");
  TC_MARKER (1, "DATAMAP_BEGIN");
  TC_BL (90, o->num_customdata, "num_customdata");
  TC_ALLOC (o->num_customdata, o->customdata, Dwg_DATALINK_customdata,
            "num_customdata");
  for (i = 0; i < o->num_customdata; i++)
    {
      Dwg_DATALINK_customdata *c = &o->customdata[i];
      c->parent = o;
      TC_T (300, c->key, "customdata.key");
      TC_MARKER (301, "DATAMAP_VALUE");
      pair = add_TABLE_value (obj, dat, &c->value);
      if (pair)
        return pair;
    }
  TC_MARKER (309, "DATAMAP_END");
  return NULL;
}

/* A cell style in TABLEFORMAT_BEGIN/END markers. NULL for success. */
static Dxf_Pair *
add_TABLE_cellstyle (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                     const char *restrict marker, Dwg_CellStyle *restrict cs)
{
  Dxf_Pair *pair = NULL;
  TC_MARKER (300, marker);
  if (!dxf_next (&pair, dat, 1, obj->name, "TABLEFORMAT_BEGIN"))
    return pair;
  // returns NULL after TABLEFORMAT_END
  return add_CellStyle (obj, cs, marker, dat, pair);
}

static Dxf_Pair *
add_TABLE_contentformat (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                         Dwg_ContentFormat *restrict cf)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  TC_MARKER (300, "CONTENTFORMAT");
  TC_MARKER (1, "CONTENTFORMAT_BEGIN");
  TC_BL (90, cf->property_override_flags,
         "content_format.property_override_flags");
  TC_BL (91, cf->property_flags, "content_format.property_flags");
  TC_BL (92, cf->value_data_type, "content_format.value_data_type");
  TC_BL (93, cf->value_unit_type, "content_format.value_unit_type");
  TC_T (300, cf->value_format_string, "content_format.value_format_string");
  TC_BD (40, cf->rotation, "content_format.rotation");
  TC_BD (140, cf->block_scale, "content_format.block_scale");
  TC_BL (94, cf->cell_alignment, "content_format.cell_alignment");
  if (!dxf_next (&pair, dat, 62, obj->name, "content_format.content_color"))
    return pair;
  dxf_set_CMC_index (&cf->content_color, pair->value.i);
  dxf_free_pair (pair);
  pair = NULL;
  TC_H (340, 5, cf->text_style, "content_format.text_style");
  TC_BD (144, cf->text_height, "content_format.text_height");
  TC_MARKER (309, "CONTENTFORMAT_END");
  return NULL;
}

static Dxf_Pair *
add_TABLE_cell (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                Dwg_TableRow *restrict row, Dwg_TableCell *restrict cell)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i, j;

  cell->row_parent = row;
  TC_MARKER (300, "CELL");
  TC_MARKER (1, "LINKEDTABLEDATACELL_BEGIN");
  TC_BL (90, cell->flag, "cell.flag");
  TC_T (300, cell->tooltip, "cell.tooltip");
  TC_BL (91, cell->customdata, "cell.customdata");
  pair = add_TABLE_customdata (obj, dat, &cell->num_customdata_items,
                               &cell->customdata_items);
  if (pair)
    return pair;
  for (i = 0; i < cell->num_customdata_items; i++)
    cell->customdata_items[i].cell_parent = cell;
  TC_BL (92, cell->has_linked_data, "cell.has_linked_data");
  if (cell->has_linked_data)
    {
      TC_H (340, 5, cell->data_link, "cell.data_link");
      TC_BL (93, cell->num_rows, "cell.num_rows");
      TC_BL (94, cell->num_cols, "cell.num_cols");
      TC_BL (96, cell->unknown, "cell.unknown");
    }
  TC_BL (95, cell->num_cell_contents, "cell.num_cell_contents");
  TC_ALLOC (cell->num_cell_contents, cell->cell_contents, Dwg_TableCellContent,
            "cell.num_cell_contents");
  for (i = 0; i < cell->num_cell_contents; i++)
    {
      Dwg_TableCellContent *content = &cell->cell_contents[i];
      content->parent = cell;
      TC_MARKER (302, "CONTENT");
      TC_MARKER (1, "CELLCONTENT_BEGIN");
      TC_BL (90, content->type, "content.type");
      if (content->type == 1)
        {
          TC_MARKER (300, "VALUE");
          pair = add_TABLE_value (obj, dat, &content->value);
          if (pair)
            return pair;
        }
      else if (content->type == 2 || content->type == 4)
        TC_H (340, 3, content->handle, "content.handle");
      TC_BL (91, content->num_attrs, "content.num_attrs");
      TC_ALLOC (content->num_attrs, content->attrs, Dwg_TableCellContent_Attr,
                "content.num_attrs");
      for (j = 0; j < content->num_attrs; j++)
        {
          Dwg_TableCellContent_Attr *attr = &content->attrs[j];
          attr->parent = content;
          TC_H (330, 5, attr->attdef, "attr.attdef");
          TC_T (301, attr->value, "attr.value");
          TC_BL (92, attr->index, "attr.index");
        }
      TC_MARKER (309, "CELLCONTENT_END");
      TC_MARKER (1, "FORMATTEDCELLCONTENT_BEGIN");
      if (!dxf_next (&pair, dat, 170, obj->name,
                     "content.has_content_format_overrides"))
        return pair;
      content->has_content_format_overrides = pair->value.u;
      dxf_free_pair (pair);
      pair = NULL;
      if (content->has_content_format_overrides)
        {
          pair = add_TABLE_contentformat (obj, dat, &content->content_format);
          if (pair)
            return pair;
        }
      TC_MARKER (309, "FORMATTEDCELLCONTENT_END");
    }
  TC_MARKER (309, "LINKEDTABLEDATACELL_END");
  TC_MARKER (1, "FORMATTEDTABLEDATACELL_BEGIN");
  pair = add_TABLE_cellstyle (obj, dat, "CELLTABLEFORMAT", &cell->cellstyle);
  if (pair)
    return pair;
  TC_MARKER (309, "FORMATTEDTABLEDATACELL_END");
  TC_MARKER (1, "TABLECELL_BEGIN");
  TC_BL (90, cell->style_id, "cell.style_id");
  TC_BL (91, cell->has_geom_data, "cell.has_geom_data");
  if (cell->has_geom_data)
    {
      TC_BL (91, cell->geom_data_flag, "cell.geom_data_flag");
      TC_BD (40, cell->width_w_gap, "cell.width_w_gap");
      TC_BD (41, cell->height_w_gap, "cell.height_w_gap");
      TC_BL (94, cell->num_geometry, "cell.num_geometry");
      TC_H (330, 4, cell->tablegeometry, "cell.tablegeometry");
      TC_ALLOC (cell->num_geometry, cell->geometry, Dwg_CellContentGeometry,
                "cell.num_geometry");
      for (j = 0; j < cell->num_geometry; j++)
        {
          Dwg_CellContentGeometry *geom = &cell->geometry[j];
          geom->cell_parent = cell;
          if (!dxf_next_xyz (&pair, dat, 10, &geom->dist_top_left, obj->name,
                             "geom.dist_top_left"))
            return pair;
          if (!dxf_next_xyz (&pair, dat, 11, &geom->dist_center, obj->name,
                             "geom.dist_center"))
            return pair;
          TC_BD (43, geom->content_width, "geom.content_width");
          TC_BD (44, geom->content_height, "geom.content_height");
          TC_BD (45, geom->width, "geom.width");
          TC_BD (46, geom->height, "geom.height");
          TC_BL (95, geom->flags, "geom.flags");
        }
    }
  TC_MARKER (309, "TABLECELL_END");
  return NULL;
}

/* The table content of TABLECONTENT, and of the r2010+ TABLE, after the
   AcDbLinkedData subclass marker, up to the merged cells of the
   AcDbFormattedTableData. NULL for success. */
static Dxf_Pair *
add_TABLECONTENTs (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                   Dwg_LinkedData *restrict ldata,
                   Dwg_LinkedTableData *restrict tdata,
                   Dwg_FormattedTableData *restrict fdata)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = NULL;
  BITCODE_BL i, j;

  TC_T (1, ldata->name, "ldata.name");
  TC_T (300, ldata->description, "ldata.description");
  TC_MARKER (100, "AcDbLinkedTableData");
  TC_BL (90, tdata->num_cols, "tdata.num_cols");
  TC_ALLOC (tdata->num_cols, tdata->cols, Dwg_TableDataColumn,
            "tdata.num_cols");
  for (i = 0; i < tdata->num_cols; i++)
    {
      Dwg_TableDataColumn *col = &tdata->cols[i];
      col->parent = tdata;
      TC_MARKER (300, "COLUMN");
      TC_MARKER (1, "LINKEDTABLEDATACOLUMN_BEGIN");
      TC_T (300, col->name, "col.name");
      TC_BL (91, col->custom_data, "col.custom_data");
      pair = add_TABLE_customdata (obj, dat, &col->num_customdata_items,
                                   &col->customdata_items);
      if (pair)
        return pair;
      for (j = 0; j < col->num_customdata_items; j++)
        col->customdata_items[j].col_parent = col;
      TC_MARKER (309, "LINKEDTABLEDATACOLUMN_END");
      TC_MARKER (1, "FORMATTEDTABLEDATACOLUMN_BEGIN");
      pair = add_TABLE_cellstyle (obj, dat, "COLUMNTABLEFORMAT",
                                  &col->cellstyle);
      if (pair)
        return pair;
      TC_MARKER (309, "FORMATTEDTABLEDATACOLUMN_END");
      TC_MARKER (1, "TABLECOLUMN_BEGIN");
      TC_BL (90, col->cellstyle_id, "col.cellstyle_id");
      TC_BD (40, col->width, "col.width");
      TC_MARKER (309, "TABLECOLUMN_END");
    }
  TC_BL (91, tdata->num_rows, "tdata.num_rows");
  TC_ALLOC (tdata->num_rows, tdata->rows, Dwg_TableRow, "tdata.num_rows");
  for (i = 0; i < tdata->num_rows; i++)
    {
      Dwg_TableRow *row = &tdata->rows[i];
      row->parent = tdata;
      TC_MARKER (301, "ROW");
      TC_MARKER (1, "LINKEDTABLEDATAROW_BEGIN");
      TC_BL (90, row->num_cells, "row.num_cells");
      TC_ALLOC (row->num_cells, row->cells, Dwg_TableCell, "row.num_cells");
      for (j = 0; j < row->num_cells; j++)
        {
          pair = add_TABLE_cell (obj, dat, row, &row->cells[j]);
          if (pair)
            return pair;
        }
      TC_BL (91, row->custom_data, "row.custom_data");
      pair = add_TABLE_customdata (obj, dat, &row->num_customdata_items,
                                   &row->customdata_items);
      if (pair)
        return pair;
      for (j = 0; j < row->num_customdata_items; j++)
        row->customdata_items[j].row_parent = row;
      TC_MARKER (309, "LINKEDTABLEDATAROW_END");
      TC_MARKER (1, "FORMATTEDTABLEDATAROW_BEGIN");
      pair = add_TABLE_cellstyle (obj, dat, "ROWTABLEFORMAT", &row->cellstyle);
      if (pair)
        return pair;
      TC_MARKER (309, "FORMATTEDTABLEDATAROW_END");
      TC_MARKER (1, "TABLEROW_BEGIN");
      TC_BL (90, row->style_id, "row.style_id");
      TC_BD (40, row->height, "row.height");
      TC_MARKER (309, "TABLEROW_END");
    }
  TC_BL (92, tdata->num_field_refs, "tdata.num_field_refs");
  TC_ALLOC (tdata->num_field_refs, tdata->field_refs, BITCODE_H,
            "tdata.num_field_refs");
  for (i = 0; i < tdata->num_field_refs; i++)
    TC_H (360, 3, tdata->field_refs[i], "tdata.field_refs");
  TC_MARKER (100, "AcDbFormattedTableData");
  pair = add_TABLE_cellstyle (obj, dat, "TABLEFORMAT", &fdata->cellstyle);
  if (pair)
    return pair;
  TC_BL (90, fdata->num_merged_cells, "fdata.num_merged_cells");
  TC_ALLOC (fdata->num_merged_cells, fdata->merged_cells,
            Dwg_FormattedTableMerged, "fdata.num_merged_cells");
  for (i = 0; i < fdata->num_merged_cells; i++)
    {
      Dwg_FormattedTableMerged *merged = &fdata->merged_cells[i];
      merged->parent = fdata;
      TC_BL (91, merged->top_row, "merged.top_row");
      TC_BL (92, merged->left_col, "merged.left_col");
      TC_BL (93, merged->bottom_row, "merged.bottom_row");
      TC_BL (94, merged->right_col, "merged.right_col");
    }
  return NULL;
}
#  undef TC_MARKER
#  undef TC_BL
#  undef TC_BD
#  undef TC_T
#  undef TC_H
#  undef TC_ALLOC

/* BLOCKUSERPARAMETER. The AcDbBlockUserParameter subclass was just read: flag
   (90), assocvariable (330), expr (301), the EvalVariant value and the type
   (170). NULL for success. */
static Dxf_Pair *
add_BLOCKUSERPARAMETER (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKUSERPARAMETER *o = obj->tio.object->tio.BLOCKUSERPARAMETER;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BS (flag, 90);
  pair = dxf_read_pair (dat);
  EXPECT_H_DXF ("assocvariable", 5, 330, H);
  pair = dxf_read_pair (dat);
  EXPECT_T_DXF ("expr", 301);
  pair = add_EVALVARIANT (dwg, dat, &o->value);
  if (pair)
    return pair;
  FIELD_BS (type, 170);
  return NULL;
}

/* ACIDSTREAM. The AcIdStream subclass was just read: class_version,
   data_size (90) and the data in binary chunks (310).
   Returns the next pair. */
static Dxf_Pair *
add_ACIDSTREAM (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ACIDSTREAM *o = obj->tio.object->tio.ACIDSTREAM;
  Dxf_Pair *pair;
  BITCODE_BL written = 0;

  FIELD_BL (class_version, 90);
  FIELD_BL (data_size, 90);
  free (o->data);
  o->data = NULL;
  // the data is in the document, so it is never larger
  if (o->data_size > dat->size)
    {
      LOG_ERROR ("Invalid %s.data_size " FORMAT_BL, obj->name, o->data_size);
      o->data_size = 0;
    }
  if (o->data_size)
    {
      o->data = (BITCODE_TF)xcalloc (o->data_size, 1);
      if (!o->data)
        o->data_size = 0;
    }
  pair = dxf_read_pair (dat);
  while (pair != NULL && pair->code == 310)
    {
      // dxf_read_binary already decoded hex to binary for text DXF
      const size_t blen = pair->value.s.ptr ? pair->value.s.len : 0;
      if (blen > (size_t)(o->data_size - written))
        {
          LOG_ERROR ("%s.data overflow: %" PRIuSIZE " + written " FORMAT_BL
                     " > data_size " FORMAT_BL,
                     obj->name, blen, written, o->data_size);
        }
      else if (blen)
        {
          memcpy (&o->data[written], pair->value.s.ptr, blen);
          written += (BITCODE_BL)blen;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  if (written != o->data_size)
    {
      LOG_WARN ("%s.data_size " FORMAT_BL " with " FORMAT_BL " bytes of data",
                obj->name, o->data_size, written);
      o->data_size = written;
    }
  LOG_TRACE ("%s.data = TF " FORMAT_BL " bytes [TF 310]\n", obj->name,
             o->data_size);
  return pair;
}

/* LIGHTLIST. The AcDbLightList subclass was just read: class_version,
   num_lights (90) and the lights, each with the handle (5) and the name (1).
   NULL for success. */
static Dxf_Pair *
add_LIGHTLIST (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_LIGHTLIST *o = obj->tio.object->tio.LIGHTLIST;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL i;

  FIELD_BL (class_version, 90);
  FIELD_BL (num_lights, 90);
  free (o->lights);
  o->lights = NULL;
  if (o->num_lights > 100000)
    {
      LOG_ERROR ("Invalid %s.num_lights %u", obj->name, o->num_lights);
      o->num_lights = 0;
      return NULL;
    }
  if (o->num_lights)
    {
      o->lights = (Dwg_LIGHTLIST_light *)xcalloc (
          o->num_lights, sizeof (Dwg_LIGHTLIST_light));
      if (!o->lights)
        {
          o->num_lights = 0;
          return NULL;
        }
    }
  for (i = 0; i < o->num_lights; i++)
    {
      BITCODE_H hdl;
      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 5)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected 5 for "
                     "lights[%u].handle",
                     obj->name, pair ? pair->code : -1, i);
          return pair;
        }
      hdl = dwg_add_handleref (dwg, 5, pair->value.h, obj);
      o->lights[i].handle = hdl;
      LOG_TRACE ("%s.lights[%u].handle = " FORMAT_REF " [H 5]\n", obj->name, i,
                 ARGS_REF (hdl));
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 1)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected 1 for "
                     "lights[%u].name",
                     obj->name, pair ? pair->code : -1, i);
          return pair;
        }
      if (pair->value.s.ptr)
        {
          DXF_SET_T (dwg, pair->value.s.ptr, dwg_dynapi_subclass_set_value,
                     dwg, &o->lights[i], "LIGHTLIST_light", "name");
          LOG_TRACE ("%s.lights[%u].name = \"%s\" [T 1]\n", obj->name, i,
                     pair->value.s.ptr);
        }
      dxf_free_pair (pair);
    }
  return NULL;
}

/* The items of an ASSOCARRAY*PARAMETERS, or of an ASSOCARRAYACTIONBODY with
   the AcDbAssocArrayItem subclass marker before each (has_subclass). An item
   has the class_version, 3 itemloc, the flags (90), the x_dir (11) or the
   transmatrix (16x 40), the rel_transform (16x 40) with flags & 2, and the
   handles h1 with flags & 8, h2 with flags & 0x10 (330). *pp is the first
   pair, and then the next one. 0 for success. */
static int
add_ASSOCARRAYITEMS (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                     Dwg_ASSOCARRAYITEM *restrict items, const BITCODE_BL num,
                     const int has_subclass, Dxf_Pair **restrict pp)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair = *pp;
  BITCODE_BL i, k;

#  define ITEM_FAIL                                                            \
    {                                                                         \
      *pp = pair;                                                             \
      return 1;                                                               \
    }
  for (i = 0; i < num; i++)
    {
      Dwg_ASSOCARRAYITEM *it = &items[i];
      int pass;
      if (has_subclass)
        {
          if (!pair || pair->code != 100)
            {
              LOG_ERROR ("%s: Unexpected DXF code %d, expected the "
                         "AcDbAssocArrayItem subclass",
                         obj->name, pair ? pair->code : -1);
              ITEM_FAIL
            }
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
        }
      if (!pair || pair->code != 90)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected 90 for "
                     "items[%u].class_version",
                     obj->name, pair ? pair->code : -1, i);
          ITEM_FAIL
        }
      it->class_version = pair->value.u;
      dxf_free_pair (pair);
      for (k = 0; k < 4; k++) // the 3 itemloc and the flags
        {
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 90)
            {
              LOG_ERROR ("%s: Unexpected DXF code %d, expected 90 for "
                         "items[%u]",
                         obj->name, pair ? pair->code : -1, i);
              ITEM_FAIL
            }
          if (k < 3)
            it->itemloc[k] = pair->value.u;
          else
            it->flags = pair->value.u;
          dxf_free_pair (pair);
        }
      LOG_TRACE ("%s.items[%u] = class_version %u, itemloc (%u, %u, %u), "
                 "flags 0x%x\n",
                 obj->name, i, it->class_version, it->itemloc[0],
                 it->itemloc[1], it->itemloc[2], it->flags);
      pair = dxf_read_pair (dat);
      if (pair && pair->code == 11)
        {
          BITCODE_BD *m;
          it->x_dir.x = pair->value.d;
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 21)
            ITEM_FAIL
          it->x_dir.y = pair->value.d;
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          if (!pair || pair->code != 31)
            ITEM_FAIL
          it->x_dir.z = pair->value.d;
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          // The DWG has the x_dir without flags 4, else the transmatrix: the
          // identity with this x axis. The DXF writes it as x_dir again.
          m = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
          if (!m)
            ITEM_FAIL
          m[0] = it->x_dir.x;
          m[4] = it->x_dir.y;
          m[8] = it->x_dir.z;
          m[5] = m[10] = m[15] = 1.0;
          it->transmatrix = m;
          LOG_TRACE ("%s.items[%u].transmatrix = identity with x_dir "
                     "(%f, %f, %f)\n",
                     obj->name, i, m[0], m[4], m[8]);
        }
      // the transmatrix, and the rel_transform with flags & 2
      for (pass = 0; pass < 2; pass++)
        {
          BITCODE_BD **vec = pass ? &it->rel_transform : &it->transmatrix;
          if (pass && !(it->flags & 2))
            break;
          if (!pair || pair->code != 40 || *vec)
            continue;
          *vec = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
          if (!*vec)
            ITEM_FAIL
          for (k = 0; pair && pair->code == 40 && k < 16; k++)
            {
              (*vec)[k] = pair->value.d;
              dxf_free_pair (pair);
              pair = dxf_read_pair (dat);
            }
        }
      if ((it->flags & 8) && pair && pair->code == 330)
        {
          it->h1 = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
        }
      if ((it->flags & 0x10) && pair && pair->code == 330)
        {
          it->h2 = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
        }
    }
#  undef ITEM_FAIL
  *pp = pair;
  return 0;
}

/* The ASSOCARRAY*PARAMETERS. The AcDbAssocArrayParameters subclass was just
   read: aap_version, num_items (90), classname (1) and the items, then the
   AcDbAssocArrayCommonParameters subclass with numitems, numrows, numlevels
   (90) and the own subclass, without fields. NULL for success. */
static Dxf_Pair *
add_ASSOCARRAYPARAMETERS (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCARRAYMODIFYPARAMETERS *o
      = obj->tio.object->tio.ASSOCARRAYMODIFYPARAMETERS;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL i;

  FIELD_BL (aap_version, 90);
  FIELD_BL (num_items, 90);
  pair = dxf_read_pair (dat);
  EXPECT_T_DXF ("classname", 1);
  free (o->items);
  o->items = NULL;
  if (o->num_items > 100000)
    {
      LOG_ERROR ("Invalid %s.num_items %u", obj->name, o->num_items);
      o->num_items = 0;
      return NULL;
    }
  if (o->num_items)
    {
      o->items = (Dwg_ASSOCARRAYITEM *)xcalloc (o->num_items,
                                                sizeof (Dwg_ASSOCARRAYITEM));
      if (!o->items)
        {
          o->num_items = 0;
          return NULL;
        }
    }
  pair = dxf_read_pair (dat);
  for (i = 0; i < o->num_items; i++)
    o->items[i].parent = o;
  if (add_ASSOCARRAYITEMS (obj, dat, o->items, o->num_items, 0, &pair))
    return pair;
  // the AcDbAssocArrayCommonParameters subclass
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  FIELD_BL (numitems, 90);
  FIELD_BL (numrows, 90);
  FIELD_BL (numlevels, 90);
  // the own subclass
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  return NULL;
}

/* The AcDbAssocArrayActionBody subclass of an ASSOCARRAYACTIONBODY or
   ASSOCARRAYMODIFYACTIONBODY was just read: the aaab_version (90), the
   paramblock (1), the unknown_bl and num_arrayitems (90), the
   arrayitem_class (1) and the items, each with its subclass marker, and the
   transmatrix (16x 40). Returns the next pair. */
static Dxf_Pair *
add_ASSOCARRAYACTIONBODY (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  // the modify action body starts with the same fields
  Dwg_Object_ASSOCARRAYACTIONBODY *o
      = obj->tio.object->tio.ASSOCARRAYACTIONBODY;
  Dxf_Pair *pair;
  BITCODE_BL k;

  FIELD_BL (aaab_version, 90);
  pair = dxf_read_pair (dat);
  EXPECT_T_DXF ("paramblock", 1);
  FIELD_BL (unknown_bl, 90);
  FIELD_BL (num_arrayitems, 90);
  free (o->arrayitems);
  o->arrayitems = NULL;
  if (o->num_arrayitems > 100000)
    {
      LOG_ERROR ("Invalid %s.num_arrayitems %u", obj->name, o->num_arrayitems);
      o->num_arrayitems = 0;
      return NULL;
    }
  if (o->num_arrayitems)
    {
      pair = dxf_read_pair (dat);
      EXPECT_T_DXF ("arrayitem_class", 1);
      o->arrayitems = (Dwg_ASSOCARRAYITEM *)xcalloc (
          o->num_arrayitems, sizeof (Dwg_ASSOCARRAYITEM));
      if (!o->arrayitems)
        {
          o->num_arrayitems = 0;
          return NULL;
        }
    }
  pair = dxf_read_pair (dat);
  if (add_ASSOCARRAYITEMS (obj, dat, o->arrayitems, o->num_arrayitems, 1,
                           &pair))
    return pair;
  free (o->transmatrix);
  o->transmatrix = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
  if (!o->transmatrix)
    return pair;
  for (k = 0; pair && pair->code == 40 && k < 16; k++)
    {
      o->transmatrix[k] = pair->value.d;
      LOG_TRACE ("%s.transmatrix[%u] = %f [BD 40]\n", obj->name, k,
                 pair->value.d);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

/* ACDBASSOCPATHACTIONPARAM. The AcDbAssocActionParam subclass was just read.
   Then the AcDbAssocCompoundActionParam subclass with the params, and the
   AcDbAssocPathActionParam subclass. NULL for success. */
static Dxf_Pair *
add_ASSOCPATHACTIONPARAM (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCPATHACTIONPARAM *o
      = obj->tio.object->tio.ASSOCPATHACTIONPARAM;
  Dxf_Pair *pair;
  int stop = 0;

  pair = dxf_read_AcDbAssocActionParam (obj, dat);
  if (pair)
    return pair;
  pair = dxf_read_AcDbAssocCompoundActionParam (obj, dat, &stop);
  if (pair || stop)
    return pair;
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != 100)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                 obj->name, pair ? pair->code : -1);
      return pair;
    }
  dxf_free_pair (pair);
  FIELD_BL (apap_version, 90);
  return NULL;
}

/* read the next pair, expect the DXF code, and set the BD. Returns 1 for a
   failure, with the pair (or NULL at EOF) in failpair. */
static int
dxf_expect_BD (Bit_Chain *restrict dat, const char *restrict name,
               const char *restrict field, const int code,
               BITCODE_BD *restrict value, Dxf_Pair **failpair)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  if (!pair || pair->code != code)
    {
      LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s", name,
                 pair ? pair->code : -1, code, field);
      *failpair = pair;
      return 1;
    }
  *value = pair->value.d;
  LOG_TRACE ("%s.%s = %f [BD %d]\n", name, field, pair->value.d, code);
  dxf_free_pair (pair);
  return 0;
}

/* the same for a 3BD with the DXF codes dxf, dxf + 10, dxf + 20 */
static int
dxf_expect_3BD (Bit_Chain *restrict dat, const char *restrict name,
                const char *restrict field, const int code,
                BITCODE_3BD *restrict pt, Dxf_Pair **failpair)
{
  return dxf_expect_BD (dat, name, field, code, &pt->x, failpair)
         || dxf_expect_BD (dat, name, field, code + 10, &pt->y, failpair)
         || dxf_expect_BD (dat, name, field, code + 20, &pt->z, failpair);
}

/* ACDBASSOCEDGEACTIONPARAM. The AcDbAssocActionParam subclass was just read.
   Then the AcDbAssocSingleDependencyActionParam and AcDbAssocEdgeActionParam
   subclasses and the curve, with a composite as num_curves curves each with a
   type. NULL for success. */
static Dxf_Pair *
add_ASSOCEDGEACTIONPARAM (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCEDGEACTIONPARAM *o
      = obj->tio.object->tio.ASSOCEDGEACTIONPARAM;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL i;

  FIELD_BS (is_r2013, 90);
  pair = dxf_read_pair (dat);
  if (pair && pair->code == 90) // since r2013
    {
      o->aap_version = pair->value.u;
      LOG_TRACE ("%s.aap_version = %u [BL 90]\n", obj->name, o->aap_version);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  EXPECT_T_DXF ("name", 1);
  for (i = 0; i < 2; i++)
    {
      pair = dxf_read_pair (dat);
      if (!pair || pair->code != 100)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected the subclass",
                     obj->name, pair ? pair->code : -1);
          return pair;
        }
      dxf_free_pair (pair);
      if (i == 0)
        {
          FIELD_BL (asdap_class_version, 90);
          if (dxf_expect_H (dat, dwg, obj->name, "dep", 330, 4, &o->dep,
                            &pair))
            return pair;
        }
    }
  FIELD_BL (class_version, 90);
  if (dxf_expect_H (dat, dwg, obj->name, "param", 330, 3, &o->param, &pair))
    return pair;
  FIELD_B (has_action, 290);
  FIELD_BL (action_type, 90);
  if (o->action_type == 47)
    {
      FIELD_BL (num_curves, 90);
      if (o->num_curves > 5000)
        {
          LOG_ERROR ("Invalid %s.num_curves %u", obj->name, o->num_curves);
          o->num_curves = 0;
          return NULL;
        }
    }
  else
    o->num_curves = 1;
  free (o->curves);
  o->curves = NULL;
  if (!o->num_curves)
    return NULL;
  o->curves = (Dwg_ASSOCEDGEACTIONPARAM_Curve *)xcalloc (
      o->num_curves, sizeof (Dwg_ASSOCEDGEACTIONPARAM_Curve));
  if (!o->curves)
    {
      o->num_curves = 0;
      return NULL;
    }
  for (i = 0; i < o->num_curves; i++)
    {
      Dwg_ASSOCEDGEACTIONPARAM_Curve *c = &o->curves[i];
      c->parent = o;
      if (o->action_type == 47)
        {
          if (dxf_expect_BL (dat, obj->name, "curves.type", 90, &c->type,
                             &pair))
            return pair;
        }
      else
        c->type = o->action_type;
      switch (c->type)
        {
        case 11: // arc
        case 17: // ellipse
        case 23: // 3d line segment
          if (dxf_expect_3BD (dat, obj->name, "curves.pt", 10, &c->pt, &pair)
              || dxf_expect_3BD (dat, obj->name, "curves.vec1", 10, &c->vec1,
                                 &pair))
            return pair;
          if (c->type == 23)
            break;
          if (dxf_expect_3BD (dat, obj->name, "curves.vec2", 10, &c->vec2,
                              &pair)
              || dxf_expect_BD (dat, obj->name, "curves.radius", 40,
                                &c->radius, &pair))
            return pair;
          if (c->type == 17
              && dxf_expect_BD (dat, obj->name, "curves.minor_radius", 40,
                                &c->minor_radius, &pair))
            return pair;
          if (dxf_expect_BD (dat, obj->name, "curves.start_angle", 40,
                             &c->start_angle, &pair)
              || dxf_expect_BD (dat, obj->name, "curves.end_angle", 40,
                                &c->end_angle, &pair))
            return pair;
          if (dwg->header.version >= R_2013b
              && dxf_expect_BD (dat, obj->name, "curves.unknown_bd", 40,
                                &c->unknown_bd, &pair))
            return pair;
          break;
        default:
          LOG_ERROR ("Unknown %s curve type %u", obj->name, c->type);
          return NULL;
        }
    }
  return NULL;
}

static Dxf_Pair *
add_ASSOCDEPENDENCY (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCDEPENDENCY *o = obj->tio.object->tio.ASSOCDEPENDENCY;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (class_version, 90);
  FIELD_BL (status, 90);
  FIELD_B (is_read_dep, 290);
  FIELD_B (is_write_dep, 290);
  FIELD_B (is_attached_to_object, 290);
  FIELD_B (is_delegating_to_owning_action, 290);
  FIELD_BLd (order, 90); /* -1 or 0 */
  FIELD_HANDLE (dep_on, 4, 330);
  FIELD_B (has_name, 290);
  if (o->has_name)
    {
      FIELD_T (name, 1);
    }
  FIELD_HANDLE (readdep, 4, 330);
  FIELD_HANDLE (node, 3, 330);
  FIELD_HANDLE (dep_body, 4, 360);
  FIELD_BLd (depbodyid, 90);
  return NULL;
}

// ASSOCGEOMDEPENDENCY or ASSOCVALUEDEPENDENCY subclass
static Dxf_Pair *
add_sub_ASSOCDEPENDENCY (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  const Dwg_DYNAPI_field *f = dwg_dynapi_entity_field (obj->name, "assocdep");
  char *o = &((char *)obj->tio.object->tio.ASSOCGEOMDEPENDENCY)[f->offset];
  BITCODE_B has_name;

  SUB_FIELD_BL (assocdep, class_version, 90);
  SUB_FIELD_BL (assocdep, status, 90);
  SUB_FIELD_B (assocdep, is_read_dep, 290);
  SUB_FIELD_B (assocdep, is_write_dep, 290);
  SUB_FIELD_B (assocdep, is_attached_to_object, 290);
  SUB_FIELD_B (assocdep, is_delegating_to_owning_action, 290);
  SUB_FIELD_BLd (assocdep, order, 90); /* -1 or 0 */
  SUB_FIELD_HANDLE (assocdep, dep_on, 4, 330);
  SUB_FIELD_B (assocdep, has_name, 290);
  if (dwg_dynapi_subclass_value (o, "Dwg_Object_ASSOCDEPENDENCY", "has_name",
                                 &has_name, 0)
      && has_name)
    {
      SUB_FIELD_T (assocdep, name, 1);
    }
  SUB_FIELD_HANDLE (assocdep, readdep, 4, 330);
  SUB_FIELD_HANDLE (assocdep, node, 3, 330);
  SUB_FIELD_HANDLE (assocdep, dep_body, 4, 360);
  SUB_FIELD_BLd (assocdep, depbodyid, 90);
  return NULL;
}

// AcDbAssocValueDependency: class_version, name and the EvalVariant value
static Dxf_Pair *
add_ASSOCVALUEDEPENDENCY (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCVALUEDEPENDENCY *o
      = obj->tio.object->tio.ASSOCVALUEDEPENDENCY;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  FIELD_BL (class_version, 90);
  FIELD_T (name, 1);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, value, 70);
  return add_EVALVARIANT_70 (dwg, dat, pair, &o->value);
}

// AcDbAssocVariable
static Dxf_Pair *
add_ASSOCVARIABLE (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_ASSOCVARIABLE *o = obj->tio.object->tio.ASSOCVARIABLE;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL num_var_deps;

  FIELD_BS (av_class_version, 90);
  FIELD_T (name, 1);
  FIELD_T (expression, 1);
  FIELD_T (evaluator, 1);
  FIELD_T (desc, 1);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, value, 70);
  pair = add_EVALVARIANT_70 (dwg, dat, pair, &o->value);
  if (pair)
    return pair;
  FIELD_B (has_cached_value, 290);
  if (o->has_cached_value)
    {
      FIELD_T (cached_value, 1);
    }
  FIELD_B (flag, 290);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, num_var_deps, 90);
  num_var_deps = pair->value.u;
  LOG_TRACE ("%s.num_var_deps = %u [BL %d]\n", obj->name, num_var_deps,
             pair->code);
  dxf_free_pair (pair);
  if (num_var_deps > 1000)
    {
      LOG_ERROR ("%s: Invalid num_var_deps %u", obj->name, num_var_deps);
      return dxf_read_pair (dat);
    }
  // a repeated subclass replaces the deps, the count follows the reads
  free (o->var_deps);
  o->var_deps = NULL;
  o->num_var_deps = 0;
  if (num_var_deps)
    {
      o->var_deps = (Dwg_ASSOCVARIABLE_Dep *)xcalloc (
          num_var_deps, sizeof (Dwg_ASSOCVARIABLE_Dep));
      for (BITCODE_BL i = 0; i < num_var_deps; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, var_deps.dependency, 330);
          o->var_deps[i].parent = o;
          o->var_deps[i].dependency
              = dwg_add_handleref (dwg, 4, pair->value.h, obj);
          LOG_TRACE ("%s.var_deps[%u].dependency = " FORMAT_REF " [H %d]\n",
                     obj->name, i, ARGS_REF (o->var_deps[i].dependency),
                     pair->code);
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, var_deps.flags, 90);
          o->var_deps[i].flags = pair->value.u;
          LOG_TRACE ("%s.var_deps[%u].flags = %u [BL %d]\n", obj->name, i,
                     o->var_deps[i].flags, pair->code);
          dxf_free_pair (pair);
          o->num_var_deps = i + 1;
        }
    }
  return NULL;
}

// need fixed input, or we get a duplicate group 90, num_childs
static Dxf_Pair *
add_FIELD (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_FIELD *o = obj->tio.object->tio.FIELD;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  BITCODE_BL i;

  // SUBCLASS (AcDbField)
  FIELD_T (id, 1);
  FIELD_T (code, 2); // and code 3 for subsequent >255 chunks
  pair = dxf_read_pair (dat);
  if (!pair)
    return NULL;
  if (pair->code == 4) // optional
    {
      o->format = dxf_add_T (dwg, pair->value.s.ptr);
      LOG_TRACE ("%s.format = %s [T 4]\n", obj->name, T_STR (o->format));
      dxf_free_pair (pair);
      FIELD_BL (num_childs, 90);
    }
  else
    {
      EXPECT_UINT_DXF ("num_childs", 90, BL);
      dxf_free_pair (pair);
    }
  if (!dxf_count_ok (dat, o->num_childs))
    {
      LOG_ERROR ("Invalid %s.num_childs %u", obj->name,
                 (unsigned)o->num_childs);
      o->num_childs = 0;
      return NULL;
    }
  if (o->num_childs)
    {
      o->childs = (BITCODE_H *)xcalloc (o->num_childs, sizeof (BITCODE_H));
      if (!o->childs)
        {
          o->num_childs = 0;
          return pair;
        }
      for (i = 0; i < o->num_childs; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->childs[i], 360);
          o->childs[i] = dwg_add_handleref (dwg, 3, pair->value.h, obj);
          LOG_TRACE ("%s.childs[%d] = " FORMAT_REF " [H 360]\n", obj->name, i,
                     ARGS_REF (o->childs[i]));
          dxf_free_pair (pair);
        }
    }
  FIELD_BL (num_objects, 97);
  if (!dxf_count_ok (dat, o->num_objects))
    {
      LOG_ERROR ("Invalid %s.num_objects %u", obj->name,
                 (unsigned)o->num_objects);
      o->num_objects = 0;
      return NULL;
    }
  if (o->num_objects)
    {
      o->objects = (BITCODE_H *)xcalloc (o->num_objects, sizeof (BITCODE_H));
      if (!o->objects)
        {
          o->num_objects = 0;
          return pair;
        }
      for (i = 0; i < o->num_objects; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->objects[i], 331);
          o->objects[i] = dwg_add_handleref (dwg, 5, pair->value.h, obj);
          LOG_TRACE ("%s.objects[%u] = " FORMAT_REF " [H 331]\n", obj->name, i,
                     ARGS_REF (o->objects[i]));
          dxf_free_pair (pair);
        }
    }
  // PRE (R_2007) {
  //   FIELD_T (format, 4);
  // }
  FIELD_BL (evaluation_option, 91);
  FIELD_BL (filing_option, 92);
  FIELD_BL (field_state, 94);
  FIELD_BL (evaluation_status, 95);
  FIELD_BL (evaluation_error_code, 96);
  FIELD_T (evaluation_error_msg, 300);

  // Some DXF writers emit an evaluated value (type 90 + payload) before
  // num_childval (93). Tolerate and skip it.
  pair = dxf_read_pair (dat);
  if (pair && pair->code == 90)
    {
      BITCODE_BL data_type = pair->value.u;
      dxf_free_pair (pair);
      switch (data_type)
        {
        case 0: /* kUnknown */
        case 1: /* kLong */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 91)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 91",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          break;
        case 2: /* kDouble */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 140)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 140",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          break;
        case 4: /* kString */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 1)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 1",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          break;
        case 8: /* kDate */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 92)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 92",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          // Optional 310 payload; ignore if present.
          pair = dxf_read_pair (dat);
          if (pair && pair->code == 310)
            {
              dxf_free_pair (pair);
              pair = NULL;
            }
          break;
        case 16: /* kPoint */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 11)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 11",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 21)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 21",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          break;
        case 32: /* k3dPoint */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 11)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 11",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 21)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 21",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 31)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 31",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          break;
        case 64: /* kObjectId */
          pair = dxf_read_pair (dat);
          if (pair && pair->code != 330)
            LOG_ERROR ("FIELD: Unexpected DXF code %d, expected 330",
                       pair->code);
          dxf_free_pair (pair);
          pair = NULL;
          break;
        default:
          LOG_WARN ("Unknown data type in FIELD preamble: %u", data_type);
          break;
        }
      if (!pair)
        pair = dxf_read_pair (dat);
    }
  while (pair && pair->code != 93 && pair->code != 0)
    {
      LOG_ERROR (
          "FIELD: Unexpected DXF code %d, expected 93 for \"num_childval\"",
          pair->code);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  if (!pair || pair->code == 0)
    return pair;
  if (!dxf_count_ok (dat, pair->value.u))
    {
      LOG_ERROR ("Invalid %s.num_childval %u", obj->name,
                 (unsigned)pair->value.u);
      dxf_free_pair (pair);
      return NULL;
    }
  o->num_childval = pair->value.u;
  dxf_free_pair (pair);
  pair = NULL;
  if (o->num_childval)
    {
      o->childval = (Dwg_FIELD_ChildValue *)xcalloc (
          o->num_childval, sizeof (Dwg_FIELD_ChildValue));
      if (!o->childval)
        {
          o->num_childval = 0;
          return pair;
        }
      for (i = 0; i < o->num_childval; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, childval[i].key, 6);
          o->childval[i].key = dxf_add_T (dwg, pair->value.s.ptr);
          dxf_free_pair (pair);
        next_field:
          pair = dxf_read_pair (dat);
          // AutoCAD uses group 93 for the data type here (some writers use
          // 90); accept either, but do not abort on other codes.
          if (!pair || (pair->code != 90 && pair->code != 93))
            return pair;
          o->childval[i].value.data_type = pair->value.u;
          LOG_TRACE ("FIELD.childval[%u].value.data_type = %u [BL %d]\n", i,
                     o->childval[i].value.data_type, pair->code);
          dxf_free_pair (pair);
          /*
            90
            140
            7  ACFD_FIELD_VALUE
            90
            91
          */
          switch (o->childval[i].value.data_type)
            {
            case 0:                                            /* kUnknown */
              SUB_FIELD_BL (childval[i], value.data_long, 91); // string length
              break;
            case 1: /* kLong */
              SUB_FIELD_BL (childval[i], value.data_long, 91);
              break;
            case 2: /* kDouble */
              // SUB_FIELD_BD (childval[i],value.data_double, 140, RD);
              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_double, 140);
              o->childval[i].value.data_double = pair->value.d;
              LOG_TRACE (
                  "FIELD.childval[%u].value.data_double = %f [RD 140]\n", i,
                  pair->value.d);
              dxf_free_pair (pair);
              break;
            case 4: /* kString */
              SUB_FIELD_T (childval[i], value.data_string,
                           1); /* and 2. TODO multiple lines */
              break;
            case 8: /* kDate */
              SUB_FIELD_BL (childval[i], value.data_size, 92);
              // TODO SUB_FIELD_BINARY (childval[i],value.data_date,
              // SUB_FIELD_VALUE (childval[i],value.data_size), 310);
              break;
            case 16: /* kPoint */
              // SUB_FIELD_2BD (childval[i],value.data_point, 11);
              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_point.x, 11);
              o->childval[i].value.data_point.x = pair->value.d;
              dxf_free_pair (pair);

              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_point.y, 21);
              o->childval[i].value.data_point.y = pair->value.d;
              dxf_free_pair (pair);
              LOG_TRACE (
                  "FIELD.childval[%u].value.data_point = (%f, %f) [2RD 11]\n",
                  i, o->childval[i].value.data_point.x,
                  o->childval[i].value.data_point.y);
              break;
            case 32: /* k3dPoint */
              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_3dpoint.x, 11);
              o->childval[i].value.data_3dpoint.x = pair->value.d;
              dxf_free_pair (pair);
              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_3dpoint.y, 21);
              o->childval[i].value.data_3dpoint.y = pair->value.d;
              dxf_free_pair (pair);
              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_3dpoint.z, 31);
              o->childval[i].value.data_3dpoint.z = pair->value.d;
              dxf_free_pair (pair);
              LOG_TRACE ("FIELD.childval[%u].value.data_3dpoint = (%f, %f, "
                         "%f) [3RD 11]\n",
                         i, o->childval[i].value.data_3dpoint.x,
                         o->childval[i].value.data_3dpoint.y,
                         o->childval[i].value.data_3dpoint.z);
              break;
            case 64: /* kObjectId */
              pair = dxf_read_pair (dat);
              EXPECT_DXF (obj->name, childval[i].value.data_handle, 330);
              o->childval[i].value.data_handle
                  = dwg_add_handleref (dwg, 3, pair->value.h, obj);
              dxf_free_pair (pair);
              LOG_TRACE ("FIELD.childval[%u].value.data_handle = " FORMAT_REF
                         " [H %d]\n",
                         i, ARGS_REF (o->childval[i].value.data_handle), 330);
              // SUB_FIELD_HANDLE (childval[i],value.data_handle, -1, 330);
              break;
            case 128: /* kBuffer */
              LOG_ERROR ("Unknown data type in FIELD: \"kBuffer\".\n");
              break;
            case 256: /* kResBuf */
            case 512: /* kGeneral since r2007*/
            default:
              LOG_ERROR ("Unknown data type in FIELD: \"kResBuf\".\n");
              break;
              // case 512: /* kGeneral since r2007*/
              // SINCE (R_2007) { SUB_FIELD_BL (childval[i],value.data_size,
              // 0); } else
              //  {
              //    LOG_ERROR (
              //               "Unknown data type in FIELD: \"kGeneral before "
              //               "R_2007\".\n")
              //  }
              break;
            }
        }
      // optional 7 Key (evaluated cache); hard-coded as ACFD_FIELD_VALUE
      pair = dxf_read_pair (dat);
      if (!pair)
        return NULL;
      if (pair->code == 7)
        {
          dxf_free_pair (pair);
          // one more cached field: re-use the last child, never go beyond
          // the allocated num_childval (i == num_childval here)
          i = o->num_childval - 1;
          goto next_field;
        }
      else if (i + 1 == o->num_childval)
        {
          FIELD_T (value_string, 301);
        }
    }
  if (!pair || pair->code != 301)
    {
      FIELD_T (value_string, 301); // TODO: and 9 for subsequent >255 chunks
    }
  FIELD_BL (value_string_length, 98); // ODA bug TV

  return NULL;
}

/* if it has an absolute ownerhandle:
   1. all entities are relative
   2. all early table records are relative
   3. all early objects are absolute (<GROUP),
   4. DICTIONARY, LAYER may be both
 */
static int
is_obj_absowner (Dwg_Object *obj)
{
  if (obj->supertype == DWG_SUPERTYPE_ENTITY)
    if (dwg_obj_is_table (obj))
      return obj->parent->header.version >= R_2004;
  /* With DICTIONARY it may vary, mostly absolute */
  if (obj->type < DWG_TYPE_GROUP) // needs to be absolute 4.1.X
    return 1;
  // DICTIONARY: D-17 rel. >= 19 abs
  if (obj->fixedtype == DWG_TYPE_DICTIONARY
      || obj->fixedtype == DWG_TYPE_DICTIONARYVAR)
    return obj->handle.value > 0x19;
  if (obj->fixedtype == DWG_TYPE_LAYOUT || obj->fixedtype == DWG_TYPE_SCALE
      || obj->fixedtype == DWG_TYPE_SORTENTSTABLE
      || obj->fixedtype == DWG_TYPE_MATERIAL
      // || obj->fixedtype == DWG_TYPE_DICTIONARY
      // || obj->fixedtype == DWG_TYPE_DICTIONARYVAR
      || obj->fixedtype == DWG_TYPE_DICTIONARYWDFLT
      // || obj->fixedtype == DWG_TYPE_XRECORD
  )
    return 1;
  else // may have relative ref: 8.0.0
    return 0;
}

static Dxf_Pair *
new_table_control (const char *restrict name, Bit_Chain *restrict dat,
                   Dwg_Data *restrict dwg)
{
  // VPORT_CONTROL.num_entries
  // VPORT_CONTROL.entries[num_entries] handles
  Dwg_Object *obj;
  Dxf_Pair *pair = NULL;
  Dwg_Object_LTYPE_CONTROL *_obj = NULL; // the largest
  int j = 0;
  int is_tu = dwg->header.version >= R_2007 ? 1 : 0;
  char *fieldname;
  char ctrlname[80];
  char *dxfname;
  BITCODE_B is_xref_ref; // referenceable

  NEW_OBJECT (dwg, obj);

  if (strEQc (name, "BLOCK_RECORD"))
    strcpy (ctrlname, "BLOCK_CONTROL");
  else if (strEQc (name, "VX_TABLE_RECORD"))
    strcpy (ctrlname, "VX_CONTROL");
  else
    {
      const char _control[] = "_CONTROL";
      // -Wstringop-truncation bug:
      // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=88780
      GCC80_DIAG_IGNORE (-Wstringop-truncation)
      strncpy (ctrlname, name, sizeof (ctrlname) - sizeof (_control) - 1);
      ctrlname[sizeof (ctrlname) - sizeof (_control)] = '\0';
      strncat (ctrlname, _control, sizeof (ctrlname) - 1);
      GCC80_DIAG_RESTORE
    }
  LOG_TRACE ("add %s\n", ctrlname);
  dxfname = strdup (ctrlname);

  // clang-format off
  ADD_TABLE_IF1 (LTYPE, LTYPE_CONTROL)
  else
  ADD_TABLE_IF1 (VPORT, VPORT_CONTROL)
  else
  ADD_TABLE_IF1 (APPID, APPID_CONTROL)
  else
  ADD_TABLE_IF1 (BLOCK_RECORD, BLOCK_CONTROL)
  else
  ADD_TABLE_IF1 (DIMSTYLE, DIMSTYLE_CONTROL)
  else
  ADD_TABLE_IF1 (LAYER, LAYER_CONTROL)
  else
  ADD_TABLE_IF1 (STYLE, STYLE_CONTROL)
  else
  ADD_TABLE_IF1 (UCS, UCS_CONTROL)
  else
  ADD_TABLE_IF1 (VIEW, VIEW_CONTROL)
  else
  // ADD_TABLE_IF1 (VX, VX_CONTROL)
  // else
  ADD_TABLE_IF1 (BLOCK_RECORD, BLOCK_CONTROL)
  else
  // clang-format on
  {
    // obj->name = "UNKNOWN_OBJ";
    obj->fixedtype = DWG_TYPE_UNKNOWN_OBJ;
    // undo NEW_OBJECT
    free (dxfname);
    free (obj->tio.object);
    dwg->num_objects--;
    LOG_ERROR ("Unknown DXF TABLE %s nor %s_CONTROL", name, name);
    dxf_free_pair (pair);
    return NULL;
  }
  if (!_obj)
    {
      // obj->name = "UNKNOWN_OBJ";
      obj->fixedtype = DWG_TYPE_UNKNOWN_OBJ;
      // undo NEW_OBJECT
      free (obj->tio.object);
      dwg->num_objects--;
      LOG_ERROR ("Empty _obj at DXF TABLE %s nor %s_CONTROL", name, name);
      dxf_free_pair (pair);
      return NULL;
    }
  obj->tio.object->objid = obj->index;
  is_xref_ref = 1;
  if (dwg_dynapi_entity_field (obj->name, "is_xref_ref"))
    dwg_dynapi_entity_set_value (_obj, obj->name, "is_xref_ref", &is_xref_ref,
                                 1);
  // default is_xdic_missing
  if (dwg->header.version >= R_2004)
    obj->tio.object->is_xdic_missing = 1;

  pair = dxf_read_pair (dat);
  // read common table until next 0 table or endtab
  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
        case 0:
          goto do_return;
        case 5:
        case 105: // for DIMSTYLE
          {
            Dwg_Object_Ref *ref;
            char ctrlobj[80];
            const char _object[] = "_OBJECT";
            dwg_add_handle (&obj->handle, 0, pair->value.h, obj);
            ref = dwg_add_handleref (dwg, 3, pair->value.h, obj);
            LOG_TRACE ("%s.handle = " FORMAT_H " [H %d]\n", ctrlname,
                       ARGS_H (obj->handle), pair->code);
            // also set the matching HEADER.*_CONTROL_OBJECT
            // -Wstringop-truncation bug:
            // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=88780
            GCC80_DIAG_IGNORE (-Wstringop-truncation)
            strncpy (ctrlobj, ctrlname,
                     sizeof (ctrlobj) - sizeof (_object) - 1);
            ctrlname[sizeof (ctrlobj) - sizeof (_object)] = '\0';
            strncat (ctrlobj, _object, sizeof (ctrlobj) - 1);
            GCC80_DIAG_RESTORE
            dwg_dynapi_header_set_value (dwg, ctrlobj, &ref, 0);
            LOG_TRACE ("HEADER.%s = " FORMAT_REF " [H 0]\n", ctrlobj,
                       ARGS_REF (ref));
          }
          break;
        case 100: // AcDbSymbolTableRecord, ... ignore
          break;
        case 102: // TODO {ACAD_XDICTIONARY {ACAD_REACTORS {BLKREFS
          break;
        case 330: // TODO: most likely {ACAD_REACTORS
          {
            BITCODE_H owh;
            if (!obj->tio.object->ownerhandle)
              {
                if (is_obj_absowner (obj)) // table record
                  owh = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
                else // relative
                  owh = dwg_add_handleref (dwg, 4, pair->value.h, obj);
                obj->tio.object->ownerhandle = owh;
                LOG_TRACE ("%s.ownerhandle = " FORMAT_REF " [H 330]\n",
                           ctrlname, ARGS_REF (owh));
              }
          }
          break;
        case 340:
          if (pair->value.h && strEQc (ctrlname, "DIMSTYLE_CONTROL"))
            {
              Dwg_Object_DIMSTYLE_CONTROL *o
                  = (Dwg_Object_DIMSTYLE_CONTROL *)_obj;
              if (!o->num_morehandles || j < 0 || j >= o->num_morehandles)
                {
                  LOG_ERROR ("Invalid DIMSTYLE_CONTROL.num_morehandles %d or "
                             "index %d",
                             o->num_morehandles, j);
                  break;
                }
              assert (o->morehandles);
              assert (j >= 0);
              assert (j < o->num_morehandles);
              o->morehandles[j]
                  = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
              LOG_TRACE ("%s.morehandles[%d] = " FORMAT_REF " [H 340]\n",
                         ctrlname, j, ARGS_REF (o->morehandles[j]));
              j++;
            }
          break;
        case 360: // {ACAD_XDICTIONARY TODO
          obj->tio.object->xdicobjhandle
              = dwg_add_handleref (dwg, 3, pair->value.h, obj);
          obj->tio.object->is_xdic_missing = 0;
          LOG_TRACE ("%s.xdicobjhandle = " FORMAT_REF " [H 360]\n", ctrlname,
                     ARGS_REF (obj->tio.object->xdicobjhandle));
          break;
        case 70:
          if (pair->value.u)
            {
              BITCODE_H *hdls, *old = NULL;
              // can be -1
              BITCODE_BL num_entries = pair->value.i < 0 ? 0 : pair->value.i;
              BITCODE_BL zero_entries = 0;
              if (num_entries > INT32_MAX // BS overflow
                  && obj->fixedtype != DWG_TYPE_BLOCK_CONTROL
                  && obj->fixedtype != DWG_TYPE_LAYER_CONTROL
                  && obj->fixedtype != DWG_TYPE_VIEW_CONTROL
                  && obj->fixedtype != DWG_TYPE_STYLE_CONTROL)
                {
                  LOG_ERROR ("%s.num_entries BS overflow", obj->name);
                  num_entries = 0;
                }
              // Pre-allocate for capacity but start at 0: entries are added
              // via PUSH_HV so they land at index 0, 1, ... not after NULLs
              dwg_dynapi_entity_value (_obj, obj->name, "entries", &old, NULL);
              free (old); // a repeated 70
              hdls = num_entries ? (BITCODE_H *)xcalloc (num_entries,
                                                         sizeof (BITCODE_H))
                                 : NULL;
              dwg_dynapi_entity_set_value (_obj, obj->name, "num_entries",
                                           &zero_entries, 1);
              LOG_TRACE ("%s.num_entries = %u [BL 70]\n", ctrlname,
                         num_entries);
              dwg_dynapi_entity_set_value (_obj, obj->name, "entries", &hdls,
                                           0);
              LOG_TRACE ("Add %d %s.%s\n", num_entries, ctrlname, "entries");
            }
          break;
        case 71:
          if (strEQc (ctrlname, "DIMSTYLE_CONTROL"))
            {
              if (pair->value.u)
                {
                  BITCODE_H *hdls, *old = NULL;
                  dwg_dynapi_entity_value (_obj, obj->name, "morehandles",
                                           &old, NULL);
                  free (old); // a repeated 71
                  hdls = (BITCODE_H *)xcalloc (pair->value.u,
                                               sizeof (BITCODE_H));
                  if (!hdls)
                    pair->value.u = 0;
                  dwg_dynapi_entity_set_value (
                      _obj, obj->name, "num_morehandles", &pair->value, is_tu);
                  LOG_TRACE ("%s.num_morehandles = %u [BL 71]\n", ctrlname,
                             pair->value.u);
                  dwg_dynapi_entity_set_value (_obj, obj->name, "morehandles",
                                               &hdls, 0);
                  LOG_TRACE ("Add %s.morehandles[%d]\n", ctrlname,
                             pair->value.u);
                }
              else
                {
                  LOG_TRACE ("%s.num_morehandles = %u [BL 71]\n", ctrlname,
                             pair->value.u);
                }
              break;
            }
          // fall through
        default:
          if (pair->code >= 1000 && pair->code < 1999)
            {
              add_eed (obj, obj->name, pair);
            }
          else
            LOG_ERROR ("Unknown DXF code %d for %s", pair->code, ctrlname);
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
do_return:
  // A DIMSTYLE_CONTROL with 71 but fewer 340 handles (e.g. from dxfrw)
  // would encode num_morehandles without its handles.
  if (obj->fixedtype == DWG_TYPE_DIMSTYLE_CONTROL)
    {
      Dwg_Object_DIMSTYLE_CONTROL *o = (Dwg_Object_DIMSTYLE_CONTROL *)_obj;
      if (o->num_morehandles > j)
        {
          LOG_TRACE ("%s.num_morehandles = %d [BL 71] (was %u)\n", ctrlname, j,
                     o->num_morehandles);
          o->num_morehandles = j;
          if (!j)
            {
              free (o->morehandles);
              o->morehandles = NULL;
            }
        }
    }
  // A minimal DXF will have no handle values, assign them then
  if (!obj->handle.value)
    {
      BITCODE_RLL next_handle = dxf_next_handle (dwg);
      // pass obj so object_map is populated for dwg_resolve_handle later
      dwg_add_handle (&obj->handle, 0, next_handle, obj);
      // adds header_vars->CONTROL ref
      (void)dwg_ctrl_table (dwg, name);
      LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                 obj->handle.size, obj->handle.value);
    }
  // default NULL handle
  if (!obj->tio.object->xdicobjhandle)
    {
      obj->tio.object->is_xdic_missing = 1;
      if (dwg->header.version >= R_13b1 && dwg->header.version < R_2004)
        obj->tio.object->xdicobjhandle = dwg_add_handleref (dwg, 3, 0, obj);
    }
  return pair;
}

/* by name or by ref.
   Note that we don't get the ref->obj here, as it may still move
   by realloc dwg->object[].
*/
BITCODE_H
find_tablehandle (Dwg_Data *restrict dwg, Dxf_Pair *restrict pair)
{
  BITCODE_H ref = NULL;
  const char *table = NULL;
  BITCODE_RLL absref = 0;
  BITCODE_RS r11_idx = 0;
  if (pair->code == 8)
    table = "LAYER";
  else if (pair->code == 1) // $DIMBLK
    table = "BLOCK";
  // some name: $DIMSTYLE, $UCSBASE, $UCSORTHOREF, $CMLSTYLE
  // not enough info, decide later
  else if (pair->code == 2)
    ;
  else if (pair->code == 3)
    table = "DIMSTYLE";
  // what is/was 4 and 5? VIEW? VX?
  else if (pair->code == 6)
    table = "LTYPE";
  else if (pair->code == 7)
    table = "STYLE";
  // a UCS name, but a hex handle in the DIMSTYLE.DIMLTYPE 345 and VPORT
  else if ((pair->code == 345 || pair->code == 346)
           && pair->type == DWG_VT_STRING)
    table = "UCS";

  if (table
      && dxf_find_tablehandle_cached (dwg, pair->value.s.ptr, table, &absref,
                                      &r11_idx))
    { // turn a 2 (hardowner) into a 5 (softref)
      ref = dwg_add_handleref (dwg, 5, absref, NULL);
      ref->r11_idx = r11_idx; // preserve table index for pre-R13
      return ref;
    }
  /* I think all these >300 are given by hex value, not by name */
  if (pair->code > 300)
    {
      // no relative offset
      ref = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
    }
#  if 0
  else if (pair->code == 331)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "VPORT");
  else if (pair->code == 390)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr,
                                       "PLOTSTYLENAME");
  else if (pair->code == 347)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "MATERIAL");
  else if (pair->code == 345 || pair->code == 346)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "UCS");
  else if (pair->code == 361) // SUN
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "SHADOW");
  else if (pair->code == 340) // or TABLESTYLE or LAYOUT or MLINESTYLE ...
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "STYLE");
  else if (pair->code == 342 || pair->code == 343)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "STYLE");
  else if (pair->code == 348)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "VISUALSTYLE");
  else if (pair->code == 332)
    ref = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "BACKGROUND");
#  endif
  return ref;
}

// add pair to XRECORD. *lastp is the last rbuf of its xdata list, kept by
// the caller, to append without walking the list (GH #1701).
static Dxf_Pair *
add_xdata (Bit_Chain *restrict dat, Dwg_Object *restrict obj,
           Dxf_Pair *restrict pair, Dwg_Resbuf **restrict lastp)
{
  BITCODE_BL num_xdata, xdata_size;
  // add pairs to xdata linked list
  Dwg_Resbuf *rbuf;
  Dwg_Object_XRECORD *_obj = obj->tio.object->tio.XRECORD;

  num_xdata = _obj->num_xdata;
  xdata_size = _obj->xdata_size;
  rbuf = (Dwg_Resbuf *)calloc (1, sizeof (Dwg_Resbuf));
  if (!rbuf)
    {
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  if (num_xdata && _obj->xdata)
    {
      Dwg_Resbuf *prev = *lastp;
      // add to end, not front
      if (!prev)
        {
          Dwg_Resbuf *xdata = prev = _obj->xdata;
          while (xdata)
            {
              prev = xdata;
              xdata = xdata->nextrb;
            }
        }
      prev->nextrb = rbuf;
    }
  else
    _obj->xdata = rbuf;
  *lastp = rbuf;

  xdata_size += 2; // RS
  rbuf->type = pair->code;
  switch (dwg_resbuf_value_type (rbuf->type))
    {
    case DWG_VT_STRING:
      if (!pair->value.s.ptr)
        goto invalid;
      PRE (R_2007) // TODO: nice would be the proper target version.
                   // dat->version
      {
        Dwg_Data *dwg = obj->parent;
        char *tv = dxf_to_TV (dwg, pair->value.s.ptr);
        size_t length = strlen (tv);
        rbuf->value.str.size = length & 0xFFFF;
        rbuf->value.str.codepage = dwg->header.codepage;
        rbuf->value.str.is_tu = 0;
        rbuf->value.str.u.data = tv == pair->value.s.ptr ? strdup (tv) : tv;
        LOG_TRACE ("xdata[%d]: \"%s\" [%d]\n", num_xdata,
                   rbuf->value.str.u.data, rbuf->type);
        xdata_size += 3 + rbuf->value.str.size;
      }
      LATER_VERSIONS
      {
        Dwg_Data *dwg = obj->parent;
        size_t length;
        char *u8 = dxf_to_utf8 (dwg, pair->value.s.ptr);
        rbuf->value.str.u.wdata = bit_utf8_to_TU (u8, 0);
        dxf_free_utf8 (u8, pair->value.s.ptr);
        if (!rbuf->value.str.u.wdata)
          goto invalid;
        // the chars, not the UTF-8 bytes
        length = bit_wcs2len (rbuf->value.str.u.wdata);
        rbuf->value.str.size = length & 0xFFFF;
        rbuf->value.str.is_tu = 1;
        LOG_TRACE ("xdata[%d]: \"%s\" [TU %d]\n", num_xdata, pair->value.s.ptr,
                   rbuf->type);
        xdata_size += 2 + 2 * rbuf->value.str.size;
      }
      break;
    case DWG_VT_REAL:
      rbuf->value.dbl = pair->value.d;
      LOG_TRACE ("xdata[%d]: %f [%d]\n", num_xdata, rbuf->value.dbl,
                 rbuf->type);
      xdata_size += 8;
      break;
    case DWG_VT_BOOL:
    case DWG_VT_INT8:
      rbuf->value.i8 = pair->value.i;
      LOG_TRACE ("xdata[%d]: %d [%d]\n", num_xdata, (int)rbuf->value.i8,
                 rbuf->type);
      xdata_size += 1;
      break;
    case DWG_VT_INT16:
      rbuf->value.i16 = pair->value.i;
      LOG_TRACE ("xdata[%d]: %d [%d]\n", num_xdata, (int)rbuf->value.i16,
                 rbuf->type);
      xdata_size += 2;
      break;
    case DWG_VT_INT32:
      rbuf->value.i32 = pair->value.l;
      LOG_TRACE ("xdata[%d]: %ld [%d]\n", num_xdata, (long)rbuf->value.i32,
                 rbuf->type);
      xdata_size += 4;
      break;
    case DWG_VT_INT64:
      rbuf->value.i64 = (BITCODE_BLL)pair->value.rll;
      LOG_TRACE ("xdata[%d]: " FORMAT_RLL " [%d]\n", num_xdata,
                 rbuf->value.i64, rbuf->type);
      xdata_size += 8;
      break;
    case DWG_VT_POINT3D:
      {
        // only the matching 20/30 (or 1020/1030...) are its coordinates
        const int xcode = pair->code;
        size_t pos;
        rbuf->value.pt[0] = pair->value.d;
        xdata_size += 24;
        for (int c = 1; c < 3; c++)
          {
            dxf_free_pair (pair);
            pos = bit_position (dat);
            pair = dxf_read_pair (dat);
            if (!pair)
              return NULL;
            if (pair->code != xcode + (c * 10))
              {
                if (c == 1)
                  LOG_WARN ("xdata[%d]: missing %d", num_xdata, xcode + 10);
                bit_set_position (dat, pos); // reset stream
                break;
              }
            rbuf->value.pt[c] = pair->value.d;
          }
        LOG_TRACE ("xdata[%d]: (%f,%f,%f) [%d]\n", num_xdata,
                   rbuf->value.pt[0], rbuf->value.pt[1], rbuf->value.pt[2],
                   rbuf->type);
      }
      break;
    case DWG_VT_BINARY:
      if (!pair->value.s.ptr)
        goto invalid;
      {
        // dxf_read_binary already decoded hex to binary for text DXF
        size_t blen = pair->value.s.len;
        unsigned char *s = (unsigned char *)malloc (blen);
        rbuf->value.str.u.data = (char *)s;
        rbuf->value.str.size = blen & 0xFFFF;
        memcpy (s, pair->value.s.ptr, blen);
        xdata_size += 1 + (blen & 0xFFFF);
        LOG_TRACE ("xdata[%d]: ", num_xdata);
        // LOG_TRACE_TF (rbuf->value.str.u.data, rbuf->value.str.size);
      }
      break;
    case DWG_VT_HANDLE:
    case DWG_VT_OBJECTID:
      xdata_size += 8;
      rbuf->value.absref = pair->value.h;
      LOG_TRACE ("xdata[%d]: " FORMAT_HV " [H %d]\n", num_xdata,
                 rbuf->value.absref, rbuf->type);
      break;
    case DWG_VT_INVALID:
    default:
    invalid:
      LOG_ERROR ("Invalid group code in rbuf: %d", rbuf->type);
    }

  num_xdata++;
  _obj->num_xdata = num_xdata;
  _obj->xdata_size = xdata_size;
  return pair;
}

// 350 or 360
static __nonnull_all void
add_dictionary_itemhandles (Dwg_Object *restrict obj, Dxf_Pair *restrict pair,
                            char *restrict text)
{
  // but not DICTIONARYVAR
  Dwg_Object_DICTIONARY *_obj
      = obj->tio.object->tio.DICTIONARY; // also DICTIONARYWDFLT
  Dwg_Data *dwg = obj->parent;
  BITCODE_BL num;
  BITCODE_H hdl;
  BITCODE_H *itemhandles;
  BITCODE_TV *texts;

  if (pair->code == 360)
    _obj->is_hardowner = 1;
  num = _obj->numitems;
  hdl = dwg_add_handleref (dwg, 2, pair->value.h, obj);
  LOG_TRACE ("%s.itemhandles[%d] = " FORMAT_REF " [H* %d]\n", obj->name, num,
             ARGS_REF (hdl), pair->code);
  itemhandles = (BITCODE_H *)realloc (_obj->itemhandles,
                                      (num + 1) * sizeof (BITCODE_H));
  if (!itemhandles)
    {
      LOG_ERROR ("Out of memory");
      return;
    }
  _obj->itemhandles = itemhandles;
  texts = (BITCODE_TV *)realloc (_obj->texts, (num + 1) * sizeof (BITCODE_TV));
  if (!texts)
    {
      LOG_ERROR ("Out of memory");
      return;
    }
  _obj->texts = texts;
  _obj->itemhandles[num] = hdl;
  _obj->texts[num] = dxf_add_T (dwg, text);
  LOG_TRACE ("%s.texts[%d] = %s [T* 3]\n", obj->name, num, text);
  _obj->numitems = num + 1;
}

/* The embedded object of an r2018 MTEXT, after its 101. Returns 0 for a code
   it does not know. */
static int
add_MTEXT_embedded (Dwg_Object *restrict obj, Dxf_Pair *restrict pair,
                    BITCODE_BL *restrict column_idx)
{
  Dwg_Entity_MTEXT *o = obj->tio.entity->tio.MTEXT;
  o->is_not_annotative = 1;
  switch (pair->code)
    {
    case 70:
      o->default_flag = pair->value.i ? 1 : 0;
      break;
    case 10:
    case 20:
    case 30:
    case 11:
    case 21:
    case 31:
    case 40:
    case 41:
      break; // redundant copies
    case 42:
      o->extents_width = pair->value.d;
      break;
    case 43:
      o->extents_height = pair->value.d;
      break;
    case 71:
      o->column_type = (BITCODE_BS)pair->value.i;
      break;
    case 72:
      if (o->column_type == 1)
        o->numfragments = pair->value.u;
      else if (!o->column_heights && pair->value.u < 10000)
        o->num_column_heights = pair->value.u;
      break;
    case 44:
      o->column_width = pair->value.d;
      break;
    case 45:
      o->gutter = pair->value.d;
      break;
    case 73:
      o->auto_height = pair->value.i ? 1 : 0;
      break;
    case 74:
      o->flow_reversed = pair->value.i ? 1 : 0;
      break;
    case 46:
      if (!o->num_column_heights)
        o->num_column_heights = 1;
      if (!o->column_heights)
        {
          o->column_heights = (BITCODE_BD *)xcalloc (o->num_column_heights,
                                                     sizeof (BITCODE_BD));
          if (!o->column_heights)
            {
              o->num_column_heights = 0;
              return 0;
            }
        }
      if (*column_idx >= o->num_column_heights)
        return 0;
      o->column_heights[*column_idx] = pair->value.d;
      LOG_TRACE ("MTEXT.column_heights[%u] = %f [BD* 46]\n",
                 (unsigned)*column_idx, pair->value.d);
      (*column_idx)++;
      break;
    default:
      return 0;
    }
  return 1;
}

static Dwg_AcDbMTextObjectEmbedded *
embedded_MTEXT (Dwg_Object *restrict obj)
{
  switch (obj->fixedtype)
    {
    case DWG_TYPE_ATTRIB:
      return &obj->tio.entity->tio.ATTRIB->mtext;
    case DWG_TYPE_ATTDEF:
      return &obj->tio.entity->tio.ATTDEF->mtext;
    case DWG_TYPE_GEOPOSITIONMARKER:
      return &obj->tio.entity->tio.GEOPOSITIONMARKER->mtext;
    default:
      return NULL;
    }
}

/* The embedded MTEXT of a GEOPOSITIONMARKER has no DXF groups for its common
   entity data and the AnnotScaleObject part: set them as ODA does. */
static void
init_embedded_MTEXT (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_AcDbMTextObjectEmbedded *m
      = &obj->tio.entity->tio.GEOPOSITIONMARKER->mtext;
  m->entmode = 2; // ODA writes 0, but rejects 0 with our NULL owner
  m->is_xdic_missing = 1;
  m->nolinks = 1;
  m->color.index = 256;
  m->color.raw = 256;
  m->ltype_scale = 1.0;
  m->linewt = 0x1d;
  m->layer = obj->tio.entity->layer;
  m->extrusion.z = 1.0;
  m->x_axis_dir.x = 1.0;
  m->attachment = 1;
  m->flow_dir = 1;
  m->linespace_style = 1;
  m->linespace_factor = 1.0;
  m->style = dxf_find_tablehandle_silent (dwg, "Standard", "STYLE");
  if (m->style && m->style->handleref.code != 5)
    m->style = dwg_add_handleref (dwg, 5, m->style->absolute_ref, NULL);
  m->is_not_annotative = 1;
  m->class_version = 4;
  m->default_flag = 1;
  m->ignore_attachment = 1;
}

/* The embedded MTEXT of a multi-line ATTDEF/ATTRIB (r2018) or of a
   GEOPOSITIONMARKER, after the 101 "Embedded Object" marker. The MTEXT fields
   come first, up to the background fill flag 90; the rest (annotative scale
   and columns) is not read, but it must not overwrite the fields of the
   parent entity itself. */
static void
add_embedded_MTEXT (Dwg_Object *restrict obj, Dxf_Pair *restrict pair,
                    int *restrict phase)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_AcDbMTextObjectEmbedded *m = embedded_MTEXT (obj);
  if (*phase)
    {
      if (pair->code == 45)
        m->bg_fill_scale = pair->value.d;
      return;
    }
  switch (pair->code)
    {
    case 10:
      m->ins_pt.x = pair->value.d;
      break;
    case 20:
      m->ins_pt.y = pair->value.d;
      break;
    case 30:
      m->ins_pt.z = pair->value.d;
      break;
    case 210:
      m->extrusion.x = pair->value.d;
      break;
    case 220:
      m->extrusion.y = pair->value.d;
      break;
    case 230:
      m->extrusion.z = pair->value.d;
      break;
    case 11:
      m->x_axis_dir.x = pair->value.d;
      break;
    case 21:
      m->x_axis_dir.y = pair->value.d;
      break;
    case 31:
      m->x_axis_dir.z = pair->value.d;
      break;
    case 41:
      m->rect_width = pair->value.d;
      break;
    case 46:
      m->rect_height = pair->value.d;
      break;
    case 40:
      m->text_height = pair->value.d;
      break;
    case 71:
      m->attachment = pair->value.i;
      break;
    case 72:
      m->flow_dir = pair->value.i;
      break;
    case 43:
      m->extents_height = pair->value.d;
      break;
    case 42:
      m->extents_width = pair->value.d;
      break;
    case 1:
      free (m->text); // a repeated 1
      m->text = dxf_add_T (dwg, pair->value.s.ptr);
      LOG_TRACE ("%s.mtext.text = %s [T 1]\n", obj->name,
                 pair->value.s.ptr ? pair->value.s.ptr : "");
      break;
    case 7:
      {
        BITCODE_H style
            = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "STYLE");
        if (style)
          {
            if (style->handleref.code != 5)
              style = dwg_add_handleref (dwg, 5, style->absolute_ref, NULL);
            m->style = style;
          }
      }
      break;
    // the AcDbEntity part of a GEOPOSITIONMARKER
    case 8:
      {
        BITCODE_H layer
            = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "LAYER");
        if (layer)
          {
            if (layer->handleref.code != 5)
              layer = dwg_add_handleref (dwg, 5, layer->absolute_ref, NULL);
            m->layer = layer;
          }
      }
      break;
    case 6: // the handle of another linetype is not kept
      if (pair->value.s.ptr && !strcasecmp (pair->value.s.ptr, "ByBlock"))
        m->ltype_flags = 1;
      else if (pair->value.s.ptr
               && !strcasecmp (pair->value.s.ptr, "Continuous"))
        m->ltype_flags = 2;
      break;
    case 62:
      m->color.index = pair->value.i;
      m->color.raw = pair->value.i & 0x1ff;
      break;
    case 370:
      m->linewt = dxf_revcvt_lweight (pair->value.i);
      break;
    case 48:
      m->ltype_scale = pair->value.d;
      break;
    case 60:
      m->invisible = pair->value.i;
      break;
    case 73:
      m->linespace_style = pair->value.i;
      break;
    case 44:
      m->linespace_factor = pair->value.d;
      break;
    case 90:
      m->bg_fill_flag = pair->value.u;
      *phase = 1;
      break;
    default:
      break;
    }
}

/* read to ent->preview, r2010+ code 160, earlier code 92.
   like WIPEOUT, LIGHT, MULTILEADER, ARC_DIMENSION or PROXY GRAPHICS vector
   data.
   Also handle empty preview_size, such as with MULTILEADER r2000.
*/
static Dxf_Pair *
add_ent_preview (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                 Dxf_Pair *restrict pair)
{
  Dwg_Object_Entity *ent = obj->tio.entity;
  size_t written = 0;

  if (obj->supertype != DWG_SUPERTYPE_ENTITY)
    {
      LOG_ERROR ("%s is no entity for a preview", obj->name);
      return pair;
    }
  if (ent->preview_size)
    {
      // This would corrupt the previous preview chain, don't append
      LOG_ERROR ("Skip duplicate %s.preview", obj->name);
      dxf_free_pair (pair);
      return dxf_read_pair (dat);
    }
  free (ent->preview);
  ent->preview = NULL;
  ent->preview_exists = 0;
  ent->preview_size = pair->code == 160  ? pair->value.rll
                      : pair->code == 92 ? pair->value.u
                                         : 0;
  if (!ent->preview_size && pair->code != 310)
    {
      dxf_free_pair (pair);
      return dxf_read_pair (dat);
    }
  // 16MB is below any MAX_SIZE_BUF, which also fails -Wtype-limits on 32bit
  if (ent->preview_size > 0x1000000)
    {
      LOG_ERROR ("Invalid %s.preview_size", obj->name);
      // reset the size it rejects, instead of keeping it with the old
      // preview
      ent->preview_size = 0;
      dxf_free_pair (pair);
      return NULL;
    }
  ent->preview
      = (BITCODE_TF)calloc (ent->preview_size ? ent->preview_size : 127, 1);
  if (!ent->preview)
    {
      LOG_ERROR ("Out of memory");
      return NULL;
    }
  LOG_TRACE ("%s.preview_size = " FORMAT_BLL " [BLL %d]\n", obj->name,
             ent->preview_size, pair->code);

  if (pair->code != 310)
    {
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  while (pair != NULL && pair->code == 310 && pair->value.s.ptr)
    {
      // dxf_read_binary already decoded hex to binary for text DXF
      const size_t blen = pair->value.s.len;
      BITCODE_TF s;

      // an empty chunk (invalid hex) would be realloc (p, 0), which frees p
      // and returns NULL: a double free later. GHSA-jqp7-x35p-3wvx
      if (!blen)
        {
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          continue;
        }
      if (!ent->preview_size)
        {
          BITCODE_TF preview;
          preview = (BITCODE_TF)realloc (ent->preview, written + blen);
          if (!preview)
            {
              LOG_ERROR ("Out of memory");
              return NULL;
            }
          ent->preview = preview;
        }
      else if (blen + written > ent->preview_size)
        {
          LOG_ERROR ("%s.preview overflow: %" PRIuSIZE " + written %" PRIuSIZE
                     " > size: " FORMAT_BLL,
                     obj->name, blen, written, ent->preview_size);
          return pair;
        }
      s = &ent->preview[written];
      memcpy (s, pair->value.s.ptr, blen);
      written += blen;
      LOG_TRACE ("%s.preview += %" PRIuSIZE " (%" PRIuSIZE "/" FORMAT_BLL
                 ")\n",
                 obj->name, blen, written, ent->preview_size);

      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  if (!ent->preview_size)
    ent->preview_size = written;
  if (ent->preview_size)
    ent->preview_exists = 1;
  return pair;
}

/* PROXY_ENTITY: the 92 (or 64-bit 160) size of the proxy graphics, followed
   by the binary 310 stream of the graphics and then the entity data (of 93,
   or 64-bit 161, bits), in any chunking. The graphics may be empty, with
   only the entity data following. The graphics are also the preview (par 29)
   of the common entity data, which is written by the encoder. */
static Dxf_Pair *
add_proxy_entity_data (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                       Dxf_Pair *restrict pair)
{
  Dwg_Object_Entity *ent = obj->tio.entity;
  Dwg_Entity_PROXY_ENTITY *o = ent->tio.PROXY_ENTITY;
  const int gcode = pair->code;
  const size_t gsize
      = gcode == 160 ? (size_t)pair->value.rll : (size_t)pair->value.u;
  unsigned char *stream = NULL;
  size_t len = 0, cap = 0;
  BITCODE_BL numbits = 0;
  bool has_numbits = false;

  if (gsize > 0x1000000)
    {
      LOG_ERROR ("Invalid %s.proxy_graphics_size %" PRIuSIZE, obj->name,
                 gsize);
      dxf_free_pair (pair);
      return dxf_read_pair (dat);
    }
  if (gsize && (ent->preview_size || o->proxy_graphics))
    {
      LOG_ERROR ("Skip duplicate %s.proxy_graphics", obj->name);
      dxf_free_pair (pair);
      return dxf_read_pair (dat);
    }
  LOG_TRACE ("%s.proxy_graphics_size = %" PRIuSIZE " [BL %d]\n", obj->name,
             gsize, gcode);
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  while (pair != NULL
         && (pair->code == 310 || pair->code == 93 || pair->code == 161))
    {
      if (pair->code == 93 || pair->code == 161)
        {
          numbits = pair->code == 161 ? (BITCODE_BL)pair->value.rll
                                      : pair->value.u;
          has_numbits = true;
          LOG_TRACE ("%s.data_numbits = %u [BL %d]\n", obj->name, numbits,
                     pair->code);
        }
      else if (pair->value.s.ptr && pair->value.s.len)
        {
          // dxf_read_binary already decoded hex to binary for text DXF
          const size_t blen = pair->value.s.len;
          if (blen + len > 0x2000000)
            {
              LOG_ERROR ("%s.proxy_graphics overflow", obj->name);
              free (stream);
              return pair;
            }
          if (len + blen > cap)
            {
              unsigned char *tmp;
              cap = (len + blen) * 2;
              tmp = (unsigned char *)realloc (stream, cap);
              if (!tmp)
                {
                  LOG_ERROR ("Out of memory");
                  free (stream);
                  return NULL;
                }
              stream = tmp;
            }
          memcpy (&stream[len], pair->value.s.ptr, blen);
          len += blen;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  if (len < gsize)
    {
      LOG_ERROR ("%s.proxy_graphics %" PRIuSIZE " < size %" PRIuSIZE,
                 obj->name, len, gsize);
      free (stream);
      return pair;
    }
  // the graphics: the proxy_graphics and the common preview
  if (gsize)
    {
      o->proxy_graphics = (BITCODE_RC *)malloc (gsize);
      ent->preview = (BITCODE_TF)malloc (gsize);
      if (!o->proxy_graphics || !ent->preview)
        {
          free (o->proxy_graphics);
          free (ent->preview);
          o->proxy_graphics = NULL;
          ent->preview = NULL;
          free (stream);
          LOG_ERROR ("Out of memory");
          return NULL;
        }
      memcpy (o->proxy_graphics, stream, gsize);
      memcpy (ent->preview, stream, gsize);
      o->proxy_graphics_size = (BITCODE_BL)gsize;
      ent->preview_size = gsize;
      ent->preview_exists = 1;
    }
  // the rest are the entity data
  if (len > gsize)
    {
      const size_t dsize = len - gsize;
      o->data = (BITCODE_RC *)malloc (dsize);
      if (!o->data)
        {
          free (stream);
          LOG_ERROR ("Out of memory");
          return NULL;
        }
      // do not trust the 93 size: it must match the data
      if (has_numbits && ((size_t)numbits + 7) / 8 != dsize)
        {
          LOG_ERROR ("Invalid %s.data_numbits %u for %" PRIuSIZE " bytes",
                     obj->name, numbits, dsize);
          free (o->data);
          o->data = NULL;
          o->data_size = 0;
          o->data_numbits = 0;
          free (stream);
          return pair;
        }
      memcpy (o->data, &stream[gsize], dsize);
      o->data_size = (BITCODE_BL)dsize;
      o->data_numbits = has_numbits ? numbits : (BITCODE_BL)(dsize * 8);
    }
  else if (has_numbits && numbits)
    {
      LOG_ERROR ("Invalid %s.data_numbits %u without data", obj->name,
                 numbits);
    }
  free (stream);
  return pair;
}

// read to BLOCK_HEADER.preview (310), filling in the size
static Dxf_Pair *
add_block_preview (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                   Dxf_Pair *restrict pair)
{
  Dwg_Object_BLOCK_HEADER *_obj = obj->tio.object->tio.BLOCK_HEADER;
  size_t written = 0;

  if (obj->type != DWG_TYPE_BLOCK_HEADER)
    {
      LOG_ERROR ("%s is no BLOCK_HEADER for a preview", obj->name);
      return pair;
    }
  if (pair->code != 310)
    {
      LOG_ERROR ("Invalid %s.preview code %d, need 310", obj->name,
                 pair->code);
      return pair;
    }
  free (_obj->preview);
  _obj->preview = NULL;
  _obj->preview_size = 0;
  while (pair != NULL && pair->code == 310)
    {
      const char *pos = pair->value.s.ptr;
      {
        // dxf_read_binary already decoded hex to binary for text DXF
        const size_t blen = pair->value.s.len;
        if (blen)
          {
            BITCODE_TF preview;
            preview = (BITCODE_TF)realloc (_obj->preview, written + blen);
            if (!preview)
              {
                LOG_ERROR ("Out of memory");
                return NULL;
              }
            _obj->preview = preview;
            memcpy (&_obj->preview[written], pos, blen);
            written += blen;
            LOG_TRACE ("BLOCK_HEADER.preview += %" PRIuSIZE " (%" PRIuSIZE
                       ")\n",
                       blen, written);
          }
      }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  _obj->preview_size = written & 0xFFFFFFFF;
  LOG_TRACE ("BLOCK_HEADER.preview_size = %" PRIuSIZE " [BL 0]\n", written);
  return pair;
}

// only need to process conflicting SPLINE DXF codes here. the rest is done via
// dynapi.
// TODO: also for HELIX (where SPLINE is a subclass), pass obj then.
static int
add_SPLINE (Dwg_Entity_SPLINE *restrict o, Bit_Chain *restrict dat,
            Dxf_Pair *restrict pair, int *restrict jp,
            BITCODE_RS *restrict flagp, BITCODE_BL *restrict weight_idx)
{
  int j = *jp;
  if (pair->code == 210 || pair->code == 220 || pair->code == 230)
    return 0; // ignore extrusion in the dwg (planar only)
  else if (pair->code == 70)
    {
      BITCODE_RS flag = *flagp;
      *flagp = flag = pair->value.i;
      o->flag = flag;
      LOG_TRACE ("SPLINE.flag = %d [70]\n", flag);
      if (flag & 1)
        {
          o->closed_b = 1;
          LOG_TRACE ("=> SPLINE.closed_b = 1 [B 0] (bit 0)\n");
        }
      if (flag & 2)
        {
          o->periodic = 1;
          LOG_TRACE ("=> SPLINE.periodic = 1 [B 0] (bit 1)\n");
        }
      if (flag & 4)
        {
          o->rational = 1;
          LOG_TRACE ("=> SPLINE.rational = 1 [B 0] (bit 2)\n");
        }
      if (flag & 32)
        o->scenario = 2; // bezier: planar
      else
        o->scenario = 1;
      LOG_TRACE ("=> SPLINE.scenario = %d [BL 0]\n", o->scenario);
      return 1; // found
    }
  else if (pair->code == 71)
    {
      o->degree = pair->value.i;
      LOG_TRACE ("SPLINE.degree = %d [BL 71]\n", o->degree);
      return 1; // found
    }
  else if (pair->code == 72)
    {
      o->num_knots = pair->value.i;
      *jp = 0;
      free (o->knots); // a repeated 72
      // nothing to allocate nor to free without knots
      o->knots = o->num_knots ? (BITCODE_BD *)xcalloc (o->num_knots,
                                                       sizeof (BITCODE_BD))
                              : NULL;
      if (o->num_knots && !o->knots)
        {
          o->num_knots = 0;
          return 0;
        }
      LOG_TRACE ("SPLINE.num_knots = %d [BS 72]\n", o->num_knots);
      return 1; // found
    }
  else if (pair->code == 73)
    {
      o->num_ctrl_pts = pair->value.i;
      *jp = 0;
      *weight_idx = 0;
      o->weighted = 0;
      free (o->ctrl_pts); // a repeated 73
      o->ctrl_pts = o->num_ctrl_pts ? (Dwg_SPLINE_control_point *)xcalloc (
                                          o->num_ctrl_pts,
                                          sizeof (Dwg_SPLINE_control_point))
                                    : NULL;
      if (o->num_ctrl_pts && !o->ctrl_pts)
        {
          o->num_ctrl_pts = 0;
          return 0;
        }
      LOG_TRACE ("SPLINE.num_ctrl_pts = %d [BS 73]\n", o->num_ctrl_pts);
      return 1; // found
    }
  else if (pair->code == 74)
    {
      o->num_fit_pts = pair->value.i;
      *jp = 0;
      free (o->fit_pts); // a repeated 74
      o->fit_pts
          = o->num_fit_pts
                ? (BITCODE_3BD *)xcalloc (o->num_fit_pts, sizeof (BITCODE_3BD))
                : NULL;
      if (o->num_fit_pts && !o->fit_pts)
        {
          o->num_fit_pts = 0;
          return 0;
        }
      j = 0;
      if (!o->num_ctrl_pts && !o->num_knots)
        {
          // Only fit points (e.g. ezdxf output): this can only be stored
          // as a scenario-2 (bezier) spline. Scenario 1 would encode zero
          // knots and zero control points: an empty spline, silently lost.
          o->scenario = 2;
          LOG_TRACE ("=> SPLINE.scenario = 2 [BL 0] (fit points only)\n");
        }
      o->flag |= 1024;
      LOG_TRACE ("SPLINE.num_fit_pts = %d [BS 74]\n", o->num_fit_pts);
      return 1; // found
    }
  else if (pair->code == 40) // knots[] BD*
    {
      if (!o->knots || j >= (int)o->num_knots)
        {
          LOG_ERROR ("SPLINE.knots[%d] overflow, max %d", *jp, o->num_knots);
          return 1; // found
        }
      o->knots[j] = pair->value.d;
      LOG_TRACE ("SPLINE.knots[%d] = %f [BD* 40]\n", *jp, pair->value.d);
      j++;
      *jp = j;
      if (j == (int)o->num_knots)
        *jp = 0;
      return 1; // found
    }
  else if (pair->code == 10) // ctrl_pts[].x 3BD
    {
      if (!o->ctrl_pts || j >= (int)o->num_ctrl_pts)
        {
          LOG_ERROR ("SPLINE.ctrl_pts[%d] overflow, max %d", *jp,
                     o->num_ctrl_pts);
          return 1; // found
        }
      o->ctrl_pts[j].parent = o;
      o->ctrl_pts[j].x = pair->value.d;
      return 1; // found
    }
  else if (pair->code == 20) // ctrl_pts[].y 3BD
    {
      if (!o->ctrl_pts || j >= (int)o->num_ctrl_pts)
        {
          LOG_ERROR ("SPLINE.ctrl_pts[%d] overflow, max %d", j,
                     o->num_ctrl_pts);
          return 1; // found
        }
      o->ctrl_pts[j].y = pair->value.d;
      return 1; // found
    }
  else if (pair->code == 30) // ctrl_pts[].z 3BD
    {
      if (!o->ctrl_pts || j >= (int)o->num_ctrl_pts)
        {
          LOG_ERROR ("SPLINE.ctrl_pts[%d] overflow, max %d", j,
                     o->num_ctrl_pts);
          return 1; // found
        }
      o->ctrl_pts[j].z = pair->value.d;
      LOG_TRACE ("SPLINE.ctrl_pts[%d] = (%f, %f, %f) [3BD* 10]\n", *jp,
                 o->ctrl_pts[j].x, o->ctrl_pts[j].y, o->ctrl_pts[j].z);
      j++;
      *jp = j;
      if (j == (int)o->num_ctrl_pts)
        *jp = 0;
      return 1; // found
    }
  else if (pair->code == 41) // ctrl_pts[].w
    {
      const BITCODE_BL idx = *weight_idx;
      if (!o->ctrl_pts || idx >= o->num_ctrl_pts)
        {
          LOG_ERROR ("SPLINE weight[" FORMAT_BL "] overflow, max " FORMAT_BL,
                     idx, o->num_ctrl_pts);
          return 1;
        }
      if (!idx)
        {
          for (BITCODE_BL i = 0; i < o->num_ctrl_pts; i++)
            o->ctrl_pts[i].w = 1.0;
          o->weighted = 1;
        }
      o->ctrl_pts[idx].w = pair->value.d;
      ++*weight_idx;
      LOG_TRACE ("SPLINE.ctrl_pts[" FORMAT_BL "].w = %f [BD* 41]\n", idx,
                 o->ctrl_pts[idx].w);
      return 1;
    }
  else if (pair->code == 11) // fit_pts[].x 3BD
    {
      if (!o->fit_pts || j >= o->num_fit_pts)
        {
          LOG_ERROR ("SPLINE.fit_pts[%d] overflow, max %d", j, o->num_fit_pts);
          return 1; // found
        }
      o->fit_pts[j].x = pair->value.d;
      return 1; // found
    }
  else if (pair->code == 21) // fit_pts[].y 3BD
    {
      if (!o->fit_pts || j >= o->num_fit_pts)
        {
          LOG_ERROR ("SPLINE.fit_pts[%d] overflow, max %d", j, o->num_fit_pts);
          return 1; // found
        }
      o->fit_pts[j].y = pair->value.d;
      return 1; // found
    }
  else if (pair->code == 31) // fit_pts[].z 3BD
    {
      if (!o->fit_pts || j >= o->num_fit_pts)
        {
          LOG_ERROR ("SPLINE.fit_pts[%d] overflow, max %d", j, o->num_fit_pts);
          return 1; // found
        }
      o->fit_pts[j].z = pair->value.d;
      LOG_TRACE ("SPLINE.fit_pts[%d] = (%f, %f, %f) [3BD* 11]\n", *jp,
                 o->fit_pts[j].x, o->fit_pts[j].y, o->fit_pts[j].z);
      j++;
      *jp = j;
      if (j == (int)o->num_fit_pts)
        *jp = 0;
      return 1; // found
    }
  return 0;
}

// A HELIX has the SPLINE fields as subclass, but in another order, so work on
// a temporary SPLINE and copy the fields back.
static int
add_HELIX_SPLINE (Dwg_Entity_HELIX *restrict o, Bit_Chain *restrict dat,
                  Dxf_Pair *restrict pair, int *restrict jp,
                  BITCODE_RS *restrict flagp, BITCODE_BL *restrict weight_idx)
{
  Dwg_Entity_SPLINE s;
  int found;
  BITCODE_BL i;

  memset (&s, 0, sizeof (s));
  s.flag = (BITCODE_RS)o->flag;
  s.scenario = o->scenario;
  s.degree = o->degree;
  s.splineflags = o->splineflags;
  s.knotparam = o->knotparam;
  s.fit_tol = o->fit_tol;
  s.beg_tan_vec = o->beg_tan_vec;
  s.end_tan_vec = o->end_tan_vec;
  s.closed_b = o->closed_b;
  s.periodic = o->periodic;
  s.rational = o->rational;
  s.weighted = o->weighted;
  s.knot_tol = o->knot_tol;
  s.ctrl_tol = o->ctrl_tol;
  s.num_fit_pts = o->num_fit_pts;
  s.fit_pts = o->fit_pts;
  s.num_knots = o->num_knots;
  s.knots = o->knots;
  s.num_ctrl_pts = o->num_ctrl_pts;
  s.ctrl_pts = o->ctrl_pts;
  found = add_SPLINE (&s, dat, pair, jp, flagp, weight_idx);
  o->flag = s.flag;
  o->scenario = s.scenario;
  o->degree = s.degree;
  o->closed_b = s.closed_b;
  o->periodic = s.periodic;
  o->rational = s.rational;
  o->weighted = s.weighted;
  o->num_fit_pts = s.num_fit_pts;
  o->fit_pts = s.fit_pts;
  o->num_knots = s.num_knots;
  o->knots = s.knots;
  o->num_ctrl_pts = s.num_ctrl_pts;
  o->ctrl_pts = s.ctrl_pts;
  if (o->ctrl_pts)
    for (i = 0; i < o->num_ctrl_pts; i++)
      o->ctrl_pts[i].parent = (Dwg_Entity_SPLINE *)o;
  return found;
}

// the y and z of a 3BD after its x pair. Returns 1 on failure, with the
// unexpected pair (or NULL) in failpair.
static int
dxf_read_3BD_yz (Bit_Chain *restrict dat, const int code,
                 BITCODE_3BD *restrict pt, const Dxf_Pair *restrict xpair,
                 Dxf_Pair **restrict failpair)
{
  Dxf_Pair *pair;
  pt->x = xpair->value.d;
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != code + 10)
    {
      *failpair = pair;
      return 1;
    }
  pt->y = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  if (!pair || pair->code != code + 20)
    {
      *failpair = pair;
      return 1;
    }
  pt->z = pair->value.d;
  dxf_free_pair (pair);
  return 0;
}

static int
add_MLINE (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
           Dxf_Pair *restrict pair, int *restrict jp, int *restrict kp,
           int *restrict lp)
{
  Dwg_Entity_MLINE *o = obj->tio.entity->tio.MLINE;
  int found = 1;
  int j = *jp;
  int k = *kp;
  int l = *lp;

  // the spec limits these counts, and frees nothing above
  if ((pair->code == 72 || pair->code == 74 || pair->code == 75)
      && (pair->value.i < 0 || pair->value.i > 5000))
    {
      LOG_ERROR ("Invalid MLINE %d count %d", pair->code, pair->value.i);
      return 2;
    }
  if (pair->code == 72)
    {
      if (o->num_verts || o->verts)
        {
          LOG_ERROR ("MLINE.num_verts already set");
          return 2;
        }
      if (!dxf_count_ok (dat, pair->value.i > 0 ? pair->value.i : 0))
        {
          LOG_ERROR ("Invalid MLINE.num_verts %d", pair->value.i);
          return 2;
        }
      if (pair->value.i <= 0) // nothing to allocate, nothing to free
        {
          LOG_TRACE ("MLINE.num_verts = %d [BS 72]\n", pair->value.i);
          return 0;
        }
      o->num_verts = pair->value.i;
      o->parent = obj->tio.entity;
      o->verts = (Dwg_MLINE_vertex *)xcalloc (o->num_verts,
                                              sizeof (Dwg_MLINE_vertex));
      if (!o->verts)
        {
          o->num_verts = 0;
          return 0;
        }
      if (o->num_lines)
        {
          for (int _j = 0; _j < o->num_verts; _j++)
            {
              o->verts[_j].lines = (Dwg_MLINE_line *)xcalloc (
                  o->num_lines, sizeof (Dwg_MLINE_line));
              if (!o->verts[_j].lines)
                {
                  o->num_lines = 0;
                  return 2;
                }
            }
        }
      LOG_TRACE ("MLINE.num_verts = %d [BS 72]\n", o->num_verts);
      *jp = 0;
    }
  else if (pair->code == 73)
    {
      // the count follows its array; the lines are allocated at it, so
      // refuse a later 73
      if (o->num_lines || (o->num_verts && o->verts[0].lines))
        {
          LOG_ERROR ("MLINE.num_lines already set");
          return 2;
        }
      if (!dxf_count_ok (dat, (uint64_t)(pair->value.i & 0xff) * o->num_verts))
        {
          LOG_ERROR ("Invalid MLINE.num_lines %d", pair->value.i);
          return 2;
        }
      o->num_lines = pair->value.i;
      if (o->num_lines && o->num_verts && !o->verts[0].lines)
        {
          for (int _j = 0; _j < o->num_verts; _j++)
            {
              o->verts[_j].lines = (Dwg_MLINE_line *)xcalloc (
                  o->num_lines, sizeof (Dwg_MLINE_line));
              if (!o->verts[_j].lines)
                {
                  o->num_lines = 0;
                  return 2;
                }
            }
        }
      LOG_TRACE ("MLINE.num_lines = %d [BS 73]\n", o->num_lines);
      *kp = 0;
    }
  else if (pair->code == 11 && o->num_verts)
    {

#  define CHK_verts                                                           \
    if (!o->verts || j < 0 || j >= o->num_verts)                              \
      {                                                                       \
        LOG_ERROR ("MLINE.verts[%d] out of bounds", j);                       \
        return 2;                                                             \
      }                                                                       \
    assert (o->verts);                                                        \
    assert (j >= 0);                                                          \
    assert (j < o->num_verts)

      CHK_verts;
      o->verts[j].parent = o;
      o->verts[j].vertex.x = pair->value.d;
    }
  else if (pair->code == 21 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].vertex.y = pair->value.d;
    }
  else if (pair->code == 31 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].vertex.z = pair->value.d;
      LOG_TRACE ("MLINE.verts[%d] = (%f, %f, %f) [3BD* 11]\n", j,
                 o->verts[j].vertex.x, o->verts[j].vertex.y,
                 o->verts[j].vertex.z);
    }
  else if (pair->code == 12 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].vertex_direction.x = pair->value.d;
    }
  else if (pair->code == 22 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].vertex_direction.y = pair->value.d;
    }
  else if (pair->code == 32 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].vertex_direction.z = pair->value.d;
      LOG_TRACE ("MLINE.vertex_direction[%d] = (%f, %f, %f) [3BD* 12]\n", j,
                 o->verts[j].vertex_direction.x,
                 o->verts[j].vertex_direction.y,
                 o->verts[j].vertex_direction.z);
    }
  else if (pair->code == 13 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].miter_direction.x = pair->value.d;
    }
  else if (pair->code == 23 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].miter_direction.y = pair->value.d;
    }
  else if (pair->code == 33 && o->num_verts)
    {
      CHK_verts;
      o->verts[j].miter_direction.z = pair->value.d;
      LOG_TRACE ("MLINE.miter_direction[%d] = (%f, %f, %f) [3BD* 13]\n", j,
                 o->verts[j].miter_direction.x, o->verts[j].miter_direction.y,
                 o->verts[j].miter_direction.z);
      // if (j != o->num_verts - 1)
      //  j++; // not the last
      *kp = 0;
    }
  else if (pair->code == 74 && o->num_lines)
    {
      CHK_verts;

#  define CHK_lines                                                           \
    if (k < 0 || k >= (int)o->num_lines || !o->verts[j].lines)                \
      {                                                                       \
        LOG_ERROR ("MLINE.verts[%d].lines[%d] out of bounds", j, k);          \
        return 2;                                                             \
      }                                                                       \
    assert (o->verts[j].lines);                                               \
    assert (k >= 0 && k < (int)o->num_lines)

      CHK_lines;
      o->verts[j].lines[k].parent = &o->verts[j];
      if (o->verts[j].lines[k].segparms) // a repeated 74
        {
          LOG_ERROR ("MLINE.v[%d].l[%d].num_segparms already set", j, k);
          return 2;
        }
      o->verts[j].lines[k].num_segparms = pair->value.i;
      if (pair->value.i > 0)
        o->verts[j].lines[k].segparms
            = (BITCODE_BD *)xcalloc (pair->value.i, sizeof (BITCODE_BD));
      if (pair->value.i > 0 && !o->verts[j].lines[k].segparms)
        {
          o->verts[j].lines[k].num_segparms = 0;
          return 2;
        }
      LOG_TRACE ("MLINE.v[%d].l[%d].num_segparms = %d [BS 74]\n", j, k,
                 pair->value.i);
      *lp = 0;
    }
  else if (pair->code == 41 && o->num_lines)
    {
      CHK_verts;
      CHK_lines;
      if (l < 0 || l >= o->verts[j].lines[k].num_segparms
          || !o->verts[j].lines[k].segparms)
        return 2;
      assert (l >= 0);
      assert (o->verts[j].lines);
      assert (l < o->verts[j].lines[k].num_segparms);

      o->verts[j].lines[k].segparms[l] = pair->value.d;
      LOG_TRACE ("MLINE.v[%d].l[%d].segparms[%d] = %f [BD 41]\n", j, k, l,
                 pair->value.d);
      l++;
      *lp = l;
    }
  else if (pair->code == 75 && o->num_lines)
    {
      CHK_verts;
      CHK_lines;
      o->verts[j].lines[k].num_areafillparms = pair->value.i;
      LOG_TRACE ("MLINE.v[%d].l[%d].num_areafillparms = %d [BS 75]\n", j, k,
                 pair->value.i);
      if (!pair->value.i)
        {
          k++; // next line
          if (k == o->num_lines)
            {
              j++; // next vertex
              *jp = j;
              k = 0;
            }
          *kp = k;
        }
      *lp = 0;
    }
  else if (pair->code == 42 && o->num_lines)
    {
      CHK_verts;
      CHK_lines;
      if (l < 0 || l >= o->verts[j].lines[k].num_areafillparms
          || !o->verts[j].lines[k].areafillparms)
        return 2;
      assert (l >= 0);
      assert (l < o->verts[j].lines[k].num_areafillparms);

      o->verts[j].lines[k].areafillparms[l] = pair->value.d;
      LOG_TRACE ("MLINE.v[%d].l[%d].areafillparms[%d] = %f [BD 42]\n", j, k, l,
                 pair->value.d);
      l++;
      *lp = l;
      if (l == o->verts[j].lines[k].num_areafillparms)
        {
          l = 0;
          *lp = l;
          k++; // next line
          if (k == o->num_lines)
            {
              j++; // next vertex
              *jp = j;
              k = 0;
            }
          *kp = k;
        }
    }
  else
    found = 0;

  return found;
}

#  undef CHK_verts
#  undef CHK_lines

/* Dwg_EvalExpr.value is a union, selected by value_code as in
   AcDbEvalExpr_fields: the value_code whose member this DXF code sets,
   or 0 if it sets none. */
static int
evalexpr_value_code (const int dxf)
{
  switch (dxf)
    {
    case 40:
    case 140:
      return 40;
    case 10:
    case 20:
      return 10;
    case 11:
    case 21:
    case 31:
      return 11;
    case 1:
      return 1;
    case 70:
      return 70;
    case 91:
      return 91;
    default:
      return 0;
    }
}

static Dxf_Pair *
add_AcDbEvalExpr (Dwg_Object *restrict obj, char *_obj,
                  Bit_Chain *restrict dat, Dxf_Pair *restrict pair)
{
  Dwg_EvalExpr *ee;
  const char *const evalexpr = "evalexpr";
  Dwg_Data *dwg = obj->parent;
  const Dwg_DYNAPI_field *f1 = dwg_dynapi_entity_field (obj->name, evalexpr);
  if (!f1)
    return pair;
  ee = (Dwg_EvalExpr *)&(_obj)[f1->offset];
  // a repeated AcDbEvalExpr: the previous union member is not ours anymore
  if (ee->value_code == 1)
    free (ee->value.text1);
  memset (&ee->value, 0, sizeof (ee->value));
  ee->parentid = -1;
  ee->value_code = -9999; // none, until a 70 selects the value member
  while (pair && pair->code != 100 && pair->code != 0)
    {
      if (pair->code == 90)
        {
          ee->nodeid = pair->value.u;
          LOG_TRACE ("%s.%s.%s = %u [BL %d]\n", obj->name, evalexpr, "nodeid",
                     pair->value.u, pair->code);
        }
      else if (pair->code == 98)
        {
          ee->major = pair->value.u;
          LOG_TRACE ("%s.%s.%s = %u [BL %d]\n", obj->name, evalexpr, "major",
                     pair->value.u, pair->code);
        }
      else if (pair->code == 99)
        {
          ee->minor = pair->value.u;
          LOG_TRACE ("%s.%s.%s = %u [BL %d]\n", obj->name, evalexpr, "minor",
                     pair->value.u, pair->code);
        }
      else if (pair->code == 70 && ee->value_code == -9999)
        {
          ee->value_code = pair->value.i;
          LOG_TRACE ("%s.%s.%s = %d [BSd %d]\n", obj->name, evalexpr,
                     "value_code", pair->value.i, pair->code);
        }
      // only the value member value_code selects
      else if (evalexpr_value_code (pair->code)
               && evalexpr_value_code (pair->code) != ee->value_code)
        {
          if (pair->code != 1 || ee->value_code) // the 1 before 70 is empty
            LOG_ERROR ("Invalid DXF code %d for %s.value_code %d", pair->code,
                       "AcDbEvalExpr", (int)ee->value_code);
        }
      else if (pair->code == 40 || pair->code == 140)
        {
          ee->value.num40 = pair->value.d;
          LOG_TRACE ("%s.%s.%s = %f [BD %d]\n", obj->name, evalexpr,
                     "value.num40", pair->value.d, pair->code);
        }
      else if (pair->code == 10)
        {
          ee->value.pt2d.x = pair->value.d;
        }
      else if (pair->code == 20)
        {
          ee->value.pt2d.y = pair->value.d;
          LOG_TRACE ("%s.%s.%s = (%f, %f) [2RD %d]\n", obj->name, evalexpr,
                     "value.pt2d", ee->value.pt2d.x, pair->value.d,
                     pair->code);
        }
      else if (pair->code == 11)
        {
          ee->value.pt3d.x = pair->value.d;
        }
      else if (pair->code == 21)
        {
          ee->value.pt3d.y = pair->value.d;
        }
      else if (pair->code == 31)
        {
          ee->value.pt3d.z = pair->value.d;
          LOG_TRACE ("%s.%s.%s = (%f, %f, %f) [3RD %d]\n", obj->name, evalexpr,
                     "value.pt3d", ee->value.pt3d.x, ee->value.pt3d.y,
                     pair->value.d, pair->code);
        }
      else if (pair->code == 1)
        {
          free (ee->value.text1);
          ee->value.text1 = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.%s.%s = %s [T %d]\n", obj->name, evalexpr,
                     "value.text1", pair->value.s.ptr, pair->code);
        }
      else if (pair->code == 70 && ee->value_code)
        {
          ee->value.short70 = pair->value.i;
          LOG_TRACE ("%s.%s.%s = %d [BSd %d]\n", obj->name, evalexpr,
                     "value.short70", pair->value.i, pair->code);
        }
      else if (pair->code == 91)
        {
          ee->value.handle91 = dwg_add_handleref (dwg, 5, pair->value.u, obj);
          LOG_TRACE ("%s.%s.%s = " FORMAT_REF " [H %d]\n", obj->name, evalexpr,
                     "value.handle91", ARGS_REF (ee->value.handle91),
                     pair->code);
        }
      else
        {
          LOG_ERROR ("Invalid DXF code %d for %s", pair->code, "AcDbEvalExpr");
          return pair;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;
}

// starts with T 300
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockElement (Dwg_Object *restrict obj, char *o,
                      Bit_Chain *restrict dat, Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  EXPECT_T_DXF ("name", 300);
  FIELD_BL (be_major, 98);
  FIELD_BL (be_minor, 99);
  FIELD_BL (eed1071, 1071);
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  // all with the same offset
  Dwg_Object_BLOCKMOVEACTION *o = obj->tio.object->tio.BLOCKMOVEACTION;
  Dxf_Pair *pair;

  free (o->actions);
  o->actions = NULL;
  o->num_actions = 0;
  free (o->deps);
  o->deps = NULL;
  o->num_deps = 0;
  FIELD_BL (num_actions, 70);
  if (o->num_actions)
    {
      // FIELD_VECTOR (actions, BL, num_actions, 91);
      o->actions = (BITCODE_BL *)xcalloc (o->num_actions, sizeof (BITCODE_BL));
      if (!o->actions)
        {
          o->num_actions = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_actions; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->actions[i], 91);
          o->actions[i] = pair->value.u;
          LOG_TRACE ("%s.actions[%d] = %u [BL 91]\n", obj->name, i,
                     o->actions[i]);
          dxf_free_pair (pair);
        }
    }
  FIELD_BL (num_deps, 71);
  // HANDLE_VECTOR (deps, num_deps, 4, 330);
  if (o->num_deps)
    {
      o->deps = (BITCODE_H *)xcalloc (o->num_deps, sizeof (BITCODE_H));
      if (!o->deps)
        {
          o->num_deps = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_deps; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->deps[i], 330);
          o->deps[i] = dwg_add_handleref (dwg, 4, pair->value.h, obj);
          LOG_TRACE ("%s.deps[%d] = " FORMAT_REF " [H 330]\n", obj->name, i,
                     ARGS_REF (o->deps[i]));
          dxf_free_pair (pair);
        }
    }
  FIELD_3BD (display_location, 1010);
  return NULL;
}

// returns NULL on success
static Dxf_Pair *
add_BlockAction_ConnectionPts (Dwg_Object *restrict obj,
                               Bit_Chain *restrict dat, const int first,
                               const int repeat, const int bl_code,
                               const int t_code)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKFLIPACTION *o = obj->tio.object->tio.BLOCKFLIPACTION;
  Dxf_Pair *pair;
  Dwg_BLOCKACTION_connectionpts conn_pts[6];
  BITCODE_T old_names[6] = { 0 };
  const char *const field = "conn_pts";
  const Dwg_DYNAPI_field *f = dwg_dynapi_entity_field (obj->name, field);

  if (!f)
    return (Dxf_Pair *)-1;
  memset (&conn_pts, 0, sizeof (conn_pts));
  dwg_dynapi_field_get_value (o, f, &conn_pts);
  for (int i = first; i < (first + repeat); i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, "conn_pts[i].code", bl_code + i - first);
      conn_pts[i].code = pair->value.u;
      LOG_TRACE ("%s.conn_pts[%d].code = %u [BL %d]\n", obj->name, i,
                 pair->value.u, bl_code + i - first);
      dxf_free_pair (pair);
    }

  for (int i = first; i < (first + repeat); i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, "conn_pts[].name", t_code + i - first);
      old_names[i] = conn_pts[i].name;
      conn_pts[i].name = dxf_add_T (dwg, pair->value.s.ptr);
      LOG_TRACE ("%s.conn_pts[%d].name = %s [BL %d]\n", obj->name, i,
                 pair->value.s.ptr, t_code + i - first);
      dxf_free_pair (pair);
    }
  // memcpy'ing back the content
  for (int i = first; i < (first + repeat); i++)
    free (old_names[i]);
  dwg_dynapi_field_set_value (dwg, o, f, &conn_pts, 0);
  return NULL;
}

// returns NULL on success
static Dxf_Pair *
add_AcDbBlockActionWithBasePt (Dwg_Object *restrict obj,
                               Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKROTATEACTION *o = obj->tio.object->tio.BLOCKROTATEACTION;
  Dxf_Pair *pair;
  pair = add_BlockAction_ConnectionPts (obj, dat, 0, 2, 92, 301);
  if (pair)
    return pair;
  FIELD_3BD (offset, 1011);
  FIELD_B (dependent, 280);
  FIELD_3BD (base_pt, 1012);
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockFlipAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  pair = add_BlockAction_ConnectionPts (obj, dat, 0, 4, 92, 301);
  if (pair)
    return pair;
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockArrayAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKARRAYACTION *o = obj->tio.object->tio.BLOCKARRAYACTION;
  Dxf_Pair *pair;
  pair = add_BlockAction_ConnectionPts (obj, dat, 0, 4, 92, 301);
  if (pair)
    return pair;
  FIELD_BD (column_offset, 140);
  FIELD_BD (row_offset, 141);
  return NULL;
}

static void
free_BLOCKLOOKUPACTION_data (Dwg_Object_BLOCKLOOKUPACTION *restrict o)
{
  if (o->exprs)
    for (BITCODE_BL i = 0; i < o->numelems; i++)
      free (o->exprs[i]);
  free (o->exprs);
  o->exprs = NULL;
  if (o->lut)
    for (BITCODE_BL i = 0; i < o->numcols; i++)
      for (int j = 0; j < 3; j++)
        free (o->lut[i].conn_pts[j].name);
  free (o->lut);
  o->lut = NULL;
  o->numelems = 0;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockPolarStretchAction (Dwg_Object *restrict obj,
                                 Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKPOLARSTRETCHACTION *o
      = obj->tio.object->tio.BLOCKPOLARSTRETCHACTION;
  Dxf_Pair *pair;

  pair = add_BlockAction_ConnectionPts (obj, dat, 0, 6, 92, 301);
  if (pair)
    return pair;
  if (o->hdls)
    for (BITCODE_BL i = 0; i < o->num_hdls; i++)
      free (o->hdls[i].indexes);
  free (o->hdls);
  o->hdls = NULL;
  free (o->pts);
  o->pts = NULL;
  free (o->rotate_hdls);
  o->rotate_hdls = NULL;
  o->num_pts = o->num_hdls = o->num_rotate_hdls = 0;

  FIELD_BL (num_pts, 73);
  if (o->num_pts > 0xFFFF)
    {
      LOG_ERROR ("Invalid %s.num_pts %u", obj->name, (unsigned)o->num_pts);
      o->num_pts = 0;
      return dxf_read_pair (dat);
    }
  if (o->num_pts)
    {
      o->pts = (BITCODE_2RD *)xcalloc (o->num_pts, sizeof (BITCODE_2RD));
      if (!o->pts)
        {
          o->num_pts = 0;
          return NULL;
        }
    }
  for (BITCODE_BL i = 0; i < o->num_pts; i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, pts[i].x, 1011);
      o->pts[i].x = pair->value.d;
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, pts[i].y, 1021);
      o->pts[i].y = pair->value.d;
      dxf_free_pair (pair);
      LOG_TRACE ("%s.pts[%u] = (%f, %f) [2RD 1011]\n", obj->name, (unsigned)i,
                 o->pts[i].x, o->pts[i].y);
    }
  FIELD_BL (num_rotate_hdls, 72);
  if (o->num_rotate_hdls > 0xFFFF)
    {
      LOG_ERROR ("Invalid %s.num_rotate_hdls %u", obj->name,
                 (unsigned)o->num_rotate_hdls);
      o->num_rotate_hdls = 0;
      return dxf_read_pair (dat);
    }
  if (o->num_rotate_hdls)
    {
      o->rotate_hdls
          = (BITCODE_H *)xcalloc (o->num_rotate_hdls, sizeof (BITCODE_H));
      if (!o->rotate_hdls)
        {
          o->num_rotate_hdls = 0;
          return NULL;
        }
    }
  for (BITCODE_BL i = 0; i < o->num_rotate_hdls; i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, rotate_hdls[i], 331);
      o->rotate_hdls[i] = dwg_add_handleref (dwg, 4, pair->value.h, obj);
      dxf_free_pair (pair);
    }
  FIELD_BL (num_hdls, 74);
  if (o->num_hdls > 0xFFFF)
    {
      LOG_ERROR ("Invalid %s.num_hdls %u", obj->name, (unsigned)o->num_hdls);
      o->num_hdls = 0;
      return dxf_read_pair (dat);
    }
  if (o->num_hdls)
    {
      o->hdls = (Dwg_BLOCKPOLARSTRETCHACTION_handles *)xcalloc (
          o->num_hdls, sizeof (Dwg_BLOCKPOLARSTRETCHACTION_handles));
      if (!o->hdls)
        {
          o->num_hdls = 0;
          return NULL;
        }
    }
  for (BITCODE_BL i = 0; i < o->num_hdls; i++)
    {
      Dwg_BLOCKPOLARSTRETCHACTION_handles *h = &o->hdls[i];
      h->parent = o;
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, hdls[i].hdl, 332);
      h->hdl = dwg_add_handleref (dwg, 4, pair->value.h, obj);
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, hdls[i].num_indexes, 75);
      h->num_indexes = (BITCODE_BS)pair->value.i;
      dxf_free_pair (pair);
      if (h->num_indexes)
        {
          h->indexes
              = (BITCODE_BL *)xcalloc (h->num_indexes, sizeof (BITCODE_BL));
          if (!h->indexes)
            {
              h->num_indexes = 0;
              return NULL;
            }
        }
      for (unsigned j = 0; j < h->num_indexes; j++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, hdls[i].indexes[j], 76);
          h->indexes[j] = pair->value.u;
          dxf_free_pair (pair);
        }
      LOG_TRACE ("%s.hdls[%u] = " FORMAT_REF " with %u indexes\n", obj->name,
                 (unsigned)i, ARGS_REF (h->hdl), (unsigned)h->num_indexes);
    }
  FIELD_BL (bl78, 78);
  FIELD_BD (distance_multiplier, 141);
  FIELD_BD (angle_offset, 140);
  FIELD_BL (bl77, 77);
  return NULL;
}

// starts with 100. numrows * numcols exprs, one lut per column.
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockLookupAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKLOOKUPACTION *o = obj->tio.object->tio.BLOCKLOOKUPACTION;
  Dxf_Pair *pair;
  uint64_t numelems;

  free_BLOCKLOOKUPACTION_data (o);
  o->numrows = o->numcols = 0;
  FIELD_BL (numrows, 92);
  FIELD_BL (numcols, 93);
  numelems = (uint64_t)o->numrows * o->numcols;
  if (numelems > 0xFFFFF)
    {
      LOG_ERROR ("Invalid %s.numrows %u * numcols %u", obj->name,
                 (unsigned)o->numrows, (unsigned)o->numcols);
      o->numrows = o->numcols = 0;
      return dxf_read_pair (dat);
    }
  pair = dxf_read_pair (dat); // 301 ""
  EXPECT_DXF (obj->name, "301", 301);
  dxf_free_pair (pair);
  if (numelems)
    {
      o->exprs = (BITCODE_T *)xcalloc (numelems, sizeof (BITCODE_T));
      if (!o->exprs)
        {
          o->numrows = o->numcols = 0;
          return NULL;
        }
    }
  o->numelems = (BITCODE_BL)numelems;
  for (BITCODE_BL i = 0; i < o->numelems; i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, exprs[i], 302);
      o->exprs[i]
          = dxf_add_T (dwg, pair->value.s.ptr ? pair->value.s.ptr : "");
      LOG_TRACE ("%s.exprs[%u] = \"%s\" [T 302]\n", obj->name, (unsigned)i,
                 T_STR (o->exprs[i]));
      dxf_free_pair (pair);
    }
  if (o->numcols)
    {
      o->lut = (Dwg_BLOCKLOOKUPACTION_lut *)xcalloc (
          o->numcols, sizeof (Dwg_BLOCKLOOKUPACTION_lut));
      if (!o->lut)
        {
          free_BLOCKLOOKUPACTION_data (o);
          o->numrows = o->numcols = 0;
          return NULL;
        }
    }
  for (BITCODE_BL i = 0; i < o->numcols; i++)
    {
      Dwg_BLOCKLOOKUPACTION_lut *l = &o->lut[i];
      l->parent = o;
      pair = dxf_read_pair (dat); // 303 ""
      EXPECT_DXF (obj->name, lut[i] .303, 303);
      dxf_free_pair (pair);
      for (int j = 0; j < 3; j++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, lut[i].conn_pts[j].code, 94 + j);
          l->conn_pts[j].code = pair->value.u;
          dxf_free_pair (pair);
        }
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, lut[i].b282, 282);
      l->b282 = pair->value.i ? 1 : 0;
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, lut[i].conn_pts[2].name, 305);
      l->conn_pts[2].name
          = dxf_add_T (dwg, pair->value.s.ptr ? pair->value.s.ptr : "");
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, lut[i].b281, 281);
      l->b281 = pair->value.i ? 1 : 0;
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, lut[i].conn_pts[1].name, 304);
      l->conn_pts[1].name
          = dxf_add_T (dwg, pair->value.s.ptr ? pair->value.s.ptr : "");
      dxf_free_pair (pair);
      LOG_TRACE ("%s.lut[%u] = (%u, %u, %u, %d, \"%s\", %d, \"%s\")\n",
                 obj->name, (unsigned)i, l->conn_pts[0].code,
                 l->conn_pts[1].code, l->conn_pts[2].code, l->b282,
                 T_STR (l->conn_pts[2].name), l->b281,
                 T_STR (l->conn_pts[1].name));
    }
  FIELD_B (b280, 280);
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockRotationAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  pair = add_BlockAction_ConnectionPts (obj, dat, 2, 1, 96, 305);
  if (pair)
    return pair;
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockScaleAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;
  pair = add_BlockAction_ConnectionPts (obj, dat, 2, 3, 94, 303);
  if (pair)
    return pair;
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockMoveAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKMOVEACTION *o = obj->tio.object->tio.BLOCKMOVEACTION;
  Dxf_Pair *pair;

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].code, 92);
  o->conn_pts[0].code = pair->value.u;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].name, 301);
  free (o->conn_pts[0].name);
  o->conn_pts[0].name = NULL;
  o->conn_pts[0].name = dxf_add_T (dwg, pair->value.s.ptr);
  LOG_TRACE ("%s.conn_pts[0] = (%u, %s)\n", obj->name, o->conn_pts[0].code,
             T_STR (o->conn_pts[0].name));
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].code, 93);
  o->conn_pts[1].code = pair->value.u;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].name, 302);
  free (o->conn_pts[1].name);
  o->conn_pts[1].name = NULL;
  o->conn_pts[1].name = dxf_add_T (dwg, pair->value.s.ptr);
  LOG_TRACE ("%s.conn_pts[1] = (%u, %s)\n", obj->name, o->conn_pts[1].code,
             T_STR (o->conn_pts[1].name));
  dxf_free_pair (pair);

  // AcDbBlockAction_doubles
  FIELD_BD (distance_multiplier, 140);
  FIELD_BD (angle_offset, 141);
  FIELD_RC (action_xy_type, 280);
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockStretchAction (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKSTRETCHACTION *o = obj->tio.object->tio.BLOCKSTRETCHACTION;
  Dxf_Pair *pair;

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].code, 92);
  o->conn_pts[0].code = pair->value.u;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].name, 301);
  o->conn_pts[0].name = dxf_add_T (dwg, pair->value.s.ptr);
  LOG_TRACE ("%s.conn_pts[0] = (%u, %s)\n", obj->name, o->conn_pts[0].code,
             T_STR (o->conn_pts[0].name));
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].code, 93);
  o->conn_pts[1].code = pair->value.u;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, conn_pts[0].name, 302);
  o->conn_pts[1].name = dxf_add_T (dwg, pair->value.s.ptr);
  LOG_TRACE ("%s.conn_pts[1] = (%u, %s)\n", obj->name, o->conn_pts[1].code,
             T_STR (o->conn_pts[1].name));
  dxf_free_pair (pair);

  FIELD_BL (num_pts, 72);
  // FIELD_2RD_VECTOR (pts, num_pts, 10);
  if (o->num_pts)
    {
      o->pts = (BITCODE_2RD *)xcalloc (o->num_pts, sizeof (BITCODE_2RD));
      if (!o->pts)
        {
          o->num_pts = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_pts; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->pts[i], 1011);
          o->pts[i].x = pair->value.d;
          dxf_free_pair (pair);

          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->pts[i], 1021);
          o->pts[i].y = pair->value.d;
          dxf_free_pair (pair);
          LOG_TRACE ("%s.pts[%d] = (%f, %f) [2RD 1011]\n", obj->name, i,
                     o->pts[i].x, o->pts[i].y);
        }
    }
  FIELD_BL (num_hdls, 73);
  if (o->num_hdls)
    {
      o->hdls = (Dwg_BLOCKSTRETCHACTION_handles *)xcalloc (
          o->num_hdls, sizeof (Dwg_BLOCKSTRETCHACTION_handles));
      if (!o->hdls)
        {
          o->num_hdls = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_hdls; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->hdls[i], 331);
          o->hdls[i].hdl = dwg_add_handleref (dwg, 5, pair->value.h, obj);
          LOG_TRACE ("%s.hdls[%d] = " FORMAT_REF " [H 331]\n", obj->name, i,
                     ARGS_REF (o->hdls[i].hdl));
          dxf_free_pair (pair);

          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->hdls[i].num_indexes, 74);
          o->hdls[i].num_indexes = pair->value.i;
          LOG_TRACE ("%s.hdls[%d].num_indexes = %u [BS 74]\n", obj->name, i,
                     (unsigned)o->hdls[i].num_indexes);
          dxf_free_pair (pair);
          if (o->hdls[i].num_indexes)
            {
              o->hdls[i].indexes = (BITCODE_BL *)xcalloc (
                  o->hdls[i].num_indexes, sizeof (BITCODE_BL));
              if (!o->hdls[i].indexes)
                return NULL;
              for (unsigned j = 0; j < o->hdls[i].num_indexes; j++)
                {
                  pair = dxf_read_pair (dat);
                  EXPECT_DXF (obj->name, o->hdls[i].indexes[j], 94);
                  o->hdls[i].indexes[j] = pair->value.u;
                  LOG_TRACE ("%s.hdls[%d].indexes[%d] = %u [BL 94]\n",
                             obj->name, i, j, (unsigned)o->hdls[i].indexes[j]);
                  dxf_free_pair (pair);
                }
            }
        }
    }

  FIELD_BL (num_codes, 75);
  if (o->num_codes)
    {
      o->codes = (Dwg_BLOCKSTRETCHACTION_codes *)xcalloc (
          o->num_codes, sizeof (Dwg_BLOCKSTRETCHACTION_codes));
      if (!o->codes)
        {
          o->num_codes = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_codes; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->codes[i].bl95, 95);
          o->codes[i].bl95 = pair->value.i;
          LOG_TRACE ("%s.codes[%d].bl95 = %d [BL 95]\n", obj->name, i,
                     o->codes[i].bl95);
          dxf_free_pair (pair);

          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->codes[i].num_indexes, 76);
          o->codes[i].num_indexes = pair->value.i;
          LOG_TRACE ("%s.codes[%d].num_indexes = %d [BS 76]\n", obj->name, i,
                     o->codes[i].num_indexes);
          dxf_free_pair (pair);
          if (o->codes[i].num_indexes)
            {
              o->codes[i].indexes = (BITCODE_BL *)xcalloc (
                  o->codes[i].num_indexes, sizeof (BITCODE_BL));
              if (!o->codes[i].indexes)
                return NULL;
              for (unsigned j = 0; j < o->codes[i].num_indexes; j++)
                {
                  pair = dxf_read_pair (dat);
                  EXPECT_DXF (obj->name, o->codes[i].indexes[j], 94);
                  o->codes[i].indexes[j] = pair->value.i;
                  LOG_TRACE ("%s.codes[%d].indexes[%d] = %u [BL 94]\n",
                             obj->name, i, j, o->codes[i].indexes[j]);
                  dxf_free_pair (pair);
                }
            }
        }
    }

  // AcDbBlockAction_doubles
  FIELD_BD (distance_multiplier, 140);
  FIELD_BD (angle_offset, 141);
  FIELD_RC (action_xy_type, 280);
  return NULL;
}

// starts with BL 91
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockGrip (Dwg_Object *restrict obj, char *o, Bit_Chain *restrict dat,
                   Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  EXPECT_INT_DXF ("bg_bl91", 91, BL);
  FIELD_BL (bg_bl92, 92);
  FIELD_3BD (bg_location, 1010);
  FIELD_B (bg_insert_cycling, 280);
  FIELD_BLd (bg_insert_cycling_weight, 93);
  return NULL;
}

static void
free_BLOCKVISIBILITYPARAMETER_states (
    Dwg_Object_BLOCKVISIBILITYPARAMETER *restrict visibility)
{
  BITCODE_BL i;

  if (!visibility || !visibility->states)
    return;

  for (i = 0; i < visibility->num_states; i++)
    {
      free (visibility->states[i].name);
      visibility->states[i].name = NULL;
      free (visibility->states[i].blocks);
      visibility->states[i].blocks = NULL;
      visibility->states[i].num_blocks = 0;
      free (visibility->states[i].params);
      visibility->states[i].params = NULL;
      visibility->states[i].num_params = 0;
    }
  free (visibility->states);
  visibility->states = NULL;
  visibility->num_states = 0;
}

// starts with BL 93
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockVisibilityParameter (Dwg_Object *restrict obj,
                                  Dwg_Object_BLOCKVISIBILITYPARAMETER *o,
                                  Bit_Chain *restrict dat,
                                  Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  free (o->blocks);
  o->blocks = NULL;
  o->num_blocks = 0;
  free_BLOCKVISIBILITYPARAMETER_states (o);
  EXPECT_INT_DXF ("num_blocks", 93, BL);
  if (o->num_blocks)
    {
      o->blocks = (BITCODE_H *)xcalloc (o->num_blocks, sizeof (BITCODE_H));
      if (!o->blocks)
        {
          o->num_blocks = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_blocks; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->blocks[i], 331);
          o->blocks[i] = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
          LOG_TRACE ("%s.blocks[%d] = " FORMAT_REF " [H 331]\n", obj->name, i,
                     ARGS_REF (o->blocks[i]));
          dxf_free_pair (pair);
        }
    }

  FIELD_BL (num_states, 92);
  if (o->num_states)
    {
      o->states = (Dwg_BLOCKVISIBILITYPARAMETER_state *)xcalloc (
          o->num_states, sizeof (Dwg_BLOCKVISIBILITYPARAMETER_state));
      if (!o->states)
        {
          o->num_states = 0;
          return pair;
        }
      for (unsigned i = 0; i < o->num_states; i++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->states[i].name, 303);
          o->states[i].name = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.states[%d].name = %s [T 303]\n", obj->name, i,
                     T_STR (o->states[i].name));
          dxf_free_pair (pair);

          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->states[i].num_blocks, 94);
          o->states[i].num_blocks = pair->value.u;
          LOG_TRACE ("%s.states[%d].num_blocks = %u [BL 94]\n", obj->name, i,
                     o->states[i].num_blocks);
          dxf_free_pair (pair);

          if (o->states[i].num_blocks)
            {
              o->states[i].blocks = (BITCODE_H *)xcalloc (
                  o->states[i].num_blocks, sizeof (BITCODE_H));
              if (!o->states[i].blocks)
                {
                  o->states[i].num_blocks = 0;
                  return dxf_read_pair (dat); // pair is already freed
                }
              for (unsigned j = 0; j < o->states[i].num_blocks; j++)
                {
                  pair = dxf_read_pair (dat);
                  EXPECT_DXF (obj->name, o->states[i].blocks[j], 332);
                  o->states[i].blocks[j]
                      = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
                  LOG_TRACE (
                      "%s.states[%d].blocks[%d] = " FORMAT_REF " [H 332]\n",
                      obj->name, i, j, ARGS_REF (o->states[i].blocks[j]));
                  dxf_free_pair (pair);
                }
            }

          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, o->states[i].num_params, 95);
          o->states[i].num_params = pair->value.u;
          LOG_TRACE ("%s.states[%d].num_params = %u [BL 95]\n", obj->name, i,
                     o->states[i].num_params);
          dxf_free_pair (pair);

          if (o->states[i].num_params)
            {
              o->states[i].params = (BITCODE_H *)xcalloc (
                  o->states[i].num_params, sizeof (BITCODE_H));
              if (!o->states[i].params)
                {
                  o->states[i].num_params = 0;
                  return dxf_read_pair (dat); // pair is already freed
                }
              for (unsigned j = 0; j < o->states[i].num_params; j++)
                {
                  pair = dxf_read_pair (dat);
                  EXPECT_DXF (obj->name, o->states[i].params[j], 333);
                  o->states[i].params[j]
                      = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
                  LOG_TRACE (
                      "%s.states[%d].params[%d] = " FORMAT_REF " [H 333]\n",
                      obj->name, i, j, ARGS_REF (o->states[i].params[j]));
                  dxf_free_pair (pair);
                }
            }
        }
    }
  return NULL;
}

static void
free_BLOCKPARAMETER_propinfo (Dwg_BLOCKPARAMETER_PropInfo *restrict propinfo)
{
  BITCODE_BL i;

  if (!propinfo || !propinfo->connections)
    return;

  for (i = 0; i < propinfo->num_connections; i++)
    {
      free (propinfo->connections[i].name);
      propinfo->connections[i].name = NULL;
    }
  free (propinfo->connections);
  propinfo->connections = NULL;
  propinfo->num_connections = 0;
}

// starts empty
// returns NULL on success
static Dxf_Pair *
add_BlockParam_PropInfo (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                         Dwg_BLOCKPARAMETER_PropInfo *prop, const int i,
                         const int num_code, const int d_code,
                         const int t_code)
{
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  free_BLOCKPARAMETER_propinfo (prop);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, prop->num_connections, num_code);
  prop->num_connections = pair->value.u;
  LOG_TRACE ("%s.prop%d.num_connections = %u [BL %d]\n", obj->name, i,
             pair->value.u, num_code);
  dxf_free_pair (pair);
  if (prop->num_connections)
    {
      prop->connections = (Dwg_BLOCKPARAMETER_connection *)xcalloc (
          prop->num_connections, sizeof (Dwg_BLOCKPARAMETER_connection));
      if (!prop->connections)
        {
          prop->num_connections = 0;
          return dxf_read_pair (dat); // the pair above is already freed
        }
      for (unsigned j = 0; j < prop->num_connections; j++)
        {
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, prop->connections[j].code, d_code);
          prop->connections[j].code = pair->value.u;
          LOG_TRACE ("%s.prop[%d].connections[%u].code = %u [BL %d]\n",
                     obj->name, i, j, pair->value.u, d_code);
          dxf_free_pair (pair);

          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, prop->connections[j].name, t_code);
          prop->connections[j].name = dxf_add_T (dwg, pair->value.s.ptr);
          LOG_TRACE ("%s.prop[%d].connections[%u].name = %s [T %d]\n",
                     obj->name, i, j, pair->value.s.ptr, t_code);
          dxf_free_pair (pair);
        }
    }
  return NULL;
}

// starts empty (on 100 . subclass)
// returns NULL on success
static Dxf_Pair *
add_AcDbBlock1PtParameter (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKBASEPOINTPARAMETER *o
      = obj->tio.object->tio.BLOCKBASEPOINTPARAMETER;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_pt.x", 1010);
  o->def_pt.x = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_pt.y", 1020);
  o->def_pt.y = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_pt.z", 1030);
  o->def_pt.z = pair->value.d;
  LOG_TRACE ("%s.def_pt = (%f, %f, %f) [3BD 1010]\n", obj->name, o->def_pt.x,
             o->def_pt.y, pair->value.d);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "next_nodeid", 93);
  o->next_nodeid = pair->value.u;
  LOG_TRACE ("%s.next_nodeid = %u [BL 93]\n", obj->name, pair->value.u);
  dxf_free_pair (pair);

  pair = add_BlockParam_PropInfo (obj, dat, &o->prop1, 1, 170, 91, 301);
  if (pair)
    return pair;
  pair = add_BlockParam_PropInfo (obj, dat, &o->prop2, 2, 171, 92, 302);
  if (pair)
    return pair;

  return NULL;
}

// starts empty (on 100 . subclass)
// returns NULL on success
static Dxf_Pair *
add_AcDbBlock2PtParameter (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Object_BLOCKALIGNMENTPARAMETER *o
      = obj->tio.object->tio.BLOCKALIGNMENTPARAMETER;
  Dwg_Data *dwg = obj->parent;
  Dxf_Pair *pair;

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_basept.x", 1010);
  o->def_basept.x = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_basept.y", 1020);
  o->def_basept.y = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_basept.z", 1030);
  o->def_basept.z = pair->value.d;
  LOG_TRACE ("%s.def_basept = (%f, %f, %f) [3BD 1010]\n", obj->name,
             o->def_basept.x, o->def_basept.y, pair->value.d);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_endpt.x", 1011);
  o->def_endpt.x = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_endpt.y", 1021);
  o->def_endpt.y = pair->value.d;
  dxf_free_pair (pair);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "def_endpt.z", 1031);
  o->def_endpt.z = pair->value.d;
  LOG_TRACE ("%s.def_endpt = (%f, %f, %f) [3BD 1011]\n", obj->name,
             o->def_endpt.x, o->def_endpt.y, pair->value.d);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, "num_prop_states", 170);
  LOG_TRACE ("%s.num_prop_states = %d [BL 170]\n", obj->name, pair->value.u);
  dxf_free_pair (pair);
  free (o->prop_states);
  o->prop_states = NULL;
  o->prop_states = (BITCODE_BL *)xcalloc (4, sizeof (BITCODE_BL));
  if (!o->prop_states)
    return dxf_read_pair (dat);
  for (unsigned i = 0; i < 4; i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF (obj->name, prop_states[i], 91);
      o->prop_states[i] = pair->value.u;
      LOG_TRACE ("%s.prop_states[%d] = %u [BL 91]\n", obj->name, i,
                 pair->value.u);
      dxf_free_pair (pair);
    }

  pair = add_BlockParam_PropInfo (obj, dat, &o->prop1, 1, 171, 92, 301);
  if (pair)
    return pair;
  pair = add_BlockParam_PropInfo (obj, dat, &o->prop2, 2, 172, 93, 302);
  if (pair)
    return pair;
  pair = add_BlockParam_PropInfo (obj, dat, &o->prop3, 3, 173, 94, 303);
  if (pair)
    return pair;
  pair = add_BlockParam_PropInfo (obj, dat, &o->prop4, 4, 174, 95, 304);
  if (pair)
    return pair;

  FIELD_BS (parameter_base_location, 177);
  return NULL;
}

static void
free_BLOCKPARAMVALUESET_data (Dwg_BLOCKPARAMVALUESET *restrict valueset)
{
  if (!valueset)
    return;

  free (valueset->desc);
  valueset->desc = NULL;
  free (valueset->valuelist);
  valueset->valuelist = NULL;
  valueset->num_valuelist = 0;
}

typedef int t_codes[4];

// varying dxf codes per object
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockParamValueSet (Dwg_Object *restrict obj,
                            Dwg_BLOCKPARAMVALUESET *o, Bit_Chain *restrict dat,
                            Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  // i_code, d_code, s_code, t_code
  const t_codes codes[] = {
    { 96, 128, 175,
      307 }, // 0
             // AcDbBlock{Linear,Diametric,Radial,Angular}ConstraintParameter{,Entity}
    { 96, 141, 175, 307 }, // 1 BLOCKLINEARPARAMETER.value_set
    { 96, 141, 175, 307 }, // 2 BLOCKROTATIONPARAMETER.angle_value_set
    { 97, 146, 176, 309 }, // 3 BLOCKXYPARAMETER.y_value_set
    { 96, 142, 175, 410 }, // 4 BLOCKXYPARAMETER.x_value_set
    { 97, 145, 176, 410 }, // 5 BLOCKPOLARPARAMETER.angle_value_set
    { 96, 141, 175, 309 }, // 6 BLOCKPOLARPARAMETER.distance_value_set
  };
  const t_codes *code
      = &codes
            [0]; // AcDbBlock{Linear,Diametric,Radial,Angular}ConstraintParameter{,Entity}

  // T at first
  if (pair->code == 307)
    {
      if (strEQc (obj->name, "BLOCKLINEARPARAMETER"))
        code = &codes[1];
      else if (strEQc (obj->name, "BLOCKROTATIONPARAMETER"))
        code = &codes[2];
      // not the *ENTITY, which keep 128
      else if (strstr (obj->name, "CONSTRAINTPARAMETER")
               && !strstr (obj->name, "ENTITY"))
        code = &codes[1];
    }
  else if (pair->code == 309)
    {
      if (strEQc (obj->name, "BLOCKXYPARAMETER"))
        code = &codes[3];
      else if (strEQc (obj->name, "BLOCKPOLARPARAMETER"))
        code = &codes[6];
    }
  else if (pair->code == 410)
    {
      if (strEQc (obj->name, "BLOCKXYPARAMETER"))
        code = &codes[4];
      else if (strEQc (obj->name, "BLOCKPOLARPARAMETER"))
        code = &codes[5];
    }
  // subclass not object
  free_BLOCKPARAMVALUESET_data (o);
  EXPECT_DXF ("BlockParamValueSet", "desc", (*code)[3]); // t_code
  o->desc = dxf_add_T (dwg, pair->value.s.ptr);
  LOG_TRACE ("%s.value_set.desc = \"%s\"\n", obj->name, pair->value.s.ptr);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF ("BlockParamValueSet", "flags", (*code)[0]); // i_code
  o->flags = pair->value.i;
  LOG_TRACE ("%s.value_set.flags = %d\n", obj->name, pair->value.i);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF ("BlockParamValueSet", "minimum", (*code)[1]); // d_code
  o->minimum = pair->value.d;
  LOG_TRACE ("%s.value_set.minimum = %f\n", obj->name, pair->value.d);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF ("BlockParamValueSet", "maximum", (*code)[1] + 1);
  o->maximum = pair->value.d;
  LOG_TRACE ("%s.value_set.maximum = %f\n", obj->name, pair->value.d);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF ("BlockParamValueSet", "increment", (*code)[1] + 2);
  o->increment = pair->value.d;
  LOG_TRACE ("%s.value_set.increment = %f\n", obj->name, pair->value.d);
  dxf_free_pair (pair);

  pair = dxf_read_pair (dat);
  EXPECT_DXF ("BlockParamValueSet", "num_valuelist", (*code)[2]); // s_code
  o->num_valuelist = pair->value.i;
  LOG_TRACE ("%s.value_set.num_valuelist = %d\n", obj->name, pair->value.i);
  dxf_free_pair (pair);

  // FIELD_VECTOR (valuelist, num_valuelist, BD, code[1]+3);
  if (!o->num_valuelist)
    return NULL;
  o->valuelist = (double *)xcalloc (o->num_valuelist, sizeof (double));
  if (!o->valuelist)
    {
      o->num_valuelist = 0;
      return dxf_read_pair (dat);
    }

  for (unsigned i = 0; i < o->num_valuelist; i++)
    {
      pair = dxf_read_pair (dat);
      EXPECT_DXF ("BLOCKPARAMVALUESET", valuelist[i], (*code)[1] + 3);
      o->valuelist[i] = pair->value.d;
      LOG_TRACE ("%s.value_set.valuelist[%d] = %f [BD %d]\n", obj->name, i,
                 pair->value.d, pair->code);
      dxf_free_pair (pair);
    }
  return NULL;
}

// starts with 100
// returns NULL on success
static Dxf_Pair *
add_AcDbBlockRotationParameter (Dwg_Object *restrict obj,
                                Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCKROTATIONPARAMETER *o
      = obj->tio.object->tio.BLOCKROTATIONPARAMETER;
  Dwg_BLOCKPARAMVALUESET *value_set = &o->angle_value_set;
  Dxf_Pair *pair;

  FIELD_T (angle_name, 305);
  FIELD_T (angle_desc, 306);
  FIELD_3BD (def_base_angle_pt, 1011);
  FIELD_BD (angle, 140);
  pair = dxf_read_pair (dat);
  EXPECT_DXF (obj->name, angle_value_set, 307);
  pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
  if (pair)
    return pair;
  return NULL;
}

// starts with 71 . 0
// returns NULL on success
static Dxf_Pair *
add_AcDbSectionViewStyle (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_SECTIONVIEWSTYLE *o = obj->tio.object->tio.SECTIONVIEWSTYLE;
  BITCODE_BD *av;
  // starting with 71 . 0 (skipped)
  Dxf_Pair *pair;
  FIELD_BL (flags, 90);
  pair = dxf_read_pair (dat); // skip 71 . 1
  dxf_free_pair (pair);
  FIELD_HANDLE (identifier_style, 5, 340); // textstyle
  FIELD_CMC2004 (identifier_color, 62);
  FIELD_BD (identifier_height, 40); // 5.0
  FIELD_HANDLE (arrow_start_symbol, 5, 340);
  FIELD_HANDLE (arrow_end_symbol, 5, 340);
  FIELD_CMC2004 (arrow_symbol_color, 62);
  FIELD_BD (arrow_symbol_size, 40);
  FIELD_T (identifier_exclude_characters, 300); // I, O, Q, S, X, Z
  // 40 90 40 90 71
  FIELD_BD (arrow_symbol_extension_length, 40);
  FIELD_BLd (identifier_position, 90);
  FIELD_BD (identifier_offset, 40);
  FIELD_BLd (arrow_position, 90);
  pair = dxf_read_pair (dat); // skip 71 . 2
  dxf_free_pair (pair);
  FIELD_HANDLE (plane_ltype, 5, 340); // ltype
  FIELD_BLd (plane_linewt, 90);
  FIELD_CMC2004 (plane_line_color, 62);
  FIELD_HANDLE (bend_ltype, 5, 340); // ltype
  FIELD_BLd (bend_linewt, 90);
  FIELD_CMC2004 (bend_line_color, 62);
  FIELD_BD (bend_line_length, 40);
  FIELD_BD (end_line_overshoot, 40);
  FIELD_BD (end_line_length, 40);
  pair = dxf_read_pair (dat); // skip 71 . 3
  dxf_free_pair (pair);
  FIELD_HANDLE (viewlabel_text_style, 5, 340); // textstyle
  FIELD_CMC2004 (viewlabel_text_color, 62);
  FIELD_BD (viewlabel_text_height, 40);
  FIELD_BL (viewlabel_attachment, 90);
  FIELD_BD (viewlabel_offset, 40); // 5.0
  FIELD_BL (viewlabel_alignment, 90);
  FIELD_T (viewlabel_pattern, 300);
  pair = dxf_read_pair (dat); // skip 71 . 4
  dxf_free_pair (pair);
  FIELD_CMC2004 (hatch_color, 62);
  FIELD_CMC2004 (hatch_bg_color, 62);
  FIELD_T (hatch_pattern, 300);
  FIELD_BD (hatch_scale, 40);
  FIELD_BLd (hatch_transparency, 90);
  FIELD_B (unknown_b1, 290);
  FIELD_B (unknown_b2, 290);
  free (o->hatch_angles);
  o->hatch_angles = NULL;
  o->num_hatch_angles = 0;
  FIELD_BL (num_hatch_angles, 90);
  if (o->num_hatch_angles)
    {
      o->hatch_angles = (BITCODE_BD *)xcalloc (o->num_hatch_angles, 8);
      if (!o->hatch_angles)
        {
          o->num_hatch_angles = 0;
          return dxf_read_pair (dat);
        }
      for (unsigned i = 0; i < o->num_hatch_angles; i++)
        {
          // FIELD_BD (hatch_angles[i], 40);
          pair = dxf_read_pair (dat);
          EXPECT_DXF (obj->name, hatch_angles, 40);
          o->hatch_angles[i] = pair->value.d;
          LOG_TRACE ("%s.%s[%d] = %f [BD %d]\n", obj->name, "hatch_angles", i,
                     pair->value.d, pair->code);
          dxf_free_pair (pair);
        }
    }
  return NULL;
}

static Dxf_Pair *
add_AcDbDetailViewStyle (Dwg_Object *restrict obj, Bit_Chain *restrict dat)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_DETAILVIEWSTYLE *o = obj->tio.object->tio.DETAILVIEWSTYLE;
  // starting with 71 . 0
  Dxf_Pair *pair;
  FIELD_BL (flags, 90);
  pair = dxf_read_pair (dat); // skip 71 . 1
  dxf_free_pair (pair);
  FIELD_HANDLE (identifier_style, 5, 340); // textstyle
  FIELD_CMC2004 (identifier_color, 62);
  FIELD_BD (identifier_height, 40); // 5.0
  FIELD_HANDLE (arrow_symbol, 5, 340);
  FIELD_CMC2004 (arrow_symbol_color, 62);
  FIELD_BD (arrow_symbol_size, 40);
  FIELD_T (identifier_exclude_characters, 300);
  FIELD_BD (identifier_offset, 40);
  FIELD_RC (identifier_placement, 280);
  pair = dxf_read_pair (dat); // skip 71 . 2
  dxf_free_pair (pair);
  FIELD_HANDLE (boundary_ltype, 5, 340); // ltype
  FIELD_BLd (boundary_linewt, 90);
  FIELD_CMC2004 (boundary_line_color, 62);
  pair = dxf_read_pair (dat); // skip 71 . 3
  dxf_free_pair (pair);
  FIELD_HANDLE (viewlabel_text_style, 5, 340); // textstyle
  FIELD_CMC2004 (viewlabel_text_color, 62);
  FIELD_BD (viewlabel_text_height, 40);
  FIELD_BL (viewlabel_attachment, 90);
  FIELD_BD (viewlabel_offset, 40); // 5.0
  FIELD_BL (viewlabel_alignment, 90);
  FIELD_T (viewlabel_pattern, 300);
  pair = dxf_read_pair (dat); // skip 71 . 4
  dxf_free_pair (pair);
  FIELD_HANDLE (connection_ltype, 5, 340); // ltype
  FIELD_BLd (connection_linewt, 90);
  FIELD_CMC2004 (connection_line_color, 62);
  FIELD_HANDLE (borderline_ltype, 5, 340);
  FIELD_BLd (borderline_linewt, 90);
  FIELD_CMC2004 (borderline_color, 62);
  FIELD_RC (model_edge, 280); // type, origin, direction
  return NULL;
}

// The 58 properties of a VISUALSTYLE since r2013 are in the DXF in the order
// of the DWG. Each is a DXF 90 (BL), 40 (BD), 62 (CMC), 290 (B) or 1 (T),
// optionally followed by the 176 of its _int field.
static const struct vs_prop
{
  const char *name;
  char type; // i integer, d double, c color, t text
  short dxf;
} vs_props[] = {
  { "face_lighting_model", 'i', 90 },
  { "face_lighting_quality", 'i', 90 },
  { "face_color_mode", 'i', 90 },
  { "face_modifier", 'i', 90 },
  { "face_opacity", 'd', 40 },
  { "face_specular", 'd', 40 },
  { "face_mono_color", 'c', 62 },
  { "edge_model", 'i', 90 },
  { "edge_style", 'i', 90 },
  { "edge_intersection_color", 'c', 62 },
  { "edge_obscured_color", 'c', 62 },
  { "edge_obscured_ltype", 'i', 90 },
  { "edge_intersection_ltype", 'i', 90 },
  { "edge_crease_angle", 'd', 40 },
  { "edge_modifier", 'i', 90 },
  { "edge_color", 'c', 62 },
  { "edge_opacity", 'd', 40 },
  { "edge_width", 'i', 90 },
  { "edge_overhang", 'i', 90 },
  { "edge_jitter", 'i', 90 },
  { "edge_silhouette_color", 'c', 62 },
  { "edge_silhouette_width", 'i', 90 },
  { "edge_halo_gap", 'i', 90 },
  { "edge_isolines", 'i', 90 },
  { "edge_do_hide_precision", 'i', 290 },
  { "display_settings", 'i', 90 },
  { "display_brightness", 'd', 40 },
  { "display_shadow_type", 'i', 90 },
  { "b_prop1c", 'i', 290 },
  { "b_prop1d", 'i', 290 },
  { "b_prop1e", 'i', 290 },
  { "b_prop1f", 'i', 290 },
  { "b_prop20", 'i', 290 },
  { "b_prop21", 'i', 290 },
  { "b_prop22", 'i', 290 },
  { "b_prop23", 'i', 290 },
  { "b_prop24", 'i', 290 },
  { "bl_prop25", 'i', 90 },
  { "bd_prop26", 'd', 40 },
  { "bd_prop27", 'd', 40 },
  { "bl_prop28", 'i', 90 },
  { "c_prop29", 'c', 62 },
  { "bl_prop2a", 'i', 90 },
  { "bl_prop2b", 'i', 90 },
  { "c_prop2c", 'c', 62 },
  { "b_prop2d", 'i', 290 },
  { "bl_prop2e", 'i', 90 },
  { "bl_prop2f", 'i', 90 },
  { "bl_prop30", 'i', 90 },
  { "b_prop31", 'i', 290 },
  { "bl_prop32", 'i', 90 },
  { "c_prop33", 'c', 62 },
  { "bd_prop34", 'd', 40 },
  { "edge_wiggle", 'i', 90 },
  { "strokes", 't', 1 },
  { "b_prop37", 'i', 290 },
  { "bd_prop38", 'd', 40 },
  { "bd_prop39", 'd', 40 },
};

// The next pair, without the 999 comments between the properties.
static Dxf_Pair *
dxf_read_pair_nocomment (Bit_Chain *dat)
{
  return dxf_skip_comment (dat, dxf_read_pair (dat));
}

// Reads from the 70 num_props to the last property. Returns the pair after
// them, or the one which is not the next property.
static Dxf_Pair *
add_VISUALSTYLE_props (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                       Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_VISUALSTYLE *o = obj->tio.object->tio.VISUALSTYLE;
  unsigned i;

  o->num_props = pair->value.i;
  LOG_TRACE ("%s.num_props = %u [BS 70]\n", obj->name, (unsigned)o->num_props);
  if (o->num_props != 58)
    LOG_ERROR ("Invalid VISUALSTYLE.num_props %u != 58",
               (unsigned)o->num_props);
  dxf_free_pair (pair);
  pair = dxf_read_pair_nocomment (dat);
  for (i = 0; pair && i < sizeof (vs_props) / sizeof (vs_props[0]); i++)
    {
      const struct vs_prop *p = &vs_props[i];
      char intname[40];
      if (pair->code != p->dxf)
        {
          LOG_ERROR ("%s: Unexpected DXF code %d, expected %d for %s",
                     obj->name, pair->code, p->dxf, p->name);
          return pair;
        }
      switch (p->type)
        {
        case 'c':
          {
            BITCODE_CMC color;
            dwg_dynapi_entity_value (o, obj->name, p->name, &color, NULL);
            dxf_set_CMC_value (&color, (BITCODE_BL)pair->value.l);
            LOG_TRACE ("%s.%s.index = %d [CMC %d]\n", obj->name, p->name,
                       color.index, pair->code);
            dxf_free_pair (pair);
            pair = dxf_read_pair_nocomment (dat);
            // its rgb, name and alpha
            while (pair
                   && (pair->code == 420 || pair->code == 430
                       || pair->code == 440))
              {
                if (pair->code == 420)
                  dxf_set_CMC_rgb (&color, pair->value.u);
                else if (pair->code == 430)
                  dxf_set_CMC_name (dwg, &color, pair->value.s.ptr);
                else
                  dxf_set_CMC_alpha (&color, pair->value.u);
                LOG_TRACE ("%s.%s.rgb/name/alpha [CMC %d]\n", obj->name,
                           p->name, pair->code);
                dxf_free_pair (pair);
                pair = dxf_read_pair_nocomment (dat);
              }
            dwg_dynapi_entity_set_value (o, obj->name, p->name, &color, 1);
          }
          break;
        case 'd':
          dwg_dynapi_entity_set_value (o, obj->name, p->name, &pair->value, 1);
          LOG_TRACE ("%s.%s = %f [BD %d]\n", obj->name, p->name, pair->value.d,
                     pair->code);
          dxf_free_pair (pair);
          pair = dxf_read_pair_nocomment (dat);
          break;
        case 't':
          DXF_SET_T (dwg, pair->value.s.ptr, dwg_dynapi_entity_set_value, o,
                     obj->name, p->name);
          LOG_TRACE ("%s.%s = \"%s\" [T %d]\n", obj->name, p->name,
                     pair->value.s.ptr, pair->code);
          dxf_free_pair (pair);
          pair = dxf_read_pair_nocomment (dat);
          break;
        default:
          dwg_dynapi_entity_set_value (
              o, obj->name, p->name,
              dxf_val (pair, dxf_fsize (obj->name, p->name)), 1);
          LOG_TRACE ("%s.%s = %d [BL %d]\n", obj->name, p->name, pair->value.i,
                     pair->code);
          dxf_free_pair (pair);
          pair = dxf_read_pair_nocomment (dat);
        }
      if (pair && pair->code == 176)
        {
          snprintf (intname, sizeof (intname), "%s_int", p->name);
          dwg_dynapi_entity_set_value (
              o, obj->name, intname,
              dxf_val (pair, dxf_fsize (obj->name, intname)), 1);
          LOG_TRACE ("%s.%s = %d [BS 176]\n", obj->name, intname,
                     pair->value.i);
          dxf_free_pair (pair);
          pair = dxf_read_pair_nocomment (dat);
        }
    }
  return pair;
}

#endif // DISABLE_DXF

// needed for encode

#ifndef DISABLE_DXF

// see GH #138. add vertices / attribs
static void
dxf_postprocess_SEQEND (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Entity_SEQEND *o = obj->tio.entity->tio.SEQEND;
  Dwg_Object *owner = dwg_ref_object (dwg, obj->tio.entity->ownerhandle);
  Dwg_Entity_POLYLINE_2D *ow;
  BITCODE_BL i, j, num_owned = 0;
  BITCODE_H seqend;
  BITCODE_H *owned = NULL;
  const char *owhdls;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  LOG_TRACE ("dxf_postprocess_SEQEND:\n");
  // pre-R13 DXF has no handles. The owner's seqend ref needs one.
  if (!obj->handle.value)
    {
      BITCODE_RLL next_handle = dxf_next_handle (dwg);
      dwg_add_handle (&obj->handle, 0, next_handle, obj);
      LOG_TRACE ("SEQEND.handle = (0.%d." FORMAT_HV ")\n", obj->handle.size,
                 obj->handle.value);
    }
  // Validate that the 330 owner is a real SEQEND parent entity.
  // Both ezdxf and AutoCAD DXF may point the 330 at the owning
  // BLOCK_RECORD instead of the INSERT/POLYLINE parent entity.
  if (owner)
    {
      if (owner->fixedtype != DWG_TYPE_INSERT
          && owner->fixedtype != DWG_TYPE_ACIDBLOCKREFERENCE
          && owner->fixedtype != DWG_TYPE_MINSERT
          && owner->fixedtype != DWG_TYPE_POLYLINE_2D
          && owner->fixedtype != DWG_TYPE_POLYLINE_3D
          && owner->fixedtype != DWG_TYPE_POLYLINE_PFACE
          && owner->fixedtype != DWG_TYPE_POLYLINE_MESH)
        {
          LOG_TRACE ("SEQEND.owner " FORMAT_H
                     " (%s) is not a valid parent, falling back to search\n",
                     ARGS_H (owner->handle), owner->name);
          owner = NULL;
          obj->tio.entity->ownerhandle = NULL;
        }
    }
  // r12 and earlier: search for owner backwards
  if (!owner && !obj->tio.entity->ownerhandle)
    {
      // not before the first object
      for (i = obj->index; i-- > 1;)
        {
          Dwg_Object *_o = &dwg->object[i];
          if (is_insert_polyline (_o->fixedtype))
            {
              owner = _o;
              obj->tio.entity->ownerhandle
                  = dwg_add_handleref (dwg, 4, _o->handle.value, obj);
              LOG_TRACE ("SEQEND.owner = " FORMAT_H " (%s) [H* 0]\n",
                         ARGS_H (_o->handle), _o->name);
              break;
            }
        }
    }
  if (!owner)
    {
      if (obj->tio.entity->ownerhandle)
        LOG_WARN ("Missing owner (" FORMAT_HV ") from " FORMAT_REF " [H 330]",
                  obj->handle.value, ARGS_REF (obj->tio.entity->ownerhandle));
      else
        LOG_WARN ("Missing owner (" FORMAT_HV ")", obj->handle.value);
      return;
    }
  obj->tio.entity->ownerhandle->obj = NULL;
  obj->tio.entity->entmode = 0;
  owhdls = memBEGINc (owner->name, "POLYLINE_") ? "vertex" : "attribs";
  ow = owner->tio.entity->tio.POLYLINE_2D;
  // a second SEQEND for the same owner would list the first SEQEND as owned
  {
    BITCODE_H old = NULL;
    if (dwg_dynapi_entity_value (ow, owner->name, "seqend", &old, NULL) && old
        && old->absolute_ref && old->absolute_ref != obj->handle.value)
      {
        LOG_WARN ("Duplicate SEQEND (" FORMAT_HV ") for owner " FORMAT_H
                  ", ignored",
                  obj->handle.value, ARGS_H (owner->handle));
        return;
      }
  }

  seqend = dwg_add_handleref (dwg, 3, obj->handle.value, owner);
  dwg_dynapi_entity_set_value (ow, owner->name, "seqend", &seqend, 0);
  LOG_TRACE ("%s.seqend = " FORMAT_REF " [H 0]\n", owner->name,
             ARGS_REF (seqend));
  // num_owned is not properly stored in a DXF
  // collect children hdls. all objects from owner to here
  for (j = 0, i = owner->index + 1; i < obj->index; i++, j++)
    {
      Dwg_Object *_o = &dwg->object[i];
      num_owned = j + 1;
      // set each child's ownerhandle to the parent entity and entmode 0,
      // whatever their 330 pointed to (which may be the block record).
      if (_o->supertype == DWG_SUPERTYPE_ENTITY && _o->tio.entity)
        {
          _o->tio.entity->entmode = 0;
          // Do not modify the existing ref in place. Refs are shared by
          // code and value, e.g. with the BLOCK entity's owner.
          _o->tio.entity->ownerhandle = dwg_add_handleref (
              dwg,
              _o->tio.entity->ownerhandle
                  ? _o->tio.entity->ownerhandle->handleref.code
                  : 3,
              owner->handle.value, _o);
        }
      {
        // Also for pre-R13 sources, which may be written as R13+.
        // Match the encoder's expected handle relation-code for the owned
        // list, else it warns "Expected a CODE 4 handle, got a 3":
        // INSERT/MINSERT.attribs[] and POLYLINE_PFACE/MESH.vertex[] are
        // soft pointers (code 4); only POLYLINE_2D/3D.vertex[] and
        // BLOCK_HEADER.entities[] are code 3.
        BITCODE_RC hdlcode = (owner->fixedtype == DWG_TYPE_POLYLINE_2D
                              || owner->fixedtype == DWG_TYPE_POLYLINE_3D
                              || owner->fixedtype == DWG_TYPE_BLOCK_HEADER)
                                 ? 3
                                 : 4;
        owned = (BITCODE_H *)realloc (owned, num_owned * sizeof (BITCODE_H));
        owned[j] = dwg_add_handleref (dwg, hdlcode, _o->handle.value, owner);
        LOG_TRACE ("%s.%s[%d] = " FORMAT_REF " [H* 0]\n", owner->name, owhdls,
                   j, ARGS_REF (owned[j]));
      }
    }
  if (!num_owned)
    return;
  dwg_dynapi_entity_set_value (ow, owner->name, "num_owned", &num_owned, 0);
  LOG_TRACE ("%s.num_owned = " FORMAT_BL " [BL 0]\n", owner->name, num_owned);

  {
    // a second SEQEND for the same owner replaces the list
    BITCODE_H *old = NULL;
    if (dwg_dynapi_entity_value (ow, owner->name, owhdls, &old, NULL) && old
        && old != owned)
      free (old);
  }
  dwg_dynapi_entity_set_value (ow, owner->name, owhdls, &owned, 0);
  in_postprocess_SEQEND (obj, num_owned, owned);
}

static void
dxf_postprocess_LAYOUT (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_Object *_o = obj->tio.object;
  Dwg_Object_LAYOUT *_obj = obj->tio.object->tio.LAYOUT;

  // fix LAYOUT 330 confusion. block_header vs ownerhandle
  if (_o->ownerhandle && _o->num_reactors
      && _o->reactors[0]->absolute_ref != _o->ownerhandle->absolute_ref)
    {
      // must not be a BLOCK_HEADER, but a DICTIONARY
      _obj->block_header = _o->ownerhandle;
      LOG_TRACE ("LAYOUT.block_header = " FORMAT_REF " (fixup)\n",
                 ARGS_REF (_obj->block_header));
      _o->ownerhandle->absolute_ref = _o->ownerhandle->handleref.value
          = _o->reactors[0]->absolute_ref;
      LOG_TRACE ("LAYOUT.ownerhandle = " FORMAT_REF " (fixup)\n",
                 ARGS_REF (_o->ownerhandle));
    }
  if (dwg->header.version < R_2004)
    {
      char *name = bit_T_to_utf8 (_obj->plotsettings.plotview_name);
      _obj->plotsettings.plotview
          = dwg_find_tablehandle (dwg, name, "PLOTSETTINGS");
      bit_free_T_utf8 (name, _obj->plotsettings.plotview_name);
      /*
      if (!_obj->plotsettings.plotview)
        _obj->plotsettings.plotview = dwg_add_handleref (dwg, 0, 0, NULL);
      */
    }
  else
    {
      char *name
          = dwg_handle_name (dwg, "PLOTSETTINGS", _obj->plotsettings.plotview);
      free (_obj->plotsettings.plotview_name); // the one of the DXF
      _obj->plotsettings.plotview_name = bit_utf8_to_T (name);
      free (name);
    }
}

static void
dxf_postprocess_MLINESTYLE (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_Object *_o = obj->tio.object;
  Dwg_Object_MLINESTYLE *_obj = obj->tio.object->tio.MLINESTYLE;

  // fix wrong ownerhandle
  if (_o->ownerhandle && _o->num_reactors
      && _o->reactors[0]->absolute_ref != _o->ownerhandle->absolute_ref)
    {
      // must not be a BLOCK_HEADER, but a DICTIONARY
      _o->ownerhandle = _o->reactors[0];
      LOG_TRACE ("MLINESTYLE.ownerhandle = " FORMAT_REF " (fixup)\n",
                 ARGS_REF (_o->ownerhandle));
    }
}

static void
dxf_postprocess_PLOTSETTINGS (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_PLOTSETTINGS *_obj = obj->tio.object->tio.PLOTSETTINGS;

  if (dwg->header.version < R_2004)
    {
      char *name = bit_T_to_utf8 (_obj->plotview_name);
      _obj->plotview = dwg_find_tablehandle (dwg, name, "VIEW");
      bit_free_T_utf8 (name, _obj->plotview_name);
      /*
      if (!_obj->plotview)
        _obj->plotview = dwg_add_handleref (dwg, 0, 0, NULL);
      */
    }
  else
    {
      char *name = dwg_handle_name (dwg, "VIEW", _obj->plotview);
      free (_obj->plotview_name); // the one of the DXF
      _obj->plotview_name = bit_utf8_to_T (name);
      free (name);
    }
}

// separate model_space and paper_space into its own fields, out of entries[]
static int
move_out_BLOCK_CONTROL (Dwg_Object *restrict obj,
                        Dwg_Object_BLOCK_CONTROL *restrict _ctrl,
                        const char *f)
{
  // move out this entry
  for (BITCODE_BL j = 0; j < _ctrl->num_entries; j++)
    {
      if (_ctrl->entries && _ctrl->entries[j]
          && _ctrl->entries[j]->absolute_ref == obj->handle.value)
        {
          LOG_TRACE ("remove %s from entries[%d]: " FORMAT_H "\n", f, j,
                     ARGS_H (obj->handle));
          _ctrl->num_entries--;
          LOG_TRACE ("BLOCK_CONTROL.num_entries = " FORMAT_BL "\n",
                     _ctrl->num_entries);
          if (j < _ctrl->num_entries) // if last, skip move, realloc is enough
            /* 1 < 4 (was 5, i.e 0-4): move the 2, 3, 4 */
            memmove (&_ctrl->entries[j], &_ctrl->entries[j + 1],
                     (_ctrl->num_entries - j) * sizeof (BITCODE_H));
          if (!_ctrl->num_entries) // no realloc to 0
            {
              free (_ctrl->entries);
              _ctrl->entries = NULL;
            }
          else
            _ctrl->entries = (BITCODE_H *)realloc (
                _ctrl->entries, _ctrl->num_entries * sizeof (BITCODE_H));
          return 1;
        }
    }
  return 0;
}

static int
move_out_LTYPE_CONTROL (Dwg_Object *restrict obj,
                        Dwg_Object_LTYPE_CONTROL *restrict _ctrl,
                        const char *f)
{
  // move out this entry (byblock, bylayer, continuous)
  for (BITCODE_BL j = 0; j < _ctrl->num_entries; j++)
    {
      if (_ctrl->entries && _ctrl->entries[j]
          && _ctrl->entries[j]->absolute_ref == obj->handle.value)
        {
          LOG_TRACE ("remove %s from entries[%d]: " FORMAT_H "\n", f, j,
                     ARGS_H (obj->handle));
          _ctrl->num_entries--;
          LOG_TRACE ("LTYPE_CONTROL.num_entries = " FORMAT_BL "\n",
                     _ctrl->num_entries);
          if (j < _ctrl->num_entries)
            memmove (&_ctrl->entries[j], &_ctrl->entries[j + 1],
                     (_ctrl->num_entries - j) * sizeof (BITCODE_H));
          if (_ctrl->num_entries)
            _ctrl->entries = (BITCODE_H *)realloc (
                _ctrl->entries, _ctrl->num_entries * sizeof (BITCODE_H));
          else
            {
              free (_ctrl->entries);
              _ctrl->entries = NULL;
            }
          return 1;
        }
    }
  return 0;
}

static void
postprocess_TEXTlike (Dwg_Object *obj)
{
  BITCODE_RC dataflags;
  BITCODE_2RD ins_pt, alignment_pt;
  BITCODE_RD elevation, oblique_angle, rotation, width_factor;
  BITCODE_BS generation, horiz_alignment, vert_alignment;
  BITCODE_H style;
  Dwg_Entity_TEXT *_obj = obj->tio.entity->tio.TEXT;

  dwg_dynapi_entity_value (_obj, obj->name, "dataflags", &dataflags, NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "elevation", &elevation, NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "ins_pt", &ins_pt, NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "alignment_pt", &alignment_pt,
                           NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "oblique_angle", &oblique_angle,
                           NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "rotation", &rotation, NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "width_factor", &width_factor,
                           NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "generation", &generation, NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "horiz_alignment",
                           &horiz_alignment, NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "vert_alignment", &vert_alignment,
                           NULL);
  dwg_dynapi_entity_value (_obj, obj->name, "style", &style, NULL);

  if (elevation != 0.0)
    dataflags |= 1;
  if (alignment_pt.x != ins_pt.x || alignment_pt.y != ins_pt.y)
    dataflags |= 2;
  if (oblique_angle != 0.0)
    dataflags |= 4;
  if (rotation != 0.0)
    dataflags |= 8;
  if (width_factor != 1.0)
    dataflags |= 0x10;
  if (generation != 0)
    dataflags |= 0x20;
  if (horiz_alignment != 0)
    dataflags |= 0x40;
  if (vert_alignment != 0)
    dataflags |= 0x80;

  if (!style)
    {
      Dwg_Data *dwg = obj->parent;
      // set style to Standard (5.1.11)
      style = dwg_find_tablehandle_silent (dwg, "Standard", "STYLE");
      if (style)
        {
          if (style->handleref.code != 5)
            style = dwg_add_handleref (dwg, 5, style->absolute_ref, NULL);
          dwg_dynapi_entity_set_value (_obj, obj->name, "style", &style, 0);
          LOG_TRACE ("%s.style = " FORMAT_REF "\n", obj->name,
                     ARGS_REF (style));
        }
    }
  dwg_dynapi_entity_set_value (_obj, obj->name, "dataflags", &dataflags, 0);
  LOG_TRACE ("%s.dataflags => 0x%x\n", obj->name, dataflags);
}

int
is_textlike (Dwg_Object *restrict obj)
{
  // has dataflags and common text fields
  return obj->fixedtype == DWG_TYPE_TEXT || obj->fixedtype == DWG_TYPE_ATTDEF
         || obj->fixedtype == DWG_TYPE_ATTRIB;
}

#endif // DISABLE_DXF

#ifndef DISABLE_DXF

#  define GET_NUMFIELD(type)                                                  \
    {                                                                         \
      BITCODE_##type _size;                                                   \
      memcpy (&_size, &((char *)_obj)[f->offset], f->size);                   \
      LOG_TRACE ("%s = " FORMAT_##type "\n", f->name, _size);                 \
      return (long)_size;                                                     \
    }                                                                         \
    break;

static long
get_numfield_value (void *restrict _obj, const Dwg_DYNAPI_field *restrict f)
{
  long num = 0;
  if (f)
    {
      switch (f->size)
        {
        case 1:
          GET_NUMFIELD (B)
        case 2:
          GET_NUMFIELD (BS)
        case 4:
          GET_NUMFIELD (BL)
        case 8:
          GET_NUMFIELD (BLL)
        default:
          LOG_ERROR ("Unknown %s dynapi size %d", f->name, f->size);
        }
    }
  else if (strEQc (f->name, "transmatrix"))
    num = 16 * 8; // ignore
  else if (strEQc (f->name, "ref"))
    {
      if (f->size != 4) // fixed size
        LOG_WARN ("Need 4 ref array elements, have %ld", num);
      else
        LOG_TRACE ("Check ref[] 4 ok\n");
    }
  else
    LOG_ERROR ("Unknown num_%s field", f->name);
  return 0;
}
#  undef GET_NUMFIELD

// The group codes which add_MATERIAL consumes.
static bool
is_material_code (const int code)
{
  switch (code)
    {
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 140:
    case 141:
    case 142:
    case 143:
    case 144:
    case 145:
    case 146:
    case 147:
    case 148:
    case 149:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 270:
    case 271:
    case 272:
    case 273:
    case 274:
    case 275:
    case 276:
    case 282:
    case 468:
      return true;
    default:
      return false;
    }
}

/* ODA's DXF omits the MATERIAL fields with their default value. The defaults
   are those of ODA's DWG */
static void
dxf_material_defaults (Dwg_Object_MATERIAL *restrict o)
{
  Dwg_MATERIAL_mapper *maps[6]
      = { &o->diffusemap, &o->specularmap, &o->reflectionmap,
          &o->opacitymap, &o->bumpmap,     &o->refractionmap };
  o->ambient_color.factor = 1.0;
  o->diffuse_color.factor = 1.0;
  o->specular_color.factor = 1.0;
  o->opacity_percent = 1.0;
  o->specular_gloss_factor = 0.5;
  o->refraction_index = 1.0;
  o->channel_flags = 127;
  for (int i = 0; i < 6; i++)
    {
      maps[i]->blendfactor = 1.0;
      maps[i]->projection = 2;
      maps[i]->tiling = 1;
      maps[i]->autotransform = 1;
    }
}

/* MATERIAL has nested color and mapper subclasses whose DXF group codes are
   position-dependent and partly collide with the trailing scalars (e.g. 270
   is bumpmap.projection here, but luminance_mode in the tail). The generic
   new_object field-by-code path cannot resolve them, so read them explicitly,
   in the fixed order dwg2.spec emits. Entry: pair is the first color code
   (70). Returns the first pair it does not consume (a handle code or 0), for
   new_object to reprocess. The procedural-texture variants (source==2, the
   277/300/301/... codes) are not written by out_dxf and stay unhandled. */
static Dxf_Pair *
add_MATERIAL (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
              Dxf_Pair *restrict pair)
{
  Dwg_Object_MATERIAL *o = obj->tio.object->tio.MATERIAL;
  // one transmatrix fill index per map, in DXF order
  int ti_dif = 0, ti_spe = 0, ti_ref = 0, ti_opa = 0, ti_bmp = 0, ti_rfr = 0;

#  define MAT_TM(mapfield, idxvar)                                            \
    {                                                                         \
      if (!o->mapfield.transmatrix)                                           \
        o->mapfield.transmatrix                                               \
            = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));                \
      if (o->mapfield.transmatrix && idxvar < 16)                            \
        {                                                                     \
          o->mapfield.transmatrix[idxvar] = pair->value.d;                    \
          LOG_TRACE ("MATERIAL." #mapfield ".transmatrix[%d] = %f [BD %d]\n", \
                     idxvar, pair->value.d, pair->code);                      \
          idxvar++;                                                           \
        }                                                                     \
    }
#  define MAT_RC(field, dxf)                                                  \
    case dxf:                                                                 \
      o->field = (BITCODE_RC)pair->value.i;                                   \
      LOG_TRACE ("MATERIAL." #field " = %d [RC %d]\n", (int)o->field,         \
                 pair->code);                                                 \
      break;
#  define MAT_BD(field, dxf)                                                  \
    case dxf:                                                                 \
      o->field = pair->value.d;                                               \
      LOG_TRACE ("MATERIAL." #field " = %f [BD %d]\n", o->field, pair->code); \
      break;
#  define MAT_BL(field, dxf)                                                  \
    case dxf:                                                                 \
      o->field = (BITCODE_BL)pair->value.u;                                   \
      LOG_TRACE ("MATERIAL." #field " = %u [BL %d]\n", (unsigned)o->field,    \
                 pair->code);                                                 \
      break;
  // a map filename (source==1), kept as is like all other imported strings
#  define MAT_T(field, dxf)                                                   \
    case dxf:                                                                 \
      free (o->field);                                                        \
      o->field = NULL;                                                        \
      o->field = dxf_add_T (obj->parent, pair->value.s.ptr);                  \
      LOG_TRACE ("MATERIAL." #field " = %s [T %d]\n",                         \
                 pair->value.s.ptr ? pair->value.s.ptr : "", pair->code);     \
      break;

  while (pair != NULL && pair->code != 0)
    {
      switch (pair->code)
        {
          // colors: flag, factor, [rgb only if flag==1]
          MAT_RC (ambient_color.flag, 70)
          MAT_BD (ambient_color.factor, 40)
          MAT_BL (ambient_color.rgb, 90)
          MAT_RC (diffuse_color.flag, 71)
          MAT_BD (diffuse_color.factor, 41)
          MAT_BL (diffuse_color.rgb, 91)
          MAT_RC (specular_color.flag, 76)
          MAT_BD (specular_color.factor, 45)
          MAT_BL (specular_color.rgb, 92)
          // top-level scalars
          MAT_BD (specular_gloss_factor, 44)
          MAT_BD (opacity_percent, 140)
          MAT_BD (refraction_index, 145)
          // diffusemap: blend 42, proj 73, tiling 74, autotransform 75,
          // transmatrix 43, source 72
          MAT_BD (diffusemap.blendfactor, 42)
          MAT_RC (diffusemap.projection, 73)
          MAT_RC (diffusemap.tiling, 74)
          MAT_RC (diffusemap.autotransform, 75)
          MAT_RC (diffusemap.source, 72)
          MAT_T (diffusemap.filename, 3)
        case 43:
          MAT_TM (diffusemap, ti_dif);
          break;
          // specularmap
          MAT_BD (specularmap.blendfactor, 46)
          MAT_RC (specularmap.projection, 78)
          MAT_RC (specularmap.tiling, 79)
          MAT_RC (specularmap.autotransform, 170)
          MAT_RC (specularmap.source, 77)
          MAT_T (specularmap.filename, 4)
        case 47:
          MAT_TM (specularmap, ti_spe);
          break;
          // reflectionmap
          MAT_BD (reflectionmap.blendfactor, 48)
          MAT_RC (reflectionmap.projection, 172)
          MAT_RC (reflectionmap.tiling, 173)
          MAT_RC (reflectionmap.autotransform, 174)
          MAT_RC (reflectionmap.source, 171)
          MAT_T (reflectionmap.filename, 6)
        case 49:
          MAT_TM (reflectionmap, ti_ref);
          break;
          // opacitymap
          MAT_BD (opacitymap.blendfactor, 141)
          MAT_RC (opacitymap.projection, 176)
          MAT_RC (opacitymap.tiling, 177)
          MAT_RC (opacitymap.autotransform, 178)
          MAT_RC (opacitymap.source, 175)
          MAT_T (opacitymap.filename, 7)
        case 142:
          MAT_TM (opacitymap, ti_opa);
          break;
          // bumpmap
          MAT_BD (bumpmap.blendfactor, 143)
          MAT_RC (bumpmap.projection, 270)
          MAT_RC (bumpmap.tiling, 271)
          MAT_RC (bumpmap.autotransform, 272)
          MAT_RC (bumpmap.source, 179)
          MAT_T (bumpmap.filename, 8)
        case 144:
          MAT_TM (bumpmap, ti_bmp);
          break;
          // refractionmap
          MAT_BD (refractionmap.blendfactor, 146)
          MAT_RC (refractionmap.projection, 274)
          MAT_RC (refractionmap.tiling, 275)
          MAT_RC (refractionmap.autotransform, 276)
          MAT_RC (refractionmap.source, 273)
          MAT_T (refractionmap.filename, 9)
        case 147:
          MAT_TM (refractionmap, ti_rfr);
          break;
          // r2007+ scalar tail
          MAT_BD (translucence, 148)
          MAT_BD (self_illumination, 149)
          MAT_BD (reflectivity, 468)
          MAT_BL (illumination_model, 93)
          MAT_BL (channel_flags, 94)
          MAT_BL (mode, 282)
        default:
          return pair; // hand back to new_object (handles, 0, procedural ...)
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  return pair;

#  undef MAT_TM
#  undef MAT_T
#  undef MAT_RC
#  undef MAT_BD
#  undef MAT_BL
}

/* The type and geometry records reuse the outer object's group codes.
   Consume them here, including the markers that delimit each record. */
static bool
add_SECTION_SETTINGS (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                      Dxf_Pair **restrict pp)
{
  Dwg_Object_SECTION_SETTINGS *o = obj->tio.object->tio.SECTION_SETTINGS;
  Dxf_Pair *pair = *pp;
  size_t pos = 0;
  BITCODE_BL i, j;

#  define SECTION_NEXT()                                                       \
  do                                                                         \
    {                                                                        \
      dxf_free_pair (pair);                                                   \
      pos = bit_position (dat);                                              \
      pair = dxf_skip_comment (dat, dxf_read_pair (dat));                     \
      if (!pair || !pair->code)                                              \
        goto invalid;                                                        \
    }                                                                        \
  while (0)
#  define SECTION_EXPECT(code_)                                                \
  if (pair->code != (code_))                                                  \
    goto invalid
#  define SECTION_MARKER(code_, text)                                          \
  (pair->code == (code_) && pair->value.s.ptr                                 \
   && strEQc (pair->value.s.ptr, text))
#  define SECTION_TEXT(field)                                                  \
  do                                                                         \
    {                                                                        \
      free (field);                                                          \
      (field) = dxf_add_T (obj->parent, pair->value.s.ptr);                   \
    }                                                                        \
  while (0)

  if (o->types || pair->value.l < 0 || pair->value.l > 4)
    goto invalid;
  o->num_types = (BITCODE_BL)pair->value.l;
  if (o->num_types)
    {
      o->types = xcalloc (o->num_types, sizeof (*o->types));
      if (!o->types)
        goto invalid;
    }
  for (i = 0; i < o->num_types; i++)
    {
      Dwg_SECTION_typesettings *t = &o->types[i];
      t->parent = o;
      SECTION_NEXT ();
      if (!SECTION_MARKER (1, "SectionTypeSettings"))
        goto invalid;
      SECTION_NEXT ();
      SECTION_EXPECT (90);
      t->type = (BITCODE_BL)pair->value.l;
      SECTION_NEXT ();
      SECTION_EXPECT (91);
      t->generation = (BITCODE_BL)pair->value.l;
      SECTION_NEXT ();
      SECTION_EXPECT (92);
      if (pair->value.l < 0 || (size_t)pair->value.l > dat->size - dat->byte)
        goto invalid;
      t->num_sources = (BITCODE_BL)pair->value.l;
      if (t->num_sources)
        {
          t->sources = xcalloc (t->num_sources, sizeof (*t->sources));
          if (!t->sources)
            goto invalid;
        }
      for (j = 0; j < t->num_sources; j++)
        {
          SECTION_NEXT ();
          SECTION_EXPECT (330);
          t->sources[j]
              = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
        }
      SECTION_NEXT ();
      SECTION_EXPECT (331);
      t->destblock = dwg_add_handleref (obj->parent, 4, pair->value.h, obj);
      SECTION_NEXT ();
      SECTION_EXPECT (1);
      SECTION_TEXT (t->destfile);
      SECTION_NEXT ();
      SECTION_EXPECT (93);
      if (pair->value.l < 0 || (size_t)pair->value.l > dat->size - dat->byte)
        goto invalid;
      t->num_geom = (BITCODE_BL)pair->value.l;
      if (t->num_geom)
        {
          t->geom = xcalloc (t->num_geom, sizeof (*t->geom));
          if (!t->geom)
            goto invalid;
        }
      for (j = 0; j < t->num_geom; j++)
        {
          Dwg_SECTION_geometrysettings *g = &t->geom[j];
          g->parent = t;
          SECTION_NEXT ();
          if (!SECTION_MARKER (2, "SectionGeometrySettings"))
            goto invalid;
          for (;;)
            {
              SECTION_NEXT ();
              if (SECTION_MARKER (3, "SectionGeometrySettingsEnd"))
                break;
              switch (pair->code)
                {
                case 90:
                  g->section_type = (BITCODE_BL)pair->value.l;
                  break;
                case 91:
                  g->geometry = (BITCODE_BL)pair->value.l;
                  break;
                case 92:
                  g->flags = (BITCODE_BL)pair->value.l;
                  break;
                case 62:
                  dxf_set_CMC_index (&g->color, pair->value.i);
                  if (pair->value.i == 256)
                    {
                      g->color.method = 0xc0;
                      g->color.rgb = 0xc0000000;
                    }
                  break;
                case 420:
                  g->color.index = 256;
                  g->color.method = 0xc2;
                  g->color.rgb = 0xc2000000 | (pair->value.l & 0xffffff);
                  break;
                case 430:
                  {
                    char *sep = pair->value.s.ptr
                                    ? strchr (pair->value.s.ptr, '$')
                                    : NULL;
                    free (g->color.book_name);
                    g->color.book_name = NULL;
                    if (sep)
                      {
                        *sep = '\0';
                        g->color.book_name
                            = dxf_add_T (obj->parent, pair->value.s.ptr);
                        free (g->color.name);
                        g->color.name = dxf_add_T (obj->parent, sep + 1);
                      }
                    else
                      SECTION_TEXT (g->color.name);
                    g->color.flag = g->color.book_name ? 3 : 1;
                    break;
                  }
                case 8:
                  SECTION_TEXT (g->layer);
                  break;
                case 6:
                  SECTION_TEXT (g->ltype);
                  break;
                case 40:
                  g->ltype_scale = pair->value.d;
                  break;
                case 1:
                  SECTION_TEXT (g->plotstyle);
                  break;
                case 370:
                  g->linewt = (BITCODE_BSd)pair->value.i;
                  break;
                case 70:
                  g->face_transparency = pair->value.i;
                  break;
                case 71:
                  g->edge_transparency = pair->value.i;
                  break;
                case 72:
                  g->hatch_type = pair->value.i;
                  break;
                case 2:
                  SECTION_TEXT (g->hatch_pattern);
                  break;
                case 41:
                  g->hatch_angle = pair->value.d;
                  break;
                case 42:
                  g->hatch_scale = pair->value.d;
                  break;
                case 43:
                  g->hatch_spacing = pair->value.d;
                  break;
                default:
                  goto invalid;
                }
            }
        }
      SECTION_NEXT ();
      if (!SECTION_MARKER (3, "SectionTypeSettingsEnd"))
        goto invalid;
    }
  *pp = pair;
  return true;

invalid:
  // Leave the next object marker for the caller's recovery loop.
  if (pair && !pair->code)
    bit_set_position (dat, pos);
  dxf_free_pair (pair);
  *pp = NULL;
  LOG_ERROR ("Invalid SECTION_SETTINGS type or geometry data");
  return false;

#  undef SECTION_TEXT
#  undef SECTION_MARKER
#  undef SECTION_EXPECT
#  undef SECTION_NEXT
}

/* The common AcDbDimensionObjectContextData body of the
   *DIM*OBJECTCONTEXTDATA classes. The generic field search cannot see the
   embedded Dwg_OCD_Dimension struct, so set its groups here: 2 (the *D
   block, by name), 10/20, 140, 280 and the flags 291-298/70/71. Returns 1
   if the pair was consumed.
 */
static int
dxf_set_ocd_dimension (Dwg_Object *restrict obj, Dxf_Pair *restrict pair)
{
  Dwg_Data *dwg = obj->parent;
  // all *DIM*OBJECTCONTEXTDATA embed Dwg_OCD_Dimension at the same offset
  Dwg_OCD_Dimension *dim
      = &obj->tio.object->tio.ALDIMOBJECTCONTEXTDATA->dimension;

  switch (pair->code)
    {
    case 2: // the *D block, by name (or a hex handle)
      {
        BITCODE_H hdl
            = dxf_find_tablehandle_silent (dwg, pair->value.s.ptr, "BLOCK");
        if (hdl)
          {
            dim->block = dwg_add_handleref (dwg, 5, hdl->absolute_ref, NULL);
            LOG_TRACE ("%s.dimension.block = %s " FORMAT_REF " [H 2]\n",
                       obj->name, pair->value.s.ptr, ARGS_REF (dim->block));
          }
        else if (pair->value.s.ptr && *pair->value.s.ptr)
          {
            BITCODE_RLL hval = strtoull (pair->value.s.ptr, NULL, 16);
            if (hval)
              {
                dim->block = dwg_add_handleref (dwg, 5, hval, NULL);
                LOG_TRACE ("%s.dimension.block = " FORMAT_HV " " FORMAT_REF
                           " [H 2]\n",
                           obj->name, hval, ARGS_REF (dim->block));
              }
            else
              LOG_WARN ("%s.dimension.block: unknown *D block %s [2]",
                        obj->name, pair->value.s.ptr);
          }
        break;
      }
    case 10:
      dim->def_pt.x = pair->value.d;
      break;
    case 20:
      dim->def_pt.y = pair->value.d;
      break;
    case 140:
      dim->text_rotation = pair->value.d;
      break;
    case 280:
      dim->override_code = (BITCODE_RC)pair->value.l;
      break;
    case 291:
      dim->dimosxd = pair->value.i;
      break;
    case 292:
      dim->dimtix = pair->value.i;
      break;
    case 293:
      dim->b293 = pair->value.i;
      break;
    case 294:
      dim->is_def_textloc = pair->value.i;
      break;
    case 295:
      dim->has_arrow2 = pair->value.i;
      break;
    case 296:
      dim->flip_arrow2 = pair->value.i;
      break;
    case 297:
      dim->flip_arrow1 = pair->value.i;
      break;
    case 298:
      dim->dimtofl = pair->value.i;
      break;
    case 70: // dimatfit, after the body subclass
      dim->dimatfit = pair->value.i;
      break;
    case 71: // dimtmove
      dim->dimtmove = pair->value.i;
      break;
    default:
      return 0;
    }
  return 1;
}

/* The 70 after the context body's subclass (MTEXT attachment, TEXT
   horizontal mode, LEADER num_points) belongs to the body, not to the
   common AcDbObjectContextData class version. Returns 1 if consumed.
 */
static int
dxf_set_context_70 (Dwg_Object *restrict obj, Dxf_Pair *restrict pair)
{
  switch (obj->fixedtype)
    {
    case DWG_TYPE_MTEXTOBJECTCONTEXTDATA:
      obj->tio.object->tio.MTEXTOBJECTCONTEXTDATA->attachment = pair->value.l;
      break;
    case DWG_TYPE_TEXTOBJECTCONTEXTDATA:
      obj->tio.object->tio.TEXTOBJECTCONTEXTDATA->horizontal_mode
          = pair->value.i;
      break;
    case DWG_TYPE_MTEXTATTRIBUTEOBJECTCONTEXTDATA:
      obj->tio.object->tio.MTEXTATTRIBUTEOBJECTCONTEXTDATA->horizontal_mode
          = pair->value.i;
      break;
    default:
      return 0;
    }
  return 1;
}

/* The groups of the context data of the embedded MTEXT of a
   MTEXTATTRIBUTEOBJECTCONTEXTDATA, after its 101 Embedded Object (GH #1685).
   Returns 1 if consumed.
 */
static int
dxf_set_mtextattr_context (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                           Dxf_Pair *restrict pair,
                           const char *restrict subclass,
                           BITCODE_BL *restrict column_idx)
{
  Dwg_Object_MTEXTATTRIBUTEOBJECTCONTEXTDATA *_o
      = obj->tio.object->tio.MTEXTATTRIBUTEOBJECTCONTEXTDATA;
  Dwg_Object_MTEXTOBJECTCONTEXTDATA *c = &_o->context;
  switch (pair->code)
    {
    case 70:
      if (strEQc (subclass, "AcDbObjectContextData"))
        c->class_version = pair->value.i;
      else
        c->attachment = pair->value.l;
      break;
    case 290:
      c->is_default = pair->value.i;
      break;
    case 340:
      c->scale = dwg_add_handleref (obj->parent, 5, pair->value.h, obj);
      break;
    case 10:
      c->x_axis_dir.x = pair->value.d;
      break;
    case 20:
      c->x_axis_dir.y = pair->value.d;
      break;
    case 30:
      c->x_axis_dir.z = pair->value.d;
      break;
    case 11:
      c->ins_pt.x = pair->value.d;
      break;
    case 21:
      c->ins_pt.y = pair->value.d;
      break;
    case 31:
      c->ins_pt.z = pair->value.d;
      break;
    case 40:
      c->rect_width = pair->value.d;
      break;
    case 41:
      c->rect_height = pair->value.d;
      break;
    case 42:
      c->extents_width = pair->value.d;
      break;
    case 43:
      c->extents_height = pair->value.d;
      break;
    case 71:
      c->column_type = pair->value.l;
      break;
    case 72:
      if (c->column_heights || c->num_column_heights)
        {
          // the heights are allocated at the first 46 by this count, so a
          // later 72 would let the 46 values write past them
          LOG_ERROR ("%s.context.num_column_heights already set to %u",
                     obj->name, (unsigned)c->num_column_heights);
          break;
        }
      if (pair->value.l < 0 || !dxf_count_ok (dat, pair->value.l))
        {
          LOG_ERROR ("Invalid %s.context.num_column_heights %ld", obj->name,
                     pair->value.l);
          break;
        }
      c->num_column_heights = pair->value.l;
      break;
    case 44:
      c->column_width = pair->value.d;
      break;
    case 45:
      c->gutter = pair->value.d;
      break;
    case 73:
      c->auto_height = pair->value.i;
      break;
    case 74:
      c->flow_reversed = pair->value.i;
      break;
    case 46:
      // the 72 count precedes the 46 column heights
      if (c->num_column_heights > 0 && !c->column_heights)
        {
          c->column_heights = (BITCODE_BD *)xcalloc (c->num_column_heights,
                                                     sizeof (BITCODE_BD));
          if (!c->column_heights)
            // reset the count the heights cannot be allocated for
            c->num_column_heights = 0;
        }
      if (c->column_heights && *column_idx < c->num_column_heights)
        c->column_heights[(*column_idx)++] = pair->value.d;
      break;
    default:
      return 0;
    }
  LOG_TRACE ("%s.context %d [Embedded Object]\n", obj->name, pair->code);
  return 1;
}

/* LEADER context body: 70 num_points, num_points x (10,20,30) points,
   11/21/31 x_direction, 290 hookline_dir, 12/22/32 inspt_offset, 13/23/33
   endptproj. No subclass marker of its own in DXF, all under
   AcDbAnnotScaleObjectContextData.
 */
static int
dxf_set_leader_context (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                        Dxf_Pair *restrict pair, BITCODE_BL *pt_idx)
{
  Dwg_Object_LEADEROBJECTCONTEXTDATA *o
      = obj->tio.object->tio.LEADEROBJECTCONTEXTDATA;
  switch (pair->code)
    {
    case 70:
      if (o->points || o->num_points)
        {
          // the count follows its array; the points are allocated at
          // it, so ignore a later 70
          LOG_ERROR ("%s.num_points already set to %u", obj->name,
                     (unsigned)o->num_points);
          return 1;
        }
      if (pair->value.l < 0 || !dxf_count_ok (dat, pair->value.l))
        {
          LOG_ERROR ("Invalid %s.num_points %ld", obj->name, pair->value.l);
          return 1;
        }
      o->num_points = pair->value.l;
      *pt_idx = 0;
      if (o->num_points > 0)
        {
          o->points = xcalloc (o->num_points, sizeof (BITCODE_3DPOINT));
          if (!o->points)
            // reset the count the points cannot be allocated for
            o->num_points = 0;
        }
      return 1;
    /* More points than num_points are dropped: the generic search would
       allocate the points again, and lose these. */
    case 10:
      if (o->points && *pt_idx < o->num_points)
        o->points[*pt_idx].x = pair->value.d;
      return 1;
    case 20:
      if (o->points && *pt_idx < o->num_points)
        o->points[*pt_idx].y = pair->value.d;
      return 1;
    case 30:
      if (o->points && *pt_idx < o->num_points)
        {
          o->points[*pt_idx].z = pair->value.d;
          (*pt_idx)++;
        }
      return 1;
    case 11:
      o->x_direction.x = pair->value.d;
      return 1;
    case 21:
      o->x_direction.y = pair->value.d;
      return 1;
    case 31:
      o->x_direction.z = pair->value.d;
      return 1;
    case 12:
      o->inspt_offset.x = pair->value.d;
      return 1;
    case 22:
      o->inspt_offset.y = pair->value.d;
      return 1;
    case 32:
      o->inspt_offset.z = pair->value.d;
      return 1;
    case 13:
      o->endptproj.x = pair->value.d;
      return 1;
    case 23:
      o->endptproj.y = pair->value.d;
      return 1;
    case 33:
      o->endptproj.z = pair->value.d;
      return 1;
    case 290:
      o->hookline_dir = pair->value.i;
      return 1;
    default:
      break;
    }
  return 0;
}

/* ACSH_SWEEP_CLASS and ACSH_EXTRUSION_CLASS share their fields
 * (ACSH_SWEEPBASE_fields) */
#  define IS_ACSH_SWEEPLIKE(obj)                                                \
  ((obj)->fixedtype == DWG_TYPE_ACSH_SWEEP_CLASS                              \
   || (obj)->fixedtype == DWG_TYPE_ACSH_EXTRUSION_CLASS)
#  define ACSH_SWEEPLIKE(obj)                                                   \
  ((Dwg_Object_ACSH_SWEEP_CLASS *)((obj)->fixedtype                           \
                                           == DWG_TYPE_ACSH_EXTRUSION_CLASS   \
                                       ? (void *)(obj)->tio.object            \
                                             ->tio.ACSH_EXTRUSION_CLASS       \
                                       : (void *)(obj)->tio.object            \
                                             ->tio.ACSH_SWEEP_CLASS))
/* Whether the sweep entity (path 0) or the path entity (path 1) is stored as
   ACIS, not as a curve */
#  define ACSH_HAS_ACIS(o, path)                                              \
  ((path) ? ((o)->path_entity_type && !ACSH_IS_CURVE ((o)->path_entity_type))\
          : ((o)->method && !ACSH_IS_CURVE ((o)->method)))

/* The SAT lines (1, 3) of the ACIS of the sweep entity (path 0) or the path
   entity (path 1) of an ACSH_SWEEP_CLASS or ACSH_EXTRUSION_CLASS, as the
   3DSOLID. */
static Dxf_Pair *
add_ACSH_acis (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
               Dxf_Pair *restrict pair, const int path)
{
  Dwg_Object_ACSH_SWEEP_CLASS *o = ACSH_SWEEPLIKE (obj);
  Dwg_Object fake = *obj;
  Dwg_Object_Entity ent;
  Dwg_Entity_3DSOLID tmp;

  memset (&ent, 0, sizeof (ent));
  memset (&tmp, 0, sizeof (tmp));
  ent.tio._3DSOLID = (Dwg_Entity__3DSOLID *)&tmp;
  fake.supertype = DWG_SUPERTYPE_ENTITY;
  fake.tio.entity = &ent;
  tmp.version = ACSH_ACIS (o, path, acis_version);
  pair = add_3DSOLID_encr (&fake, dat, pair);
  ACSH_ACIS (o, path, acis_empty) = 0;
  ACSH_ACIS (o, path, acis_unknown) = tmp.unknown;
  ACSH_ACIS (o, path, num_blocks) = tmp.num_blocks;
  ACSH_ACIS (o, path, block_size) = tmp.block_size;
  ACSH_ACIS (o, path, encr_sat_data) = tmp.encr_sat_data;
  ACSH_ACIS (o, path, acis_data) = tmp.acis_data;
  return pair;
}

/* ACSH_SWEEP_CLASS and ACSH_REVOLVE_CLASS: the 92 and 93 method of the
   profile, the IDX-th 90 (1: the size in bits of the first profile, 2: of
   the second) and the data of the RUN-th 310 run. */
static void
dxf_acsh_sweep_bl (Dwg_Object *restrict obj, const int code,
                   const BITCODE_BL v, const char *restrict name)
{
  BITCODE_BL *p = NULL;
  const char *field = "method";
  if (IS_ACSH_SWEEPLIKE (obj))
    {
      Dwg_Object_ACSH_SWEEP_CLASS *o = ACSH_SWEEPLIKE (obj);
      p = code == 92 ? &o->method : &o->path_entity_type;
      field = code == 92 ? "method" : "path_entity_type";
    }
  else if (obj->fixedtype == DWG_TYPE_ACSH_REVOLVE_CLASS && code == 92)
    p = &obj->tio.object->tio.ACSH_REVOLVE_CLASS->method;
  if (!p)
    return;
  *p = v;
  LOG_TRACE ("%s.%s = %u [BL %d]\n", name, field, (unsigned)v, code);
}

static void
dxf_acsh_sweep_size (Dwg_Object *restrict obj, const int idx,
                     const BITCODE_BL v, const char *restrict name)
{
  BITCODE_BL *p = NULL;
  BITCODE_TF data = NULL;
  const char *field = "bindata_size";
  if (IS_ACSH_SWEEPLIKE (obj))
    {
      Dwg_Object_ACSH_SWEEP_CLASS *o = ACSH_SWEEPLIKE (obj);
      p = idx == 1 ? &o->sweep_entity_size : &o->path_entity_size;
      data = idx == 1 ? o->sweep_entity : o->path_entity;
      field = idx == 1 ? "sweep_entity_size" : "path_entity_size";
    }
  else if (obj->fixedtype == DWG_TYPE_ACSH_REVOLVE_CLASS && idx == 1)
    {
      p = &obj->tio.object->tio.ACSH_REVOLVE_CLASS->bindata_size;
      data = obj->tio.object->tio.ACSH_REVOLVE_CLASS->bindata;
    }
  if (!p)
    return;
  // after its data the size must not claim more bits than the data holds
  if (!data || v < *p)
    *p = v;
  LOG_TRACE ("%s.%s = %u [BL 90]\n", name, field, (unsigned)*p);
}

static void
dxf_acsh_sweep_data (Dwg_Object *restrict obj, const int run, BITCODE_TF data,
                     const size_t len, const char *restrict name)
{
  BITCODE_TF *pdata = NULL;
  BITCODE_BL *psize = NULL;
  const char *field = "bindata";
  if (IS_ACSH_SWEEPLIKE (obj))
    {
      Dwg_Object_ACSH_SWEEP_CLASS *o = ACSH_SWEEPLIKE (obj);
      pdata = run == 0 ? &o->sweep_entity : &o->path_entity;
      psize = run == 0 ? &o->sweep_entity_size : &o->path_entity_size;
      field = run == 0 ? "sweep_entity" : "path_entity";
    }
  else if (obj->fixedtype == DWG_TYPE_ACSH_REVOLVE_CLASS && run == 0)
    {
      Dwg_Object_ACSH_REVOLVE_CLASS *o
          = obj->tio.object->tio.ACSH_REVOLVE_CLASS;
      pdata = &o->bindata;
      psize = &o->bindata_size;
    }
  if (!pdata)
    {
      free (data);
      return;
    }
  free (*pdata);
  *pdata = data;
  if (*psize > len * 8)
    *psize = (BITCODE_BL)(len * 8);
  LOG_TRACE ("%s.%s = TF %u bytes [310]\n", name, field, (unsigned)len);
}

/* The surfaces with a sweep profile: the 90, 310 and sweep option groups
   cannot be told apart by the dynapi. REVOLVEDSURFACE has just the profile. */
static bool
is_sweep_surface_subclass (const Dwg_Object *restrict obj,
                           const char *restrict subclass)
{
  return (obj->fixedtype == DWG_TYPE_EXTRUDEDSURFACE
          && strEQc (subclass, "AcDbExtrudedSurface"))
         || (obj->fixedtype == DWG_TYPE_SWEPTSURFACE
             && strEQc (subclass, "AcDbSweptSurface"))
         || (obj->fixedtype == DWG_TYPE_REVOLVEDSURFACE
             && strEQc (subclass, "AcDbRevolvedSurface"));
}

static BITCODE_BD **
sweep_surface_matrix (const Dwg_Object *restrict obj, const int code)
{
  if (obj->fixedtype == DWG_TYPE_EXTRUDEDSURFACE)
    {
      Dwg_Entity_EXTRUDEDSURFACE *o = obj->tio.entity->tio.EXTRUDEDSURFACE;
      return code == 40   ? &o->sweep_transmatrix
             : code == 46 ? &o->sweep_entity_transmatrix
             : code == 47 ? &o->path_entity_transmatrix
                          : NULL;
    }
  if (obj->fixedtype == DWG_TYPE_SWEPTSURFACE)
    {
      Dwg_Entity_SWEPTSURFACE *o = obj->tio.entity->tio.SWEPTSURFACE;
      return code == 40   ? &o->sweep_transmatrix
             : code == 41 ? &o->path_transmatrix
             : code == 46 ? &o->sweep_entity_transmatrix
             : code == 47 ? &o->path_entity_transmatrix
                          : NULL;
    }
  if (obj->fixedtype == DWG_TYPE_REVOLVEDSURFACE && code == 42)
    return &obj->tio.entity->tio.REVOLVEDSURFACE->revolved_entity_transmatrix;
  return NULL;
}

/* The IDX-th 90 of a sweep surface: the class version, then the size in bits
   of the profile (SWEPTSURFACE: the sweep, then after the 91 the path). */
static void
dxf_surface_size (Dwg_Object *restrict obj, const int idx, const BITCODE_BL v,
                  const char *restrict name)
{
  BITCODE_BL *p = NULL;
  BITCODE_TF data = NULL;
  const char *field = "bindata_size";
  if (obj->fixedtype == DWG_TYPE_EXTRUDEDSURFACE)
    {
      Dwg_Entity_EXTRUDEDSURFACE *o = obj->tio.entity->tio.EXTRUDEDSURFACE;
      p = idx == 0 ? &o->class_version : &o->bindata_size;
      data = idx == 0 ? NULL : o->bindata;
      field = idx == 0 ? "class_version" : "bindata_size";
    }
  else if (obj->fixedtype == DWG_TYPE_REVOLVEDSURFACE)
    {
      Dwg_Entity_REVOLVEDSURFACE *o = obj->tio.entity->tio.REVOLVEDSURFACE;
      p = idx == 0 ? &o->class_version : &o->bindata_size;
      data = idx == 0 ? NULL : o->bindata;
      field = idx == 0 ? "class_version" : "bindata_size";
    }
  else if (obj->fixedtype == DWG_TYPE_SWEPTSURFACE)
    {
      Dwg_Entity_SWEPTSURFACE *o = obj->tio.entity->tio.SWEPTSURFACE;
      p = idx == 0   ? &o->class_version
          : idx == 1 ? &o->sweepdata_size
                     : &o->pathdata_size;
      data = idx == 0 ? NULL : idx == 1 ? o->sweepdata : o->pathdata;
      field = idx == 0   ? "class_version"
              : idx == 1 ? "sweepdata_size"
                         : "pathdata_size";
    }
  if (!p)
    return;
  // after its data the size must not claim more bits than the data holds
  if (!data || v < *p)
    *p = v;
  LOG_TRACE ("%s.%s = %u [BL 90]\n", name, field, (unsigned)*p);
}

static void
dxf_sweep_flags (Dwg_Object *restrict obj, const int code, const int v,
                 const char *restrict name)
{
  BITCODE_BS *p = NULL;
  if (obj->fixedtype == DWG_TYPE_EXTRUDEDSURFACE)
    {
      Dwg_Entity_EXTRUDEDSURFACE *o = obj->tio.entity->tio.EXTRUDEDSURFACE;
      p = code == 70 ? &o->sweep_alignment_flags : &o->path_flags;
    }
  else if (obj->fixedtype == DWG_TYPE_SWEPTSURFACE)
    {
      Dwg_Entity_SWEPTSURFACE *o = obj->tio.entity->tio.SWEPTSURFACE;
      p = code == 70 ? &o->sweep_alignment_flags : &o->path_flags;
    }
  if (!p)
    return;
  *p = (BITCODE_BS)v;
  LOG_TRACE ("%s.%s = %d [BS %d]\n", name,
             code == 70 ? "sweep_alignment_flags" : "path_flags", v, code);
}

/* Takes DATA: the RUN-th 310 run of a sweep surface. Never claims more bits
   than the data holds. */
static void
dxf_surface_data (Dwg_Object *restrict obj, const int run, BITCODE_TF data,
                  const size_t len, const char *restrict name)
{
  BITCODE_TF *pdata = NULL;
  BITCODE_BL *psize = NULL;
  const char *field = "bindata";
  if (obj->fixedtype == DWG_TYPE_EXTRUDEDSURFACE)
    {
      Dwg_Entity_EXTRUDEDSURFACE *o = obj->tio.entity->tio.EXTRUDEDSURFACE;
      pdata = &o->bindata;
      psize = &o->bindata_size;
    }
  else if (obj->fixedtype == DWG_TYPE_REVOLVEDSURFACE)
    {
      Dwg_Entity_REVOLVEDSURFACE *o = obj->tio.entity->tio.REVOLVEDSURFACE;
      pdata = &o->bindata;
      psize = &o->bindata_size;
    }
  else if (obj->fixedtype == DWG_TYPE_SWEPTSURFACE)
    {
      Dwg_Entity_SWEPTSURFACE *o = obj->tio.entity->tio.SWEPTSURFACE;
      pdata = run == 0 ? &o->sweepdata : &o->pathdata;
      psize = run == 0 ? &o->sweepdata_size : &o->pathdata_size;
      field = run == 0 ? "sweepdata" : "pathdata";
    }
  if (!pdata)
    {
      free (data);
      return;
    }
  free (*pdata);
  *pdata = data;
  if (*psize > len * 8)
    *psize = (BITCODE_BL)(len * 8);
  LOG_TRACE ("%s.%s = TF %u bytes [310]\n", name, field, (unsigned)len);
}

/* Reads the consecutive binary pairs of the group CODE (310 chunks of 127
   bytes), already decoded by dxf_read_pair, into one NUL-terminated buffer
   of *PLEN bytes. *PPAIR is the first chunk and returns the next pair, which
   the caller owns. Returns NULL with *PPAIR freed and NULL on OOM. */
static BITCODE_TF
dxf_read_binary_chunks (Bit_Chain *restrict dat, Dxf_Pair **restrict ppair,
                        const int code, size_t *restrict plen)
{
  Dxf_Pair *pair = *ppair;
  size_t cap = 0, len = 0;
  BITCODE_TF data = NULL;
  while (pair && pair->code == code)
    {
      const size_t clen = pair->value.s.len;
      if (len + clen + 1 > cap)
        {
          BITCODE_TF tmp;
          cap = (len + clen + 1) * 2;
          tmp = (BITCODE_TF)realloc (data, cap);
          if (!tmp)
            {
              free (data);
              dxf_free_pair (pair);
              *ppair = NULL;
              return NULL;
            }
          data = tmp;
        }
      if (clen)
        memcpy (data + len, pair->value.s.ptr, clen);
      len += clen;
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
    }
  if (!data)
    {
      data = (BITCODE_TF)calloc (1, 1);
      if (!data)
        {
          dxf_free_pair (pair);
          *ppair = NULL;
          return NULL;
        }
    }
  data[len] = '\0';
  *plen = len;
  *ppair = pair;
  return data;
}

/* The size of a binary TF field has a pair of its own, which arrives before
   or after its 310 chunks: 93 in bits (PROXY_OBJECT.data_numbits) or 90 in
   bytes (VBA_PROJECT.data_size). The encoders write the data by that size,
   so it must match the bytes of the chunks. Called when all pairs of the
   object are read. An absent size (0) is derived from the data, a size which
   does not match the data drops the data.
   For a size in bits the last partial byte keeps its bits MSB-first. */
static void
dxf_reconcile_binary_size (void *restrict _obj, const char *restrict name,
                           const Dwg_DYNAPI_field *restrict f,
                           const size_t len)
{
  const char *sizename;
  BITCODE_BL size = 0;
  BITCODE_TF data = NULL;
  int in_bits;
  size_t expected;

  if (dwg_dynapi_entity_field (name, "data_numbits"))
    sizename = "data_numbits";
  else if (dwg_dynapi_entity_field (name, "data_size"))
    sizename = "data_size";
  else
    return;
  in_bits = !strcmp (sizename, "data_numbits");
  if (!dwg_dynapi_entity_value (_obj, name, sizename, &size, NULL)
      || !dwg_dynapi_entity_value (_obj, name, f->name, &data, NULL))
    return;
  expected = in_bits ? ((size_t)size + 7) / 8 : (size_t)size;
  if (!size && len)
    {
      size = (BITCODE_BL)(in_bits ? len * 8 : len);
      dwg_dynapi_entity_set_value (_obj, name, sizename, &size, 0);
      LOG_TRACE ("%s.%s = %u (from the data) [BL]\n", name, sizename,
                 (unsigned)size);
    }
  else if (expected != len)
    {
      LOG_ERROR ("Invalid %s.%s %u for %" PRIuSIZE " bytes of %s, "
                 "data dropped",
                 name, sizename, (unsigned)size, len, f->name);
      free (data);
      data = NULL;
      size = 0;
      dwg_dynapi_entity_set_value (_obj, name, f->name, &data, 0);
      dwg_dynapi_entity_set_value (_obj, name, sizename, &size, 0);
    }
}

/* For tables, entities and objects.
 */
/* The handle code of a generic object field, by DXF group and field name.
   Defaults to a hard pointer. 4 is a soft pointer, 3 a hard owner. */
static int
dxf_field_hdl_code (const Dwg_Object *restrict obj, const char *restrict name,
                    const char *restrict fname, const int dxf)
{
  int code = 5;
  if (obj->fixedtype == DWG_TYPE_VIEWPORT)
    {
      switch (dxf)
        {
        case 332:
        case 333:
          code = 4;
          break;
        case 361:
          code = 3;
          break;
        default:
          break;
        }
    }
  else if (strEQc (fname, "history_id"))
    code = 3;
  else if (strEQc (fname, "background"))
    code = 4;
  else if (strEQc (fname, "dimensionobj"))
    code = 4;
  else if (strEQc (fname, "active_viewport") || strEQc (fname, "host_block"))
    code = 4;
  else if (strEQc (fname, "writedep") || strEQc (fname, "readdep"))
    code = 4;
  else if (strEQc (fname, "imagedefreactor"))
    code = 3;
  else if (strEQc (fname, "table_style"))
    code = 3;
  else if (strEQc (fname, "owner") && strEQc (name, "ACSH_HISTORY_CLASS"))
    code = 3;
  else if (strEQc (fname, "sun"))
    code = 3;
  else if (strEQc (fname, "shadeplot"))
    code = 4;
  else if (strEQc (fname, "section_settings"))
    code = 3;
  else if (strEQc (fname, "backup_entity"))
    code = 4;
  else if (strEQc (fname, "viewport")
           && obj->fixedtype == DWG_TYPE_GEOMAPIMAGE)
    code = 4;
  return code;
}

/* The DXF groups of an object of a class we do not have: it is kept as a
   proxy with them as its data, as others do. 0: off, 1: its handle, owner,
   reactors and xdictionary, as with every object, 2: its groups, from the
   first subclass on, 3: its EED. */
static int dxf_proxy_state = 0;
static Dwg_Resbuf *dxf_proxy_root = NULL, *dxf_proxy_last = NULL;

static void
dxf_proxy_add_pair (const Dwg_Data *restrict dwg,
                    const Dxf_Pair *restrict pair)
{
  const Dwg_Resbuf_Value_Type type = dwg_proxy_dxf_value_type (pair->code);
  Dwg_Resbuf *rb;
  double num = 0.0;
  int64_t inum = 0;

  // the number of the pair, as read by its own type. An integer is not
  // converted via a double: 65535 for a -1 fits no short
  switch (pair->type)
    {
    case DWG_VT_BOOL:
    case DWG_VT_INT8:
    case DWG_VT_INT16:
      inum = (int64_t)pair->value.i;
      num = (double)inum;
      break;
    case DWG_VT_INT32:
      inum = (int64_t)pair->value.l;
      num = (double)inum;
      break;
    case DWG_VT_INT64:
      inum = (int64_t)pair->value.rll;
      num = (double)pair->value.rll;
      break;
    case DWG_VT_REAL:
    case DWG_VT_POINT3D:
      num = pair->value.d;
      // not a nan, nor out of range
      if (num > -9.2e18 && num < 9.2e18)
        inum = (int64_t)num;
      break;
    case DWG_VT_HANDLE:
    case DWG_VT_OBJECTID:
      inum = (int64_t)pair->value.h;
      num = (double)inum;
      break;
    default:
      break;
    }
  // the y and z of a point are no groups of their own
  if (dxf_proxy_last && type == DWG_VT_REAL
      && dwg_proxy_dxf_value_type (dxf_proxy_last->type) == DWG_VT_POINT3D
      && (pair->code == dxf_proxy_last->type + 10
          || pair->code == dxf_proxy_last->type + 20))
    {
      dxf_proxy_last->value.pt[(pair->code - dxf_proxy_last->type) / 10] = num;
      return;
    }
  if (type == DWG_VT_INVALID)
    {
      LOG_WARN ("Skip the DXF code %d of a proxy", pair->code);
      return;
    }
  rb = (Dwg_Resbuf *)calloc (1, sizeof (Dwg_Resbuf));
  if (!rb)
    return;
  rb->type = pair->code;
  if (dxf_proxy_last)
    dxf_proxy_last->nextrb = rb;
  else
    dxf_proxy_root = rb;
  dxf_proxy_last = rb;
  switch (type)
    {
    case DWG_VT_STRING:
      if (pair->type == DWG_VT_STRING && pair->value.s.ptr)
        {
          const size_t len = strlen (pair->value.s.ptr);
          rb->value.str.u.data = strdup (pair->value.s.ptr);
          rb->value.str.size = len > 0xffff ? 0xffff : (unsigned short)len;
          // UTF-8 since r2007, else in the codepage of the drawing
          if (dwg->header.from_version < R_2007)
            rb->value.str.codepage = dwg->header.codepage & 0x7fff;
        }
      else if (pair->type == DWG_VT_HANDLE || pair->type == DWG_VT_OBJECTID)
        { // 105
          char hdl[20];
          snprintf (hdl, sizeof (hdl), FORMAT_HV, pair->value.h);
          rb->value.str.u.data = strdup (hdl);
          rb->value.str.size = (unsigned short)strlen (hdl);
        }
      break;
    case DWG_VT_POINT3D:
      rb->value.pt[0] = num;
      break;
    case DWG_VT_REAL:
      rb->value.dbl = num;
      break;
    case DWG_VT_INT16:
      rb->value.i16 = (short)(inum & 0xffff);
      break;
    case DWG_VT_INT8:
    case DWG_VT_BOOL:
      rb->value.i8 = (char)(inum & 0xff); // char may be unsigned
      break;
    case DWG_VT_INT32:
      rb->value.i32 = (int)(inum & 0xffffffff);
      break;
    case DWG_VT_INT64:
      rb->value.i64 = (BITCODE_BLL)inum;
      break;
    case DWG_VT_BINARY:
      if (pair->type == DWG_VT_BINARY && pair->value.s.ptr
          && pair->value.s.len)
        {
          const size_t len
              = pair->value.s.len > 0xffff ? 0xffff : pair->value.s.len;
          rb->value.str.u.data = (char *)malloc (len);
          if (rb->value.str.u.data)
            {
              memcpy (rb->value.str.u.data, pair->value.s.ptr, len);
              rb->value.str.size = (unsigned short)len;
            }
        }
      break;
    case DWG_VT_HANDLE:
    case DWG_VT_OBJECTID:
      rb->value.absref = pair->value.h;
      break;
    default:
      break;
    }
}

/* The classes without an own importer which repeat a DXF code for several
   fields: such a group is the next field in the order of the struct, not
   the first field with this code. */
static bool
dxf_fields_in_order (const Dwg_Object_Type type)
{
  switch (type)
    {
    case DWG_TYPE_IDWSTREAM:
    case DWG_TYPE_DRAWINGVIEW:
    case DWG_TYPE_GEOMAPDEF:
    case DWG_TYPE_ASSOCBOOLOPERACTIONBODY:
    case DWG_TYPE_ASSOCCOORDSYSTEMACTIONPARAM:
    case DWG_TYPE_ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY:
    case DWG_TYPE_ASSOCINVENTORPERSSUBENTIDMANAGER:
    case DWG_TYPE_ASSOCTRIMMINGBODYACTIONPARAM:
    case DWG_TYPE_ASSOCTRIMMINGPATHACTIONPARAM:
    case DWG_TYPE_ASSOCVIEWBORDERACTIONPARAM:
    case DWG_TYPE_ASSOCVIEWLABELACTIONPARAM:
    case DWG_TYPE_ASSOCVIEWREPACTIONPARAM:
    case DWG_TYPE_ASSOCVIEWREPHATCHACTIONPARAM:
    case DWG_TYPE_ASSOCVIEWSTYLEACTIONPARAM:
    case DWG_TYPE_ASSOCVIEWSYMBOLACTIONPARAM:
    case DWG_TYPE_SYMODELSPACEVIEWSELSET:
    case DWG_TYPE_VIEWREPIMAGE:
    case DWG_TYPE_VIEWREPDETAILDEFINITION:
    case DWG_TYPE_VIEWREPINVENTORSOURCE:
    case DWG_TYPE_VIEWREPORIENTATION:
    case DWG_TYPE_VIEWREPSECTIONDEFINITION:
    case DWG_TYPE_VIEWREPSTANDARD:
      return true;
    default:
      return false;
    }
}

/* The field for this DXF code after the last one, by its offset in the
   struct. The fields are sorted by name. NULL if there is none. */
static const Dwg_DYNAPI_field *
dxf_next_field_in_order (const Dwg_DYNAPI_field *restrict fields,
                         const short code, int *restrict last_offset)
{
  const Dwg_DYNAPI_field *f, *next = NULL, *last = NULL;
  for (f = fields; f->name; f++)
    {
      if (!f->dxf)
        continue;
      if ((int)f->offset == *last_offset)
        last = f;
      else if (f->dxf == code && (int)f->offset > *last_offset
               && (!next || f->offset < next->offset))
        next = f;
    }
  // the y or z of the last point
  if (last && (*last->type == '3' || *last->type == '2')
      && (code == last->dxf + 10 || code == last->dxf + 20))
    return last;
  // an array takes all the following values
  if (next && (!next->is_malloc || next->is_string))
    *last_offset = (int)next->offset;
  return next;
}

// The layouts differ (GHSA-hh9f-2fpf-p5w6): the INSERT buffer must not be
// reinterpreted as MINSERT. Move the fields to a fresh object.
static Dwg_Entity_MINSERT *
dxf_INSERT_to_MINSERT (Dwg_Object *restrict obj)
{
  Dwg_Entity_INSERT *ins = obj->tio.entity->tio.INSERT;
  Dwg_Entity_MINSERT *mins
      = (Dwg_Entity_MINSERT *)calloc (1, sizeof (Dwg_Entity_MINSERT));
  if (!mins)
    return NULL;
  mins->parent = ins->parent;
  mins->ins_pt = ins->ins_pt;
  mins->scale_flag = ins->scale_flag;
  mins->scale = ins->scale;
  mins->rotation = ins->rotation;
  mins->extrusion = ins->extrusion;
  mins->has_attribs = ins->has_attribs;
  mins->num_owned = ins->num_owned;
  mins->num_cols = ins->num_cols;
  mins->num_rows = ins->num_rows;
  mins->col_spacing = ins->col_spacing;
  mins->row_spacing = ins->row_spacing;
  mins->block_header = ins->block_header;
  mins->first_attrib = ins->first_attrib;
  mins->last_attrib = ins->last_attrib;
  mins->attribs = ins->attribs;
  mins->seqend = ins->seqend;
  free (ins->block_name);
  free (ins);
  obj->tio.entity->tio.MINSERT = mins;
  return mins;
}

/* A dropped VIEWPORT added its VX_TABLE_RECORD, which has the DXF handle of
   the VIEWPORT in its viewport. Drop it also, with its entry in the
   VX_CONTROL. */
static void
dxf_drop_viewport_vx (Dwg_Data *restrict dwg, const Dwg_Object *restrict obj)
{
  Dwg_Object *vxobj;
  Dwg_Object *ctrl;
  Dwg_Object_VX_CONTROL *_ctrl;
  Dwg_Entity_VIEWPORT *_vp = obj->tio.entity->tio.VIEWPORT;

  if (!_vp->vport_entity_header)
    return;
  vxobj = dwg_resolve_handle (dwg, _vp->vport_entity_header->absolute_ref);
  if (!vxobj || vxobj->fixedtype != DWG_TYPE_VX_TABLE_RECORD)
    return;
  ctrl = dwg_get_first_object (dwg, DWG_TYPE_VX_CONTROL);
  if (ctrl)
    {
      _ctrl = ctrl->tio.object->tio.VX_CONTROL;
      for (BITCODE_BS i = 0; _ctrl->entries && i < _ctrl->num_entries; i++)
        if (_ctrl->entries[i]
            && _ctrl->entries[i]->absolute_ref == vxobj->handle.value)
          {
            _ctrl->num_entries--;
            if (i < _ctrl->num_entries)
              memmove (&_ctrl->entries[i], &_ctrl->entries[i + 1],
                       (_ctrl->num_entries - i) * sizeof (BITCODE_H));
            break;
          }
    }
  LOG_TRACE ("Drop VX_TABLE_RECORD [%u] of the dropped VIEWPORT\n",
             (unsigned)vxobj->index);
  dwg_free_object (vxobj);
  if (vxobj->index + 1 == dwg->num_objects)
    dwg->num_objects--;
  else
    vxobj->fixedtype = DWG_TYPE_FREED;
}

static __nonnull ((1, 3, 4)) Dxf_Pair *new_object (
    char *restrict name, char *restrict dxfname, Bit_Chain *restrict dat,
    Dwg_Data *restrict dwg, BITCODE_BL ctrl_id, BITCODE_BL *i_p)
{
  const int is_tu = 1;
  Dwg_Object *obj = NULL;
  Dxf_Pair *pair = dxf_read_pair (dat);
  Dwg_Object_APPID *_obj = NULL; // the smallest
  // we'd really need a Dwg_Object_TABLE or Dwg_Object_Generic type
  char ctrlname[80];
  char subclass[80];
  char text[256] = ""; // FIXME
  int in_xdict = 0;
  // A repeated subclass marker must not re-enter the reader of a whole
  // subclass, the previous arrays would be lost with new counts.
  uint32_t seen_subclass[16];
  unsigned num_seen_subclass = 0;
  int subclass_repeated = 0;
#  define SUBCLASS_ONCE(nam) (!subclass_repeated && strEQc (subclass, nam))
  int in_reactors = 0;
  int in_blkrefs = 0;
  int in_embedobj = 0;
  int geo_n40 = 0, geo_n290 = 0;
  BITCODE_BL sun_n90 = 0, sun_nhours = 0;
  BITCODE_BL mtext_column_idx = 0;
  int reused = 0;
  int is_entity = is_dwg_entity (name) || strEQc (name, "DIMENSION");
  // BITCODE_BL rcount1, rcount2, rcount3, vcount;
  // Bit_Chain *hdl_dat, *str_dat;
  int j = 0, k = 0, l = 0, error = 0;
  int last_field_offset = -1;    // with dxf_fields_in_order
  int drawingview_40 = 0;        // the reals of its two vectors
  Dwg_Resbuf *xdata_last = NULL; // the last of the XRECORD xdata
  BITCODE_BL spline_weight_idx = 0;
  int es_idx[5]
      = { 0, 0, 0, 0, 0 };      // sweep surface matrices 40, 46, 47, 41, 42
  int surf_bin = 0;             // sweep surface 310 data run
  int acsh_n90 = 0;             // the 90 of an ACSH sweep or revolve
  int acsh_path = 0;            // after the 93 of an ACSH sweep: its path
  int loft_idx = -1;            // the current ACSH_LOFT_CLASS crosssect
  int loft_gidx = -1;           // the current ACSH_LOFT_CLASS guide
  int loft_srf = 0;             // the LOFTEDSURFACE profile 90s: even, odd
  BITCODE_BL column_idx = 0;    // MTEXTOBJECTCONTEXTDATA.column_heights[46]
  BITCODE_BL leader_pt_idx = 0; // LEADEROBJECTCONTEXTDATA.points[10,20,30]
  BITCODE_BL sf_idx = 0;        // SPATIAL_FILTER matrix values (40)
  BITCODE_BS sf_nv = 0;         // SPATIAL_FILTER clip vertices
  int emb_phase = 0;            // embedded MTEXT: 0 fields, 1 the rest
  int vertex_widths = 0;        // VERTEX_2D groups 40 (1) and 41 (2) seen
  int sf_front_done = 0, sf_back_done = 0;
  BITCODE_BL i = i_p ? *i_p : 0;
  bool xrecord_has_cloning = false;
  int cur_cell = -1;
  size_t written = 0;
  BITCODE_RL curr_inserts = 0;
  BITCODE_RS flag = 0;
  BITCODE_BB scale_flag;
  BITCODE_3BD pt;
  Dwg_Object *ctrl;
  const Dwg_DYNAPI_field *prev_vstyle = NULL;
  const Dwg_DYNAPI_field *bin_f = NULL; // the binary TF field, and its bytes
  size_t bin_len = 0;
  subclass[0] = '\0';

  if (ctrl_id || i)
    {
      LOG_TRACE ("add %s [%d]\n", name, i);
    }
  else
    {
      if (strcmp (name, dxfname) != 0)
        LOG_TRACE ("add %s (%s)\n", name, dxfname);
      else
        LOG_TRACE ("add %s\n", name);
    }

  if (is_entity)
    {
      GCC14_DIAG_IGNORE (-Walloc-size)
      NEW_ENTITY (dwg, obj);
      GCC14_DIAG_RESTORE

      obj->tio.entity->is_xdic_missing = 1;
      obj->tio.entity->color.index = 256; // ByLayer
      obj->tio.entity->ltype_scale = 1.0;
      if (strEQc (name, "SEQEND") || memBEGINc (name, "VERTEX"))
        obj->tio.entity->linewt = 0x1c;
      else
        obj->tio.entity->linewt = 0x1d;

      if (*name == '3')
        {
          // Looks dangerous but name[80] is big enough
          memmove (&name[1], &name[0], strlen (name) + 1);
          *name = '_';
        }
      if (strEQc (name, "DIMENSION"))
        { // the biggest
          ADD_ENTITY (DIMENSION_ANG2LN);
        }
      // broken (causes acad to hang on audit redraw)
      /*
      else if (is_class_unstable (name)
               && strEQc (name, "WIPEOUT"))
        {
          LOG_ERROR ("Unhandled DXF entity %s", name);
          name = (char*)"UNKNOWN_ENT";
          ADD_ENTITY (UNKNOWN_ENT);
          return pair;
        }
      */
      else
        {
          // clang-format off
          // ADD_ENTITY by name: look up the type via the gperf hash,
          // not by comparing with all names
          Dwg_Object_Type otype = DWG_TYPE_UNUSED;
          if (!dwg_object_name (name, NULL, &otype, NULL, NULL))
            otype = DWG_TYPE_UNUSED;
          #undef DWG_ENTITY
          #undef DWG_OBJECT
          #define DWG_ENTITY(token)             \
          case DWG_TYPE_##token:                \
            {                                   \
              ADD_ENTITY (token);               \
            }                                   \
            break;
          #define DWG_OBJECT(token)

          switch (otype)
            {
            #include "objects.inc"
            #include "aec.inc"
            #include "aecc.inc"
            #include "am.inc"
            #include "acid.inc"
            default:
              LOG_WARN ("Unknown object %s", name);
              break;
            }

          #undef DWG_ENTITY
          #undef DWG_OBJECT
          #define DWG_ENTITY(token)
          // clang-format on
        }
    }
  else
    {
      NEW_OBJECT (dwg, obj);

      obj->tio.object->is_xdic_missing = 1;
      if (!ctrl_id) // no table
        {
          // clang-format off
          // ADD_OBJECT by name via the gperf hash type
          Dwg_Object_Type otype = DWG_TYPE_UNUSED;
          if (!dwg_object_name (name, NULL, &otype, NULL, NULL))
            otype = DWG_TYPE_UNUSED;
          #undef DWG_OBJECT
          #define DWG_OBJECT(token)                \
          case DWG_TYPE_##token:                   \
            {                                      \
              GCC14_DIAG_IGNORE (-Walloc-size)     \
              ADD_OBJECT (token);                  \
              GCC14_DIAG_RESTORE                   \
            }                                      \
            break;

          switch (otype)
            {
            #include "objects.inc"
            #include "aec.inc"
            #include "aecc.inc"
            #include "am.inc"
            #include "acid.inc"
            default:
              break;
            }

          #undef DWG_OBJECT
          #define DWG_OBJECT(token)

          if (obj->fixedtype == DWG_TYPE_MATERIAL)
            dxf_material_defaults (obj->tio.object->tio.MATERIAL);
          // clang-format on
        }
      else // a table
        {
          if (strEQc (name, "BLOCK_RECORD"))
            {
              // strcpy (name, "BLOCK_HEADER");
              strcpy (ctrlname, "BLOCK_CONTROL");
            }
          else
            {
              strncpy (ctrlname, name, 70);
              ctrlname[69] = '\0';
              strcat (ctrlname, "_CONTROL");
            }

          // clang-format off
          ADD_TABLE_IF (LTYPE, LTYPE)
          else
          ADD_TABLE_IF (VPORT, VPORT)
          else
          ADD_TABLE_IF (APPID, APPID)
          else
          ADD_TABLE_IF (DIMSTYLE, DIMSTYLE)
          else
          ADD_TABLE_IF (LAYER, LAYER)
          else
          ADD_TABLE_IF (STYLE, STYLE)
          else
          ADD_TABLE_IF (UCS, UCS)
          else
          ADD_TABLE_IF (VIEW, VIEW)
          else
          ADD_TABLE_IF (BLOCK_RECORD, BLOCK_HEADER)
          else
          ADD_TABLE_IF (VX_TABLE_RECORD, VX_TABLE_RECORD)
          else
          // clang-format on
          {
            dwg->num_objects--;
            free (dxfname);
            free (obj->tio.object);
            obj->tio.object = NULL;
            LOG_ERROR ("Unknown DXF AcDbSymbolTableRecord %s, skipping", name);
            return pair;
          }
        }
    }

  if (!_obj)
    {
      dwg->num_objects--;
      free (dxfname);
      free (obj->tio.object);
      obj->tio.object = NULL;
      LOG_ERROR ("Empty _obj at DXF AcDbSymbolTableRecord %s, skipping", name);
      return pair;
    }
  ctrl = &dwg->object[ctrl_id];

  {
    const Dwg_DYNAPI_field *f1;
    BITCODE_B is_xref_ref = 1; // TODO only if it used by some entity <r14
    // set defaults not in dxf:
    if (dwg_dynapi_entity_field (obj->name, "is_xref_ref"))
      dwg_dynapi_entity_set_value (_obj, obj->name, "is_xref_ref",
                                   &is_xref_ref, 0);
    if (dwg_dynapi_entity_field (obj->name, "used"))
      {
        BITCODE_RSd used = -1;
        dwg_dynapi_entity_set_value (_obj, obj->name, "used", &used, 0);
        LOG_TRACE ("%s.used = -1 (default)\n", obj->name);
      }
    if ((f1 = dwg_dynapi_entity_field (obj->name, "scale_flag"))
        && (memBEGINc (f1->type, "BB")))
      {
        scale_flag = 3;
        dwg_dynapi_entity_set_value (_obj, obj->name, "scale_flag",
                                     &scale_flag, 0);
        LOG_TRACE ("%s.scale_flag = 3 (default)\n", obj->name);
      }
    if ((f1 = dwg_dynapi_entity_field (obj->name, "width_factor"))
        && (memBEGINc (f1->type, "RD") || memBEGINc (f1->type, "BD")))
      {
        BITCODE_BD width_factor = 1.0;
        dwg_dynapi_entity_set_value (_obj, obj->name, "width_factor",
                                     &width_factor, 0);
        LOG_TRACE ("%s.width_factor = 1.0 (default)\n", obj->name);
      }
    if ((f1 = dwg_dynapi_entity_field (obj->name, "scale"))
        && (memBEGINc (f1->type, "3BD")))
      {
        pt.x = pt.y = pt.z = 1.0;
        dwg_dynapi_entity_set_value (_obj, obj->name, "scale", &pt, 0);
        LOG_TRACE ("%s.scale = (1,1,1) (default)\n", obj->name);
        pt.x = pt.y = pt.z = 0.0;
      }
    if ((f1 = dwg_dynapi_entity_field (obj->name, "extrusion"))
        && (memBEGINc (f1->type, "BE") || memBEGINc (f1->type, "3BD")))
      {
        pt.x = pt.y = 0.0;
        pt.z = 1.0;
        dwg_dynapi_entity_set_value (_obj, obj->name, "extrusion", &pt, 0);
        LOG_TRACE ("%s.extrusion = (0,0,1) (default)\n", obj->name);
        pt.z = 0.0;
      }
  }
  // more DXF defaults
  if (obj->fixedtype == DWG_TYPE_SPLINE)
    {
      Dwg_Entity_SPLINE *o = obj->tio.entity->tio.SPLINE;
      o->knot_tol = o->ctrl_tol = 1e-7;
      o->fit_tol = 1e-10;
    }
  else if (obj->fixedtype == DWG_TYPE_LAYOUT)
    {
      Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
      o->plotsettings.paper_units = 1.0; // default
    }
  else if (obj->fixedtype == DWG_TYPE_PLOTSETTINGS)
    {
      Dwg_Object_PLOTSETTINGS *o = obj->tio.object->tio.PLOTSETTINGS;
      o->paper_units = 1.0; // default
    }
  else if (obj->fixedtype == DWG_TYPE_DIMSTYLE)
    {
      Dwg_Object_DIMSTYLE *o = obj->tio.object->tio.DIMSTYLE;
      o->DIMSCALE = o->DIMLFAC = o->DIMTFAC = 1.0; // default
      o->DIMALTU = o->DIMLUNIT = 2;                // default
      o->DIMFIT = 3;
      o->DIMLWD = o->DIMLWE = -2;
      o->DIMMZF = o->DIMALTMZF = 100.0; // not in the DXF, as AutoCAD
    }
  else if (obj->fixedtype == DWG_TYPE_TABLESTYLE)
    {
      Dwg_Object_TABLESTYLE *_o = obj->tio.object->tio.TABLESTYLE;

#  define SET_ROWSTYLE_BORDER(nam, bord)                                      \
    _o->nam##_rowstyle.bord##_border.visible = 1;                             \
    _o->nam##_rowstyle.bord##_border.linewt = 29;                             \
    _o->nam##_rowstyle.bord##_border.color.index = 256
#  define SET_ROWSTYLE(nam)                                                   \
    SET_ROWSTYLE_BORDER (nam, top);                                           \
    SET_ROWSTYLE_BORDER (nam, hor);                                           \
    SET_ROWSTYLE_BORDER (nam, bot);                                           \
    SET_ROWSTYLE_BORDER (nam, left);                                          \
    SET_ROWSTYLE_BORDER (nam, vert);                                          \
    SET_ROWSTYLE_BORDER (nam, right);

      SET_ROWSTYLE (data);
      SET_ROWSTYLE (title);
      SET_ROWSTYLE (header);

#  undef SET_ROWSTYLE
#  undef SET_ROWSTYLE_BORDER
      k = 0;
      j = 0;
    }
  /*
  else if (is_textlike (obj))
    {
      BITCODE_RC dataflags = 0x2 + 0x4 + 0x8;
      dwg_dynapi_entity_set_value (_obj, obj->name, "dataflags",
                                   &dataflags, 0);
    }
  */
  else if (obj->fixedtype == DWG_TYPE_MTEXT)
    {
      BITCODE_H style;
      Dwg_Entity_MTEXT *o = obj->tio.entity->tio.MTEXT;
      if (!o->x_axis_dir.x)
        o->x_axis_dir.x = 1.0;
      // set style to Standard (5.1.11)
      style = dwg_find_tablehandle_silent (dwg, "Standard", "STYLE");
      if (style)
        {
          if (style->handleref.code != 5)
            style = dwg_add_handleref (dwg, 5, style->absolute_ref, NULL);
          o->style = style;
        }
    }
  else if (obj->fixedtype == DWG_TYPE_VERTEX_2D)
    {
      // TODO better the layer of its owner
      obj->tio.entity->layer = dwg->header_vars.CLAYER; // default
    }
  else if (obj->fixedtype == DWG_TYPE_XRECORD)
    obj->tio.object->tio.XRECORD->cloning = 1; // keep existing

  // Some objects have various subtypes under one name, like DIMENSION.
  // TODO OBJECTCONTEXTDATA, ...

  // read table fields until next 0 table or 0 ENDTAB
  while (pair != NULL && pair->code != 0)
    {
    start_loop:
      if (pair == NULL)
        {
          pair = dxf_read_pair (dat);
          if (!pair) // a read error: drop the object, as below
            goto fail;
          DXF_RETURN_EOF (pair);
        }
#  if 0
      // don't set defaults. TODO but needed to reset counters j, k, l
      if ((pair->type == DWG_VT_INT8 || pair->type == DWG_VT_INT16 || pair->type == DWG_VT_BOOL) &&
          pair->value.i == 0)
        goto next_pair;
      else if (pair->type == DWG_VT_REAL && pair->value.d == 0.0)
        goto next_pair;
      else if ((pair->type == DWG_VT_INT32 || pair->type == DWG_VT_INT64) &&
               pair->value.l == 0L)
        goto next_pair;
#  endif
      // SHAPE: 2 is the name of the shape in its shapefile, which we do not
      // read. Not the style_id, the number of the shape there.
      if (pair->code == 2 && obj->fixedtype == DWG_TYPE_SHAPE)
        goto next_pair;
      // DRAWINGVIEW: 40, 40 the scaled_direction, 40, 40 the insertion_point
      if (pair->code == 40 && obj->fixedtype == DWG_TYPE_DRAWINGVIEW)
        {
          Dwg_Entity_DRAWINGVIEW *o = obj->tio.entity->tio.DRAWINGVIEW;
          BITCODE_2RD *vec = drawingview_40 < 2 ? &o->scaled_direction
                                                : &o->insertion_point;
          if (drawingview_40 & 1)
            vec->y = pair->value.d;
          else
            vec->x = pair->value.d;
          LOG_TRACE ("DRAWINGVIEW.%s.%c = %f [2RD 40]\n",
                     drawingview_40 < 2 ? "scaled_direction"
                                        : "insertion_point",
                     drawingview_40 & 1 ? 'y' : 'x', pair->value.d);
          drawingview_40++;
          goto next_pair;
        }
      // The groups of an object of an unknown class, kept as proxy.
      if (dxf_proxy_state
          && (obj->fixedtype == DWG_TYPE_PROXY_OBJECT
              || obj->fixedtype == DWG_TYPE_PROXY_ENTITY))
        {
          if (pair->code == 1001)
            dxf_proxy_state = 3;
          // an entity has the common groups in between
          else if (pair->code == 100 && dxf_proxy_state == 1
                   && !(is_entity && pair->value.s.ptr
                        && strEQc (pair->value.s.ptr, "AcDbEntity")))
            dxf_proxy_state = 2;
          if (dxf_proxy_state == 2)
            {
              dxf_proxy_add_pair (dwg, pair);
              goto next_pair;
            }
        }
      if (pair->code == 40 || pair->code == 41)
        vertex_widths |= pair->code - 39;
      // The ATTRIB attribute type (1 single, 2 multi-line, 4 constant) is 71
      // in the AcDbXrecord subclass, not the text generation.
      if (pair->code == 71 && obj->fixedtype == DWG_TYPE_ATTRIB && !in_embedobj
          && strEQc (subclass, "AcDbXrecord"))
        {
          obj->tio.entity->tio.ATTRIB->mtext_type = pair->value.i;
          LOG_TRACE ("ATTRIB.mtext_type = %d [RC 71]\n", pair->value.i);
          goto next_pair;
        }
      if (in_embedobj && obj->fixedtype == DWG_TYPE_MTEXT && pair->code != 0
          && pair->code < 1000
          && add_MTEXT_embedded (obj, pair, &mtext_column_idx))
        goto next_pair;
      // GEOPOSITIONMARKER has two 40 (radius, landing_gap) and two 290
      // (mtext_visible, enable_frame_text) groups
      if (obj->fixedtype == DWG_TYPE_GEOPOSITIONMARKER && !in_embedobj
          && (pair->code == 40 || pair->code == 290))
        {
          Dwg_Entity_GEOPOSITIONMARKER *o
              = obj->tio.entity->tio.GEOPOSITIONMARKER;
          if (pair->code == 40)
            {
              if (geo_n40++)
                o->landing_gap = pair->value.d;
              else
                o->radius = pair->value.d;
              LOG_TRACE ("%s.%s = %f [BD 40]\n", obj->name,
                         geo_n40 > 1 ? "landing_gap" : "radius",
                         pair->value.d);
            }
          else
            {
              if (geo_n290++)
                o->enable_frame_text = pair->value.i ? 1 : 0;
              else
                o->mtext_visible = pair->value.i ? 1 : 0;
              LOG_TRACE ("%s.%s = %d [B 290]\n", obj->name,
                         geo_n290 > 1 ? "enable_frame_text" : "mtext_visible",
                         pair->value.i);
            }
          goto next_pair;
        }
      // NAVISWORKSMODELDEF has two 290 groups (loaded,
      // dwg_model_item_visible)
      if (obj->fixedtype == DWG_TYPE_NAVISWORKSMODELDEF && pair->code == 290)
        {
          Dwg_Object_NAVISWORKSMODELDEF *o
              = obj->tio.object->tio.NAVISWORKSMODELDEF;
          if (geo_n290++)
            o->dwg_model_item_visible = pair->value.i ? 1 : 0;
          else
            o->loaded = pair->value.i ? 1 : 0;
          LOG_TRACE ("%s.%s = %d [B 290]\n", obj->name,
                     geo_n290 > 1 ? "dwg_model_item_visible" : "loaded",
                     pair->value.i);
          goto next_pair;
        }
      // SUNSTUDY: 90 is the class_version and then a julian_day, msecs pair
      // for each of the 91 num_dates. 290 is use_subset and then one of the
      // 73 num_hours.
      if (obj->fixedtype == DWG_TYPE_SUNSTUDY
          && (pair->code == 90 || pair->code == 91 || pair->code == 73
              || pair->code == 290))
        {
          Dwg_Object_SUNSTUDY *o = obj->tio.object->tio.SUNSTUDY;
          switch (pair->code)
            {
            case 90:
              if (!sun_n90)
                {
                  o->class_version = pair->value.u;
                  LOG_TRACE ("%s.class_version = %u [BL 90]\n", obj->name,
                             pair->value.u);
                }
              else if ((sun_n90 - 1) / 2 < o->num_dates)
                {
                  BITCODE_BL di = (sun_n90 - 1) / 2;
                  if (sun_n90 % 2)
                    o->dates[di].julian_day = pair->value.u;
                  else
                    o->dates[di].msecs = pair->value.u;
                  LOG_TRACE ("%s.dates[%u].%s = %u [BL 90]\n", obj->name, di,
                             sun_n90 % 2 ? "julian_day" : "msecs",
                             pair->value.u);
                }
              else
                {
                  LOG_ERROR ("%s: Ignore excess 90 group", obj->name);
                }
              sun_n90++;
              break;
            case 91:
              if (o->dates || pair->value.u > 10000)
                {
                  LOG_ERROR ("%s: Invalid num_dates %u", obj->name,
                             pair->value.u);
                  goto invalid_dxf;
                }
              o->num_dates = pair->value.u;
              if (o->num_dates)
                {
                  o->dates = (Dwg_SUNSTUDY_Dates *)xcalloc (
                      o->num_dates, sizeof (Dwg_SUNSTUDY_Dates));
                  if (!o->dates)
                    {
                      o->num_dates = 0;
                      goto invalid_dxf;
                    }
                }
              LOG_TRACE ("%s.num_dates = %u [BL 91]\n", obj->name,
                         o->num_dates);
              break;
            case 73:
              if (o->hours || pair->value.u > 10000)
                {
                  LOG_ERROR ("%s: Invalid num_hours %u", obj->name,
                             pair->value.u);
                  goto invalid_dxf;
                }
              o->num_hours = pair->value.u;
              if (o->num_hours)
                {
                  o->hours = (BITCODE_B *)xcalloc (o->num_hours,
                                                   sizeof (BITCODE_B));
                  if (!o->hours)
                    {
                      o->num_hours = 0;
                      goto invalid_dxf;
                    }
                }
              LOG_TRACE ("%s.num_hours = %u [BL 73]\n", obj->name,
                         o->num_hours);
              break;
            case 290:
              if (!o->num_hours)
                {
                  o->use_subset = pair->value.i ? 1 : 0;
                  LOG_TRACE ("%s.use_subset = %d [B 290]\n", obj->name,
                             pair->value.i);
                }
              else if (sun_nhours < o->num_hours)
                {
                  o->hours[sun_nhours] = pair->value.i ? 1 : 0;
                  LOG_TRACE ("%s.hours[%u] = %d [B 290]\n", obj->name,
                             sun_nhours, pair->value.i);
                  sun_nhours++;
                }
              else
                {
                  LOG_ERROR ("%s: Ignore excess 290 group", obj->name);
                }
              break;
            default:
              break;
            }
          goto next_pair;
        }
      // The embedded MTEXT of a multi-line ATTDEF/ATTRIB or a
      // GEOPOSITIONMARKER. Not the generic fields.
      if (in_embedobj
          && (obj->fixedtype == DWG_TYPE_ATTRIB
              || obj->fixedtype == DWG_TYPE_ATTDEF
              || obj->fixedtype == DWG_TYPE_GEOPOSITIONMARKER)
          && pair->code != 0 && pair->code != 101 && pair->code != 102
          && pair->code != 330 && pair->code != 360 && pair->code < 1000)
        {
          add_embedded_MTEXT (obj, pair, &emb_phase);
          goto next_pair;
        }
      // The AcDbProxyObject subclass of a PROXY_OBJECT: 90 the proxy_id, 91
      // the class_id, 95 the version, 70 from_dxf, the size of the data in
      // bits 93 (or 161 since r2010, and a 162), and its 310 data. The object
      // ids 330, 340, 350 and 360 are all objids, also repeated or null, not
      // the owner or the xdic handle.
      if (obj->fixedtype == DWG_TYPE_PROXY_OBJECT
          && strEQc (subclass, "AcDbProxyObject")
          && (pair->code == 90 || pair->code == 91 || pair->code == 95
              || pair->code == 70 || pair->code == 93 || pair->code == 94
              || pair->code == 161 || pair->code == 162 || pair->code == 330
              || pair->code == 340 || pair->code == 350 || pair->code == 360))
        {
          Dwg_Object_PROXY_OBJECT *o = obj->tio.object->tio.PROXY_OBJECT;
          switch (pair->code)
            {
            case 90:
              o->proxy_id = pair->value.u;
              LOG_TRACE ("PROXY_OBJECT.proxy_id = %u [BL 90]\n", o->proxy_id);
              break;
            case 91:
              o->class_id = pair->value.u;
              LOG_TRACE ("PROXY_OBJECT.class_id = %u [BL 91]\n", o->class_id);
              break;
            case 95:
              o->version = pair->value.u;
              o->maint_version = pair->value.u >> 16;
              o->dwg_version = pair->value.u & 0xffff;
              LOG_TRACE ("PROXY_OBJECT.version = 0x%x [BLx 95]\n", o->version);
              break;
            case 70:
              o->from_dxf = pair->value.i;
              LOG_TRACE ("PROXY_OBJECT.from_dxf = %d [B 70]\n", pair->value.i);
              break;
            case 93:
            case 161:
              // The r13 and r14 objects have the data byte-aligned, with
              // the data and handles in one stream: the size is derived from
              // the bytes then.
              if (pair->code == 93 && dwg->header.from_version < R_2000)
                {
                  LOG_TRACE ("PROXY_OBJECT.93 = %u (from the bytes)\n",
                             pair->value.u);
                  break;
                }
              o->data_numbits = pair->value.u;
              o->raw_data
                  = pair->code == 93 && dwg->header.from_version >= R_2007;
              LOG_TRACE ("PROXY_OBJECT.data_numbits = %u [BL %d]\n",
                         o->data_numbits, pair->code);
              break;
            case 94:  // the end of the objids
            case 162: // the size of the string data, which is not kept
              LOG_TRACE ("PROXY_OBJECT.%d = %u (ignored)\n", pair->code,
                         pair->value.u);
              break;
            default: // 330, 340, 350, 360: the DWG handle codes 4, 5, 2, 3
              {
                static const int _hcodes[4] = { 4, 5, 2, 3 };
                BITCODE_H ref = dwg_add_handleref (
                    dwg, _hcodes[(pair->code - 330) / 10], pair->value.h, obj);
                BITCODE_H *hv = (BITCODE_H *)realloc (
                    o->objids, (o->num_objids + 1) * sizeof (BITCODE_H));
                if (!hv)
                  goto invalid_dxf;
                o->objids = hv;
                o->objids[o->num_objids] = ref;
                LOG_TRACE ("objids[%u] = " FORMAT_REF " [H %d]\n",
                           o->num_objids, ARGS_REF (ref), pair->code);
                o->num_objids++;
              }
              break;
            }
          goto next_pair;
        }
      // A SPATIAL_FILTER has its own groups: the clip vertices 10, 20, the
      // origin 11, 21, 31, and all doubles are 40: the front clip z, the
      // back clip z (if clipped), then the 12 inverse and the 12 transform
      // matrix values.
      if (obj->fixedtype == DWG_TYPE_SPATIAL_FILTER
          && (pair->code == 10 || pair->code == 20 || pair->code == 11
              || pair->code == 21 || pair->code == 31 || pair->code == 40))
        {
          Dwg_Object_SPATIAL_FILTER *o = obj->tio.object->tio.SPATIAL_FILTER;
          if ((pair->code == 10 || pair->code == 20) && !o->num_clip_verts)
            goto next_pair;
          if ((pair->code == 10 || pair->code == 20) && !o->clip_verts)
            {
              o->clip_verts = (BITCODE_2RD *)xcalloc (o->num_clip_verts,
                                                      sizeof (BITCODE_2RD));
              if (!o->clip_verts)
                goto invalid_dxf;
            }
          switch (pair->code)
            {
            case 10:
              sf_nv++;
              if (sf_nv > o->num_clip_verts)
                goto next_pair;
              o->clip_verts[sf_nv - 1].x = pair->value.d;
              break;
            case 20:
              if (sf_nv < 1 || sf_nv > o->num_clip_verts)
                goto next_pair;
              o->clip_verts[sf_nv - 1].y = pair->value.d;
              LOG_TRACE ("SPATIAL_FILTER.clip_verts[%u] = (%f, %f) [2RD 10]\n",
                         (unsigned)(sf_nv - 1), o->clip_verts[sf_nv - 1].x,
                         pair->value.d);
              break;
            case 11:
              o->origin.x = pair->value.d;
              break;
            case 21:
              o->origin.y = pair->value.d;
              break;
            case 31:
              o->origin.z = pair->value.d;
              LOG_TRACE ("SPATIAL_FILTER.origin = (%f, %f, %f) [3BD 11]\n",
                         o->origin.x, o->origin.y, o->origin.z);
              break;
            default: // 40
              if (o->front_clip_on && !sf_front_done)
                {
                  o->front_clip_z = pair->value.d;
                  sf_front_done = 1;
                  LOG_TRACE ("SPATIAL_FILTER.front_clip_z = %f [BD 40]\n",
                             pair->value.d);
                }
              else if (o->back_clip_on && !sf_back_done)
                {
                  o->back_clip_z = pair->value.d;
                  sf_back_done = 1;
                  LOG_TRACE ("SPATIAL_FILTER.back_clip_z = %f [BD 40]\n",
                             pair->value.d);
                }
              else if (sf_idx < 24)
                {
                  BITCODE_BD **mat
                      = sf_idx < 12 ? &o->inverse_transform : &o->transform;
                  if (!*mat)
                    *mat = (BITCODE_BD *)xcalloc (12, sizeof (BITCODE_BD));
                  if (!*mat)
                    goto invalid_dxf;
                  (*mat)[sf_idx % 12] = pair->value.d;
                  LOG_TRACE ("SPATIAL_FILTER.%s[%d] = %f [BD 40]\n",
                             sf_idx < 12 ? "inverse_transform" : "transform",
                             (int)(sf_idx % 12), pair->value.d);
                  sf_idx++;
                }
              break;
            }
          goto next_pair;
        }
      // the context data of the embedded MTEXT, after its 101
      if (in_embedobj
          && obj->fixedtype == DWG_TYPE_MTEXTATTRIBUTEOBJECTCONTEXTDATA
          && dxf_set_mtextattr_context (obj, dat, pair, subclass, &column_idx))
        goto next_pair;
      // start_switch:
      switch (pair->code)
        { // common flags: name, xref
        case 0:
          // The 0 of the next object, returned by a reader (the entity
          // preview, DIMASSOC, ...) before its goto start_loop, which skips
          // the loop condition. End the object as the loop does: the size
          // of a binary field is reconciled with its data there (GH #1564).
          goto end_object_loop;
        case 105: /* DIMSTYLE only for 5 */
          if (strNE (name, "DIMSTYLE"))
            goto object_default;
          // fall through
        case 5:
          {
            // check for existing BLOCK_HEADER.*Model_Space
            if (obj->fixedtype == DWG_TYPE_BLOCK_HEADER
                && dwg->object[0].handle.value == pair->value.h
                && obj->tio.object->tio.BLOCK_HEADER
                       != dwg->object[0].tio.object->tio.BLOCK_HEADER
                && dwg->num_objects)
              {
                if (dxfname && dxfname != obj->dxfname)
                  free (dxfname);
                dxf_drop_object_names (obj->index);
                dwg_free_object (obj);
                dxfname = NULL;
                dwg->num_objects--;
                obj = &dwg->object[0];
                reused = 1;
                _obj = obj->tio.object->tio.APPID;
                LOG_TRACE (
                    "Reuse existing BLOCK_HEADER.*Model_Space " FORMAT_HV
                    " [0]\n",
                    pair->value.h);
              }
            // special-case VIEWPORT -> VX.
            if (strEQc (name, "VIEWPORT") && dwg->header.version < R_2004
                && dwg->header.version > R_11 && pair->code == 5)
              {
                // dwg_add_VX -> API_ADD_TABLE may add object(s) and realloc
                // dwg->object[], invalidating obj. Re-fetch by index before
                // dereferencing it again (GHSA-qcxp-m6vj-h5h8).
                BITCODE_BL objidx = obj->index;
                Dwg_Object_VX_TABLE_RECORD *vx;
                Dwg_Object *vxobj;
                Dwg_Entity_VIEWPORT *_vobj;
                // dwg_add_VX takes its handles from the HANDSEED. Without a
                // $HANDSEED this starts above the handles of the DXF, and
                // not after the last object.
                if (!dwg->header_vars.HANDSEED)
                  dwg->header_vars.HANDSEED = dwg_add_handleref (
                      dwg, 0, dxf_next_handle (dwg), NULL);
                vx = dwg_add_VX (dwg, "");
                vxobj = dwg_obj_generic_to_object (vx, &error);
                obj = &dwg->object[objidx];
                _vobj = obj->tio.entity->tio.VIEWPORT;
                vx->is_on = 1; // until its 68 says otherwise (postprocess)
                vx->viewport = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
                LOG_TRACE ("VX_TABLE_RECORD.viewport = " FORMAT_REF " [H 4]\n",
                           ARGS_REF (vx->viewport));
                _vobj->vport_entity_header
                    = dwg_add_handleref (dwg, 5, vxobj->handle.value, NULL);
                LOG_TRACE ("VIEWPORT.vport_entity_header = " FORMAT_REF
                           " [H 5]\n",
                           ARGS_REF (_vobj->vport_entity_header));
              }
            // SORTENTSTABLE: subsequent 5 codes are sort_ents handles, not
            // object handle
            if (obj->fixedtype == DWG_TYPE_SORTENTSTABLE && obj->handle.value)
              {
                Dwg_Object_SORTENTSTABLE *o
                    = obj->tio.object->tio.SORTENTSTABLE;
                if (o->num_ents > 0 && !o->sort_ents[o->num_ents - 1])
                  {
                    BITCODE_H hdl
                        = dwg_add_handleref (dwg, 0, pair->value.h, NULL);
                    o->sort_ents[o->num_ents - 1] = hdl;
                    LOG_TRACE ("SORTENTSTABLE.sort_ents[%d] = " FORMAT_REF
                               " [H 5]\n",
                               o->num_ents - 1, ARGS_REF (hdl));
                  }
                break;
              }
            if (strNE (name, "DIMSTYLE") || pair->code == 105)
              {
                obj->handle.value = pair->value.h;
                dwg_add_handle (&obj->handle, 0, pair->value.h, obj);
                LOG_TRACE ("%s.handle = " FORMAT_H " [H 5]\n", name,
                           ARGS_H (obj->handle));
                if (ctrl_id)
                  {
                    // add to ctrl "entries" HANDLE_VECTOR.
                    // mspace and pspace are filtered out later
                    Dwg_Object_BLOCK_CONTROL *_ctrl
                        = dwg->object[ctrl_id].tio.object->tio.BLOCK_CONTROL;
                    BITCODE_H *hdls = NULL;
                    BITCODE_BS num_entries = 0; /* dynapi, the field type */

                    if ((int)i < 0)
                      i = 0;
                    dwg_dynapi_entity_value (_ctrl, ctrlname, "num_entries",
                                             &num_entries, NULL);
                    if (i >= num_entries)
                      {
                        if (num_entries == 0xFFFF) // BS overflow
                          {
                            LOG_ERROR ("%s.num_entries BS overflow", ctrlname);
                            goto invalid_dxf;
                          }
                        // DXF often lies about num_entries, skipping defaults
                        // e.g. BLOCK_CONTROL contains mspace+pspace in DXF,
                        // but in the DWG they are extra. But this is fixed at
                        // case 2, not here.
                        LOG_TRACE (
                            "Misleading %s.num_entries %d for %dth entry\n",
                            ctrlname, num_entries, i);
                        i = num_entries;
                        num_entries++;
                        dwg_dynapi_entity_set_value (
                            _ctrl, ctrlname, "num_entries", &num_entries, 0);
                        LOG_TRACE ("%s.num_entries = %d [BL 70]\n", ctrlname,
                                   num_entries);
                      }
                    dwg_dynapi_entity_value (_ctrl, ctrlname, "entries", &hdls,
                                             NULL);
                    if (!hdls)
                      hdls = (BITCODE_H *)xcalloc (num_entries,
                                                   sizeof (Dwg_Object_Ref *));
                    else
                      {
                        BITCODE_H *tmp = (BITCODE_H *)realloc (
                            hdls, num_entries * sizeof (Dwg_Object_Ref *));
                        if (!tmp)
                          goto invalid_dxf;
                        hdls = tmp;
                      }
                    if (!hdls)
                      goto invalid_dxf;
                    hdls[i] = dwg_add_handleref (dwg, 2, pair->value.h, obj);
                    dwg_dynapi_entity_set_value (_ctrl, ctrlname, "entries",
                                                 &hdls, 0);
                    LOG_TRACE ("%s.%s[%d] = " FORMAT_REF " [H* 0]\n", ctrlname,
                               "entries", i, ARGS_REF (hdls[i]));
                  }
              }
            else if (pair->value.h && *buf)
              {
                // DIMSTYLE 5: DIMBLK name -> handle
                BITCODE_H handle
                    = dxf_find_tablehandle_silent (dwg, buf, "BLOCK");
                if (!handle)
                  {
                    obj_hdls = array_push (obj_hdls, "DIMBLK", buf,
                                           obj->tio.object->objid);
                    LOG_TRACE ("DIMSTYLE.DIMBLK: name %s -> H later\n", buf);
                  }
              }
          }
          break;
        case 8:
          if (obj->fixedtype == DWG_TYPE_XRECORD)
            goto object_default;
          if (is_entity && pair->value.s.ptr)
            {
              BITCODE_H handle = find_tablehandle (dwg, pair);
              if (!handle)
                {
                  obj_hdls = array_push (obj_hdls, "layer", pair->value.s.ptr,
                                         obj->tio.object->objid);
                  LOG_TRACE ("%s.layer: name %s -> H later\n", obj->name,
                             pair->value.s.ptr);
                }
              else
                {
                  dwg_dynapi_common_set_value (_obj, "layer", &handle, 1);
                  LOG_TRACE ("%s.layer = %s " FORMAT_REF " [H 8]\n", name,
                             pair->value.s.ptr, ARGS_REF (handle));
                }
              break;
            }
          // fall through
        case 100: // for nested structs
          if (pair->code == 100 && pair->value.s.ptr)
            {
              /* SEQEND has no fields after its common entity data. */
              if (obj->fixedtype == DWG_TYPE_SEQEND
                  && strEQc (pair->value.s.ptr, "AcDbSequenceEnd"))
                break;
              strncpy (subclass, pair->value.s.ptr, 79);
              subclass[79] = '\0';
              {
                uint32_t h = 2166136261u;
                unsigned si;
                for (si = 0; subclass[si]; si++)
                  h = (h ^ (unsigned char)subclass[si]) * 16777619u;
                subclass_repeated = 0;
                for (si = 0; si < num_seen_subclass; si++)
                  if (seen_subclass[si] == h)
                    subclass_repeated = 1;
                if (!subclass_repeated && num_seen_subclass < 16)
                  seen_subclass[num_seen_subclass++] = h;
              }
              // set the real objname
              if (strEQc (obj->name, "DIMENSION_ANG2LN")
                  || strEQc (obj->name, "DIMENSION"))
                {
                  // we rather checked the flag before
                  if (strEQc (subclass, "AcDbRotatedDimension"))
                    {
                      obj->type = obj->fixedtype = DWG_TYPE_DIMENSION_LINEAR;
                      obj->name = (char *)"DIMENSION_LINEAR";
                      free (obj->dxfname);
                      dxfname = NULL; /* may equal caller's dxfname */
                      obj->dxfname = strdup (obj->name);
                      strcpy (name, obj->name);
                      LOG_TRACE ("change type to %s\n", name);
                    }
                  else if (strEQc (subclass, "AcDbAlignedDimension"))
                    {
                      // could be DIMENSION_LINEAR also. changed later on those
                      // new pairs
                      obj->type = obj->fixedtype = DWG_TYPE_DIMENSION_ALIGNED;
                      obj->name = (char *)"DIMENSION_ALIGNED";
                      free (obj->dxfname);
                      dxfname = NULL; /* may equal caller's dxfname */
                      obj->dxfname = strdup (obj->name);
                      strcpy (name, obj->name);
                      LOG_TRACE ("change type to %s\n", name);
                    }
                  else if (strEQc (subclass, "AcDbOrdinateDimension"))
                    {
                      obj->type = obj->fixedtype = DWG_TYPE_DIMENSION_ORDINATE;
                      obj->name = (char *)"DIMENSION_ORDINATE";
                      free (obj->dxfname);
                      dxfname = NULL; /* may equal caller's dxfname */
                      obj->dxfname = strdup (obj->name);
                      strcpy (name, obj->name);
                      LOG_TRACE ("change type to %s\n", name);
                    }
                  else if (strEQc (subclass, "AcDbDiametricDimension"))
                    {
                      obj->type = obj->fixedtype = DWG_TYPE_DIMENSION_DIAMETER;
                      obj->name = (char *)"DIMENSION_DIAMETER";
                      free (obj->dxfname);
                      dxfname = NULL; /* may equal caller's dxfname */
                      obj->dxfname = strdup (obj->name);
                      strcpy (name, obj->name);
                      LOG_TRACE ("change type to %s\n", name);
                    }
                  else if (strEQc (subclass, "AcDbRadialDimension"))
                    {
                      UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_RADIUS)
                    }
                  else if (strEQc (subclass, "AcDb3PointAngularDimension"))
                    {
                      UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_ANG3PT)
                    }
                }
              if (strEQc (obj->name, "DIMENSION_ALIGNED")
                  && strEQc (subclass, "AcDbRotatedDimension"))
                {
                  UPGRADE_ENTITY (DIMENSION_ALIGNED, DIMENSION_LINEAR)
                }
              // set the real objname
              else if (strEQc (obj->name, "POLYLINE_2D"))
                {
                  if (strEQc (subclass, "AcDb3dPolyline"))
                    {
                      UPGRADE_ENTITY (POLYLINE_2D, POLYLINE_3D)
                    }
                  else if (strEQc (subclass, "AcDbPolyFaceMesh"))
                    {
                      UPGRADE_ENTITY (POLYLINE_2D, POLYLINE_PFACE)
                    }
                  else if (strEQc (subclass, "AcDbPolygonMesh"))
                    {
                      UPGRADE_ENTITY (POLYLINE_2D, POLYLINE_MESH)
                    }
                }
              else if (strEQc (obj->name, "VERTEX_2D"))
                {
                  Dwg_Object_Ref *owner = obj->tio.entity->ownerhandle;
                  Dwg_Object *parent = dwg_ref_object (dwg, owner);
                  if (parent && obj->tio.entity->layer
                      && parent->supertype == DWG_SUPERTYPE_ENTITY
                      && parent->tio.entity->layer
                      && obj->tio.entity->layer->absolute_ref
                             != parent->tio.entity->layer->absolute_ref)
                    {
                      obj->tio.entity->layer = parent->tio.entity->layer;
                      LOG_TRACE ("=> VERTEX.layer = " FORMAT_REF "\n",
                                 ARGS_REF (obj->tio.entity->layer));
                    }
                  if (strEQc (subclass, "AcDb3dPolylineVertex"))
                    {
                      UPGRADE_ENTITY (VERTEX_2D, VERTEX_3D)
                    }
                  else if (strEQc (subclass, "AcDbPolyFaceMeshVertex"))
                    { // _MESH or _PFACE:
                      if (parent
                          && parent->fixedtype == DWG_TYPE_POLYLINE_PFACE)
                        {
                          UPGRADE_ENTITY (VERTEX_2D, VERTEX_PFACE)
                        }
                      else
                        { // AcDbPolygonMesh
                          UPGRADE_ENTITY (VERTEX_2D, VERTEX_MESH)
                        }
                    }
                  else if (strEQc (subclass, "AcDbFaceRecord"))
                    {
                      UPGRADE_ENTITY (VERTEX_2D, VERTEX_PFACE_FACE)
                    }
                }
              else if (strEQc (obj->name, "INSERT")
                       && strEQc (subclass, "AcDbMInsertBlock"))
                {
                  Dwg_Entity_MINSERT *mins = dxf_INSERT_to_MINSERT (obj);
                  if (!mins)
                    {
                      LOG_ERROR ("Out of memory");
                      goto invalid_dxf;
                    }
                  UPGRADE_ENTITY (INSERT, MINSERT)
                  _obj = (void *)mins;
                }

              // When we have all proper types, check proper subclasses.
              // If the subclass is allowed in this object.
              if (!dwg_has_subclass (obj->name, subclass))
                {
                  if (is_type_stable (obj->fixedtype))
                    {
                      LOG_ERROR ("Illegal subclass %s in object %s", subclass,
                                 obj->name);
                      goto invalid_dxf;
                    }
                  else
                    {
                      LOG_WARN ("Illegal subclass %s in object %s", subclass,
                                obj->name);
                      *subclass = '\0';
                    }
                }
              if (SUBCLASS_ONCE ("AcDbField"))
                {
                  dxf_free_pair (pair);
                  pair = add_FIELD (obj, dat); // NULL for success
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              if (strEQc (subclass, "AcDbDetailViewStyle")
                  && obj->fixedtype != DWG_TYPE_DETAILVIEWSTYLE)
                {
                  LOG_ERROR ("Invalid subclass %s in object %s", subclass,
                             obj->name);
                  goto invalid_dxf;
                }

              // with PERSUBENTMGR or ASSOCPERSSUBENTMANAGER
              if (obj->fixedtype == DWG_TYPE_PERSUBENTMGR
                  && SUBCLASS_ONCE ("AcDbPersSubentManager"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_PERSUBENTMGR (obj, dat, pair); // NULL for success
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_BREAKPOINTREF
                       && SUBCLASS_ONCE ("AcDbBreakPointRef"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_BREAKPOINTREF (obj, dat, pair);
                  if (!pair)
                    goto fail;
                  if (pair->code == 0)
                    goto end_object_loop;
                  goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_BREAKDATA
                       && SUBCLASS_ONCE ("AcDbBreakData"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_BREAKDATA (obj, dat, pair);
                  if (!pair)
                    goto fail;
                  if (pair->code == 0)
                    goto end_object_loop;
                  goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_SPATIAL_INDEX
                       && SUBCLASS_ONCE ("AcDbSpatialIndex"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_SPATIAL_INDEX (obj, dat, pair);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCPERSSUBENTMANAGER
                       && SUBCLASS_ONCE ("AcDbAssocPersSubentManager"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_ASSOCPERSSUBENTMANAGER (obj, dat, pair);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_MLEADEROBJECTCONTEXTDATA
                       && SUBCLASS_ONCE ("AcDbAnnotScaleObjectContextData"))
                {
                  // the subclass marker. Then the scale 340 and the
                  // AnnotContext of the MULTILEADER, without the CONTEXT_DATA{
                  Dwg_Object_MLEADEROBJECTCONTEXTDATA *_o
                      = obj->tio.object->tio.MLEADEROBJECTCONTEXTDATA;
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  if (pair && pair->code == 340)
                    {
                      _o->scale
                          = dwg_add_handleref (dwg, 5, pair->value.h, NULL);
                      LOG_TRACE ("%s.scale = " FORMAT_REF " [H 340]\n", name,
                                 ARGS_REF (_o->scale));
                      dxf_free_pair (pair);
                      pair = dxf_read_pair (dat);
                    }
                  if (!pair)
                    goto fail;
                  // returns with the next object (0)
                  pair = add_MULTILEADER (obj, dat, pair);
                  goto start_loop;
                }
              else if ((obj->fixedtype == DWG_TYPE_ASSOCALIGNEDDIMACTIONBODY
                        || obj->fixedtype
                               == DWG_TYPE_ASSOC3POINTANGULARDIMACTIONBODY)
                       && SUBCLASS_ONCE ("AcDbAssocActionBody"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_ASSOCALIGNEDDIMACTIONBODY (obj, dat, pair);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCACTIONPARAM
                       && strEQc (subclass, "AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_AcDbAssocActionParam (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCCOMPOUNDACTIONPARAM
                       && SUBCLASS_ONCE ("AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCCOMPOUNDACTIONPARAM (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if ((obj->fixedtype == DWG_TYPE_ASSOCFACEACTIONPARAM
                        || obj->fixedtype == DWG_TYPE_ASSOCOBJECTACTIONPARAM
                        || obj->fixedtype == DWG_TYPE_ASSOCVERTEXACTIONPARAM
                        || obj->fixedtype == DWG_TYPE_ASSOCASMBODYACTIONPARAM)
                       && SUBCLASS_ONCE ("AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCSINGLEDEPENDENCYACTIONPARAM (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCOSNAPPOINTREFACTIONPARAM
                       && SUBCLASS_ONCE ("AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCOSNAPPOINTREFACTIONPARAM (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCPOINTREFACTIONPARAM
                       && SUBCLASS_ONCE ("AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCPOINTREFACTIONPARAM (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCPATHACTIONPARAM
                       && SUBCLASS_ONCE ("AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCPATHACTIONPARAM (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (is_ASSOCSURFACEACTIONBODY (obj)
                       && SUBCLASS_ONCE ("AcDbAssocActionBody"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_ASSOCSURFACEACTIONBODY (obj, dat, pair);
                  // returns with the next object (0)
                  goto start_loop;
                }
              else if ((obj->fixedtype == DWG_TYPE_ASSOCARRAYMODIFYPARAMETERS
                        || obj->fixedtype == DWG_TYPE_ASSOCARRAYPATHPARAMETERS
                        || obj->fixedtype == DWG_TYPE_ASSOCARRAYPOLARPARAMETERS
                        || obj->fixedtype
                               == DWG_TYPE_ASSOCARRAYRECTANGULARPARAMETERS)
                       && SUBCLASS_ONCE ("AcDbAssocArrayParameters"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCARRAYPARAMETERS (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if ((obj->fixedtype == DWG_TYPE_ASSOCARRAYACTIONBODY
                        || obj->fixedtype
                               == DWG_TYPE_ASSOCARRAYMODIFYACTIONBODY)
                       && SUBCLASS_ONCE ("AcDbAssocParamBasedActionBody"))
                {
                  Dwg_Object_ASSOCARRAYACTIONBODY *_o
                      = obj->tio.object->tio.ASSOCARRAYACTIONBODY;
                  dxf_free_pair (pair);
                  pair = NULL;
                  if (dxf_read_pab (obj, dat, &_o->pab, true, &pair))
                    goto start_loop; /* failure */
                  goto next_pair;
                }
              else if ((obj->fixedtype == DWG_TYPE_ASSOCARRAYACTIONBODY
                        || obj->fixedtype
                               == DWG_TYPE_ASSOCARRAYMODIFYACTIONBODY)
                       && SUBCLASS_ONCE ("AcDbAssocArrayActionBody"))
                {
                  dxf_free_pair (pair);
                  // returns with the next pair
                  pair = add_ASSOCARRAYACTIONBODY (obj, dat);
                  goto start_loop;
                }
              else if (obj->fixedtype == DWG_TYPE_ACIDSTREAM
                       && SUBCLASS_ONCE ("AcIdStream"))
                {
                  dxf_free_pair (pair);
                  // returns with the next pair
                  pair = add_ACIDSTREAM (obj, dat);
                  goto start_loop;
                }
              else if (obj->fixedtype == DWG_TYPE_LIGHTLIST
                       && SUBCLASS_ONCE ("AcDbLightList"))
                {
                  dxf_free_pair (pair);
                  pair = add_LIGHTLIST (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              // with ASSOCDEPENDENCY or ACDBASSOCGEOMDEPENDENCY
              else if (strEQc (obj->name, "ASSOCDEPENDENCY")
                       && SUBCLASS_ONCE ("AcDbAssocDependency"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCDEPENDENCY (obj, dat); // NULL for success
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              // with ASSOCVALUEDEPENDENCY or ACDBASSOCGEOMDEPENDENCY
              else if (strstr (obj->name, "ASSOC")
                       && strstr (obj->name, "DEPENDENCY")
                       && SUBCLASS_ONCE ("AcDbAssocDependency")
                       && dwg_dynapi_entity_field (obj->name, "assocdep"))
                {
                  dxf_free_pair (pair);
                  pair
                      = add_sub_ASSOCDEPENDENCY (obj, dat); // NULL for success
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (strstr (obj->name, "BLOCK")
                       && strstr (obj->name, "CONSTRAINTPARAMETER")
                       && !strstr (obj->name, "ENTITY")
                       && SUBCLASS_ONCE ("AcDbBlockConstraintParameter"))
                {
                  dxf_free_pair (pair);
                  pair = add_BLOCKCONSTRAINTPARAMETER (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype
                           == DWG_TYPE_BLOCKANGULARCONSTRAINTPARAMETER
                       && strEQc (subclass,
                                  "AcDbBlockAngularConstraintParameter"))
                {
                  dxf_free_pair (pair);
                  pair = add_BLOCKANGULARCONSTRAINTPARAMETER (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if ((obj->fixedtype == DWG_TYPE_POINTCLOUD
                        && SUBCLASS_ONCE ("AcDbPointCloud"))
                       || (obj->fixedtype == DWG_TYPE_POINTCLOUDEX
                           && SUBCLASS_ONCE ("AcDbPointCloudEx"))
                       || (obj->fixedtype == DWG_TYPE_POINTCLOUDDEF
                           && SUBCLASS_ONCE ("AcDbPointCloudDef"))
                       || (obj->fixedtype == DWG_TYPE_POINTCLOUDDEFEX
                           && SUBCLASS_ONCE ("AcDbPointCloudDefEx"))
                       || (obj->fixedtype == DWG_TYPE_POINTCLOUDCOLORMAP
                           && SUBCLASS_ONCE ("AcDbPointCloudColorMap")))
                {
                  dxf_free_pair (pair);
                  switch (obj->fixedtype)
                    {
                    case DWG_TYPE_POINTCLOUD:
                      pair = add_POINTCLOUD (obj, dat);
                      break;
                    case DWG_TYPE_POINTCLOUDEX:
                      pair = add_POINTCLOUDEX (obj, dat);
                      break;
                    case DWG_TYPE_POINTCLOUDDEF:
                      pair = add_POINTCLOUDDEF (obj, dat);
                      break;
                    case DWG_TYPE_POINTCLOUDDEFEX:
                      pair = add_POINTCLOUDDEFEX (obj, dat);
                      break;
                    default:
                      pair = add_POINTCLOUDCOLORMAP (obj, dat);
                      break;
                    }
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_TABLECONTENT
                       && SUBCLASS_ONCE ("AcDbLinkedData"))
                {
                  Dwg_Object_TABLECONTENT *_o
                      = obj->tio.object->tio.TABLECONTENT;
                  dxf_free_pair (pair);
                  pair = add_TABLECONTENTs (obj, dat, &_o->ldata, &_o->tdata,
                                            &_o->fdata);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_DATALINK
                       && SUBCLASS_ONCE ("AcDbDataLink"))
                {
                  dxf_free_pair (pair);
                  pair = add_DATALINK (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_BLOCKUSERPARAMETER
                       && SUBCLASS_ONCE ("AcDbBlockUserParameter"))
                {
                  dxf_free_pair (pair);
                  pair = add_BLOCKUSERPARAMETER (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCVALUEDEPENDENCY
                       && SUBCLASS_ONCE ("AcDbAssocValueDependency"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCVALUEDEPENDENCY (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCVARIABLE
                       && SUBCLASS_ONCE ("AcDbAssocVariable"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCVARIABLE (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              else if (obj->fixedtype == DWG_TYPE_ASSOCEDGEACTIONPARAM
                       && SUBCLASS_ONCE ("AcDbAssocActionParam"))
                {
                  dxf_free_pair (pair);
                  pair = add_ASSOCEDGEACTIONPARAM (obj, dat);
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
              // with ASSOC2DCONSTRAINTGROUP, ASSOCNETWORK, ASSOCACTION.
              // These free their lists first, a re-read replaces them.
              else if (strstr (obj->name, "ASSOC")
                       && strEQc (subclass, "AcDbAssocAction"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  pair = add_ASSOCACTION (obj, dat, pair); // NULL for success
                  if (!pair)
                    {
                      // TODO: yet unsupported
                      if (strEQc (name, "ASSOC2DCONSTRAINTGROUP"))
                        return dxf_read_pair (dat);
                      else
                        goto next_pair;
                    }
                  else
                    goto start_loop; /* failure */
                }
              else if (strstr (obj->name, "ASSOC")
                       && strEQc (subclass, "AcDbAssocNetwork"))
                {
                  dxf_free_pair (pair);
                  pair = dxf_read_pair (dat);
                  LOG_TRACE ("add_ASSOCNETWORK\n");
                  pair = add_ASSOCNETWORK (obj, dat, pair); // NULL for success
                  if (!pair)
                    goto next_pair;
                  else
                    goto start_loop; /* failure */
                }
                // strict subclasses (functable?)
#  define CHK_SUBCLASS(cppname, addmethod)                                    \
    if (strEQc (subclass, #cppname))                                          \
      {                                                                       \
        dxf_free_pair (pair);                                                 \
        LOG_TRACE ("add_" #addmethod "\n");                                   \
        pair = add_##addmethod (obj, dat); /* NULL for success */             \
        if (!pair)                                                            \
          goto next_pair;                                                     \
        else                                                                  \
          goto start_loop; /* failure */                                      \
      }

              // clang-format off
              else CHK_SUBCLASS (AcDbBlockParameter, AcDbBlockParameter)
              else CHK_SUBCLASS (AcDbBlockGripExpr, AcDbBlockGripExpr)
              else CHK_SUBCLASS (AcDbBlockAlignmentGrip, BLOCKALIGNMENTGRIP)
              else CHK_SUBCLASS (AcDbBlockLinearGrip, BLOCKALIGNMENTGRIP)
              else CHK_SUBCLASS (AcDbBlockFlipGrip, BLOCKFLIPGRIP)
              else CHK_SUBCLASS (AcDbRenderEnvironment, RENDERENVIRONMENT)
              else CHK_SUBCLASS (AcDbRenderGlobal, RENDERGLOBAL)
              else CHK_SUBCLASS (AcDbRenderEntry, RENDERENTRY)
              else CHK_SUBCLASS (AcDbRenderSettings, RENDERSETTINGS)
              else CHK_SUBCLASS (AcDbMentalRayRenderSettings, MENTALRAYRENDERSETTINGS)
              else CHK_SUBCLASS (AcDbRapidRTRenderSettings, RAPIDRTRENDERSETTINGS)
              // clang-format on

              // more DYNBLOCKs
#  define else_do_strict_subclass(SUBCLASS)                                   \
    else if (strEQc (subclass, #SUBCLASS))                                    \
    {                                                                         \
      dxf_free_pair (pair);                                                   \
      LOG_TRACE ("add_" #SUBCLASS "\n");                                      \
      pair = add_##SUBCLASS (obj, dat);                                       \
      if (!pair) /* NULL for success */                                       \
        goto next_pair;                                                       \
      else                                                                    \
        goto start_loop; /* failure */                                        \
    }

                  // clang-format off
              else_do_strict_subclass (AcDbBlock1PtParameter)
              else_do_strict_subclass (AcDbBlock2PtParameter)
              else_do_strict_subclass (AcDbBlockAction)
              else_do_strict_subclass (AcDbBlockActionWithBasePt)
              else_do_strict_subclass (AcDbBlockFlipAction)
              else_do_strict_subclass (AcDbBlockArrayAction)
              else_do_strict_subclass (AcDbBlockLookupAction)
              else_do_strict_subclass (AcDbBlockPolarStretchAction)
              else_do_strict_subclass (AcDbBlockMoveAction)
              else_do_strict_subclass (AcDbBlockRotationAction)
              else_do_strict_subclass (AcDbBlockScaleAction)
              else_do_strict_subclass (AcDbBlockStretchAction)
              else_do_strict_subclass (AcDbBlockRotationParameter)
              // clang-format on
            }
          break;
        case 101:
          if (pair->value.s.ptr
              && strEQc (pair->value.s.ptr, "Embedded Object"))
            {
              in_embedobj = 1;
              if (obj->fixedtype == DWG_TYPE_GEOPOSITIONMARKER)
                init_embedded_MTEXT (obj);
            }
          break;
        case 102:
          if (pair->value.s.ptr
              && strEQc (pair->value.s.ptr, "{ACAD_XDICTIONARY"))
            in_xdict = 1;
          else if (pair->value.s.ptr
                   && strEQc (pair->value.s.ptr, "{ACAD_REACTORS"))
            in_reactors = 1;
          else if (ctrl_id && pair->value.s.ptr
                   && strEQc (pair->value.s.ptr, "{BLKREFS"))
            in_blkrefs = 1; // unique handle 331
          else if (pair->value.s.ptr && strEQc (pair->value.s.ptr, "}"))
            in_reactors = in_xdict = in_blkrefs = 0;
          else if (pair->value.s.ptr && strEQc (name, "XRECORD"))
            pair = add_xdata (dat, obj, pair, &xdata_last);
          else
            LOG_WARN ("Unknown DXF code 102 %s in %s", pair->value.s.ptr,
                      name);
          break;
        case 331:
          if (ctrl_id && in_blkrefs) // BLKREFS TODO
            {
              BITCODE_H *inserts = NULL;
              BITCODE_H hdl;
              BITCODE_RL num_inserts;
              dwg_dynapi_entity_value (_obj, obj->name, "num_inserts",
                                       &num_inserts, 0);
              if (curr_inserts)
                dwg_dynapi_entity_value (_obj, obj->name, "inserts", &inserts,
                                         0);
              if (curr_inserts + 1 > num_inserts)
                {
                  LOG_HANDLE ("  extending %s.num_inserts %d < %d\n",
                              obj->name, num_inserts, curr_inserts + 1);
                  num_inserts = curr_inserts + 1;
                  dwg_dynapi_entity_set_value (_obj, obj->name, "num_inserts",
                                               &num_inserts, 0);
                }
              if (inserts)
                inserts = (BITCODE_H *)realloc (
                    inserts, num_inserts * sizeof (BITCODE_H));
              else
                inserts
                    = (BITCODE_H *)xcalloc (num_inserts, sizeof (BITCODE_H));
              if (num_inserts && !inserts)
                goto invalid_dxf;
              dwg_dynapi_entity_set_value (_obj, obj->name, "inserts",
                                           &inserts, 0);
              hdl = dwg_add_handleref (dwg, 4, pair->value.h,
                                       NULL); // absolute
              LOG_TRACE ("%s.inserts[%d] = " FORMAT_REF " [H* 331]\n",
                         obj->name, curr_inserts, ARGS_REF (hdl));
              inserts[curr_inserts++] = hdl;
              break;
            }
          else if (pair->code == 331 && dwg->header.from_version >= R_2000b
                   && strEQc (name, "VIEWPORT"))
            {
              Dwg_Entity_VIEWPORT *o = obj->tio.entity->tio.VIEWPORT;
              int code = dwg->header.version >= R_2004 ? 4 : 5;
              BITCODE_H hdl
                  = dwg_add_handleref (dwg, code, pair->value.h, obj);
              LOG_TRACE ("VIEWPORT.frozen_layers[%d] = " FORMAT_REF
                         " [H* 331]\n",
                         o->num_frozen_layers, ARGS_REF (hdl));
              o->frozen_layers = (BITCODE_H *)realloc (
                  o->frozen_layers,
                  (o->num_frozen_layers + 1) * sizeof (BITCODE_H));
              o->frozen_layers[o->num_frozen_layers] = hdl;
              o->num_frozen_layers++;
              break;
            }
          else if (pair->code == 331 && obj->fixedtype == DWG_TYPE_LAYOUT)
            {
              Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
              o->active_viewport
                  = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              LOG_TRACE ("%s.active_viewport = " FORMAT_REF " [H 331]\n",
                         obj->name, ARGS_REF (o->active_viewport));
              break;
            }
          else if (pair->code == 331
                   && obj->fixedtype == DWG_TYPE_SORTENTSTABLE)
            {
              Dwg_Object_SORTENTSTABLE *o = obj->tio.object->tio.SORTENTSTABLE;
              BITCODE_H hdl = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              // DXF skips sort_ents with no obj (null sort handle), so two
              // consecutive 331 codes can appear. If the last ents entry has
              // no sort_ents yet, replace it (previous 331 had no paired 5).
              if (o->num_ents > 0 && !o->sort_ents[o->num_ents - 1])
                o->num_ents--;
              o->num_ents++;
              o->ents = (BITCODE_H *)realloc (
                  o->ents, o->num_ents * sizeof (BITCODE_H));
              o->sort_ents = (BITCODE_H *)realloc (
                  o->sort_ents, o->num_ents * sizeof (BITCODE_H));
              o->ents[o->num_ents - 1] = hdl;
              o->sort_ents[o->num_ents - 1] = NULL;
              LOG_TRACE ("SORTENTSTABLE.ents[%d] = " FORMAT_REF " [H 331]\n",
                         o->num_ents - 1, ARGS_REF (hdl));
              break;
            }
          // fall through
        case 330:
          if (in_reactors)
            {
              BITCODE_BL num = is_entity ? obj->tio.entity->num_reactors
                                         : obj->tio.object->num_reactors;
              BITCODE_H reactor = dwg_add_handleref (dwg, 4, pair->value.h,
                                                     NULL); // always abs
              LOG_TRACE ("%s.reactors[%d] = " FORMAT_REF " [H* 330]\n", name,
                         num, ARGS_REF (reactor));
              if (is_entity)
                {
                  obj->tio.entity->reactors
                      = (BITCODE_H *)realloc (obj->tio.entity->reactors,
                                              (num + 1) * sizeof (BITCODE_H));
                  obj->tio.entity->reactors[num] = reactor;
                  obj->tio.entity->num_reactors++;
                }
              else
                {
                  obj->tio.object->reactors
                      = (BITCODE_H *)realloc (obj->tio.object->reactors,
                                              (num + 1) * sizeof (BITCODE_H));
                  obj->tio.object->reactors[num] = reactor;
                  obj->tio.object->num_reactors++;
                  if (num == 0 && !dwg_obj_is_table (obj)
                      && !obj->tio.object->ownerhandle)
                    {
                      obj->tio.object->ownerhandle = reactor;
                      LOG_TRACE ("%s.ownerhandle = " FORMAT_REF "\n",
                                 obj->name,
                                 ARGS_REF (obj->tio.object->ownerhandle));
                    }
                }
            }
          else if (obj->fixedtype == DWG_TYPE_XRECORD
                   && strEQc (subclass, "AcDbXrecord"))
            pair = add_xdata (dat, obj, pair, &xdata_last);
          else if (pair->code == 330
                   && obj->fixedtype == DWG_TYPE_SORTENTSTABLE
                   && obj->tio.object->ownerhandle)
            {
              Dwg_Object_SORTENTSTABLE *o = obj->tio.object->tio.SORTENTSTABLE;
              o->block_owner = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              LOG_TRACE ("SORTENTSTABLE.block_owner = " FORMAT_REF
                         " [H 330]\n",
                         ARGS_REF (o->block_owner));
            }
          else if (pair->code == 330 && obj->fixedtype == DWG_TYPE_LAYOUT
                   && obj->tio.object->ownerhandle)
            {
              Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
              o->block_header
                  = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              LOG_TRACE ("LAYOUT.block_header = " FORMAT_REF " [H 330]\n",
                         ARGS_REF (o->block_header));
            }
          else if (pair->code == 330 && obj->fixedtype == DWG_TYPE_DIMASSOC
                   && strEQc (subclass, "AcDbDimAssoc"))
            {
              // ODA writes the dimension 330 after the 100 subclass, not
              // as owner/reactor
              Dwg_Object_DIMASSOC *o = obj->tio.object->tio.DIMASSOC;
              o->dimensionobj = dwg_add_handleref (dwg, 4, pair->value.h, obj);
              LOG_TRACE ("DIMASSOC.dimensionobj = " FORMAT_REF " [H 330]\n",
                         ARGS_REF (o->dimensionobj));
            }
          else if (pair->code == 330 && obj->fixedtype == DWG_TYPE_GEODATA
                   && strEQc (subclass, "AcDbGeoData"))
            {
              // the host block after the owner
              Dwg_Object_GEODATA *o = obj->tio.object->tio.GEODATA;
              o->host_block = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              LOG_TRACE ("GEODATA.host_block = " FORMAT_REF " [H 330]\n",
                         ARGS_REF (o->host_block));
            }
          else if (pair->code == 330
                   && obj->fixedtype == DWG_TYPE_ARCALIGNEDTEXT
                   && strEQc (subclass, "AcDbArcAlignedText"))
            {
              Dwg_Entity_ARCALIGNEDTEXT *o
                  = obj->tio.entity->tio.ARCALIGNEDTEXT;
              o->arc_handle = dwg_add_handleref (dwg, 5, pair->value.h, obj);
              LOG_TRACE ("ARCALIGNEDTEXT.arc_handle = " FORMAT_REF
                         " [H 330]\n",
                         ARGS_REF (o->arc_handle));
            }
          else if (pair->code == 330 && obj->fixedtype == DWG_TYPE_FIELDLIST
                   && strEQc (subclass, "AcDbIdSet"))
            {
              // the field handles, after the 90 num_fields
              Dwg_Object_FIELDLIST *o = obj->tio.object->tio.FIELDLIST;
              BITCODE_BL fi = 0;
              if (!o->fields && o->num_fields && o->num_fields < 20000)
                o->fields
                    = (BITCODE_H *)xcalloc (o->num_fields, sizeof (BITCODE_H));
              while (o->fields && fi < o->num_fields && o->fields[fi])
                fi++;
              if (o->fields && fi < o->num_fields)
                {
                  o->fields[fi]
                      = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
                  LOG_TRACE ("FIELDLIST.fields[%u] = " FORMAT_REF " [H 330]\n",
                             (unsigned)fi, ARGS_REF (o->fields[fi]));
                }
            }
          else if (pair->code == 330
                   && obj->fixedtype == DWG_TYPE_SECTION_MANAGER
                   && strEQc (subclass, "AcDbSectionManager"))
            {
              // the section handles, after the 90 num_sections
              Dwg_Object_SECTION_MANAGER *o
                  = obj->tio.object->tio.SECTION_MANAGER;
              BITCODE_BL si = 0;
              if (!o->sections && o->num_sections && o->num_sections < 20000)
                o->sections = (BITCODE_H *)xcalloc (o->num_sections,
                                                    sizeof (BITCODE_H));
              while (o->sections && si < o->num_sections && o->sections[si])
                si++;
              if (o->sections && si < o->num_sections)
                {
                  o->sections[si]
                      = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
                  LOG_TRACE ("SECTION_MANAGER.sections[%u] = " FORMAT_REF
                             " [H 330]\n",
                             (unsigned)si, ARGS_REF (o->sections[si]));
                }
            }
          // the viewport of its view rep, after the owner
          else if (obj->fixedtype == DWG_TYPE_VIEWREPBLOCKREFERENCE
                   && obj->tio.entity->ownerhandle
                   && strEQc (subclass, "AcDbViewRepBlockReference"))
            {
              Dwg_Entity_VIEWREPBLOCKREFERENCE *o
                  = obj->tio.entity->tio.VIEWREPBLOCKREFERENCE;
              o->viewport = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              LOG_TRACE ("VIEWREPBLOCKREFERENCE.viewport = " FORMAT_REF
                         " [H 330]\n",
                         ARGS_REF (o->viewport));
            }
          // a field, not the owner again
          else if (dxf_fields_in_order (obj->fixedtype)
                   && (is_entity ? obj->tio.entity->ownerhandle
                                 : obj->tio.object->ownerhandle))
            goto search_field;
          // valid ownerhandle, if not XRECORD with an ownerhandle already
          else if (pair->code == 330
                   && (obj->fixedtype != DWG_TYPE_XRECORD
                       || !obj->tio.object->ownerhandle))
            {
              BITCODE_H owh;
              if (is_obj_absowner (obj))
                owh = dwg_add_handleref (dwg, 4, pair->value.h, NULL);
              else // relative
                owh = dwg_add_handleref (dwg, 4, pair->value.h, obj);
              if (is_entity)
                obj->tio.entity->ownerhandle = owh;
              else
                obj->tio.object->ownerhandle = owh;
              LOG_TRACE ("%s.ownerhandle = " FORMAT_REF " [H 330]\n", name,
                         ARGS_REF (owh));
            }
          break;
        case 350: // DICTIONARY softhandle
        case 360: // {ACAD_XDICTIONARY or some hardowner
          if (pair->code == 360 && in_xdict)
            {
              BITCODE_H xdic = dwg_add_handleref (dwg, 3, pair->value.h, obj);
              if (is_entity)
                {
                  obj->tio.entity->xdicobjhandle = xdic;
                  obj->tio.entity->is_xdic_missing = 0;
                }
              else
                {
                  obj->tio.object->xdicobjhandle = xdic;
                  obj->tio.object->is_xdic_missing = 0;
                }
              LOG_TRACE ("%s.xdicobjhandle = " FORMAT_REF " [H 360]\n", name,
                         ARGS_REF (xdic));
              break;
            }
          // DICTIONARY or DICTIONARYWDFLT, but not DICTIONARYVAR
          else if (memBEGINc (name, "DICTIONARY")
                   && strNE (name, "DICTIONARYVAR") && *text)
            {
              add_dictionary_itemhandles (obj, pair, text);
              break;
            }
          else if (pair->code == 360 && // hardowner, not soft
                   (obj->fixedtype == DWG_TYPE_IMAGE
                    || obj->fixedtype == DWG_TYPE_WIPEOUT))
            {
              BITCODE_H ref = dwg_add_handleref (dwg, 3, pair->value.h, obj);
              dwg_dynapi_entity_set_value (_obj, obj->name, "imagedefreactor",
                                           &ref, 0);
              LOG_TRACE ("%s.imagedefreactor = " FORMAT_REF " [H %d]\n", name,
                         ARGS_REF (ref), pair->code);
              break;
            }
          // fall through
        case 340:
          if (pair->code == 340 && strEQc (name, "GROUP"))
            {
              Dwg_Object_GROUP *o = obj->tio.object->tio.GROUP;
              BITCODE_H hdl = dwg_add_handleref (dwg, 5, pair->value.h, obj);
              LOG_TRACE ("GROUP.groups[%d] = " FORMAT_REF " [H* 340]\n",
                         o->num_groups, ARGS_REF (hdl));
              o->groups = (BITCODE_H *)realloc (
                  o->groups, (o->num_groups + 1) * sizeof (BITCODE_H));
              o->groups[o->num_groups] = hdl;
              o->num_groups++;
              break;
            }
          // fall through
        case 341: // hard pointers
          if (pair->code == 341 && dwg->header.from_version < R_2004
              && strEQc (name, "VIEWPORT"))
            {
              Dwg_Entity_VIEWPORT *o = obj->tio.entity->tio.VIEWPORT;
              int code = dwg->header.version >= R_2004 ? 4 : 5;
              BITCODE_H hdl
                  = dwg_add_handleref (dwg, code, pair->value.h, obj);
              LOG_TRACE ("VIEWPORT.frozen_layers[%d] = " FORMAT_REF
                         " [H* 341]\n",
                         o->num_frozen_layers, ARGS_REF (hdl));
              o->frozen_layers = (BITCODE_H *)realloc (
                  o->frozen_layers,
                  (o->num_frozen_layers + 1) * sizeof (BITCODE_H));
              o->frozen_layers[o->num_frozen_layers] = hdl;
              o->num_frozen_layers++;
              break;
            }
          // fall through
        case 343:
          // the first 343 is the block, not the title_text_style override
          if (pair->code == 343 && obj->fixedtype == DWG_TYPE_TABLE
              && !obj->tio.entity->tio.TABLE->block_header)
            {
              Dwg_Entity_TABLE *o = obj->tio.entity->tio.TABLE;
              o->block_header = dwg_add_handleref (dwg, 5, pair->value.h, obj);
              LOG_TRACE ("TABLE.block_header = " FORMAT_REF " [H 343]\n",
                         ARGS_REF (o->block_header));
              break;
            }
          // fall through
        case 2:
          if (ctrl_id && pair->code == 2)
            {
              DXF_SET_T (dwg, pair->value.s.ptr, dwg_dynapi_entity_set_value,
                         _obj, obj->name, "name");
              LOG_TRACE ("%s.name = %s [T 2]\n", name, pair->value.s.ptr);
              if (!pair->value.s.ptr)
                break;
              assert (i_p); // needs ctrl_id
              *i_p = i + 1;
              if (strEQc (name, "BLOCK_RECORD"))
                {
                  // separate mspace and pspace into its own fields
                  Dwg_Object_BLOCK_CONTROL *_ctrl
                      = ctrl->tio.object->tio.BLOCK_CONTROL;
                  if (!strcasecmp (pair->value.s.ptr, "*Paper_Space"))
                    {
                      const char *f = "paper_space";
                      _ctrl->paper_space
                          = dwg_add_handleref (dwg, 3, obj->handle.value, obj);
                      LOG_TRACE ("%s.%s = " FORMAT_REF " [H 0]\n", ctrlname, f,
                                 ARGS_REF (_ctrl->paper_space));
                      dwg->header_vars.BLOCK_RECORD_PSPACE
                          = dwg_add_handleref (dwg, 5, obj->handle.value, obj);
                      // move out of entries
                      if (move_out_BLOCK_CONTROL (obj, _ctrl, f))
                        *i_p = i;
                    }
                  else if (!strcasecmp (pair->value.s.ptr, "*Model_Space"))
                    {
                      const char *f = "model_space";
                      _ctrl->model_space
                          = dwg_add_handleref (dwg, 3, obj->handle.value, obj);
                      LOG_TRACE ("%s.%s = " FORMAT_REF " [H 0]\n", ctrlname, f,
                                 ARGS_REF (_ctrl->model_space));
                      dwg->header_vars.BLOCK_RECORD_MSPACE
                          = dwg_add_handleref (dwg, 5, obj->handle.value, obj);
                      // move out of entries
                      if (move_out_BLOCK_CONTROL (obj, _ctrl, f))
                        *i_p = i;
                    }
                }
              else if (strEQc (name, "LTYPE"))
                {
                  // separate bylayer and byblock into its own fields
                  Dwg_Object_LTYPE_CONTROL *_ctrl
                      = ctrl->tio.object->tio.LTYPE_CONTROL;
                  if (!strcasecmp (pair->value.s.ptr, "ByLayer"))
                    {
                      const char *f = "bylayer";
                      _ctrl->bylayer
                          = dwg_add_handleref (dwg, 3, obj->handle.value, obj);
                      LOG_TRACE ("%s.%s = " FORMAT_REF " [H 0]\n", ctrlname, f,
                                 ARGS_REF (_ctrl->bylayer));
                      dwg->header_vars.LTYPE_BYLAYER
                          = dwg_add_handleref (dwg, 5, obj->handle.value, obj);
                      // move out of entries
                      if (move_out_LTYPE_CONTROL (obj, _ctrl, f))
                        *i_p = i;
                    }
                  else if (!strcasecmp (pair->value.s.ptr, "ByBlock"))
                    {
                      const char *f = "byblock";
                      _ctrl->byblock
                          = dwg_add_handleref (dwg, 3, obj->handle.value, obj);
                      LOG_TRACE ("%s.%s = " FORMAT_REF " [H 0]\n", ctrlname, f,
                                 ARGS_REF (_ctrl->byblock));
                      dwg->header_vars.LTYPE_BYBLOCK
                          = dwg_add_handleref (dwg, 5, obj->handle.value, obj);
                      // move out of entries
                      if (move_out_LTYPE_CONTROL (obj, _ctrl, f))
                        *i_p = i;
                    }
                }
              break;
            }
          if (pair->code == 2 && strEQc (name, "MLINE"))
            {
              // ignore name of mlinestyle, already set by ->mlinestyle
              break;
            }
          if (pair->code == 2 && obj->fixedtype == DWG_TYPE_TABLE)
            {
              // the name of its anonymous block, the block_header handle
              // follows as 343
              break;
            }
          if (pair->code == 2 && dwg_obj_is_3dsolid (obj))
            {
              BITCODE_BL revision_major = 0;
              BITCODE_BS revision_minor1;
              BITCODE_BS revision_minor2;
              BITCODE_RC revision_bytes[9] = { 0 };
              // no malloc, it is copied into the dwg. but it needs to be large
              // enough, pair->value.s.ptr might be smaller on corrupt DXF's.
              // Also we null-terminate it.
              char revision_guid[39] = "";
              char *p = &revision_guid[0];
              unsigned u[3] = { 0, 0, 0 };
              if (!pair->value.s.ptr)
                {
                  LOG_ERROR ("Invalid %s.revision_guid %s", obj->name,
                             revision_guid);
                  break;
                }
              // "{00000100-0100-00CA-D300-80010A7B10C3}"
              strncpy (revision_guid, pair->value.s.ptr, 38);
              revision_guid[38] = '\0';
              if (!dwg_dynapi_entity_set_value (
                      _obj, obj->name, "revision_guid", revision_guid, 0))
                break;
              if (revision_guid[0] != '{' ||  /* 8 */
                  revision_guid[9] != '-' ||  /* 4 */
                  revision_guid[14] != '-' || /* 4 */
                  revision_guid[19] != '-' || /* 4 */
                  revision_guid[24] != '-' || /* 12 */
                  revision_guid[37] != '}')
                {
                  LOG_ERROR ("Invalid %s.revision_guid %s", obj->name,
                             revision_guid);
                  break;
                }
              sscanf (p, "{%8" PRIx32 "-%4X-%4X-%4X-", &revision_major, &u[0],
                      &u[1], &u[2]);
              revision_minor1 = (BITCODE_BS)u[0];
              revision_minor2 = (BITCODE_BS)u[1];
              p += 20;
              sscanf (p, SCANF_2X, &revision_bytes[0]);
              p += 2;
              sscanf (p, SCANF_2X, &revision_bytes[1]);
              p += 3;
              for (int _i = 2; _i < 8; _i++)
                {
                  sscanf (p, SCANF_2X, &revision_bytes[_i]);
                  p += 2;
                }
              // insist on an ending 0 byte, even if never used.
              revision_bytes[8] = '\0';
              dwg_dynapi_entity_set_value (_obj, obj->name, "revision_major",
                                           &revision_major, 0);
              dwg_dynapi_entity_set_value (_obj, obj->name, "revision_minor1",
                                           &revision_minor1, 0);
              dwg_dynapi_entity_set_value (_obj, obj->name, "revision_minor2",
                                           &revision_minor2, 0);
              dwg_dynapi_entity_set_value (_obj, obj->name, "revision_bytes",
                                           revision_bytes, 0);
              {
                // the all-zero guid is no revision guid
                BITCODE_B has_revision_guid
                    = revision_major || revision_minor1 || revision_minor2
                      || memcmp (revision_bytes, "\0\0\0\0\0\0\0\0", 8);
                dwg_dynapi_entity_set_value (_obj, obj->name,
                                             "has_revision_guid",
                                             &has_revision_guid, 0);
              }
              break;
            }
          // fall through
        case 70:
          // A pre-r13 DXF has no subclass markers: there the flag tells the
          // kind of a POLYLINE and of its VERTEX, as in a pre-r13 DWG. Kept
          // as 2D the faces of a polyface mesh were lost.
          if (pair->code == 70 && dwg->header.from_version < R_13b1
              && obj->fixedtype == DWG_TYPE_POLYLINE_2D
              && (pair->value.i & (8 | 16 | 64)))
            {
              const int plflag = pair->value.i;
              const size_t off = offsetof (Dwg_Entity_POLYLINE_2D, flag);
              // the others have no elevation, thickness nor widths there
              memset ((char *)_obj + off, 0,
                      sizeof (Dwg_Entity_POLYLINE_2D) - off);
              if (plflag & 64)
                {
                  UPGRADE_ENTITY (POLYLINE_2D, POLYLINE_PFACE)
                }
              else if (plflag & 16)
                {
                  UPGRADE_ENTITY (POLYLINE_2D, POLYLINE_MESH)
                }
              else
                {
                  UPGRADE_ENTITY (POLYLINE_2D, POLYLINE_3D)
                  obj->tio.entity->tio.POLYLINE_3D->extrusion.z = 1.0;
                }
            }
          else if (pair->code == 70 && dwg->header.from_version < R_13b1
                   && obj->fixedtype == DWG_TYPE_VERTEX_2D
                   && (pair->value.i & (32 | 64 | 128)))
            {
              const int vflag = pair->value.i;
              if ((vflag & (64 | 128)) == (64 | 128))
                {
                  UPGRADE_ENTITY (VERTEX_2D, VERTEX_PFACE)
                }
              else if (vflag & 128)
                {
                  Dwg_Entity_VERTEX_PFACE_FACE *o;
                  UPGRADE_ENTITY (VERTEX_2D, VERTEX_PFACE_FACE)
                  // the indices follow, over the point
                  o = obj->tio.entity->tio.VERTEX_PFACE_FACE;
                  memset (o->vertind, 0, sizeof (o->vertind));
                }
              else if (vflag & 64)
                {
                  UPGRADE_ENTITY (VERTEX_2D, VERTEX_MESH)
                }
              else
                {
                  UPGRADE_ENTITY (VERTEX_2D, VERTEX_3D)
                }
            }
          if (ctrl_id && pair->code == 70)
            {
              BITCODE_B bit;
              ;
              flag = pair->value.i | 64;
              dwg_dynapi_entity_set_value (_obj, obj->name, "flag", &flag, 1);
              LOG_TRACE ("%s.flag = %d [RC 70]\n", name, pair->value.i);
              if (obj->fixedtype == DWG_TYPE_STYLE)
                {

#  define SET_CTRL_BIT(b, bnam)                                               \
    bit = flag & b ? 1 : 0;                                                   \
    if (bit)                                                                  \
      {                                                                       \
        dwg_dynapi_entity_set_value (_obj, obj->name, #bnam, &bit, 1);        \
        LOG_TRACE ("%s.%s = %d [B]\n", name, #bnam, bit);                     \
      }

                  SET_CTRL_BIT (1, is_shape);
                  SET_CTRL_BIT (4, is_vertical);
                }
              else if (obj->fixedtype == DWG_TYPE_LAYER)
                {
                  SINCE (R_2000b)
                  {
                    SET_CTRL_BIT (1, frozen);
                    SET_CTRL_BIT (2, off);
                    SET_CTRL_BIT (4, frozen_in_new);
                    SET_CTRL_BIT (8, locked);
                    SET_CTRL_BIT (32768, plotflag);
                  }
                  else
                  {
                    SET_CTRL_BIT (1, frozen);
                    SET_CTRL_BIT (2, frozen_in_new);
                    SET_CTRL_BIT (4, locked);
                  }
                }
              else if (obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
                {
                  SET_CTRL_BIT (1, anonymous);
                  SET_CTRL_BIT (2, hasattrs);
                  SET_CTRL_BIT (4, blkisxref);
                  SET_CTRL_BIT (8, xrefoverlaid);
                  SET_CTRL_BIT (32, loaded_bit);
                }
              else if (obj->fixedtype == DWG_TYPE_VIEW)
                {
                  SET_CTRL_BIT (1, is_pspace);
                }
              else if (obj->fixedtype == DWG_TYPE_DIMSTYLE)
                {
                  SET_CTRL_BIT (1, flag0);
                }
              else if (obj->fixedtype == DWG_TYPE_VX_TABLE_RECORD)
                {
                  // also set via 290
                  SET_CTRL_BIT (2, is_on);
                }
              break;
            }
          else if (pair->code == 70 && obj->fixedtype == DWG_TYPE_LAYOUT)
            {
              Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
              if (strEQc (subclass,
                          "AcDbPlotSettings")) // todo: embedded struct
                {
                  o->plotsettings.plot_flags = pair->value.i;
                  LOG_TRACE ("LAYOUT.plotsettings.plot_flags = 0x%x [BSx 70]",
                             pair->value.i);
                }
              else if (strEQc (subclass, "AcDbLayout"))
                {
                  o->layout_flags = pair->value.u;
                  LOG_TRACE ("LAYOUT.layout_flags = 0x%x [BSx 70]",
                             pair->value.u);
                }
              else
                {
                  LOG_WARN ("Unhandled LAYOUT.70 in subclass %s", subclass);
                  o->layout_flags = pair->value.u;
                  LOG_TRACE ("LAYOUT.layout_flags = 0x%x [BSx 70]",
                             pair->value.u);
                }
              break;
            }
          else if (pair->code == 70 && obj->fixedtype == DWG_TYPE_LWPOLYLINE)
            {
              Dwg_Entity_LWPOLYLINE *o = obj->tio.entity->tio.LWPOLYLINE;
              // 1 => 512 closed, 128 => 256 plinegen
              o->flag = (o->flag & ~(512 | 256))
                        | ((pair->value.i & 1) ? 512 : 0)
                        | ((pair->value.i & 128) ? 256 : 0);
              LOG_TRACE ("LWPOLYLINE.flag => %d [BS 70]\n", o->flag);
              break;
            }
          else if (pair->code == 70
                   && strEQc (subclass, "AcDbModelDocViewStyle"))
            {
              BITCODE_BS ver = pair->value.i;
              LOG_TRACE ("%s.mdoc_class_version = %d [BS %d]\n", name,
                         pair->value.i, pair->code);
              dwg_dynapi_entity_set_value (_obj, obj->name,
                                           "mdoc_class_version", &ver, is_tu);
              break;
            }
          else if (pair->code == 70
                   && (strEQc (subclass, "AcDbSectionViewStyle")
                       || strEQc (subclass, "AcDbDetailViewStyle")))
            {
              BITCODE_BS ver = pair->value.i;
              LOG_TRACE ("%s.class_version = %d [BS %d]\n", name,
                         pair->value.i, pair->code);
              dwg_dynapi_entity_set_value (_obj, obj->name, "class_version",
                                           &ver, is_tu);
              break;
            }
          else if (pair->code == 70 && obj->fixedtype == DWG_TYPE_ARC_DIMENSION
                   && strEQc (subclass, "AcDbArcDimension"))
            {
              Dwg_Entity_ARC_DIMENSION *o = obj->tio.entity->tio.ARC_DIMENSION;
              o->is_partial = pair->value.i ? 1 : 0;
              LOG_TRACE ("ARC_DIMENSION.is_partial = %d [B 70]\n",
                         o->is_partial);
              break;
            }
          else if (pair->code == 70
                   && (obj->fixedtype == DWG_TYPE_DIMENSION_ANG2LN
                       || obj->fixedtype == DWG_TYPE_ARC_DIMENSION
                       || obj->fixedtype == DWG_TYPE_LARGE_RADIAL_DIMENSION))
            {
              Dwg_DIMENSION_common *o
                  = (Dwg_DIMENSION_common *)
                        obj->tio.entity->tio.DIMENSION_ANG2LN;
              o->flag = pair->value.i;
              LOG_TRACE ("DIMENSION.flag = %d [RC 70]\n", pair->value.i);
              // the inverse of the decoder: flag1 bit 0 is the inverse of
              // the flag bit 7 (non-default text position), bit 1 is bit 5
              // (use block). bit 6 is the ORDINATE flag2. bit 3 is set in
              // all DWGs.
              o->flag1 = ((o->flag & 0x80) ? 0 : 1)
                         | ((o->flag & 0x20) ? 2 : 0) | 8;
              LOG_TRACE ("DIMENSION.flag1 => %d [RC]\n", o->flag1);
              // DWG only, not in the DXF
              if (o->ins_scale.x == 0.0 && o->ins_scale.y == 0.0
                  && o->ins_scale.z == 0.0)
                o->ins_scale.x = o->ins_scale.y = o->ins_scale.z = 1.0;
              // the DXF writes them only if not 1
              if (!o->lspace_style)
                o->lspace_style = 1;
              if (o->lspace_factor == 0.0)
                o->lspace_factor = 1.0;
              // For r11/pre-R13 there are no 100 AcDb* subclass markers to
              // detect the real subtype from, so the flag is the only
              // information we have. Unlike with R13+ DXF (where detecting
              // subclasses is far better and more reliable), use it here to
              // upgrade the generic DIMENSION_ANG2LN (the biggest DIMENSION
              // struct, used as a placeholder until now) to its real subtype.
              // Also when such a DXF is written as r13 or later.
              if ((dat->version <= R_12 || dwg->header.from_version <= R_12)
                  && obj->fixedtype == DWG_TYPE_DIMENSION_ANG2LN)
                switch (o->flag & 31)
                  {
                  case 0: // rotated, horizontal or vertical
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_LINEAR");
                    UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_LINEAR);
                    break;
                  case 1:
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_ALIGNED");
                    UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_ALIGNED);
                    break;
                  case 2: // already?
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_ANG2LN");
                    break;
                  case 3:
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_DIAMETER");
                    UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_DIAMETER);
                    break;
                  case 4:
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_RADIUS");
                    UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_RADIUS);
                    break;
                  case 5:
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_ANG3PT");
                    UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_ANG3PT);
                    break;
                  case 6:
                    LOG_TRACE ("Looks like %s\n", "DIMENSION_ORDINATE");
                    UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_ORDINATE);
                    break;
                  default:
                    LOG_ERROR ("Invalid DIMENSION.flag %d", o->flag & 31);
                    error |= DWG_ERR_INVALIDTYPE;
                    break;
                  }
              break;
            }
          // fall through
        case 420: // color.rgb's
        case 421:
        case 422:
        case 423:
        case 424:
        case 425:
        case 426:
        case 427:
        case 428:
          // note that there is a DIMSTYLE.DIMTFILL with rgb 428. so far I only
          // found index 70, not rgb 428
          if (pair->code >= 420 && pair->code <= 428)
            {
              const char *fname = NULL;
              if (pair->code == 420 && strEQc (name, "LAYER"))
                fname = "color";
              else if (pair->code == 421 && strEQc (name, "LIGHT"))
                fname = "light_color";
              else if (pair->code == 421
                       && (strEQc (name, "VPORT") || strEQc (name, "VIEWPORT")
                           || strEQc (name, "VIEW")))
                fname = "ambient_color";
              else if (pair->code == 421 && strEQc (name, "MTEXT"))
                fname = "bg_fill_color";
              else if (pair->code == 420 && strEQc (name, "MLINESTYLE"))
                // TODO or lines[].color
                fname = "fill_color";
              else if (pair->code == 420 && strEQc (name, "VISUALSTYLE"))
                break; // ignore. always index 5
              else if (pair->code == 421 && strEQc (name, "VISUALSTYLE"))
                fname = "face_mono_color";
              else if (pair->code == 422 && strEQc (name, "VISUALSTYLE"))
                fname = "edge_intersection_color";
              else if (pair->code == 423 && strEQc (name, "VISUALSTYLE"))
                fname = "edge_obscured_color";
              else if (pair->code == 424 && strEQc (name, "VISUALSTYLE"))
                fname = "edge_color";
              else if (pair->code == 425 && strEQc (name, "VISUALSTYLE"))
                fname = "edge_silhouette_color";
              else if (pair->code == 428 && strEQc (name, "DIMSTYLE"))
                fname = "DIMTFILL";
              else if (strEQc (name, "TABLE"))
                {
                  BITCODE_BL table_flag
                      = obj->tio.entity->tio.TABLE->table_flag_override;
                  BITCODE_BL border_color = obj->tio.entity->tio.TABLE
                                                ->border_color_overrides_flag;
                  if (pair->code == 421)
                    {
                      if (table_flag & 0x0800)
                        fname = "title_row_fill_color";
                      else if (table_flag & 0x01000)
                        fname = "header_row_fill_color";
                      else if (table_flag & 0x02000)
                        fname = "data_row_fill_color";
                      else if (border_color & 0x0008)
                        fname = "title_vert_left_color";
                      else if (border_color & 0x0200)
                        fname = "header_vert_left_color";
                      else if (border_color & 0x8000)
                        fname = "data_vert_left_color";
                    }
                  else if (pair->code == 422)
                    {
                      if (table_flag & 0x0020)
                        fname = "title_row_color";
                      else if (table_flag & 0x0040)
                        fname = "header_row_color";
                      else if (table_flag & 0x0080)
                        fname = "data_row_color";
                      else if (border_color & 0x0001)
                        fname = "title_horiz_top_color";
                      else if (border_color & 0x0040)
                        fname = "header_horiz_top_color";
                      else if (border_color & 0x1000)
                        fname = "data_horiz_top_color";
                    }
                  else if (pair->code == 423)
                    {
                      if (border_color & 0x0002)
                        fname = "title_horiz_ins_color";
                      else if (border_color & 0x0080)
                        fname = "header_horiz_ins_color";
                      else if (border_color & 0x2000)
                        fname = "data_horiz_ins_color";
                    }
                  else if (pair->code == 424)
                    {
                      if (border_color & 0x0004)
                        fname = "title_horiz_bottom_color";
                      else if (border_color & 0x0100)
                        fname = "header_horiz_bottom_color";
                      else if (border_color & 0x4000)
                        fname = "data_horiz_bottom_color";
                    }
                  else if (pair->code == 426)
                    {
                      if (border_color & 0x0010)
                        fname = "title_vert_ins_color";
                      else if (border_color & 0x0400)
                        fname = "header_vert_ins_color";
                      else if (border_color & 0x10000)
                        fname = "data_vert_ins_color";
                    }
                  else if (pair->code == 427)
                    {
                      if (border_color & 0x0020)
                        fname = "title_vert_right_color";
                      else if (border_color & 0x0800)
                        fname = "header_vert_right_color";
                      else if (border_color & 0x20000)
                        fname = "data_vert_right_color";
                    }
                }

              if (fname)
                {
                  BITCODE_CMC color;
                  dwg_dynapi_entity_value (_obj, obj->name, fname, &color,
                                           NULL);
                  dxf_set_CMC_rgb (&color, pair->value.u);
                  LOG_TRACE ("%s.%s.rgb = %08X [CMC %d]\n", name, fname,
                             color.rgb, pair->code);
                  dwg_dynapi_entity_set_value (_obj, obj->name, fname, &color,
                                               is_tu);
                  break;
                }
            }
          // fall through
        default:
        object_default:
          if (obj->fixedtype == DWG_TYPE_XRECORD
              && strEQc (subclass, "AcDbXrecord"))
            {
              if (pair->code != 280 || xrecord_has_cloning
                  || obj->tio.object->tio.XRECORD->num_xdata)
                {
                  pair = add_xdata (dat, obj, pair, &xdata_last);
                  break;
                }
              xrecord_has_cloning = true;
            }
          if (pair->code >= 1000 && pair->code < 1999
              && !dxf_is_field_code1000 (obj, pair->code))
            add_eed (obj, obj->name, pair);
          else if (pair->code == 91
                   && obj->fixedtype == DWG_TYPE_SECTION_SETTINGS
                   && strEQc (subclass, "AcDbSectionSettings"))
            {
              if (!add_SECTION_SETTINGS (obj, dat, &pair))
                goto fail;
            }
          else if (pair->code == 310 && strEQc (obj->name, "BLOCK_HEADER"))
            {
              pair = add_block_preview (obj, dat, pair);
              goto start_loop;
            }
          else if ((pair->code == 92 || pair->code == 160)
                   && obj->fixedtype == DWG_TYPE_PROXY_ENTITY)
            {
              pair = add_proxy_entity_data (obj, dat, pair);
              goto start_loop;
            }
          // the DXF <= r2002 has a 2nd 90 for the light_color.rgb, the first
          // 90 is the class_version. Else it overwrote class_version with a
          // huge value, and free skipped the rest of the LIGHT, leaking its
          // name.
          else if (pair->code == 90 && obj->fixedtype == DWG_TYPE_LIGHT
                   && obj->tio.entity->tio.LIGHT->class_version)
            {
              Dwg_Entity_LIGHT *o = obj->tio.entity->tio.LIGHT;
              o->light_color.rgb = (BITCODE_BL)pair->value.u;
              LOG_TRACE ("LIGHT.light_color.rgb = 0x%x [BL 90]\n",
                         o->light_color.rgb);
              goto next_pair;
            }
          else if (pair->code == 90 && obj->fixedtype == DWG_TYPE_OLE2FRAME)
            {
              Dwg_Entity_OLE2FRAME *o = obj->tio.entity->tio.OLE2FRAME;
              // The OLE payload is stored in the document, so it can never
              // be larger than the document itself. An overlarge data_size
              // (a crafted 3851730860) would otherwise xcalloc gigabytes
              // (GHSA-37mv-q3xr-pjjc).
              if ((size_t)pair->value.l > dat->size)
                {
                  LOG_ERROR ("OLE2FRAME.data_size " FORMAT_BL " > size "
                             "%" PRIuSIZE ", invalid",
                             (BITCODE_BL)pair->value.l, dat->size);
                  goto invalid_dxf;
                }
              if (pair->value.l && pair->value.l < 128)
                {
                  LOG_ERROR ("OLE2FRAME.data_size %ld < 128, invalid",
                             pair->value.l);
                  goto invalid_dxf;
                }
              o->data_size = pair->value.l;
              // a new buffer: cfb_size is set from its 310 header again
              o->cfb_size = 0;
              free (o->data);
              written = 0;
              o->data = (BITCODE_RC *)xcalloc (pair->value.l, 1);
              if (!o->data)
                {
                  o->data_size = 0;
                  goto invalid_dxf;
                }
              LOG_TRACE ("OLE2FRAME.data_size = %ld [BL 90]\n", pair->value.l);
            }
          else if (pair->code == 90 && obj->fixedtype == DWG_TYPE_PERSUBENTMGR)
            {
              pair = add_PERSUBENTMGR (obj, dat, pair); // NULL for success
              if (!pair)
                goto next_pair;
              else
                goto start_loop; /* failure */
            }
          else if (pair->code == 90
                   && obj->fixedtype == DWG_TYPE_ASSOCPERSSUBENTMANAGER)
            {
              pair = add_ASSOCPERSSUBENTMANAGER (obj, dat, pair);
              if (!pair)
                goto next_pair;
              else
                goto start_loop; /* failure */
            }
          else if ((pair->code == 71 || pair->code == 75 || pair->code == 1)
                   && obj->fixedtype == DWG_TYPE_DIMASSOC)
            {
              pair = add_DIMASSOC (obj, dat, pair);
              // returns with 0
              if (pair != NULL && pair->code == 0)
                goto start_loop;
              else
                goto search_field;
            }
          else if ((pair->code == 8 || pair->code == 90)
                   && obj->fixedtype == DWG_TYPE_LAYER_INDEX)
            {
              pair = add_LAYER_entry (obj, dat, pair);
              // returns with 0
              if (pair != NULL && pair->code == 0)
                goto start_loop;
              else
                goto search_field;
            }
          // 41 and 71 also exist as lspace_factor/attachment in the earlier
          // AcDbDimension subclass, which the generic loop would match first.
          else if (pair->code == 41 && obj->fixedtype == DWG_TYPE_ARC_DIMENSION
                   && strEQc (subclass, "AcDbArcDimension"))
            {
              Dwg_Entity_ARC_DIMENSION *o = obj->tio.entity->tio.ARC_DIMENSION;
              o->arc_end_param = pair->value.d;
              LOG_TRACE ("ARC_DIMENSION.arc_end_param = %f [BD 41]\n",
                         o->arc_end_param);
              goto next_pair;
            }
          else if (pair->code == 71 && obj->fixedtype == DWG_TYPE_ARC_DIMENSION
                   && strEQc (subclass, "AcDbArcDimension"))
            {
              Dwg_Entity_ARC_DIMENSION *o = obj->tio.entity->tio.ARC_DIMENSION;
              o->has_leader = pair->value.i ? 1 : 0;
              LOG_TRACE ("ARC_DIMENSION.has_leader = %d [B 71]\n",
                         o->has_leader);
              goto next_pair;
            }
          else if (pair->code == 91
                   && obj->fixedtype == DWG_TYPE_EVALUATION_GRAPH)
            {
              pair = add_EVAL_Node (obj, dat, pair);
              if (!pair)
                goto fail;
              // returns with 0 or the EED 1001
              if (pair->code == 0 || (pair->code >= 1000 && pair->code < 1999))
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 3 && obj->fixedtype == DWG_TYPE_OLE2FRAME)
            {
              Dwg_Entity_OLE2FRAME *o = obj->tio.entity->tio.OLE2FRAME;
              free (o->oleclient);
              o->oleclient = NULL;
              o->oleclient = dxf_add_T (dwg, pair->value.s.ptr);
              goto next_pair;
            }
          else if (pair->code == 310 && obj->fixedtype == DWG_TYPE_OLE2FRAME)
            {
              // dxf_read_binary already decoded hex to binary for text DXF
              Dwg_Entity_OLE2FRAME *o = obj->tio.entity->tio.OLE2FRAME;
              const size_t blen = pair->value.s.len;
              unsigned char *s = (unsigned char *)&o->data[written];
              if (!o->data)
                {
                  written = 0;
                  o->data = (unsigned char *)xcalloc (blen, 1);
                  s = o->data;
                }
              assert (o->data);
              if (blen + written > o->data_size)
                {
                  LOG_ERROR ("OLE2FRAME.data overflow: %" PRIuSIZE
                             " + written %" PRIuSIZE " > "
                             "data_size: %u",
                             blen, written, o->data_size);
                  goto invalid_dxf;
                }
              memcpy (s, pair->value.s.ptr, blen);
              written += blen;
              LOG_TRACE ("OLE2FRAME.data += %" PRIuSIZE " (%" PRIuSIZE
                         "/%u) [TF 310]\n",
                         blen, written, o->data_size);
              if (written == o->data_size && o->data_size >= 128)
                {
                  // the 310 stream is the 128 byte header + the MS-CFB
                  const unsigned char *h = o->data;
                  memcpy (&o->unknown_rs, h, 2);
                  memcpy (&o->pt1, h + 2, 24);
                  memcpy (&o->pt_ur, h + 26, 24);
                  memcpy (&o->pt2, h + 50, 24);
                  memcpy (&o->pt_ll, h + 74, 24);
                  memcpy (&o->unknown_rl1, h + 98, 4);
                  memcpy (&o->unknown_rl2, h + 102, 4);
                  memcpy (&o->unknown_rl3, h + 106, 4);
                  memcpy (&o->unknown_rl4, h + 110, 4);
                  memcpy (&o->unknown_rl5, h + 114, 4);
                  memcpy (&o->unknown_rl6, h + 118, 4);
                  memcpy (&o->unknown_rs2, h + 122, 2);
                  memcpy (&o->cfb_size, h + 124, 4);
                  if (o->cfb_size != o->data_size - 128)
                    {
                      LOG_ERROR ("OLE2FRAME.cfb_size %u != data_size %u - 128",
                                 o->cfb_size, o->data_size);
                      goto invalid_dxf;
                    }
                  memmove (o->data, &o->data[128], o->cfb_size);
                  LOG_TRACE ("OLE2FRAME.cfb_size = %u [RL]\n", o->cfb_size);
                }
            }
          else if (pair->code == 1
                   && ((strEQc (name, "_3DSOLID") || strEQc (name, "BODY")
                        || strEQc (name, "REGION"))
                       || strEQc (subclass, "AcDbModelerGeometry")))
            {
              j = 0;
              k = 0;
              // check if the object is valid
              if (!dwg_obj_is_3dsolid (obj))
                {
                  LOG_ERROR ("%s not a 3DSOLID", name);
                  goto invalid_dxf;
                }
              pair = add_3DSOLID_encr (obj, dat, pair);
              goto start_loop;
            }
          else if (pair->code == 1 && obj->fixedtype == DWG_TYPE_LAYOUT)
            {
              Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
              if (strEQc (subclass, "AcDbPlotSettings"))
                {
                  const Dwg_DYNAPI_field *f = dwg_dynapi_entity_field (
                      "PLOTSETTINGS", "printer_cfg_file");
                  DXF_SET_T (dwg, pair->value.s.ptr,
                             dwg_dynapi_field_set_value, dwg, &o->plotsettings,
                             f);
                  LOG_TRACE ("%s.plotsettings.printer_cfg_file = %s [T 1]\n",
                             obj->name, pair->value.s.ptr);
                }
              else if (strEQc (subclass, "AcDbLayout"))
                {
                  DXF_SET_T (dwg, pair->value.s.ptr,
                             dwg_dynapi_entity_set_value, _obj, obj->name,
                             "layout_name");
                  LOG_TRACE ("%s.layout_name = %s [T 1]\n", obj->name,
                             pair->value.s.ptr);
                }
              else
                LOG_WARN ("Unhandled LAYOUT.1 in subclass %s", subclass);
              goto next_pair;
            }
          else if ((pair->code == 3 || pair->code == 1)
                   && obj->fixedtype == DWG_TYPE_MTEXT)
            {
              // MTEXT text > 250 chars is split into 250-char chunks: the
              // leading chunks use code 3 and the final (< 250) chunk uses
              // code 1. Concatenate them in order (a short MTEXT has only the
              // code 1). The previous code overwrote instead of appending, so
              // only the last chunk survived.
              Dwg_Entity_MTEXT *o = obj->tio.entity->tio.MTEXT;
              size_t len = strlen (pair->value.s.ptr);
              if (!o->text)
                {
                  o->text = dxf_add_T (dwg, pair->value.s.ptr);
                  if (!o->text)
                    {
                      // No text yet: nothing to keep, fail the parse. Don't
                      // use invalid_dxf (the DXF is valid; that would log a
                      // misleading "Invalid DXF code").
                      LOG_ERROR ("Out of memory for MTEXT.text");
                      dxf_free_pair (pair);
                      goto fail;
                    }
                  written = len;
                  LOG_TRACE ("MTEXT.text = %s (%" PRIuSIZE ") [TV %d]\n",
                             pair->value.s.ptr, len, pair->code);
                }
              else
                {
                  // the text is single-byte, in the encoding of the DXF
                  const size_t oldlen = o->text->len;
                  BITCODE_T newtext = (BITCODE_T)realloc (
                      o->text, sizeof (Dwg_String) + oldlen + len + 1);
                  if (newtext)
                    {
                      o->text = newtext;
                      memcpy (&o->text->str[oldlen], pair->value.s.ptr,
                              len + 1);
                      o->text->len = (BITCODE_RL)(oldlen + len);
                      bit_T_scan (o->text); // the content flags changed
                      written = oldlen + len;
                      // Only trace success when the chunk was actually
                      // appended.
                      LOG_TRACE ("MTEXT.text += %" PRIuSIZE " => %" PRIuSIZE
                                 " [TV %d]\n",
                                 len, written, pair->code);
                    }
                  else
                    // realloc failure leaves the existing o->text valid; keep
                    // the partial text and continue rather than aborting.
                    LOG_ERROR ("Out of memory appending MTEXT.text chunk. "
                               "Keep it partial.");
                }
              goto next_pair;
            }
          /*
          else if (pair->code == 2 && obj->fixedtype == DWG_TYPE_LAYOUT)
            {
              Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
              const Dwg_DYNAPI_field *f = dwg_dynapi_entity_field
          ("PLOTSETTINGS", "paper_size"); dwg_dynapi_field_set_value (dwg,
          &o->plotsettings, f, &pair->value, 1); LOG_TRACE
          ("%s.plotsettings.paper_size = %s [T 2]\n", obj->name,
          pair->value.s.ptr); goto next_pair;
            }
          */
          else if (pair->code == 370 && obj->fixedtype == DWG_TYPE_LAYER)
            {
              Dwg_Object_LAYER *layer = obj->tio.object->tio.LAYER;
              layer->linewt = dxf_find_lweight ((int16_t)pair->value.i);
              LOG_TRACE ("LAYER.linewt = %d\n", layer->linewt);
              layer->flag |= layer->linewt << 5;
              LOG_TRACE ("LAYER.flag = 0x%x [BS 70]\n", layer->flag);
              goto next_pair;
            }
          else if (pair->code == 410 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity")
                   && obj->tio.entity->ownerhandle
                   && obj->tio.entity->ownerhandle->absolute_ref)
            {
              /* The block record in group 330 already gives the layout. */
              goto next_pair;
            }
          else if (pair->code == 370 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity"))
            {
              BITCODE_RC linewt = dxf_find_lweight ((int16_t)pair->value.i);
              dwg_dynapi_common_set_value (_obj, "linewt", &linewt, 0);
              LOG_TRACE ("COMMON.linewt => %d [RC 370]\n", linewt);
              goto next_pair;
            }
          else if (pair->code == 48 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity"))
            {
              dwg_dynapi_common_set_value (_obj, "ltype_scale", &pair->value.d,
                                           0);
              LOG_TRACE ("COMMON.ltype_scale = %f [BD 48]\n", pair->value.d);
              goto next_pair;
            }
          else if (pair->code == 390 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity"))
            {
              BITCODE_BB flags = 3;
              BITCODE_H hdl = dwg_add_handleref (dwg, 5, pair->value.h, obj);
              dwg_dynapi_common_set_value (_obj, "plotstyle", &hdl, 0);
              dwg_dynapi_common_set_value (_obj, "plotstyle_flags", &flags, 0);
              LOG_TRACE ("COMMON.plotstyle => " FORMAT_REF " [H 390]\n",
                         ARGS_REF (hdl));
              goto next_pair;
            }
          // PlotStyleNameType enum, when the plot style is not ById (no 390
          // handle). 0 ByLayer, 1 ByBlock, 2 DictDefault, 3 ById. Maps 1:1
          // to the DWG plotstyle_flags BB.
          else if (pair->code == 380 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity"))
            {
              BITCODE_BB flags = (BITCODE_BB)(pair->value.i & 3);
              dwg_dynapi_common_set_value (_obj, "plotstyle_flags", &flags, 0);
              LOG_TRACE ("COMMON.plotstyle_flags = %u [BB 380]\n",
                         (unsigned)flags);
              goto next_pair;
            }
          else if (pair->code == 347 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity"))
            {
              BITCODE_BB flags = 3;
              BITCODE_H hdl = dwg_add_handleref (dwg, 5, pair->value.h, obj);
              dwg_dynapi_common_set_value (_obj, "material", &hdl, 0);
              dwg_dynapi_common_set_value (_obj, "material_flags", &flags, 0);
              LOG_TRACE ("COMMON.material => " FORMAT_REF " [H 390]\n",
                         ARGS_REF (hdl));
              goto next_pair;
            }
          else if (pair->code == 348 && obj->supertype == DWG_SUPERTYPE_ENTITY
                   && strEQc (subclass, "AcDbEntity"))
            {
              BITCODE_H hdl = dwg_add_handleref (dwg, 5, pair->value.h, obj);
              // FIXME: which of the 3 visualstyle types? full, face, or edge
              dwg_dynapi_common_set_value (_obj, "full_visualstyle", &hdl, 0);
              LOG_TRACE ("COMMON.full_visualstyle => " FORMAT_REF " [H 348]\n",
                         ARGS_REF (hdl));
              goto next_pair;
            }
          else if (pair->code == 73 && obj->fixedtype == DWG_TYPE_LTYPE)
            {
              Dwg_Object_LTYPE *lt = obj->tio.object->tio.LTYPE;
              // the count follows its array; the dashes are allocated
              // at it, so ignore a later 73
              if (lt->dashes || lt->numdashes)
                {
                  LOG_ERROR ("LTYPE.numdashes already set to %u",
                             (unsigned)lt->numdashes);
                  goto next_pair;
                }
              lt->numdashes = pair->value.i;
              LOG_TRACE ("LTYPE.numdashes = %d [RC 73]\n", lt->numdashes);
              goto next_pair;
            }
          else if (pair->code == 49 && obj->fixedtype == DWG_TYPE_LTYPE)
            {
              pair = add_LTYPE_dashes (obj, dat, pair);
              if (pair != NULL && pair->code == 0)
                return dxf_return_pair (pair);
              goto next_pair;
            }
          else if (pair->code == 71 && obj->fixedtype == DWG_TYPE_MLINESTYLE
                   && pair->value.i != 0)
            {
              pair = add_MLINESTYLE_lines (obj, dat, pair);
              if (pair != NULL && pair->code == 0)
                return dxf_return_pair (pair);
              goto next_pair;
            }
          else if (pair->code == 74 && obj->fixedtype == DWG_TYPE_VPORT)
            {
              Dwg_Object_VPORT *o = obj->tio.object->tio.VPORT;
              BITCODE_RC ucsicon = pair->value.i;
              if (ucsicon == 1) // 1 and 2 are swapped in DXF
                ucsicon = 2;
              else if (ucsicon == 2)
                ucsicon = 1;
              o->UCSICON = ucsicon;
              LOG_TRACE ("VPORT.UCSICON = %d [BB 74]\n", o->UCSICON);
              goto next_pair;
            }
          else if (pair->code == 65 && obj->fixedtype == DWG_TYPE_VPORT)
            {
              Dwg_Object_VPORT *o = obj->tio.object->tio.VPORT;
              o->UCSVP = pair->value.i;
              o->UCSFOLLOW = o->VIEWMODE & 4 ? 1 : 0;
              o->VIEWMODE |= o->UCSVP;
              LOG_TRACE ("VPORT.UCSVP = %d [B 65]\n", o->UCSVP);
              LOG_TRACE ("VPORT.UCSFOLLOW => %d [B 0] (calc)\n", o->UCSFOLLOW);
              LOG_TRACE ("VPORT.VIEWMODE => %d [4BITS 71] (calc)\n",
                         o->VIEWMODE);
              goto next_pair;
            }
          else if (pair->code == 90 && obj->fixedtype == DWG_TYPE_LWPOLYLINE)
            {
              pair = new_LWPOLYLINE (obj, dat, pair);
              if (pair != NULL && pair->code == 0)
                return dxf_return_pair (pair);
              goto next_pair;
            }
          else if (pair->code == 290 && dwg->header.from_version >= R_2013b
                   && strEQc (subclass, "AcDbModelerGeometry")
                   && dwg_obj_is_3dsolid (obj))
            {
              // since r2013 not acis_empty, the SAB is in ACDSDATA.
              // overridden by the revision_guid 2 below.
              Dwg_Entity__3DSOLID *o = obj->tio.entity->tio._3DSOLID;
              o->has_revision_guid = pair->value.i != 0;
              LOG_TRACE ("%s.has_revision_guid = %d [B 290]\n", obj->name,
                         o->has_revision_guid);
            }
          else if (pair->code == 350 && strEQc (subclass, "AcDb3dSolid")
                   && dwg_obj_is_3dsolid (obj))
            {
              Dwg_Entity__3DSOLID *o = obj->tio.entity->tio._3DSOLID;
              // 350 is a hard owner, the DWG stores code 3
              BITCODE_H hdl = dwg_add_handleref (dwg, 3, pair->value.h, obj);
              LOG_TRACE ("%s.history_id = " FORMAT_REF " [H 350]\n", obj->name,
                         ARGS_REF (hdl));
              o->history_id = hdl;
            }
          else if (obj->fixedtype == DWG_TYPE_MLINE)
            {
              int status = add_MLINE (obj, dat, pair, &j, &k, &l);
              if (status == 0)
                goto search_field;
              else if (status == 2)
                break;
            }
          else if (strEQc (name, "VERTEX_PFACE_FACE") && pair->code >= 71
                   && pair->code <= 74)
            {
              Dwg_Entity_VERTEX_PFACE_FACE *o
                  = (Dwg_Entity_VERTEX_PFACE_FACE *)_obj;
              j = pair->code - 71;
              o->vertind[j] = pair->value.i;
              LOG_TRACE ("VERTEX_PFACE_FACE.vertind[%d] = %d [BS %d]\n", j,
                         pair->value.i, pair->code);
            }
          // the AcDbSpline subclass of a HELIX, then its own AcDbHelix
          else if (obj->fixedtype == DWG_TYPE_HELIX
                   && strEQc (subclass, "AcDbSpline"))
            {
              if (pair->code == 210 || pair->code == 220 || pair->code == 230)
                break; // ignore extrusion in the dwg (planar only)
              if (add_HELIX_SPLINE (obj->tio.entity->tio.HELIX, dat, pair, &j,
                                    &flag, &spline_weight_idx))
                goto next_pair;
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_HELIX
                   && strEQc (subclass, "AcDbHelix")
                   && (pair->code == 90 || pair->code == 91
                       || (pair->code >= 10 && pair->code <= 12)
                       || (pair->code >= 40 && pair->code <= 42)
                       || pair->code == 280 || pair->code == 290))
            {
              Dwg_Entity_HELIX *o = obj->tio.entity->tio.HELIX;
              BITCODE_3BD *hpt = NULL;
              switch (pair->code)
                {
                case 90:
                  o->major_version = pair->value.u;
                  break;
                case 91:
                  o->maint_version = pair->value.u;
                  break;
                case 10:
                  hpt = &o->axis_base_pt;
                  break;
                case 11:
                  hpt = &o->start_pt;
                  break;
                case 12:
                  hpt = &o->axis_vector;
                  break;
                case 40:
                  o->radius = pair->value.d;
                  break;
                case 41:
                  o->turns = pair->value.d;
                  break;
                case 42:
                  o->turn_height = pair->value.d;
                  break;
                case 280:
                  o->constraint_type = (BITCODE_RC)pair->value.u;
                  break;
                case 290:
                  o->handedness = pair->value.i ? 1 : 0;
                  break;
                default:
                  break;
                }
              if (hpt)
                {
                  Dxf_Pair *failpair = NULL;
                  if (dxf_read_3BD_yz (dat, pair->code, hpt, pair, &failpair))
                    {
                      LOG_ERROR ("%s: Unexpected DXF code %d in the "
                                 "AcDbHelix point %d",
                                 name, failpair ? failpair->code : -1,
                                 pair->code);
                      dxf_free_pair (pair);
                      pair = failpair;
                      goto start_loop;
                    }
                  LOG_TRACE ("%s.pt = (%f, %f, %f) [3BD %d]\n", name, hpt->x,
                             hpt->y, hpt->z, pair->code);
                }
              else
                LOG_TRACE ("%s.AcDbHelix %d = %f\n", name, pair->code,
                           pair->value.d);
              goto next_pair;
            }
          else if (obj->fixedtype == DWG_TYPE_SPLINE)
            {
              if (pair->code == 210 || pair->code == 220 || pair->code == 230)
                break; // ignore extrusion in the dwg (planar only)
              if (add_SPLINE (obj->tio.entity->tio.SPLINE, dat, pair, &j,
                              &flag, &spline_weight_idx))
                goto next_pair;
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_MPOLYGON)
            {
              if (pair->code == 10 || pair->code == 20)
                break; // the x and y of the elevation point
              else if (pair->code == 91)
                {
                  pair = add_MPOLYGON (obj, dat, pair);
                  if (!pair) // an invalid list: drop the object
                    goto fail;
                  goto end_object_loop;
                }
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_HATCH)
            {
              if ((pair->code == 10 || pair->code == 20)
                  && pair->value.d == 0.0)
                break; // elevation
              else if (pair->code == 91 || pair->code == 78
                       || pair->code == 453)
                {
                  pair = add_HATCH (obj, dat, pair);
                  if (!pair || pair->code == 0) // end or unknown
                    return dxf_return_pair (pair);
                  goto search_field;
                }
              else
                goto search_field;
            }
          else if (is_textlike (obj))
            {
              BITCODE_RC dataflags;
              if (pair->code == 10 || pair->code == 20)
                goto search_field;
              else if (pair->code == 2
                       && (obj->fixedtype == DWG_TYPE_ATTRIB
                           || obj->fixedtype == DWG_TYPE_ATTDEF)
                       && !dwg_is_valid_tag (pair->value.s.ptr))
                {
                  /* Keep it. dwg_is_valid_tag() is stricter than AutoCAD,
                     which writes and reads tags such as "#", and the tag is
                     the attribute's name. */
                  LOG_WARN ("Unusual %s.tag %s (kept)\n", obj->name,
                            pair->value.s.ptr);
                  goto search_field;
                }
              else if (pair->code == 30 && pair->value.d == 0.0)
                {
                  dwg_dynapi_entity_value (_obj, obj->name, "dataflags",
                                           &dataflags, NULL);
                  dataflags |= 1;
                  LOG_TRACE ("%s.elevation 0.0 => dataflags = 0x%x\n",
                             obj->name, dataflags);
                  dwg_dynapi_entity_set_value (_obj, obj->name, "dataflags",
                                               &dataflags, 0);
                }
              else if (pair->code == 280 && obj->fixedtype == DWG_TYPE_ATTRIB
                       && strEQc (subclass, "AcDbAttribute"))
                {
                  Dwg_Entity_ATTRIB *attrib = (Dwg_Entity_ATTRIB *)_obj;
                  /* The version precedes the tag; the lock flag follows it. */
                  if (attrib->tag)
                    attrib->lock_position_flag = (BITCODE_B)pair->value.i;
                  else
                    attrib->is_locked_in_block = (BITCODE_RC)pair->value.i;
                  goto next_pair;
                }
              else if (pair->code == 71
                       && (obj->fixedtype == DWG_TYPE_ATTRIB
                           || obj->fixedtype == DWG_TYPE_ATTDEF)
                       && (strEQc (subclass, "AcDbAttributeDefinition")
                           || strEQc (subclass, "AcDbAttribute")))
                {
                  // 1=single line, 2=multi line attrib, 4=multi line attdef.
                  // Else 71 is the text generation of the AcDbText subclass.
                  BITCODE_RC mtext_type = (BITCODE_RC)pair->value.i;
                  LOG_TRACE ("%s.mtext_type = %d [RC 71]\n", obj->name,
                             mtext_type);
                  dwg_dynapi_entity_set_value (_obj, obj->name, "mtext_type",
                                               &mtext_type, 0);
                  goto next_pair;
                }
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_MESH)
            {
              if (pair->code == 91)
                {
                  pair = add_MESH (obj, dat, pair);
                  if (!pair || pair->code == 0) // end or unknown
                    return dxf_return_pair (pair);
                  goto search_field;
                }
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_MATERIAL)
            {
              // The colors, mappers and scalars start at any of their
              // codes, ODA omits the unused ones (ByBlock has only the 72).
              // name/description (1/2) fall through to the generic field
              // search.
              if (is_material_code (pair->code))
                {
                  pair = add_MATERIAL (obj, dat, pair);
                  if (!pair || pair->code == 0) // end or unknown
                    return dxf_return_pair (pair);
                  // reprocess the unconsumed pair from the top, so trailing
                  // xdata (>=1000) and handle codes are handled, not searched
                  goto start_loop;
                }
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_LAYOUTPRINTCONFIG
                   && pair->code == 93)
            {
              // the DXF has no class_version, AutoCAD writes 2
              Dwg_Entity_LAYOUTPRINTCONFIG *o
                  = obj->tio.entity->tio.LAYOUTPRINTCONFIG;
              o->class_version = 2;
              LOG_TRACE ("LAYOUTPRINTCONFIG.class_version = 2 [BS 0]\n");
              goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_SOLID_BACKGROUND
                   && pair->code == 90)
            {
              // the DXF has no class_version, AutoCAD/ODA writes 1
              Dwg_Object_SOLID_BACKGROUND *o
                  = obj->tio.object->tio.SOLID_BACKGROUND;
              o->class_version = 1;
              LOG_TRACE ("SOLID_BACKGROUND.class_version = 1 [BL 0]\n");
              goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_MLEADERSTYLE)
            {
              Dwg_Object_MLEADERSTYLE *o = obj->tio.object->tio.MLEADERSTYLE;
              if (pair->code == 47)
                o->block_scale.x = pair->value.d;
              else if (pair->code == 49)
                o->block_scale.y = pair->value.d;
              else if (pair->code == 140)
                {
                  o->block_scale.z = pair->value.d;
                  LOG_TRACE (
                      "MLEADERSTYLE.block_scale = (%f, %f, %f) [3BD 47]\n",
                      o->block_scale.x, o->block_scale.y, o->block_scale.z);
                }
              else if (pair->code == 297 && o->class_version < 2)
                {
                  LOG_TRACE ("MLEADERSTYLE.text_always_left = %d [B 297] => "
                             "class_version 2\n",
                             pair->value.i);
                  o->text_always_left = pair->value.i;
                  o->class_version = 2;
                }
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_MTEXT && pair->code == 46
                   && in_embedobj)
            {
              Dwg_Entity_MTEXT *o = obj->tio.entity->tio.MTEXT;
              if (!o->num_column_heights)
                o->num_column_heights = 1;
              if (!j)
                {
                  o->column_heights = (BITCODE_BD *)xcalloc (
                      o->num_column_heights, sizeof (BITCODE_BD));
                  if (!o->column_heights)
                    {
                      o->num_column_heights = 0;
                      goto invalid_dxf;
                    }
                }
              if (j < 0 || j >= (int)o->num_column_heights
                  || !o->column_heights)
                goto invalid_dxf;
              assert (j < (int)o->num_column_heights);
              o->column_heights[j] = pair->value.d;
              LOG_TRACE ("MTEXT.column_heights[%d] = %f [BD* 46]\n", j,
                         pair->value.d);
            }
          else if (obj->fixedtype == DWG_TYPE_GEODATA)
            {
              pair = add_GEODATA (obj, dat, pair);
              if (pair && pair->code != 0)
                goto search_field;
              else
                return dxf_return_pair (pair);
            }
          else if (pair->code == 300 && obj->fixedtype == DWG_TYPE_CELLSTYLEMAP
                   && strEQc (pair->value.s.ptr, "CELLSTYLE"))
            {
              Dwg_Object_CELLSTYLEMAP *o = obj->tio.object->tio.CELLSTYLEMAP;
              cur_cell++;
              if (cur_cell < 0 || cur_cell >= (int)o->num_cells)
                goto invalid_dxf;
            }
          else if (pair->code == 1 && pair->value.s.ptr
                   && strEQc (pair->value.s.ptr, "TABLEFORMAT_BEGIN")
                   && (obj->fixedtype == DWG_TYPE_CELLSTYLEMAP
                       || obj->fixedtype == DWG_TYPE_TABLE
                       || obj->fixedtype == DWG_TYPE_TABLESTYLE
                       || obj->fixedtype == DWG_TYPE_TABLECONTENT))
            {
              Dwg_CellStyle *csty = NULL;
              Dwg_TABLESTYLE_cellstyle *tbl_sty = NULL;
              char key[80] = "";
              if (obj->fixedtype == DWG_TYPE_CELLSTYLEMAP)
                {
                  Dwg_Object_CELLSTYLEMAP *o
                      = obj->tio.object->tio.CELLSTYLEMAP;
                  if (cur_cell < 0 || cur_cell >= (int)o->num_cells)
                    goto invalid_dxf;
                  if (cur_cell == 0 && !o->cells)
                    o->cells = (Dwg_TABLESTYLE_cellstyle *)xcalloc (
                        o->num_cells, sizeof (Dwg_TABLESTYLE_cellstyle));
                  if (!o->cells)
                    goto invalid_dxf;
                  tbl_sty = &o->cells[cur_cell];
                  sprintf (key, "cells[%d]", cur_cell);
                  csty = &tbl_sty->cellstyle;
                }
              else if (obj->fixedtype == DWG_TYPE_TABLESTYLE)
                {
                  // TODO ovr
                  Dwg_Object_TABLESTYLE *o = obj->tio.object->tio.TABLESTYLE;
                  tbl_sty = &o->sty;
                  csty = &o->sty.cellstyle;
                }
              if (csty)
                pair = add_CellStyle (obj, csty, &key[0], dat, pair);
              if (pair && pair->code != 0)
                {
                  if (tbl_sty && pair->code == 90)
                    {
                      tbl_sty->id = pair->value.u;
                      LOG_TRACE ("%s.%s.id = " FORMAT_BL " [BL %d]\n",
                                 obj->name, key, pair->value.u, pair->code);
                      dxf_free_pair (pair);
                      pair = dxf_read_pair (dat);
                    }
                  if (tbl_sty && pair && pair->code == 91)
                    {
                      tbl_sty->type = pair->value.u;
                      LOG_TRACE ("%s.%s.type = " FORMAT_BL " [BL %d]\n",
                                 obj->name, key, pair->value.u, pair->code);
                      dxf_free_pair (pair);
                      pair = dxf_read_pair (dat);
                    }
                  if (tbl_sty && pair && pair->code == 300)
                    {
                      free (tbl_sty->name); // a repeated TABLEFORMAT_BEGIN
                      tbl_sty->name = dxf_add_T (dwg, pair->value.s.ptr);
                      LOG_TRACE ("%s.%s.name = \"%s\" [BL %d]\n", obj->name,
                                 key, pair->value.s.ptr, pair->code);
                      dxf_free_pair (pair);
                      pair = dxf_read_pair (dat);
                    }
                  if (tbl_sty && pair && pair->code == 309
                      && strEQc (pair->value.s.ptr, "CELLSTYLE_END"))
                    goto next_pair;
                  else
                    goto search_field;
                }
              else
                return dxf_return_pair (pair);
            }
          else if (obj->fixedtype == DWG_TYPE_VPORT && pair->code == 41)
            {
              Dwg_Object_VPORT *o = obj->tio.object->tio.VPORT;
              o->aspect_ratio = pair->value.d;
              o->view_width = o->aspect_ratio * o->VIEWSIZE;
              LOG_TRACE ("VPORT.aspect_ratio = %f [BD 41]\n", o->aspect_ratio);
              LOG_TRACE ("VPORT.view_width = %f [BD 0]\n", o->view_width);
            }
          else if (strEQc (subclass, "AcDbShHistoryNode"))
            {
              // add_AcDbShHistoryNode (obj, _obj)
              Dwg_ACSH_HistoryNode *hn;
              const Dwg_DYNAPI_field *f1
                  = dwg_dynapi_entity_field (obj->name, "history_node");
              if (!f1)
                goto search_field;
              hn = (Dwg_ACSH_HistoryNode *)&((char *)_obj)[f1->offset];
              if (pair->code == 90)
                {
                  hn->major = pair->value.u;
                  LOG_TRACE ("%s.%s.%s = %u [BL %d]\n", name, "history_node",
                             "major", pair->value.u, pair->code);
                }
              else if (pair->code == 91)
                {
                  hn->minor = pair->value.u;
                  LOG_TRACE ("%s.%s.%s = %u [BL %d]\n", name, "history_node",
                             "minor", pair->value.u, pair->code);
                }
              else if (pair->code == 92)
                {
                  hn->step_id = pair->value.u;
                  LOG_TRACE ("%s.%s.%s = %u [BL %d]\n", name, "history_node",
                             "step_id", pair->value.u, pair->code);
                }
              else if (pair->code == 62)
                {
                hn_color:
                  hn->color.index = pair->value.l;
                  // the method of the index: ByLayer, ByBlock or ACI
                  if (pair->value.l == 256)
                    hn->color.method = 0xc0;
                  else if (pair->value.l == 0)
                    hn->color.method = 0xc1;
                  else if (pair->value.l > 0 && pair->value.l < 256)
                    hn->color.method = 0xc3;
                  hn->color.rgb
                      = ((BITCODE_BL)hn->color.method << 24)
                        | (hn->color.method == 0xc3 ? (BITCODE_BL)pair->value.l
                                                    : 0);
                  LOG_TRACE ("%s.%s.%s.index = %u [CMC %d]\n", name,
                             "history_node", "color", pair->value.u,
                             pair->code);
                }
              else if (pair->code == 420)
                {
                  // a true color follows its nearest index
                  hn->color.method = 0xc2;
                  hn->color.rgb = 0xc2000000 | (pair->value.u & 0xffffff);
                  LOG_TRACE ("%s.%s.%s.rgb = 0x%06x [CMC %d]\n", name,
                             "history_node", "color", hn->color.rgb,
                             pair->code);
                }
              else if (pair->code == 347)
                {
                  hn->material
                      = dwg_add_handleref (dwg, 5, pair->value.h, obj);
                  LOG_TRACE ("%s.%s.%s = " FORMAT_REF " [H %d]\n", name,
                             "history_node", "material",
                             ARGS_REF (hn->material), pair->code);
                }
              else if (hn && pair->code == 40) // VECTOR_N1
                {
                  hn->trans = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
                  if (!hn->trans)
                    {
                      dxf_free_pair (pair);
                      goto fail;
                    }
                  // BD* starting at 40-55
                  for (j = 0; j < 16; j++)
                    {
                      // the DXF has the codes 50-55 in degrees
                      hn->trans[j] = (j >= 10) ? deg2rad (pair->value.d)
                                               : pair->value.d;
                      LOG_TRACE ("%s.history_node.trans[%d] = %f [BD %d]\n",
                                 obj->name, j, pair->value.d, j + 40);
                      dxf_free_pair (pair);
                      pair = dxf_read_pair (dat);
                      if (!pair || pair->code == 0)
                        return dxf_return_pair (pair);
                      if (pair->code == 62)
                        goto hn_color;
                      if (pair->code != j + 41)
                        goto search_field;
                    }
                }
            }
          else if ((IS_ACSH_SWEEPLIKE (obj)
                    || obj->fixedtype == DWG_TYPE_ACSH_REVOLVE_CLASS)
                   && (strEQc (subclass, "AcDbShSweepBase")
                       || strEQc (subclass, "AcDbShRevolve"))
                   && (pair->code == 92 || pair->code == 93
                       || pair->code == 310
                       || (IS_ACSH_SWEEPLIKE (obj)
                           && (pair->code == 46 || pair->code == 47))
                       // the ACIS of a sweep or path entity which is no
                       // curve: its version, then the SAT
                       || (IS_ACSH_SWEEPLIKE (obj)
                           && ACSH_HAS_ACIS (ACSH_SWEEPLIKE (obj), acsh_path)
                           && (pair->code == 1
                               || (pair->code == 70
                                   && !ACSH_ACIS (ACSH_SWEEPLIKE (obj),
                                                  acsh_path, acis_version))))
                       || (pair->code == 90 && acsh_n90++ > 0)))
            {
              if (pair->code == 70) // the version of the ACIS
                {
                  ACSH_ACIS (ACSH_SWEEPLIKE (obj), acsh_path, acis_version)
                      = pair->value.i;
                  LOG_TRACE ("%s.%sacis_version = %d [BS 70]\n", name,
                             acsh_path ? "path_" : "", pair->value.i);
                  goto next_pair;
                }
              else if (pair->code == 1)
                {
                  pair = add_ACSH_acis (obj, dat, pair, acsh_path);
                  if (!pair || pair->code == 0)
                    goto end_object_loop;
                  goto start_loop;
                }
              if (pair->code == 46 || pair->code == 47)
                {
                  Dwg_Object_ACSH_SWEEP_CLASS *o = ACSH_SWEEPLIKE (obj);
                  BITCODE_BD **matrix = pair->code == 46
                                            ? &o->sweepentity_transform
                                            : &o->pathentity_transform;
                  const int m = pair->code == 46 ? 1 : 2;
                  if (!*matrix)
                    {
                      *matrix
                          = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
                      if (!*matrix)
                        goto invalid_dxf;
                    }
                  if (es_idx[m] < 16)
                    (*matrix)[es_idx[m]++] = pair->value.d;
                  goto next_pair;
                }
              // after the major (90) and minor (91): the method (92), the
              // size in bits (90) and the data (310) of the profiles
              if (pair->code == 92 || pair->code == 93)
                {
                  if (pair->code == 93)
                    acsh_path = 1;
                  dxf_acsh_sweep_bl (obj, pair->code, pair->value.u, name);
                  goto next_pair;
                }
              else if (pair->code == 90)
                {
                  // of the sweep entity, or after the 93 of the path entity
                  dxf_acsh_sweep_size (obj,
                                       IS_ACSH_SWEEPLIKE (obj) ? 1 + acsh_path
                                                               : acsh_n90 - 1,
                                       pair->value.u, name);
                  goto next_pair;
                }
              else
                {
                  size_t len = 0;
                  BITCODE_TF data
                      = dxf_read_binary_chunks (dat, &pair, 310, &len);
                  if (!data)
                    goto fail;
                  dxf_acsh_sweep_data (
                      obj, IS_ACSH_SWEEPLIKE (obj) ? acsh_path : surf_bin,
                      data, len, name);
                  surf_bin++;
                  if (!pair || pair->code == 0)
                    goto end_object_loop;
                  goto start_loop;
                }
            }
          else if (obj->fixedtype == DWG_TYPE_ACSH_BREP_CLASS
                   && strEQc (subclass, "AcDbShBrep"))
            {
              Dwg_Object_ACSH_BREP_CLASS *o
                  = obj->tio.object->tio.ACSH_BREP_CLASS;
              if (pair->code == 290)
                o->acis_empty = pair->value.i != 0;
              else if (pair->code == 70)
                o->version = pair->value.i;
              else if (pair->code == 90)
                o->major = (BITCODE_BL)pair->value.l;
              else if (pair->code == 91)
                o->minor = (BITCODE_BL)pair->value.l;
              else if (pair->code == 310 && !o->acis_data)
                {
                  size_t len = 0;
                  o->acis_data
                      = dxf_read_binary_chunks (dat, &pair, 310, &len);
                  if (!o->acis_data || len > UINT32_MAX)
                    {
                      dxf_free_pair (pair);
                      goto fail;
                    }
                  o->sab_size = (BITCODE_BL)len;
                  if (!pair || !pair->code)
                    goto end_object_loop;
                  goto start_loop;
                }
              else
                goto invalid_dxf;
            }
          else if (obj->fixedtype == DWG_TYPE_ASSOCASMBODYACTIONPARAM
                   && (pair->code == 160 || pair->code == 310
                       || pair->code == 290))
            {
              // the inline SAB: the size (160) and the data (310)
              Dwg_Object_ASSOCASMBODYACTIONPARAM *o
                  = obj->tio.object->tio.ASSOCASMBODYACTIONPARAM;
              if (pair->code == 290)
                {
                  o->acis_empty = pair->value.i != 0;
                  LOG_TRACE ("%s.acis_empty = %d [B 290]\n", name,
                             o->acis_empty);
                  goto next_pair;
                }
              else if (pair->code == 160)
                {
                  o->sab_size = (BITCODE_BL)pair->value.rll;
                  LOG_TRACE ("%s.sab_size = %u [BL 160]\n", name, o->sab_size);
                  goto next_pair;
                }
              else
                {
                  size_t len = 0;
                  free (o->acis_data);
                  o->acis_data
                      = dxf_read_binary_chunks (dat, &pair, 310, &len);
                  if (!o->acis_data || len > UINT32_MAX)
                    {
                      dxf_free_pair (pair);
                      goto fail;
                    }
                  o->sab_size = (BITCODE_BL)len;
                  o->version = 2;
                  LOG_TRACE ("%s.acis_data = %u bytes [310]\n", name,
                             o->sab_size);
                  if (!pair || !pair->code)
                    goto end_object_loop;
                  goto start_loop;
                }
            }
          else if (obj->fixedtype == DWG_TYPE_ACSH_LOFT_CLASS
                   && strEQc (subclass, "AcDbShLoft")
                   && (pair->code == 90 || pair->code == 91
                       || (pair->code >= 92 && pair->code <= 97)
                       || pair->code == 310))
            {
              Dwg_Object_ACSH_LOFT_CLASS *o
                  = obj->tio.object->tio.ACSH_LOFT_CLASS;
              // 96, 97 and the 310 after them are the guides
              const bool guide = loft_gidx >= 0;
              Dwg_ACSH_LOFT_profile *p = NULL;
              if (pair->code == 90 || pair->code == 91) // the constant 33, 29
                goto next_pair;
              if (pair->code == 92 || pair->code == 95)
                {
                  BITCODE_BL *pn
                      = pair->code == 92 ? &o->num_crosssects : &o->num_guides;
                  Dwg_ACSH_LOFT_profile **pp
                      = pair->code == 92 ? &o->crosssects : &o->guides;
                  if (pair->value.u > 65536)
                    goto invalid_dxf;
                  *pn = pair->value.u;
                  free (*pp);
                  *pp = pair->value.u ? (Dwg_ACSH_LOFT_profile *)xcalloc (
                                            pair->value.u,
                                            sizeof (Dwg_ACSH_LOFT_profile))
                                      : NULL;
                  if (pair->value.u && !*pp)
                    goto invalid_dxf;
                  LOG_TRACE ("%s.%s = %u [BL %d]\n", name,
                             pair->code == 92 ? "num_crosssects"
                                              : "num_guides",
                             pair->value.u, pair->code);
                  goto next_pair;
                }
              if (pair->code == 93)
                loft_idx++;
              else if (pair->code == 96)
                loft_gidx++;
              {
                const int pidx
                    = (pair->code == 96 || guide) ? loft_gidx : loft_idx;
                const BITCODE_BL n = (pair->code == 96 || guide)
                                         ? o->num_guides
                                         : o->num_crosssects;
                if (pidx < 0 || (BITCODE_BL)pidx >= n)
                  goto invalid_dxf;
                p = (pair->code == 96 || guide) ? &o->guides[pidx]
                                                : &o->crosssects[pidx];
              }
              if (pair->code == 93 || pair->code == 96)
                {
                  p->parent = o;
                  p->method = pair->value.u;
                  LOG_TRACE ("%s.%s[%d].method = %u [BL %d]\n", name,
                             guide || pair->code == 96 ? "guides"
                                                       : "crosssects",
                             guide || pair->code == 96 ? loft_gidx : loft_idx,
                             pair->value.u, pair->code);
                  goto next_pair;
                }
              else if (pair->code == 94 || pair->code == 97)
                {
                  // after its data the size must not claim more bits
                  // than the data holds
                  if (!p->data || pair->value.u < p->size)
                    p->size = pair->value.u;
                  LOG_TRACE ("%s.profile.size = %u [BL %d]\n", name, p->size,
                             pair->code);
                  goto next_pair;
                }
              else // 310
                {
                  size_t len = 0;
                  BITCODE_TF data
                      = dxf_read_binary_chunks (dat, &pair, 310, &len);
                  if (!data)
                    goto fail;
                  free (p->data);
                  p->data = data;
                  if (p->size > len * 8)
                    p->size = (BITCODE_BL)(len * 8);
                  LOG_TRACE ("%s.profile.data = TF %u bytes [310]\n", name,
                             (unsigned)len);
                  if (!pair || pair->code == 0)
                    goto end_object_loop;
                  goto start_loop;
                }
            }
          else if (dwg_obj_is_acsh (obj) && memBEGINc (subclass, "AcDbSh")
                   && (pair->code == 90 || pair->code == 91))
            {
              const char *_key = pair->code == 90 ? "major" : "minor";
              const Dwg_DYNAPI_field *f1
                  = dwg_dynapi_entity_field (obj->name, _key);
              if (!f1)
                goto search_field;
              dwg_dynapi_field_set_value (
                  dwg, _obj, f1, dxf_val (pair, f1->is_malloc ? 0 : f1->size),
                  0);
              LOG_TRACE ("%s.%s = %u [BL %d]\n", name, _key, pair->value.u,
                         pair->code);
            }
          else if (strEQc (subclass, "AcDbEvalExpr"))
            {
              pair = add_AcDbEvalExpr (obj, (char *)_obj, dat, pair);
              // success: the next subclass, or the next object
              if (pair && (pair->code == 100 || pair->code == 0))
                goto start_loop;
              else
                goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_DIMSTYLE && pair->code == 295)
            { // ODA has this documented as 205, netDXF as 294
              Dwg_Object_DIMSTYLE *o = obj->tio.object->tio.DIMSTYLE;
              o->DIMTXTDIRECTION = pair->value.i & 1;
              LOG_TRACE ("%s.DIMTXTDIRECTION = %u [B %d]\n", name,
                         pair->value.u, pair->code);
            }
          else if (obj->fixedtype == DWG_TYPE_LEADER
                   && (pair->code == 10 || pair->code == 20
                       || pair->code == 30))
            {
              Dwg_Entity_LEADER *o = obj->tio.entity->tio.LEADER;
              if (!j && pair->code == 10)
                {
                  o->points = (BITCODE_3BD *)xcalloc (o->num_points,
                                                      sizeof (BITCODE_3BD));
                  if (!o->points)
                    {
                      o->num_points = 0;
                      goto invalid_dxf;
                    }
                }
              if (j < 0 || j >= (int)o->num_points || !o->points)
                goto invalid_dxf;
              assert (j >= 0);
              assert (j < (int)o->num_points);
              assert (o->points);

              if (pair->code == 10)
                o->points[j].x = pair->value.d;
              else if (pair->code == 20)
                o->points[j].y = pair->value.d;
              else if (pair->code == 30)
                {
                  o->points[j].z = pair->value.d;
                  LOG_TRACE ("LEADER.points[%d] = (%f, %f, %f) [3BD* 10]\n", j,
                             o->points[j].x, o->points[j].y, o->points[j].z);
                  j++;
                }
            }
          else if (pair->code == 71
                   && strEQc (subclass, "AcDbSectionViewStyle"))
            {
              /* These helpers read their own pairs via FIELD_* macros and
                 never consume the caller's pair; free it first. */
              dxf_free_pair (pair);
              pair = add_AcDbSectionViewStyle (obj, dat);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 71 && strEQc (subclass, "AcDbDetailViewStyle")
                   && obj->fixedtype == DWG_TYPE_DETAILVIEWSTYLE)
            {
              dxf_free_pair (pair);
              pair = add_AcDbDetailViewStyle (obj, dat);
              if (pair && pair->code == 100) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 300 && strEQc (subclass, "AcDbBlockElement"))
            {
              pair = add_AcDbBlockElement (obj, (char *)_obj, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 91 && strEQc (subclass, "AcDbBlockGrip"))
            {
              pair = add_AcDbBlockGrip (obj, (char *)_obj, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 93
                   && strEQc (subclass, "AcDbBlockVisibilityParameter"))
            {
              pair = add_AcDbBlockVisibilityParameter (
                  obj, (Dwg_Object_BLOCKVISIBILITYPARAMETER *)_obj, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 307
                   && strEQc (subclass, "AcDbBlockLinearConstraintParameter"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKALIGNEDCONSTRAINTPARAMETER *)_obj)
                         ->value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 307
                   && strEQc (obj->name, "BLOCKLINEARPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKLINEARPARAMETER *)_obj)->value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 307
                   && strEQc (obj->name, "BLOCKROTATIONPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKROTATIONPARAMETER *)_obj)
                         ->angle_value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 307
                   && strEQc (obj->name, "BLOCKANGULARCONSTRAINTPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKANGULARCONSTRAINTPARAMETER *)_obj)
                         ->value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 307
                   && strEQc (obj->name, "BLOCKDIAMETRICCONSTRAINTPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKDIAMETRICCONSTRAINTPARAMETER *)_obj)
                         ->value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 307
                   && strEQc (obj->name, "BLOCKRADIALCONSTRAINTPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKRADIALCONSTRAINTPARAMETER *)_obj)
                         ->value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 309 && strEQc (obj->name, "BLOCKXYPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKXYPARAMETER *)_obj)->y_value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 309
                   && strEQc (obj->name, "BLOCKPOLARPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKPOLARPARAMETER *)_obj)
                         ->distance_value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 410 && strEQc (obj->name, "BLOCKXYPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKXYPARAMETER *)_obj)->x_value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 410
                   && strEQc (obj->name, "BLOCKPOLARPARAMETER"))
            {
              Dwg_BLOCKPARAMVALUESET *value_set
                  = &((Dwg_Object_BLOCKPOLARPARAMETER *)_obj)->angle_value_set;
              pair = add_AcDbBlockParamValueSet (obj, value_set, dat, pair);
              if (!pair) // success
                goto start_loop;
              else
                goto search_field;
            }
          else if (pair->code == 8 && obj->fixedtype == DWG_TYPE_LAYER_FILTER
                   && strEQc (subclass, "AcDbLayerFilter"))
            {
              // num_names
              Dwg_Object_LAYER_FILTER *o = obj->tio.object->tio.LAYER_FILTER;
              if (!o->names)
                {
                  o->names = (BITCODE_T *)xcalloc (1, sizeof (BITCODE_T));
                  j = 0;
                }
              else
                o->names = (BITCODE_T *)realloc (
                    o->names, (o->num_names + 1) * sizeof (BITCODE_T));
              if (!o->names || j < 0 || j >= (int)o->num_names)
                goto invalid_dxf;
              assert (j >= 0 && j < (int)o->num_names && o->names);
              o->names[j] = dxf_add_T (dwg, pair->value.s.ptr);
              LOG_TRACE ("%s.%s[%d] = %s [%s %d]\n", name, "names", j,
                         pair->value.s.ptr, "T", pair->code);
              j++;
              o->num_names = j;
              goto next_pair;
            }
          else if (strEQc (subclass, "AcDbDimensionObjectContextData")
                   && (obj->fixedtype == DWG_TYPE_ALDIMOBJECTCONTEXTDATA
                       || obj->fixedtype == DWG_TYPE_ANGDIMOBJECTCONTEXTDATA
                       || obj->fixedtype == DWG_TYPE_DMDIMOBJECTCONTEXTDATA
                       || obj->fixedtype == DWG_TYPE_ORDDIMOBJECTCONTEXTDATA
                       || obj->fixedtype == DWG_TYPE_RADIMOBJECTCONTEXTDATA
                       || obj->fixedtype == DWG_TYPE_RADIMLGOBJECTCONTEXTDATA))
            {
              // the Dwg_OCD_Dimension body is invisible to the generic
              // dynapi search; its 70 (dimatfit) is not the class_version
              if (dxf_set_ocd_dimension (obj, pair))
                {
                  LOG_TRACE ("%s.dimension.%d = %ld\n", obj->name, pair->code,
                             pair->value.l);
                  goto next_pair;
                }
              goto search_field;
            }
          else if (obj->fixedtype == DWG_TYPE_LEADEROBJECTCONTEXTDATA
                   && strEQc (subclass, "AcDbAnnotScaleObjectContextData")
                   && (pair->code == 70 || pair->code == 10 || pair->code == 20
                       || pair->code == 30 || pair->code == 11
                       || pair->code == 21 || pair->code == 31
                       || pair->code == 12 || pair->code == 22
                       || pair->code == 32 || pair->code == 13
                       || pair->code == 23 || pair->code == 33
                       || pair->code == 290))
            {
              // the body fields are invisible to the generic dynapi search;
              // the body 70 (num_points) is not the class_version
              if (dxf_set_leader_context (obj, dat, pair, &leader_pt_idx))
                {
                  LOG_TRACE ("%s.%d\n", obj->name, pair->code);
                  goto next_pair;
                }
              goto search_field;
            }
          else if (pair->code == 70
                   && (obj->fixedtype == DWG_TYPE_MTEXTOBJECTCONTEXTDATA
                       || obj->fixedtype == DWG_TYPE_TEXTOBJECTCONTEXTDATA
                       || obj->fixedtype
                              == DWG_TYPE_MTEXTATTRIBUTEOBJECTCONTEXTDATA)
                   && !strEQc (subclass, "AcDbObjectContextData"))
            {
              // the body 70 (attachment / horizontal_mode)
              // is not the class_version of AcDbObjectContextData
              if (dxf_set_context_70 (obj, pair))
                {
                  LOG_TRACE ("%s body 70 = %ld\n", obj->name, pair->value.l);
                  goto next_pair;
                }
              goto search_field;
            }
          else if (pair->code == 46
                   && obj->fixedtype == DWG_TYPE_MTEXTOBJECTCONTEXTDATA)
            {
              // the 72 count precedes the 46 column heights
              Dwg_Object_MTEXTOBJECTCONTEXTDATA *o
                  = obj->tio.object->tio.MTEXTOBJECTCONTEXTDATA;
              if (o->num_column_heights > 0 && !o->column_heights)
                o->column_heights = (BITCODE_BD *)xcalloc (
                    o->num_column_heights, sizeof (BITCODE_BD));
              if (o->column_heights && column_idx < o->num_column_heights)
                {
                  o->column_heights[column_idx++] = pair->value.d;
                  LOG_TRACE ("%s.column_heights[%ld] = %g [BD 46]\n",
                             obj->name, (long)column_idx - 1, pair->value.d);
                }
              goto next_pair;
            }
          else if (pair->code == 92 && obj->fixedtype == DWG_TYPE_DATATABLE
                   && (strEQc (subclass, "AcDbDataTable")
                       || strEQc (subclass, "ACDBDATATABLE")))
            {
              pair = add_AcDbDataTable (obj, dat, pair);
              if (pair && pair->code != 0)
                goto search_field;
              else
                return dxf_return_pair (pair);
            }
          else if (obj->fixedtype == DWG_TYPE_MTEXTATTRIBUTEOBJECTCONTEXTDATA
                   && pair->code == 290
                   && (strEQc (subclass, "AcDbAnnotScaleObjectContextData")
                       || strEQc (subclass,
                                  "AcDbMTextAttributeObjectContextData")))
            {
              // not the is_default 290 of AcDbObjectContextData. ODA writes
              // it in AcDbAnnotScaleObjectContextData, without the
              // AcDbMTextAttributeObjectContextData marker of older DXFs.
              obj->tio.object->tio.MTEXTATTRIBUTEOBJECTCONTEXTDATA
                  ->enable_context = pair->value.i;
              LOG_TRACE ("%s.enable_context = %d [B 290]\n", name,
                         pair->value.i);
              goto next_pair;
            }
          else if (pair->code == 171 && strEQc (subclass, "AcDbTable"))
            {
              pair = add_AcDbTableCells (obj, dat, pair);
              if (pair && pair->code != 0)
                goto search_field;
              else
                return dxf_return_pair (pair);
            }
          else if (obj->fixedtype == DWG_TYPE_LOFTEDSURFACE
                   && strEQc (subclass, "AcDbLoftedSurface")
                   && (pair->code == 90 || pair->code == 310
                       || pair->code == 70 || pair->code == 40
                       || (pair->code >= 290 && pair->code <= 297)))
            {
              // The profiles: the class version, the size in bits and the
              // data. The DXF does not tell the cross sections from the
              // guide curves: all are cross sections.
              // The dynapi cannot tell the 70, 290-297 and the matrix 40
              // from the ones of the 3DSOLID.
              Dwg_Entity_LOFTEDSURFACE *_o
                  = obj->tio.entity->tio.LOFTEDSURFACE;
              Dwg_LOFTEDSURFACE_Profile *prof
                  = _o->num_cross_sections
                        ? &_o->cross_sections[_o->num_cross_sections - 1]
                        : NULL;
              if (pair->code == 70)
                {
                  _o->plane_normal_lofting_type = pair->value.u;
                  LOG_TRACE ("%s.plane_normal_lofting_type = %u [BL 70]\n",
                             name, _o->plane_normal_lofting_type);
                  goto next_pair;
                }
              else if (pair->code >= 290 && pair->code <= 297)
                {
                  BITCODE_B *flags[8] = { &_o->arc_length_parameterization,
                                          &_o->no_twist,
                                          &_o->align_direction,
                                          &_o->simple_surfaces,
                                          &_o->closed_surfaces,
                                          &_o->solid,
                                          &_o->ruled_surface,
                                          &_o->virtual_guide };
                  *flags[pair->code - 290] = pair->value.i ? 1 : 0;
                  LOG_TRACE ("%s.flag%d = %d [B %d]\n", name, pair->code,
                             pair->value.i, pair->code);
                  goto next_pair;
                }
              else if (pair->code == 40)
                {
                  if (!_o->loft_entity_transmatrix)
                    {
                      _o->loft_entity_transmatrix
                          = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
                      if (!_o->loft_entity_transmatrix)
                        goto invalid_dxf;
                    }
                  if (es_idx[0] < 16)
                    {
                      _o->loft_entity_transmatrix[es_idx[0]] = pair->value.d;
                      LOG_TRACE ("%s.loft_entity_transmatrix[%d] = %f [BD "
                                 "40]\n",
                                 name, es_idx[0], pair->value.d);
                      es_idx[0]++;
                    }
                  goto next_pair;
                }
              if (pair->code == 90 && (loft_srf & 1) == 0)
                {
                  Dwg_LOFTEDSURFACE_Profile *p;
                  if (_o->num_cross_sections >= 5000)
                    goto next_pair;
                  p = (Dwg_LOFTEDSURFACE_Profile *)realloc (
                      _o->cross_sections,
                      (_o->num_cross_sections + 1)
                          * sizeof (Dwg_LOFTEDSURFACE_Profile));
                  if (!p)
                    goto fail;
                  _o->cross_sections = p;
                  prof = &p[_o->num_cross_sections++];
                  memset (prof, 0, sizeof (Dwg_LOFTEDSURFACE_Profile));
                  prof->parent = _o;
                  prof->class_version = pair->value.u;
                  LOG_TRACE ("%s.cross_sections[%u].class_version = %u [BL "
                             "90]\n",
                             name, _o->num_cross_sections - 1,
                             prof->class_version);
                  loft_srf++;
                  goto next_pair;
                }
              else if (pair->code == 90 && prof)
                {
                  prof->data_size = pair->value.u;
                  LOG_TRACE ("%s.cross_sections[%u].data_size = %u [BL 90]\n",
                             name, _o->num_cross_sections - 1,
                             prof->data_size);
                  loft_srf++;
                  goto next_pair;
                }
              else if (pair->code == 310)
                {
                  size_t len = 0;
                  BITCODE_TF data
                      = dxf_read_binary_chunks (dat, &pair, 310, &len);
                  if (!data)
                    goto fail;
                  if (prof)
                    {
                      free (prof->data);
                      prof->data = data;
                      // never claim more bits than the data holds
                      if (prof->data_size > len * 8)
                        prof->data_size = (BITCODE_BL)(len * 8);
                      LOG_TRACE ("%s.cross_sections[%u].data = TF %u bytes "
                                 "[310]\n",
                                 name, _o->num_cross_sections - 1,
                                 (unsigned)len);
                    }
                  else
                    free (data);
                  if (!pair || pair->code == 0)
                    goto end_object_loop;
                  goto start_loop;
                }
              goto next_pair;
            }
          else if (is_sweep_surface_subclass (obj, subclass)
                   && (pair->code == 90 || pair->code == 310
                       || pair->code == 70 || pair->code == 71
                       || pair->code == 40 || pair->code == 41
                       || pair->code == 46 || pair->code == 47
                       || (pair->code == 42
                           && obj->fixedtype == DWG_TYPE_REVOLVEDSURFACE)))
            {
              // The dynapi cannot tell these apart: the first 90 is the class
              // version, the next its size in bits (the sweep profile, then
              // for SWEPTSURFACE also the path profile), the 310 chunks the
              // data. 70 and 71 are the sweep options (71 is also the
              // u_isolines of AcDbSurface), and the transformation matrices
              // are all BD* with the codes 40, 41, 46 and 47 (REVOLVEDSURFACE:
              // 42).
              if (pair->code == 90)
                {
                  dxf_surface_size (obj, k++, pair->value.u, name);
                  goto next_pair;
                }
              else if (pair->code == 70 || pair->code == 71)
                {
                  dxf_sweep_flags (obj, pair->code, pair->value.i, name);
                  goto next_pair;
                }
              else if (pair->code == 310)
                {
                  size_t len = 0;
                  BITCODE_TF data
                      = dxf_read_binary_chunks (dat, &pair, 310, &len);
                  if (!data)
                    goto fail;
                  dxf_surface_data (obj, surf_bin++, data, len, name);
                  if (!pair || pair->code == 0)
                    goto end_object_loop;
                  goto start_loop;
                }
              else // the matrices 40, 41, 42, 46, 47: 16 BD each
                {
                  const int m = pair->code == 40   ? 0
                                : pair->code == 46 ? 1
                                : pair->code == 47 ? 2
                                : pair->code == 41 ? 3
                                                   : 4;
                  BITCODE_BD **matrix = sweep_surface_matrix (obj, pair->code);
                  if (!matrix)
                    goto search_field;
                  if (!*matrix)
                    {
                      *matrix
                          = (BITCODE_BD *)xcalloc (16, sizeof (BITCODE_BD));
                      if (!*matrix)
                        goto invalid_dxf;
                    }
                  if (es_idx[m] < 16)
                    {
                      (*matrix)[es_idx[m]] = pair->value.d;
                      LOG_TRACE ("%s.matrix%d[%d] = %f [BD %d]\n", name, m,
                                 es_idx[m], pair->value.d, pair->code);
                      es_idx[m]++;
                    }
                  goto next_pair;
                }
            }
          else if (obj->fixedtype == DWG_TYPE_VIEWREPSOURCEMGR
                   && pair->code == 350)
            {
              // the model space source comes before the count
              Dwg_Object_VIEWREPSOURCEMGR *o
                  = obj->tio.object->tio.VIEWREPSOURCEMGR;
              BITCODE_H ref
                  = dwg_add_handleref (obj->parent, 2, pair->value.h, obj);
              if (o->has_model_space_source && !o->model_space_source_id
                  && !o->num_inventor_source_ids)
                {
                  o->model_space_source_id = ref;
                  LOG_TRACE ("%s.model_space_source_id = " FORMAT_REF
                             " [H %d]\n",
                             name, ARGS_REF (ref), pair->code);
                }
              else
                {
                  BITCODE_BL idx = 0;
                  if (!o->inventor_source_ids && o->num_inventor_source_ids)
                    o->inventor_source_ids = (BITCODE_H *)calloc (
                        o->num_inventor_source_ids, sizeof (BITCODE_H));
                  if (!o->inventor_source_ids)
                    goto next_pair;
                  while (idx < o->num_inventor_source_ids
                         && o->inventor_source_ids[idx])
                    idx++;
                  if (idx < o->num_inventor_source_ids)
                    {
                      o->inventor_source_ids[idx] = ref;
                      LOG_TRACE ("%s.inventor_source_ids[%u] = " FORMAT_REF
                                 " [H* %d]\n",
                                 name, (unsigned)idx, ARGS_REF (ref),
                                 pair->code);
                    }
                }
              goto next_pair;
            }
          else
          search_field:
            { // search all specific fields and common fields for the DXF
              const Dwg_DYNAPI_field *f, *only_f = NULL;
              const Dwg_DYNAPI_field *fields
                  = dwg_dynapi_entity_fields (obj->name);
              if (!pair || pair->code == 0)
                break;
              if (!fields)
                {
                  LOG_ERROR ("Illegal object name %s, no dynapi fields",
                             obj->name);
                  break;
                }
              if (dxf_fields_in_order (obj->fixedtype))
                only_f = dxf_next_field_in_order (fields, pair->code,
                                                  &last_field_offset);
              for (f = &fields[0]; f->name; f++)
                {
                  if (only_f && f != only_f)
                    continue;
                  LOG_INSANE ("-%s.%s [%d %s] vs %d\n", obj->name, f->name,
                              f->dxf, f->type, pair->code);
                  // VECTORs. need to be malloced, and treated specially
                  if (pair->code != 3 && f->is_malloc && !f->is_string
                      && strNE (f->name, "parent")) // parent set in NEW_OBJECT
                    {
                      const Dwg_DYNAPI_field *num_f;

                      // FIELD_2RD_VECTOR (clip_verts, num_clip_verts, 11|14);
                      if ((pair->code == 91 || pair->code == 70)
                          && strEQc (f->name, "num_clip_verts"))
                        {
                          BITCODE_2RD *clip_verts;
                          BITCODE_BL num_clip_verts = pair->value.u;
                          if (pair->code == 91)
                            dwg_dynapi_entity_set_value (
                                _obj, obj->name, f->name, &num_clip_verts, 0);
                          else
                            {
                              BITCODE_BS num = pair->value.i; // 70
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, &num, 0);
                            }
                          dwg_dynapi_entity_value (_obj, obj->name,
                                                   "clip_verts", &clip_verts,
                                                   NULL);
                          clip_verts = (BITCODE_2RD *)realloc (
                              clip_verts,
                              num_clip_verts * sizeof (BITCODE_2RD));
                          if (!clip_verts)
                            goto invalid_dxf;
                          dwg_dynapi_entity_set_value (
                              _obj, obj->name, f->name, &clip_verts, 0);
                          LOG_TRACE ("%s.num_clip_verts = %d [%s %d]\n", name,
                                     num_clip_verts, f->type, pair->code);
                        }
                      else if (pair->code >= 10 && pair->code <= 24
                               && strEQc (f->name, "clip_verts")) // 11 or 14
                        {
                          BITCODE_BL num_clip_verts = 0;
                          BITCODE_2RD *clip_verts;
                          // 11 has no explicit DXF count, so keep using the
                          // entity state accumulated from previous 11/21
                          // pairs. 14/24 still relies on a count field set
                          // earlier.
                          dwg_dynapi_entity_value (_obj, obj->name,
                                                   "num_clip_verts",
                                                   &num_clip_verts, NULL);
                          LOG_INSANE ("%s.num_clip_verts = %d, j = %d\n", name,
                                      num_clip_verts, j);
                          dwg_dynapi_entity_value (_obj, obj->name,
                                                   "clip_verts", &clip_verts,
                                                   NULL);
                          // assert (j == 0 || j < (int)num_clip_verts);
                          if (pair->code < 20)
                            {
                              // Underlays do not emit a separate DXF count
                              // before their 11/21 clip polygon pairs.
                              if ((pair->code == 11 || pair->code == 14)
                                  && j >= (int)num_clip_verts)
                                {
                                  num_clip_verts = j + 1;
                                  dwg_dynapi_entity_set_value (
                                      _obj, obj->name, "num_clip_verts",
                                      &num_clip_verts, 0);
                                }

                              // no need to realloc
                              if (!j && pair->code == 14)
                                {
                                  clip_verts = (BITCODE_2RD *)xcalloc (
                                      num_clip_verts, sizeof (BITCODE_2RD));
                                  if (!clip_verts)
                                    goto invalid_dxf;
                                  dwg_dynapi_entity_set_value (_obj, obj->name,
                                                               f->name,
                                                               &clip_verts, 0);
                                }
                              else if (pair->code == 11 || pair->code == 14)
                                {
                                  clip_verts = (BITCODE_2RD *)realloc (
                                      clip_verts,
                                      num_clip_verts * sizeof (BITCODE_2RD));
                                  if (!clip_verts)
                                    goto invalid_dxf;
                                  memset (&clip_verts[j], 0,
                                          sizeof (BITCODE_2RD));
                                  dwg_dynapi_entity_set_value (_obj, obj->name,
                                                               f->name,
                                                               &clip_verts, 0);
                                }
                              if (j >= 0 && j < (int)num_clip_verts
                                  && clip_verts)
                                clip_verts[j].x = pair->value.d;
                            }
                          else if (pair->code < 30)
                            {
                              if (!clip_verts)
                                {
                                  if (num_clip_verts > 0)
                                    {
                                      clip_verts = (BITCODE_2RD *)xcalloc (
                                          num_clip_verts,
                                          sizeof (BITCODE_2RD));
                                      if (!clip_verts)
                                        goto invalid_dxf;
                                      dwg_dynapi_entity_set_value (
                                          _obj, obj->name, f->name,
                                          &clip_verts, 0);
                                    }
                                }
                              if (j >= 0 && j < (int)num_clip_verts
                                  && clip_verts)
                                {
                                  clip_verts[j].y = pair->value.d;
                                  LOG_TRACE (
                                      "%s.%s[%d] = (%f, %f) [2RD* %d]\n", name,
                                      "clip_verts", j, clip_verts[j].x,
                                      clip_verts[j].y, pair->code - 10);
                                  j++;
                                }
                            }
                          goto next_pair;
                        }
                      // point vectors with known num_field (not 210)
                      else if ((*f->type == '2' || *f->type == '3')
                               && (f->type[2] == 'D'
                                   || strEQc (&f->type[1], "DPOINT*"))
                               && pair->code >= 10 && pair->code <= 34
                               && (num_f = find_numfield (fields, f->name)))
                        {
                          // how many points
                          long size = get_numfield_value (_obj, num_f);
                          double *pts;
                          int is2d = *f->type == '2';
                          if (!size)
                            {
                              LOG_TRACE ("Ignore empty %s.%s VECTOR [%s %d]\n",
                                         name, f->name, f->type, pair->code);
                              goto next_pair;
                            }
                          else if (j == 0 && pair->code < 20)
                            {
                              /* a repeated first point restarts the vector */
                              double *old = NULL;
                              (void)dwg_dynapi_entity_value (
                                  _obj, obj->name, f->name, &old, NULL);
                              pts = (double *)xcalloc (size, is2d ? 16 : 24);
                              if (!pts)
                                {
                                  dxf_free_pair (pair);
                                  goto fail;
                                }
                              LOG_TRACE ("%s.%s size: %ld\n", name, f->name,
                                         size);
                              pts[0] = pair->value.d;
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, &pts, 0);
                              free (old);
                            }
                          else if (j >= 0 && j < size)
                            {
                              int _i = is2d ? j * 2 : j * 3;
                              dwg_dynapi_entity_value (_obj, obj->name,
                                                       f->name, &pts, NULL);
                              if (pair->code < 20 && pts != NULL)
                                {
                                  // first point .x already set above, skip
                                  if (j > 0)
                                    pts[_i] = pair->value.d;
                                }
                              else if (pair->code < 30 && pts != NULL)
                                {
                                  if (is2d)
                                    LOG_TRACE (
                                        "%s.%s[%d] = (%f, %f) [%s %d]\n", name,
                                        f->name, j, pts[_i], pair->value.d,
                                        f->type, pair->code);
                                  pts[_i + 1] = pair->value.d;
                                  if (is2d)
                                    {
                                      j++;
                                      if (j == size)
                                        j = 0;
                                    }
                                }
                              else if (*f->type == '3' && pts)
                                {
                                  LOG_TRACE (
                                      "%s.%s[%d] = (%f, %f, %f) [%s %d]\n",
                                      name, f->name, j, pts[_i], pts[_i + 1],
                                      pair->value.d, f->type, pair->code);
                                  pts[_i + 2] = pair->value.d;
                                  j++;
                                  if (j == size)
                                    j = 0; // restart
                                }
                            }
                          else if (j > size)
                            LOG_ERROR ("%s.%s overflow %d > %ld", name,
                                       num_f->name, j, size);
                          goto next_pair;
                        }
                      // FIELD_VECTOR BITCODE_BD* (one value per code), e.g.
                      // TABLE row_heights/col_widths (141/142); count via the
                      // num field (num_rows/num_cols).
                      else if (strEQc (f->type, "BD*")
                               && (num_f = find_numfield (fields, f->name))
                               && f->dxf == pair->code)
                        {
                          BITCODE_BD *vals = NULL;
                          long size = get_numfield_value (_obj, num_f);
                          if (size <= 0 || size > 0x100000)
                            {
                              LOG_TRACE ("Ignore empty %s.%s VECTOR [%s %d]",
                                         name, f->name, f->type, pair->code);
                              goto next_pair;
                            }
                          dwg_dynapi_entity_value (_obj, obj->name, f->name,
                                                   &vals, NULL);
                          if (!vals)
                            {
                              // j is shared by all vectors of the object:
                              // after a vector of one value, or an
                              // incomplete one, it was not reset.
                              j = 0;
                              vals = (BITCODE_BD *)xcalloc (
                                  size, sizeof (BITCODE_BD));
                              if (!vals)
                                {
                                  dxf_free_pair (pair);
                                  goto fail;
                                }
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, &vals, 0);
                            }
                          if (j < size)
                            {
                              vals[j] = pair->value.d;
                              LOG_TRACE ("%s.%s[%d] = %f [%s %d]\n", name,
                                         f->name, j, pair->value.d, f->type,
                                         pair->code);
                              if (++j == size)
                                j = 0; // restart for the next BD* vector
                            }
                          else if (j > size)
                            LOG_ERROR ("%s.%s overflow %d > %ld", name,
                                       num_f->name, j, size);
                          goto next_pair;
                        }
                      // FIELD_VECTOR BITCODE_BL* (one value per code), e.g.
                      // ACSH_FILLET_CLASS.edges (94), counted by num_edges
                      else if (strEQc (f->type, "BL*")
                               && (num_f = find_numfield (fields, f->name))
                               && f->dxf == pair->code)
                        {
                          BITCODE_BL *vals = NULL;
                          long size = get_numfield_value (_obj, num_f);
                          if (size <= 0 || size > 0x100000)
                            {
                              LOG_TRACE ("Ignore empty %s.%s VECTOR [%s %d]",
                                         name, f->name, f->type, pair->code);
                              goto next_pair;
                            }
                          if (j == 0)
                            {
                              vals = (BITCODE_BL *)xcalloc (
                                  size, sizeof (BITCODE_BL));
                              if (!vals)
                                {
                                  dxf_free_pair (pair);
                                  goto fail;
                                }
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, &vals, 0);
                            }
                          else
                            dwg_dynapi_entity_value (_obj, obj->name, f->name,
                                                     &vals, NULL);
                          if (vals && j < size)
                            {
                              vals[j] = pair->value.u;
                              LOG_TRACE ("%s.%s[%d] = %u [%s %d]\n", name,
                                         f->name, j, pair->value.u, f->type,
                                         pair->code);
                              if (++j == size)
                                j = 0; // restart for the next BL* vector
                            }
                          goto next_pair;
                        }
                      // HANDLE_VECTOR BITCODE_H* (one handle per code),
                      // counted by its num field, e.g.
                      // SYMODELSPACEVIEWSELSET.selected_obj_ids (330)
                      else if (only_f && strEQc (f->type, "H*")
                               && (num_f = find_numfield (fields, f->name))
                               && f->dxf == pair->code)
                        {
                          BITCODE_H *hdls = NULL;
                          long size = get_numfield_value (_obj, num_f);
                          if (size <= 0 || size > 0x100000)
                            {
                              LOG_TRACE ("Ignore empty %s.%s VECTOR [%s %d]",
                                         name, f->name, f->type, pair->code);
                              goto next_pair;
                            }
                          dwg_dynapi_entity_value (_obj, obj->name, f->name,
                                                   &hdls, NULL);
                          if (!hdls)
                            {
                              j = 0;
                              hdls = (BITCODE_H *)xcalloc (size,
                                                           sizeof (BITCODE_H));
                              if (!hdls)
                                {
                                  dxf_free_pair (pair);
                                  goto fail;
                                }
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, &hdls, 0);
                            }
                          if (j < size)
                            {
                              hdls[j] = dwg_add_handleref (
                                  dwg,
                                  dxf_field_hdl_code (obj, name, f->name,
                                                      pair->code),
                                  pair->value.h, obj);
                              LOG_TRACE ("%s.%s[%d] = " FORMAT_REF
                                         " [%s %d]\n",
                                         name, f->name, j, ARGS_REF (hdls[j]),
                                         f->type, pair->code);
                              if (++j == size)
                                j = 0;
                            }
                          goto next_pair;
                        }
                      else if (f->dxf == pair->code && strEQc (f->type, "TF")
                               && !f->is_string)
                        {
                          // binary TF field, e.g. PROXY_OBJECT.data (310).
                          // dxf_read_pair already decoded the hex chunks to
                          // raw bytes (pair->value.s.ptr/len). Its size,
                          // 93 or 90, may come before or after, and is
                          // reconciled at the end of the object.
                          size_t len = 0;
                          BITCODE_TF data;
                          data = dxf_read_binary_chunks (dat, &pair, f->dxf,
                                                         &len);
                          if (!data)
                            goto fail;
                          // a second run of chunks replaces the first
                          if (f->size == sizeof (void *))
                            free (*(void **)((char *)_obj + f->offset));
                          dwg_dynapi_entity_set_value (_obj, obj->name,
                                                       f->name, &data, 0);
                          LOG_TRACE ("%s.%s = TF %u bytes [%s %d]\n", name,
                                     f->name, (unsigned)len, f->type, f->dxf);
                          bin_f = f; // its size is reconciled at the end
                          bin_len = len;
                          if (!pair || pair->code == 0)
                            goto end_object_loop; // keep the terminating
                                                  // pair for the caller
                          goto start_loop;
                        }
                      else if (f->dxf == pair->code)
                        {
                          LOG_WARN ("Ignore %s.%s VECTOR [%s %d]", name,
                                    f->name, f->type, pair->code);
                          goto next_pair;
                        }
                    }
                  else if (obj->fixedtype == DWG_TYPE_VISUALSTYLE
                           && dwg->header.from_version >= R_2013
                           && pair->code == 70 && prev_vstyle
                           && strEQc (prev_vstyle->name, "internal_only"))
                    {
                      // 70 num_props, then all 58 properties in order
                      pair = add_VISUALSTYLE_props (obj, dat, pair);
                      if (!pair || pair->code == 0)
                        goto end_object_loop; // keep the terminating pair
                      goto start_loop;
                    }
                  else if (obj->fixedtype == DWG_TYPE_VISUALSTYLE
                           && dwg->header.from_version >= R_2010
                           && pair->code == 176 && prev_vstyle)
                    {
                      // which 176 of the many? the one after the previous
                      // field
                      char fieldname[40];
                      snprintf (fieldname, sizeof (fieldname), "%s_int",
                                prev_vstyle->name);
                      f = prev_vstyle + 1;
                      if (f->name
                          && strEQc (fieldname, "display_brightness_bl_int"))
                        {
                          strcpy (fieldname, "display_brightness_int");
                          f++;
                        }
                      if (f->name && strEQ (fieldname, f->name))
                        {
                          LOG_HANDLE ("found %s.%s:\n", name, fieldname);
                          goto matching_pair;
                        }
                      else
                        {
                          // f was reset: do not search again from there
                          LOG_WARN ("%s.%s [BS 176] not found in dynapi", name,
                                    fieldname);
                          goto next_pair;
                        }
                    }
                  else if (f->dxf == pair->code // matching DXF code
                           || (strEQc (f->type, "CMC") && f->size > 8
                               && (pair->code == f->dxf + (420 - 62)
                                   || pair->code == f->dxf + (430 - 62)
                                   || pair->code == f->dxf + (440 - 62))))
                    {
                    matching_pair:
                      if (obj->fixedtype == DWG_TYPE_VISUALSTYLE
                          && dwg->header.from_version >= R_2010
                          && pair->code != 176)
                        {
                          prev_vstyle = f;
                        }
                      // exceptions, where there's another field 92:
                      if (pair->code == 92 && is_entity
                          && dwg->header.from_version < R_2010
                          && strEQc (subclass, "AcDbEntity"))
                        // not MULTILEADER.text_color, nor MESH.num_vertex
                        {
                          pair = add_ent_preview (obj, dat, pair);
                          goto start_loop;
                        }
                      else if (pair->code == 3 && pair->value.s.ptr
                               && memBEGINc (obj->name, "DICTIONARY")
                               && strNE (obj->name, "DICTIONARYVAR"))
                        {
                          strncpy (text, pair->value.s.ptr, 254);
                          text[254] = '\0';
                          goto next_pair; // skip setting texts TV*
                        }
                      // convert angle to radians
                      else if (pair->code >= 50 && pair->code <= 55)
                        {
                          BITCODE_BD ang;
                          if (pair->value.d == 0.0)
                            goto next_pair;
                          ang = deg2rad (pair->value.d);
                          dwg_dynapi_entity_set_value (_obj, obj->name,
                                                       f->name, &ang, 0);
                          LOG_TRACE ("%s.%s = %f (from DEG %f°) [%s %d]\n",
                                     name, f->name, ang, pair->value.d,
                                     f->type, pair->code);
                          goto next_pair; // found
                        }
                      // convert double to text (e.g. ATEXT)
                      else if (strEQc (f->type, "D2T")
                               && pair->type == DWG_VT_REAL)
                        {
                          // TODO: for now we need to do double-conversion
                          // (str->dbl->str), because we don't have the initial
                          // dat->byte position.
                          char txt[32];
                          char *d2t = txt;
                          snprintf (txt, sizeof (txt), "%.17g", pair->value.d);
                          dwg_dynapi_entity_set_value (_obj, obj->name,
                                                       f->name, &d2t, 1);
                          LOG_TRACE ("%s.%s = %s [%s %d]\n", name, f->name,
                                     txt, f->type, pair->code);
                          goto next_pair; // found
                        }
                      // resolve handle, by name or ref
                      else if (strEQc (f->type, "H"))
                        {
                          BITCODE_H ref = find_tablehandle (dwg, pair);
                          if (!ref)
                            {
                              if (pair->code > 300)
                                {
                                  int code = dxf_field_hdl_code (
                                      obj, name, f->name, pair->code);
                                  ref = dwg_add_handleref (dwg, code,
                                                           pair->value.h, obj);
                                  LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n",
                                             name, f->name, ARGS_REF (ref),
                                             pair->code);
                                }
                              else if (pair->type == DWG_VT_INT32
                                       && pair->value.u)
                                {
                                  ref = dwg_add_handleref (
                                      dwg,
                                      dxf_field_hdl_code (obj, name, f->name,
                                                          pair->code),
                                      pair->value.h, obj);
                                  LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n",
                                             name, f->name, ARGS_REF (ref),
                                             pair->code);
                                }
                              else if ((pair->type == DWG_VT_STRING
                                        || pair->type == DWG_VT_HANDLE)
                                       && pair->value.s.ptr)
                                {
                                  obj_hdls = array_push (
                                      obj_hdls, f->name, pair->value.s.ptr,
                                      obj->tio.object->objid);
                                  LOG_TRACE ("%s.%s: name %s -> H for code "
                                             "%d later\n",
                                             name, f->name, pair->value.s.ptr,
                                             pair->code);
                                }
                            }
                          else
                            {
                              // the handle value given as hex, with the
                              // code of this field
                              if (pair->code > 300
                                  && ref->absolute_ref == pair->value.h)
                                {
                                  const int code = dxf_field_hdl_code (
                                      obj, name, f->name, pair->code);
                                  if (ref->handleref.code != code)
                                    ref = dwg_add_handleref (
                                        dwg, code, ref->absolute_ref, obj);
                                }
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, &ref, 1);
                              LOG_TRACE ("%s.%s = " FORMAT_REF " [H %d]\n",
                                         name, f->name, ARGS_REF (ref),
                                         pair->code);
                            }
                          goto next_pair; // found
                        }
                      // only 2D or 3D points .x
                      else if (f->size > 8
                               && (strchr (f->type, '2')
                                   || strchr (f->type, '3')
                                   || strEQc (f->type, "BE")))
                        {
                          // pt.x = 0.0;
                          // if (pair->value.d == 0.0) // ignore defaults
                          //  goto next_pair;
                          dwg_dynapi_entity_value (_obj, obj->name, f->name,
                                                   &pt, NULL);
                          pt.x = pair->value.d;
                          dwg_dynapi_entity_set_value (_obj, obj->name,
                                                       f->name, &pt, 1);
                          LOG_TRACE ("%s.%s.x = %f [%s %d]\n", name, f->name,
                                     pair->value.d, f->type, pair->code);
                          goto next_pair; // found
                        }
                      else if (pair->type == DWG_VT_REAL
                               && strEQc (f->type, "TIMEBLL"))
                        {
                          static BITCODE_TIMEBLL date = { 0, 0, 0 };
                          dxf_set_TIMEBLL (&date, pair->value.d);
                          LOG_TRACE ("%s.%s %.09f (" FORMAT_BL ", " FORMAT_BL
                                     ") [TIMEBLL %d]\n",
                                     name, f->name, date.value, date.days,
                                     date.ms, pair->code);
                          dwg_dynapi_entity_set_value (_obj, obj->name,
                                                       f->name, &date, 1);
                          goto next_pair;
                        }
                      else if (f->size > 8 && strEQc (f->type, "CMC"))
                        {
                          BITCODE_CMC color;
                          dwg_dynapi_entity_value (_obj, obj->name, f->name,
                                                   &color, NULL);
                          // not the rgb, name or alpha (420, 430, 440) which
                          // come after the index of this field
                          if ((pair->code < 90 || pair->code > 99)
                              && (pair->code == f->dxf || pair->code < 420
                                  || pair->code >= 450))
                            {
                              dxf_set_CMC_index (&color, pair->value.i);
                              LOG_TRACE ("%s.%s.index = %d [%s %d]\n", name,
                                         f->name, color.index, "CMC",
                                         pair->code);
                              if (color.rgb)
                                LOG_TRACE ("%s.%s.rgb = 0x%08x [%s %d]\n",
                                           name, f->name, color.rgb, "CMC",
                                           pair->code);
                            }
                          else if (pair->code >= 420 && pair->code < 430)
                            {
                              // DXF code 420-429: true 24-bit RGB color
                              dxf_set_CMC_rgb (&color, pair->value.u);
                              LOG_TRACE ("%s.%s.rgb = %08X [%s %d]\n", name,
                                         f->name, color.rgb, "CMC",
                                         pair->code);
                            }
                          else if (pair->code < 430)
                            {
                              // Some objects (e.g. MULTILEADER codes 91/92/93)
                              // store a color index in a code >= 90 range.
                              // Detect by value: real RGB values are always
                              // > 257 (high byte set, e.g. 0xc3rrggbb), and
                              // written as signed int: 0xc0000000 is negative.
                              if ((BITCODE_BL)pair->value.l <= 257)
                                {
                                  dxf_set_CMC_index (&color,
                                                     (int)pair->value.l);
                                  LOG_TRACE ("%s.%s.rgb = 0x%08x [%s %d]\n",
                                             name, f->name, color.rgb, "CMC",
                                             pair->code);
                                }
                              else
                                {
                                  color.rgb = pair->value.l;
                                  color.method = pair->value.l >> 0x18;
                                  /*
                                    color.alpha = (pair->value.l & 0xFF000000)
                                    >> 24; if (color.alpha) color.alpha_type =
                                    3;
                                  */
                                  LOG_TRACE ("%s.%s.rgb = %08X [%s %d]\n",
                                             name, f->name, pair->value.u,
                                             "CMC", pair->code);
                                }
                            }
                          else if (pair->code < 440)
                            {
                              dxf_set_CMC_name (dwg, &color,
                                                pair->value.s.ptr);
                              LOG_TRACE ("%s.%s.name = %s [%s %d]\n", name,
                                         f->name, pair->value.s.ptr, "CMC",
                                         pair->code);
                            }
                          else if (pair->code < 450)
                            {
                              dxf_set_CMC_alpha (&color, pair->value.u);
                              LOG_TRACE ("%s.%s.alpha = %08X [%s %d]\n", name,
                                         f->name, pair->value.u, "CMC",
                                         pair->code);
                            }
                          dwg_dynapi_entity_set_value (_obj, obj->name,
                                                       f->name, &color, 1);
                          goto next_pair; // found, early exit
                        }
                      // num_ field with associated vector
                      else if (memBEGINc (f->name, "num_")
                               && (strEQc (f->type, "BL")
                                   || strEQc (f->type, "BS")
                                   || strEQc (f->type, "RL")
                                   || strEQc (f->type, "RS")
                                   || strEQc (f->type, "RC")))
                        {
                          long old = get_numfield_value (_obj, f);
                          // the vector of a failed reader, with a reset count
                          const Dwg_DYNAPI_field *vf
                              = dwg_dynapi_entity_field (obj->name,
                                                         f->name + 4);
                          if (!old && vf && vf->is_malloc && !vf->is_string
                              && vf->size == sizeof (void *)
                              && *(void **)((char *)_obj + vf->offset))
                            {
                              LOG_ERROR ("%s.%s already allocated", obj->name,
                                         vf->name);
                              goto next_pair;
                            }
                          if (old)
                            {
                              LOG_ERROR ("%s.%s already set to %ld", obj->name,
                                         f->name, old);
                              if (is_class_stable (obj->name))
                                {
                                  error |= DWG_ERR_INVALIDDWG;
                                  goto invalid_dxf;
                                }
                              else
                                goto next_pair;
                            }
                          else
                            dwg_dynapi_entity_set_value (
                                _obj, obj->name, f->name,
                                dxf_val (pair, f->is_malloc ? 0 : f->size), 1);
                        }
                      else if (f->is_string && pair->type == DWG_VT_STRING)
                        {
                          // a repeated group replaces the string
                          if (f->is_malloc && f->size == sizeof (char *))
                            {
                              char **oldp
                                  = (char **)((char *)_obj + f->offset);
                              free (*oldp);
                              *oldp = NULL;
                            }
                          DXF_SET_T (dwg, pair->value.s.ptr,
                                     dwg_dynapi_entity_set_value, _obj,
                                     obj->name, f->name);
                        }
                      else if (pair->type == DWG_VT_STRING && !f->is_malloc
                               && f->size > sizeof (pair->value))
                        {
                          // A fixed char array, like revision_guid[39]:
                          // copy at most size-1 chars of the string and a
                          // NUL, never f->size bytes from the pair.
                          // GHSA-c2j5-h5qv-q46q
                          char *fixstr = (char *)calloc (1, f->size);
                          if (fixstr)
                            {
                              if (pair->value.s.ptr)
                                strncpy (fixstr, pair->value.s.ptr,
                                         f->size - 1);
                              dwg_dynapi_entity_set_value (_obj, obj->name,
                                                           f->name, fixstr, 0);
                              free (fixstr);
                            }
                        }
                      else
                        {
                          // 16-bit DXF ints are read unsigned. Sign-extend
                          // them for the signed fields (e.g. linewt -2).
                          if (pair->type == DWG_VT_INT16 && f->size == 4
                              && strEQc (f->type, "BLd")
                              && pair->value.i > 32767)
                            pair->value.i -= 65536;
                          dwg_dynapi_entity_set_value (
                              _obj, obj->name, f->name,
                              dxf_val (pair, f->is_malloc ? 0 : f->size), 1);
                        }
                      if (f->is_string)
                        {
                          LOG_TRACE ("%s.%s = %s [%s %d]\n", name, f->name,
                                     pair->value.s.ptr, f->type, pair->code);
                        }
                      else if (strchr (&f->type[1], 'D'))
                        {
                          LOG_TRACE ("%s.%s = %f [%s %d]\n", name, f->name,
                                     pair->value.d, f->type, pair->code);
                        }
                      else
                        {
                          LOG_TRACE ("%s.%s = %ld [%s %d]\n", name, f->name,
                                     pair->value.l, f->type, pair->code);
                        }
                      j = 0; // not a point nor vector member, so reset
                      goto next_pair; // found, early exit
                    }
                  // wrong code, maybe a point .y or .z
                  else if ((*f->type == '3' || *f->type == '2'
                            || strEQc (f->type, "BE"))
                           && f->dxf
                           && (strstr (f->type, "_1")
                                   ? f->dxf + 1 == pair->code // 2BD_1
                                   : f->dxf + 10 == pair->code))
                    {
                      // pt.y = 0.0;
                      // if (pair->value.d == 0.0) // ignore defaults
                      //  goto next_pair;
                      dwg_dynapi_entity_value (_obj, obj->name, f->name, &pt,
                                               NULL);
                      pt.y = pair->value.d;
                      dwg_dynapi_entity_set_value (_obj, obj->name, f->name,
                                                   &pt, 1);
                      LOG_TRACE ("%s.%s.y = %f [%s %d]\n", name, f->name,
                                 pair->value.d, f->type, pair->code);
                      goto next_pair; // found, early exit
                    }
                  else if ((*f->type == '3' || *f->type == '2'
                            || strEQc (f->type, "BE"))
                           && f->dxf
                           && (strstr (f->type, "_1")
                                   ? (*f->type == '3'
                                      && f->dxf + 2 == pair->code) // 3BD_1
                                   : f->dxf + 20 == pair->code))
                    {
                      pt.z = 0.0;
                      // can ignore z or 0.0? e.g. no VPORT.view_target
                      if (strNE (name, "_3DFACE") && strNE (f->name, "scale")
                          && *f->type == '2')
                        {
                          // The z (31) of a DIMENSION's 2D text_midpt (11),
                          // or the z (30) of a SOLID or TRACE corner1 (10), is
                          // its elevation.
                          if ((strEQc (f->name, "text_midpt")
                               || strEQc (f->name, "corner1"))
                              && dwg_dynapi_entity_field (obj->name,
                                                          "elevation"))
                            {
                              BITCODE_BD elevation = pair->value.d;
                              dwg_dynapi_entity_set_value (
                                  _obj, obj->name, "elevation", &elevation, 0);
                              LOG_TRACE ("%s.elevation = %f [BD %d]\n", name,
                                         elevation, pair->code);
                            }
                          goto next_pair;
                        }
                      dwg_dynapi_entity_value (_obj, obj->name, f->name, &pt,
                                               NULL);
                      pt.z = pair->value.d;
                      dwg_dynapi_entity_set_value (_obj, obj->name, f->name,
                                                   &pt, 0);
                      LOG_TRACE ("%s.%s.z = %f [%s %d]\n", name, f->name,
                                 pair->value.d, f->type, pair->code);

                      // 3DD scale
                      if (strEQc (f->name, "scale")
                          && dwg->header.version >= R_2000
                          && dwg_dynapi_entity_field (obj->name, "scale_flag")
                          && dwg_dynapi_entity_value (_obj, obj->name,
                                                      "scale_flag",
                                                      &scale_flag, NULL))
                        { // set scale_flag
                          scale_flag = 0;
                          if (pt.x == 1.0 && pt.y == 1.0 && pt.z == 1.0)
                            scale_flag = 3;
                          else if (pt.x == 1.0)
                            scale_flag = 1;
                          else if (pt.x == pt.y && pt.x == pt.z)
                            scale_flag = 2;
                          dwg_dynapi_entity_set_value (
                              _obj, obj->name, "scale_flag", &scale_flag, 0);
                          LOG_TRACE ("%s.scale_flag = %d [BB 0]\n", name,
                                     scale_flag);
                        }
                      // 3DFACE.z_is_zero
                      else if (strEQc (name, "_3DFACE")
                               && strEQc (f->name, "corner1")
                               && dwg->header.version >= R_2000 && pt.z == 0.0)
                        {
                          BITCODE_B z_is_zero = 1;
                          dwg_dynapi_entity_set_value (
                              _obj, obj->name, "z_is_zero", &z_is_zero, 0);
                          LOG_TRACE ("%s.z_is_zero = 1 [B 0]\n", name);
                        }

                      goto next_pair; // found, early exit
                    }
                  // FIELD_VECTOR_N BITCODE_BD transmatrix[16]:
                  else if (strEQc (f->type, "BD*")
                           && (strEQc (name, "EXTRUDEDSURFACE")
                               || strEQc (name, "LOFTEDSURFACE")
                               || strEQc (name, "SWEPTSURFACE")
                               || strEQc (name, "REVOLVEDSURFACE")
                               || strEQc (name, "MATERIAL")
                               || strEQc (name, "SPATIAL_FILTER")
                               || /* max 12 */
                               strEQc (name, "ACSH_SWEEP_CLASS")
                               || strEQc (name, "ACSH_EXTRUSION_CLASS"))
                           && ((pair->code >= 40 && pair->code <= 49)
                               || (pair->code <= 142 && pair->code <= 147)))
                    {
                      // 16x BD, via j
                      BITCODE_BD *matrix;
                      dwg_dynapi_entity_value (_obj, obj->name, f->name,
                                               &matrix, NULL);
                      if (!matrix)
                        {
                          matrix = (BITCODE_BD *)xcalloc (16,
                                                          sizeof (BITCODE_BD));
                          if (!matrix)
                            goto invalid_dxf;
                          j = 0;
                        }
                      if (j < 0 || j >= 16 || !matrix)
                        goto invalid_dxf;
                      assert (j >= 0 && j < 16 && matrix);
                      matrix[j] = pair->value.d;
                      dwg_dynapi_entity_set_value (_obj, obj->name, f->name,
                                                   &matrix, 0);
                      LOG_TRACE ("%s.%s[%d] = %f [%s %d]\n", name, f->name, j,
                                 pair->value.d, f->type, pair->code);
                      j++;
                      goto next_pair;
                    }
                }
              LOG_INSANE ("----\n");
              if (*subclass) // embedded subclasses/objects
                {
                  if (obj->fixedtype == DWG_TYPE_LAYOUT
                      && strEQc (subclass, "AcDbPlotSettings"))
                    {
                      Dwg_Object_LAYOUT *o = obj->tio.object->tio.LAYOUT;
                      int unique;
                      static double pt_x;
                      static const Dwg_DYNAPI_field *pt_f = NULL;
                      if (pair->code == 6 && *pair->value.s.ptr)
                        {
                          if (dwg->header.version < R_2004)
                            {
                              f = dwg_dynapi_entity_field ("PLOTSETTINGS",
                                                           "plotview_name");
                              DXF_SET_T (dwg, pair->value.s.ptr,
                                         dwg_dynapi_field_set_value, dwg,
                                         &o->plotsettings, f);
                            }
                          else
                            {
                              BITCODE_H ref = find_tablehandle (dwg, pair);
                              f = dwg_dynapi_entity_field ("PLOTSETTINGS",
                                                           "plotview");
                              dwg_dynapi_field_set_value (
                                  dwg, &o->plotsettings, f, &ref, 1);
                            }
                          goto next_pair;
                        }
                      fields = dwg_dynapi_entity_fields ("PLOTSETTINGS");
                      f = dwg_dynapi_field_dxf (fields, pair->code, &unique);
                      if (f && unique)
                        {
                          if (*f->type == '2') // 2D points
                            {
                              pt_f = f;
                              pt_x = pair->value.d;
                              goto next_pair;
                            }
                          else if (strEQc (f->type, "H"))
                            {
                              BITCODE_H ref = find_tablehandle (dwg, pair);
                              if (!ref)
                                {
                                  if (pair->code > 300)
                                    {
                                      int code = 4;
                                      ref = dwg_add_handleref (
                                          dwg, code, pair->value.h, obj);
                                      LOG_TRACE (
                                          "%s.plotsettings.%s = " FORMAT_REF
                                          " [H %d]\n",
                                          name, f->name, ARGS_REF (ref),
                                          pair->code);
                                    }
                                  goto next_pair; // found
                                }
                              else
                                {
                                  // a handle given by value is a soft
                                  // pointer, as in the DWG
                                  if (pair->code > 300
                                      && ref->handleref.code != 4
                                      && ref->absolute_ref == pair->value.h)
                                    ref = dwg_add_handleref (
                                        dwg, 4, ref->absolute_ref, obj);
                                  dwg_dynapi_field_set_value (
                                      dwg, &o->plotsettings, f, &ref, 1);
                                  LOG_TRACE (
                                      "set %s.plotsettings.%s " FORMAT_REF
                                      " [H %d]\n",
                                      obj->name, f->name, ARGS_REF (ref),
                                      pair->code);
                                  goto next_pair; // found
                                }
                            }
                          else
                            {
                              LOG_TRACE ("set %s.plotsettings.%s [%s %d]\n",
                                         obj->name, f->name, f->type,
                                         pair->code);
                              if (f->is_string && pair->type == DWG_VT_STRING)
                                DXF_SET_T (dwg, pair->value.s.ptr,
                                           dwg_dynapi_field_set_value, dwg,
                                           &o->plotsettings, f);
                              else
                                dwg_dynapi_field_set_value (
                                    dwg, &o->plotsettings, f, &pair->value, 1);
                              goto next_pair;
                            }
                        }
                      else if (pt_f
                               && (pair->code == 47 || pair->code == 49
                                   || pair->code == 141 || pair->code == 149))
                        {
                          BITCODE_2BD pt2;
                          pt2.x = pt_x;
                          pt2.y = pair->value.d;
                          LOG_TRACE ("set %s.plotsettings.%s [%s %d]\n",
                                     obj->name, pt_f->name, pt_f->type,
                                     pt_f->dxf);
                          dwg_dynapi_field_set_value (dwg, &o->plotsettings,
                                                      pt_f, &pt2, 1);
                          goto next_pair;
                        }
                      else
                        LOG_WARN ("Unknown DXF code %d for %s", pair->code,
                                  subclass);
                    }
                }
              fields = is_entity ? dwg_dynapi_common_entity_fields ()
                                 : dwg_dynapi_common_object_fields ();
              for (f = &fields[0]; f->name; f++)
                {
                  LOG_INSANE ("-%s.%s [%d %s] vs %d\n",
                              is_entity ? "ENTITY" : "OBJECT", f->name, f->dxf,
                              f->type, pair->code);
                  if ((pair->code == 62 || pair->code == 420
                       || pair->code == 430 || pair->code == 440)
                      && (f->size > 8
                          && strEQc (f->type, "CMC"))) // alt. color fields
                    {
                      BITCODE_CMC color;
                      dwg_dynapi_common_value (_obj, f->name, &color, NULL);
                      if (pair->code == 62)
                        {
                          dxf_set_CMC_index (&color, pair->value.i);
                          LOG_TRACE ("COMMON.%s.index = %d [%s %d]\n", f->name,
                                     pair->value.i, "CMC", pair->code);
                        }
                      else if (pair->code == 420)
                        {
                          dxf_set_CMC_rgb (&color, pair->value.u);
                          // the r2004+ entity color encoding writes the rgb
                          // only when the 0x80 rgb-present flag is set, as
                          // the 440 handler below already does for alpha
                          color.flag |= 0x80;
                          if (pair->value.l == 257)
                            {
                              color.method = 0xc8;
                              color.rgb = 0xc8000000;
                            }
                          // color.alpha = (pair->value.l & 0xFF000000) >> 24;
                          // if (color.alpha)
                          //  color.alpha_type = 3;
                          LOG_TRACE ("COMMON.%s.rgb = %08X [%s %d]\n", f->name,
                                     pair->value.u, "CMC", pair->code);
                        }
                      else if (pair->code == 440)
                        {
                          color.flag |= 0x20;
                          dxf_set_CMC_alpha (&color, pair->value.u);
                          LOG_TRACE ("COMMON.%s.alpha = %08X [%s %d]\n",
                                     f->name, pair->value.u, "CMC",
                                     pair->code);
                        }
                      else if (pair->code == 430)
                        {
                          // an entity has no names in its color: they are
                          // resolved to a DBCOLOR at the end of the import.
                          // The flags are the ones of the entity color.
                          const BITCODE_BS eflag = color.flag;
                          dxf_set_CMC_name (dwg, &color, pair->value.s.ptr);
                          color.flag = eflag;
                          LOG_TRACE ("COMMON.%s.name = %s [%s %d]\n", f->name,
                                     pair->value.s.ptr, "CMC", pair->code);
                        }
                      dwg_dynapi_common_set_value (_obj, f->name, &color,
                                                   is_tu);
                      goto next_pair; // found, early exit
                    }
                  else if (f->dxf == pair->code)
                    {
                      /// resolve handle (table entry) given by name or ref
                      if (strEQc (f->type, "H"))
                        {
                          BITCODE_H handle = find_tablehandle (dwg, pair);
                          if (!handle)
                            {
                              if (pair->code > 300)
                                {
                                  handle = dwg_add_handleref (
                                      dwg, 5, pair->value.h, obj);
                                  dwg_dynapi_common_set_value (_obj, f->name,
                                                               &handle, 0);
                                  LOG_TRACE (
                                      "COMMON.%s = " FORMAT_HV " [H %d]\n",
                                      f->name, pair->value.h, pair->code);
                                }
                              else
                                {
                                  LOG_WARN ("TODO resolve common handle "
                                            "name %s %s",
                                            f->name, pair->value.s.ptr);
                                }
                            }
                          else
                            {
                              if (pair->code > 300)
                                LOG_TRACE (
                                    "COMMON.%s = " FORMAT_HV " [H %d]\n",
                                    f->name, pair->value.rll, pair->code);
                              else
                                LOG_TRACE ("COMMON.%s = %s [H %d]\n", f->name,
                                           pair->value.s.ptr, pair->code);
                              dwg_dynapi_common_set_value (_obj, f->name,
                                                           &handle, 0);
                            }
                          if (is_entity && pair->code == 6 && pair->value.s.ptr
                              && dwg->header.version >= R_2000)
                            {
                              BITCODE_BB flags = 3;
                              if (!strcasecmp (pair->value.s.ptr, "BYLAYER"))
                                flags = 0;
                              if (!strcasecmp (pair->value.s.ptr, "BYBLOCK"))
                                flags = 1;
                              if (!strcasecmp (pair->value.s.ptr,
                                               "CONTINUOUS"))
                                flags = 2;
                              dwg_dynapi_common_set_value (_obj, "ltype_flags",
                                                           &flags, 0);
                              LOG_TRACE ("COMMON.%s = %d [BB 0]\n",
                                         "ltype_flags", flags);
                            }
                          if (is_entity && pair->code == 390
                              && dwg->header.version >= R_2000)
                            {
                              BITCODE_BB flags = 3;
                              // eg. plotstyle: (5.2.765) abs:765 [H 390]
                              handle = dwg_add_handleref (dwg, 5,
                                                          pair->value.h, obj);
                              dwg_dynapi_common_set_value (_obj, "plotstyle",
                                                           &handle, 0);
                              dwg_dynapi_common_set_value (
                                  _obj, "plotstyle_flags", &flags, 0);
                              LOG_TRACE ("COMMON.%s = %d [BB 0]\n",
                                         "plotstyle_flags", flags);
                            }
                          if (is_entity && pair->code == 347
                              && dwg->header.version >= R_2007)
                            {
                              BITCODE_BB flags = 3;
                              handle = dwg_add_handleref (dwg, 5,
                                                          pair->value.h, obj);
                              dwg_dynapi_common_set_value (_obj, "material",
                                                           &handle, 0);
                              dwg_dynapi_common_set_value (
                                  _obj, "material_flags", &flags, 0);
                              LOG_TRACE ("COMMON.%s = %d [BB 0]\n",
                                         "material_flags", flags);
                            }
                          goto next_pair; // found, early exit
                        }
                      else if (pair->code == 310 && is_entity
                               && !obj->tio.entity->preview_size
                               && obj->fixedtype > DWG_TYPE_LAYOUT
                               && strEQc (subclass, "AcDbEntity"))
                        {
                          pair = add_ent_preview (obj, dat, pair);
                          goto start_loop;
                        }
                      else if (pair->code == 310 && is_entity
                               && obj->tio.entity->preview_size
                               && obj->fixedtype > DWG_TYPE_LAYOUT
                               && strEQc (subclass, "AcDbEntity"))
                        {
                          // This would corrupt the previous preview chain,
                          // don't append
                          LOG_ERROR ("Skip duplicate/interrupted %s.preview",
                                     obj->name);
                          goto next_pair;
                        }
                      else
                        {
                          if (is_entity && pair->code == 160)
                            {
                              // the size follows the preview; read the
                              // size and the 310 data together
                              pair = add_ent_preview (obj, dat, pair);
                              goto start_loop; // already fresh pair
                            }
                          // Don't write a ptr twice. This will fuckup the
                          // num_ counter. Just add to 310 preview, when
                          // prefixed by 92
                          if (f->is_malloc || f->is_string)
                            {
                              void *ptr = NULL;
                              if (dwg_dynapi_common_value (_obj, f->name, &ptr,
                                                           NULL)
                                  && ptr != NULL)
                                {
                                  LOG_ERROR ("Skip duplicate %s.%s [%s %d]",
                                             obj->name, f->name, f->type,
                                             pair->code);
                                  goto next_pair;
                                }
                            }
                          if (f->is_string)
                            {
                              DXF_SET_T (dwg, pair->value.s.ptr,
                                         dwg_dynapi_common_set_value, _obj,
                                         f->name);
                            }
                          else if (f->is_malloc)
                            {
                              char *str = strdup (pair->value.s.ptr);
                              dwg_dynapi_common_set_value (_obj, f->name, &str,
                                                           1);
                            }
                          else
                            {
                              dwg_dynapi_common_set_value (
                                  _obj, f->name,
                                  dxf_val (pair, f->is_malloc ? 0 : f->size),
                                  1);
                            }
                          if (f->is_string || f->type[0] == 'T')
                            {
                              LOG_TRACE ("COMMON.%s = \"%s\" [%s %d]\n",
                                         f->name, pair->value.s.ptr, f->type,
                                         pair->code);
                            }
                          else
                            {
                              if (strchr (f->type, 'D'))
                                LOG_TRACE ("COMMON.%s = %f [%s %d]\n", f->name,
                                           pair->value.d, f->type, pair->code);
                              else
                                LOG_TRACE ("COMMON.%s = %ld [%s %d]\n",
                                           f->name, pair->value.l, f->type,
                                           pair->code);
                              // Pre-r13: sync flag_r11 bits when r11-specific
                              // common fields are set from DXF data.
                              if (is_entity && dat->from_version <= R_12)
                                {
                                  if (pair->code == 38 && pair->value.d != 0.0)
                                    obj->tio.entity->flag_r11
                                        |= FLAG_R11_HAS_ELEVATION;
                                  else if (pair->code == 39
                                           && pair->value.d != 0.0)
                                    obj->tio.entity->flag_r11
                                        |= FLAG_R11_HAS_THICKNESS;
                                }
                            }
                          goto next_pair; // found, early exit
                        }
                    }
                }
              LOG_INSANE ("----\n");
              // still needed? already handled above
              // not in dynapi: 92 as 310 size prefix for PROXY vector preview
              // FIXME 92 is just for pre-r2010 entities. r2010+ is 160
              if (pair->code == 92 && is_entity
                  && dwg->header.from_version < R_2010
                  && (strEQc (subclass, "AcDbEntity")
                      || strEQc (subclass, "AcDbProxyEntity")
                      || strstr (subclass, "Surface")))
                {
                  pair = add_ent_preview (obj, dat, pair);
                  goto start_loop;
                }
              else if (strEQc (name, "SUN") && pair->code == 421)
                {
                  BITCODE_CMC color;
                  color.rgb = pair->value.l;
                  color.method = pair->value.l >> 0x18;
                  if (pair->value.l == 257)
                    {
                      color.method = 0xc8;
                      color.rgb = 0xc8000000;
                    }
                  // color.alpha = (pair->value.l & 0xFF000000) >> 24;
                  // if (color.alpha)
                  //  color.alpha_type = 3;
                  LOG_TRACE ("SUN.color.rgb = %08X [%s %d]\n", pair->value.u,
                             "CMC", pair->code);
                  goto next_pair;
                }
              else if (strEQc (name, "MULTILEADER"))
                {
                  // for the unknown subfields: 300, 140, 145, 302, 304, ...
                  pair = add_MULTILEADER (obj, dat, pair);
                  // returns with 0 or 301
                  if (pair && pair->code == 301)
                    goto next_pair;
                }
              else if (obj->fixedtype == DWG_TYPE_TABLESTYLE)
                {
                  // for the unknown subfields: 7, 140, ...
                  pair = add_TABLESTYLE (obj, dat, pair);
                  // returns with 0
                  if (pair && pair->code == 0)
                    goto start_loop;
                }
              else if (obj->fixedtype == DWG_TYPE_TABLEGEOMETRY)
                {
                  // for the unknown subfields: 93, 40, ...
                  pair = add_TABLEGEOMETRY_Cell (obj, dat, pair);
                  // returns with 0
                  if (pair && pair->code == 0)
                    goto start_loop;
                }
              else if (strEQc (name, "BLOCK") && pair->code == 70
                       && dat->from_version >= R_13b1)
                {
                  // r13+ BLOCK_RECORD has no 70: the xref/overlay/resolved
                  // bits only exist in the BLOCK entity's 70. Propagate
                  // them to the owning BLOCK_HEADER (bits 4, 8, 32).
                  Dwg_Object_Entity *ent = obj->tio.entity;
                  if (ent && ent->ownerhandle)
                    {
                      Dwg_Object *_hdr
                          = dwg_ref_object (dwg, ent->ownerhandle);
                      if (_hdr && _hdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
                        {
                          Dwg_Object_BLOCK_HEADER *_h
                              = _hdr->tio.object->tio.BLOCK_HEADER;
                          _h->blkisxref = (pair->value.l & 4) != 0;
                          _h->xrefoverlaid = (pair->value.l & 8) != 0;
                          _h->xref_loaded = (pair->value.l & 0x80000000) != 0;
                          _h->flag
                              |= _h->blkisxref << 2 | _h->xrefoverlaid << 3;
                          LOG_TRACE ("BLOCK_HEADER(%s) xref flags "
                                     "from BLOCK 70 = %ld\n",
                                     T_STR (_h->name), pair->value.l);
                        }
                    }
                }
              else if (strEQc (name, "BLOCK")
                       && (pair->code == 70 || pair->code == 10
                           || pair->code == 20 || pair->code == 30
                           || pair->code == 3 || pair->code == 1
                           || pair->code == 4))
                ; // ignore those BLOCK fields. DXF artifacts
              else if (strEQc (name, "DIMENSION")
                       && (pair->code == 2 || pair->code == 210
                           || pair->code == 220 || pair->code == 230))
                ; // ignore the POLYLINE elevation.x,y. DXF artifacts
              else if (strEQc (name, "DIMENSION")
                       && (pair->code == 16 || pair->code == 26
                           || pair->code == 36))
                ; // ignore arc definition point for subtypes without
                  // xline2end_pt (e.g. ANG3PT)
              else if (strEQc (name, "HATCH")
                       && (pair->code == 10 || pair->code == 20))
                ; // ignore the whole PLINE and VERTEX_PFACE_FACE 3BD 10
              // POLYLINE_2D.elevation has no DXF group code in the spec (on
              // export it is folded into the z of the group-10 point), so
              // group 30 must be read explicitly.
              else if (pair->code == 30 && strEQc (name, "POLYLINE_2D")
                       && obj->fixedtype == DWG_TYPE_POLYLINE_2D)
                {
                  BITCODE_BD elevation = pair->value.d;
                  dwg_dynapi_entity_set_value (_obj, obj->name, "elevation",
                                               &elevation, 0);
                  LOG_TRACE ("POLYLINE_2D.elevation = %f [BD 30]\n",
                             elevation);
                  goto next_pair;
                }
              else if ((strEQc (name, "VERTEX_PFACE_FACE")
                        || strEQc (name, "POLYLINE_3D")
                        || strEQc (name, "POLYLINE_2D")
                        || strEQc (name, "POLYLINE_MESH")
                        || strEQc (name, "POLYLINE_PFACE"))
                       && (pair->code == 10 || pair->code == 20
                           || pair->code == 30))
                ; // ignore the POLYLINE_PFACE flag 70
              else if (pair->code == 70 && strEQc (name, "POLYLINE_PFACE"))
                ;
              // always OLE
              else if (pair->code == 1 && strEQc (name, "OLE2FRAME")
                       && strEQc (pair->value.s.ptr, "OLE"))
                ;
              else if ((pair->code == 290 || pair->code == 2)
                       && ((obj->fixedtype == DWG_TYPE_REGION)
                           || (obj->fixedtype == DWG_TYPE_BODY)
                           || (obj->fixedtype == DWG_TYPE__3DSOLID)))
                LOG_TRACE ("Unknown DXF code %d for %s\n", pair->code, name);
              else if (obj->fixedtype == DWG_TYPE_PROXY_ENTITY
                       && (pair->code == 90 || pair->code == 91
                           || pair->code == 70 || pair->code == 93
                           || pair->code == 95 || pair->code == 330 // objids
                           || pair->code == 340                     // objids
                           || pair->code == 350                     // objids
                           || pair->code == 360                     // objids
                           || pair->code == 94)) // end of objids, ignore
                {
                  Dwg_Object_Ref *ref;
                  Dwg_Entity_PROXY_ENTITY *o
                      = obj->tio.entity->tio.PROXY_ENTITY;
                  if (pair->code == 90)
                    o->proxy_id = pair->value.i;
                  else if (pair->code == 91)
                    o->class_id = pair->value.i;
                  else if (pair->code == 93 && dwg->header.version < R_2010)
                    o->data_size = pair->value.i;
                  else if (pair->code == 95)
                    {
                      o->version = pair->value.u;
                      o->maint_version = pair->value.u >> 16;
                      o->dwg_version = pair->value.u & 0xffff;
                    }
                  else if (pair->code == 70)
                    o->from_dxf = pair->value.i;
                  else if (pair->code == 330)
                    {
                      ref = dwg_add_handleref (dwg, 4, pair->value.h, obj);
                      PUSH_HV (o, num_objids, objids, ref);
                    }
                  else if (pair->code == 340)
                    {
                      ref = dwg_add_handleref (dwg, 5, pair->value.h, obj);
                      PUSH_HV (o, num_objids, objids, ref);
                    }
                  else if (pair->code == 350)
                    {
                      ref = dwg_add_handleref (dwg, 2, pair->value.h, obj);
                      PUSH_HV (o, num_objids, objids, ref);
                    }
                  else if (pair->code == 360)
                    {
                      ref = dwg_add_handleref (dwg, 3, pair->value.h, obj);
                      PUSH_HV (o, num_objids, objids, ref);
                    }
                }
              else if (obj->fixedtype == DWG_TYPE_LAYER
                       && ((pair->code == 348) || (pair->code == 420)
                           || (pair->code == 430) | (pair->code == 440)))
                {
                  Dwg_Object_LAYER *o = obj->tio.object->tio.LAYER;
                  if (pair->code == 420)
                    {
                      dxf_set_CMC_rgb (&o->color, pair->value.u);
                      if (pair->value.l == 257)
                        {
                          o->color.method = 0xc8;
                          o->color.rgb = 0xc8000000;
                        }
                      // o->color.alpha = (pair->value.l & 0xFF000000) >> 24;
                      // if (o->color.alpha)
                      //  o->color.alpha_type = 3;
                      LOG_TRACE ("%s.color.rgb = %08X [%s %d]\n", name,
                                 pair->value.u, "CMC", pair->code);
                    }
                  else if (pair->code == 440)
                    {
                      dxf_set_CMC_alpha (&o->color, pair->value.u);
                      LOG_TRACE ("%s.color.alpha = %08X [%s %d]\n", name,
                                 pair->value.u, "CMC", pair->code);
                    }
                  else if (pair->code == 430)
                    {
                      dxf_set_CMC_name (dwg, &o->color, pair->value.s.ptr);
                      LOG_TRACE ("%s.color.name = %s [%s %d]\n", name,
                                 pair->value.s.ptr, "CMC", pair->code);
                    }
                  else if (pair->code == 348)
                    LOG_TRACE ("Unknown DXF code %d for %s\n", pair->code,
                               name);
                  goto next_pair;
                }
              else if (obj->fixedtype == DWG_TYPE_DIMSTYLE
                       && pair->code == 287)
                {
                  // <= r14
                  Dwg_Object_DIMSTYLE *o = obj->tio.object->tio.DIMSTYLE;
                  o->DIMFIT = pair->value.i;
                  LOG_TRACE ("%s.DIMFIT = %d [%s %d]\n", name, pair->value.i,
                             "RC", pair->code);
                }
              else if (obj->fixedtype == DWG_TYPE_DIMENSION_ALIGNED
                       && pair->code == 52)
                {
                  BITCODE_BD ang = deg2rad (pair->value.d);
                  UPGRADE_ENTITY (DIMENSION_ALIGNED, DIMENSION_LINEAR)
                  dwg_dynapi_entity_set_value (_obj, "DIMENSION_LINEAR",
                                               "oblique_angle", &ang, 1);
                  LOG_TRACE ("%s.%s = %f (from DEG %f°) [%s %d]\n", name,
                             "oblique_angle", ang, pair->value.d, "BD", 52);
                }
              else if ((obj->fixedtype == DWG_TYPE_DIMENSION_ALIGNED
                        || obj->fixedtype == DWG_TYPE_DIMENSION_ANG2LN)
                       && pair->code == 50)
                {
                  BITCODE_BD ang = deg2rad (pair->value.d);
                  UPGRADE_ENTITY (DIMENSION_ALIGNED, DIMENSION_LINEAR)
                  UPGRADE_ENTITY (DIMENSION_ANG2LN, DIMENSION_LINEAR)
                  dwg_dynapi_entity_set_value (_obj, "DIMENSION_LINEAR",
                                               "dim_rotation", &ang, 1);
                  LOG_TRACE ("%s.%s = %f (from DEG %f°) [%s %d]\n", name,
                             "dim_rotation", ang, pair->value.d, "BD", 50);
                }
              else if (obj->fixedtype == DWG_TYPE_MTEXT && pair->code == 50)
                {
                  // valid alternative to the group 11 direction vector:
                  // rotation in degrees (AutoCAD and ezdxf both write it)
                  Dwg_Entity_MTEXT *o = obj->tio.entity->tio.MTEXT;
                  BITCODE_BD ang = deg2rad (pair->value.d);
                  o->x_axis_dir.x = cos (ang);
                  o->x_axis_dir.y = sin (ang);
                  o->x_axis_dir.z = 0.0;
                  LOG_TRACE ("MTEXT.x_axis_dir = (%f, %f, 0) (from DEG %f)"
                             " [3BD 11 from 50]\n",
                             o->x_axis_dir.x, o->x_axis_dir.y, pair->value.d);
                }
              /* A multiline ATTDEF/ATTRIB (r2018) embeds an MTEXT whose
                 fields ride along on the attribute record. They are not
                 modelled, and treating an unknown code as fatal destroys
                 the entity and aborts the file for one modern attribute.
                 TODO: honour the 101 "Embedded Object" marker instead and
                 skip to the next 0 record. */
              else if ((strEQc (name, "ATTDEF") || strEQc (name, "ATTRIB"))
                       && ((pair->code >= 42 && pair->code <= 49)
                           || pair->code == 101 || pair->code == 421
                           || pair->code == 431 || pair->code == 441))
                {
                  LOG_WARN ("Skipped embedded-MTEXT DXF code %d for %s",
                            pair->code, name);
                }
              /* A TABLECONTENT with a broken table content: the remaining
                 nested fields are not top-level fields. */
              else if (obj->fixedtype == DWG_TYPE_TABLECONTENT)
                {
                  LOG_WARN ("Skipped TABLECONTENT DXF code %d (%s)",
                            pair->code, subclass);
                }
              // accept wrong colors
              else if (is_dxf_class_importable (obj->name)
                       && (pair->code < 60 || pair->code > 68))
                {
                  goto invalid_dxf;
                }
              else
                LOG_WARN ("Unknown DXF code %d for %s", pair->code,
                          name); // Debugging or Unhandled class
            }
        }
    next_pair:
      if (pair)
        dxf_free_pair (pair);
      else // a reader returned NULL with the pair it was reading
        dxf_free_last_pair ();
      pair = dxf_read_pair (dat);
      // A read error, e.g. an invalid group code: drop the object, as the
      // caller says ("Skipping failed object"). Returning past
      // end_object_loop would keep it half read, with the size of a binary
      // field above its data (GH #1564).
      if (!pair)
        goto fail;
      DXF_RETURN_EOF (pair);
    }

end_object_loop:
  // A VERTEX without 40 or 41 has the width of its POLYLINE.
  if (obj->fixedtype == DWG_TYPE_POLYLINE_2D)
    dxf_polyline_2d = obj->index;
  else if (obj->fixedtype != DWG_TYPE_VERTEX_2D)
    dxf_polyline_2d = 0;
  else if (dxf_polyline_2d)
    {
      const Dwg_Entity_POLYLINE_2D *pl
          = dwg->object[dxf_polyline_2d].tio.entity->tio.POLYLINE_2D;
      Dwg_Entity_VERTEX_2D *v = obj->tio.entity->tio.VERTEX_2D;
      if (!(vertex_widths & 1))
        v->start_width = pl->start_width;
      if (!(vertex_widths & 2))
        v->end_width = pl->end_width;
    }
  // A preR13 DXF has no AcDbMInsertBlock subclass marker. There the rows
  // or columns of an INSERT make it a MINSERT (GH #1637).
  if (obj->fixedtype == DWG_TYPE_INSERT
      && (obj->tio.entity->tio.INSERT->num_cols > 1
          || obj->tio.entity->tio.INSERT->num_rows > 1))
    {
      Dwg_Entity_MINSERT *mins = dxf_INSERT_to_MINSERT (obj);
      if (!mins)
        {
          LOG_ERROR ("Out of memory");
          if (pair)
            dxf_free_pair (pair);
          goto fail;
        }
      UPGRADE_ENTITY (INSERT, MINSERT)
      _obj = (void *)mins;
    }
  if (bin_f)
    dxf_reconcile_binary_size (_obj, obj->name, bin_f, bin_len);
  if (obj->fixedtype == DWG_TYPE_SEQEND)
    dxf_postprocess_SEQEND (obj);
  else if (obj->fixedtype == DWG_TYPE_LAYOUT)
    dxf_postprocess_LAYOUT (obj);
  else if (obj->fixedtype == DWG_TYPE_MLINESTYLE)
    dxf_postprocess_MLINESTYLE (obj); // FIXME. not triggered
  else if (obj->fixedtype == DWG_TYPE_PLOTSETTINGS)
    dxf_postprocess_PLOTSETTINGS (obj);
  else if (obj->fixedtype == DWG_TYPE_SORTENTSTABLE)
    {
      Dwg_Object_SORTENTSTABLE *o = obj->tio.object->tio.SORTENTSTABLE;
      /* When block_owner was not set by an explicit 330 code (empty table),
         derive it from the ownership chain: ownerhandle -> DICTIONARY ->
         BLOCK_HEADER.  */
      if (!o->block_owner && obj->tio.object->ownerhandle)
        {
          Dwg_Object *owner
              = dwg_ref_object (dwg, obj->tio.object->ownerhandle);
          if (owner && owner->fixedtype == DWG_TYPE_DICTIONARY
              && owner->tio.object->ownerhandle)
            {
              Dwg_Object *blk
                  = dwg_ref_object (dwg, owner->tio.object->ownerhandle);
              if (blk && blk->fixedtype == DWG_TYPE_BLOCK_HEADER)
                {
                  o->block_owner
                      = dwg_add_handleref (dwg, 4, blk->handle.value, NULL);
                  LOG_TRACE ("SORTENTSTABLE.block_owner = " FORMAT_REF
                             " [H 330] (derived)\n",
                             ARGS_REF (o->block_owner));
                }
            }
        }
    }
  else if (obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
    {
      Dwg_Object_BLOCK_HEADER *hdr = obj->tio.object->tio.BLOCK_HEADER;
      /* A block with no xref path must not have the xref flag bit set,
         or conformant readers render it as an unresolved Xref placeholder.  */
      if (hdr->blkisxref && bit_empty_T (hdr->xref_pname))
        {
          hdr->blkisxref = 0;
          LOG_TRACE ("BLOCK_HEADER.blkisxref = 0 (no xref path)\n");
        }
    }
  // set defaults not in dxf:
  else if (obj->type == DWG_TYPE__3DFACE && dwg->header.from_version >= R_2000)
    {
      Dwg_Entity__3DFACE *o = obj->tio.entity->tio._3DFACE;
      o->has_no_flags = 1;
      LOG_TRACE ("_3DFACE.has_no_flags = 1 [B]\n");
    }
  else if (obj->fixedtype == DWG_TYPE_MINSERT)
    {
      // DXF omits INSERT groups 70/71 (column/row count) when the count is
      // 1 (ezdxf and AutoCAD both do), and importing the missing group as 0
      // gave such an MINSERT a grid of 0, which dwg2dxf writes back as an
      // explicit 0. 0 is not a valid grid count, so this can never override
      // a real value.
      Dwg_Entity_MINSERT *o = obj->tio.entity->tio.MINSERT;
      if (!o->num_cols)
        {
          o->num_cols = 1;
          LOG_TRACE ("MINSERT.num_cols = 1 (default) [BS 70]\n");
        }
      if (!o->num_rows)
        {
          o->num_rows = 1;
          LOG_TRACE ("MINSERT.num_rows = 1 (default) [BS 71]\n");
        }
    }
  else if (obj->fixedtype == DWG_TYPE_MTEXT)
    {
      // DXF omits the optional groups 72/73/44 when they hold their default
      // (ezdxf and AutoCAD both do), and importing the missing group as 0
      // gave such an MTEXT a line spacing factor of 0.0 — every line of the
      // paragraph draws on top of the first one. 0 is not a valid value for
      // any of the three (the factor's documented range is 0.25-4.0), so
      // this can never override a real value.
      Dwg_Entity_MTEXT *o = obj->tio.entity->tio.MTEXT;
      if (!o->flow_dir)
        {
          o->flow_dir = 1;
          LOG_TRACE ("MTEXT.flow_dir = 1 (default) [BS 72]\n");
        }
      if (!o->linespace_style)
        {
          o->linespace_style = 1;
          LOG_TRACE ("MTEXT.linespace_style = 1 (default) [BS 73]\n");
        }
      if (o->linespace_factor == 0.0)
        {
          o->linespace_factor = 1.0;
          LOG_TRACE ("MTEXT.linespace_factor = 1.0 (default) [BD 44]\n");
        }
    }
  else if (is_textlike (obj))
    postprocess_TEXTlike (obj);
  else if (obj->fixedtype == DWG_TYPE_VIEWPORT && dwg->header.version < R_2004
           && dwg->header.version > R_11)
    {
      // A pre-r2004 DWG keeps a viewport on or off in its VX_TABLE_RECORD,
      // not in the entity: with is_on left 0 every viewport converted to
      // r2000 was off for ODA and AutoCAD. DXF 68: 0 off, anything else on.
      Dwg_Entity_VIEWPORT *o = obj->tio.entity->tio.VIEWPORT;
      if (o->vport_entity_header)
        {
          Dwg_Object *vxobj
              = dwg_resolve_handle (dwg, o->vport_entity_header->absolute_ref);
          if (vxobj && vxobj->fixedtype == DWG_TYPE_VX_TABLE_RECORD)
            {
              vxobj->tio.object->tio.VX_TABLE_RECORD->is_on = o->on_off != 0;
              LOG_TRACE ("VX_TABLE_RECORD.is_on = %d (VIEWPORT.on_off %d)\n",
                         o->on_off != 0, (int)o->on_off);
            }
        }
    }

  return pair;

invalid_dxf:
  // The TABLE (UNSTABLE) import is only partially supported: some r2007
  // fields (e.g. a 300 emitted before the cell run) are not modelled yet.
  // Instead of aborting the whole file, keep the object partially-decoded,
  // skip the rest of its data, and continue with the next object.
  if (obj && obj->fixedtype == DWG_TYPE_TABLE && pair)
    {
      LOG_WARN ("TABLE: unhandled code %d, skipping rest of object",
                pair->code);
      dxf_free_pair (pair);
      while ((pair = dxf_read_pair (dat)) && pair->code != 0)
        dxf_free_pair (pair);
      return pair;
    }
  LOG_ERROR ("Invalid DXF code %d for %s", pair->code, name);
  dxf_free_pair (pair);
fail:
  // the pair of a reader which returned NULL
  dxf_free_last_pair ();
  // A dropped POLYLINE or SEQEND: the next VERTEX is not of the last POLYLINE.
  if (!obj || obj->fixedtype != DWG_TYPE_VERTEX_2D)
    dxf_polyline_2d = 0;
  if (reused)
    return NULL;
  if (obj)
    {
      // dxfname was consumed by ADD_OBJECT/ADD_ENTITY into obj->dxfname
      // (freed by dwg_free_object below); free it here if the object was
      // dropped before that. The caller's copy is consumed either way.
      if (dxfname && dxfname != obj->dxfname)
        free (dxfname);
      {
        const BITCODE_BL idx = obj->index;
        if (obj->fixedtype == DWG_TYPE_VIEWPORT && obj->tio.entity)
          dxf_drop_viewport_vx (dwg, obj);
        dxf_drop_object_names (idx);
        dwg_free_object (obj);
        // A VIEWPORT has the VX_CONTROL it added behind it: keep the freed
        // slot then, dwg_free frees the added one.
        if (idx + 1 == dwg->num_objects)
          dwg->num_objects--;
        else
          obj->fixedtype = DWG_TYPE_FREED;
      }
    }
  else if (dxfname)
    free (dxfname);
  return NULL;
}
#  undef SUBCLASS_ONCE

static int
dxf_tables_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  char table[80];
  Dxf_Pair *pair;
  Dwg_Object *obj = NULL;

  pair = dxf_read_pair (dat);
  table[0] = '\0'; // init
  while (pair)     // read next 0 TABLE
    {
      if (pair->code == 0 && pair->value.s.ptr) // TABLE or ENDTAB
        {
          if (strEQc (pair->value.s.ptr, "TABLE"))
            table[0] = '\0'; // new table coming up
          else if (strEQc (pair->value.s.ptr, "BLOCK_RECORD"))
            {
              strncpy (table, pair->value.s.ptr, 79);
              table[79] = '\0';
            }
          else if (strEQc (pair->value.s.ptr, "ENDTAB"))
            {
              table[0] = '\0'; // close table
            }
          else if (strEQc (pair->value.s.ptr, "ENDSEC"))
            {
              dxf_free_pair (pair);
              return 0;
            }
          else
            {
              LOG_ERROR ("Unknown 0 %s (%s)", pair->value.s.ptr, "tables");
              dxf_free_pair (pair);
              return 1;
            }
        }
      else if (pair->code == 2 && pair->value.s.ptr
               && strlen (pair->value.s.ptr) < 80
               && is_table_name (pair->value.s.ptr)) // new table NAME
        {
          long i = 0;
          BITCODE_BL ctrl_id;
          strncpy (table, pair->value.s.ptr, 79);
          table[79] = '\0';
          dxf_free_pair (pair);
          pair = new_table_control (table, dat, dwg); // until 0 table
          ctrl_id = dwg->num_objects - 1;             // dwg->object might move
          while (pair && pair->code == 0 && pair->value.s.ptr
                 && strEQ (pair->value.s.ptr, table))
            {
              Dwg_Object *ctrl;
              char *dxfname = strdup (pair->value.s.ptr);
              BITCODE_BL idx = dwg->num_objects;
              BITCODE_H ref;
              dxf_free_pair (pair);
              // until 0 table or 0 ENDTAB
              pair = new_object (table, dxfname, dat, dwg, ctrl_id,
                                 (BITCODE_BL *)&i);
              // new_object owns dxfname now: it is obj->dxfname, or was freed
              dxfname = NULL;
              obj = &dwg->object[idx];
              ctrl = &dwg->object[ctrl_id];
              if (!pair)
                {
                  LOG_WARN ("Skipping failed table entry \"%s\", "
                            "continuing\n",
                            table);
                  while ((pair = dxf_read_pair (dat)) && pair->code != 0)
                    dxf_free_pair (pair);
                  if (!pair)
                    return DWG_ERR_INVALIDDWG;
                }
              // new_object may have reused an existing object (e.g.,
              // *Paper_Space via "Reuse existing BLOCK_HEADER"), decrementing
              // num_objects. In that case idx >= num_objects and obj points to
              // a stale/partial object — skip the fixup to avoid a phantom
              // handle/entry.
              if (!pair || idx >= dwg->num_objects)
                goto next_table_entry;
              // A minimal DXF will have no handle values
              if (!obj->handle.value)
                {
                  BITCODE_RLL next_handle = dxf_next_handle (dwg);
                  // pass obj so object_map is populated for dwg_resolve_handle
                  // later
                  dwg_add_handle (&obj->handle, 0, next_handle, obj);
                  // ref = dwg_add_handleref (dwg, 3, next_handle, ctrl);
                  LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                             obj->handle.size, obj->handle.value);
                }
              // set ownerhandles
              if (dat->version >= R_13 && dat->version < R_14)
                {
                  if (obj->tio.object && !obj->tio.object->ownerhandle)
                    {
                      obj->tio.object->ownerhandle = dwg_add_handleref (
                          dwg, 4, ctrl->handle.value, NULL);
                      LOG_TRACE ("%s.ownerhandle = (4.%d." FORMAT_HV ")\n",
                                 obj->name, ctrl->handle.size,
                                 ctrl->handle.value);
                    }
                }
              {
                Dwg_Object_BLOCK_CONTROL *_ctrl
                    = ctrl->tio.object->tio.BLOCK_CONTROL;
                // dont add mspace, pspace entries, nor some
                // LTYPE_CONTROL.entries
                if (strEQc (table, "BLOCK_RECORD"))
                  {
                    if (_ctrl->model_space
                        && obj->handle.value
                               == _ctrl->model_space->absolute_ref)
                      ;
                    else if (_ctrl->paper_space
                             && obj->handle.value
                                    == _ctrl->paper_space->absolute_ref)
                      ;
                    else if (find_hv (_ctrl->entries, _ctrl->num_entries,
                                      obj->handle.value)
                             < 0)
                      {
                        ref = dwg_add_handleref (dwg, 2, obj->handle.value,
                                                 obj);
                        PUSH_HV (_ctrl, num_entries, entries, ref);
                      }
                  }
                else if (strEQc (table, "LTYPE"))
                  {
                    Dwg_Object_LTYPE *_obj = obj->tio.object->tio.LTYPE;
                    Dwg_Object_LTYPE_CONTROL *_lctrl
                        = ctrl->tio.object->tio.LTYPE_CONTROL;
                    // For pre-R13 DXF (no handles), byblock/bylayer refs have
                    // abs:0. Fix them now that the handle is known.
                    if (_lctrl->bylayer && !_lctrl->bylayer->absolute_ref
                        && dxf_caseeq_T (_obj->name, "ByLayer"))
                      {
                        _lctrl->bylayer->absolute_ref = obj->handle.value;
                        _lctrl->bylayer->handleref.value = obj->handle.value;
                        dwg->header_vars.LTYPE_BYLAYER = dwg_add_handleref (
                            dwg, 5, obj->handle.value, obj);
                        LOG_TRACE ("LTYPE_CONTROL.bylayer = " FORMAT_H
                                   " [H]\n",
                                   ARGS_H (obj->handle));
                      }
                    else if (_lctrl->byblock && !_lctrl->byblock->absolute_ref
                             && dxf_caseeq_T (_obj->name, "ByBlock"))
                      {
                        _lctrl->byblock->absolute_ref = obj->handle.value;
                        _lctrl->byblock->handleref.value = obj->handle.value;
                        dwg->header_vars.LTYPE_BYBLOCK = dwg_add_handleref (
                            dwg, 5, obj->handle.value, obj);
                        LOG_TRACE ("LTYPE_CONTROL.byblock = " FORMAT_H
                                   " [H]\n",
                                   ARGS_H (obj->handle));
                      }
                    else if (_lctrl->bylayer
                             && obj->handle.value
                                    == _lctrl->bylayer->absolute_ref)
                      ;
                    else if (_lctrl->byblock
                             && obj->handle.value
                                    == _lctrl->byblock->absolute_ref)
                      ;
                    // add if not already in entries
                    else if (find_hv (_lctrl->entries, _lctrl->num_entries,
                                      obj->handle.value)
                             < 0)
                      {
                        ref = dwg_add_handleref (dwg, 2, obj->handle.value,
                                                 obj);
                        PUSH_HV (_ctrl, num_entries, entries, ref);
                      }
                    if (dwg->header.from_version > R_2004 && _obj->name
                        && _obj->has_strings_area && !_obj->strings_area)
                      {
                        _obj->strings_area = (BITCODE_TF)xcalloc (512, 1);
                        if (!_obj->strings_area)
                          {
                            free (dxfname);
                            goto outofmem;
                          }
                      }
                    if (dwg->header.from_version <= R_2004
                        && !_obj->strings_area)
                      {
                        // 512 as the writers may read the r2007+ size
                        _obj->strings_area = (BITCODE_TF)xcalloc (512, 1);
                        if (!_obj->strings_area)
                          {
                            free (dxfname);
                            goto outofmem;
                          }
                      }
                  }
                else if (dat->version <= R_12 && strEQc (table, "VPORT") && obj
                         && obj->tio.object && obj->tio.object->tio.VPORT
                         && bit_eq_T (obj->tio.object->tio.VPORT->name,
                                      "*ACTIVE")
                         && !(obj->tio.object->tio.VPORT->flag & 128))
                  {
#  define SET_HDR(f)  dwg->header_vars.f = _obj->f
#  define SET_HDR_2PT(f)  dwg->header_vars.f.x = _obj->f.x; dwg->header_vars.f.y = _obj->f.y
                    Dwg_Object_VPORT *_obj = obj->tio.object->tio.VPORT;
                    SET_HDR (VIEWMODE);
                    SET_HDR (VIEWSIZE);
                    SET_HDR_2PT (VIEWDIR);
                    SET_HDR_2PT (VIEWCTR);
                    SET_HDR (aspect_ratio);
                    SET_HDR (circle_zoom);
                    SET_HDR (FRONTZ);
                    SET_HDR (BACKZ);
                    SET_HDR (LENSLENGTH);
                    SET_HDR (FASTZOOM);
                    SET_HDR (SNAPMODE);
                    SET_HDR (GRIDMODE);
                    SET_HDR (UCSICON);
                    SET_HDR (SNAPSTYLE);
                    SET_HDR (SNAPISOPAIR);
                    SET_HDR (SNAPANG);
                    SET_HDR_2PT (SNAPBASE);
                    SET_HDR_2PT (SNAPUNIT);
                    SET_HDR_2PT (GRIDUNIT);
#  undef SET_HDR
#  undef SET_HDR_2PT
                  }
                else
                  {
                    // if it not already exists
                    if (find_hv (_ctrl->entries, _ctrl->num_entries,
                                 obj->handle.value)
                        < 0)
                      {
                        ref = dwg_add_handleref (dwg, 2, obj->handle.value,
                                                 obj);
                        PUSH_HV (_ctrl, num_entries, entries, ref);
                      }
                  }
              }
            next_table_entry:;
            }
          // next table
          // fixup entries vs num_entries (no NULL entries)
          {
            Dwg_Object *ctrl = &dwg->object[ctrl_id];
            Dwg_Object_BLOCK_CONTROL *_ctrl
                = ctrl->tio.object->tio.BLOCK_CONTROL;
            int at_end = 1;
            unsigned num_entries = 0;
            if (!dwg_obj_is_control (ctrl))
              {
                LOG_ERROR ("Missing CONTROL object");
                dxf_free_pair (pair);
                return 1;
              }
            // A minimal DXF will have no handle values, assign them then
            if (!ctrl->handle.value)
              {
                BITCODE_RLL next_handle = dxf_next_handle (dwg);
                dwg_add_handle (&ctrl->handle, 0, next_handle, ctrl);
                // adds header_vars->CONTROL ref
                (void)dwg_ctrl_table (dwg, table);
                // ref = dwg_add_handleref (dwg, 3, next_handle, ctrl);
                LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", ctrl->name,
                           ctrl->handle.size, ctrl->handle.value);
              }
            num_entries = _ctrl->num_entries;
            if (_ctrl && ctrl->fixedtype == DWG_TYPE_BLOCK_CONTROL)
              {
                for (int j = num_entries - 1; j >= 0; j--)
                  {
                    BITCODE_H ref = _ctrl->entries ? _ctrl->entries[j] : NULL;
                    if (!ref)
                      {
                        if (at_end)
                          {
                            num_entries--;
                          }
                        else
                          {
                            _ctrl->entries[j]
                                = dwg_add_handleref (dwg, 2, 0, NULL);
                            LOG_TRACE ("%s.entries[%d] = (2.0.0)\n",
                                       ctrl->name, j);
                          }
                      }
                    else
                      at_end = 0;
                  }
                // remove many empty entries at the end at once (avoids DDOS)
                if (num_entries != _ctrl->num_entries)
                  {
                    _ctrl->entries = (BITCODE_H *)realloc (
                        _ctrl->entries, num_entries * sizeof (BITCODE_H));
                    if (num_entries && !_ctrl->entries)
                      goto outofmem;
                    _ctrl->num_entries = num_entries;
                    LOG_TRACE ("%s.num_entries => %d\n", ctrl->name,
                               _ctrl->num_entries);
                  }
                // leave room for one active entry
                if (_ctrl->num_entries == 1 && !_ctrl->entries[0])
                  {
                    _ctrl->entries[0] = dwg_add_handleref (dwg, 2, 0, NULL);
                    LOG_TRACE ("%s.entries[0] = (2.0.0)\n", ctrl->name);
                  }
              }
          }
        }
      DXF_RETURN_ENDSEC (0) // next TABLE or ENDSEC
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      DXF_CHECK_EOF;
    } // while (pair)
  dxf_free_pair (pair);
  return 0;

outofmem:
  dxf_free_pair (pair);
  return DWG_ERR_OUTOFMEM;
}

static int
dxf_blocks_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  char name[80];
  BITCODE_RLL cur_blk = 0; // handle of the open BLOCK_HEADER, pre-R13 only
  Dxf_Pair *pair = dxf_read_pair (dat);
  Dwg_Object *obj;

  name[0] = '\0'; // init
  while (pair)    // read next 0 TABLE
    {
      if (pair != NULL && pair->code == 0 && pair->value.s.ptr)
        {
          BITCODE_BL i = 0;
          BITCODE_BB entmode = 0;
          while (pair != NULL && pair->code == 0 && pair->value.s.ptr
                 && strNE (pair->value.s.ptr, "ENDSEC"))
            {
              Dwg_Object *blkhdr = NULL;
              BITCODE_BL idx = dwg->num_objects;
              char *dxfname = strdup (pair->value.s.ptr);
              strncpy (name, dxfname, 79);
              name[79] = '\0';
              entity_alias (name);
              dxf_free_pair (pair);
              // complete old obj
              obj = &dwg->object[idx - 1];
              if (idx && !obj->handle.value)
                {
                  BITCODE_RLL next_handle = dxf_next_handle (dwg);
                  dwg_add_handle (&obj->handle, 0, next_handle, obj);
                  LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                             obj->handle.size, obj->handle.value);
                  // R11: fixup BLOCK_HEADER.block_entity after handle is known
                  if (dat->from_version <= R_12 && obj->type == DWG_TYPE_BLOCK
                      && obj->tio.entity->ownerhandle)
                    {
                      Dwg_Object *_blkhdr
                          = dwg_ref_object (dwg, obj->tio.entity->ownerhandle);
                      if (_blkhdr
                          && _blkhdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
                        {
                          Dwg_Object_BLOCK_HEADER *_hdr
                              = _blkhdr->tio.object->tio.BLOCK_HEADER;
                          Dwg_Entity_BLOCK *_blkent
                              = obj->tio.entity->tio.BLOCK;
                          if (!_hdr->block_entity
                              || !_hdr->block_entity->absolute_ref)
                            {
                              _hdr->block_entity = dwg_add_handleref (
                                  dwg, 3, obj->handle.value, _blkhdr);
                              LOG_TRACE (
                                  "BLOCK_HEADER(%s).block_entity = " FORMAT_REF
                                  " [H] (r11 fixup)\n",
                                  T_STR (_hdr->name),
                                  ARGS_REF (_hdr->block_entity));
                            }
                          _hdr->base_pt.x = _blkent->base_pt.x;
                          _hdr->base_pt.y = _blkent->base_pt.y;
                        }
                    }
                  // R11: same for BLOCK_HEADER.endblk_entity
                  if (dat->from_version <= R_12 && obj->type == DWG_TYPE_ENDBLK
                      && obj->tio.entity->ownerhandle)
                    {
                      Dwg_Object *_blkhdr
                          = dwg_ref_object (dwg, obj->tio.entity->ownerhandle);
                      if (_blkhdr
                          && _blkhdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
                        {
                          Dwg_Object_BLOCK_HEADER *_hdr
                              = _blkhdr->tio.object->tio.BLOCK_HEADER;
                          if (!_hdr->endblk_entity
                              || !_hdr->endblk_entity->absolute_ref)
                            _hdr->endblk_entity = dwg_add_handleref (
                                dwg, 3, obj->handle.value, _blkhdr);
                        }
                    }
                }
              pair = new_object (name, dxfname, dat, dwg, 0, &i);
              // new_object owns dxfname now: it is obj->dxfname, or was freed
              dxfname = NULL;
              obj = &dwg->object[idx];
              if (!pair)
                {
                  LOG_WARN ("Skipping failed object \"%s\", continuing\n",
                            name);
                  while ((pair = dxf_read_pair (dat)) && pair->code != 0)
                    dxf_free_pair (pair);
                  if (!pair)
                    return DWG_ERR_INVALIDDWG;
                  continue;
                }
              // pre-R13 DXF has no handles. The BLOCK_HEADER entity lists,
              // block_entity, endblk_entity and the entity links need them
              // right now, not when the next object is read.
              if (!obj->handle.value && dat->from_version < R_13b1
                  && obj->supertype == DWG_SUPERTYPE_ENTITY)
                {
                  BITCODE_RLL next_handle = dxf_next_handle (dwg);
                  dwg_add_handle (&obj->handle, 0, next_handle, obj);
                  LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                             obj->handle.size, obj->handle.value);
                }
              if (obj->type == DWG_TYPE_BLOCK)
                {
                  Dwg_Object_Entity *ent = obj->tio.entity;
                  Dwg_Entity_BLOCK *_obj = obj->tio.entity->tio.BLOCK;
                  i = 0;
                  if (ent->ownerhandle
                      && (blkhdr = dwg_ref_object (dwg, ent->ownerhandle)))
                    {
                      if (blkhdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
                        {
                          Dwg_Object_BLOCK_HEADER *_hdr
                              = blkhdr->tio.object->tio.BLOCK_HEADER;
                          ent->ownerhandle->obj = NULL; // still dirty
                          _hdr->block_entity = dwg_add_handleref (
                              dwg, 3, obj->handle.value, blkhdr);
                          LOG_TRACE ("BLOCK_HEADER.block_entity = " FORMAT_REF
                                     " [H] (blocks)\n",
                                     ARGS_REF (_hdr->block_entity));
                          _hdr->base_pt.x = _obj->base_pt.x;
                          _hdr->base_pt.y = _obj->base_pt.y;
                          LOG_TRACE ("BLOCK_HEADER.base_pt = BLOCK.base_pt\n");
                          // r13+: the xref path only exists in the BLOCK
                          // entity's 1 (not in BLOCK_RECORD). Ordinary
                          // blocks still carry their name in 1 (ODA
                          // convention), so only borrow it for xrefs.
                          if (_hdr->blkisxref || _hdr->xrefoverlaid)
                            if (!_hdr->xref_pname && _obj->xref_pname)
                              {
                                _hdr->xref_pname = _obj->xref_pname;
                                _obj->xref_pname = NULL;
                                LOG_TRACE ("BLOCK_HEADER(%s).xref_pname = "
                                           "\"%s\" (from BLOCK 1)\n",
                                           T_STR (_hdr->name),
                                           T_STR (_hdr->xref_pname));
                              }
                        }
                      else if (blkhdr->fixedtype == DWG_TYPE_BLOCK_CONTROL)
                        {
                          Dwg_Object_BLOCK_CONTROL *_ctrl
                              = blkhdr->tio.object->tio.BLOCK_CONTROL;
                          ent->ownerhandle->obj = NULL; // still dirty
                          if (!_ctrl->model_space && _obj->name
                              && bit_eq_T (_obj->name, "*Model_Space"))
                            {
                              _ctrl->model_space = dwg_add_handleref (
                                  dwg, 3, obj->handle.value, blkhdr);
                              LOG_TRACE (
                                  "BLOCK_CONTROL.model_space = " FORMAT_REF
                                  " [H] (blocks)\n",
                                  ARGS_REF (_ctrl->model_space));
                            }
                          else if (!_ctrl->paper_space && _obj->name
                                   && bit_eq_T (_obj->name, "*Paper_Space"))
                            {
                              _ctrl->paper_space = dwg_add_handleref (
                                  dwg, 3, obj->handle.value, blkhdr);
                              LOG_TRACE (
                                  "BLOCK_CONTROL.paper_space = " FORMAT_REF
                                  " [H] (blocks)\n",
                                  ARGS_REF (_ctrl->paper_space));
                            }
                        }
                    }
                  else if (dat->from_version <= R_12 && _obj && _obj->name)
                    {
                      // R11/R12: no ownerhandle on BLOCK entities.
                      // Find or create the BLOCK_HEADER by name.
                      if (bit_eq_T (_obj->name, "*Model_Space")
                          || bit_eq_T (_obj->name, "*MODEL_SPACE"))
                        blkhdr = &dwg->object[0]; // pre-created at startup
                      else
                        {
                          // User-defined block (incl. *D star-blocks except
                          // mspace): find or create BLOCK_HEADER
                          // the name as UTF-8
                          char *blkname = bit_T_to_utf8 (_obj->name);
                          BITCODE_H hdr_ref = dwg_find_tablehandle_silent (
                              dwg, blkname, "BLOCK");
                          if (hdr_ref)
                            blkhdr = dwg_ref_object (dwg, hdr_ref);
                          // an entry of the table with this name may be
                          // another object
                          if (blkhdr
                              && blkhdr->fixedtype != DWG_TYPE_BLOCK_HEADER)
                            blkhdr = NULL;
                          if (!blkhdr)
                            {
                              Dwg_Object *bctrl = dwg_get_first_object (
                                  dwg, DWG_TYPE_BLOCK_CONTROL);
                              BITCODE_BL newidx, bctrl_idx;
                              Dwg_Object_BLOCK_CONTROL *_bctrl = NULL;
                              BITCODE_RSd new_r11_idx = 0;
                              const Dwg_Object_BLOCK_HEADER *_newhdr;
                              // dwg_set_next_objhandle uses dwg_new_handseed
                              // which fails (returns 0) when HANDSEED is
                              // uninitialized during DXF import. Pre-set
                              // dwg->next_hdl so it picks the right value.
                              dwg->next_hdl = dxf_next_handle (dwg);
                              if (bctrl)
                                {
                                  _bctrl
                                      = bctrl->tio.object->tio.BLOCK_CONTROL;
                                  bctrl_idx = bctrl->index;
                                  new_r11_idx
                                      = (BITCODE_RSd)_bctrl->num_entries;
                                }
                              _newhdr = dwg_add_BLOCK_HEADER (dwg, blkname);
                              // dwg->object may have been reallocated.
                              // Without a new BLOCK_HEADER the last object
                              // is this BLOCK.
                              newidx = dwg->num_objects - 1;
                              blkhdr = _newhdr ? &dwg->object[newidx] : NULL;
                              // Refresh object-array pointers after realloc.
                              obj = &dwg->object[idx];
                              ent = obj->tio.entity;
                              _obj = ent->tio.BLOCK;
                              // Set r11_idx on the new BLOCK_CONTROL.entries
                              // ref so postprocessing resolves block names to
                              // the correct table index.
                              if (_newhdr && _bctrl)
                                {
                                  bctrl = &dwg->object[bctrl_idx];
                                  _bctrl
                                      = bctrl->tio.object->tio.BLOCK_CONTROL;
                                  if (_bctrl->num_entries > 0)
                                    _bctrl->entries[_bctrl->num_entries - 1]
                                        ->r11_idx = new_r11_idx;
                                }
                              LOG_TRACE ("r11: created BLOCK_HEADER %s "
                                         "[r11_idx %d]\n",
                                         blkname, (int)new_r11_idx);
                            }
                          bit_free_T_utf8 (blkname, _obj->name);
                        }
                      if (blkhdr)
                        {
                          Dwg_Object_BLOCK_HEADER *_hdr
                              = blkhdr->tio.object->tio.BLOCK_HEADER;
                          ent->ownerhandle = dwg_add_handleref (
                              dwg, 4, blkhdr->handle.value, NULL);
                          cur_blk = blkhdr->handle.value;
                          // with a DXF handle, block_entity is known already
                          if (obj->handle.value
                              && (!_hdr->block_entity
                                  || !_hdr->block_entity->absolute_ref))
                            _hdr->block_entity = dwg_add_handleref (
                                dwg, 3, obj->handle.value, blkhdr);
                          // block_entity deferred: handle not yet assigned
                          // (set in next iteration's "complete old obj")
                          _hdr->base_pt.x = _obj->base_pt.x;
                          _hdr->base_pt.y = _obj->base_pt.y;
                        }
                    }
                  else
                    blkhdr = NULL;
                  if (!_obj || !_obj->name)
                    ;
                  else if (bit_eq_T (_obj->name, "*Model_Space")
                           || bit_eq_T (_obj->name, "*MODEL_SPACE"))
                    entmode = ent->entmode = 2;
                  else if (bit_eq_T (_obj->name, "*Paper_Space")
                           || bit_eq_T (_obj->name, "*PAPER_SPACE"))
                    entmode = ent->entmode = 1;
                  else
                    entmode = ent->entmode = 0; // regular block entities
                  if (!ent->isbylayerlt && !ent->ltype_flags && !ent->ltype)
                    ent->isbylayerlt = 1;
                }
              else if (obj->type == DWG_TYPE_ENDBLK)
                {
                  Dwg_Object_Entity *ent = obj->tio.entity;
                  Dwg_Entity_BLOCK *_obj = obj->tio.entity->tio.BLOCK;
                  if (!ent->isbylayerlt && !ent->ltype_flags && !ent->ltype)
                    ent->isbylayerlt = 1;
                  ent->entmode = entmode;
                  LOG_TRACE ("%s.entmode = %d [BB] (blocks)\n", obj->name,
                             entmode);
                  entmode = 0;
                  if (!ent->ownerhandle && cur_blk
                      && dat->from_version < R_13b1)
                    ent->ownerhandle
                        = dwg_add_handleref (dwg, 4, cur_blk, NULL);
                  cur_blk = 0;
                  // set BLOCK_HEADER.endblk_entity handle
                  if ((blkhdr = dwg_ref_object (dwg, ent->ownerhandle))
                      && blkhdr->fixedtype == DWG_TYPE_BLOCK_HEADER)
                    {
                      Dwg_Object_BLOCK_HEADER *_hdr
                          = blkhdr->tio.object->tio.BLOCK_HEADER;
                      ent->ownerhandle->obj = NULL; // still dirty
                      _hdr->endblk_entity = dwg_add_handleref (
                          dwg, 3, obj->handle.value, blkhdr);
                      LOG_TRACE ("BLOCK_HEADER.endblk_entity = " FORMAT_REF
                                 " [H] (blocks)\n",
                                 ARGS_REF (_hdr->endblk_entity));
                      if (dxf_caseeq_T (_hdr->name, "*PAPER_SPACE"))
                        ent->entmode = 1;
                      if (_hdr->last_entity)
                        {
                          LOG_TRACE ("BLOCK_HEADER.last_entity = " FORMAT_REF
                                     " [H] (blocks)\n",
                                     ARGS_REF (_hdr->last_entity));
                        }
                    }
                }
              // normal entity
              else if (obj->supertype == DWG_SUPERTYPE_ENTITY)
                {
                  Dwg_Object_Entity *ent = obj->tio.entity;
                  Dwg_Object_BLOCK_HEADER *_hdr;
                  ent->entmode = entmode;
                  LOG_TRACE ("%s.entmode = %d [BB] (blocks)\n", obj->name,
                             entmode);
                  if (!ent->isbylayerlt && !ent->ltype_flags && !ent->ltype)
                    ent->isbylayerlt = 1;
                  // pre-R13 entities have no owner handle. They belong to
                  // the open block, except for the sub-entities of an
                  // INSERT/POLYLINE.
                  if (!ent->ownerhandle && cur_blk
                      && dat->from_version < R_13b1
                      && !is_attrib_vertex (obj->fixedtype)
                      && obj->fixedtype != DWG_TYPE_SEQEND)
                    ent->ownerhandle
                        = dwg_add_handleref (dwg, 4, cur_blk, NULL);
                  // add to entities
                  if (ent->ownerhandle
                      && (blkhdr = dwg_ref_object (dwg, ent->ownerhandle))
                      && blkhdr->fixedtype == DWG_TYPE_BLOCK_HEADER
                      && (_hdr = blkhdr->tio.object->tio.BLOCK_HEADER))
                    {
                      // BLOCK_HEADER.entities[] are hard owner (code 3)
                      // handles, as in the DWG files of AutoCAD and ODA.
                      BITCODE_H ref = dwg_add_handleref (
                          dwg, 3, obj->handle.value, NULL);
                      PUSH_HV (_hdr, num_owned, entities, ref)
                    }
                  if (ent->ownerhandle
                      && (dwg->header.version >= R_13
                          || dwg->header.version == R_INVALID)
                      /* requires target version being set */
                      && dwg->header.version < R_2004
                      && (blkhdr = dwg_ref_object (dwg, ent->ownerhandle))
                      && blkhdr->fixedtype == DWG_TYPE_BLOCK_HEADER
                      && (_hdr = blkhdr->tio.object->tio.BLOCK_HEADER))
                    {
                      BITCODE_H ref = dwg_add_entity_link (
                          dwg,
                          _hdr->first_entity ? _hdr->first_entity->obj : NULL,
                          "last_entity", obj->handle.value);
                      if (!ref) // cycle detected
                        ;
                      else
                        {
                          _hdr->last_entity = ref;

                          if (!_hdr->first_entity)
                            {
                              _hdr->first_entity = _hdr->last_entity;

                              LOG_TRACE (
                                  "BLOCK_HEADER.first_entity = " FORMAT_REF
                                  " [H] (blocks)\n",
                                  ARGS_REF (_hdr->first_entity));
                            }
                        }
                    }
                }
            }
          DXF_RETURN_ENDSEC (0) // next BLOCK or ENDSEC
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      DXF_CHECK_EOF;
    }
  obj = &dwg->object[dwg->num_objects - 1];
  if (dwg->num_objects && !obj->handle.value)
    {
      BITCODE_RLL next_handle = dxf_next_handle (dwg);
      dwg_add_handle (&obj->handle, 0, next_handle, obj);
      LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                 obj->handle.size, obj->handle.value);
    }
  dxf_free_pair (pair);
  return 0;
}

// register this block entity, e.g. ModelSpace with the BLOCK_HEADER
// TODO use this also in the BLOCKS section, not just ENTITIES
static void
add_to_BLOCK_HEADER (Dwg_Object *restrict obj,
                     Dwg_Object_Ref *restrict ownerhandle)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_BLOCK_HEADER *_ctrl;
  Dwg_Object *ctrl = dwg_ref_object (dwg, ownerhandle);

  if (!ctrl || ctrl->type != DWG_TYPE_BLOCK_HEADER)
    return;
  _ctrl = ctrl->tio.object->tio.BLOCK_HEADER;
  if (obj->supertype != DWG_SUPERTYPE_ENTITY)
    return;
  LOG_TRACE ("add_to_BLOCK_HEADER %s: %s [" FORMAT_HV "]\n",
             T_STR (_ctrl->name), obj->name, obj->handle.value);
  if (obj->type == DWG_TYPE_ENDBLK)
    {
      if (!_ctrl->endblk_entity)
        _ctrl->endblk_entity
            = dwg_add_handleref (dwg, 3, obj->handle.value, ctrl);
      return;
    }
  if (obj->type == DWG_TYPE_BLOCK)
    {
      if (!_ctrl->block_entity)
        _ctrl->block_entity
            = dwg_add_handleref (dwg, 3, obj->handle.value, ctrl);
      return;
    }
  if (!_ctrl->first_entity)
    _ctrl->last_entity = _ctrl->first_entity
        = dwg_add_entity_link (dwg, NULL, "first_entity", obj->handle.value);
  else
    {
      // always overwrite. and it is global, so we can reuse it.
      BITCODE_H ref = dwg_add_entity_link (
          dwg, _ctrl->first_entity ? _ctrl->first_entity->obj : NULL,
          "last_entity", obj->handle.value);
      if (!ref) // cycle detected
        return;
      _ctrl->last_entity = ref;
    }
  {
    BITCODE_H ref = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
    PUSH_HV (_ctrl, num_owned, entities, ref);
  }
}

/* If we can encode the class. Not without its spec: only read by the
   importer by its name. */
static bool
dxf_class_is_encoded (const char *name)
{
  if (is_class_unhandled (name))
    return false;
#  ifndef DEBUG_CLASSES
  if (is_class_debugging (name))
    return false;
#  endif
  return true;
}

/* The objects with nested lists in their DXF need an own importer, the
   generic one fails on them. And the view entities have the DXF groups of
   their geometry, but not the fields. */
static bool
dxf_class_has_importer (const char *name)
{
  return !(
      memBEGINc (name, "ACIDVIEW") || strEQc (name, "ASSOCVIEWREPHATCHMANAGER")
      || strEQc (name, "NOTETEMPLATEDATA") || strEQc (name, "REFERENCEDATA")
      || strEQc (name, "SYNERGYMAPPINGS")
      || strEQc (name, "VIEWREPMODELSPACESOURCE"));
}

/* The class of this DXF with this DXF name, of an entity (0x1f2) or an
   object (0x1f3), or -1. */
static int
dxf_class_index (const Dwg_Data *restrict dwg, const char *restrict dxfname,
                 const BITCODE_BS item_class_id)
{
  for (BITCODE_BL i = 0; i < dwg->num_classes; i++)
    {
      const Dwg_Class *klass = &dwg->dwg_class[i];
      if (klass->dxfname && klass->item_class_id == item_class_id
          && strEQ (klass->dxfname, dxfname))
        return (int)i;
    }
  return -1;
}

/* An object or entity of a class of this DXF which we do not have, or
   cannot encode: add it as proxy, with its DXF groups as data. Returns the
   next pair, or NULL. */
static Dxf_Pair *
new_proxy (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
           const BITCODE_BL klass_i, const int is_entity)
{
  char name[80];
  const BITCODE_BL num_objects = dwg->num_objects;
  const struct dwg_versions *v = dwg_version_struct (dwg->header.from_version);
  const BITCODE_BL dwg_version = v ? v->dwg_version : 0;
  const BITCODE_BL maint_version = dwg->header.maint_version;
  Dxf_Pair *pair;

  strcpy (name, is_entity ? "PROXY_ENTITY" : "PROXY_OBJECT");
  dxf_proxy_state = 1;
  dxf_proxy_root = dxf_proxy_last = NULL;
  pair = new_object (
      name, strdup (is_entity ? "ACAD_PROXY_ENTITY" : "ACAD_PROXY_OBJECT"),
      dat, dwg, 0, NULL);
  dxf_proxy_state = 0;
  if (dwg->num_objects > num_objects)
    {
      Dwg_Object *obj = &dwg->object[dwg->num_objects - 1];
      int ok = 0;
      if (!is_entity && obj->fixedtype == DWG_TYPE_PROXY_OBJECT
          && obj->tio.object && obj->tio.object->tio.PROXY_OBJECT)
        {
          Dwg_Object_PROXY_OBJECT *o = obj->tio.object->tio.PROXY_OBJECT;
          o->proxy_id = DWG_TYPE_PROXY_OBJECT;
          o->class_id = 500 + klass_i;
          o->dwg_version = dwg_version;
          o->maint_version = maint_version;
          o->version = (maint_version << 16) + dwg_version;
          ok = 1;
        }
      else if (is_entity && obj->fixedtype == DWG_TYPE_PROXY_ENTITY
               && obj->tio.entity && obj->tio.entity->tio.PROXY_ENTITY)
        {
          Dwg_Entity_PROXY_ENTITY *o = obj->tio.entity->tio.PROXY_ENTITY;
          o->proxy_id = DWG_TYPE_PROXY_ENTITY;
          o->class_id = 500 + klass_i;
          o->dwg_version = dwg_version;
          o->maint_version = maint_version;
          o->version = (maint_version << 16) + dwg_version;
          ok = 1;
        }
      if (ok && dwg_encode_proxy_dxf (obj, dxf_proxy_root))
        LOG_ERROR ("Failed to add the DXF groups to the proxy of %s",
                   dwg->dwg_class[klass_i].dxfname);
    }
  dwg_free_proxy_dxf (dxf_proxy_root);
  dxf_proxy_root = dxf_proxy_last = NULL;
  return pair;
}

static int
dxf_entities_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  char name[80];
  // or the generated *Model_Space, the first object
  BITCODE_RLL mspace = dwg->header_vars.BLOCK_RECORD_MSPACE
                           ? dwg->header_vars.BLOCK_RECORD_MSPACE->absolute_ref
                           : dwg->object[0].handle.value;
  BITCODE_RLL pspace = dwg->header_vars.BLOCK_RECORD_PSPACE
                           ? dwg->header_vars.BLOCK_RECORD_PSPACE->absolute_ref
                           : 0UL;
  BITCODE_H mspace_ref = dwg_model_space_ref (dwg);
  BITCODE_H pspace_ref
      = pspace ? dwg_add_handleref (dwg, 4, pspace, NULL) : NULL;
  if (!mspace_ref)
    {
      Dwg_Object *ms = dwg_model_space_object (dwg);
      if (ms)
        mspace_ref = dwg_add_handleref (dwg, 4, ms->handle.value, NULL);
    }

  while (pair != NULL && pair->code == 0 && pair->value.s.ptr)
    {
      strncpy (name, pair->value.s.ptr, 79);
      name[79] = '\0';
      entity_alias (name);
      // until 0 ENDSEC
      while (pair != NULL && pair->code == 0 && pair->value.s.ptr
             && ((is_dwg_entity (name) && dxf_class_is_encoded (name)
                  && dxf_class_has_importer (name))
                 || strEQc (name, "DIMENSION")
                 || dxf_class_index (dwg, pair->value.s.ptr, 0x1f2) >= 0))
        {
          const int known
              = (is_dwg_entity (name) && dxf_class_is_encoded (name)
                 && dxf_class_has_importer (name))
                || strEQc (name, "DIMENSION");
          const int proxy_ci
              = known ? -1 : dxf_class_index (dwg, pair->value.s.ptr, 0x1f2);
          char *dxfname = known ? strdup (pair->value.s.ptr) : NULL;
          BITCODE_BL idx = dwg->num_objects;
          // LOG_HANDLE ("dxfname = strdup (%s)\n", dxfname);
          if (idx)
            {
              Dwg_Object *obj = &dwg->object[dwg->num_objects - 1];
              if (!obj->handle.value)
                {
                  BITCODE_RLL next_handle = dxf_next_handle (dwg);
                  dwg_add_handle (&obj->handle, 0, next_handle, obj);
                  LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                             obj->handle.size, obj->handle.value);
                }
            }
          dxf_free_pair (pair);
          // an entity of a class of this DXF which we do not have, or cannot
          // encode
          if (!known)
            pair = new_proxy (dat, dwg, (BITCODE_BL)proxy_ci, 1);
          else
            pair = new_object (name, dxfname, dat, dwg, 0, NULL);
          // new_object owns dxfname now: it is obj->dxfname, or was freed
          dxfname = NULL;
          if (!pair)
            {
              LOG_WARN ("Skipping failed entity \"%s\", continuing\n", name);
              // skip the rest of the object: read pairs until the next 0 code
              while ((pair = dxf_read_pair (dat)) && pair->code != 0)
                dxf_free_pair (pair);
              if (!pair)
                return DWG_ERR_INVALIDDWG; // EOF
              // re-check the while condition with the new 0 code
              if (pair->value.s.ptr)
                {
                  strncpy (name, pair->value.s.ptr, 79);
                  name[79] = '\0';
                  entity_alias (name);
                }
              continue;
            }
          if (pair->code == 0 && pair->value.s.ptr)
            {
              BITCODE_BL last_ent = dwg->num_objects - 1;
              Dwg_Object *obj = &dwg->object[last_ent];
              Dwg_Object_Entity *ent = obj->tio.entity;
              if (!obj->handle.value)
                {
                  BITCODE_RLL next_handle = dxf_next_handle (dwg);
                  dwg_add_handle (&obj->handle, 0, next_handle, obj);
                }
              // FIXUP hack for added VX and VX_CONTROL
              while (obj->supertype != DWG_SUPERTYPE_ENTITY)
                {
                  last_ent--;
                  obj = &dwg->object[last_ent];
                  ent = obj->tio.entity;
                }
              // never file ATTRIB/VERTEX*/SEQEND under a block header:
              // they belong to their parent INSERT/POLYLINE, not the block.
              if (obj->fixedtype != DWG_TYPE_ATTRIB
                  && obj->fixedtype != DWG_TYPE_VERTEX_2D
                  && obj->fixedtype != DWG_TYPE_VERTEX_3D
                  && obj->fixedtype != DWG_TYPE_VERTEX_MESH
                  && obj->fixedtype != DWG_TYPE_VERTEX_PFACE
                  && obj->fixedtype != DWG_TYPE_VERTEX_PFACE_FACE
                  && obj->fixedtype != DWG_TYPE_SEQEND)
                {
                  if (ent->ownerhandle)
                    {
                      if (ent->ownerhandle->absolute_ref == mspace)
                        ent->entmode = 2;
                      else if (pspace
                               && ent->ownerhandle->absolute_ref == pspace)
                        ent->entmode = 1;
                      else if (dwg->header.from_version < R_13b1)
                        {
                          // SEQEND/VERTEX: owner is INSERT/POLYLINE, not
                          // mspace. Inherit entmode from the parent entity.
                          Dwg_Object *owner_obj = dwg_resolve_handle (
                              dwg, ent->ownerhandle->absolute_ref);
                          if (owner_obj && owner_obj->tio.entity)
                            ent->entmode = owner_obj->tio.entity->entmode;
                        }
                      add_to_BLOCK_HEADER (obj, ent->ownerhandle);
                    }
                  // a pre-r13 DXF marks its paper space entities with 67,
                  // they have no owner. Requires the target version.
                  else if (ent->entmode == 1 && pspace_ref
                           && dwg->header.from_version < R_13b1
                           && dwg->header.version >= R_13b1)
                    add_to_BLOCK_HEADER (obj, pspace_ref);
                  else
                    {
                      ent->entmode = 2;
                      add_to_BLOCK_HEADER (obj, mspace_ref);
                    }
                }

              in_postprocess_handles (obj);
              strncpy (name, pair->value.s.ptr, 79);
              name[79] = '\0';
              entity_alias (name);
            }
        }
      if (dwg->num_objects)
        {
          Dwg_Object *obj = &dwg->object[dwg->num_objects - 1];
          if (!obj->handle.value)
            {
              BITCODE_RLL next_handle = dxf_next_handle (dwg);
              dwg_add_handle (&obj->handle, 0, next_handle, obj);
              LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                         obj->handle.size, obj->handle.value);
            }
        }
      DXF_RETURN_ENDSEC (0)
      else LOG_WARN ("Unhandled 0 %s (%s)", name, "entities");
      // skip the groups of this entity
      do
        {
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          DXF_CHECK_EOF;
        }
      while (pair->code != 0);
    }
  dxf_free_pair (pair);
  return 0;
}

// clang-format off
static int
dxf_objects_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  char name[80];
  Dxf_Pair *pair = dxf_read_pair (dat);
  while (pair != NULL)
    {
      while (pair != NULL && pair->code == 0 && pair->value.s.ptr)
        {
          strncpy (name, pair->value.s.ptr, 79);
          name[79] = '\0';
          object_alias (name);
          // LAYOUTPRINTCONFIG is an entity class, but its object is in the
          // OBJECTS section
          // An object of a class which we cannot encode or import is kept as
          // proxy with its DXF groups, as the object of a class we do not
          // have.
          if ((is_dwg_object (name) && dxf_class_is_encoded (name)
               && dxf_class_has_importer (name))
              || strEQc (name, "LAYOUTPRINTCONFIG"))
            {
              char *dxfname = strdup (pair->value.s.ptr);
              // LOG_HANDLE ("dxfname = strdup (%s)\n", dxfname);
              dxf_free_pair (pair);
              pair = new_object (name, dxfname, dat, dwg, 0, NULL);
              // new_object owns dxfname now: it is obj->dxfname, or was freed
              dxfname = NULL;
              if (!pair)
                {
                  LOG_WARN ("Skipping failed object \"%s\", continuing\n",
                           name);
                  while ((pair = dxf_read_pair (dat)) && pair->code != 0)
                    dxf_free_pair (pair);
                  if (!pair)
                    return DWG_ERR_INVALIDDWG; // EOF
                  continue;
                }
            }
          else
            {
              int ci;
              DXF_RETURN_ENDSEC (0);
              // an object class of this DXF, which we do not have
              ci = dxf_class_index (dwg, pair->value.s.ptr, 0x1f3);
              if (ci >= 0)
                {
                  LOG_TRACE ("add %s as proxy object\n", name);
                  dxf_free_pair (pair);
                  pair = new_proxy (dat, dwg, (BITCODE_BL)ci, 0);
                  if (!pair)
                    {
                      LOG_WARN ("Skipping failed object \"%s\", continuing\n",
                               name);
                      while ((pair = dxf_read_pair (dat)) && pair->code != 0)
                        dxf_free_pair (pair);
                      if (!pair)
                        return DWG_ERR_INVALIDDWG;
                    }
                  continue;
                }
              LOG_WARN ("Unhandled 0 %s (%s)", name, "objects");
              dxf_free_pair (pair);
              pair = dxf_read_pair (dat);
              DXF_CHECK_EOF;
            }
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      DXF_CHECK_EOF;
    }
  dxf_free_pair (pair);
  return 0;
}
// clang-format on
// clang-format off

// redirected from ACDSDATA for now
static int
dxf_unknownsection_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  // until 0 ENDSEC
  while (pair)
    {
      while (pair && pair->code == 0 && pair->value.s.ptr)
        {
          DXF_RETURN_ENDSEC (0);
          LOG_WARN ("Unhandled 0 %s (%s)", pair->value.s.ptr,
                    "unknownsection");
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          DXF_CHECK_EOF;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      DXF_CHECK_EOF;
    }
  dxf_free_pair (pair);
  return DWG_ERR_INVALIDTYPE;
}
// clang-format on

// read to THUMBNAIL dwg->thumbnail, size 90. not entity->preview
static int
dxf_thumbnail_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  size_t written = 0;

  while (pair)
    {
      switch (pair->code)
        {
        case 0: // ENDSEC
          dxf_free_pair (pair);
          // Some older binary DXF output included the DWG opening sentinel.
          dwg->thumbnail.byte = 0;
          if (written >= 16
              && !memcmp (dwg->thumbnail.chain,
                          dwg_sentinel (DWG_SENTINEL_THUMBNAIL_BEGIN), 16))
            dwg->thumbnail.byte = 16;
          dwg->thumbnail.size = written - dwg->thumbnail.byte;
          return 0;
        case 90:
          // the 310 hex chunks need two bytes of input per byte
          if (pair->value.l < 0 || !dxf_count_ok (dat, pair->value.l))
            {
              LOG_ERROR ("Invalid PREVIEW.size %ld", pair->value.l);
              dxf_free_pair (pair);
              return 1;
            }
          free (dwg->thumbnail.chain); // a repeated 90
          dwg->thumbnail.byte = 0;
          written = 0;
          dwg->thumbnail.size = pair->value.l; // INT32 => long
          dwg->thumbnail.chain
              = (unsigned char *)calloc (dwg->thumbnail.size, 1);
          if (!dwg->thumbnail.chain)
            {
              dxf_free_pair (pair);
              LOG_ERROR ("Out of memory");
              return DWG_ERR_OUTOFMEM;
            }
          LOG_TRACE ("PREVIEW.size = %" PRIuSIZE "\n", dwg->thumbnail.size);
          break;
        case 310:
          if (pair->value.s.ptr)
            {
              // dxf_read_binary already decoded hex to binary for text DXF
              const size_t blen = pair->value.s.len;
              unsigned char *s = &dwg->thumbnail.chain[written];
              if (blen + written > dwg->thumbnail.size)
                {
                  dxf_free_pair (pair);
                  LOG_ERROR ("PREVIEW.size overflow: %" PRIuSIZE
                             " + written %" PRIuSIZE " > "
                             "size: %" PRIuSIZE,
                             blen, written, dwg->thumbnail.size);
                  return 1;
                }
              memcpy (s, pair->value.s.ptr, blen);
              written += blen;
              LOG_TRACE ("PREVIEW.chain += %" PRIuSIZE " (%" PRIuSIZE
                         "/%" PRIuSIZE ")\n",
                         blen, written, dwg->thumbnail.size);
            }
          break;
        default:
          LOG_ERROR ("Unknown DXF code %d for %s", pair->code,
                     "THUMBNAILIMAGE");
          break;
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      if (!pair)
        break;
    }
  dxf_free_pair (pair);
  return 0;
}

// Assign the SAB data of an ACDSRECORD to its ACIS entity, by the handle.
// Other records, i.e. the thumbnail, are kept for writing. Takes ownership
// of data.
static void
dxf_acds_record (Dwg_Data *restrict dwg, const BITCODE_RLL handle,
                 const BITCODE_RL schidx, unsigned char *restrict data,
                 const size_t size)
{
  Dwg_Object *o = dwg_resolve_handle_silent (dwg, handle);
  Dwg_AcDs_Record *rec;

  if (o && o->supertype == DWG_SUPERTYPE_ENTITY && dwg_obj_is_3dsolid (o)
      && !dwg_obj_set_sab (o, data, size & 0xFFFFFFFF))
    {
      LOG_TRACE ("%s.acis_data = %" PRIuSIZE " [" FORMAT_RLL "]\n", o->name,
                 size, handle);
      return;
    }
  LOG_TRACE ("AcDs data record " FORMAT_RLL ": %" PRIuSIZE
             " bytes, no ACIS entity\n",
             handle, size);
  rec = (Dwg_AcDs_Record *)realloc (
      dwg->acds.records, (dwg->acds.num_records + 1) * sizeof (*rec));
  if (!rec)
    {
      free (data);
      return;
    }
  dwg->acds.records = rec;
  rec = &dwg->acds.records[dwg->acds.num_records++];
  rec->handle = handle;
  rec->schidx = schidx;
  rec->size = size & 0xFFFFFFFF;
  rec->data = data;
}

// SECTION ACDSDATA: 0 ACDSSCHEMA, 0 ACDSRECORD. The constant schemas are
// not read, as we write the same. A record has the schema index 90, the
// handle of the entity 320 and the data size 94, with the SAB data in chunks
// of 310.
static int
dxf_acds_read (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dxf_Pair *pair = dxf_read_pair (dat);
  int in_record = 0;
  BITCODE_RL schidx = 0;
  BITCODE_RLL handle = 0;
  size_t size = 0, written = 0;
  unsigned char *data = NULL;

  while (pair)
    {
      if (pair->code == 0)
        {
          if (in_record && data)
            {
              dxf_acds_record (dwg, handle, schidx, data, written);
              data = NULL;
            }
          in_record
              = pair->value.s.ptr && strEQc (pair->value.s.ptr, "ACDSRECORD");
          schidx = 0;
          handle = 0;
          size = written = 0;
          if (pair->value.s.ptr && strEQc (pair->value.s.ptr, "ENDSEC"))
            {
              dxf_free_pair (pair);
              return 0;
            }
        }
      else if (in_record)
        {
          switch (pair->code)
            {
            case 90:
              schidx = pair->value.l;
              break;
            case 320:
              handle = pair->value.h;
              break;
            case 94:
              free (data);
              size = pair->value.l > 0 ? (size_t)pair->value.l : 0;
              if (!dxf_count_ok (dat, size))
                {
                  LOG_ERROR ("Invalid ACDSRECORD size %" PRIuSIZE, size);
                  dxf_free_pair (pair);
                  return 1;
                }
              data = (unsigned char *)malloc (size ? size : 1);
              written = 0;
              if (!data)
                {
                  dxf_free_pair (pair);
                  LOG_ERROR ("Out of memory");
                  return DWG_ERR_OUTOFMEM;
                }
              break;
            case 310:
              if (pair->value.s.ptr && data)
                {
                  const size_t blen = pair->value.s.len;
                  if (written + blen > size)
                    {
                      LOG_ERROR ("ACDSRECORD data overflow: %" PRIuSIZE
                                 " + written %" PRIuSIZE " > size: %" PRIuSIZE,
                                 blen, written, size);
                      free (data);
                      data = NULL;
                      in_record = 0;
                    }
                  else
                    {
                      memcpy (&data[written], pair->value.s.ptr, blen);
                      written += blen;
                    }
                }
              break;
            default: // the constant 2 name, 280
              break;
            }
        }
      dxf_free_pair (pair);
      pair = dxf_read_pair (dat);
      DXF_CHECK_EOF;
    }
  free (data);
  return 0;
}

static void
resolve_postponed_header_refs (Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  uint32_t i;
  LOG_TRACE ("resolve %d postponed header ref names:\n", header_hdls->nitems);
  for (i = 0; i < header_hdls->nitems; i++)
    {
      char *field = header_hdls->items[i].field;
      Dxf_Pair p = { .code = 0, .type = DWG_VT_STRING };
      BITCODE_H hdl = NULL;
      p.value.s.ptr = header_hdls->items[i].name;
      if (!p.value.s.ptr || !*p.value.s.ptr)
        {
          LOG_WARN ("HEADER.%s empty dxf:%d", field, (int)p.code);
          continue;
        }
      p.code = header_hdls->items[i].code;
      if (strEQc (field, "DIMSTYLE"))
        p.code = 3; // special handling in find_tablehandle()
      else if (strstr (field, "UCS"))
        p.code = 345;
      hdl = find_tablehandle (dwg, &p);
      if (hdl)
        {
          if (hdl->handleref.code != 5)
            hdl = dwg_add_handleref (dwg, 5, hdl->absolute_ref, NULL);
          dwg_dynapi_header_set_value (dwg, field, &hdl, 1);
          LOG_TRACE ("HEADER.%s %s => " FORMAT_REF " [H %d]\n", field,
                     p.value.s.ptr, ARGS_REF (hdl), (int)p.code);
        }
      else if (strEQc (field, "CMLSTYLE"))
        {
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr, "MLINESTYLE");
          if (hdl)
            {
              if (hdl->handleref.code != 5)
                hdl = dwg_add_handleref (dwg, 5, hdl->absolute_ref, NULL);
              dwg_dynapi_header_set_value (dwg, field, &hdl, 1);
              LOG_TRACE ("HEADER.%s %s => " FORMAT_REF " [H %d]\n", field,
                         p.value.s.ptr, ARGS_REF (hdl), (int)p.code);
            }
          else
            LOG_TRACE (
                "Unknown HEADER.%s %s dxf:%d (will be resolved later)\n",
                field, p.value.s.ptr, (int)p.code);
        }
      else
        LOG_WARN ("Unknown HEADER.%s %s dxf:%d", field, p.value.s.ptr,
                  (int)p.code);
    }
}

// i.e. layer or block name
static void
resolve_postponed_object_refs (Dwg_Data *restrict dwg)
{
  uint32_t i;
  LOG_TRACE ("resolve %d postponed object ref names:\n", obj_hdls->nitems);
  for (i = 0; i < obj_hdls->nitems; i++)
    {
      char *field = obj_hdls->items[i].field;
      Dxf_Pair p = { .code = 0, .type = DWG_VT_STRING };
      BITCODE_H hdl = NULL;
      int objid = obj_hdls->items[i].code;
      Dwg_Object *obj = &dwg->object[objid];
      int is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;

      p.value.s.ptr = obj_hdls->items[i].name;
      if (!p.value.s.ptr || !*p.value.s.ptr)
        {
          LOG_WARN ("%s.%s empty", obj->name, field);
          continue;
        }
      // TODO find field type => dxf code
      if (strEQc (field, "block_header") || strEQc (field, "block"))
        hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr, "BLOCK");
      else if (strEQc (field, "style"))
        {
          if (is_entity)
            p.code = 7;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr, "STYLE");
        }
      else if (strEQc (field, "dimstyle"))
        {
          if (is_entity)
            p.code = 3;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr, "DIMSTYLE");
        }
      else if (strEQc (field, "layer"))
        {
          if (is_entity)
            p.code = 8;
          hdl = find_tablehandle (dwg, &p);
        }
      else if (strEQc (field, "ltype"))
        {
          if (is_entity)
            p.code = 6;
          hdl = find_tablehandle (dwg, &p);
        }
      else if (strEQc (field, "material")
               && (is_entity || obj->fixedtype == DWG_TYPE_LAYER))
        {
          if (is_entity)
            p.code = 347;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr, "MATERIAL");
        }
      else if (is_entity && strEQc (field, "shadow"))
        {
          p.code = 361;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr, "SHADOW");
        }
      else if (strEQc (field, "plotstyle")
               && (is_entity || obj->fixedtype == DWG_TYPE_LAYER))
        {
          if (is_entity)
            p.code = 390;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr,
                                             "PLOTSTYLENAME");
        }
      else if (is_entity && strEQc (field, "full_visualstyle"))
        {
          p.code = 348;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr,
                                             "VISUALSTYLE");
        }
      else if (is_entity && strEQc (field, "face_visualstyle"))
        {
          p.code = 348;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr,
                                             "VISUALSTYLE");
        }
      else if (is_entity && strEQc (field, "edge_visualstyle"))
        {
          p.code = 348;
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr,
                                             "VISUALSTYLE");
        }
      else if (obj->fixedtype == DWG_TYPE_LAYER
               && strEQc (field, "visualstyle"))
        {
          hdl = dxf_find_tablehandle_silent (dwg, p.value.s.ptr,
                                             "VISUALSTYLE");
        }
      // TODO: check if DXF by name:
      // background, named_ucs, base_ucs, shadeplot, sun, livesection (VIEW,
      // VIEWPORT)
      else
        LOG_WARN ("missing code for %s", field);
      if (hdl)
        {
          Dwg_Object_APPID *_obj = obj->tio.object->tio.APPID;
          if (hdl->handleref.code != 5)
            {
              BITCODE_RSd saved_r11_idx = hdl->r11_idx;
              hdl = dwg_add_handleref (dwg, 5, hdl->absolute_ref, NULL);
              hdl->r11_idx = saved_r11_idx; // preserve table index for pre-R13
            }
          if (p.code > 0)
            dwg_dynapi_common_set_value (_obj, field, &hdl, 0);
          else
            dwg_dynapi_entity_set_value (_obj, obj->name, field, &hdl, 0);
          LOG_TRACE ("%s.%s %s => " FORMAT_REF " [H %d]\n", obj->name, field,
                     p.value.s.ptr, ARGS_REF (hdl), (int)p.code);
        }
      else
        LOG_WARN ("Unknown %s.%s %s", obj->name, field, p.value.s.ptr);
    }
}

/* A DXF without HEADER refers to layers by name, which its TABLES may not
   have. Add the missing ones, as other readers do, not to lose them. */
static void
dxf_add_missing_layers (Dwg_Data *restrict dwg)
{
  uint32_t i;
  BITCODE_H seed = dwg->header_vars.HANDSEED;

  for (i = 0; i < obj_hdls->nitems; i++)
    {
      const char *name = obj_hdls->items[i].name;
      Dwg_Object_LAYER *layer;
      if (!name || !*name || strNE (obj_hdls->items[i].field, "layer")
          || dwg_find_tablehandle_silent (dwg, name, "LAYER"))
        continue;
      // the generated handles so far are higher than the scanned HANDSEED
      if (seed)
        seed->absolute_ref = seed->handleref.value = dwg_next_handle (dwg);
      layer = dwg_add_LAYER (dwg, name);
      if (!layer)
        continue;
      LOG_TRACE ("add missing LAYER %s\n", name);
      layer->color.index = 7;
      // the add API has the fixed PLACEHOLDER handle of a new document
      layer->plotstyle = NULL;
    }
}

// clang-format off
#  define CHECK_DICTIONARY_HDR(name)                                          \
    if (!vars->DICTIONARY_##name)                                             \
      {                                                                       \
        vars->DICTIONARY_##name = dwg_find_dictionary (dwg, #name);           \
        if (vars->DICTIONARY_##name)                                          \
          LOG_TRACE ("HEADER.DICTIONARY_" #name " = " FORMAT_REF "\n",        \
                     ARGS_REF (vars->DICTIONARY_##name));                     \
        /* the fallback prepends ACAD_; skip it when the name already      \
           carries the prefix (ACAD_GROUP, ACAD_MLINESTYLE), else we'd     \
           search for a doubled ACAD_ACAD_ prefix that can never exist */  \
        else if (!memBEGINc (#name, "ACAD_")                                  \
                 && (vars->DICTIONARY_##name                                  \
                     = dwg_find_dictionary (dwg, "ACAD_" #name)))             \
          LOG_TRACE ("HEADER.DICTIONARY_" #name " = " FORMAT_REF "\n",        \
                     ARGS_REF (vars->DICTIONARY_##name));                     \
      } /* set owner to NOD 4.1.C */                                          \
    obj = dwg_ref_object (dwg, vars->DICTIONARY_##name);                      \
    if (obj && obj->tio.object && obj->fixedtype == DWG_TYPE_DICTIONARY)      \
      {                                                                       \
        Dwg_Object_Object *_obj = obj->tio.object;                            \
        if (!_obj->ownerhandle || !_obj->ownerhandle->absolute_ref)           \
          {                                                                   \
            Dwg_Object *nod                                                   \
                = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);            \
            BITCODE_RLL nod_hdl = nod ? nod->handle.value : UINT64_C (0xC);   \
            bool is_abs = obj->handle.value >= 0x19;                          \
            _obj->ownerhandle                                                 \
                = dwg_add_handleref (dwg, 4, nod_hdl, is_abs ? NULL : obj);   \
          }                                                                   \
      }
// clang-format on

static void
resolve_header_dicts (Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  Dwg_Object *obj;

  if (!vars->DICTIONARY_NAMED_OBJECT)
    {
      Dwg_Object_DICTIONARY *nod;
      BITCODE_RLL hdl = UINT64_C (0xC);
      obj = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY); // the NOD
      if (!obj)
        {
          int error;
          nod = dwg_add_DICTIONARY (dwg, NULL, "NAMED_OBJECT", 0UL);
          obj = dwg_obj_generic_to_object (nod, &error);
          if (obj)
            hdl = obj->handle.value;
        }
      else
        hdl = obj->handle.value;
      vars->DICTIONARY_NAMED_OBJECT = dwg_add_handleref (dwg, 3, hdl, NULL);
    }
  // only possible after OBJECTS
  CHECK_DICTIONARY_HDR (ACAD_GROUP)
  CHECK_DICTIONARY_HDR (ACAD_MLINESTYLE)
  if (dwg->header.from_version >= R_2000)
    {
      CHECK_DICTIONARY_HDR (LAYOUT)
      CHECK_DICTIONARY_HDR (PLOTSETTINGS)
      CHECK_DICTIONARY_HDR (PLOTSTYLENAME)
    }
  if (dwg->header.from_version >= R_2004)
    {
      CHECK_DICTIONARY_HDR (MATERIAL)
      CHECK_DICTIONARY_HDR (COLOR)
    }
  if (dwg->header.from_version >= R_2007)
    {
      CHECK_DICTIONARY_HDR (VISUALSTYLE)
    }
}
#  undef CHECK_DICTIONARY_HDR

static void
resolve_postponed_eed_refs (Dwg_Data *restrict dwg)
{
  LOG_TRACE ("resolve %d postponed eed APPID refs\n", eed_hdls->nitems);
  for (uint32_t i = 0; i < eed_hdls->nitems; i++)
    {
      char *name = eed_hdls->items[i].name;
      char *u8 = dxf_to_utf8 (dwg, name);
      BITCODE_H ref = dwg_find_tablehandle (dwg, u8, "APPID");
      dxf_free_utf8 (u8, name);
      if (ref)
        {
          // copy to eed[i].handle. need: objid + eed[i]
          BITCODE_RL objid;
          Dwg_Eed *eed;
          int j = (int)eed_hdls->items[i].code;
          sscanf (eed_hdls->items[i].field, "%d", &objid);
          if (objid <= 0 || objid >= dwg->num_objects)
            {
              LOG_ERROR ("Skip invalid postponed eed APPID %s",
                         eed_hdls->items[i].field);
              continue;
            }
          eed = dwg->object[objid].tio.object->eed;
          if (!eed || j >= (int)dwg->object[objid].tio.object->num_eed)
            {
              LOG_ERROR ("Skip invalid postponed APPID eed[%d]", j);
              continue;
            }
          memcpy (&eed[j].handle, &ref->handleref, sizeof (Dwg_Handle));
          eed[j].handle.code = 5;
          LOG_TRACE (
              "postponed %s[%d]->eed[%d].handle for APPID.%s => " FORMAT_H
              " [H]\n",
              dwg->object[objid].name, objid, j, name, ARGS_H (eed[j].handle));
        }
      else
        LOG_WARN ("Unknown eed[].handle for APPID.%s", name);
    }
}

/* The color book name (DXF 430) of an entity color. The DWG has no names there
   but the handle of a DBCOLOR in the ACAD_COLOR dictionary (flag 0x40), with
   the key "BOOK$NAME". Find that, or add it. The names are dropped before
   r2004. */
static void
dxf_resolve_entity_colors (Dwg_Data *restrict dwg)
{
  BITCODE_BL i;
  for (i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Color *color;
      BITCODE_H dictref;
      BITCODE_RLL absolute_ref = 0;
      char *book, *name;
      char key[512];

      if (dwg->object[i].supertype != DWG_SUPERTYPE_ENTITY
          || !dwg->object[i].tio.entity)
        continue;
      color = &dwg->object[i].tio.entity->color;
      if (!color->name && !color->book_name)
        continue;
      book = color->book_name ? bit_T_to_utf8 (color->book_name) : NULL;
      name = color->name ? bit_T_to_utf8 (color->name) : NULL;
      snprintf (key, sizeof (key), "%s%s%s", book && *book ? book : "",
                book && *book ? "$" : "", name ? name : "");
      if (book)
        bit_free_T_utf8 (book, color->book_name);
      if (name)
        bit_free_T_utf8 (name, color->name);
      if (dwg->header.version >= R_2004 && *key)
        {
          BITCODE_H hdl = NULL;
          dictref = dwg_find_dictionary (dwg, "ACAD_COLOR");
          if (dictref)
            hdl = dwg_find_dicthandle (dwg, dictref, key);
          if (hdl)
            absolute_ref = hdl->absolute_ref;
          else
            {
              Dwg_Object_DBCOLOR *dbcolor;
              Dwg_Object *dbobj;
              int err;
              BITCODE_H seed = dwg->header_vars.HANDSEED;
              if (seed)
                seed->absolute_ref = seed->handleref.value
                    = dwg_next_handle (dwg);
              dbcolor = dwg_add_DBCOLOR (dwg, color);
              dbobj
                  = dbcolor ? dwg_obj_generic_to_object (dbcolor, &err) : NULL;
              if (dbobj)
                absolute_ref = dbobj->handle.value;
              LOG_TRACE ("add DBCOLOR %s\n", key);
            }
        }
      // the objects may have moved
      color = &dwg->object[i].tio.entity->color;
      free (color->name);
      free (color->book_name);
      color->name = color->book_name = NULL;
      if (absolute_ref)
        {
          color->handle = dwg_add_handleref (dwg, 5, absolute_ref, NULL);
          color->flag |= 0x40;
          LOG_TRACE ("%s.color.handle %s => " FORMAT_REF " [H 430]\n",
                     dwg->object[i].name, key, ARGS_REF (color->handle));
        }
    }
}

EXPORT int
dwg_read_dxf (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  // const int minimal = dwg->opts & DWG_OPTS_MINIMAL;
  Dxf_Pair *pair = NULL;
  int error = 0;
  int seen_header = 0; // a repeated HEADER would overwrite its allocations
  int prepared = 0;    // defaults for a missing HEADER, $HANDSEED
  BITCODE_RLL ms_hdl = 0;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  dat->lineno = -1;
  if (!dat->chain && dat->fh)
    {
      error = dat_read_stream (dat, dat->fh);
      if (error >= DWG_ERR_CRITICAL)
        return error;
      if (dat->size >= 22
          && !memcmp (dat->chain, "AutoCAD Binary DXF",
                      sizeof ("AutoCAD Binary DXF") - 1))
        {
          dat->opts |= DWG_OPTS_DXFB;
          dat->byte = 22;
          // auto-detect pre-R14 (1-byte group codes) vs R14+ (2-byte)
          // After sentinel, code 0 for SECTION: pre-R14 has 0x00 'S',
          // R14+ has 0x00 0x00 'S'
          if (dat->size > 23 && dat->chain[23] != 0)
            dat->version = R_13;
          else
            dat->version = R_14;
        }
    }
  if (dat->size < 256)
    {
      LOG_ERROR ("DXF input too small, %" PRIuSIZE " byte.\n", dat->size);
      return DWG_ERR_IOERROR;
    }
  /* Fail early on DWG */
  if (!memcmp (dat->chain, "AC10", 4) || !memcmp (dat->chain, "AC1.", 4)
      || !memcmp (dat->chain, "AC2.10", 4) || !memcmp (dat->chain, "MC0.0", 4))
    {
      LOG_ERROR ("This is a DWG, not a DXF\n");
      return DWG_ERR_INVALIDDWG;
    }
  dat->opts |= DWG_OPTS_INDXF;
  dwg->opts |= DWG_OPTS_INDXF;
  // num_dxf_objs = 0;
  // size_dxf_objs = 1000;
  // dxf_objs = (Dxf_Objs *)malloc (1000 * sizeof (Dxf_Objs));
  if (!dwg->object_map)
    dwg->object_map = hash_new (dat->size / 1000);
  // cannot rely on ref->obj during realloc's
  dwg->dirty_refs = 1;

  tblcache_free (); // not the names of the previous DXF
  header_hdls = new_array_hdls (16);
  eed_hdls = new_array_hdls (16);
  obj_hdls = new_array_hdls (16);
  // not the ones of the previous DXF
  dxf_polyline_2d = 0;
  appid_obj = NULL;

  // the handles which the objects added by the importer may not take
  dxf_scan_handles (dat);
  // start with the BLOCK_HEADER at objid 0
  if (!dwg->num_objects)
    {
      Dwg_Object *obj;
      Dwg_Object_BLOCK_HEADER *_obj;
      char *dxfname = strdup ((char *)"BLOCK_HEADER");
      NEW_OBJECT (dwg, obj);
      ADD_OBJECT1 (BLOCK_HEADER, BLOCK_HEADER);
      // dwg->header.version probably here still unknown. <r2000: 0x17
      // later fixed up when reading $ACADVER and the BLOCK_HEADER.name
      _obj->name = dwg_add_u8_input (dwg, "*Model_Space");
      LOG_TRACE ("%s.name = %s [TV 2]\n", dxfname, T_STR (_obj->name));
      _obj->is_xref_ref = 1;
      obj->tio.object->is_xdic_missing = 1;
      // the real *Model_Space handle, or one which the DXF does not use
      ms_hdl = dxf_hdls.mspace;
      dwg_add_handle (&obj->handle, 0,
                      ms_hdl ? ms_hdl : dxf_free_handle (dwg, 0x1F), obj);
      LOG_TRACE ("%s.handle = (0.%d." FORMAT_HV ")\n", obj->name,
                 obj->handle.size, obj->handle.value);
      obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, 1, NULL);
      LOG_TRACE ("%s.ownerhandle = " FORMAT_REF " [H 330]\n", dxfname,
                 ARGS_REF (obj->tio.object->ownerhandle));
    }

  while (dat->byte < dat->size)
    {
      pair = dxf_read_pair (dat);
      DXF_BREAK_EOF;
      pair = dxf_expect_code (dat, pair, 0);
      DXF_BREAK_EOF;
      if (pair->type == DWG_VT_STRING && strEQc (pair->value.s.ptr, "SECTION"))
        {
          dxf_free_pair (pair);
          pair = dxf_read_pair (dat);
          DXF_BREAK_EOF;
          pair = dxf_expect_code (dat, pair, 2);
          DXF_BREAK_EOF;
          if (!prepared && pair->value.s.ptr
              && (seen_header || strNE (pair->value.s.ptr, "HEADER")))
            {
              prepared = 1;
              dxf_prepare_sections (dat, dwg, seen_header, ms_hdl != 0);
            }
          if (!pair->value.s.ptr)
            {
              LOG_ERROR ("Expected SECTION string code 2, got code %d",
                         pair->code);
              dxf_free_pair (pair);
              pair = NULL;
              break;
            }
          else if (strEQc (pair->value.s.ptr, "HEADER") && !seen_header)
            {
              seen_header = 1;
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_header_read (dat, dwg);
              if (error > DWG_ERR_CRITICAL)
                goto error;
              dxf_fixup_header (dat, dwg);
              // skip minimal DXF
              /*
              if (!dwg->header_vars.DIMPOST) // T in all versions
                {
                  LOG_ERROR ("Unsupported minimal DXF");
                  return DWG_ERR_INVALIDDWG;
                }
              */
            }
          else if (strEQc (pair->value.s.ptr, "CLASSES"))
            {
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_classes_read (dat, dwg);
              if (error > DWG_ERR_CRITICAL)
                goto error;
            }
          else if (strEQc (pair->value.s.ptr, "TABLES"))
            {
              BITCODE_H hdl;
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_tables_read (dat, dwg);
              if (error > DWG_ERR_CRITICAL)
                goto error;

              resolve_postponed_header_refs (dwg);
              resolve_postponed_eed_refs (dwg);

              // should not happen
              if (!dwg->header_vars.LTYPE_BYLAYER
                  && (hdl = dwg_find_tablehandle_silent (
                          dwg, (char *)"ByLayer", "LTYPE")))
                dwg->header_vars.LTYPE_BYLAYER
                    = dwg_add_handleref (dwg, 5, hdl->handleref.value, NULL);
              // should not happen
              if (!dwg->header_vars.LTYPE_BYBLOCK
                  && (hdl = dwg_find_tablehandle_silent (
                          dwg, (char *)"ByBlock", "LTYPE")))
                dwg->header_vars.LTYPE_BYBLOCK
                    = dwg_add_handleref (dwg, 5, hdl->handleref.value, NULL);
              // but this is needed
              if (!dwg->header_vars.LTYPE_CONTINUOUS
                  && (hdl = dwg_find_tablehandle_silent (
                          dwg, (char *)"Continuous", "LTYPE")))
                dwg->header_vars.LTYPE_CONTINUOUS
                    = dwg_add_handleref (dwg, 5, hdl->handleref.value, NULL);
            }
          else if (strEQc (pair->value.s.ptr, "BLOCKS"))
            {
              BITCODE_H hdl;
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_blocks_read (dat, dwg);
              if (error > DWG_ERR_CRITICAL)
                goto error;

              // resolve_postponed_header_refs (dwg);
              if (!dwg->header_vars.BLOCK_RECORD_PSPACE
                  && (hdl = dwg_find_tablehandle_silent (
                          dwg, (char *)"*Paper_Space", "BLOCK")))
                dwg->header_vars.BLOCK_RECORD_PSPACE
                    = dwg_add_handleref (dwg, 5, hdl->handleref.value, NULL);
              if (!dwg->header_vars.BLOCK_RECORD_MSPACE
                  && (hdl = dwg_find_tablehandle_silent (
                          dwg, (char *)"*Model_Space", "BLOCK")))
                dwg->header_vars.BLOCK_RECORD_MSPACE
                    = dwg_add_handleref (dwg, 5, hdl->handleref.value, NULL);
            }
          else if (strEQc (pair->value.s.ptr, "ENTITIES"))
            {
              dxf_free_pair (pair);
              pair = NULL;
              if (!seen_header && dwg->header.version >= R_13b1)
                dxf_add_missing_layers (dwg); // of the BLOCKS
              resolve_postponed_object_refs (dwg);
              error = dxf_entities_read (dat, dwg);
              if (error > DWG_ERR_CRITICAL)
                goto error;
            }
          else if (strEQc (pair->value.s.ptr, "OBJECTS"))
            {
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_objects_read (dat, dwg);
              if (error > DWG_ERR_CRITICAL)
                goto error;
              resolve_header_dicts (dwg);
            }
          else if (strEQc (pair->value.s.ptr, "THUMBNAILIMAGE"))
            {
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_thumbnail_read (dat, dwg);
            }
          else if (strEQc (pair->value.s.ptr, "ACDSDATA"))
            {
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_acds_read (dat, dwg);
            }
          else // if (strEQc (pair->value.s.ptr, ""))
            {
              LOG_WARN ("SECTION %s ignored for now", pair->value.s.ptr);
              dxf_free_pair (pair);
              pair = NULL;
              error = dxf_unknownsection_read (dat, dwg);
            }
        }
      else
        {
          LOG_ERROR ("Expected string SECTION");
          dxf_free_pair (pair);
        }
    }
  if (pair != NULL && pair->code == 0 && pair->value.s.ptr != NULL
      && strEQc (pair->value.s.ptr, "EOF"))
    ;
  else if (dat->byte >= dat->size || (pair == NULL))
    error |= DWG_ERR_IOERROR;
  dxf_free_pair (pair);
  // without HEADER complete the tables and objects for the target version
  if (prepared && !seen_header && dwg->header.version >= R_13b1)
    {
      dxf_add_missing_layers (dwg);
      dwg_complete_Document (dwg, 1);
    }
  resolve_postponed_header_refs (dwg);
  resolve_postponed_object_refs (dwg);
  dxf_resolve_entity_colors (dwg);
  LOG_HANDLE ("Resolving pointers from ObjectRef vector:\n");
  dwg_resolve_objectrefs_silent (dwg);
  dxf_free_hdls ();
  if (dwg->header.version <= R_2000
      && (dwg->header.from_version > R_2000 || (dwg->opts & DWG_OPTS_INDXF)))
    dwg_fixup_BLOCKS_entities (dwg);
  LOG_TRACE ("import from DXF\n");
  if (error > DWG_ERR_CRITICAL)
    return error;
  else
    return dwg->num_objects ? 1 : 0;

error:
  dwg->dirty_refs = 0;
  dxf_free_hdls ();
  return error;
}

EXPORT int
dwg_read_dxfb (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  dwg->opts |= DWG_OPTS_DXFB; // binary
  dat->opts |= DWG_OPTS_DXFB;
  if (dat->size >= 22
      && !memcmp (dat->chain, "AutoCAD Binary DXF",
                  sizeof ("AutoCAD Binary DXF") - 1))
    {
      if (dat->byte < 22)
        dat->byte = 22;
      // auto-detect pre-R14 (1-byte group codes) vs R14+ (2-byte)
      // After sentinel, code 0 for SECTION: pre-R14 has 0x00 'S',
      // R14+ has 0x00 0x00 'S'
      if (dat->size > 23 && dat->chain[23] != 0)
        dat->version = R_13;
      else
        dat->version = R_14;
    }
  return dwg_read_dxf (dat, dwg);
}

#endif // DISABLE_DXF

#undef IS_INDXF
