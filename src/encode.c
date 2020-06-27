/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2009-2010,2018-2026 Free Software Foundation, Inc.         */
/*  Copyright (C) 2010 Thien-Thi Nguyen                                      */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * encode.c: encoding functions to write a DWG
 * written by Felipe Castro
 * modified by Felipe Corrêa da Silva Sances
 * modified by Rodrigo Rodrigues da Silva
 * modified by Thien-Thi Nguyen
 * modified by Till Heuschmann
 * modified by Anderson Pierre Cardoso
 * modified and rewritten by Reini Urban
 */

#define ENCODE_PATCH_RSSIZE

#include "config.h"
#ifdef __STDC_ALLOC_LIB__
#  define __STDC_WANT_LIB_EXT2__ 1 /* for strdup */
#else
#  define _USE_BSD 1
#endif
#ifndef _DEFAULT_SOURCE
#  define _DEFAULT_SOURCE 1 /* for__USE_MISC byteswap.h */
#endif
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include <limits.h>
#if defined HAVE_CTYPE_H || defined _MSC_VER
#  include <ctype.h>
#endif
#ifdef HAVE_WCTYPE_H
#  include <wctype.h>
#endif

#include "common.h"
#include "bits.h"
#include "dwg.h"
#include "encode.h"
#include "decode.h"
#include "classes.h"
#include "dynapi.h"
#include "free.h"

// from dwg_api
BITCODE_T dwg_add_u8_input (Dwg_Data *restrict dwg,
                            const char *restrict u8str);
Dwg_Object_APPID *dwg_add_APPID (Dwg_Data *restrict dwg,
                                 const char *restrict name);
Dwg_Object_VX_TABLE_RECORD *dwg_add_VX (Dwg_Data *restrict dwg,
                                        const char *restrict name);
Dwg_Object_DIMSTYLE *dwg_add_DIMSTYLE (Dwg_Data *restrict dwg,
                                       const char *restrict name);
BITCODE_RLL dwg_obj_generic_handlevalue (void *_obj);
EXPORT int dwg_complete_Document (Dwg_Data *restrict dwg,
                                  const int header_vars);
EXPORT int dwg_upconvert_preR13 (Dwg_Data *restrict dwg);
Dwg_Object *dwg_obj_generic_to_object (const void *restrict obj,
                                       int *restrict error);

static int encode_preR13_section (const Dwg_Section_Type_r11 id,
                                  Bit_Chain *restrict dat,
                                  Dwg_Data *restrict dwg);
// static void downconvert_relative_handle (BITCODE_H handle,
//                                          Dwg_Object *restrict obj);

/* the current version per spec block */
static Dwg_Version_Type cur_ver = R_INVALID;
static BITCODE_BL rcount1 = 0, rcount2 = 0;

static size_t
bit_umc_size (BITCODE_UMC value)
{
  unsigned char bytes[10] = { 0 };
  Bit_Chain dat = EMPTY_CHAIN (sizeof (bytes));

  dat.chain = bytes;
  bit_write_UMC (&dat, value);
  return dat.byte + (dat.bit ? 1 : 0);
}

/* section_order: A static array of section types.
   SECTION_R13_SIZE is the size and the sentinel.
 */
#define SECTION_R13_SIZE 7U
static Dwg_Section_Type_r13 section_order[SECTION_R13_SIZE]
#ifndef __cplusplus
    = { 0 }
#endif
;

#ifdef USE_TRACING
/* This flag means we have checked the environment variable
   LIBREDWG_TRACE and set `loglevel' appropriately.  */
static bool env_var_checked_p;
#endif /* USE_TRACING */
#define DWG_LOGLEVEL loglevel

#include "logging.h"

/*--------------------------------------------------------------------------------
 * spec MACROS
 */

#define ACTION encode
#define IS_ENCODER

#include "enc_macros.h"

/* field macros and obj_flush_hdlstream now in enc_macros.h */

#if 0
/** See dec_macro.h instead.
   Returns -1 if not added, else returns the new objid.
   Does a complete handleref rescan to invalidate and resolve
   all internal obj pointers after a object[] realloc.
*/
EXPORT long dwg_add_##token (Dwg_Data * dwg)    \
{                                               \
  Bit_Chain dat = { 0 };                        \
  BITCODE_BL num_objs  = dwg->num_objects;      \
  int error = 0;                                \
  dat.size = sizeof(Dwg_Entity_##token) + 40;   \
  LOG_INFO ("Add entity " #token " ")           \
  dat.chain = calloc (dat.size, 1);             \
  dat.version = dwg->header.version;            \
  dat.from_version = dwg->header.from_version;  \
  bit_write_MS (&dat, dat.size);                \
  if (dat.version >= R_2010) {                  \
    /* FIXME: should be UMC handlestream_size */\
    bit_write_UMC (&dat, 8*sizeof(Dwg_Entity_##token)); \
    bit_write_BOT &dat, DWG_TYPE_##token);      \
  } else {                                      \
    bit_write_BS (&dat, DWG_TYPE_##token);      \
  }                                             \
  bit_set_position (&dat, 0);                   \
  error = dwg_decode_add_object (dwg, &dat, &dat, 0);\
  if (-1 == error)                              \
    dwg_resolve_objectrefs_silent (dwg);        \
  if (num_objs == dwg->num_objects)             \
    return -1;                                  \
  else                                          \
    return (long)dwg->num_objects;              \
}

EXPORT long dwg_add_##token (Dwg_Data * dwg)     \
{                                                \
  Bit_Chain dat = { 0 };                         \
  int error = 0;                                 \
  BITCODE_BL num_objs  = dwg->num_objects;       \
  dat.size = sizeof(Dwg_Object_##token) + 40;    \
  LOG_INFO ("Add object " #token " ")            \
  dat.chain = calloc (dat.size, 1);              \
  dat.version = dwg->header.version;             \
  dat.from_version = dwg->header.from_version;   \
  bit_write_MS (&dat, dat.size);                 \
  if (dat.version >= R_2010) {                   \
    /* FIXME: should be UMC handlestream_size */ \
    bit_write_UMC (&dat, 8*sizeof(Dwg_Object_##token)); \
    bit_write_BOT (&dat, DWG_TYPE_##token);      \
  } else {                                       \
    bit_write_BS (&dat, DWG_TYPE_##token);       \
  }                                              \
  bit_set_position(&dat, 0);                     \
  error = dwg_decode_add_object(dwg, &dat, &dat, 0);\
  if (-1 ==  error) \
    dwg_resolve_objectrefs_silent(dwg);          \
  if (num_objs == dwg->num_objects)              \
    return -1;                                   \
  else                                           \
    return (long)dwg->num_objects;               \
}

#endif

// clang-format off
#define DWG_ENTITY(token)                                                     \
  static int dwg_encode_##token##_private (                                   \
      Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,                 \
      Dwg_Object *restrict obj);                                              \
  static int dwg_encode_##token (Bit_Chain *restrict dat,                     \
                                 Dwg_Object *restrict obj)                    \
  {                                                                           \
    int error;                                                                \
    Bit_Chain _hdl_dat = { 0 };                                               \
    Bit_Chain _str_dat = { 0 };                                               \
    Bit_Chain *hdl_dat = &_hdl_dat; /* a new copy */                          \
    Bit_Chain *str_dat;                                                       \
    LOG_INFO ("Encode entity " #token "\n");                                  \
    bit_chain_init_dat (hdl_dat, 128, dat);                                   \
    if (dat->version >= R_2007) {                                             \
      bit_chain_init_dat (&_str_dat, 128, dat);                               \
      str_dat = &_str_dat;                                                    \
    } else {                                                                  \
      str_dat = dat;                                                          \
    }                                                                         \
    error = dwg_encode_entity (obj, dat, hdl_dat, str_dat);                   \
    if (error)                                                                \
      {                                                                       \
        LOG_HANDLE ("Early DWG_ENTITY exit\n");                               \
        if (hdl_dat != dat && hdl_dat->chain != dat->chain)                   \
          bit_chain_free (hdl_dat);                                           \
        if (str_dat != dat && str_dat->chain)                                 \
          bit_chain_free (str_dat);                                           \
        return error;                                                         \
      }                                                                       \
    error = dwg_encode_##token##_private (dat, hdl_dat, str_dat, obj);        \
    if (hdl_dat != dat && hdl_dat->chain                                      \
        && hdl_dat->chain != dat->chain)                                      \
      {                                                                       \
        /* _private returned early (VALUEOUTOFBOUNDS, aborted repeat)        \
           before DWG_ENTITY_END could free the per-object streams */        \
        LOG_HANDLE ("Early exit bypassed DWG_ENTITY_END\n");                  \
        bit_chain_free (hdl_dat);                                             \
      }                                                                       \
    if (str_dat != dat && str_dat->chain)                                     \
      bit_chain_free (str_dat);                                               \
    dwg_encode_unknown_rest (dat, obj);                                       \
    return error;                                                             \
  }                                                                           \
  static int dwg_encode_##token##_private (                                   \
      Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,                 \
      Dwg_Object *restrict obj)                                               \
  {                                                                           \
    int error = 0;                                                            \
    BITCODE_BL vcount, rcount3, rcount4;                                      \
    Dwg_Data *dwg = obj->parent;                                              \
    Dwg_Object_Entity *_ent = obj->tio.entity;                                \
    Dwg_Entity_##token *_obj = _ent->tio.token;
// clang-format on

#define DWG_ENTITY_END                                                        \
  if (hdl_dat->byte > dat->byte)                                              \
    {                                                                         \
      dat->byte = hdl_dat->byte;                                              \
      dat->bit = hdl_dat->bit;                                                \
    }                                                                         \
  if (hdl_dat != dat && hdl_dat->chain != dat->chain)                         \
    bit_chain_free (hdl_dat);                                                 \
  if (str_dat != dat && str_dat->chain)                                       \
    bit_chain_free (str_dat);                                                 \
  return error;                                                               \
  }

/** Returns -1 if not added, else returns the new objid.
   Does a complete handleref rescan to invalidate and resolve
   all internal obj pointers after a object[] realloc.
*/
#define DWG_OBJECT(token)                                                     \
  static int dwg_encode_##token##_private (                                   \
      Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,                 \
      Dwg_Object *restrict obj);                                              \
  static int dwg_encode_##token (Bit_Chain *restrict dat,                     \
                                 Dwg_Object *restrict obj)                    \
  {                                                                           \
    int error;                                                                \
    Bit_Chain _hdl_dat = { 0 };                                               \
    Bit_Chain _str_dat = { 0 };                                               \
    Bit_Chain *hdl_dat = &_hdl_dat; /* a new copy */                          \
    Bit_Chain *str_dat;                                                       \
    LOG_INFO ("Encode object " #token "\n");                                  \
    bit_chain_init_dat (hdl_dat, 128, dat);                                   \
    if (dat->version >= R_2007) {                                             \
      bit_chain_init_dat (&_str_dat, 128, dat);                               \
      str_dat = &_str_dat;                                                    \
    } else {                                                                  \
      str_dat = dat;                                                          \
    }                                                                         \
    error = dwg_encode_object (obj, dat, hdl_dat, str_dat);                   \
    if (error)                                                                \
      {                                                                       \
        if (hdl_dat != dat)                                                   \
          bit_chain_free (hdl_dat);                                           \
        if (str_dat != dat && str_dat->chain)                                 \
          bit_chain_free (str_dat);                                           \
        return error;                                                         \
      }                                                                       \
    error = dwg_encode_##token##_private (dat, hdl_dat, str_dat, obj);        \
    if (hdl_dat != dat && hdl_dat->chain                                      \
        && hdl_dat->chain != dat->chain) /* clang-format off */               \
      {                                                                       \
        /* _private returned early (VALUEOUTOFBOUNDS, aborted repeat)         \
           before DWG_OBJECT_END could free the per-object streams */         \
        LOG_HANDLE ("Early exit bypassed DWG_OBJECT_END\n");                  \
        bit_chain_free (hdl_dat);                                             \
      } /* clang-format on */                                                 \
    if (str_dat != dat && str_dat->chain)                                     \
      bit_chain_free (str_dat);                                               \
    dwg_encode_unknown_rest (dat, obj);                                       \
    return error;                                                             \
  }                                                                           \
  static int dwg_encode_##token##_private (                                   \
      Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,                 \
      Dwg_Object *restrict obj)                                               \
  {                                                                           \
    int error = 0;                                                            \
    BITCODE_BL vcount, rcount3, rcount4;                                      \
    Dwg_Data *dwg = obj->parent;                                              \
    Dwg_Object_##token *_obj = obj->tio.object->tio.token;

// some objects specs forgot about the common streams, so add it here
#define DWG_OBJECT_END                                                        \
  if (!obj->hdlpos)                                                           \
    {                                                                         \
      START_OBJECT_HANDLE_STREAM                                              \
    }                                                                         \
  if (hdl_dat->byte > dat->byte)                                              \
    {                                                                         \
      dat->byte = hdl_dat->byte;                                              \
      dat->bit = hdl_dat->bit;                                                \
    }                                                                         \
  if (hdl_dat != dat && hdl_dat->chain != dat->chain)                         \
    bit_chain_free (hdl_dat);                                                 \
  if (str_dat != dat && str_dat->chain)                                       \
    bit_chain_free (str_dat);                                                 \
  return error;                                                               \
  }

#define ENT_REACTORS(code)                                                    \
  if (dat->version >= R_13b1 && _obj->num_reactors > 0x1000)                  \
    {                                                                         \
      LOG_ERROR ("Invalid num_reactors: %ld\n", (long)_obj->num_reactors);    \
      return DWG_ERR_VALUEOUTOFBOUNDS;                                        \
    }                                                                         \
  SINCE (R_13b1)                                                              \
  {                                                                           \
    if (_obj->num_reactors && !_obj->reactors)                                \
      {                                                                       \
        LOG_ERROR ("NULL entity.reactors");                                   \
        return DWG_ERR_VALUEOUTOFBOUNDS;                                      \
      }                                                                       \
    for (vcount = 0; vcount < _obj->num_reactors; vcount++)                   \
      {                                                                       \
        FIELD_HANDLE_N (reactors[vcount], vcount, code, 330);                 \
      }                                                                       \
  }

#undef DEBUG_POS
#define DEBUG_POS                                                             \
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)                                     \
    {                                                                         \
      LOG_TRACE ("DEBUG_POS @%" PRIuSIZE ".%u / 0x%zx (%" PRIuSIZE ")\n",     \
                 dat->byte, dat->bit, dat->byte, bit_position (dat));         \
    }

/*--------------------------------------------------------------------------------*/
typedef struct
{
  BITCODE_RLL handle;
  size_t address;
  BITCODE_BL index;
} Object_Map;

/*--------------------------------------------------------------------------------
 * Private functions prototypes
 */
static BITCODE_RL encode_preR13_entities (EntitySectionIndexR11 section,
                                          Bit_Chain *restrict dat,
                                          Dwg_Data *restrict dwg,
                                          int *restrict error);
static int encode_preR13_header_variables (Bit_Chain *dat,
                                           Dwg_Data *restrict dwg);
static int dwg_encode_header_variables (Bit_Chain *dat, Bit_Chain *hdl_dat,
                                        Bit_Chain *str_dat,
                                        Dwg_Data *restrict dwg);
static int dwg_encode_variable_type (Dwg_Data *restrict dwg,
                                     Bit_Chain *restrict dat,
                                     Dwg_Object *restrict obj);
void dwg_encode_handleref (Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                           Dwg_Data *restrict dwg,
                           Dwg_Object_Ref *restrict ref);
void dwg_encode_handleref_with_code (Bit_Chain *hdl_dat,
                                     Dwg_Object *restrict obj,
                                     Dwg_Data *restrict dwg,
                                     Dwg_Object_Ref *restrict ref,
                                     unsigned int code);
int dwg_encode_add_object (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                           size_t address);

static BITCODE_RLL add_LibreDWG_APPID (Dwg_Data *dwg);
static BITCODE_BL add_DUMMY_eed (Dwg_Object *obj);
EXPORT int dwg_require_class (Dwg_Data *restrict dwg,
                              const char *const restrict dxfname,
                              const size_t len);
static void fixup_NOD (Dwg_Data *restrict dwg, Dwg_Object *restrict obj);

/* Imported */
BITCODE_H
dwg_find_tablehandle_silent (Dwg_Data *restrict dwg, const char *restrict name,
                             const char *restrict table);
void dwg_set_handle_size (Dwg_Handle *restrict hdl);

/*--------------------------------------------------------------------------------
 * Public functions
 */

#define write_sentinel(dat, sentinel_id)                                      \
  SINCE (R_11)                                                                \
  {                                                                           \
    bit_write_TF (dat, (BITCODE_TF)dwg_sentinel (sentinel_id), 16);           \
    LOG_TRACE (#sentinel_id " [16]");                                         \
    LOG_RPOS;                                                                 \
  }

static BITCODE_RL
encode_patch_RLsize (Bit_Chain *dat, size_t size_adr)
{
  size_t pos;
  BITCODE_RL size;
  if (dat->bit) // padding
    {
      dat->bit = 0;
      dat->byte++;
    }
  assert (size_adr);
  if (size_adr < 4 || dat->byte < (size_adr - 4))
    return 0;
  size = (size_t)(dat->byte - size_adr - 4) & 0xFFFFFFFF; // minus the RL size
  if (size > dat->byte)                                   // 32-bit overflow
    return 0;
  pos = bit_position (dat);
  bit_set_position (dat, size_adr * 8);
  bit_write_RL (dat, size);
  LOG_TRACE ("size: " FORMAT_RL " [RL] @%" PRIuSIZE "\n", size, size_adr);
  bit_set_position (dat, pos);
  return size;
}

#ifdef ENCODE_PATCH_RSSIZE

static BITCODE_RS
encode_patch_RSsize (Bit_Chain *dat, size_t size_adr)
{
  size_t pos;
  BITCODE_RS size;
  if (dat->bit) // padding
    {
      dat->bit = 0;
      dat->byte++;
    }
  size = (dat->byte - size_adr) & 0xFFFF;
  pos = bit_position (dat);
  bit_set_position (dat, size_adr * 8);
  bit_write_RS_BE (dat, size);
  LOG_TRACE ("Size: " FORMAT_RS " [RS_BE] @%" PRIuSIZE "\n", size, size_adr);
  bit_set_position (dat, pos);
  return size;
}
#endif

/* if an error in this section should immediately return with a critical error,
 * like INVALIDDWG */
#if 0
static bool
is_section_critical (Dwg_Section_Type i)
{
  return (i == SECTION_OBJECTS || i == SECTION_HEADER || i == SECTION_CLASSES
          || i == SECTION_HANDLES) ? true : false;
}
#endif
static bool
is_section_r13_critical (Dwg_Section_Type_r13 i)
{
  return i <= SECTION_HANDLES_R13 ? true : false;
}

/* Limitations: */

/* when downconverting to r2000.
   fixes ODA Recovery error: AcDbRegAppTableRecord can't be cast to AcDbEntity
   GH #817 */
static void
remove_EXEMPT_FROM_CAD_STANDARDS_APPID (Bit_Chain *restrict dat,
                                        Dwg_Data *restrict dwg)
{
  BITCODE_H appid
      = dwg_find_tablehandle (dwg, "ACAD_EXEMPT_FROM_CAD_STANDARDS", "APPID");
  BITCODE_H appctl;
  Dwg_Object_APPID_CONTROL *_ctl;
  Dwg_Object *ctl, *obj;
  if (!appid)
    {
      LOG_INSANE ("APPID.EXEMPT_FROM_CAD_STANDARDS %s", "not found, good.\n");
      return;
    }
  if (!(appctl = dwg->header_vars.APPID_CONTROL_OBJECT))
    appctl = dwg_find_table_control (dwg, "APPID_CONTROL");
  if (!appctl)
    {
      LOG_ERROR ("APPID_CONTROL not found");
      return;
    }
  ctl = dwg_ref_object (dwg, appctl);
  if (!ctl || ctl->fixedtype != DWG_TYPE_APPID_CONTROL)
    {
      LOG_ERROR ("APPID_CONTROL not found");
      return;
    }
  _ctl = ctl->tio.object->tio.APPID_CONTROL;
  obj = dwg_ref_object (dwg, appid);
  if (!obj || obj->fixedtype != DWG_TYPE_APPID)
    {
      LOG_ERROR ("APPID.EXEMPT_FROM_CAD_STANDARDS %s", "not found");
    }
  else
    {
      LOG_TRACE ("APPID.EXEMPT_FROM_CAD_STANDARDS " FORMAT_REF " %s",
                 ARGS_REF (appid), "deleted\n");
      dwg_free_object (obj);
      // obj->fixedtype = DWG_TYPE_UNUSED;
      // obj->type = DWG_TYPE_UNUSED;
    }
  // removing appid from CONTROL HV
  for (BITCODE_BS i = 0; i < _ctl->num_entries; i++)
    {
      BITCODE_H ref = _ctl->entries[i];
      if (ref && ref->absolute_ref == appid->absolute_ref)
        {
          LOG_TRACE ("APPID_CONTROL[%u] removed " FORMAT_REF " [H*]\n", i,
                     ARGS_REF (ref));
          delete_hv (_ctl->entries, &_ctl->num_entries, i);
          return;
        }
    }
  // TODO: removing appid handle from all EED's
}

static BITCODE_RLL
add_LibreDWG_APPID (Dwg_Data *dwg)
{
  BITCODE_H appid = dwg_find_tablehandle (dwg, "LibreDWG", "APPID");
  Dwg_Object_APPID *_obj;

  if (appid)
    {
      LOG_INSANE ("APPID.LibreDWG found " FORMAT_HV "\n", appid->absolute_ref);
      return appid->absolute_ref;
    }
  LOG_INSANE ("no APPID.LibreDWG found\n");

  // This breaks json.test roundtrips tests as it adds a new object.
  // But sooner or later we want to delete yet unsupported objects
  // (Dictionaries, MATERIAL, VISUALSTYLE, dynblocks, surfaces, assoc*, ...)

  // add APPID (already searched above)
  _obj = dwg_add_APPID (dwg, "LibreDWG");
  return dwg_obj_generic_handlevalue (_obj);
}

static BITCODE_BL
add_DUMMY_eed (Dwg_Object *obj)
{
  Dwg_Object_Entity *ent = obj->tio.entity;
  // const int is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;
  const BITCODE_BL num_eed = ent->num_eed; // same offset for object
  Dwg_Data *dwg = obj->parent;
  char *name = obj->dxfname;
  BITCODE_H appid;
  Dwg_Eed_Data *data;
  size_t len;
  BITCODE_BS size;
  int i = 1, off = 0;
  const bool is_tu = dwg->header.version >= R_2007;

  // FIXME
#ifdef _WIN

  return 0;

#else

#  ifdef HAVE_STDDEF_H /* windows (mingw32,cygwin) not */
  assert (offsetof (Dwg_Object_Object, objid)
          == offsetof (Dwg_Object_Entity, objid));
  assert (offsetof (Dwg_Object_Object, tio)
          == offsetof (Dwg_Object_Entity, tio));
  assert (offsetof (Dwg_Object_Object, dwg)
          == offsetof (Dwg_Object_Entity, dwg));
  assert (offsetof (Dwg_Object_Object, num_eed)
          == offsetof (Dwg_Object_Entity, num_eed));
  assert (offsetof (Dwg_Object_Object, eed)
          == offsetof (Dwg_Object_Entity, eed));
#  endif

  if (num_eed) // replace it
    dwg_free_eed (obj);
  appid = dwg_find_tablehandle_silent (dwg, "LibreDWG", "APPID");
  if (!appid)
    {
      LOG_WARN ("APPID LibreDWG not found, no EED added");
      ent->num_eed = 0;
      return 0;
    }
  ent->num_eed = 1;
  ent->eed = (Dwg_Eed *)calloc (2, sizeof (Dwg_Eed));
  len = (int)strlen (name);
  if (len > 255) // the length is a RC
    len = 255;
  size = is_tu ? 1 + 2 + (((len + 1) & 0xFFFF) * 2) // RC + RS_BE + wstr
               : 1 + 3 + (len & 0xFF) + 1;          // RC + RC+RS + str
  data = ent->eed[0].data = (Dwg_Eed_Data *)calloc (size + 3, 1);
  ent->eed[0].size = size;
  dwg_add_handle (&ent->eed[0].handle, 5, appid->absolute_ref, NULL);
  data->code = 0; // RC
  if (is_tu)      // probably never used, write DUMMY placeholder to R_2007
    {
      BITCODE_TU wstr = bit_utf8_to_TU (name, 0);
      data->u.eed_0_r2007.is_tu = 1;
      data->u.eed_0_r2007.length = len & 0xFFFF; // RS
      memcpy (data->u.eed_0_r2007.string, wstr, len * 2);
      free (wstr);
    }
  else
    {
      data->u.eed_0.is_tu = 0;
      data->u.eed_0.length = len & 0xFF; // RC
      data->u.eed_0.codepage = 30;       // RS_BE
      memcpy (data->u.eed_0.string, name, len);
    }
  LOG_TRACE ("-EED[0]: code: 0, string: %s (len: %" PRIuSIZE ")\n", name, len);

  if (!obj->num_unknown_bits)
    return 1;
  // unknown_bits in chunks of 255 (length stored in RC)
  len = obj->num_unknown_bits / 8;
  if (obj->num_unknown_bits % 8)
    len++;
  // EED size is stored in a 16-bit field. Truncate overly large payloads.
  {
    const size_t max_eed_size = 0x7FFF;
    const size_t code0_size = size;
    size_t max_len = (size_t)len;
    size_t chunks = (max_len + 254) / 255;
    size_t total = code0_size + max_len + (2 * chunks);
    if (total > max_eed_size)
      {
        max_len
            = (max_eed_size > code0_size) ? (max_eed_size - code0_size) : 0;
        while (max_len)
          {
            chunks = (max_len + 254) / 255;
            total = code0_size + max_len + (2 * chunks);
            if (total <= max_eed_size)
              break;
            if (max_len > 255)
              max_len -= 255;
            else
              max_len = 0;
          }
        if (max_len < (size_t)len)
          {
            LOG_WARN ("EED payload too large (%zu bytes), truncating to %zu",
                      len, max_len);
            len = max_len;
            obj->num_unknown_bits = (BITCODE_BL)(max_len * 8);
          }
      }
  }
  size = (BITCODE_BS)((((len + 254) / 255) + 1) & 0xffff);
  if (size > 1) // we already reserved for two eeds
    {
      ent->eed = (Dwg_Eed *)realloc (ent->eed, (1 + size) * sizeof (Dwg_Eed));
      memset (&ent->eed[1], 0, size * sizeof (Dwg_Eed));
    }
  do
    {
      unsigned l = len > 255 ? 255 : (unsigned)len;
      ent->num_eed++;
      ent->eed[i].size = 0;
      ent->eed[0].size += l + 2;
      data = ent->eed[i].data = (Dwg_Eed_Data *)calloc (l + 2, 1);
      data->code = 4;           // RC
      data->u.eed_4.length = l; // also just an RC. max 256, how odd
      memcpy (data->u.eed_4.data, &obj->unknown_bits[off],
              data->u.eed_4.length);
      LOG_TRACE ("-EED[%d]: code: 4, unknown_bits: %u\n", i,
                 data->u.eed_4.length);
      if (len > 255)
        {
          len -= 255;
          off += 255;
          i++;
        }
      else
        break;
    }
  while (1);
  return i;
#endif
}

#ifdef ENCODE_UNKNOWN_AS_DUMMY

/** We cannot write unknown bits into another version. Also with indxf we don't
 * have that luxury. Write a DUMMY/PLACEHOLDER or POINT instead. Later maybe
 * PROXY. This leaks and is controversial. But it silences many ACAD import
 * warnings, and preserves information.
 */
static void
encode_unknown_as_dummy (Bit_Chain *restrict dat, Dwg_Object *restrict obj,
                         BITCODE_BS placeholder_type)
{
  Dwg_Data *dwg = obj->parent;
  int is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;

  obj->size = 0;
  obj->bitsize = 0;

  if (is_entity)
    { // POINT is better than DUMMY to preserve the next_entity chain.
      // TODO much better would be PROXY_ENTITY
      Dwg_Entity_POINT *_obj = obj->tio.entity->tio.POINT;
      LOG_WARN ("fixup unsupported %s " FORMAT_HV " as POINT", obj->dxfname,
                obj->handle.value);
      if (!obj->tio.entity->xdicobjhandle)
        obj->tio.entity->xdicobjhandle = dwg_add_handleref (dwg, 3, 0, NULL);
      /*
      if (obj->tio.entity->num_reactors)
        {
          free (obj->tio.entity->reactors);
          obj->tio.entity->num_reactors = 0;
          obj->tio.entity->reactors = NULL;
        }
      */
      if (dwg->opts & DWG_OPTS_INJSON)
        {
          dwg_free_eed (obj);
          if (obj->tio.entity)
            {
              if (obj->tio.entity->preview)
                {
                  free (obj->tio.entity->preview);
                  obj->tio.entity->preview = NULL;
                }
              obj->tio.entity->preview_size = 0;
              obj->tio.entity->preview_exists = 0;
            }
        }
      if (dwg_supports_eed (dwg) && !(dwg->opts & DWG_OPTS_INJSON))
        add_DUMMY_eed (obj); // broken on windows
      dwg_free_object_private (obj);
      free (obj->unknown_bits);
      obj->tio.entity->tio.POINT = _obj
          = (Dwg_Entity_POINT *)realloc (_obj, sizeof (Dwg_Entity_POINT));
      // memset (_obj, 0, sizeof (Dwg_Entity_POINT)); // asan cries
      _obj->parent = obj->tio.entity;
      _obj->x = 0.0;
      _obj->y = 0.0;
      _obj->z = 0.0;
      _obj->thickness = 1e25; // let it stand out
      _obj->extrusion.x = 0.0;
      _obj->extrusion.y = 0.0;
      _obj->extrusion.z = 1.0;
      _obj->x_ang = 0.0;
      obj->type = DWG_TYPE_POINT;
      obj->fixedtype = DWG_TYPE_POINT;
      if (dwg->opts & DWG_OPTS_INJSON)
        {
          free (obj->name);
          obj->name = strdup ("POINT");
        }
      else
        obj->name = (char *)"POINT";
      if (dwg->opts & DWG_OPTS_IN)
        {
          free (obj->dxfname);
          obj->dxfname = strdup ("POINT");
        }
      else
        obj->dxfname = (char *)"POINT";
    }
  else
    {
      const char *name;
      const char *dxfname;

      if (dwg->opts & DWG_OPTS_INJSON)
        dwg_free_eed (obj);
      if (dwg_supports_eed (dwg) && !(dwg->opts & DWG_OPTS_INJSON))
        add_DUMMY_eed (obj); // broken on windows
      dwg_free_object_private (obj);
      // if PLACEHOLDER is available, or even PROXY_OBJECT.
      // PLOTSETTINGS uses PLACEHOLDER though
      if (placeholder_type)
        {
          obj->type = placeholder_type;
          obj->fixedtype = DWG_TYPE_PLACEHOLDER;
          name = "PLACEHOLDER";
          dxfname = "ACDBPLACEHOLDER";
        }
      else
        {
          obj->type = DWG_TYPE_DUMMY;
          obj->fixedtype = DWG_TYPE_DUMMY;
          name = "DUMMY";
          dxfname = "DUMMY";
        }
      LOG_INFO ("fixup unsupported %s " FORMAT_HV " as %s, Type %d\n",
                obj->dxfname, obj->handle.value, name, obj->type);
      if (!obj->tio.object->xdicobjhandle)
        obj->tio.object->xdicobjhandle = dwg_add_handleref (dwg, 3, 0, NULL);
      // keep owner, xdicobj, reactors
      if (dwg->opts & DWG_OPTS_INJSON)
        {
          free (obj->name);
          obj->name = strdup (name);
        }
      else
        obj->name = (char *)name;
      if (dwg->opts & DWG_OPTS_IN)
        {
          free (obj->dxfname);
          obj->dxfname = strdup (dxfname);
        }
      else
        obj->dxfname = (char *)dxfname;
      free (obj->unknown_bits);
    }
  obj->hdlpos = 0;
}
#endif

#ifndef DEBUG_CLASSES
// delete this NOD entry
// only needed until we can write all object types (at least the ones from the
// NOD)
static void
remove_NOD_item (Dwg_Object_DICTIONARY *_obj, const int i, const char *name)
{
  int last = _obj->numitems - 1;
  if (i < (int)_obj->numitems && _obj->itemhandles != NULL
      && _obj->itemhandles[i] != NULL)
    {
      LOG_TRACE ("Disable link to " FORMAT_REF " for NOD.%s\n",
                 ARGS_REF (_obj->itemhandles[i]), name);
    }
  else
    return;
  if (i < last && _obj->itemhandles != NULL && _obj->texts != NULL)
    {
      free (_obj->texts[i]);
      if (!_obj->itemhandles[i]->handleref.is_global)
        free (_obj->itemhandles[i]);
      memmove (&_obj->texts[i], &_obj->texts[i + 1],
               (last - i) * sizeof (BITCODE_T));
      memmove (&_obj->itemhandles[i], &_obj->itemhandles[i + 1],
               (last - i) * sizeof (BITCODE_H));
    }
  if (_obj->numitems)
    _obj->numitems--;
  return;
}
#endif // !DEBUG_CLASSES

// NOD: ACAD_TABLESTYLE => DICT name[0] - itemhandles[0] => TABLESTYLE
// (Unstable) AcDbVariableDictionary: CTABLESTYLE => DICTVAR str only needed
// until we can write all object types (at least the ones from the NOD)
static void
fixup_NOD (Dwg_Data *restrict dwg,
           Dwg_Object *restrict obj) // named object dict
{
  Dwg_Object_DICTIONARY *_obj;
  if (obj->handle.value != 0xC)
    return;
  _obj = obj->tio.object->tio.DICTIONARY;
  if (!_obj || !_obj->texts || !_obj->itemhandles)
    return;
  // => DICTIONARY with name of current style, and link to it.
  // If the link target is disabled (unstable, unhandled or such), remove it
  // from the NOD.
#define DISABLE_NODSTYLE(name)                                                \
  if (!is_type_stable (DWG_TYPE_##name))                                      \
    {                                                                         \
      if (bit_eq_T (_obj->texts[i], "ACAD_" #name))                           \
        remove_NOD_item (_obj, i, "ACAD_" #name);                             \
    }

#ifndef DEBUG_CLASSES
  for (BITCODE_BL i = 0; i < _obj->numitems; i++)
    {
      DISABLE_NODSTYLE (ASSOCPERSSUBENTMANAGER)
      // else DISABLE_NODSTYLE (ASSOCNETWORK)
      else DISABLE_NODSTYLE (DETAILVIEWSTYLE)
      // else DISABLE_NODSTYLE (MATERIAL)
      else DISABLE_NODSTYLE (MLEADERSTYLE)
      else DISABLE_NODSTYLE (MLINESTYLE)
      else DISABLE_NODSTYLE (PERSUBENTMGR)
      else DISABLE_NODSTYLE (PLOTSETTINGS)
      // else DISABLE_NODSTYLE (PLOTSTYLENAME)
      else DISABLE_NODSTYLE (SECTIONVIEWSTYLE)
      else DISABLE_NODSTYLE (TABLESTYLE)
      else DISABLE_NODSTYLE (VISUALSTYLE)
    }
#endif
#undef DISABLE_NODSTYLE
}

/* Copy the decomp buffer uncompressed into dat of a DWG r2004+ file. Sets
 * comp_data_size. */
static int
copy_R2004_section (Bit_Chain *restrict dat, BITCODE_RC *restrict decomp,
                    uint32_t decomp_data_size, uint32_t *comp_data_size)
{
  if (dat->size < dat->byte + decomp_data_size)
    bit_chain_alloc_size (dat, decomp_data_size);
  assert (!dat->bit);
  memcpy (&dat->chain[dat->byte], decomp, decomp_data_size);
  dat->byte += decomp_data_size;
  *comp_data_size = decomp_data_size;
  return 0;
}

/* ODA and AutoCAD never flag a section as encrypted (0). We do not encrypt
   any section data either. */
static int
section_encrypted (const Dwg_Data *dwg, const Dwg_Section_Type id)
{
  switch (id)
    {
    case SECTION_SECURITY: //??
    case SECTION_FILEDEPLIST:
    case SECTION_APPINFO:
      return 0;
    case SECTION_UNKNOWN:
    case SECTION_HEADER:
    case SECTION_REVHISTORY:
    case SECTION_OBJECTS:
    case SECTION_OBJFREESPACE:
    case SECTION_TEMPLATE:
    case SECTION_HANDLES:
    case SECTION_CLASSES:
    case SECTION_AUXHEADER:
    case SECTION_SUMMARYINFO:
    case SECTION_PREVIEW:
    case SECTION_APPINFOHISTORY:
    case SECTION_VBAPROJECT:
    case SECTION_SIGNATURE:
    case SECTION_ACDS:
    case SECTION_SYSTEM_MAP:
    case SECTION_INFO:
    default:
      return 0;
    }
}

/* 1 for compressed sections (LZ), 0 for raw. */
static int
section_compressed (const Dwg_Data *dwg, const Dwg_Section_Type id)
{
  switch (id)
    {
    case SECTION_UNKNOWN:
    case SECTION_HEADER:
    case SECTION_REVHISTORY:
    case SECTION_OBJECTS:
    case SECTION_OBJFREESPACE:
    case SECTION_TEMPLATE:
    case SECTION_HANDLES:
    case SECTION_CLASSES:
    case SECTION_AUXHEADER:
    case SECTION_ACDS:
    case SECTION_SYSTEM_MAP:
    case SECTION_INFO:
      return 1;
    case SECTION_SUMMARYINFO:
    case SECTION_PREVIEW:
    case SECTION_APPINFO:
    case SECTION_APPINFOHISTORY:
    case SECTION_FILEDEPLIST:
    case SECTION_SECURITY:
    case SECTION_VBAPROJECT:
    case SECTION_SIGNATURE:
    default:
      return 0;
    }
}

static int
filedeplist_is_empty (const Dwg_FileDepList *obj)
{
  return obj->num_features == 0 && obj->num_files == 0;
}

static int
security_is_empty (const Dwg_Security *obj)
{
  return obj->unknown_1 == 0 && obj->unknown_2 == 0 && obj->unknown_3 == 0
         && obj->crypto_id == 0 && bit_empty_T (obj->crypto_name)
         && obj->algo_id == 0 && obj->key_len == 0 && obj->encr_size == 0
         && (!obj->encr_buffer || !obj->encr_buffer[0]);
}

/* r2004 compressed sections, LZ77 WIP */

#define MIN_COMPRESSED_SECTION 19
#define COMPRESSION_BUFFER_SIZE 0x400
#define COMPRESSION_WINDOW_SIZE 0x800

static void write_length (Bit_Chain *dat, uint32_t u1, uint32_t match,
                          uint32_t u2);

/* R2004 Write literal length
 */
static unsigned char
write_literal_length (Bit_Chain *restrict dat, BITCODE_RC *restrict buf,
                      uint32_t len)
{
#if 0
  if (len <= (0x0F + 3)) // single byte, opcode 0
    {
      bit_write_RC (dat, len - 3);
      return 0;
    }
  else if (len < 0xf0)
    {
      bit_write_RC (dat, len);
      return length & 0xff;
    }
  else
    {
      uint32_t total = 0x0f;
      while (leng >= 0xf0)
        {
          bit_write_RC (dat, 0);
          len -= 0xFF;
          total += 0xFF;
        }
      bit_write_RC (dat, len - 3); // ??
      return 0;
    }
#else
  if (len)
    {
      if (len > 3)
        {
          write_length (dat, 0, len - 1, 0x11);
        }
      LOG_INSANE ("LIT %x\n", len);
      bit_write_TF (dat, buf, len);
    }
  return 0;
#endif
}

/* An LZ stream is terminated by opcode 0x11 and two zero bytes, as ODA does.
 */
#define LZ_END(dat)                                                           \
  do                                                                          \
    {                                                                         \
      bit_write_RC (dat, 0x11);                                               \
      bit_write_RC (dat, 0);                                                  \
      bit_write_RC (dat, 0);                                                  \
    }                                                                         \
  while (0)

/* Write raw data wrapped in valid LZ "store" framing so that
   decompress_R2004_section can decode it: literal_length + data + 0x11.
   Used for system sections (SECTION_INFO, SECTION_SYSTEM_MAP). */
static int
store_R2004_section (Bit_Chain *restrict dat, BITCODE_RC *restrict decomp,
                     uint32_t decomp_data_size, uint32_t *comp_data_size)
{
  size_t start = dat->byte;
  assert (decomp_data_size > 3); // system sections always > 3 bytes
  // worst-case overhead: length header + data + terminator
  if (dat->size < dat->byte + decomp_data_size + 20)
    bit_chain_alloc_size (dat, decomp_data_size + 20);
  assert (!dat->bit);
  write_literal_length (dat, decomp, decomp_data_size);
  LZ_END (dat); // end of stream
  *comp_data_size = (uint32_t)(dat->byte - start);
  return 0;
}

/* Return the on-disk size of a system section written via
   store_R2004_section without emitting it. */
static uint32_t
stored_R2004_section_size (uint32_t decomp_data_size)
{
  uint32_t hdr_size = 3; // terminator 0x11 0x00 0x00

  if (decomp_data_size > 3)
    {
      hdr_size++; // initial literal-length opcode byte
      if (decomp_data_size > 18)
        {
          uint32_t offset = decomp_data_size - 18;
          while (offset > 0xff)
            {
              hdr_size++;
              offset -= 0xff;
            }
          hdr_size++; // final offset byte
        }
    }
  return decomp_data_size + hdr_size;
}

/* ODA pads each r2004+ page to a multiple of 32 bytes with the leading bytes
   of the magic sequence (the same LCG that encrypts the file header). dat is
   positioned after the page content; size is the page size so far (header +
   content). Returns the padded page size. */
static uint32_t
pad_R2004_page (Bit_Chain *restrict dat, uint32_t size)
{
  uint32_t pad = (32 - (size % 32)) % 32;
  uint32_t rseed = 1;
  if (!pad)
    return size;
  if (dat->size < dat->byte + pad)
    bit_chain_alloc_size (dat, pad);
  for (uint32_t i = 0; i < pad; i++)
    {
      rseed = rseed * 0x343fd + 0x269ec3;
      dat->chain[dat->byte++] = (BITCODE_RC)(rseed >> 16);
    }
  return size + pad;
}

/* R2004 Long Compression Offset
 */
static void
write_long_compression_offset (Bit_Chain *dat, uint32_t offset)
{
  while (offset > 0xff)
    {
      bit_write_RC (dat, 0);
      offset -= 0xff;
    }
  LOG_INSANE (">O 00 %x", offset);
  bit_write_RC (dat, (unsigned char)offset);
}

static void
write_length (Bit_Chain *dat, uint32_t u1, uint32_t match, uint32_t u2)
{
  if (u2 < match)
    {
      LOG_INSANE (">L %x ", u1 & 0xff);
      bit_write_RC (dat, u1 & 0xff);
      write_long_compression_offset (dat, match - u2);
      LOG_INSANE ("\n");
    }
  else
    {
      LOG_INSANE (">L %x\n", (u1 | (match - 2)) & 0xff);
      bit_write_RC (dat, (u1 | (match - 2)) & 0xff);
    }
}

/* R2004 Two Byte Offset
 */
#if 0
static unsigned int
write_two_byte_offset (Bit_Chain *restrict dat, uint32_t offset)
{
  BITCODE_RC b1, b2;
  b1 = offset << 2;
  b2 = offset >> 6;
  //offset = (firstByte >> 2) | (secondByte << 6);
  bit_write_RC (dat, b1);
  bit_write_RC (dat, b2);
  //*lit_length = (firstByte & 0x03);
  return b1 & 0x03;
}
#endif

/* Hash-based match finder for LZ77 compression (ODA section 4.7).
   Uses a 0x8000-entry hash table for O(1) match lookup.
   Returns match length (>= 3) or 0. Sets *dist_p to backward distance.
   Based on the ODA specs and the ACadSharp DwgLZ77AC18Compressor. */
static int
compress_find_match (BITCODE_RC *restrict src, uint32_t src_size, uint32_t pos,
                     int32_t *hash_table, uint32_t *dist_p)
{
  int match_len = 0;
  uint32_t v1, v2, v3, v4;
  int idx;
  int32_t prev;
  uint32_t dist;

  if (pos + 3 >= src_size)
    return 0;

  /* 4-byte rolling hash */
  v1 = (uint32_t)src[pos + 3] << 6;
  v2 = v1 ^ src[pos + 2];
  v3 = (v2 << 5) ^ src[pos + 1];
  v4 = (v3 << 5) ^ src[pos];
  idx = (int)((v4 + (v4 >> 5)) & 0x7FFF);

  prev = hash_table[idx];
  if (prev >= 0)
    dist = pos - (uint32_t)prev;
  else
    dist = 0;

  if (prev >= 0 && dist <= 0xBFFF)
    {
      if (dist > 0x400 && src[pos + 3] != src[(uint32_t)prev + 3])
        {
          /* Try secondary hash slot */
          idx = (idx & 0x7FF) ^ 0x401F;
          prev = hash_table[idx];
          if (prev >= 0)
            dist = pos - (uint32_t)prev;
          if (prev < 0 || dist > 0xBFFF
              || (dist > 0x400 && src[pos + 3] != src[(uint32_t)prev + 3]))
            {
              hash_table[idx] = (int32_t)pos;
              return 0;
            }
        }
      if (src[pos] == src[(uint32_t)prev]
          && src[pos + 1] == src[(uint32_t)prev + 1]
          && src[pos + 2] == src[(uint32_t)prev + 2])
        {
          uint32_t p = (uint32_t)prev + 3;
          uint32_t c = pos + 3;
          match_len = 3;
          while (c < src_size && src[p] == src[c])
            {
              p++;
              c++;
              match_len++;
            }
        }
    }

  hash_table[idx] = (int32_t)pos;
  *dist_p = dist;
  return match_len >= 3 ? match_len : 0;
}

/* Write the LZ77 match encoding (two-byte offset + optional length opcode).
   match_dist:    backward distance (1-based, max 0xBFFF)
   match_len:     number of matching bytes (>= 3)
   trailing_lits: number of literal bytes that follow (0-3 in low bits,
                  >= 4 means low bits are 0, separate literal_length follows)
 */
static void
compress_write_match (Bit_Chain *restrict dat, uint32_t match_dist,
                      uint32_t match_len, uint32_t trailing_lits)
{
  uint32_t b1, b2;

  LOG_INSANE ("WM dist=%u len=%u lits=%u: ", match_dist, match_len,
              trailing_lits);
  if (match_len < 0x0F && match_dist <= 0x400)
    {
      /* Compact encoding: 2 bytes total, decompressor opcode >= 0x40 */
      uint32_t d = match_dist - 1;
      b1 = ((match_len + 1) << 4) | ((d & 3) << 2);
      b2 = d >> 2;
    }
  else if (match_dist <= 0x4000)
    {
      /* Medium encoding: length opcode 0x20..0x3F + two-byte offset */
      uint32_t d = match_dist - 1;
      write_length (dat, 0x20, match_len, 0x21);
      b1 = (d & 0xFF) << 2;
      b2 = d >> 6;
    }
  else
    {
      /* Long encoding: length opcode 0x10..0x1F + two-byte offset */
      uint32_t d = match_dist - 0x4000;
      write_length (dat, ((d >> 11) & 8) | 0x10, match_len, 9);
      b1 = (d & 0xFF) << 2;
      b2 = d >> 6;
    }

  if (trailing_lits < 4)
    b1 |= trailing_lits;

  LOG_INSANE ("> %x %x\n", b1 & 0xFF, b2 & 0xFF);
  bit_write_RC (dat, b1 & 0xFF);
  bit_write_RC (dat, b2 & 0xFF);
}

/* Compress the decomp buffer into dat of a DWG r2004+ file. Sets
   comp_data_size. LZ77 variant, ODA section 4.7.
   Based on ACadSharp DwgLZ77AC18Compressor.
   Format: [literal_length + data]* [match [literal_length + data]]* 0x11
*/
static int
compress_R2004_section (Bit_Chain *restrict dat, BITCODE_RC *restrict decomp,
                        uint32_t decomp_data_size, uint32_t *comp_data_size)
{
  size_t start = dat->byte;
  int32_t *hash_table;
  uint32_t curr_offset = 0;    /* start of pending literal run */
  uint32_t pos = 4;            /* current scan position (skip first 4 bytes) */
  uint32_t prev_match_len = 0; /* saved match length from previous iter */
  uint32_t prev_match_dist = 0;
  uint32_t lits, match_len, match_dist;

  assert (!dat->bit);
  /* Small inputs: encode as a pure literal stream. */
  if (decomp_data_size <= 0x18)
    {
      if (dat->size < dat->byte + decomp_data_size + 20)
        bit_chain_alloc_size (dat, decomp_data_size + 20);
      write_literal_length (dat, decomp, decomp_data_size);
      LZ_END (dat); /* end of stream */
      *comp_data_size = (uint32_t)(dat->byte - start);
      return 0;
    }

  /* Ensure enough output space */
  if (dat->size < dat->byte + decomp_data_size + 20)
    bit_chain_alloc_size (dat, decomp_data_size + 20);

  hash_table = (int32_t *)calloc (0x8000, sizeof (int32_t));
  if (!hash_table)
    {
      /* Valid LZ stream fallback if memory is tight. */
      write_literal_length (dat, decomp, decomp_data_size);
      LZ_END (dat); /* end of stream */
      *comp_data_size = (uint32_t)(dat->byte - start);
      return 0;
    }
  memset (hash_table, -1, 0x8000 * sizeof (int32_t));

  while (pos < decomp_data_size - 0x13)
    {
      match_len = (uint32_t)compress_find_match (decomp, decomp_data_size, pos,
                                                 hash_table, &match_dist);
      if (match_len < 3)
        {
          pos++;
          continue;
        }

      /* Number of literal bytes between last match end and this match */
      lits = pos - curr_offset;

      /* Write previous match (delayed) with trailing literal count */
      if (prev_match_len)
        compress_write_match (dat, prev_match_dist, prev_match_len, lits);

      /* Write literal bytes */
      write_literal_length (dat, &decomp[curr_offset], lits);

      pos += match_len;
      curr_offset = pos;
      prev_match_len = match_len;
      prev_match_dist = match_dist;
    }

  /* Final trailing literals */
  lits = decomp_data_size - curr_offset;
  if (prev_match_len)
    compress_write_match (dat, prev_match_dist, prev_match_len, lits);
  write_literal_length (dat, &decomp[curr_offset], lits);

  LZ_END (dat); /* end of stream */
  *comp_data_size = (uint32_t)(dat->byte - start);

  free (hash_table);
  return 0;
}

static Dwg_Section_Info *
find_section_info_type (const Dwg_Data *restrict dwg, Dwg_Section_Type type)
{
  for (unsigned i = 0; i < dwg->header.section_infohdr.num_desc; i++)
    {
      Dwg_Section_Info *info = &dwg->header.section_info[i];
      if (info->fixedtype == type)
        return info;
    }
  return NULL;
}

/* Ordering of r13-r2000 sections 0-6 */
static void
section_order_trace (const Dwg_Data *dwg, const BITCODE_BL numsections,
                     Dwg_Section_Type_r13 *psection_order)
{
  BITCODE_BL num = numsections;
  LOG_TRACE ("section_order:");
  if (numsections > SECTION_R13_SIZE)
    {
      LOG_WARN ("numsections %u => %u", numsections, SECTION_R13_SIZE);
      num = SECTION_R13_SIZE;
    }
  for (BITCODE_BL i = 0; i < num; i++)
    {
      LOG_TRACE (" %u", psection_order[i]);
    }
  LOG_TRACE ("\n[");
  for (BITCODE_BL i = 0; i < num; i++)
    {
      LOG_TRACE ("%s ", dwg_section_name (dwg, psection_order[i]));
    }
  LOG_TRACE ("]\n");
}

static int
section_move_top (Dwg_Section_Type_r13 *psection_order, BITCODE_RL *pnum,
                  Dwg_Section_Type_r13 sec_id)
{
  Dwg_Section_Type_r13 old_first = psection_order[0];
  if (*pnum > SECTION_R13_SIZE)
    *pnum = SECTION_R13_SIZE;
  if (psection_order[0] == sec_id)
    {
      LOG_TRACE ("section_move_top %u (already)\n", sec_id);
      return 0;
    }

  for (unsigned i = 1; i < *pnum; i++)
    {
      // f x x i y y y
      if (psection_order[i] == (unsigned)sec_id)
        { // found at i
          psection_order[0] = sec_id;
          // move x'n right by 1
          if (i > 1)
            memmove (&psection_order[2], &psection_order[1],
                     (i - 1) * sizeof (Dwg_Section_Type_r13));
          psection_order[1] = old_first;
          // i f x x y y y
          LOG_TRACE ("section_move_top %u (re-order)\n", sec_id);
          return 0;
        }
    }
  // not found: insert if there's room
  if (*pnum >= SECTION_R13_SIZE)
    {
      LOG_WARN ("section_move_top %u overflow, cannot insert", sec_id);
      return -1;
    }
  psection_order[0] = sec_id;
  // move x'n right by 1
  // f x x x y y y
  memmove (&psection_order[2], &psection_order[1],
           (*pnum - 1) * sizeof (Dwg_Section_Type_r13));
  psection_order[1] = old_first;
  LOG_TRACE ("section_move_top %u (inserted)\n", sec_id);
  (*pnum)++;
  return 1;
}

static unsigned
section_find (Dwg_Section_Type_r13 *psection_order, BITCODE_RL num,
              Dwg_Section_Type_r13 id)
{
  if (num > SECTION_R13_SIZE)
    num = SECTION_R13_SIZE;
  LOG_TRACE ("section_find %u\n", (unsigned)id);
  for (unsigned i = 0; i < num; i++)
    {
      if (psection_order[i] == id)
        { // found at i
          return i;
        }
    }
  return SECTION_R13_SIZE;
}

static int
section_remove (Dwg_Section_Type_r13 *psection_order, BITCODE_RL *pnum,
                Dwg_Section_Type_r13 id)
{
  unsigned i;
  if (*pnum > SECTION_R13_SIZE)
    *pnum = SECTION_R13_SIZE;
  i = section_find (psection_order, *pnum, id);
  LOG_TRACE ("section_remove %u [%u]\n", (unsigned)id, i);
  if (i >= *pnum) // not found
    return 0;
  // move left
  assert (*pnum > 0);
  (*pnum)--;
  memmove (&psection_order[i], &psection_order[i + 1],
           (*pnum - i) * sizeof (Dwg_Section_Type_r13));
  psection_order[*pnum]
      = (Dwg_Section_Type_r13)SECTION_R13_SIZE; // sentinel (invalid)
  return 1;
}

static int
section_move_before (Dwg_Section_Type_r13 *psection_order, BITCODE_RL *pnum,
                     Dwg_Section_Type_r13 id, Dwg_Section_Type_r13 before)
{
  int ret = 0;
  unsigned b, i;
  if (*pnum > SECTION_R13_SIZE)
    *pnum = SECTION_R13_SIZE;
  LOG_TRACE ("section_move_before %u %u\n", (unsigned)id, (unsigned)before);
  b = section_find (psection_order, *pnum, before);
  // find before
  if (b >= SECTION_R13_SIZE) // not found
    return 0;
  i = section_find (psection_order, *pnum, id);
  if (i < SECTION_R13_SIZE && i < *pnum)
    {
      // id is already counted: remove it in-place, then re-insert before b,
      // without growing *pnum
      memmove (&psection_order[i], &psection_order[i + 1],
               (*pnum - 1 - i) * sizeof (Dwg_Section_Type_r13));
      if (i < b)
        b--; // removing an earlier element shifts b left by one
      memmove (&psection_order[b + 1], &psection_order[b],
               (*pnum - 1 - b) * sizeof (Dwg_Section_Type_r13));
      psection_order[b] = id;
      LOG_TRACE ("section_move_before %u %u (re-order)\n", (unsigned)id,
                 (unsigned)before);
      return 0;
    }
  if (*pnum >= SECTION_R13_SIZE)
    return 0; // array full, cannot insert
  memmove (&psection_order[b + 1], &psection_order[b],
           (*pnum - b) * sizeof (Dwg_Section_Type_r13));
  (*pnum)++;
  if (!section_remove (psection_order, pnum, id)) // if not exist: insert
    ret = 1;
  psection_order[b] = id;
  // x x i b y
  return ret;
}

/* header.section pointers changed, rebuild all info->sections */
static void
section_info_rebuild (Dwg_Data *dwg, Dwg_Section_Type lasttype)
{
  (void)lasttype;
  for (unsigned idx = 0; idx < dwg->header.section_infohdr.num_desc; idx++)
    {
      Dwg_Section_Info *info = &dwg->header.section_info[idx];
      if (info->sections && info->num_sections)
        {
          unsigned ssi = 0;
          for (unsigned i = 0; i < dwg->header.num_sections; i++)
            {
              Dwg_Section *sec = &dwg->header.section[i];
              if (sec->type == info->fixedtype)
                {
                  info->sections[ssi] = sec;
                  ssi++;
                  if (ssi >= info->num_sections)
                    break;
                }
            }
        }
    }
}

static void
calc_preR13_ctrl_flags_r11 (Dwg_Data *restrict dwg, Dwg_Section *tbl, int i)
{
  const Dwg_Version_Type ver = dwg->header.version;
  /* TODO Saved by R_2_20 is unknown */
  /* TODO Drawings from AutoCAD release distribution had increasing numbers */
  if (ver <= R_2_10)
    {
      /* Different numbers 0x800f, 0x8010, 0x8011 all same from saved drawing
       * by r2.17/r2.18 */
      tbl->flags_r11 = 0x800f;
    }
  else if (ver < R_9)
    {
      /* Increasing values (0x8008 - 0x800c), saved by R2.6 */
      tbl->flags_r11 = 0x8007 + i;
    }
  else
    {
      /* Saved from R9, R10 and R11 */
      tbl->flags_r11 = 0;
    }
}

// A pre-R13 BLOCK table has no *Model_Space and *Paper_Space*, they are
// synthesized by the decoder. Only for R13+ sources, decoded pre-R13 sources
// keep their table as is.
static bool
preR13_block_wanted (Dwg_Data *restrict dwg, Dwg_Object *restrict obj)
{
  Dwg_Object_BLOCK_HEADER *hdr;
  char *name;
  bool wanted = true;
  if (!obj || obj->fixedtype != DWG_TYPE_BLOCK_HEADER || !obj->tio.object
      || !obj->tio.object->tio.BLOCK_HEADER)
    return false;
  hdr = obj->tio.object->tio.BLOCK_HEADER;
  if (!hdr->name)
    return true;
  name = bit_T_to_utf8 (hdr->name);
  if (name
      && (!strncasecmp (name, "*MODEL_SPACE", 12)
          || !strncasecmp (name, "*PAPER_SPACE", 12)))
    wanted = false;
  bit_free_T_utf8 (name, hdr->name);
  return wanted;
}

static Dwg_Object_Type
preR13_ctrl_record_type (const Dwg_Object_Type ctrltype)
{
  switch (ctrltype)
    {
    case DWG_TYPE_BLOCK_CONTROL:
      return DWG_TYPE_BLOCK_HEADER;
    case DWG_TYPE_LAYER_CONTROL:
      return DWG_TYPE_LAYER;
    case DWG_TYPE_STYLE_CONTROL:
      return DWG_TYPE_STYLE;
    case DWG_TYPE_LTYPE_CONTROL:
      return DWG_TYPE_LTYPE;
    case DWG_TYPE_VIEW_CONTROL:
      return DWG_TYPE_VIEW;
    case DWG_TYPE_UCS_CONTROL:
      return DWG_TYPE_UCS;
    case DWG_TYPE_VPORT_CONTROL:
      return DWG_TYPE_VPORT;
    case DWG_TYPE_APPID_CONTROL:
      return DWG_TYPE_APPID;
    case DWG_TYPE_DIMSTYLE_CONTROL:
      return DWG_TYPE_DIMSTYLE;
    case DWG_TYPE_VX_CONTROL:
      return DWG_TYPE_VX_TABLE_RECORD;
    default:
      return DWG_TYPE_UNUSED;
    }
}

// The number of the table records which are written. A R13+ source has
// entries[] which are not all valid records, and no *Model_Space or
// *Paper_Space in the BLOCK table.
static BITCODE_RL
preR13_table_number (Dwg_Data *restrict dwg, Dwg_Object *restrict ctrl,
                     const BITCODE_RL number)
{
  // all the table controls share the layout of the common fields
  Dwg_Object_APPID_CONTROL *_ctrl;
  const Dwg_Object_Type type = preR13_ctrl_record_type (ctrl->fixedtype);
  BITCODE_RL n = 0;
  if (type == DWG_TYPE_UNUSED || dwg->header.from_version < R_13b1
      || !ctrl->tio.object || !ctrl->tio.object->tio.APPID_CONTROL)
    return number;
  _ctrl = ctrl->tio.object->tio.APPID_CONTROL;
  for (BITCODE_BL i = 0; _ctrl->entries && i < _ctrl->num_entries; i++)
    {
      Dwg_Object *o
          = _ctrl->entries[i] ? dwg_ref_object (dwg, _ctrl->entries[i]) : NULL;
      if (!o || o->fixedtype != type)
        {
          LOG_TRACE ("%s.entries[%u] is not a %s\n", ctrl->name, i,
                     dwg_type_name (type));
        }
      else if (type != DWG_TYPE_BLOCK_HEADER || preR13_block_wanted (dwg, o))
        n++;
    }
  return n;
}

// The i-th record of a table, by the control entries[], not by the position
// of the objects. Else records are skipped or doubled, e.g. with the ByBlock
// and ByLayer LTYPEs before the others.
static Dwg_Object *
preR13_table_object (Dwg_Data *restrict dwg, Dwg_Object *restrict ctrl,
                     const Dwg_Object_Type type, const BITCODE_RL num,
                     const int i)
{
  if (ctrl && ctrl->tio.object && ctrl->tio.object->tio.APPID_CONTROL)
    {
      // all the table controls share the layout of the common fields
      Dwg_Object_APPID_CONTROL *c = ctrl->tio.object->tio.APPID_CONTROL;
      if (c->entries && i < (int)c->num_entries && c->entries[i])
        {
          Dwg_Object *o = dwg_ref_object (dwg, c->entries[i]);
          if (o && o->fixedtype == type && o->tio.object)
            return o;
        }
      // not counted by preR13_table_number(), so not written
      if (dwg->header.from_version >= R_13b1)
        return NULL;
    }
  return dwg_get_next_object (dwg, type, num + i);
}

// The ByLayer and ByBlock linetypes have no record before R13, but an index:
// 32767 and 32766 since R11, before 256 and 255, which is the RC -1 of an
// entity, as other readers read them. A pre-R11 entity of ByLayer has no
// linetype.
#define PRER13_LTYPE_BYLAYER(version) ((version) >= R_11 ? 32767 : 256)
#define PRER13_LTYPE_BYBLOCK(version) ((version) >= R_11 ? 32766 : 255)

// The linetype index of a pre-R13 source for the target version. The
// indices of a r13+ source are set by preR13_set_table_indices() already.
static BITCODE_RSd
preR13_ltype_index (const Dwg_Data *restrict dwg,
                    const Dwg_Object_Ref *restrict ref)
{
  const Dwg_Version_Type from = dwg->header.from_version;
  const Dwg_Version_Type to = dwg->header.version;
  const BITCODE_RSd idx = ref->r11_idx;
  if (from >= R_13b1 || (from >= R_11) == (to >= R_11))
    return idx;
  if (idx == PRER13_LTYPE_BYLAYER (from))
    return PRER13_LTYPE_BYLAYER (to);
  if (idx == PRER13_LTYPE_BYBLOCK (from)
      || (from < R_11 && ref->handleref.size == 1 && idx == -1))
    return PRER13_LTYPE_BYBLOCK (to);
  return idx;
}

// A r13+ drawing refers to its table records by handle, a pre-R13 DWG by
// the index of the record in its table. Set the index of all the refs to
// the records which are written, in the order of encode_preR13_section().
// Without this all layers, linetypes and styles of the entities are the
// first one of the table.
static int
preR13_set_table_indices (Dwg_Data *restrict dwg)
{
  static const Dwg_Object_Type ctrls[] = {
    DWG_TYPE_BLOCK_CONTROL, DWG_TYPE_LAYER_CONTROL, DWG_TYPE_STYLE_CONTROL,
    DWG_TYPE_LTYPE_CONTROL, DWG_TYPE_VIEW_CONTROL,  DWG_TYPE_UCS_CONTROL,
    DWG_TYPE_VPORT_CONTROL, DWG_TYPE_APPID_CONTROL, DWG_TYPE_DIMSTYLE_CONTROL
  };
  const BITCODE_H bylayer = dwg->header_vars.LTYPE_BYLAYER;
  const BITCODE_H byblock = dwg->header_vars.LTYPE_BYBLOCK;
  Dwg_Object *o;
  // -1 for the objects which are no written table records
  BITCODE_RSd *idx
      = (BITCODE_RSd *)malloc ((dwg->num_objects + 1) * sizeof (BITCODE_RSd));
  if (!idx)
    return DWG_ERR_OUTOFMEM;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    idx[i] = -1;
  for (unsigned c = 0; c < ARRAY_SIZE (ctrls); c++)
    {
      const Dwg_Object_Type type = preR13_ctrl_record_type (ctrls[c]);
      Dwg_Object *ctrl = dwg_get_first_object (dwg, ctrls[c]);
      // all the table controls share the layout of the common fields
      Dwg_Object_APPID_CONTROL *_ctrl;
      BITCODE_RSd n = 0;
      if (!ctrl || !ctrl->tio.object || !ctrl->tio.object->tio.APPID_CONTROL)
        continue;
      _ctrl = ctrl->tio.object->tio.APPID_CONTROL;
      for (BITCODE_BL i = 0;
           _ctrl->entries && i < _ctrl->num_entries && n < 32766; i++)
        {
          o = _ctrl->entries[i] ? dwg_ref_object (dwg, _ctrl->entries[i])
                                : NULL;
          if (o && o->fixedtype == type && o->tio.object
              && o->index < dwg->num_objects && idx[o->index] < 0
              && (type != DWG_TYPE_BLOCK_HEADER
                  || preR13_block_wanted (dwg, o)))
            idx[o->index] = n++;
        }
    }
  // not in the table
  o = bylayer ? dwg_ref_object (dwg, bylayer) : NULL;
  if (o && o->fixedtype == DWG_TYPE_LTYPE && o->index < dwg->num_objects)
    idx[o->index] = PRER13_LTYPE_BYLAYER (dwg->header.version);
  o = byblock ? dwg_ref_object (dwg, byblock) : NULL;
  if (o && o->fixedtype == DWG_TYPE_LTYPE && o->index < dwg->num_objects)
    idx[o->index] = PRER13_LTYPE_BYBLOCK (dwg->header.version);
  for (BITCODE_BL i = 0; i < dwg->num_object_refs; i++)
    {
      Dwg_Object_Ref *ref = dwg->object_ref[i];
      if (!ref || !ref->absolute_ref)
        continue;
      o = dwg_resolve_handle_silent (dwg, ref->absolute_ref);
      if (o && o->index < dwg->num_objects && idx[o->index] >= 0)
        ref->r11_idx = idx[o->index];
    }
  free (idx);
  return 0;
}

// The size of the table records of the version, as AutoCAD writes them.
// See the spec of the records for the elements. r2.6 has one more byte
// in BLOCK, LAYER, LTYPE and VIEW, R11 the used counter and a CRC.
static void
calc_preR13_ctrl_size (Dwg_Data *restrict dwg, Dwg_Object *obj)
{
  const Dwg_Version_Type ver = dwg->header.version;
  switch (obj->fixedtype)
    {
    case DWG_TYPE_BLOCK_CONTROL:
      obj->size = ver >= R_11 ? 45 : ver == R_2_6 ? 38 : 37;
      break;
    case DWG_TYPE_LAYER_CONTROL:
      obj->size = ver >= R_11 ? 41 : ver == R_2_6 ? 38 : 37;
      break;
    case DWG_TYPE_STYLE_CONTROL:
      // no bigfont_file: r1.x, r2.0, r2.10, r2.21/22
      obj->size = ver >= R_11 ? 198 : ver < R_2_4 ? 130 : 194;
      break;
    case DWG_TYPE_LTYPE_CONTROL:
      obj->size = ver >= R_11 ? 191 : ver == R_2_6 ? 188 : 187;
      break;
    case DWG_TYPE_VIEW_CONTROL:
      obj->size = ver >= R_11    ? 153
                  : ver >= R_10  ? 149
                  : ver == R_2_6 ? 92
                                 : 91;
      break;
    case DWG_TYPE_UCS_CONTROL:
      obj->size = ver >= R_11 ? 109 : 105;
      break;
    case DWG_TYPE_VPORT_CONTROL:
      obj->size = ver >= R_11 ? 253 : 249;
      break;
    case DWG_TYPE_APPID_CONTROL:
      obj->size = ver >= R_11 ? 37 : 33;
      break;
    case DWG_TYPE_DIMSTYLE_CONTROL:
      obj->size = 324;
      break;
    case DWG_TYPE_VX_CONTROL:
      obj->size = 43;
      break;
    default:
      break;
    }
}

// needed on upgrades or <r2.0b
static void
encode_check_num_sections (Dwg_Section_Type_r11 id, Dwg_Data *restrict dwg)
{
  BITCODE_RL num_sections;
  if (!dwg->header.sections || !dwg->header.num_sections)
    dwg_sections_init (dwg);
  // starts at 1 and adds thumbnail
  num_sections = dwg->header.num_sections + 2;
  if (!id)
    {
      id = (Dwg_Section_Type_r11)num_sections;
      dwg->header.sections = dwg->header.num_sections;
    }
  if ((BITCODE_RL)id >= num_sections)
    {
      // create empty default section on upgrade
      LOG_TRACE ("Not enough sections " FORMAT_RL " for id %u\n", num_sections,
                 (unsigned)id);
      dwg->header.section = (Dwg_Section *)realloc (
          dwg->header.section, sizeof (Dwg_Section) * (id + 2));
      memset (&dwg->header.section[num_sections - 1], 0,
              (id + 2 - (num_sections - 1)) * sizeof (Dwg_Section));
      dwg->header.num_sections = (BITCODE_RL)id;
    }
}

static void
encode_preR13_section_hdr (const char *restrict name,
                           const Dwg_Section_Type_r11 id,
                           Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  static BITCODE_BL addr = 0;
  Dwg_Section *tbl;
  int i;
  unsigned long end_address;

  assert (id <= SECTION_VX);
  encode_check_num_sections (id, dwg);
  tbl = &dwg->header.section[id];
  i = id < 5 ? id : id - 1;
  if (id == SECTION_BLOCK)
    addr = dwg->header.entities_end + (dat->version >= R_11 ? 0x20 : 0);
  // SECTION_BLOCK = 1,
  // SECTION_LAYER = 2,
  // SECTION_STYLE = 3,
  // SECTION_LTYPE = 5,
  // SECTION_VIEW  = 6,
  if (tbl && !tbl->size)
    {
      switch (id)
        {

#define ENCODE_CTRL_TO_TABLE(idtoken, ctrltoken)                              \
  case SECTION_##idtoken:                                                     \
    {                                                                         \
      Dwg_Object *obj = dwg_get_first_object (dwg, DWG_TYPE_##ctrltoken);     \
      if (obj)                                                                \
        {                                                                     \
          Dwg_Object_##ctrltoken *_obj = obj->tio.object->tio.ctrltoken;      \
          strncpy (tbl->name, obj->name, sizeof (tbl->name) - 1);             \
          tbl->name[sizeof (tbl->name) - 1] = '\0';                           \
          /* a R13+ obj->size is the size of the object, not the table, and \
             another pre-R13 version has other records */                   \
          if (!obj->size                                                      \
              || dwg->header.version != dwg->header.from_version)             \
            calc_preR13_ctrl_size (dwg, obj);                                 \
          tbl->size = obj->size;                                              \
          tbl->number = preR13_table_number (dwg, obj, _obj->num_entries);    \
          if (!tbl->flags_r11                                                 \
              && dwg->header.version == dwg->header.from_version)             \
            tbl->flags_r11 = _obj->flags_r11; /* from JSON/DXF, GH #758 */    \
          if (!tbl->flags_r11)                                                \
            calc_preR13_ctrl_flags_r11 (dwg, tbl, i);                         \
          tbl->address = addr;                                                \
          addr += tbl->size * tbl->number;                                    \
          if (dat->version >= R_11)                                           \
            addr += 0x20;                                                     \
        }                                                                     \
      else                                                                    \
        LOG_WARN (#ctrltoken " hdr not found");                               \
      break;                                                                  \
    }
        case SECTION_HEADER_R11:
        default:
          break;
          ENCODE_CTRL_TO_TABLE (BLOCK, BLOCK_CONTROL)
          ENCODE_CTRL_TO_TABLE (LAYER, LAYER_CONTROL)
          ENCODE_CTRL_TO_TABLE (STYLE, STYLE_CONTROL)
          ENCODE_CTRL_TO_TABLE (LTYPE, LTYPE_CONTROL)
          ENCODE_CTRL_TO_TABLE (VIEW, VIEW_CONTROL)
          ENCODE_CTRL_TO_TABLE (UCS, UCS_CONTROL)
          ENCODE_CTRL_TO_TABLE (VPORT, VPORT_CONTROL)
          ENCODE_CTRL_TO_TABLE (APPID, APPID_CONTROL)
          ENCODE_CTRL_TO_TABLE (DIMSTYLE, DIMSTYLE_CONTROL)
          ENCODE_CTRL_TO_TABLE (VX, VX_CONTROL)
#undef ENCODE_CTRL_TO_TABLE
        }
    }
  // The VX records are not written yet (see encode_preR13_section). A header
  // with the old number made the decoder read the following bytes as records.
  if (id == SECTION_VX)
    tbl->number = 0;
  LOG_TRACE ("ptr table %s [%d]", tbl->name, id);
  LOG_RPOS;
  LOG_TRACE ("----------------------\n");
  bit_write_RS (dat, tbl->size & 0xFFFF); // calculated
  LOG_TRACE ("%s.size: " FORMAT_RS " [RS]", tbl->name, (BITCODE_RS)tbl->size);
  LOG_RPOS;
  bit_write_RS (dat, (BITCODE_RS)tbl->number);
  LOG_TRACE ("%s.number: " FORMAT_RS " [RS]", tbl->name,
             (BITCODE_RS)tbl->number);
  LOG_RPOS;
  bit_write_RS (dat, tbl->flags_r11);
  LOG_TRACE ("%s.flags_r11: " FORMAT_RSx " [RS]", tbl->name, tbl->flags_r11);
  LOG_RPOS;
  tbl->address = dat->byte;
  bit_write_RL (dat, 0xDEADBEAF); // patched later
  LOG_TRACE ("%s.address: 0xDEADBEAF [RL] (patch addr)", tbl->name);
  LOG_RPOS;
  end_address = (unsigned long)(tbl->address + (tbl->number * tbl->size));
  LOG_TRACE ("ptr table end: 0x%lx (%lu)\n\n", end_address, end_address);
}

// only in R11
static void
encode_preR13_section_chk (const Dwg_Section_Type_r11 id,
                           Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dwg_Section *tbl;
  // if (!dwg->header.num_sections)
  //   dwg->header.num_sections = SECTION_VX; // r11
  encode_check_num_sections (id, dwg);
  tbl = &dwg->header.section[id];
  if (tbl)
    {
      bit_write_RS (dat, (BITCODE_RS)id);
      bit_write_RS (dat, tbl->size);
      bit_write_RS (dat, tbl->number);
      bit_write_RL (dat, tbl->address);
      LOG_TRACE ("chk table %-8s [%2d]: size:%-4u nr:%-3ld (0x%zx)\n",
                 tbl->name, id, tbl->size, (long)tbl->number,
                 (size_t)tbl->address);
    }
}

// only in R11
static int
encode_r11_auxheader (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  int error = 0;
  Dwg_AuxHeader *_obj = &dwg->auxheader;
  Dwg_Object *obj = NULL;

  LOG_TRACE ("\nAUXHEADER: @0x%zx\n", dat->byte);
  _obj->auxheader_address = dat->byte & 0xFFFFFFFF;
  if (!_obj->num_auxheader_variables)
    {
      _obj->num_auxheader_variables = 16;
      _obj->auxheader_size = 138;
      _obj->num_aux_tables = 10;
      _obj->entities_start = dwg->header.entities_start;
      _obj->entities_end = dwg->header.entities_end;
      _obj->blocks_start = dwg->header.blocks_start;
      _obj->extras_start = dwg->header.extras_start;
      _obj->R11_HANDLING = dwg->header_vars.HANDLING;
    }
  write_sentinel (dat, DWG_SENTINEL_R11_AUXHEADER_BEGIN);
  FIELD_RS (num_auxheader_variables, 0);
  FIELD_RS (auxheader_size, 0);
  FIELD_RLx (entities_start, 0);
  if (_obj->entities_start != dwg->header.entities_start)
    {
      LOG_WARN ("entities_start %x/%x", _obj->entities_start,
                dwg->header.entities_start);
    }
  FIELD_RLx (entities_end, 0);
  if (_obj->entities_end != dwg->header.entities_end)
    {
      LOG_WARN ("entities_end %x/%x", _obj->entities_end,
                dwg->header.entities_end);
    }
  FIELD_RLx (blocks_start, 0);
  if (_obj->blocks_start != dwg->header.blocks_start)
    {
      LOG_WARN ("blocks_start %x/%x", _obj->blocks_start,
                dwg->header.blocks_start);
    }
  FIELD_RLx (extras_start, 0);
  if (_obj->extras_start != dwg->header.extras_start)
    {
      LOG_WARN ("extras_start %x/%x", _obj->extras_start,
                dwg->header.extras_start);
    }
  _obj->R11_HANDLING = dwg->header_vars.HANDLING;
  FIELD_RS (R11_HANDLING, 0);
  if (dwg->header_vars.HANDSEED)
    _obj->HANDSEED = dwg->header_vars.HANDSEED->handleref.value;
  else
    _obj->HANDSEED = 0;
  bit_write_RLL_BE (dat, _obj->HANDSEED);
  LOG_TRACE ("HANDSEED: " FORMAT_RLLx "\n", _obj->HANDSEED);
  FIELD_RS (num_aux_tables, 0);
  encode_preR13_section_chk (SECTION_BLOCK, dat, dwg);
  encode_preR13_section_chk (SECTION_LAYER, dat, dwg);
  encode_preR13_section_chk (SECTION_STYLE, dat, dwg);
  encode_preR13_section_chk (SECTION_LTYPE, dat, dwg);
  encode_preR13_section_chk (SECTION_VIEW, dat, dwg);
  if (dwg->header.num_sections >= SECTION_VPORT)
    {
      encode_preR13_section_chk (SECTION_UCS, dat, dwg);
      encode_preR13_section_chk (SECTION_VPORT, dat, dwg);
    }
  if (dwg->header.num_sections >= SECTION_APPID)
    {
      encode_preR13_section_chk (SECTION_APPID, dat, dwg);
    }
  if (dwg->header.num_sections >= SECTION_VX)
    {
      encode_preR13_section_chk (SECTION_DIMSTYLE, dat, dwg);
      encode_preR13_section_chk (SECTION_VX, dat, dwg);
    }
  FIELD_RLx (auxheader_address, 0);
  bit_write_CRC (dat, _obj->auxheader_address + 16, 0xC0C1);
  write_sentinel (dat, DWG_SENTINEL_R11_AUXHEADER_END);
  LOG_TRACE ("\n");

  return error;
}

// r13c3 - r2000
static int
encode_objfreespace_private (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Dwg_ObjFreeSpace *_obj = &dwg->objfreespace;
  Dwg_Object *obj = NULL;
  int error = 0;
  // clang-format off
  #include "objfreespace.spec"
  // clang-format on
  return error;
}

// r13c3 - r2000
static int
encode_secondheader_private (Bit_Chain *restrict dat, Dwg_Data *restrict dwg)
{
  Bit_Chain *str_dat = dat;
  Dwg_SecondHeader *_obj = &dwg->secondheader;
  // for error logging only:
#ifndef __cplusplus
  Dwg_Object *obj = &(Dwg_Object){ .name = (char *)"2NDHEADER" };
#else
  Dwg_Object xobj;
  xobj.name = (char *)"2NDHEADER";
  Dwg_Object *obj = &xobj;
#endif
  int error = 0;
  BITCODE_BL vcount;
  if (!dat->chain || !dat->size)
    return 1;

  // clang-format off
  #include "2ndheader.spec"
  // clang-format on

  return error;
}

static int
encode_template (Dwg_Data *restrict dwg, Bit_Chain *restrict dat)
{
  int error = 0;
  struct _dwg_template *_obj = &dwg->Template;
  Dwg_Section_Type sec_id;
  SINCE (R_2004)
  sec_id = SECTION_TEMPLATE;
  else sec_id = (Dwg_Section_Type)SECTION_TEMPLATE_R13;

  if ((int)dwg->header.num_sections <= (int)sec_id)
    dwg->header.section = (Dwg_Section *)realloc (
        dwg->header.section, (sec_id + 1) * sizeof (Dwg_Section));
  LOG_INFO ("\n=======> Template: @%4zu\n", dat->byte);
  dwg->header.section[sec_id].number = 4;
  dwg->header.section[sec_id].address = dat->byte;
  dwg->header.section[sec_id].size = 4; // always empty description
  // Template description. Before r2007 AutoCAD writes an empty one as RS 0,
  // unlike the empty r2004 SummaryInfo texts (RS 1 and the zero).
  if (dat->version < R_2007 && bit_empty_T (_obj->description))
    bit_write_RS (dat, 0);
  else
    bit_write_T16 (dat, _obj->description);
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
    {
      char *u8 = bit_T_to_utf8 (_obj->description);
      LOG_TRACE ("_obj->description: %s [T16]\n", u8 ? u8 : "");
      bit_free_T_utf8 (u8, _obj->description);
    }
  // 0 - English, 1- Metric
  bit_write_RS (dat, dwg->header_vars.MEASUREMENT);
  LOG_TRACE ("HEADER.MEASUREMENT: %d [RS]\n", dwg->header_vars.MEASUREMENT);
  return error;
}

static int
encode_auxheader (Dwg_Data *restrict dwg, Bit_Chain *restrict dat)
{
  Bit_Chain *str_dat = dat;
  Dwg_AuxHeader *_obj = &dwg->auxheader;
  Dwg_Object *obj = NULL;
  BITCODE_BL vcount;
  BITCODE_RL olds, news;
  int error = 0;

  encode_check_num_sections ((Dwg_Section_Type_r11)SECTION_AUXHEADER_R2000,
                             dwg);
  olds = dwg->secondheader.sections[SECTION_AUXHEADER_R2000].size;
  news = dwg->header.section[SECTION_AUXHEADER_R2000].size;

  assert (!dat->bit);
  LOG_INFO ("\n=======> AuxHeader: %8zu\n", dat->byte); // size: 123

  dwg->header.section[SECTION_AUXHEADER_R2000].number = 5;
  dwg->header.section[SECTION_AUXHEADER_R2000].address = dat->byte;

  if (!_obj->dwg_version) // todo: needed?
    {
      BITCODE_RS def_unknown_6rs[] = { 4, 0x565, 0, 0, 2, 1 };
      LOG_TRACE ("Use AuxHeader defaults...\n");
      FIELD_VALUE (aux_intro[0]) = 0xff;
      FIELD_VALUE (aux_intro[1]) = 0x77;
      FIELD_VALUE (aux_intro[2]) = 0x01;
      FIELD_VALUE (minus_1) = -1;
      FIELD_VALUE (dwg_version) = dwg->header.dwg_version;
      FIELD_VALUE (maint_version) = dwg->header.maint_version;
      FIELD_VALUE (dwg_version_1) = dwg->header.dwg_version;
      FIELD_VALUE (dwg_version_2) = dwg->header.dwg_version;
      FIELD_VALUE (maint_version_1) = dwg->header.maint_version;
      FIELD_VALUE (maint_version_2) = dwg->header.maint_version;
      memcpy (FIELD_VALUE (unknown_6rs), def_unknown_6rs,
              sizeof (def_unknown_6rs));
      memcpy (&_obj->TDCREATE, &dwg->header_vars.TDCREATE,
              sizeof (BITCODE_TIMERLL));
      memcpy (&_obj->TDUPDATE, &dwg->header_vars.TDUPDATE,
              sizeof (BITCODE_TIMERLL));
      if (dwg->header_vars.HANDSEED)
        FIELD_VALUE (HANDSEED) = dwg->header_vars.HANDSEED->absolute_ref;
    }

    // clang-format off
  #include "auxheader.spec"
  // clang-format on

  news = dwg->header.section[SECTION_AUXHEADER_R2000].size
      = (BITCODE_RL)(dat->byte
                     - dwg->header.section[SECTION_AUXHEADER_R2000].address);
  // maybe we need padding
  if (dat->version == dat->from_version && news < olds)
    {
      for (unsigned i = 0; i < (olds - news); i++)
        bit_write_RC (dat, 0);
    }

  assert (!dat->bit);
  return error;
}

/*------------------------------------------------------------
 * THUMBNAIL preview pictures
 */
static int
encode_r13_thumbnail (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                      const size_t header_crc_address)
{
  int error = 0;
  // When adding Thumbnail after MEASUREMENT, patchup the address later.
  VERSIONS (R_13b1, R_2000)
  {
    if (dwg->header.thumbnail_address != (dat->byte & 0xFFFFFFFF))
      {
        // patchup header.thumbnail_address
        size_t oldpos = dat->byte;
        dwg->header.thumbnail_address = dat->byte & 0xFFFFFFFF;
        dat->byte = 0x0D;
        bit_write_RL (dat, dwg->header.thumbnail_address);
        LOG_TRACE ("header.thumbnail_address => " FORMAT_RL " [RL] @0x0d\n",
                   dwg->header.thumbnail_address);
        assert (header_crc_address);
        if (header_crc_address)
          {
            dat->byte = header_crc_address;
            bit_write_CRC (dat, 0, 0xC0C1);
            LOG_TRACE ("header.CRC updated [RSx] @%" PRIuSIZE "\n",
                       header_crc_address);
          }
        else
          LOG_WARN ("header.CRC not updated!\n");
        dat->byte = oldpos;
      }
  }
  SINCE (R_13b1)
  {
    const size_t size = dwg_thumbnail_payload_size (&dwg->thumbnail);
    dat->bit = 0;
    LOG_TRACE ("\n=======> Thumbnail:       %4zu\n", dat->byte);
    write_sentinel (dat, DWG_SENTINEL_THUMBNAIL_BEGIN);
    if (!size)
      {
        bit_write_RL (dat, 5); // overall size
        LOG_TRACE ("Thumbnail size: 5 [RL]\n");
        bit_write_RC (dat, 0); // num_pictures
        LOG_TRACE ("Thumbnail num_pictures: 0 [RC]\n");
      }
    else
      bit_write_TF (dat, dwg->thumbnail.chain + dwg->thumbnail.byte, size);
    write_sentinel (dat, DWG_SENTINEL_THUMBNAIL_END);
    {
      BITCODE_RL bmpsize;
      BITCODE_RC type;
      dwg_bmp (dwg, &bmpsize, &type);
      if (bmpsize > dwg->thumbnail.size)
        LOG_ERROR ("thumbnail size overflow: %i > %" PRIuSIZE "\n", bmpsize,
                   dwg->thumbnail.size);
    }
    LOG_TRACE ("         Thumbnail (end): %4zu\n", dat->byte);
  }
  return error;
}

/*------------------------------------------------------------
 * Header Variables
 */
static int
encode_header_vars (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                    Dwg_Version_Type orig_from_version)
{
  int error;
  size_t size_adr;
  Dwg_Section_Type sec_id;
  BITCODE_RLL address;
  SINCE (R_2004)
  {
    sec_id = SECTION_HEADER;
  }
  else
  {
    sec_id = (Dwg_Section_Type)SECTION_HEADER_R13;
  }
  assert (!dat->bit);
  LOG_INFO ("\n=======> Header Variables:   %4zu\n", dat->byte);
  if (!dwg->header.section)
    {
      LOG_ERROR ("Empty header.section");
      return DWG_ERR_OUTOFMEM;
    }
  dwg->header.section[sec_id].number = 0;
  dwg->header.section[sec_id].address = dat->byte;
  write_sentinel (dat, DWG_SENTINEL_VARIABLE_BEGIN);
  size_adr = dat->byte;
  bit_write_RL (dat, 540); // Size placeholder

  SINCE (R_2007)
  {
    // R2007+: use split streams (main, handle, string).
    // The section layout after sentinel+size+hsize+bitsize is:
    //   [main data] [string data + data_size(RS) + endbit(B)] [handle data]
    // bitsize = 32 + main_bits + string_bits + 16 + 1
    size_t bitsize_hi_adr = 0, bitsize_adr;
    size_t data_start;
    BITCODE_RL bitsize;
    Bit_Chain hdl_dat = { 0 }, str_dat = { 0 };

    if ((dat->version >= R_2010 && dwg->header.maint_version > 3)
        || dat->version >= R_2018)
      {
        bitsize_hi_adr = dat->byte;
        bit_write_RL (dat, 0); // bitsize_hi placeholder
      }
    bitsize_adr = dat->byte;
    bit_write_RL (dat, 0); // bitsize placeholder
    data_start = dat->byte;

    // Allocate separate buffers for handle and string streams
    bit_chain_alloc (&hdl_dat);
    hdl_dat.version = dat->version;
    hdl_dat.from_version = dat->from_version;
    hdl_dat.opts = dat->opts;
    bit_chain_alloc (&str_dat);
    str_dat.version = dat->version;
    str_dat.from_version = dat->from_version;
    str_dat.opts = dat->opts;

    error = dwg_encode_header_variables (dat, &hdl_dat, &str_dat, dwg);
    if (dat->from_version != orig_from_version)
      dat->from_version = orig_from_version;

    // Assemble: main data (already in dat) + string data + footer + handle
    // data
    {
      size_t main_end = bit_position (dat);
      size_t str_bits = bit_position (&str_dat);
      size_t hdl_bits = bit_position (&hdl_dat);
      size_t data_size = str_bits;

      // Append string stream data
      if (str_bits)
        bit_copy_chain (dat, &str_dat);
      // String footer: data_size(RS) + endbit(B)
      if (data_size >= 0x8000)
        {
          bit_write_RS (dat, (data_size >> 15) & 0xFFFF);
          bit_write_RS (dat, (data_size & 0x7FFF) | 0x8000);
        }
      else
        bit_write_RS (dat, (BITCODE_RS)data_size & 0xFFFF);
      bit_write_B (dat, str_bits ? 1 : 0); // endbit
      LOG_TRACE ("header string stream data_size: %u endbit: %d\n",
                 (unsigned)data_size, str_bits ? 1 : 0);

      // bitsize: 32 (bitsize field) + main + string + footer
      bitsize = (BITCODE_RL)(32 + bit_position (dat) - data_start * 8);

      // Append handle stream data
      if (hdl_bits)
        bit_copy_chain (dat, &hdl_dat);
    }

    // Pad to byte boundary
    if (dat->bit)
      {
        dat->bit = 0;
        dat->byte++;
      }

    // Patch bitsize and bitsize_hi
    {
      size_t pos = bit_position (dat);
      if (bitsize_hi_adr)
        {
          bit_set_position (dat, bitsize_hi_adr * 8);
          bit_write_RL (dat, 0);
        }
      bit_set_position (dat, bitsize_adr * 8);
      bit_write_RL (dat, bitsize);
      LOG_TRACE ("bitsize: " FORMAT_RL " [RL] @%" PRIuSIZE "\n", bitsize,
                 bitsize_adr);
      bit_set_position (dat, pos);
    }
    free (hdl_dat.chain);
    free (str_dat.chain);
  }
  else
  {
    // pre-R2007: flat format
    error = dwg_encode_header_variables (dat, dat, dat, dwg);
    // undo minimal HEADER hack
    if (dat->from_version != orig_from_version)
      dat->from_version = orig_from_version;
  }

  encode_patch_RLsize (dat, size_adr);
  // R2010 (maint > 3) and R2018+: the size excludes the 4 byte bitsize_hi
  // word after it, as ODA does. Else ODA computes a CRC over 4 bytes too
  // many and rejects the file with "CRC does not match".
  SINCE (R_2007)
  {
    if ((dat->version >= R_2010 && dwg->header.maint_version > 3)
        || dat->version >= R_2018)
      {
        BITCODE_RL hsize;
        memcpy (&hsize, &dat->chain[size_adr], 4);
        hsize = htole32 (le32toh (hsize) - 4);
        memcpy (&dat->chain[size_adr], &hsize, 4);
      }
  }
  bit_write_CRC (dat, size_adr, 0xC0C1);
  write_sentinel (dat, DWG_SENTINEL_VARIABLE_END);
  address = dwg->header.section[0].address;
  if ((BITCODE_RLL)dat->byte <= address)
    {
      LOG_WARN ("header.section[0].address " FORMAT_RLLx
                " >= dat->byte " FORMAT_RLLx "; "
                "resetting to 0",
                address, (BITCODE_RLL)dat->byte);
      address = 0;
      dwg->header.section[0].address = 0;
    }
  dwg->header.section[0].size
      = (BITCODE_RL)(((BITCODE_RLL)dat->byte - address) & 0xFFFFFFFFu);
  LOG_TRACE ("         Header Variables (end): %4zu\n", dat->byte);
  return error;
}

/*------------------------------------------------------------
 * Classes
 */
static int
encode_classes (Dwg_Data *restrict dwg, Bit_Chain *restrict dat)
{
  int error = 0;
  BITCODE_BL j;
  BITCODE_BS max_num = 499;
  Dwg_Section_Type sec_id;
  size_t size_adr;
  size_t hsize_adr = 0, bitsize_adr = 0, data_start = 0;
  SINCE (R_2004)
  sec_id = SECTION_CLASSES;
  else sec_id = (Dwg_Section_Type)SECTION_CLASSES_R13;
  LOG_INFO ("\n=======> Classes: %4zu (%d)\n", dat->byte, dwg->num_classes);
  if (dwg->num_classes > UINT16_MAX - 500)
    {
      LOG_ERROR ("Invalid dwg->num_classes " FORMAT_BS, dwg->num_classes);
      dwg->num_classes = 0;
      error |= DWG_ERR_VALUEOUTOFBOUNDS | DWG_ERR_CLASSESNOTFOUND;
    }
  dwg->header.section[sec_id].number = 1;
  dwg->header.section[sec_id].address = dat->byte; // FIXME
  write_sentinel (dat, DWG_SENTINEL_CLASS_BEGIN);
  size_adr = dat->byte;  // Size position
  bit_write_RL (dat, 0); // Size placeholder

  SINCE (R_2004)
  {
    if ((dat->version >= R_2010 && dwg->header.maint_version > 3)
        || dat->version >= R_2018)
      {
        hsize_adr = dat->byte;
        // hsize: the high 32 bits of the bit size, so 0, as AutoCAD writes
        // it. AutoCAD rejects an r2010+ CLASSES section with the byte size
        // in this word.
        bit_write_RL (dat, 0);
      }
    if (dat->version >= R_2007)
      {
        bitsize_adr = dat->byte;
        bit_write_RL (dat, 0); // bitsize placeholder
      }
    data_start = dat->byte;
    for (j = 0; j < dwg->num_classes; j++)
      if (dwg->dwg_class[j].number > max_num)
        max_num = dwg->dwg_class[j].number;
    bit_write_BS (dat, max_num);
    LOG_TRACE ("max_num: " FORMAT_BS " [BS]\n", max_num);
    bit_write_RS (dat, 0);
    LOG_TRACE ("rs_zero: " FORMAT_RS " [RS]\n", 0);
    bit_write_B (dat, 1);
    LOG_TRACE ("btrue: " FORMAT_B " [B]\n", 1);
  }
  SINCE (R_2007)
  {
    // R2007+ classes use split streams: main stream for non-string fields,
    // separate string stream for class name strings.
    // Phase 1: write non-string class fields to main stream
    for (j = 0; j < dwg->num_classes; j++)
      {
        Dwg_Class *klass = &dwg->dwg_class[j];
        bit_write_BS (dat, klass->number);
        bit_write_BS (dat, klass->proxyflag);
        bit_write_B (dat, klass->is_zombie);
        bit_write_BS (dat, klass->item_class_id);
        if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
          {
            char *cppname = bit_T_to_utf8 (klass->cppname);
            char *appname = bit_T_to_utf8 (klass->appname);
            LOG_TRACE ("Class %d 0x%x %s\n"
                       " %s \"%s\" %d 0x%x\n",
                       klass->number, klass->proxyflag, klass->dxfname,
                       cppname ? cppname : "", appname ? appname : "",
                       klass->is_zombie, klass->item_class_id);
            bit_free_T_utf8 (cppname, klass->cppname);
            bit_free_T_utf8 (appname, klass->appname);
          }
        SINCE (R_2004)
        {
          if (!klass->dwg_version)
            {
              klass->dwg_version = (BITCODE_BL)dwg->header.dwg_version;
              klass->maint_version = (BITCODE_BL)dwg->header.maint_version;
            }
          bit_write_BL (dat, klass->num_instances);
          // BL in all r2004+ files, r2007 too (AutoCAD's r2007 files have
          // MLEADERSTYLE maint 427, which only fits as BL).
          bit_write_BL (dat, klass->dwg_version);
          bit_write_BL (dat, klass->maint_version);
          bit_write_BL (dat, klass->unknown_1);
          bit_write_BL (dat, klass->unknown_2);
          LOG_TRACE (" %d %d\n", (int)klass->num_instances,
                     (int)klass->dwg_version);
        }
      }

    // Phase 2: write string data
    {
      size_t str_start = bit_position (dat);
      size_t data_size;
      for (j = 0; j < dwg->num_classes; j++)
        {
          Dwg_Class *klass = &dwg->dwg_class[j];
          bit_write_T_TU (dat, klass->appname);
          bit_write_T_TU (dat, klass->cppname);
          if (klass->dxfname_u)
            bit_write_TU (dat, klass->dxfname_u);
          else
            {
              BITCODE_T dxfname = bit_utf8_to_T (klass->dxfname);
              bit_write_T_TU (dat, dxfname);
              free (dxfname);
            }
        }
      // Phase 3: string stream footer
      data_size = bit_position (dat) - str_start;
      if (data_size >= 0x8000)
        {
          bit_write_RS (dat, (data_size >> 15) & 0xFFFF);
          bit_write_RS (dat, (data_size & 0x7FFF) | 0x8000);
        }
      else
        bit_write_RS (dat, (BITCODE_RS)data_size & 0xFFFF);
      bit_write_B (dat, 1); // endbit: has strings
      LOG_TRACE ("string stream data_size: %u endbit: 1\n",
                 (unsigned)data_size);
    }
  }
  else
  {
    for (j = 0; j < dwg->num_classes; j++)
      {
        Dwg_Class *klass = &dwg->dwg_class[j];
        bit_write_BS (dat, klass->number);
        bit_write_BS (dat, klass->proxyflag);
        // appname and cppname are converted to the codepage if needed.
        // dxfname is always a plain C string (dxfname_u holds the TU copy).
        bit_write_TV (dat, klass->appname);
        bit_write_TV (dat, klass->cppname);
        bit_write_TV_cstr (dat, klass->dxfname);
        bit_write_B (dat, klass->is_zombie);
        bit_write_BS (dat, klass->item_class_id);
        if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
          {
            char *cppname = bit_T_to_utf8 (klass->cppname);
            char *appname = bit_T_to_utf8 (klass->appname);
            LOG_TRACE ("Class %d 0x%x %s\n"
                       " %s \"%s\" %d 0x%x\n",
                       klass->number, klass->proxyflag, klass->dxfname,
                       cppname ? cppname : "", appname ? appname : "",
                       klass->is_zombie, klass->item_class_id);
            bit_free_T_utf8 (cppname, klass->cppname);
            bit_free_T_utf8 (appname, klass->appname);
          }
        SINCE (R_2004)
        {
          if (!klass->dwg_version)
            {
              klass->dwg_version = (BITCODE_BL)dwg->header.dwg_version;
              klass->maint_version = (BITCODE_BL)dwg->header.maint_version;
            }
          bit_write_BL (dat, klass->num_instances);
          // BL in all r2004+ files, r2007 too (AutoCAD's r2007 files have
          // MLEADERSTYLE maint 427, which only fits as BL).
          bit_write_BL (dat, klass->dwg_version);
          bit_write_BL (dat, klass->maint_version);
          bit_write_BL (dat, klass->unknown_1);
          bit_write_BL (dat, klass->unknown_2);
          LOG_TRACE (" %d %d\n", (int)klass->num_instances,
                     (int)klass->dwg_version);
        }
      }
  }

  /* Patch bitsize for R2007+ */
  if (bitsize_adr)
    {
      BITCODE_RL bitsize;
      // bitsize includes the bitsize field itself (32 bits) plus all data
      // up to and including the string stream endbit
      bitsize = (BITCODE_RL)(32 + bit_position (dat) - data_start * 8);
      {
        size_t pos = bit_position (dat);
        bit_set_position (dat, bitsize_adr * 8);
        bit_write_RL (dat, bitsize);
        LOG_TRACE ("bitsize: " FORMAT_RL " [RL] @%" PRIuSIZE "\n", bitsize,
                   bitsize_adr);
        bit_set_position (dat, pos);
      }
    }

  /* Patch the section size at its beginning
   */
  assert (size_adr);
  encode_patch_RLsize (dat, size_adr);
  // As for the header: with the r2010+ high size word the size excludes
  // its 4 bytes (AutoCAD: size = data bytes after hsize).
  if (hsize_adr)
    {
      BITCODE_RL rsize;
      memcpy (&rsize, &dat->chain[size_adr], 4);
      rsize = htole32 (le32toh (rsize) - 4);
      memcpy (&dat->chain[size_adr], &rsize, 4);
    }
  bit_write_CRC (dat, size_adr, 0xC0C1);
  write_sentinel (dat, DWG_SENTINEL_CLASS_END);
  dwg->header.section[sec_id].size
      = (dat->byte - dwg->header.section[sec_id].address) & 0xFFFFFFFF;
  LOG_TRACE ("       Classes (end): %4zu\n", dat->byte);
  SINCE (R_2004)
  {
    // AutoCAD ends the r2004+ AcDb:Classes section with 8 zero bytes. The
    // 0x0dca belongs at the start of AcDb:AcDbObjects.
    bit_write_RL (dat, 0);
    bit_write_RL (dat, 0);
  }
  else
  {
    // FIXME: for all versions?
    bit_write_RL (dat, 0x0DCA);
    LOG_TRACE ("unknown: %04X [RL]\n", 0x0DCA);
  }
  return error;
}

// by handle, equal handles in index order as before
static int
omap_cmp (const void *a, const void *b)
{
  const Object_Map *x = (const Object_Map *)a;
  const Object_Map *y = (const Object_Map *)b;
  if (x->handle != y->handle)
    return x->handle < y->handle ? -1 : 1;
  return x->index < y->index ? -1 : x->index > y->index ? 1 : 0;
}

/*------------------------------------------------------------
 * Classes
 */
static int
encode_objects_handles (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                        Bit_Chain *restrict sec_dat)
{
  int error = 0;
  int ckr_missing = 1;
  BITCODE_BL i;
  Dwg_Section_Type sec_id;
  size_t size_adr;
  size_t last_offset;
  BITCODE_RLL last_handle;
  size_t prev_offset = 0, entry_start = 0;
  BITCODE_RLL prev_handle = 0;
  int close_page = 0;
  Bit_Chain *old_dat = NULL, *str_dat, *hdl_dat;
  Object_Map *restrict omap;

  old_dat = dat;
  /*------------------------------------------------------------
   * Objects
   */
  SINCE (R_2004)
  {
    sec_id = SECTION_OBJECTS;
    bit_chain_alloc (&sec_dat[sec_id]);
    str_dat = hdl_dat = dat = &sec_dat[sec_id];
    bit_chain_set_version (dat, old_dat);
    // r2004+: the AcDbObjects section starts with RL 0x0dca (ODA spec 20,
    // AutoCAD writes it), the object map offsets count from the section
    // start, not after the classes. AutoCAD rejects an r2004 file without
    // it.
    if (dat->size < dat->byte + 4)
      bit_chain_alloc_size (dat, 4);
    bit_write_RL (dat, 0x0DCA);
  }
  LOG_INFO ("\n=======> Objects: %4zu\n", dat->byte);
  size_adr = dat->byte;

  /* Sort object-map by ascending handles
   */
  LOG_TRACE ("num_objects: %i\n", dwg->num_objects);
  LOG_TRACE ("num_object_refs: %i\n", dwg->num_object_refs);
  omap = (Object_Map *)calloc (dwg->num_objects, sizeof (Object_Map));
  if (!omap)
    {
      LOG_ERROR ("Out of memory");
      return DWG_ERR_OUTOFMEM;
    }
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_HANDLE)
    {
      LOG_HANDLE ("\nSorting objects...\n");
      for (i = 0; i < dwg->num_objects; i++)
        fprintf (OUTPUT, "Object(%3i): " FORMAT_HV " / idx: %u\n", i,
                 dwg->object[i].handle.value, dwg->object[i].index);
    }
  // init unsorted
  for (i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->type == DWG_TYPE_UNUSED)
        {
          LOG_TRACE ("Skip unused object %s " FORMAT_BL " " FORMAT_HV "\n",
                     obj->name ? obj->name : "", i, obj->handle.value);
          continue;
        }
      if (obj->type == DWG_TYPE_FREED)
        {
          LOG_TRACE ("Skip freed object %s " FORMAT_BL " " FORMAT_HV "\n",
                     obj->name ? obj->name : "", i, obj->handle.value);
          continue;
        }
      omap[i].index = i; // i.e. dwg->object[j].index
      omap[i].handle = dwg->object[i].handle.value;
    }
  // sort by handle, O(n log n): the input order is arbitrary
  qsort (omap, dwg->num_objects, sizeof (Object_Map), omap_cmp);
  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_HANDLE)
    {
      LOG_HANDLE ("\nSorted handles:\n");
      for (i = 0; i < dwg->num_objects; i++)
        fprintf (OUTPUT, "Handle(%3i): " FORMAT_HV " / idx: " FORMAT_BL "\n",
                 i, omap[i].handle, omap[i].index);
    }

  UNTIL (R_2000i)
  {
    dwg->objfreespace.objects_address = dat->byte & UINT32_MAX;
  }
  /* Write the sorted objects
   */
  for (i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj;
      BITCODE_BL index = omap[i].index;
      BITCODE_UMC hdloff = omap[i].handle - (i ? omap[i - 1].handle : 0);
      BITCODE_MC off = (dat->byte - (i ? omap[i - 1].address : 0)) & INT32_MAX;
      size_t end_address;
      if (!index && !omap[i].handle)
        continue; // skipped objects
      LOG_TRACE ("\n> Next object: " FORMAT_BL " Handleoff: " FORMAT_UMC
                 " [UMC] Offset: " FORMAT_MC " [MC] @%" PRIuSIZE "\n"
                 "==========================================\n",
                 i, hdloff, off, dat->byte);
      omap[i].address = dat->byte;
      if (index > dwg->num_objects)
        {
          LOG_ERROR ("Invalid object map index " FORMAT_BL ", max " FORMAT_BL
                     ". Skipping",
                     index, dwg->num_objects);
          error |= DWG_ERR_VALUEOUTOFBOUNDS;
          continue;
        }
      obj = &dwg->object[index];
      if (obj->type == DWG_TYPE_UNUSED || obj->type == DWG_TYPE_FREED)
        {
          continue;
        }
        // change the address to the linearly sorted one
#ifndef NDEBUG
      PRE (R_2004)
      {
        assert (dat->byte);
      }
#endif
      if (!obj->parent)
        obj->parent = dwg;
      error |= dwg_encode_add_object (obj, dat, dat->byte);

#ifndef NDEBUG
      // check if this object overwrote at address 0. but with r2004 it starts
      // fresh.
      if (dwg->header.version >= R_1_2 && dwg->header.version < R_2004)
        {
          if (dat->size < 6 || dat->chain[0] != 'A' || dat->chain[1] != 'C')
            {
              LOG_ERROR ("Encode overwrite pos 0, invalid DWG magic");
              return DWG_ERR_INVALIDDWG;
            }
          assert (dat->size > 6);
          assert (dat->chain[0] == 'A');
          assert (dat->chain[1] == 'C');
        }
#endif
      end_address = omap[i].address + (size_t)obj->size; // from RL
      if (end_address > dat->size)
        {
          assert (obj->size < DWG_MAX_OBJSIZE);
          bit_chain_alloc_size (dat, end_address - dat->size);
        }
    }

  if (DWG_LOGLEVEL >= DWG_LOGLEVEL_HANDLE)
    {
      LOG_HANDLE ("\nSorted objects:\n");
      for (i = 0; i < dwg->num_objects; i++)
        LOG_HANDLE ("Object(%d): " FORMAT_HV " / Address: %" PRIuSIZE
                    " / Idx: " FORMAT_BL "\n",
                    i, omap[i].handle, omap[i].address, omap[i].index);
    }
  bit_write_CRC (dat, size_adr, 0xC0C1);

  /*------------------------------------------------------------
   * Object-map
   * split into chunks of max. 2030
   */
  LOG_INFO ("\n=======> Object Map: %4zu\n", dat->byte);
  SINCE (R_2004)
  {
    sec_id = SECTION_HANDLES;
    bit_chain_init_dat (&sec_dat[sec_id], (8 * dwg->num_objects) + 32, dat);
    str_dat = hdl_dat = dat = &sec_dat[sec_id];
    size_adr = 0;
    dat->byte += 2; // reserve initial RS_BE page size
  }
  else
  {
    sec_id = (Dwg_Section_Type)SECTION_HANDLES_R13;
    dwg->header.section[sec_id].number = 2;
    dwg->header.section[sec_id].address = dat->byte;
    size_adr
        = dat->byte; // Correct value of section size must be written later
    dat->byte += 2;
  }

  last_offset = 0;
  last_handle = 0;
  for (i = 0; i < dwg->num_objects; i++)
    {
      BITCODE_BL index;
      BITCODE_UMC handleoff;
      BITCODE_MC offset;

      index = omap[i].index;
      if (!index && !omap[i].handle)
        continue; // skipped objects
    handlemap_entry:
      entry_start = dat->byte;
      handleoff = omap[i].handle - last_handle;
      bit_write_UMC (dat, handleoff);
      LOG_HANDLE ("Handleoff(%3i): " FORMAT_UMC " [UMC] (" FORMAT_HV "), ",
                  index, handleoff, omap[i].handle);
      last_handle = omap[i].handle;

      offset = (omap[i].address - last_offset) & INT32_MAX;
      bit_write_MC (dat, offset);
      last_offset = omap[i].address;
      LOG_HANDLE ("Offset: " FORMAT_MC " [MC] @%" PRIuSIZE "\n", offset,
                  last_offset);

      ckr_missing = 1;
      /* AutoCAD's pages are at most 2032 bytes (0x7F0, with the size field).
         An entry that would not fit starts the next page, with the deltas
         restarting at 0. */
      if (dat->byte - size_adr > 2032 && entry_start - size_adr > 2)
        {
          dat->byte = entry_start;
          dat->bit = 0;
          last_handle = prev_handle;
          last_offset = prev_offset;
          close_page = 1;
        }
      else
        {
          prev_handle = last_handle;
          prev_offset = last_offset;
        }
      if (close_page || dat->byte - size_adr >= 2032)
        {
          ckr_missing = 0;
          assert (size_adr || dwg->header.version >= R_2004);
#ifdef ENCODE_PATCH_RSSIZE
          encode_patch_RSsize (dat, size_adr);
#else
          sec_size = (dat->byte - size_adr) & UINT_MAX;
          dat->chain[size_adr] = sec_size >> 8;
          dat->chain[size_adr + 1] = sec_size & 0xFF;
          LOG_TRACE ("Handles page size: %u [RS_BE] @%" PRIuSIZE "\n",
                     sec_size, size_adr);
#endif
          bit_write_CRC_BE (dat, size_adr, 0xC0C1);

          size_adr = dat->byte;
          dat->byte += 2;
          last_offset = 0;
          last_handle = 0;
          prev_offset = 0;
          prev_handle = 0;
          if (close_page)
            {
              close_page = 0;
              goto handlemap_entry; // the entry that did not fit
            }
        }
    }
  // printf ("Obj size: %u\n", i);
  if (ckr_missing)
    {
#ifndef NDEBUG
      PRE (R_2004)
      {
        assert (size_adr);
      }
#endif
#ifdef ENCODE_PATCH_RSSIZE
      encode_patch_RSsize (dat, size_adr);
#else
      sec_size = (dat->byte - size_adr) & UINT_MAX;
      dat->chain[size_adr] = sec_size >> 8;
      dat->chain[size_adr + 1] = sec_size & 0xFF;
      LOG_TRACE ("Handles page size: %u [RS_BE] @%" PRIuSIZE "\n", sec_size,
                 size_adr);
#endif
      bit_write_CRC_BE (dat, size_adr, 0xC0C1);
    }
#ifndef NDEBUG
  if (dwg->header.version >= R_1_2 && dwg->header.version < R_2004)
    {
      if (dat->size < 4 || dat->chain[0] != 'A' || dat->chain[1] != 'C')
        {
          LOG_ERROR ("Encode overwrite pos 0");
          return DWG_ERR_INVALIDDWG;
        }
      assert (dat->chain[0] == 'A');
      assert (dat->chain[1] == 'C');
    }
  PRE (R_2004)
  {
    assert (dat->byte);
  }
#endif
  size_adr = dat->byte;
  bit_write_RS_BE (dat, 2); // last section_size 2
  LOG_TRACE ("Handles page size: %u [RS_BE] @%" PRIuSIZE "\n", 2, size_adr);
  bit_write_CRC_BE (dat, size_adr, 0xC0C1);

  /* Calculate and write the size of the object map
   */
  dwg->header.section[sec_id].size
      = (dat->byte - dwg->header.section[sec_id].address) & 0xFFFFFFFF;
  free (omap);
  return error;
}

static int
encode_objfreespace_2ndheader (Dwg_Data *restrict dwg, Bit_Chain *restrict dat)
{
  int error = 0;

  /*------------------------------------------------------------
   * ObjFreeSpace and Second header - r13-r2000 only.
   * Note: partially also since r2004.
   */
  if (dwg->header.version >= R_13 && dwg->header.version < R_2004
      && dwg->header.num_sections > 3)
    {
      assert (dat->byte);
      dwg->header.section[SECTION_OBJFREESPACE_R13].number = 3;
      if (dwg->objfreespace.numnums)
        {
          LOG_INFO ("\n=======> ObjFreeSpace 3 (start): %4u\n",
                    (unsigned)dat->byte);
          dwg->header.section[SECTION_OBJFREESPACE_R13].address = dat->byte;
          dwg->header.section[SECTION_OBJFREESPACE_R13].size = 53;
          error |= encode_objfreespace_private (dat, dwg);
          LOG_INFO ("=======> ObjFreeSpace 3 (end): %4u\n",
                    (unsigned)dat->byte);
        }
    }

  if (dwg->header.version >= R_13 && dwg->header.version < R_2004
      && dwg->secondheader.codepage)
    {
      struct _dwg_secondheader *_obj = &dwg->secondheader;
      Dwg_Object *obj = NULL;
      size_t size_adr;
      BITCODE_BL i;

      LOG_INFO ("\n=======> Second Header: %4zu\n", dat->byte + 16);
      write_sentinel (dat, DWG_SENTINEL_2NDHEADER_BEGIN);
      size_adr = dat->byte;
      dwg->secondheader.address = (BITCODE_RL)(size_adr - 16) & UINT32_MAX;
      dwg->fhdr.r2004_header.secondheader_address = size_adr - 16;
      if (!_obj->sections[SECTION_TEMPLATE_R13].address
          && section_find (section_order, dwg->header.num_sections,
                           SECTION_TEMPLATE_R13))
        {
          // Template address may change when this size changes. But in ACAD
          // dwg's, the template address is just zeroed.
          dwg->header.section[SECTION_TEMPLATE_R13].number
              = _obj->sections[SECTION_TEMPLATE_R13].nr = 4;
          dwg->header.section[SECTION_TEMPLATE_R13].address
              = _obj->sections[SECTION_TEMPLATE_R13].address = 0;
          dwg->header.section[SECTION_TEMPLATE_R13].size
              = _obj->sections[SECTION_TEMPLATE_R13].size = 0;
        }
      if (!_obj->size && !_obj->num_sections)
        {
          const char *code = dwg_version_codes (dwg->header.version);
          LOG_TRACE ("Use secondheader defaults...\n");
          strcpy ((char *)&_obj->version[0], &code[0]);
          memset (&_obj->version[7], 0, 4);
          // TODO detect what it is
          _obj->junk_r14 = UINT64_C (0x989543D074AE8021);
        }
      _obj->maint_rel_version = dwg->header.maint_rel_version;
      _obj->zero_one_or_three = dwg->header.zero_one_or_three;
      _obj->dwg_versions
          = (BITCODE_RS)(((BITCODE_RS)dwg->header.maint_version << 8)
                         | dwg->header.dwg_version);
      _obj->codepage = dwg->header.codepage;
      // always recompute sections, even with dwgrewrite
      if (dwg->header.sections > 6)
        dwg->header.sections = 6;
      _obj->num_sections = dwg->header.sections;
      for (i = 0; i < MIN (dwg->header.sections, 7U); i++)
        {
          _obj->sections[i].nr = dwg->header.section[i].number;
          _obj->sections[i].address = dwg->header.section[i].address;
          _obj->sections[i].size = dwg->header.section[i].size;
        }
      // always set handles from the header vars
      if (!_obj->num_handles)
        _obj->num_handles = 14;

#define SET_HDL(i, NAM)                                                       \
  _obj->handles[i].nr = i;                                                    \
  if (dwg->header_vars.NAM)                                                   \
    {                                                                         \
      unsigned char chain[8] = { 0 };                                         \
      Bit_Chain hdat                                                          \
        = { chain, 8L, 0L, 0L, 0, 0, 30, R_INVALID, R_INVALID, NULL };        \
      bit_H_to_dat (&hdat, &dwg->header_vars.NAM->handleref);                 \
      /* num_hdl is the size: just the bytes bit_H_to_dat wrote */            \
      _obj->handles[i].num_hdl = (BITCODE_RC)MIN (hdat.byte, (size_t)8);      \
      _obj->handles[i].name = #NAM;                                           \
      for (int k = 0; k < (int)_obj->handles[i].num_hdl; k++)                 \
        _obj->handles[i].hdl[k] = hdat.chain[k];                              \
    }

      SET_HDL (0, HANDSEED);
      SET_HDL (1, BLOCK_CONTROL_OBJECT);
      SET_HDL (2, LAYER_CONTROL_OBJECT);
      SET_HDL (3, STYLE_CONTROL_OBJECT);
      SET_HDL (4, LTYPE_CONTROL_OBJECT);
      SET_HDL (5, VIEW_CONTROL_OBJECT);
      SET_HDL (6, UCS_CONTROL_OBJECT);
      SET_HDL (7, VPORT_CONTROL_OBJECT);
      SET_HDL (8, APPID_CONTROL_OBJECT);
      SET_HDL (9, DIMSTYLE_CONTROL_OBJECT);
      SET_HDL (10, VX_CONTROL_OBJECT);
      SET_HDL (11, DICTIONARY_NAMED_OBJECT);
      SET_HDL (12, DICTIONARY_ACAD_MLINESTYLE);
      SET_HDL (13, DICTIONARY_ACAD_GROUP);

      encode_secondheader_private (dat, dwg);
      dwg->secondheader.size
          = (BITCODE_RL)(dat->byte - size_adr + 16) & UINT32_MAX;
      encode_patch_RLsize (dat, size_adr);
      bit_write_CRC (dat, size_adr, 0xC0C1);
      VERSIONS (R_14, R_2000)
      {
        FIELD_RLL (junk_r14, 0);
      }
      write_sentinel (dat, DWG_SENTINEL_2NDHEADER_END);
    }
  return error;
}

/* The 3DLINE of r2.4 - r10 is a LINE since r11 */
static int
upconvert_3DLINE_to_LINE (Dwg_Object *restrict obj)
{
  const Dwg_Data *dwg = obj->parent;
  Dwg_Object_Entity *_ent = obj->tio.entity;
  Dwg_Entity__3DLINE *old = _ent->tio._3DLINE;
  Dwg_Entity_LINE *line
      = (Dwg_Entity_LINE *)calloc (1, sizeof (Dwg_Entity_LINE));
  if (!line)
    return DWG_ERR_OUTOFMEM;
  line->parent = _ent;
  line->start.x = old->start.x;
  line->start.y = old->start.y;
  line->start.z = old->start.z;
  line->end.x = old->end.x;
  line->end.y = old->end.y;
  line->end.z = old->end.z;
  line->z_is_zero = old->start.z == 0.0 && old->end.z == 0.0;
  line->thickness = old->thickness;
  line->extrusion.x = old->extrusion.x;
  line->extrusion.y = old->extrusion.y;
  line->extrusion.z = old->extrusion.z;
  if (line->extrusion.x == 0.0 && line->extrusion.y == 0.0
      && line->extrusion.z == 0.0)
    line->extrusion.z = 1.0;
  free (old);
  _ent->tio.LINE = line;
  obj->type = obj->fixedtype = DWG_TYPE_LINE;
  if (dwg->opts & DWG_OPTS_INJSON)
    {
      free (obj->name);
      obj->name = strdup ("LINE");
    }
  else
    obj->name = (char *)"LINE";
  if (dwg->opts & DWG_OPTS_IN)
    {
      free (obj->dxfname);
      obj->dxfname = strdup ("LINE");
    }
  else
    obj->dxfname = (char *)"LINE";
  LOG_TRACE ("change 3DLINE " FORMAT_HV " to LINE\n", obj->handle.value);
  return 0;
}

/* The common fields of a DIMENSION, or NULL */
static Dwg_DIMENSION_common *
upconvert_is_DIMENSION (const Dwg_Object *restrict obj)
{
  if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
    return NULL;
  switch (obj->fixedtype)
    {
    case DWG_TYPE_DIMENSION_ORDINATE:
    case DWG_TYPE_DIMENSION_LINEAR:
    case DWG_TYPE_DIMENSION_ALIGNED:
    case DWG_TYPE_DIMENSION_ANG3PT:
    case DWG_TYPE_DIMENSION_ANG2LN:
    case DWG_TYPE_DIMENSION_RADIUS:
    case DWG_TYPE_DIMENSION_DIAMETER:
      return (Dwg_DIMENSION_common *)obj->tio.entity->tio.DIMENSION_ANG2LN;
    default:
      return NULL;
    }
}

/* A pre-r13 DIMENSION has no flag for its own block (32), without it other
   readers create a new block for it. And it has no dimstyle before r11.
   Returns the number of dimensions without dimstyle. */
static BITCODE_BL
upconvert_DIMENSIONs (Dwg_Data *restrict dwg, const BITCODE_RLL dimstyle)
{
  BITCODE_BL missing = 0;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_DIMENSION_common *dim = upconvert_is_DIMENSION (obj);
      if (!dim)
        continue;
      if (dim->block && dim->block->absolute_ref && !(dim->flag1 & 2))
        {
          dim->flag1 |= 2;
          dim->flag |= 0x20;
          LOG_TRACE ("%s " FORMAT_HV ".flag1 = %d [RC]\n", obj->name,
                     obj->handle.value, dim->flag1);
        }
      // the r13 fields, as with a DXF import. The measurement is unknown,
      // with 0 other readers recreate the block contents
      if (dim->act_measurement == 0.0)
        dim->act_measurement = -1.0;
      if (!dim->attachment)
        dim->attachment = 5;
      if (!dim->lspace_style)
        dim->lspace_style = 1;
      if (dim->lspace_factor == 0.0)
        dim->lspace_factor = 1.0;
      if (dim->ins_scale.x == 0.0 && dim->ins_scale.y == 0.0
          && dim->ins_scale.z == 0.0)
        dim->ins_scale.x = dim->ins_scale.y = dim->ins_scale.z = 1.0;
      if (dim->dimstyle && dim->dimstyle->absolute_ref)
        continue;
      missing++;
      if (dimstyle)
        {
          // a decoded, not shared ref belongs to the entity
          if (dim->dimstyle && !dim->dimstyle->handleref.is_global)
            free (dim->dimstyle);
          dim->dimstyle = dwg_add_handleref (dwg, 5, dimstyle, NULL);
          LOG_TRACE ("%s " FORMAT_HV ".dimstyle = " FORMAT_REF " [H 3]\n",
                     obj->name, obj->handle.value, ARGS_REF (dim->dimstyle));
        }
    }
  return missing;
}

/* The dimension variables which came with r13 and r2000, in the header and
   in a DIMSTYLE. Unset in a pre-r13 drawing. */
#define UPCONVERT_DIMVARS(o)                                                  \
  if (!(o)->DIMTOLJ)                                                          \
    (o)->DIMTOLJ = 1;                                                         \
  if (!(o)->DIMFIT)                                                           \
    (o)->DIMFIT = 3;                                                          \
  if (!(o)->DIMUNIT)                                                          \
    (o)->DIMUNIT = 2;                                                         \
  if (!(o)->DIMDEC)                                                           \
    (o)->DIMDEC = 4;                                                          \
  if (!(o)->DIMTDEC)                                                          \
    (o)->DIMTDEC = 4;                                                         \
  if (!(o)->DIMALTU)                                                          \
    (o)->DIMALTU = 2;                                                         \
  if (!(o)->DIMALTTD)                                                         \
    (o)->DIMALTTD = 2;                                                        \
  if (!(o)->DIMLUNIT)                                                         \
    (o)->DIMLUNIT = 2;                                                        \
  if (!(o)->DIMATFIT)                                                         \
    (o)->DIMATFIT = 3;                                                        \
  if (!(o)->DIMDSEP)                                                          \
    (o)->DIMDSEP = '.';                                                       \
  if (!(o)->DIMLWD)                                                           \
    (o)->DIMLWD = -2;                                                         \
  if (!(o)->DIMLWE)                                                           \
    (o)->DIMLWE = -2

/* The header variables which a pre-r13 drawing does not have, and the same
   in its dimstyles. As 0 other readers take them as changed, and recreate
   the dimension blocks. */
static void
upconvert_header_vars (Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;

  UPCONVERT_DIMVARS (vars);
  // ByLayer, no lineweights displayed, extended names, color plotstyles
  vars->CELWEIGHT = -1;
  vars->LWDISPLAY = 0;
  vars->XEDIT = 1;
  vars->EXTNAMES = 1;
  vars->PSTYLEMODE = 1;
  vars->FLAGS = 0x2a1d;
  vars->PROXYGRAPHICS = 1;
  if (!vars->TREEDEPTH)
    vars->TREEDEPTH = 3020;
  if (vars->CMLSCALE == 0.0)
    vars->CMLSCALE = 1.0;
  if (vars->CELTSCALE == 0.0)
    vars->CELTSCALE = 1.0;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object_DIMSTYLE *_obj;
      if (obj->fixedtype != DWG_TYPE_DIMSTYLE || !obj->tio.object
          || !obj->tio.object->tio.DIMSTYLE)
        continue;
      _obj = obj->tio.object->tio.DIMSTYLE;
      UPCONVERT_DIMVARS (_obj);
      if ((!_obj->DIMTXSTY || !_obj->DIMTXSTY->absolute_ref) && vars->DIMTXSTY
          && vars->DIMTXSTY->absolute_ref)
        {
          // a decoded, not shared ref belongs to the object
          if (_obj->DIMTXSTY && !_obj->DIMTXSTY->handleref.is_global)
            free (_obj->DIMTXSTY);
          _obj->DIMTXSTY
              = dwg_add_handleref (dwg, 5, vars->DIMTXSTY->absolute_ref, NULL);
        }
    }
}
#undef UPCONVERT_DIMVARS

/* A pre-r13 drawing (DWG, DXF or JSON) written as r13 or later: add the
   tables, dictionaries, blocks and layouts which it lacks, convert the
   entities which r13 does not have anymore, set the variables which came
   later and take a valid codepage: r11 has "undefined" there, which other
   readers reject. */
static int
upconvert_preR13 (Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  int error = 0;
  LOG_TRACE ("Upconvert from %s\n",
             dwg_version_type (dwg->header.from_version));
  if (dwg->header.codepage == CP_UNDEFINED)
    dwg->header.codepage = CP_ANSI_1252;
  // the owners, lists and handles of a decoded DWG, or of its JSON
  error |= dwg_upconvert_preR13 (dwg);
  if (error >= DWG_ERR_CRITICAL)
    return error;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (obj->fixedtype == DWG_TYPE__3DLINE
          && obj->supertype == DWG_SUPERTYPE_ENTITY && obj->tio.entity
          && obj->tio.entity->tio._3DLINE)
        error |= upconvert_3DLINE_to_LINE (obj);
      // a decoded pre-r13 DWG has the old entity types
      if (obj->fixedtype != DWG_TYPE_UNUSED && obj->fixedtype < DWG_TYPE_GROUP
          && obj->type != (BITCODE_BS)obj->fixedtype)
        {
          LOG_HANDLE ("%s.type %u => %u\n", obj->name, (unsigned)obj->type,
                      (unsigned)obj->fixedtype);
          obj->type = (BITCODE_BS)obj->fixedtype;
        }
    }
  dwg_complete_Document (dwg, 0);
  // the dimensions without dimstyle take the current one, or a new Standard
  if (upconvert_DIMENSIONs (dwg, UINT64_C (0)))
    {
      if (!vars->DIMSTYLE || !vars->DIMSTYLE->absolute_ref)
        {
          BITCODE_H ref
              = dwg_find_tablehandle_silent (dwg, "Standard", "DIMSTYLE");
          Dwg_Object_DIMSTYLE *dimstyle
              = ref ? NULL : dwg_add_DIMSTYLE (dwg, "Standard");
          const BITCODE_RLL hdl = ref ? ref->absolute_ref
                                  : dimstyle
                                      ? dwg_obj_generic_handlevalue (dimstyle)
                                      : 0;
          if (hdl)
            vars->DIMSTYLE = dwg_add_handleref (dwg, 5, hdl, NULL);
        }
      if (vars->DIMSTYLE && vars->DIMSTYLE->absolute_ref)
        upconvert_DIMENSIONs (dwg, vars->DIMSTYLE->absolute_ref);
    }
  upconvert_header_vars (dwg);
  return error;
}

/**
 * dwg_encode(): the current generic encoder entry point.
 *
 * TODO: 2007 maps.
 * 2010+ uses the 2004 format.
 * Returns a summary bitmask of all errors.
 * Skip all MATERIAL objects, DICTS and common properties
 */
AFL_GCC_TOOBIG
EXPORT int
dwg_encode (Dwg_Data *restrict dwg, Bit_Chain *restrict dat)
{
  int error = 0;
  BITCODE_BL i, j;
  size_t section_address, header_crc_address = 0;
  Bit_Chain *old_dat = NULL, *str_dat, *hdl_dat;
  Dwg_Section_Type sec_id;
  Dwg_Version_Type orig_from_version = dwg->header.from_version;
  Bit_Chain sec_dat[SECTION_SYSTEM_MAP + 1]
      = { 0 }; // to encode each r2004 section

  dwg->cur_index = 0;
  if (dwg->opts)
    loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
#ifdef USE_TRACING
  /* Before starting, set the logging level, but only do so once.  */
  if (!env_var_checked_p)
    {
      char *probe = getenv ("LIBREDWG_TRACE");
      if (probe)
        loglevel = atoi (probe);
      env_var_checked_p = true;
    }
#endif /* USE_TRACING */

  if (dwg->header.version != dwg->header.from_version)
    LOG_TRACE ("Encode version %s (%s) from version %s (%s)\n",
               dwg_version_codes (dwg->header.version),
               dwg_version_type (dwg->header.version),
               dwg_version_codes (dwg->header.from_version),
               dwg_version_type (dwg->header.from_version));
  else
    LOG_TRACE ("Encode version %s (%s)\n",
               dwg_version_codes (dwg->header.version),
               dwg_version_type (dwg->header.version));

  // an r13+ drawing from a pre-r13 DWG, DXF or JSON: add what it lacks
  if (dwg->header.from_version != R_INVALID
      && dwg->header.from_version < R_13b1 && dwg->header.version >= R_13b1)
    {
      error |= upconvert_preR13 (dwg);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }

#ifdef ENCODE_UNKNOWN_AS_DUMMY
  // We cannot write unknown_bits into another version, or when it's coming
  // from DXF. Same-version JSON imports keep the raw unknown_bits dump.
  // Otherwise write a PLACEHOLDER/DUMMY or POINT instead. Later maybe PROXY.
  // This is controversial and breaks roundtrip tests, but helps
  // ACAD imports.
  if (dwg_supports_eed (dwg)
      && (dwg->header.version != dwg->header.from_version
          || (dwg->opts & DWG_OPTS_INDXF)))
    {
      int fixup = 0;
      // Scan for invalid/unstable/unsupported objects and entities
      // and eliminate or replace them with placeholders.
      LOG_TRACE ("Scan for unsupported objects\n");
      for (i = 0; i < dwg->num_objects; i++)
        {
          Dwg_Object *obj = &dwg->object[i];
          if (obj->fixedtype == DWG_TYPE_UNKNOWN_OBJ
              || obj->fixedtype == DWG_TYPE_UNKNOWN_ENT)
            {
              fixup++;
              break;
            }
        }
      if (fixup)
        {
          BITCODE_RLL new_appid;
          BITCODE_BS placeholder_type = 0;
          LOG_TRACE ("Found unsupported objects, add APPID LibreDWG\n");
          new_appid = add_LibreDWG_APPID (dwg);
          if (new_appid)
            {
              fixup = 0;
              // if not found leaves placeholder_type at 0 to use DUMMY
              LOG_HANDLE ("find_class ACDBPLACEHOLDER\n");
              if (!dwg_find_class (dwg, "ACDBPLACEHOLDER", &placeholder_type))
                {
                  // DXF has no class list for it. A DUMMY object (type 75)
                  // is not readable by ODA.
                  int id = dwg_require_class (dwg, "ACDBPLACEHOLDER", 15);
                  placeholder_type = id >= 500 ? (BITCODE_BS)id : 0;
                }
              if (placeholder_type < 500)
                {
                  LOG_ERROR ("Invalid class_id %d for ACDBPLACEHOLDER",
                             (int)placeholder_type);
                  placeholder_type = 0;
                }
              for (i = 0; i < dwg->num_objects; i++)
                {
                  Dwg_Object *obj = &dwg->object[i];
                  if (obj->fixedtype == DWG_TYPE_UNKNOWN_OBJ
                      || obj->fixedtype == DWG_TYPE_UNKNOWN_ENT)
                    {
                      fixup++;
                      // replace entities with points, objects with
                      // placeholders
                      LOG_HANDLE ("encode_unknown_as_dummy\n");
                      encode_unknown_as_dummy (dat, obj, placeholder_type);
                    }
                  // what to do with links to MATERIAL/...
                  if (dwg->header.version >= R_13b1 && obj->handle.value == 0xC
                      && obj->fixedtype == DWG_TYPE_DICTIONARY)
                    fixup_NOD (dwg, obj); // named object dict
                }
              LOG_TRACE ("Fixed %d unsupported objects\n\n", fixup);
            }
        }
    }
#endif
  // also from a R13/R14 DXF (FreeCAD writes R14 DXF): its BYLAYER, BYBLOCK,
  // STANDARD were kept in the R2000 DWG. Not from JSON, which may be
  // written back as it was read.
  if (dwg->header.from_version && dwg->header.from_version < R_2000
      && dwg->header.version >= R_2000 && !(dwg->opts & DWG_OPTS_INJSON))
    upconvert_standard_names (dwg);
  if (dwg->header.from_version >= R_2004 && dwg->header.version <= R_2000
      && dwg->header.version >= R_13b1 && !(dwg->opts & DWG_OPTS_IN))
    link_owned_entities (dwg);
  // and the reverse: R2004+ has the lists, R13-R2000 only the chains
  if (dwg->header.from_version >= R_13b1 && dwg->header.from_version <= R_2000
      && dwg->header.version >= R_2004 && !(dwg->opts & DWG_OPTS_INDXF))
    {
      error |= list_owned_entities (dwg);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }
  if (dwg->header.from_version >= R_2004 && dwg->header.version <= R_2000
      && !(dwg->opts & DWG_OPTS_IN))
    fix_mtext_hatch (dwg);
  if (dwg_supports_eed (dwg) && dwg->header.version < R_2010)
    {
      // Scan for objects with EED for class_version fields. The
      // MLEADERSTYLE is always written with the class_version 2 fields,
      // which need the ACAD_MLEADERVER EED also from a DXF or a pre-r2010
      // source.
      const int from_r2010 = dwg->header.from_version >= R_2010;
      LOG_TRACE ("Scan for downconverting objects to EED\n");
      for (i = 0; i < dwg->num_objects; i++)
        {
          Dwg_Object *obj = &dwg->object[i];
          if (obj->fixedtype == DWG_TYPE_MLEADERSTYLE)
            downconvert_MLEADERSTYLE (obj);
          else if (from_r2010 && obj->fixedtype == DWG_TYPE_DIMSTYLE)
            downconvert_DIMSTYLE (dat, obj); // so far Annotative only
        }
    }
  // the r2007+ DIMSTYLE fields and their r2000-r2004 EED (GH #223)
  dwg_convert_DIMSTYLE_vars (dwg, dwg->header.from_version,
                             dwg->header.version);
  // r2000 has no MATERIAL fields, only EED. Add the APPIDs and EEDs before
  // the tables are written.
  if (dwg_supports_eed (dwg) && dwg->header.version <= R_2000
      && dwg->header.from_version >= R_2007)
    {
      LOG_TRACE ("Scan for downconverting MATERIALs to EED\n");
      for (i = 0; i < dwg->num_objects; i++)
        {
          // may add APPIDs and move the objects
          if (dwg->object[i].fixedtype == DWG_TYPE_MATERIAL)
            dwg_downgrade_MATERIAL (&dwg->object[i]);
          else if (dwg->object[i].supertype == DWG_SUPERTYPE_ENTITY)
            dwg_downgrade_entity_material (dwg, i);
        }
    }

  // pre-R13 has no LWPOLYLINE and no MTEXT. Its entities are written by
  // their owner: a R13-R2000 source only has the entity chain, not the
  // entities list.
  if (dwg->header.from_version >= R_13b1 && dwg->header.version < R_13b1)
    {
      if (!(dwg->opts & DWG_OPTS_INDXF))
        error |= fill_owned_entities (dwg);
      if (error < DWG_ERR_CRITICAL)
        error |= downconvert_LWPOLYLINE (dwg);
      if (error < DWG_ERR_CRITICAL && !(dwg->opts & DWG_OPTS_INDXF))
        error |= downconvert_MTEXT (dwg);
      // also with a DXF and the add API, which is marked as from a DXF
      if (error < DWG_ERR_CRITICAL)
        error |= preR13_set_table_indices (dwg);
      if (error >= DWG_ERR_CRITICAL)
        return error;
    }
  bit_chain_alloc (dat);
  hdl_dat = dat; // split later in objects/entities
  if (!dat->version)
    {
      dat->version = dwg->header.version;
      dat->from_version = dwg->header.from_version;
      dat->opts = dwg->opts;
    }
  dat->codepage = dwg->header.codepage;

  if (dwg->header.from_version > R_2000 && dwg->header.version <= R_2000)
    {
      remove_EXEMPT_FROM_CAD_STANDARDS_APPID (dat, dwg);
    }

#define WE_CAN                                                          \
  "This version of LibreDWG is not capable of encoding "                \
  "versions r2007 DWG files.\n"

  /*------------------------------------------------------------
   * Header
   */
  strcpy ((char *)dat->chain,
          dwg_version_codes (dwg->header.version)); // Chain version
  dat->byte += 11;

  {
    BITCODE_BL vcount;
    // set dwg_version from release
    const struct dwg_versions *_verp
        = dwg_version_struct (dwg->header.version);
    Dwg_Header *_obj = &dwg->header;
    Dwg_Object *obj = NULL;
    if ((dwg->header.version < R_13b1 && !_obj->numheader_vars) // ie from DXF
        || (dwg->header.version >= R_13b1 && !_obj->dwg_version))
      {
        _obj->zero_one_or_three = 1;
        if (dwg->header.version > R_13b1)
          // the version the DWG is targetting
          _obj->maint_version = _obj->dwg_version;
        if (dwg->header.version >= R_2004)
          _obj->zero_one_or_three = 3;
        if (_verp && dwg->header.version >= R_13b1)
          // the version the DWG was written with.
          // pre-R13b1 must stay 0 (set by dxf_fixup_header or decode)
          _obj->dwg_version = _verp->dwg_version;
      }
    // AutoCAD writes 0xff as maint_version (@0x12) and app_maint_version
    // (@0x17) when it saves to an older release (r2004-r2013). 0xff > 3 also
    // selects the r2010+ high size words in encode_header_vars and
    // encode_classes.
    if (dwg->header.version >= R_2004 && dwg->header.version < R_2018
        && dwg->header.from_version != dwg->header.version)
      _obj->maint_version = 0xff;
    if (_verp && !_obj->maint_rel_version)
      _obj->maint_rel_version = _verp->maint_rel_version;
    // e.g. from DXF. The r2010+ layout (bitsize_hi) is only written for
    // maint_version > 3, which ODA and AutoCAD need. See GH #1546.
    if (dwg->header.version >= R_2010 && _obj->maint_version <= 3)
      {
        _obj->maint_version = 4;
        _obj->app_maint_version = 4;
      }
    if (!_obj->app_dwg_version)
      _obj->app_dwg_version = _obj->dwg_version;
    if (!_obj->app_maint_version)
      _obj->app_maint_version = _obj->maint_version;
    if (!_obj->codepage)
      _obj->codepage = dat->codepage;
    if (!_obj->blocks_size)
      _obj->blocks_size = 0x40000000;
    if (!_obj->extras_size)
      _obj->extras_size = 0x80000000;
    VERSIONS (R_2_20b, R_13b1)
    {
      _obj->numentity_sections = 3;
    }
    SINCE (R_2004)
    {
      if (!_obj->r2004_header_address)
        _obj->r2004_header_address = 128;
    }
    if (!_obj->num_sections || !_obj->sections
        || (!dwg->header.section && dwg->header.version >= R_13b1))
      {
        // invalid imported sections: take the defaults
        if (dwg_sections_init (dwg) >= DWG_ERR_CRITICAL)
          {
            _obj->num_sections = 0;
            _obj->sections = 0;
            if (dwg_sections_init (dwg) >= DWG_ERR_CRITICAL)
              return DWG_ERR_INVALIDDWG;
          }
      }
    // A pre-R13 DWG has the number of the header variables and tables of
    // its version, also from another version: written in the header.
    if (dwg->header.version < R_13b1
        && dwg->header.version != dwg->header.from_version)
      {
        // 0 in the pre-R13 DWGs
        _obj->maint_rel_version = 0;
        _obj->dwg_version = 0;
      }
    if (dwg->header.version >= R_2_20b && dwg->header.version < R_13b1
        && (!dwg->header.section
            || dwg->header.version != dwg->header.from_version))
      {
        error |= dwg_sections_init (dwg);
        if (error >= DWG_ERR_CRITICAL)
          return error;
      }

      // clang-format off
    #include "header.spec"
    // clang-format on
  }
  section_address = dat->byte;

  PRE (R_13b1)
  {
    BITCODE_RL numentities, addr;
    size_t hdr_offset;
    Dwg_Object *first_block;

    if (dwg->header.version == R_INVALID
        || dwg->header.from_version == R_INVALID)
      {
        LOG_ERROR (WE_CAN "Invalid or missing FILEHEADER.version");
        return DWG_ERR_INVALIDDWG;
      }

    // on DXF/JSON import add the missing VX_CONTROL object, needed for the
    // VX section header size/number written into the auxheader and TABLES
    // (DXF never contains VX tables nor table records)
    SINCE (R_11)
    {
      if (!dwg->header_vars.VX_CONTROL_OBJECT)
        {
          Dwg_Object *obj = dwg_find_first_type (dwg, DWG_TYPE_VX_CONTROL);
          if (!obj)
            {
              // 0xB only if free
              const int hdl_b_free = !dwg_resolve_handle_silent (dwg, 0xB);
              dwg_add_VX (dwg, NULL);
              obj = dwg_find_first_type (dwg, DWG_TYPE_VX_CONTROL);
              if (obj)
                {
                  if (hdl_b_free)
                    obj->handle.value = 0xB;
                  LOG_TRACE ("adding VX_CONTROL object " FORMAT_RLL "\n",
                             obj->handle.value);
                  /* a decoded, not shared ref belongs to the header */
                  if (dwg->header_vars.VX_TABLE_RECORD
                      && !dwg->header_vars.VX_TABLE_RECORD->handleref
                              .is_global)
                    free (dwg->header_vars.VX_TABLE_RECORD);
                  dwg->header_vars.VX_TABLE_RECORD
                      = dwg_add_handleref (dwg, 5, 0, NULL);
                }
            }
          if (obj)
            dwg->header_vars.VX_CONTROL_OBJECT
                = dwg_add_handleref (dwg, 3, obj->handle.value, obj);
        }
    }

    SINCE (R_2_20b)
    {
      // get the tables from the CONTROL objects
      encode_preR13_section_hdr ("BLOCK", SECTION_BLOCK, dat, dwg);
      encode_preR13_section_hdr ("LAYER", SECTION_LAYER, dat, dwg);
      encode_preR13_section_hdr ("STYLE", SECTION_STYLE, dat, dwg);
      encode_preR13_section_hdr ("LTYPE", SECTION_LTYPE, dat, dwg);
      encode_preR13_section_hdr ("VIEW", SECTION_VIEW, dat, dwg);
      /* The rest is embedded into header_variables_r11.spec below */
    }

    hdr_offset = dat->byte;
    {
      // the ByLayer or ByBlock index of the version, only for the write
      Dwg_Object_Ref *celtype = dwg->header_vars.CELTYPE;
      const BITCODE_RSd celtype_idx = celtype ? celtype->r11_idx : 0;
      if (celtype)
        celtype->r11_idx = preR13_ltype_index (dwg, celtype);
      encode_preR13_header_variables (dat, dwg);
      if (celtype)
        celtype->r11_idx = celtype_idx;
    }
    // the sentinel starts 16 before entities_start
    SINCE (R_11)
    {
      if (!dwg->header.num_sections)
        dwg->header.num_sections = SECTION_VX;
      bit_write_RS (dat, 0); // crc placeholder
      LOG_TRACE ("crc 0 [RSx]\n");
      write_sentinel (dat, DWG_SENTINEL_R11_ENTITIES_BEGIN);
    }
    else if (!dwg->header.num_sections) dwg->header.num_sections
        = dwg->header.numheader_vars <= 129   ? SECTION_VIEW
          : dwg->header.numheader_vars <= 158 ? SECTION_VPORT
          : dwg->header.numheader_vars <= 160 ? SECTION_APPID
                                              : SECTION_VX;
    dwg->header.entities_start = dat->byte & 0xFFFFFFFF;
    // LOG_TRACE ("\nentities 0x%x:\n", dwg->header.entities_start);
    dwg->cur_index = 0;

    // Pre-R13 DXF import may leave block vertices with entmode=2
    // (model space) even though they belong to non-model-space blocks.
    // Fix up entmode based on the ownership chain so the section
    // assignment logic can place them correctly.
    if (dat->version >= R_2_20b && dat->version < R_13b1)
      {
        for (BITCODE_BL k = 0; k < dwg->num_objects; k++)
          {
            Dwg_Object *ent = &dwg->object[k];
            Dwg_Object_Ref *owner;
            Dwg_Object *owner_obj;
            if (ent->supertype != DWG_SUPERTYPE_ENTITY || !ent->tio.entity)
              continue;
            if (ent->tio.entity->entmode != 2)
              continue;
            // Follow the owner chain to find the BLOCK_HEADER
            owner = ent->tio.entity->ownerhandle;
            if (!owner)
              continue;
            owner_obj = dwg_ref_object (dwg, owner);
            if (!owner_obj || !owner_obj->tio.entity)
              continue;
            // If the direct owner is a POLYLINE/VERTEX, follow its owner
            if (owner_obj->fixedtype == DWG_TYPE_POLYLINE_2D
                || owner_obj->fixedtype == DWG_TYPE_POLYLINE_3D
                || owner_obj->fixedtype == DWG_TYPE_POLYLINE_MESH
                || owner_obj->fixedtype == DWG_TYPE_POLYLINE_PFACE
                || owner_obj->fixedtype == DWG_TYPE_VERTEX_2D
                || owner_obj->fixedtype == DWG_TYPE_VERTEX_3D
                || owner_obj->fixedtype == DWG_TYPE_VERTEX_MESH
                || owner_obj->fixedtype == DWG_TYPE_VERTEX_PFACE)
              {
                if (owner_obj->tio.entity->ownerhandle)
                  owner_obj = dwg_ref_object (
                      dwg, owner_obj->tio.entity->ownerhandle);
              }
            if (!owner_obj)
              continue;
            // Check if the ultimate owner is a non-model-space block
            if (owner_obj->fixedtype == DWG_TYPE_BLOCK_HEADER
                && owner_obj->tio.object
                && owner_obj->tio.object->tio.BLOCK_HEADER)
              {
                const BITCODE_T bname
                    = owner_obj->tio.object->tio.BLOCK_HEADER->name;
                char *u8 = bit_T_to_utf8 (bname);
                // r13+ sources spell them *Model_Space / *Paper_Space,
                // so the comparison must be case-insensitive.
                if (u8 && strcasecmp (u8, "*MODEL_SPACE") != 0
                    && strcasecmp (u8, "*PAPER_SPACE") != 0)
                  {
                    ent->tio.entity->entmode = 3;
                  }
                bit_free_T_utf8 (u8, bname);
              }
          }
      }

    // r1.x has no blocks section, its blocks are written before the
    // entities, and those of the extras section after them
    numentities = 0;
    if (dat->version < R_2_20b && dwg->header.from_version >= R_2_20b)
      numentities
          = encode_preR13_entities (BLOCKS_SECTION_INDEX, dat, dwg, &error);
    // collect all entities (non-blocks)
    numentities
        += encode_preR13_entities (ENTITIES_SECTION_INDEX, dat, dwg, &error);
    if (dat->version < R_2_20b && dwg->header.from_version >= R_2_20b)
      numentities
          += encode_preR13_entities (EXTRAS_SECTION_INDEX, dat, dwg, &error);
    dwg->cur_index += numentities;
    dwg->header.entities_end = dat->byte & 0xFFFFFFFF;
    LOG_TRACE ("\nentities %u 0x%x - 0x%x\n", numentities,
               dwg->header.entities_start, dwg->header.entities_end);
    write_sentinel (dat, DWG_SENTINEL_R11_ENTITIES_END);

    // patch all the section tbl->address
    addr = dwg->header.entities_end + (dat->version >= R_11 ? 0x20 : 0);
    encode_check_num_sections ((Dwg_Section_Type_r11)dwg->header.num_sections,
                               dwg);
    /* r2000 has e.g.
     * section 0: header vars
     *         1: class section
     *         2: object map
     *         3: optional: ObjFreeSpace
     *            optional: SecondHeader
     *         4: and Template
     *         5: optional: AuxHeader (no sentinels, since R13c3)
     */
    // The section tables are filled from the CONTROL objects while writing
    // them (ENCODE_CTRL_TO_TABLE), whatever the source version, so the
    // address patch loop below works for all sources.
    if (dwg->header.section)
      {
        Dwg_Section_Type_r11 max_id
            = dwg->header.num_sections <= SECTION_VX
                  ? (Dwg_Section_Type_r11)dwg->header.num_sections
                  : SECTION_VX;
        for (Dwg_Section_Type_r11 id = SECTION_BLOCK; id <= max_id; id++)
          {
            Dwg_Section *tbl = &dwg->header.section[id];
            BITCODE_RL pos = dat->byte & 0xFFFFFFFF;
            if (!tbl || !tbl->address)
              continue;
            dat->byte = tbl->address;
            LOG_TRACE ("%s.address => " FORMAT_RLx " [RLx] @%u.0\n", tbl->name,
                       addr, (unsigned)tbl->address);
            bit_write_RL (dat, addr);
            tbl->address = addr;
            addr += tbl->size * tbl->number;
            if (dat->version >= R_11)
              addr += 0x20;
            dat->byte = pos;
          }
      }

    PRE (R_2_20b)
    {
      // patch these numbers into the header
      BITCODE_RL dwg_size = dat->byte & 0xFFFFFFFF;
      dat->byte = 0x0c + 24;
      if (dwg_size != dwg->header_vars.dwg_size)
        LOG_TRACE ("-dwg_size: %u [RL] @%" PRIuSIZE ".0\n", (unsigned)dwg_size,
                   dat->byte);
      bit_write_RL (dat, dwg_size);
      if (numentities != dwg->header_vars.numentities)
        LOG_TRACE ("-numentities: %u [RS] @%" PRIuSIZE ".0\n",
                   (unsigned)numentities, dat->byte);
      bit_write_RS (dat, numentities & 0xFFFF);
      dat->byte = dwg_size;
      LOG_TRACE ("Wrote %u bytes\n", (unsigned)dwg_size);
      return error;
    }
    SINCE (R_2_20b)
    {
      BITCODE_RL num_block_entities, num_extra_entities;

      error |= encode_preR13_section (SECTION_BLOCK, dat, dwg);
      error |= encode_preR13_section (SECTION_LAYER, dat, dwg);
      error |= encode_preR13_section (SECTION_STYLE, dat, dwg);
      error |= encode_preR13_section (SECTION_LTYPE, dat, dwg);
      error |= encode_preR13_section (SECTION_VIEW, dat, dwg);

      if (dwg->header.num_sections >= SECTION_VPORT)
        {
          error |= encode_preR13_section (SECTION_UCS, dat, dwg);
          error |= encode_preR13_section (SECTION_VPORT, dat, dwg);
        }
      if (dwg->header.num_sections >= SECTION_APPID)
        error |= encode_preR13_section (SECTION_APPID, dat, dwg);
      if (dwg->header.num_sections >= SECTION_VX)
        {
          error |= encode_preR13_section (SECTION_DIMSTYLE, dat, dwg);
          error |= encode_preR13_section (SECTION_VX, dat, dwg);
        }
      // encode block entities
      write_sentinel (dat, DWG_SENTINEL_R11_BLOCK_ENTITIES_BEGIN);
      dwg->header.blocks_start = dat->byte & 0xFFFFFFFF;
      if (dat->version >= R_2_20b
          && (first_block = dwg_find_first_type (dwg, DWG_TYPE_BLOCK)))
        {
          num_block_entities = encode_preR13_entities (BLOCKS_SECTION_INDEX,
                                                       dat, dwg, &error);
          dwg->header.blocks_size
              = (dat->byte - dwg->header.blocks_start) & 0xFFFFFFFF;
        }
      else
        {
          num_block_entities = 0;
          dwg->header.blocks_size = 0;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_BLOCK_ENTITIES_END);
      if (dwg->header.version > R_2_22)
        dwg->header.blocks_size += 0x40000000;
      LOG_TRACE ("\nblock_entities %u 0x%x - 0x%x (0x%x)\n",
                 num_block_entities, dwg->header.blocks_start,
                 dwg->header.blocks_start
                     + (dwg->header.blocks_size & 0xffffff),
                 dwg->header.blocks_size);

      // encode extra entities.
      write_sentinel (dat, DWG_SENTINEL_R11_EXTRA_ENTITIES_BEGIN);
      dwg->header.extras_start = dat->byte & 0xFFFFFFFF;
      if (dwg->num_objects)
        {
          num_extra_entities = encode_preR13_entities (EXTRAS_SECTION_INDEX,
                                                       dat, dwg, &error);
          dwg->header.extras_size
              = 0x80000000
                + ((dat->byte - dwg->header.extras_start) & 0x8FFFFFFF);
        }
      else
        num_extra_entities = 0;
      write_sentinel (dat, DWG_SENTINEL_R11_EXTRA_ENTITIES_END);
      LOG_TRACE ("\nextra_entities %u 0x%x - 0x%x (0x%x)\n",
                 num_extra_entities, dwg->header.extras_start,
                 dwg->header.extras_start
                     + (dwg->header.extras_size & 0xffffff),
                 dwg->header.extras_size);
      PRE (R_10)
      {
        if (dwg->header_vars.numentities != numentities + num_block_entities)
          {
            dwg->header_vars.numentities = numentities + num_block_entities;
            LOG_WARN ("Fixed numentities: %u\n", dwg->header_vars.numentities);
          }
      }
      SINCE (R_11)
      {
        error |= encode_r11_auxheader (dat, dwg);
      }
      addr = dat->byte & 0xFFFFFFFF;
      LOG_TRACE ("@0x%x -> ", addr);
      if (error >= DWG_ERR_CRITICAL)
        return error;
      // patch these numbers into the header
      dat->byte = 0x14; // header section_address
      dat->bit = 0;
      bit_write_RL (dat, dwg->header.entities_start);
      LOG_TRACE ("0x14:\nentities_start: 0x%x [RLx]\n",
                 dwg->header.entities_start);
      bit_write_RL (dat, dwg->header.entities_end);
      LOG_TRACE ("entities_end: 0x%x [RLx]\n", dwg->header.entities_end);
      bit_write_RL (dat, dwg->header.blocks_start);
      LOG_TRACE ("blocks_start: 0x%x [RLx]\n", dwg->header.blocks_start);
      bit_write_RL (dat, dwg->header.blocks_size);
      LOG_TRACE ("blocks_size: 0x%x [RLx]\n", dwg->header.blocks_size);
      bit_write_RL (dat, dwg->header.extras_start);
      LOG_TRACE ("extras_start: 0x%x [RLx]\n", dwg->header.extras_start);
      bit_write_RL (dat, dwg->header.extras_size);
      LOG_TRACE ("extras_size: 0x%x [RLx]\n", dwg->header.extras_size);
      SINCE (R_11)
      {
        BITCODE_RS crc;
        dat->byte = dwg->header.entities_start - 18;
        // assert (dat->byte == hdr_end);
        crc = bit_calc_CRC (0xC0C1, &dat->chain[0], dat->byte);
        LOG_TRACE ("crc: %04X [RSx] from 0-0x%zx\n", crc, dat->byte); // -0x6bd
        bit_write_RS (dat, crc);
      }
    }
    VERSIONS (R_2_20b, R_9c1)
    {
      LOG_TRACE ("@0x%zx ->", dat->byte);
      dat->byte = hdr_offset + (3 * 8);
      LOG_TRACE ("0x%zx", dat->byte);
      bit_write_RS (dat, dwg->header_vars.numentities);
      LOG_TRACE ("numentities: %u [RS]\n", dwg->header_vars.numentities);
    }
    dat->byte = addr;
    LOG_TRACE ("Wrote %" PRIuSIZE " bytes\n", dat->byte);
    dat->size = addr;
    return error;
  }

  VERSIONS (R_13b1, R_2004)
  {
    /* compute the r2000 section order:
     * section 0: Header vars
     *         1: Classes
                  Template (r13 only, optional)
                  padding (r13c3+)
                  THUMBNAIL
     *         2: Handles
     *         3: ObjFreeSpace (r13c3+, optional)
                  + 2NDHEADER (r13-r2000)
     *         4: Template (r14-r2000, optional)
     *         5: AuxHeader (r2000, no sentinels)
     *         6: THUMBNAIL (r13c3+, not a section)
     */

    /* Usually 3-5, max 6 */
    if (!dwg->header.num_sections
        || (dat->from_version >= R_2004 && dwg->header.num_sections > 6))
      {
        if (dwg->header.version <= R_2000)
          {
            if (dwg->secondheader.num_sections)
              dwg->header.num_sections = dwg->secondheader.num_sections;
            else
              dwg->header.num_sections
                  = dwg->auxheader.dwg_version && dwg->header.version == R_2000
                        ? 6
                        : 5;
          }
        else
          {
            dwg->header.num_sections = 6;
            // not the R2004+ pages of the input
            if (dwg->header.version >= R_2004)
              dwg->header.sections = 6;
          }
        // minimal DXF:
        // if (dwg->opts & (DWG_OPTS_INDXF | DWG_OPTS_MINIMAL)
        //    && (!dwg->header_vars.HANDSEED ||
        //    !dwg->header_vars.TDCREATE.days))
        //  {
        //    dwg->header.num_sections = 5;
        //    // hack to trigger IF_ENCODE_FROM_EARLIER defaults. undone after
        //    // HEADER
        //    dat->from_version = R_11;
        //    if (dat->version <= dat->from_version)
        //      dat->from_version = (Dwg_Version_Type)((int)dat->version - 1);
        //  }
      }
    error |= dwg_sections_init (dwg);
    if (error >= DWG_ERR_CRITICAL)
      return error;
    dat->byte += (dwg->header.sections * 9); /* RC + 2*RL */
    header_crc_address = dat->byte;
    bit_write_CRC (dat, 0, 0xC0C1);
    write_sentinel (dat, DWG_SENTINEL_HEADER_END);

    VERSIONS (R_13b1, R_2000)
    {
      section_order[0] = SECTION_HEADER_R13;
      section_order[1] = SECTION_CLASSES_R13;
      section_order[2] = SECTION_HANDLES_R13;
      if (dwg->header.sections > 3)
        {
          section_order[3] = SECTION_OBJFREESPACE_R13;
          section_order[4] = SECTION_TEMPLATE_R13;
          if (dwg->header.sections > 5)
            {
              section_order[5] = SECTION_AUXHEADER_R2000;
              section_order[6] = SECTION_THUMBNAIL_R13;
            }
          else
            {
              section_order[5] = SECTION_THUMBNAIL_R13;
            }
        }
      else
        section_order[3] = SECTION_THUMBNAIL_R13;

      if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
        section_order_trace (dwg, dwg->header.num_sections,
                             (Dwg_Section_Type_r13 *)&section_order);
    }

    if (dwg->header.thumbnail_address)
      {
        if (dwg->header.section[SECTION_HEADER_R13].address
            && dwg->header.thumbnail_address
                   < dwg->header.section[SECTION_HEADER_R13].address)
          {
            section_move_top ((Dwg_Section_Type_r13 *)&section_order,
                              &dwg->header.num_sections,
                              SECTION_THUMBNAIL_R13);
            // thumbnail_position = before_header; // r13 if empty
          }
        else if (dwg->secondheader.sections[SECTION_HEADER_R13].address)
          {
            if (dwg->header.thumbnail_address
                < dwg->secondheader.sections[SECTION_HEADER_R13].address)
              {
                section_move_top ((Dwg_Section_Type_r13 *)&section_order,
                                  &dwg->header.num_sections,
                                  SECTION_THUMBNAIL_R13);
                // thumbnail_position = before_header; // r13 if empty
              }
            else if (dwg->secondheader.sections[SECTION_HANDLES_R13].address
                     && dwg->header.thumbnail_address
                            < dwg->secondheader.sections[SECTION_HANDLES_R13]
                                  .address)
              {
                section_move_before ((Dwg_Section_Type_r13 *)&section_order,
                                     &dwg->header.num_sections,
                                     SECTION_THUMBNAIL_R13,
                                     SECTION_HANDLES_R13);
              }
          }
      }
    else
      {
        PRE (R_13c3)
        {
          section_move_before ((Dwg_Section_Type_r13 *)&section_order,
                               &dwg->header.num_sections,
                               SECTION_THUMBNAIL_R13, SECTION_HANDLES_R13);
        }
        SINCE (R_2004)
        {
          section_move_top ((Dwg_Section_Type_r13 *)&section_order,
                            &dwg->header.num_sections, SECTION_THUMBNAIL_R13);
        }
      }
    VERSIONS (R_13b1, R_2000)
    {
      // auxheader before thumbnail?
      if (dwg->header.sections > 5
          && dwg->secondheader.sections[SECTION_AUXHEADER_R2000].address
          && dwg->header.thumbnail_address
                 > dwg->secondheader.sections[SECTION_AUXHEADER_R2000].address)
        {
          section_move_top ((Dwg_Section_Type_r13 *)&section_order,
                            &dwg->header.num_sections,
                            SECTION_AUXHEADER_R2000);
        }
    }
    VERSION (R_13)
    {
      section_move_before ((Dwg_Section_Type_r13 *)&section_order,
                           &dwg->header.num_sections, SECTION_TEMPLATE_R13,
                           SECTION_HANDLES_R13);
    }
    if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
      section_order_trace (dwg, dwg->header.num_sections,
                           (Dwg_Section_Type_r13 *)&section_order);
    LOG_TRACE ("num_sections => " FORMAT_RL "\n", dwg->header.num_sections);

    // on downconvert or DXF import add the missing VX_CONTROL object
    // (DXF never contains VX tables nor table records)
    if (dwg->header.version < R_2004 && !dwg->header_vars.VX_CONTROL_OBJECT)
      {
        Dwg_Object *obj = dwg_find_first_type (dwg, DWG_TYPE_VX_CONTROL);
        if (!obj)
          {
            // 0xB only if free
            const int hdl_b_free = !dwg_resolve_handle_silent (dwg, 0xB);
            dwg_add_VX (dwg, NULL);
            obj = dwg_find_first_type (dwg, DWG_TYPE_VX_CONTROL);
            if (obj)
              {
                if (hdl_b_free)
                  obj->handle.value = 0xB;
                LOG_TRACE ("adding VX_CONTROL object " FORMAT_RLL "\n",
                           obj->handle.value);
                /* a decoded, not shared ref belongs to the header */
                if (dwg->header_vars.VX_TABLE_RECORD
                    && !dwg->header_vars.VX_TABLE_RECORD->handleref.is_global)
                  free (dwg->header_vars.VX_TABLE_RECORD);
                dwg->header_vars.VX_TABLE_RECORD
                    = dwg_add_handleref (dwg, 5, 0, NULL);
              }
          }
        if (obj)
          dwg->header_vars.VX_CONTROL_OBJECT
              = dwg_add_handleref (dwg, 3, obj->handle.value, obj);
      }
    VERSIONS (R_13b1, R_2000)
    {
      for (unsigned id = 0;
           id < dwg->header.num_sections && id < SECTION_R13_SIZE; id++)
        {
          if (section_order[id] >= SECTION_R13_SIZE)
            {
              LOG_WARN ("Unhandled section %u [%u]", section_order[id], id);
            }
          else
            switch (section_order[id])
              {
              case SECTION_HEADER_R13:
                error |= encode_header_vars (dwg, dat, orig_from_version);
                break;
              case SECTION_CLASSES_R13:
                error |= encode_classes (dwg, dat);
                break;
              case SECTION_HANDLES_R13:
                error |= encode_objects_handles (dwg, dat, sec_dat);
                break;
              case SECTION_OBJFREESPACE_R13:
                error |= encode_objfreespace_2ndheader (dwg, dat);
                break;
              case SECTION_TEMPLATE_R13:
                error |= encode_template (dwg, dat);
                break;
              case SECTION_AUXHEADER_R2000:
                error |= encode_auxheader (dwg, dat);
                break;
              case SECTION_THUMBNAIL_R13:
                error |= encode_r13_thumbnail (dwg, dat, header_crc_address);
                break;
              default:
                LOG_WARN ("Unhandled section %u [%u]", section_order[id], id);
                break;
              }
        }
    }
    if (dwg->header.sections == 3 && dwg->secondheader.codepage)
      {
        error |= encode_objfreespace_2ndheader (dwg, dat);
      }
  } // VERSIONS (R_13b1, R_2004)

  /* r2004 file header (compressed + encrypted) */
  SINCE (R_2004)
  {
    LOG_INFO ("\n");
    // Preserve sec_dat entries already populated by the VERSIONS block
    // (SECTION_OBJECTS and SECTION_HANDLES from encode_objects_handles).
    {
      Bit_Chain saved_objects = sec_dat[SECTION_OBJECTS];
      Bit_Chain saved_handles = sec_dat[SECTION_HANDLES];
      memset (&sec_dat, 0, (SECTION_SYSTEM_MAP + 1) * sizeof (Bit_Chain));
      sec_dat[SECTION_OBJECTS] = saved_objects;
      sec_dat[SECTION_HANDLES] = saved_handles;
    }
    if (dwg->header.section_infohdr.num_desc && !dwg->header.section_info)
      dwg->header.section_info = (Dwg_Section_Info *)calloc (
          dwg->header.section_infohdr.num_desc, sizeof (Dwg_Section_Info));
    LOG_TRACE ("\n#### r2004 File Header ####\n");
    if (dat->byte + 0x80 >= dat->size - 1)
      {
        dwg->header.num_sections = 28; // room for some object pages
        dwg->header.section = (Dwg_Section *)calloc (28, sizeof (Dwg_Section));
      }
    if (!dwg->header.section_info)
      {
        dwg->header.section_infohdr.num_desc = SECTION_SYSTEM_MAP + 1;
        dwg->header.section_info = (Dwg_Section_Info *)calloc (
            SECTION_SYSTEM_MAP + 1, sizeof (Dwg_Section_Info));
      }
  }
  else
      /* End of the file */
      dat->size = dat->byte;

  SINCE (R_2004)
  {
#ifdef __cplusplus
    int type;
#else
    Dwg_Section_Type type;
#endif
    Dwg_Object *obj = NULL;
    BITCODE_BL vcount, rcount3;
    size_t size;
    size_t total_size = 0;
    old_dat = dat;

    // write section data into sec_dat[type] chains
    for (type = SECTION_HEADER; type < SECTION_SYSTEM_MAP; type++)
      {
        if (type != SECTION_OBJECTS && type != SECTION_PREVIEW
            && type != SECTION_UNKNOWN)
          LOG_TRACE ("\n=== Section %s ===\n", dwg_section_name (dwg, type));
        switch (type)
          {
          case SECTION_HEADER:
            bit_chain_init_dat (&sec_dat[type], sizeof (Dwg_Header) + 64, dat);
            dat = &sec_dat[type];
            error |= encode_header_vars (dwg, dat, orig_from_version);
            break;
          case SECTION_AUXHEADER:
            {
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              error |= encode_auxheader (dwg, dat);
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_HANDLES:
          case SECTION_OBJECTS:
            // Already populated by encode_objects_handles in VERSIONS block
            if (sec_dat[type].chain && sec_dat[type].byte)
              break;
            if (type == SECTION_HANDLES)
              {
                // Don't bit_chain_init_dat here; encode_objects_handles
                // allocates sec_dat[SECTION_HANDLES] itself. Just set
                // version so it can be copied to SECTION_OBJECTS.
                bit_chain_set_version (&sec_dat[type], dat);
                str_dat = hdl_dat = dat = &sec_dat[type];
                error |= encode_objects_handles (dwg, dat, sec_dat);
              }
            break;
          case SECTION_CLASSES:
            bit_chain_init_dat (&sec_dat[type],
                                (sizeof (Dwg_Class) * dwg->num_classes) + 32,
                                dat);
            str_dat = hdl_dat = dat = &sec_dat[type];
            error |= encode_classes (dwg, dat);
            break;
          case SECTION_TEMPLATE:
            bit_chain_init_dat (&sec_dat[type], 16, dat);
            str_dat = hdl_dat = dat = &sec_dat[type];
            error |= encode_template (dwg, dat);
            LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            break;
          case SECTION_PREVIEW:
            {
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              error |= encode_r13_thumbnail (dwg, dat, header_crc_address);
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_UNKNOWN: // deferred
          case SECTION_INFO:
          case SECTION_SYSTEM_MAP:
            break;
          case SECTION_OBJFREESPACE:
            {
              bit_chain_alloc (&sec_dat[type]);
              hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              error |= encode_objfreespace_private (dat, dwg);
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_REVHISTORY:
            {
              Dwg_RevHistory *_obj = &dwg->revhistory;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
#include "revhistory.spec"
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_SUMMARYINFO:
            {
              Dwg_SummaryInfo *_obj = &dwg->summaryinfo;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
#include "summaryinfo.spec"
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_APPINFO:
            {
              Dwg_AppInfo *_obj = &dwg->appinfo;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              if (_obj->size && _obj->unknown_bits)
                bit_write_TF (dat, _obj->unknown_bits, _obj->size);
              else
                {
#include "appinfo.spec"
                }
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_APPINFOHISTORY:
            {
              Dwg_AppInfoHistory *_obj = &dwg->appinfohistory;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              if (_obj->size && _obj->unknown_bits)
                bit_write_TF (dat, _obj->unknown_bits, _obj->size);
              else
                {
                  bit_chain_free (&sec_dat[type]);
                  break;
                }
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_FILEDEPLIST:
            {
              Dwg_FileDepList *_obj = &dwg->filedeplist;
              if (filedeplist_is_empty (_obj) && !(dwg->opts & DWG_OPTS_INDXF))
                break;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
#include "filedeplist.spec"
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_SECURITY:
            {
              Dwg_Security *_obj = &dwg->security;
              if (security_is_empty (_obj))
                break;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
#include "security.spec"
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          case SECTION_SIGNATURE:
            {
#if 0
              Dwg_Signature *_obj = &dwg->signature;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              {
#  include "signature.spec"
              }
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
#endif
            }
            break;
          case SECTION_ACDS:
            // since r2013 the SAB data of the ACIS entities
            if (old_dat->version >= R_2013b)
              {
                bit_chain_alloc (&sec_dat[type]);
                str_dat = hdl_dat = dat = &sec_dat[type];
                bit_chain_set_version (dat, old_dat);
                dat->byte = 0;
                error |= encode_acds (dwg, dat);
                LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
              }
            break;
          case SECTION_VBAPROJECT:
            {
              // the VBA project data: the section, or else the data of the
              // VBA_PROJECT object, e.g. from DXF
              Dwg_VBAProject *_obj = &dwg->vbaproject;
              const unsigned char *vdata = NULL;
              size_t vsize = 0;
              if (_obj->size && _obj->unknown_bits)
                {
                  vdata = (const unsigned char *)_obj->unknown_bits;
                  vsize = _obj->size;
                }
              else
                for (BITCODE_BL vi = 0; vi < dwg->num_objects; vi++)
                  {
                    const Dwg_Object *vobj = &dwg->object[vi];
                    if (vobj->fixedtype == DWG_TYPE_VBA_PROJECT
                        && vobj->tio.object
                        && vobj->tio.object->tio.VBA_PROJECT)
                      {
                        const Dwg_Object_VBA_PROJECT *vba
                            = vobj->tio.object->tio.VBA_PROJECT;
                        if (vba->data && vba->data_size)
                          {
                            vdata = vba->data;
                            vsize = vba->data_size;
                          }
                        break;
                      }
                  }
              if (!vsize)
                break;
              bit_chain_alloc (&sec_dat[type]);
              str_dat = hdl_dat = dat = &sec_dat[type];
              bit_chain_set_version (dat, old_dat);
              bit_write_TF (dat, (BITCODE_TF)vdata, vsize);
              LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);
            }
            break;
          default:
            break;
          }
      }
    // and write system and data section maps.
    dat = old_dat;
    if (dwg->header.version == R_2007)
      {
        // the container of r2007 differs from r2004+: no r2004 file header
        error |= encode_r2007 (dwg, dat, sec_dat);
        for (type = SECTION_UNKNOWN; type < SECTION_SYSTEM_MAP; type++)
          if (sec_dat[type].chain)
            bit_chain_free (&sec_dat[type]);
        goto r2007_written;
      }

    /*-------------------------------------------------------------------------
     * Section map and info
     */
    // no gaps, so header->numsections == r2004_header->numsections
    // get together all the section sizes, and set the addresses
    {
      int ssize;
      int si, info_id;

      const Dwg_Section_Type section_map_order[] = {
        // R2004_Header
        SECTION_UNKNOWN, // the empty section 128-256
        SECTION_SECURITY,       SECTION_FILEDEPLIST, SECTION_ACDS,
        SECTION_VBAPROJECT,
        SECTION_APPINFOHISTORY, //? at least before AppInfo
        SECTION_APPINFO,        SECTION_PREVIEW,
        SECTION_SUMMARYINFO, // sometimes this is before Preview
        SECTION_REVHISTORY,     SECTION_OBJECTS,     SECTION_OBJFREESPACE,
        SECTION_TEMPLATE,       SECTION_HANDLES,     SECTION_CLASSES,
        SECTION_AUXHEADER,      SECTION_HEADER,      SECTION_SIGNATURE,

        SECTION_INFO,           SECTION_SYSTEM_MAP
      };

      // not the order in the system map, but the order in the dat stream.
      // clang-format off
      const Dwg_Section_Type stream_order[] = {
        // R2004_Header
        SECTION_UNKNOWN, // the empty section 128-256
        SECTION_SUMMARYINFO, SECTION_PREVIEW,        SECTION_VBAPROJECT,
        SECTION_APPINFO,     SECTION_APPINFOHISTORY, SECTION_FILEDEPLIST,
        SECTION_ACDS,        SECTION_REVHISTORY,     SECTION_SECURITY,
        SECTION_OBJECTS,     SECTION_OBJFREESPACE,   SECTION_TEMPLATE,
        SECTION_HANDLES,     SECTION_CLASSES,        SECTION_AUXHEADER,
        SECTION_HEADER,      SECTION_SIGNATURE,

        SECTION_INFO,        SECTION_SYSTEM_MAP
      };
      // clang-format on

      dwg->fhdr.r2004_header.numsections = 0;
      dwg->fhdr.r2004_header.numgaps = 0;
      // The pages are written without gaps, so no gap tree either. AutoCAD
      // rejects the file with a source DWG's values (e.g. -1/-2/-1 and 53
      // gaps).
      dwg->fhdr.r2004_header.root_tree_node_gap = 0;
      dwg->fhdr.r2004_header.lowermost_left_tree_node_gap = 0;
      dwg->fhdr.r2004_header.lowermost_right_tree_node_gap = 0;
      dwg->fhdr.r2004_header.gap_array_size = 0;

      // sec_dat[SECTION_UNKNOWN].byte = 0;
      sec_dat[SECTION_INFO].byte = 10
                                   + (dwg->header.section_infohdr.num_desc
                                      * sizeof (Dwg_Section_Info));
      // only a guess, reserve at least one page
      sec_dat[SECTION_SYSTEM_MAP].byte = (4 * 20 * sizeof (Dwg_Section));

      section_address = 0x100;
      // first all the data pages, than a number gap of 1, and last the two
      // system page maps, info and system_map the data_pages (system_map
      // sections) can include multiple pages of the same type.
      LOG_TRACE ("\n=== Section map and info page sizes ===\n");
      for (si = 0, info_id = 0, i = 0; i < ARRAY_SIZE (stream_order); i++)
        {
          type = stream_order[i];
          if (sec_dat[type].byte)
            {
              unsigned int max_decomp_size
                  = section_max_decomp_size (dwg, (Dwg_Section_Type)type);
              const char *name = dwg_section_name (dwg, type);
              Dwg_Section_Info *info;
              if (sec_dat[type].bit)
                {
                  LOG_WARN ("Unpadded section %d", type);
                  sec_dat[type].byte++;
                }
              ssize = (int)sec_dat[type].byte;
              sec_dat[type].size = ssize;
              // Raw (uncompressed) sections get a page of the content size,
              // rounded up to 32, as ODA does. Compressed pages are always
              // max_decomp_size when decompressed.
              if (type < SECTION_INFO && ssize > 0
                  && !section_compressed (dwg, (Dwg_Section_Type)type))
                {
                  const unsigned int rounded = ((unsigned)ssize + 31) & ~31u;
                  if (rounded < max_decomp_size)
                    max_decomp_size = rounded;
                }
              if (info_id >= (int)dwg->header.section_infohdr.num_desc)
                {
                  dwg->header.section_infohdr.num_desc = info_id + 1;
                  dwg->header.section_info = (Dwg_Section_Info *)realloc (
                      dwg->header.section_info,
                      (info_id + 1) * sizeof (Dwg_Section_Info));
                  // the new entry must be zeroed: realloc does not
                  // initialize it, and info->sections is freed below
                  memset (&dwg->header.section_info[info_id], 0,
                          sizeof (Dwg_Section_Info));
                }
              info = &dwg->header.section_info[info_id];
              info->fixedtype = (Dwg_Section_Type)type;
              info->type = type;
              info->unknown = 1;
              if (name && type < SECTION_INFO) // not UNKNOWN and the last two
                strcpy (info->name, name);
              else
                memset (info->name, 0, 64);
              info->size = ssize;
              info->max_decomp_size = max_decomp_size;
              info->encrypted
                  = section_encrypted (dwg, (Dwg_Section_Type)type);
              // 1 = no, 2 = LZ compressed
              info->compressed
                  = section_compressed (dwg, (Dwg_Section_Type)type) ? 2 : 1;
              // pre-calc numsections for both
              if ((unsigned)ssize <= max_decomp_size)
                info->num_sections = 1;
              else
                {
                  info->num_sections = (unsigned)ssize / max_decomp_size;
                  if ((unsigned)ssize % max_decomp_size)
                    info->num_sections++;
                }
              // free the read-time sections array, replaced by the
              // pre-calculated one (leak otherwise, see alive.test)
              free (info->sections);
              info->sections = (Dwg_Section **)calloc (info->num_sections,
                                                       sizeof (Dwg_Section *));
              // enough sections?
              if (si + info->num_sections > dwg->header.num_sections)
                {
                  Dwg_Section *oldsecs = dwg->header.section;
                  const BITCODE_RL old_num = dwg->header.num_sections;
                  dwg->header.num_sections = si + info->num_sections;
                  dwg->header.section = (Dwg_Section *)realloc (
                      dwg->header.section,
                      dwg->header.num_sections * sizeof (Dwg_Section));
                  // realloc leaves the new entries indeterminate, and
                  // section_info_rebuild reads sec->type of every entry.
                  memset (&dwg->header.section[old_num], 0,
                          (dwg->header.num_sections - old_num)
                              * sizeof (Dwg_Section));
                  if (dwg->header.section != oldsecs)
                    // need to rebuild all info->sections
                    section_info_rebuild (dwg, (Dwg_Section_Type)type);
                }
              {
                int ssi = 0;
                // Keep aligned max_decomp_size, not the actual content
                // size. ODA expects the aligned page boundary.
                while (ssize > 0)
                  {
                    // actual content for this page (last page may be partial)
                    unsigned page_content = MIN (
                        max_decomp_size, (unsigned)(ssize > 0 ? ssize : 0));
                    Dwg_Section *sec = &dwg->header.section[si];
                    total_size += page_content;
                    sec->number = si + 1; // index starting at 1
                    if (type < SECTION_INFO)
                      {
                        // data sections are written as fixed-size pages. The
                        // final page is zero-padded up to max_decomp_size, and
                        // the section map stores that padded size.
                        sec->size = 32 + max_decomp_size;
                        sec->decomp_data_size = max_decomp_size;
                      }
                    else
                      {
                        // system section: on-disk = 20-byte header + content
                        // size will be updated during stream write
                        sec->size = 20 + page_content;
                        sec->decomp_data_size = page_content;
                      }
                    sec->type = (Dwg_Section_Type)type;
                    sec->compression_type = info->compressed;
                    info->sections[ssi] = sec;
                    LOG_TRACE ("section[%d] %s[%d].sections[%d]: number=%d "
                               "size=%d\n",
                               si, dwg_section_name (dwg, type), info_id, ssi,
                               sec->number, (int)sec->size);
                    ssize -= (int)page_content;
                    ssi++; // info->sections index
                    si++;  // section index
                  }
              }
              info_id++;
            }
          else
            LOG_TRACE ("section_info %s is empty, skipped. size=0\n",
                       dwg_section_name (dwg, type));
        }
      // r2004_header.numsections counts all real section-map entries.
      // section_info_id and section_map_id then live just above that range.
      dwg->fhdr.r2004_header.numsections = si;
      // fix num_desc to actual count of written descriptors
      // free sections for entries being dropped
      for (unsigned u = info_id; u < dwg->header.section_infohdr.num_desc; u++)
        free (dwg->header.section_info[u].sections);

      dwg->header.section_infohdr.num_desc = info_id;
      // section_info and section_map are the two last already added.
      if ((unsigned)si > dwg->header.num_sections) // needed?
        {
          Dwg_Section *oldsecs = dwg->header.section;
          const BITCODE_RL old_num = dwg->header.num_sections;
          dwg->header.num_sections = si;
          dwg->header.section = (Dwg_Section *)realloc (
              dwg->header.section, si * sizeof (Dwg_Section));
          memset (&dwg->header.section[old_num], 0,
                  (si - old_num) * sizeof (Dwg_Section));
          if (dwg->header.section != oldsecs)
            section_info_rebuild (dwg, SECTION_SYSTEM_MAP);
        }
      dwg->fhdr.r2004_header.section_info_id
          = dwg->fhdr.r2004_header.numsections + 1;
      dwg->fhdr.r2004_header.section_map_id
          = dwg->fhdr.r2004_header.numsections + 2;
      dwg->fhdr.r2004_header.section_array_size
          = dwg->fhdr.r2004_header.numsections + 2;
      dwg->fhdr.r2004_header.last_section_id
          = dwg->fhdr.r2004_header.section_map_id;
      dwg->header.section[si - 2].number
          = dwg->fhdr.r2004_header.section_info_id;
      dwg->header.section[si - 1].number
          = dwg->fhdr.r2004_header.section_map_id;

      LOG_TRACE ("\n=== Section Info %d in map order ===\n",
                 dwg->fhdr.r2004_header.section_info_id);
      // write into sec_dat[type] first, then compress
      sec_id = SECTION_INFO;
      sec_dat[sec_id].size = sec_dat[sec_id].byte;
      bit_chain_alloc (&sec_dat[sec_id]);
      dat = &sec_dat[sec_id];
      bit_chain_set_version (dat, old_dat);
      bit_set_position (dat, 0); // so far we faked the content. now write it

      {
        Dwg_Section_InfoHdr *_obj = &dwg->header.section_infohdr;
        Dwg_Section *sec = &dwg->header.section[si - 2];
        Dwg_Section_Info *info
            = find_section_info_type (dwg, (Dwg_Section_Type)sec_id);
        // index starting at 1
        sec->number = dwg->fhdr.r2004_header.section_info_id;
        sec->size = MIN (0x7400, sec->size);
        sec->decomp_data_size = sec->size;
        sec->type = (Dwg_Section_Type)type;
        if (info)
          {
            sec->compression_type = info->compressed;
            // very unlikely, more than 1 page
            info->sections[0] = sec;
          }
        _obj->compressed = 2;
        _obj->max_size = 0x7400;
        _obj->encrypted = 0;
        {
          // The system sections (Section Info, Page Map) are no descriptors.
          // ODA would read them as data sections and fail their CRC.
          // ndesc starts at 1 for the empty section 0: the loop below writes
          // it first (section_map_order), while this count skips it.
          unsigned ndesc = 1;
          for (i = 0; i < ARRAY_SIZE (section_map_order); i++)
            if (section_map_order[i] != SECTION_UNKNOWN
                && section_map_order[i] < SECTION_INFO
                && find_section_info_type (
                    dwg, (Dwg_Section_Type)section_map_order[i]))
              ndesc++;
          _obj->num_desc2 = ndesc;
          LOG_HANDLE ("InfoHdr @%" PRIuSIZE ".0\n", dat->byte);
          bit_write_RL (dat, ndesc);
          LOG_TRACE ("num_desc: %u [RL 0]\n", ndesc);
          FIELD_RL (compressed, 0);
          FIELD_RL (max_size, 0);
          FIELD_RL (encrypted, 0);
          bit_write_RL (dat, ndesc);
          LOG_TRACE ("num_desc2: %u [RL 0]\n", ndesc);
        }
      }
      for (i = 0; i < ARRAY_SIZE (section_map_order); i++)
        {
          Dwg_Section_Info *_obj;
          type = section_map_order[i];
          if (type == SECTION_UNKNOWN)
            {
              // The empty section: id 0, no pages, unnamed. AutoCAD and the
              // ODA spec have it first in the section map.
              LOG_TRACE ("\nSection_Info (empty section) [0]\n");
              bit_write_RLL (dat, 0);     // size
              bit_write_RL (dat, 0);      // num_sections
              bit_write_RL (dat, 0x7400); // max_decomp_size
              bit_write_RL (dat, 1);      // unknown
              bit_write_RL (dat, 2);      // compressed
              bit_write_RL (dat, 0);      // id
              bit_write_RL (dat, 0);      // encrypted
              {
                unsigned char noname[64] = { 0 };
                bit_write_TF (dat, noname, 64);
              }
              continue;
            }
          _obj = find_section_info_type (dwg, (Dwg_Section_Type)type);
          if (_obj && type < SECTION_INFO)
            {
              assert (type == _obj->fixedtype);
              LOG_TRACE ("\nSection_Info %s [%d]\n",
                         dwg_section_name (dwg, type), i);
              FIELD_RLLu (size, 0);
              FIELD_RL (num_sections, 0);
              FIELD_RL (max_decomp_size, 0);
              FIELD_RL (unknown, 0);
              FIELD_RL (compressed, 0);
              FIELD_RL (type, 0);
              FIELD_RL (encrypted, 0);
              bit_write_TF (dat, (unsigned char *)_obj->name, 64);
              LOG_TRACE ("name: %s\n", *_obj->name ? _obj->name : "");
              // write page entries: number RL, size RL, address RLL
              for (j = 0; j < _obj->num_sections; j++)
                {
                  Dwg_Section *sec = _obj->sections[j];
                  if (sec)
                    {
                      uint64_t page_offset
                          = (uint64_t)j * _obj->max_decomp_size;
                      bit_write_RL (dat, sec->number);
                      bit_write_RL (dat, sec->decomp_data_size);
                      bit_write_RLL (dat, page_offset);
                      LOG_TRACE (
                          "  Page: %d size: %u address: 0x%" PRIx64 "\n",
                          sec->number, sec->decomp_data_size, page_offset);
                    }
                }
            }
        }

      LOG_TRACE ("\n=== Section System Map %d in map order ===\n",
                 dwg->fhdr.r2004_header.section_map_id);
      sec_id = SECTION_SYSTEM_MAP;
      type = SECTION_SYSTEM_MAP;
      {
        // Dwg_Section_InfoHdr *_obj = &dwg->header.section_infohdr;
        Dwg_Section *sec = &dwg->header.section[si - 1];
        Dwg_Section_Info *info
            = find_section_info_type (dwg, (Dwg_Section_Type)type);
        if (!info || !info->sections)
          {
            LOG_ERROR ("SECTION_SYSTEM_MAP not found");
            for (type = SECTION_HEADER; type <= SECTION_SYSTEM_MAP; type++)
              bit_chain_free (&sec_dat[type]);
            return DWG_ERR_SECTIONNOTFOUND;
          }

        sec_dat[sec_id].size = sec_dat[sec_id].byte;
        bit_chain_alloc (&sec_dat[sec_id]);
        str_dat = hdl_dat = dat = &sec_dat[sec_id];
        bit_chain_set_version (dat, old_dat);
        bit_set_position (dat, 0); // so far we faked the content. now write it

        // index starting at 1
        sec->number = dwg->fhdr.r2004_header.section_map_id;
        sec->size = MIN (0x7400, sec->size);
        sec->decomp_data_size = sec->size;
        sec->type = (Dwg_Section_Type)type;
        sec->compression_type = info->compressed;
        // very unlikely, more than 1 page
        info->sections[0] = sec;
      }

      // preliminary section map (in enum order): will be rebuilt in stream
      // order after data sections are written, with correct addresses. Section
      // map format: (number RL, size RL) per entry = 8 bytes. Address is NOT
      // stored; the decoder computes it from accumulated sizes.
      for (i = 0; i < dwg->header.num_sections; i++)
        {
          Dwg_Section *_obj = &dwg->header.section[i];
          FIELD_RL (number, 0);
          FIELD_RL (size, 0);
          if (_obj->number < 0) // gap (unused, we deleted all gaps)
            {
              FIELD_RL (parent, 0);
              FIELD_RL (left, 0);
              FIELD_RL (right, 0);
              FIELD_RL (x00, 0);
            }
        }
      dwg->fhdr.r2004_header.decomp_data_size
          = dat->byte & 0xFFFFFFFF; // system_map_size (preliminary)
      LOG_TRACE ("-size: %" PRIuSIZE "\n", dat->byte);

      dat = old_dat;
#ifndef NDEBUG
      if (dwg->header.version >= R_1_2)
        {
          if (dat->size < 4 || dat->chain[0] != 'A' || dat->chain[1] != 'C')
            {
              LOG_ERROR ("Encode overwrite pos 0");
              for (type = SECTION_HEADER; type <= SECTION_SYSTEM_MAP; type++)
                bit_chain_free (&sec_dat[type]);
              return DWG_ERR_INVALIDDWG;
            }
          assert (dat->chain[0] == 'A');
          assert (dat->chain[1] == 'C');
          assert (dat->byte < dat->size);
        }
#endif

      // now write all the sections in the stream order
      LOG_TRACE ("\n=== Write sections in stream order ===\n");
      size
          = total_size
            + (8 * ((dwg->fhdr.r2004_header.numsections + 2) * 24)); // no gaps
      assert (section_address);
      dat->byte = section_address;
      if (dat->byte + size > dat->size)
        bit_chain_alloc_size (dat, size);
      LOG_HANDLE ("@%" PRIuSIZE ".0\n", dat->byte);
      for (i = 0; i < ARRAY_SIZE (stream_order); i++)
        {
          Dwg_Section_Info *info;
          unsigned max_decomp_size;
          type = stream_order[i];
          info = find_section_info_type (dwg, (Dwg_Section_Type)type);
          if (!info)
            {
              // section without an info entry is not written; still drop
              // its (possibly pre-allocated) chain
              bit_chain_free (&sec_dat[type]);
              continue;
            }
          max_decomp_size = info->max_decomp_size;

          // Before SECTION_SYSTEM_MAP: rebuild the section map in stream order
          // with correct addresses (accumulating from actual stream
          // positions).
          if (type == SECTION_SYSTEM_MAP)
            {
              Bit_Chain *smap = &sec_dat[SECTION_SYSTEM_MAP];
              uint32_t smap_data_size;
              // SECTION_INFO sec->size was already set correctly (20 +
              // comp_data_size) when it was written in the previous iteration.
              // rebuild section map content (number, size) in stream order
              bit_set_position (smap, 0);
              for (int si2 = 0; si2 < (int)ARRAY_SIZE (stream_order); si2++)
                {
                  Dwg_Section_Info *info2;
                  int type2 = stream_order[si2];
                  if (type2 == SECTION_INFO || type2 == SECTION_SYSTEM_MAP)
                    break; // stop before INFO and SYSTEM_MAP (written
                           // explicitly)
                  info2
                      = find_section_info_type (dwg, (Dwg_Section_Type)type2);
                  if (!info2)
                    continue;
                  for (unsigned k2 = 0; k2 < info2->num_sections; k2++)
                    {
                      Dwg_Section *sec2 = info2->sections[k2];
                      if (!sec2)
                        continue;
                      bit_write_RL (smap, sec2->number);
                      bit_write_RL (smap, sec2->size);
                    }
                }
              // write SECTION_INFO entry
              {
                Dwg_Section *sec_inf = &dwg->header.section[si - 2];
                bit_write_RL (smap, sec_inf->number);
                bit_write_RL (smap, sec_inf->size);
              }
              // compute SECTION_SYSTEM_MAP disk size and write its entry
              smap_data_size = (uint32_t)smap->byte + 8; // +8 for this entry
              {
                Dwg_Section *sec_smap = &dwg->header.section[si - 1];
                sec_smap->size
                    = 20 + stored_R2004_section_size (smap_data_size);
                bit_write_RL (smap, sec_smap->number);
                bit_write_RL (smap, sec_smap->size);
              }
              // update sizes in r2004_header
              dwg->fhdr.r2004_header.decomp_data_size = smap_data_size;
            }

          // Data sections are written as fixed-size max_decomp_size pages.
          // Zero-pad the last page so the buffer is safe to read from.
          if (type < SECTION_INFO && sec_dat[type].byte > 0)
            {
              size_t padded = ((sec_dat[type].byte + max_decomp_size - 1)
                               / max_decomp_size)
                              * max_decomp_size;
              if (padded > sec_dat[type].size)
                bit_chain_alloc_size (&sec_dat[type],
                                      padded - sec_dat[type].size);
              if (padded > sec_dat[type].byte)
                memset (&sec_dat[type].chain[sec_dat[type].byte], 0,
                        padded - sec_dat[type].byte);
            }

          LOG_TRACE ("Write %s pages @%" PRIuSIZE " (%u/%" PRIuSIZE ")\n",
                     dwg_section_name (dwg, type), dat->byte,
                     info->num_sections, sec_dat[type].size);
          for (unsigned k = 0; k < info->num_sections; k++)
            {
              Dwg_Section *sec = info->sections[k];
              uint32_t content_size;
              if (!sec)
                {
                  LOG_ERROR ("empty info->sections[%u]", k);
                  continue;
                }
              if (!sec_dat[type].chain)
                {
                  LOG_ERROR ("empty %s.chain", dwg_section_name (dwg, type));
                  continue;
                }
#ifndef NDEBUG
              if (info->fixedtype < SECTION_INFO)
                assert (info->fixedtype == sec->type);
#endif
              sec->address = dat->byte; // actual stream position

              if (info->fixedtype == SECTION_SUMMARYINFO)
                dwg->header.summaryinfo_address
                    = (uint32_t)sec->address + 32; // after page header
              else if (info->fixedtype == SECTION_PREVIEW)
                dwg->header.thumbnail_address
                    = (uint32_t)sec->address + 32; // after page header
              else if (info->fixedtype == SECTION_VBAPROJECT)
                dwg->header.vbaproj_address = (uint32_t)sec->address;

              if (type >= SECTION_INFO)
                {
                  // System section: 20-byte header + LZ-stored content
                  // section_type: 0x41630e3b (SYSTEM_MAP) or 0x4163003b (INFO)
                  uint32_t section_magic
                      = (type == SECTION_SYSTEM_MAP) ? 0x41630e3b : 0x4163003b;
                  size_t checksum_pos, comp_data_pos;
                  content_size = (uint32_t)sec_dat[type].byte;
                  sec->decomp_data_size = content_size;

                  if (dat->byte + 20 + content_size + content_size / 100 + 128
                      > dat->size)
                    bit_chain_alloc_size (dat, 20 + content_size
                                                   + content_size / 100 + 128);

                  bit_write_RL (dat, section_magic);
                  bit_write_RL (dat, content_size); // decomp_data_size
                  comp_data_pos = dat->byte;
                  bit_write_RL (dat, 0); // comp_data_size placeholder
                  bit_write_RL (dat, 2); // compression_type = 2 (LZ)
                  checksum_pos = dat->byte;
                  bit_write_RL (dat, 0); // checksum placeholder

                  if (type == SECTION_INFO)
                    {
                      // The page entries carry the compressed page sizes,
                      // only known now after the data pages were written.
                      // Layout: 20 byte header, per descriptor 96 bytes +
                      // 16 bytes per page (number, size, offset).
                      size_t pos = 20;
                      for (int io = 0;
                           io < (int)ARRAY_SIZE (section_map_order); io++)
                        {
                          Dwg_Section_Info *inf;
                          if (section_map_order[io] == SECTION_UNKNOWN)
                            {
                              pos += 96; // the empty section, no pages
                              continue;
                            }
                          inf = find_section_info_type (
                              dwg, (Dwg_Section_Type)section_map_order[io]);
                          if (!inf || section_map_order[io] >= SECTION_INFO)
                            continue;
                          pos += 96;
                          for (unsigned jo = 0; jo < inf->num_sections; jo++)
                            {
                              if (!inf->sections[jo])
                                continue;
                              if (pos + 16 <= content_size)
                                {
                                  uint32_t cs = htole32 (
                                      inf->sections[jo]->comp_data_size);
                                  memcpy (&sec_dat[type].chain[pos + 4], &cs,
                                          4);
                                }
                              pos += 16;
                            }
                        }
                    }

                  // write section content as compressed stream.
                  // For SYSTEM_MAP use store (not compress) so the size
                  // matches stored_R2004_section_size used in the self-entry.
                  if (type == SECTION_SYSTEM_MAP)
                    store_R2004_section (dat, sec_dat[type].chain,
                                         content_size, &sec->comp_data_size);
                  else
                    compress_R2004_section (dat, sec_dat[type].chain,
                                            content_size,
                                            &sec->comp_data_size);
                  sec->size = 20 + sec->comp_data_size;

                  // ODA pads the Section Info page to a multiple of 32 with
                  // the magic sequence, so the Page Map address stays
                  // aligned. The Page Map is the last page and not padded.
                  if (type == SECTION_INFO)
                    sec->size = pad_R2004_page (dat, sec->size);

                  // patch comp_data_size in the header
                  dat->chain[comp_data_pos] = sec->comp_data_size & 0xFF;
                  dat->chain[comp_data_pos + 1]
                      = (sec->comp_data_size >> 8) & 0xFF;
                  dat->chain[comp_data_pos + 2]
                      = (sec->comp_data_size >> 16) & 0xFF;
                  dat->chain[comp_data_pos + 3]
                      = (sec->comp_data_size >> 24) & 0xFF;

                  if (type == SECTION_SYSTEM_MAP)
                    {
                      dwg->fhdr.r2004_header.section_map_address
                          = (BITCODE_RLL)sec->address - 0x100;
                      dwg->fhdr.r2004_header.last_section_address
                          = (BITCODE_RLL)sec->address + sec->size - 0x100;
                      // secondheader_address is set after all sections
                      dwg->fhdr.r2004_header.comp_data_size
                          = sec->comp_data_size;
                    }

                  // compute and patch checksum
                  {
                    uint32_t cs1, cs2;
                    Bit_Chain cs_dat = *dat;
                    cs_dat.byte = sec->address;
                    cs1 = dwg_section_page_checksum (0, &cs_dat, 20, true);
                    cs_dat.byte = sec->address + 20;
                    cs2 = dwg_section_page_checksum (
                        cs1, &cs_dat, (int32_t)sec->comp_data_size, false);
                    dat->chain[checksum_pos] = cs2 & 0xFF;
                    dat->chain[checksum_pos + 1] = (cs2 >> 8) & 0xFF;
                    dat->chain[checksum_pos + 2] = (cs2 >> 16) & 0xFF;
                    dat->chain[checksum_pos + 3] = (cs2 >> 24) & 0xFF;
                    LOG_TRACE ("%s checksum: 0x%08x\n",
                               dwg_section_name (dwg, type), cs2);
                  }
                }
              else
                {
                  // Data section: 32-byte encrypted page header + data padded
                  // to max_decomp_size.
                  BITCODE_RC *chain_page;
                  uint32_t page_hdr[8];
                  uint32_t sec_mask;
                  size_t page_hdr_pos;

                  content_size = sec->decomp_data_size; // = max_decomp_size
                  chain_page
                      = sec_dat[type].chain + (size_t)k * max_decomp_size;
                  // worst case LZ output is all literals plus opcodes
                  if (dat->byte + 32 + content_size + content_size / 100 + 128
                      > dat->size)
                    bit_chain_alloc_size (dat, 32 + content_size
                                                   + content_size / 100 + 128);

                  // reserve encrypted page header, write payload, then patch
                  // header with actual compressed data size.
                  page_hdr_pos = dat->byte;
                  dat->byte += 32;

                  if (info->compressed == 2)
                    compress_R2004_section (dat, chain_page, content_size,
                                            &sec->comp_data_size);
                  else
                    copy_R2004_section (dat, chain_page, content_size,
                                        &sec->comp_data_size);

                  sec->size = 32 + sec->comp_data_size;

                  // ODA pads every page to a multiple of 32 with the
                  // leading bytes of the magic sequence. The section map
                  // accumulates addresses from these padded page sizes. The
                  // page header size field is this padded on-disk size.
                  sec->size = pad_R2004_page (dat, sec->size);

                  // build unencrypted page header
                  page_hdr[0] = 0x4163043b;          // page_type
                  page_hdr[1] = info->type;          // section_type
                  page_hdr[2] = sec->comp_data_size; // compressed bytes
                  page_hdr[3] = sec->size;           // padded page size
                  page_hdr[4] = k * max_decomp_size; // start offset in decomp
                  page_hdr[5] = 0;                   // unknown
                  page_hdr[6] = 0;                   // page_header_crc
                  page_hdr[7] = 0;                   // data_crc

                  {
                    Bit_Chain page_dat = *dat;
                    Bit_Chain hdr_dat = { 0 };
                    uint32_t data_crc, page_hdr_crc;

                    page_dat.byte = page_hdr_pos + 32;
                    data_crc = dwg_section_page_checksum (
                        0, &page_dat, (int32_t)sec->comp_data_size, false);

                    // Build clear-text header checksums before applying mask.
                    page_hdr[6] = 0;        // page_header_crc placeholder
                    page_hdr[7] = data_crc; // data_crc
                    hdr_dat.chain = (unsigned char *)page_hdr;
                    hdr_dat.size = 32;
                    hdr_dat.byte = 0;
                    page_hdr_crc = dwg_section_page_checksum (
                        data_crc, &hdr_dat, 32, false);
                    page_hdr[6] = page_hdr_crc;

                    // encrypt: XOR with sec_mask
                    sec_mask = 0x4164536b ^ (uint32_t)sec->address;
                    for (int n = 0; n < 8; n++)
                      page_hdr[n] = htole32 (le32toh (htole32 (page_hdr[n]))
                                             ^ sec_mask);
                    memcpy (&dat->chain[page_hdr_pos], page_hdr, 32);
                  }

                  LOG_HANDLE ("Write page %s[%u] @" FORMAT_RLL
                              " size=%u mask=0x%x\n",
                              dwg_section_name (dwg, type), k, sec->address,
                              content_size, sec_mask);
                }
            }
          bit_chain_free (&sec_dat[type]);
        }
    }

    // Patchup thumbnail_address at 0x0D for R2004+
    {
      size_t oldpos = dat->byte;
      dat->byte = 0x0D;
      bit_write_RL (dat, dwg->header.thumbnail_address);
      LOG_TRACE ("header.thumbnail_address => " FORMAT_RL " [RL] @0x0d\n",
                 dwg->header.thumbnail_address);
      // Patchup summaryinfo_address at 0x20
      dat->byte = 0x20;
      bit_write_RL (dat, dwg->header.summaryinfo_address);
      LOG_TRACE ("header.summaryinfo_address => " FORMAT_RL " [RL] @0x20\n",
                 dwg->header.summaryinfo_address);
      dat->byte = oldpos;
    }

    // Reserve space for the trailing secondheader area. ODA expects a blank
    // 20-byte System Map page header followed by the 108-byte encrypted
    // R2004_Header copy.
    {
      size_t secondheader_pos = dat->byte;
      dwg->fhdr.r2004_header.secondheader_address
          = (BITCODE_RLL)secondheader_pos + 20;
      if (dat->byte + 128 > dat->size)
        bit_chain_alloc_size (dat, 128);
      dat->byte += 128;
      LOG_TRACE ("secondheader reserved @0x%" PRIX64 "\n",
                 (uint64_t)secondheader_pos);
    }

    {
      Dwg_R2004_Header *_obj = &dwg->fhdr.r2004_header;
      BITCODE_RC overlap_hdr[sizeof (Dwg_R2004_Header)];
      Bit_Chain *orig_dat = dat;
      /* "AcFssFcAJMB" encrypted: 6840F8F7922AB5EF18DD0BF1 */
      const char enc_file_ID_string[]
          = "\x68\x40\xF8\xF7\x92\x2A\xB5\xEF\x18\xDD\x0B\xF1";
      Bit_Chain file_dat = { 0 };
      file_dat.size = sizeof (Dwg_R2004_Header);
      file_dat.opts = dat->opts & ~DWG_OPTS_MMAP;
      file_dat.version = dat->version;
      file_dat.from_version = dat->from_version;
      file_dat.fh = dat->fh;
      file_dat.codepage = dat->codepage;

      file_dat.chain = (unsigned char *)calloc (1, sizeof (Dwg_R2004_Header));
      dat = &file_dat;
      LOG_TRACE ("\nSection R2004_Header @0x100\n");
      memcpy (_obj->file_ID_string, "AcFssFcAJMB", 12);
      // The encrypted file header overlaps the first 12 bytes of the first
      // data page at 0x100. Preserve those ciphertext bytes so the final
      // header encryption does not clobber the SummaryInfo page header.
      decrypt_R2004_header (overlap_hdr, &orig_dat->chain[0x80],
                            sizeof (Dwg_R2004_Header));

      // Initialize defaults before CRC calculation, so the CRC covers
      // the corrected values (header_size, x04, ...).
      if ((orig_dat->from_version
           && orig_dat->from_version < orig_dat->version)
          || dwg->opts & DWG_OPTS_INDXF)
        {
          if (!_obj->header_size)
            _obj->header_size = 108;
          if (!_obj->x04)
            _obj->x04 = 4;
          if (!_obj->unknown_long)
            _obj->unknown_long = 1;
          if (!_obj->x20)
            _obj->x20 = 0x20;
          if (!_obj->x80)
            _obj->x80 = 0x80;
          if (!_obj->x40)
            _obj->x40 = 0x40;
        }
      LOG_HANDLE ("old crc32: 0x%x\n", _obj->crc32);
      _obj->crc32 = 0;
      // recalc the CRC32, without the padding, but the crc32 as 0
      _obj->crc32
          = bit_calc_CRC32 (0, (unsigned char *)&dwg->fhdr.r2004_header, 0x6c);
      LOG_HANDLE ("calc crc32: 0x%x\n", _obj->crc32);

      // clang-format off
      #include "r2004_file_header.spec"
      // clang-format on

      // Recalculate CRC32 from the actual on-disk bytes, since the spec's
      // IF_ENCODE_FROM_EARLIER_OR_DXF block may have modified fields after
      // the initial CRC calculation from the in-memory struct.
      {
        uint32_t new_crc32;
        memset (&file_dat.chain[0x68], 0, 4); // zero CRC field
        new_crc32 = bit_calc_CRC32 (0, file_dat.chain, 0x6c);
        _obj->crc32 = new_crc32;
        file_dat.chain[0x68] = new_crc32 & 0xFF;
        file_dat.chain[0x69] = (new_crc32 >> 8) & 0xFF;
        file_dat.chain[0x6a] = (new_crc32 >> 16) & 0xFF;
        file_dat.chain[0x6b] = (new_crc32 >> 24) & 0xFF;
        LOG_HANDLE ("patched crc32: 0x%x\n", new_crc32);
      }
      // The encrypted file header overlaps bytes 0x100..0x10b (12 bytes) of
      // the first data page. Preserve exactly those overlapped plaintext
      // fields (comp_data_size, compression_type, checksum) from the
      // pre-existing ciphertext so we don't clobber the first page header.
      memcpy (&file_dat.chain[offsetof (Dwg_R2004_Header, comp_data_size)],
              &overlap_hdr[offsetof (Dwg_R2004_Header, comp_data_size)],
              sizeof (_obj->comp_data_size) + sizeof (_obj->compression_type)
                  + sizeof (_obj->checksum));

      // go back and encrypt it
      dat = orig_dat;
      decrypt_R2004_header (&dat->chain[0x80], file_dat.chain,
                            sizeof (Dwg_R2004_Header));
      // 0xEC..0xFF are the bytes 0xEC..0xFF of the magic sequence, not
      // encrypted (ODA spec 4.1; AutoCAD writes them so). The struct maps
      // its last 8 bytes to section_type and decomp_data_size, which are
      // not encrypted there. The first page starts at 0x100.
      {
        uint32_t rseed = 1;
        unsigned k;
        for (k = 0; k < 0x100; k++)
          {
            rseed = rseed * 0x343fd + 0x269ec3;
            if (k >= 0xEC)
              dat->chain[k] = (BITCODE_RC)(rseed >> 16);
          }
      }
      bit_chain_free (&file_dat);
      LOG_HANDLE ("encrypted R2004_Header:\n");
      LOG_TF (HANDLE, &dat->chain[0x80], (int)sizeof (Dwg_R2004_Header));
      if (memcmp (&dat->chain[0x80], enc_file_ID_string,
                  sizeof (enc_file_ID_string) - 1))
        {
          LOG_ERROR ("r2004_file_header encryption error");
          return error | DWG_ERR_INVALIDDWG;
        }
      // Write secondheader: a blank System Map page header followed by a copy
      // of the encrypted R2004_Header (108 bytes, without the 12-byte
      // padding).
      {
        size_t secondheader_pos = (size_t)_obj->secondheader_address - 20;
        memset (&dat->chain[secondheader_pos], 0, 20);
        dat->chain[secondheader_pos] = 0x3b;
        dat->chain[secondheader_pos + 1] = 0x0e;
        dat->chain[secondheader_pos + 2] = 0x63;
        dat->chain[secondheader_pos + 3] = 0x41;
        dat->chain[secondheader_pos + 12] = 0x02;
        memcpy (&dat->chain[secondheader_pos + 20], &dat->chain[0x80], 108);
        LOG_TRACE ("secondheader written @0x%" PRIX64 "\n",
                   (uint64_t)(secondheader_pos + 20));
      }
    } // R2004_Header
  } // R_2004
r2007_written:
  assert (!dat->bit);
  dat->size = dat->byte;
  LOG_INFO ("\nFinal DWG size: %u\n", (unsigned)dat->size);

  UNTIL (R_2000i)
  {
    /* Patch section addresses */
    assert (section_address);
    dat->byte = section_address;
    dat->bit = 0;
    LOG_INFO ("\n=======> section addresses: %4zu\n", dat->byte);
    for (j = 0; j < dwg->header.sections; j++)
      {
        LOG_TRACE ("section[%u].number: %4d [RC] %s\n", j,
                   (int)dwg->header.section[j].number,
                   j < 6 ? dwg_section_name (dwg, j) : "");
        LOG_TRACE ("section[%u].offset: %4lu [RL]\n", j,
                   (unsigned long)dwg->header.section[j].address);
        LOG_TRACE ("section[%u].size:   %4lu [RL]\n", j,
                   (unsigned long)dwg->header.section[j].size);
        if ((size_t)dwg->header.section[j].address
                + dwg->header.section[j].size
            > dat->size)
          {
            if (is_section_r13_critical ((Dwg_Section_Type_r13)j))
              {
                LOG_ERROR ("section[%u] %s address or size overflow", j,
                           j < 6 ? dwg_section_name (dwg, j) : "");
                return DWG_ERR_INVALIDDWG;
              }
            else
              {
                LOG_WARN ("section[%u] %s address or size overflow, skipped",
                          j, j < 6 ? dwg_section_name (dwg, j) : "");
                dwg->header.section[j].address = 0;
                dwg->header.section[j].size = 0;
              }
          }
        bit_write_RC (dat, dwg->header.section[j].number);
        bit_write_RL (dat, dwg->header.section[j].address);
        bit_write_RL (dat, dwg->header.section[j].size);
      }

    // assert (dat->byte == header_crc_address);
    bit_write_CRC (dat, 0, 0xC0C1);
    dat->byte = dat->size;
  }

  return 0;
}
// clang-format off
AFL_GCC_POP

/* The plain text of a MTEXT string, without its format codes. Returns a new
   string. */
static BITCODE_T
strip_mtext_T (const BITCODE_T restrict mtext)
{
  BITCODE_T text;
  char *u8 = bit_T_to_utf8 (mtext);
  char *stripped = dwg_strip_mtext (u8);
  bit_free_T_utf8 (u8, mtext);
  text = bit_utf8_to_T (stripped);
  free (stripped);
  return text;
}

/* Fixup a tag: no lowercase letters, space or !, max 256 chars.
   Returns the tag itself if valid, or a replacement, freeing the old tag. */
static BITCODE_T
fixup_invalid_tag (BITCODE_T restrict tag)
{
  size_t len;
  int changed = 0;
  char *u8;
  BITCODE_TU wstr;
  if (!tag)
    return NULL;
  u8 = bit_T_to_utf8 (tag);
  if (!u8)
    return tag;
  if (dwg_is_valid_tag (u8))
    {
      bit_free_T_utf8 (u8, tag);
      return tag;
    }
  LOG_WARN ("Fixup invalid tag %s", u8);
  bit_free_T_utf8 (u8, tag);
  wstr = bit_T_to_TU (tag);
  if (!wstr)
    return tag;
  len = bit_wcs2len (wstr);
  for (size_t i = 0; i < len; i++)
    {
      if (i > 256)
        {
          wstr[i] = 0;
          changed++;
          break;
        }
#ifdef HAVE_WCTYPE_H
      if (iswlower (wstr[i]))
        {
          wstr[i] = towupper (wstr[i]);
          changed++;
        }
#endif
      if (wstr[i] == L' ' || wstr[i] == L'!')
        {
          wstr[i] = L'_';
          changed++;
        }
    }
  if (changed)
    {
      // the caller stores the replacement in place of the old tag
      BITCODE_T newtag = bit_TU_to_T (wstr);
      if (newtag)
        {
          free (tag);
          tag = newtag;
        }
    }
  free (wstr);
  u8 = bit_T_to_utf8 (tag);
  LOG_WARN ("to %s", u8 ? u8 : "");
  bit_free_T_utf8 (u8, tag);
  return tag;
}

#define HANDLE_STREAM_ERROR_CLEANUP
#include "dwg.spec"
#undef HANDLE_STREAM_ERROR_CLEANUP
// clang-format on

/* Forward declarations for functions generated from dwg2.spec in encode2.c.
   Uses objects.inc which also covers first-half (static) functions, so
   suppress the redundant-decls warning for those. */
#undef DWG_ENTITY
#undef DWG_ENTITY_END
#undef DWG_OBJECT
#undef DWG_OBJECT_END
GCC46_DIAG_IGNORE (-Wredundant-decls)
#define DWG_ENTITY(token)                                                     \
  extern int dwg_encode_##token (Bit_Chain *restrict dat,                     \
                                 Dwg_Object *restrict obj);
#define DWG_ENTITY_END
#define DWG_OBJECT(token)                                                     \
  extern int dwg_encode_##token (Bit_Chain *restrict dat,                     \
                                 Dwg_Object *restrict obj);
#define DWG_OBJECT_END
#include "objects.inc"
#include "aec.inc"
#include "aecc.inc"
#include "am.inc"
#include "acid.inc"
GCC46_DIAG_RESTORE

static int
encode_preR13_section (const Dwg_Section_Type_r11 id, Bit_Chain *restrict dat,
                       Dwg_Data *restrict dwg)
{
  Dwg_Section *tbl = &dwg->header.section[id];
  int i = 0;
  int error = 0;
  BITCODE_BL vcount;
  int tblnum = tbl->number;
  // from decode_r11, which only exists for pre-R13 sources
  BITCODE_RL num = dwg->header.from_version < R_13b1 ? tbl->objid_r11 : 0;
  Bit_Chain *hdl_dat = dat;
  Dwg_Object *ctrl = NULL;
  assert (id <= SECTION_VX);

#define PREP_CTRL(token)                                                      \
  if (!num) /* don't trust tbl. from json or dxf */                           \
    {                                                                         \
      Dwg_Object_##token *_ctrl;                                              \
      Dwg_Object *ref = NULL;                                                 \
      ctrl = dwg_get_first_object (dwg, DWG_TYPE_##token);                    \
      if (ctrl && !ctrl->tio.object)                                          \
        {                                                                     \
          LOG_ERROR ("Invalid " #token " object (no tio.object)");            \
          return DWG_ERR_INVALIDTYPE;                                         \
        }                                                                     \
      /* e.g. a DXF without this table: write it empty, with both            \
         sentinels, as the table addresses were already patched so */        \
      tblnum = 0;                                                             \
      if (ctrl)                                                               \
        {                                                                     \
          _ctrl = ctrl->tio.object->tio.token;                                \
          tblnum = _ctrl->num_entries;                                        \
          if (tblnum && _ctrl->entries)                                       \
            ref = dwg_ref_object (dwg, _ctrl->entries[0]);                    \
        }                                                                     \
      num = ref ? ref->index : 0;                                             \
}                                                                             \
LOG_TRACE ("\nctrl " #token " [%d]: num:%u\n", num, tblnum);                  \
if (num + tblnum >= dwg->num_objects)                                          \
  {                                                                            \
    LOG_ERROR ("Invalid num %u + tblnum %u", (unsigned)num, (unsigned)tblnum); \
    return DWG_ERR_INVALIDTYPE;                                                \
  }

#define PREP_TABLE(token)                                                     \
  size_t size_adr = dat->byte;                                                \
  Dwg_Object *obj = preR13_table_object (dwg, ctrl, DWG_TYPE_##token, num, i);\
  Dwg_Object_##token *_obj;                                                   \
  if (!obj)                                                                   \
    {                                                                         \
      if (dwg->header.from_version < R_13b1)                                  \
        {                                                                     \
          LOG_ERROR ("No table %s after pos %u found", #token, num + i);      \
        }                                                                     \
      if (num + i > dwg->num_objects)                                         \
        num = 0;                                                              \
      continue;                                                               \
    }                                                                         \
  if (obj->fixedtype != DWG_TYPE_##token)                                     \
    {                                                                         \
      LOG_ERROR ("Wrong type %s at [%d], expected %s",                        \
                 dwg_type_name (obj->fixedtype), num + i,                     \
                 "DWG_TYPE_" #token);                                         \
      continue;                                                               \
    }                                                                         \
  if (!obj->tio.object)                                                       \
    {                                                                         \
      LOG_ERROR ("Invalid %s object [%d] (no tio.object)", #token, num + i);  \
      continue;                                                               \
    }                                                                         \
  _obj = obj->tio.object->tio.token;                                          \
  /* a R13+ obj->size is the size of the object, not the table record, and  \
     the records of another pre-R13 version have another size */            \
  if (dwg->header.version != dwg->header.from_version)                        \
    obj->size = tbl->size;                                                    \
  LOG_TRACE ("contents table " #token " [%d]: (0x%zx, 0x%zx)\n", i,           \
             obj->address, dat->byte);

#define CHK_ENDPOS                                                            \
  dwg->cur_index += tblnum;                                                   \
  SINCE (R_11)                                                                \
  {                                                                           \
    bit_write_CRC (dat, size_adr, 0xC0C1);                                    \
  }

  switch (id)
    {
    case SECTION_BLOCK:
      write_sentinel (dat, DWG_SENTINEL_R11_BLOCK_BEGIN);
      PREP_CTRL (BLOCK_CONTROL)
      {
        Dwg_Object_BLOCK_CONTROL *_bctrl
            = ctrl ? ctrl->tio.object->tio.BLOCK_CONTROL : NULL;
        for (i = 0; i < tblnum; i++)
          {
            size_t size_adr = dat->byte;
            Dwg_Object *obj = NULL;
            Dwg_Object_BLOCK_HEADER *_obj;
            // use entries[] directly to get the right BLOCK_HEADER per index
            if (_bctrl && _bctrl->entries && i < (int)_bctrl->num_entries
                && _bctrl->entries[i])
              obj = dwg_ref_object (dwg, _bctrl->entries[i]);
            if (!obj)
              obj = dwg_get_next_object (dwg, DWG_TYPE_BLOCK_HEADER, num + i);
            if (!obj)
              {
                LOG_ERROR ("No BLOCK_HEADER at entries[%d]", i);
                continue;
              }
            _obj = obj->tio.object->tio.BLOCK_HEADER;
            LOG_TRACE ("contents table BLOCK_HEADER [%d]: (0x%zx, 0x%zx)\n", i,
                       obj->address, dat->byte);
            if (obj->fixedtype != DWG_TYPE_BLOCK_HEADER)
              {
                LOG_ERROR ("Wrong type %s at [%d], expected BLOCK_HEADER",
                           dwg_type_name (obj->fixedtype), i);
                continue;
              }
            if (dwg->header.from_version >= R_13b1
                    ? !preR13_block_wanted (dwg, obj)
                    : bit_eq_T (_obj->name, "*MODEL_SPACE"))
              {
                LOG_TRACE ("Skip %s\n", "*MODEL_SPACE/*PAPER_SPACE");
                continue;
              }
            // record where this entry starts so block_offset_r11 can be
            // patched
            obj->address = size_adr;
            // the record size of the version selects the r2.6 unknown_r11
            if (!obj->size || dwg->header.version != dwg->header.from_version)
              obj->size = tbl->size;
            error |= dwg_encode_BLOCK_HEADER (dat, obj);
            dwg->cur_index += tblnum;
            SINCE (R_11)
            {
              bit_write_CRC (dat, size_adr, 0xC0C1);
            }
          }
      }
      write_sentinel (dat, DWG_SENTINEL_R11_BLOCK_END);
      break;

    case SECTION_LAYER:
      write_sentinel (dat, DWG_SENTINEL_R11_LAYER_BEGIN);
      PREP_CTRL (LAYER_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (LAYER);
          error |= dwg_encode_LAYER (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_LAYER_END);
      break;

    // was a text STYLE table, became a STYLE object
    case SECTION_STYLE:
      write_sentinel (dat, DWG_SENTINEL_R11_STYLE_BEGIN);
      PREP_CTRL (STYLE_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (STYLE);
          error |= dwg_encode_STYLE (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_STYLE_END);
      break;

    case SECTION_LTYPE:
      write_sentinel (dat, DWG_SENTINEL_R11_LTYPE_BEGIN);
      PREP_CTRL (LTYPE_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (LTYPE);
          error |= dwg_encode_LTYPE (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_LTYPE_END);
      break;

    case SECTION_VIEW:
      write_sentinel (dat, DWG_SENTINEL_R11_VIEW_BEGIN);
      PREP_CTRL (VIEW_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (VIEW);
          error |= dwg_encode_VIEW (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_VIEW_END);
      break;

    case SECTION_UCS:
      write_sentinel (dat, DWG_SENTINEL_R11_UCS_BEGIN);
      PREP_CTRL (UCS_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (UCS);
          // check ucs_elevation. maybe set flag_r11 & HAS_ELEVATION
          if (FIELD_VALUE (ucs_elevation) != 0.0)
            FIELD_VALUE (ucsorg.z) = FIELD_VALUE (ucs_elevation);
          // if (FIELD_VALUE (ucsorg.z) != 0.0)
          //   {
          //     obj->tio.object->flag_r11 |= FLAG_R11_HAS_ELEVATION;
          //     obj->tio.object->elevation_r11 = FIELD_VALUE (ucsorg.z);
          //   }
          error |= dwg_encode_UCS (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_UCS_END);
      break;

    case SECTION_VPORT:
      write_sentinel (dat, DWG_SENTINEL_R11_VPORT_BEGIN);
      PREP_CTRL (VPORT_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (VPORT);
          error |= dwg_encode_VPORT (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_VPORT_END);
      break;

    case SECTION_APPID:
      write_sentinel (dat, DWG_SENTINEL_R11_APPID_BEGIN);
      PREP_CTRL (APPID_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (APPID);
          error |= dwg_encode_APPID (dat, obj);
          CHK_ENDPOS;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_APPID_END);
      break;

    case SECTION_DIMSTYLE:
      write_sentinel (dat, DWG_SENTINEL_R11_DIMSTYLE_BEGIN);
      PREP_CTRL (DIMSTYLE_CONTROL)
      for (i = 0; i < tblnum; i++)
        {
          PREP_TABLE (DIMSTYLE); // d1f
          error |= dwg_encode_DIMSTYLE (dat, obj);
          CHK_ENDPOS; //-e63
        }
      write_sentinel (dat, DWG_SENTINEL_R11_DIMSTYLE_END);
      break;

    case SECTION_VX:
      write_sentinel (dat, DWG_SENTINEL_R11_VX_BEGIN);
      if (tblnum)
        {
          LOG_WARN ("VX table ignored");
          // error |= dwg_encode_VX (dat, obj);
          tblnum = 0;
        }
      write_sentinel (dat, DWG_SENTINEL_R11_VX_END);
      break;

    case SECTION_HEADER_R11:
    default:
      LOG_ERROR ("Invalid table id %d", id);
      tbl->number = 0;
      break;
    }
  // dat->byte = tbl->address + (tbl->number * tbl->size);
  return error;
}

#if 0 // unused since MATERIAL is encoded again
static void
disable_3DSOLID_materials (Dwg_Object *obj)
{
  BITCODE_BL num_materials = 0;
  // or some child of it
  Dwg_Entity_BODY *_obj = obj->tio.entity->tio.BODY;
  if (dwg_dynapi_entity_value (_obj, obj->name, "num_materials",
                               &num_materials, NULL)
      && num_materials)
    {
      num_materials = 0;
      dwg_dynapi_entity_set_value (_obj, obj->name, "num_materials",
                                   &num_materials, false);
    }
}
#endif

// The pre-R13 fields of a r13+ entity which only the DWG needs, the DXF
// writes them by itself: the kind of the POLYLINE is in its flag, and the
// z of an entity with 2D points is only stored with the elevation flag.
static void
preR13_dwg_from_later (Dwg_Object *restrict obj)
{
  Dwg_Object_Entity *_ent = obj->tio.entity;
  switch (obj->fixedtype)
    {
    case DWG_TYPE_POLYLINE_3D:
      _ent->tio.POLYLINE_3D->flag |= FLAG_POLYLINE_3D;
      break;
    case DWG_TYPE_POLYLINE_MESH:
      _ent->tio.POLYLINE_MESH->flag |= FLAG_POLYLINE_MESH;
      break;
    case DWG_TYPE_POLYLINE_PFACE:
      _ent->tio.POLYLINE_PFACE->flag |= FLAG_POLYLINE_PFACE_MESH;
      break;
    // their HAS_ELEVATION flag is for 2D points instead
    case DWG_TYPE_LINE:
    case DWG_TYPE_POINT:
    case DWG_TYPE__3DFACE:
    case DWG_TYPE__3DLINE:
      return;
    default:
      break;
    }
  if (_ent->elevation_r11 != 0.0)
    _ent->flag_r11 |= FLAG_R11_HAS_ELEVATION;
}

/*
static int
encode_preR13_POLYLINE (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  int error = 0;
  switch (obj->fixedtype)
    {
    case DWG_TYPE_VERTEX_2D:
      error = dwg_encode_VERTEX_2D (dat, obj);
      break;
    case DWG_TYPE_VERTEX_3D:
      error = dwg_encode_VERTEX_3D (dat, obj);
      break;
    case DWG_TYPE_VERTEX_MESH:
      error = dwg_encode_VERTEX_MESH (dat, obj);
      break;
    case DWG_TYPE_VERTEX_PFACE:
      error = dwg_encode_VERTEX_PFACE (dat, obj);
      break;
    case DWG_TYPE_VERTEX_PFACE_FACE:
      error = dwg_encode_VERTEX_PFACE_FACE (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_2D:
      error = dwg_encode_POLYLINE_2D (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_3D:
      error = dwg_encode_POLYLINE_3D (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_PFACE:
      error = dwg_encode_POLYLINE_PFACE (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_MESH:
      error = dwg_encode_POLYLINE_MESH (dat, obj);
      break;
    default:
      LOG_ERROR ("Wrong preR13 POLYLINE/VERTEX type %u (flag %u)",
                 obj->fixedtype, flag_r11);
      error |= DWG_ERR_VALUEOUTOFBOUNDS;
    }
  return error;
}
*/

// preR13 has no MINSERT, its INSERT has the rows and columns. The layouts
// differ: move the fields to a fresh INSERT.
static int
encode_preR13_MINSERT_to_INSERT (Dwg_Object *restrict obj)
{
  Dwg_Object_Entity *_ent = obj->tio.entity;
  Dwg_Entity_MINSERT *mins = _ent->tio.MINSERT;
  Dwg_Entity_INSERT *ins
      = (Dwg_Entity_INSERT *)calloc (1, sizeof (Dwg_Entity_INSERT));
  char *name = (obj->parent->opts & DWG_OPTS_INJSON) ? strdup ("INSERT")
                                                     : (char *)"INSERT";
  if (!ins || !name)
    {
      free (ins);
      return DWG_ERR_OUTOFMEM;
    }
  ins->parent = mins->parent;
  ins->ins_pt = mins->ins_pt;
  ins->scale_flag = mins->scale_flag;
  ins->scale = mins->scale;
  ins->rotation = mins->rotation;
  ins->extrusion = mins->extrusion;
  ins->has_attribs = mins->has_attribs;
  ins->num_owned = mins->num_owned;
  ins->num_cols = mins->num_cols;
  ins->num_rows = mins->num_rows;
  ins->col_spacing = mins->col_spacing;
  ins->row_spacing = mins->row_spacing;
  ins->block_header = mins->block_header;
  ins->first_attrib = mins->first_attrib;
  ins->last_attrib = mins->last_attrib;
  ins->attribs = mins->attribs;
  ins->seqend = mins->seqend;
  free (mins);
  _ent->tio.INSERT = ins;
  if (obj->parent->opts & DWG_OPTS_INJSON)
    free (obj->name);
  obj->name = name;
  obj->type = obj->fixedtype = DWG_TYPE_INSERT;
  LOG_TRACE ("change type to INSERT\n");
  return 0;
}

// The owner of a SEQEND: by its handle, or else, as in a pre-R13 DWG, the
// entity before its ATTRIBs or VERTEXes: the INSERT or POLYLINE, or the
// JUMP to it in the extras section.
static Dwg_Object *
preR13_seqend_owner (Dwg_Data *restrict dwg, const Dwg_Object *restrict obj)
{
  Dwg_Object *owner = obj->tio.entity->ownerhandle
                          ? dwg_ref_object (dwg, obj->tio.entity->ownerhandle)
                          : NULL;
  BITCODE_BL k = obj->index;
  if (owner && is_insert_polyline (owner->fixedtype))
    return owner;
  while (k > 0 && is_attrib_vertex (dwg->object[k - 1].fixedtype))
    k--;
  if (k > 0
      && (is_insert_polyline (dwg->object[k - 1].fixedtype)
          || dwg->object[k - 1].fixedtype == DWG_TYPE_JUMP))
    return &dwg->object[k - 1];
  return NULL;
}

// Whether the pre-R13 version has the entity, as the add API checks them:
// r1.x has no ATTDEF, ATTRIB, POLYLINE, VERTEX, SEQEND nor JUMP, and its
// LOAD of a shape file is a STYLE since, 3DLINE, 3DFACE and DIMENSION are
// since r2.4, REPEAT and ENDREP until r2.10, the 3D POLYLINE and the mesh
// since R10, the PFACE and VIEWPORT since R11.
static bool
preR13_has_entity (Dwg_Data *restrict dwg, const Dwg_Object *restrict obj,
                   const Dwg_Version_Type version)
{
  switch (obj->fixedtype)
    {
    case DWG_TYPE_LOAD:
      return version < R_2_20b;
    case DWG_TYPE_REPEAT:
    case DWG_TYPE_ENDREP:
      return version <= R_2_10;
    case DWG_TYPE_ATTDEF:
    case DWG_TYPE_ATTRIB:
    case DWG_TYPE_JUMP:
    case DWG_TYPE_POLYLINE_2D:
    case DWG_TYPE_VERTEX_2D:
      return version >= R_2_20b;
    case DWG_TYPE__3DLINE:
    case DWG_TYPE__3DFACE:
    case DWG_TYPE_DIMENSION_ORDINATE:
    case DWG_TYPE_DIMENSION_LINEAR:
    case DWG_TYPE_DIMENSION_ALIGNED:
    case DWG_TYPE_DIMENSION_ANG3PT:
    case DWG_TYPE_DIMENSION_ANG2LN:
    case DWG_TYPE_DIMENSION_RADIUS:
    case DWG_TYPE_DIMENSION_DIAMETER:
      return version >= R_2_4;
    case DWG_TYPE_POLYLINE_3D:
    case DWG_TYPE_POLYLINE_MESH:
    case DWG_TYPE_VERTEX_3D:
    case DWG_TYPE_VERTEX_MESH:
      return version >= R_10;
    case DWG_TYPE_POLYLINE_PFACE:
    case DWG_TYPE_VERTEX_PFACE:
    case DWG_TYPE_VERTEX_PFACE_FACE:
    case DWG_TYPE_VIEWPORT:
      return version >= R_11;
    case DWG_TYPE_SEQEND:
      {
        const Dwg_Object *owner = preR13_seqend_owner (dwg, obj);
        return version >= R_2_20b
               && (!owner || preR13_has_entity (dwg, owner, version));
      }
    default:
      return true;
    }
}

// Add the entity to the pre-R13 order, once.
static void
preR13_order_push (const Dwg_Data *restrict dwg, const Dwg_Object *restrict o,
                   BITCODE_BL *restrict order, BITCODE_BL *restrict nump,
                   char *restrict seen)
{
  if (!o || o->supertype != DWG_SUPERTYPE_ENTITY || !o->tio.entity
      || o->index >= dwg->num_objects || seen[o->index])
    return;
  seen[o->index] = 1;
  order[(*nump)++] = o->index;
}

// The entities owned by the block, each POLYLINE and INSERT followed by its
// VERTEXes or ATTRIBs and the SEQEND, as a pre-R13 DWG stores them.
static void
preR13_order_block (Dwg_Data *restrict dwg, const Dwg_Object *restrict hdr,
                    BITCODE_BL *restrict order, BITCODE_BL *restrict nump,
                    char *restrict seen)
{
  const Dwg_Object_BLOCK_HEADER *_hdr = hdr->tio.object->tio.BLOCK_HEADER;
  for (BITCODE_BL j = 0; _hdr->entities && j < _hdr->num_owned; j++)
    {
      Dwg_Object *o
          = _hdr->entities[j] ? dwg_ref_object (dwg, _hdr->entities[j]) : NULL;
      if (!o || o->supertype != DWG_SUPERTYPE_ENTITY || !o->tio.entity
          || is_attrib_vertex (o->fixedtype) || o->fixedtype == DWG_TYPE_SEQEND
          || o->fixedtype == DWG_TYPE_BLOCK || o->fixedtype == DWG_TYPE_ENDBLK)
        continue;
      preR13_order_push (dwg, o, order, nump, seen);
      if (is_insert_polyline (o->fixedtype))
        {
          // by the list of r2004+, or else by the chain from the first to
          // the last
          const bool is_poly = o->fixedtype == DWG_TYPE_POLYLINE_2D
                               || o->fixedtype == DWG_TYPE_POLYLINE_3D
                               || o->fixedtype == DWG_TYPE_POLYLINE_MESH
                               || o->fixedtype == DWG_TYPE_POLYLINE_PFACE;
          void *_o = o->tio.entity->tio.INSERT;
          BITCODE_H seqend = NULL, first = NULL, last = NULL, *list = NULL;
          BITCODE_BL num_owned = 0;
          dwg_dynapi_entity_value (_o, o->name, "num_owned", &num_owned, NULL);
          dwg_dynapi_entity_value (_o, o->name, is_poly ? "vertex" : "attribs",
                                   &list, NULL);
          dwg_dynapi_entity_value (_o, o->name,
                                   is_poly ? "first_vertex" : "first_attrib",
                                   &first, NULL);
          dwg_dynapi_entity_value (_o, o->name,
                                   is_poly ? "last_vertex" : "last_attrib",
                                   &last, NULL);
          if (list && num_owned)
            {
              for (BITCODE_BL k = 0; k < num_owned; k++)
                {
                  Dwg_Object *sub
                      = list[k] ? dwg_ref_object (dwg, list[k]) : NULL;
                  if (sub && is_attrib_vertex (sub->fixedtype))
                    preR13_order_push (dwg, sub, order, nump, seen);
                }
            }
          else if (first && last && first->absolute_ref)
            {
              Dwg_Object *sub = dwg_ref_object (dwg, first);
              BITCODE_BL steps = 0;
              while (sub && is_attrib_vertex (sub->fixedtype)
                     && steps++ < dwg->num_objects)
                {
                  preR13_order_push (dwg, sub, order, nump, seen);
                  if (sub->handle.value == last->absolute_ref)
                    break;
                  sub = dwg_next_entity (sub);
                }
            }
          if (dwg_dynapi_entity_value (_o, o->name, "seqend", &seqend, NULL)
              && seqend)
            preR13_order_push (dwg, dwg_ref_object (dwg, seqend), order, nump,
                               seen);
        }
    }
}

// The objects of a r13+ drawing are ordered by handle, with the entities of
// all blocks mixed, each with a handle to its owner. A pre-R13 DWG has the
// model and paper space entities in the entities section, and the others
// in the blocks section from their BLOCK to the ENDBLK. Returns the indices
// of the entities of the section in this order, or NULL.
static BITCODE_BL *
preR13_section_order (Dwg_Data *restrict dwg,
                      const EntitySectionIndexR11 section,
                      BITCODE_BL *restrict nump)
{
  // the owned entities are linked as in the version of the source
  const Dwg_Version_Type version = dwg->header.version;
  Dwg_Object *ms, *ps;
  BITCODE_BL *order
      = (BITCODE_BL *)calloc (dwg->num_objects + 1, sizeof (BITCODE_BL));
  char *seen = (char *)calloc (dwg->num_objects + 1, 1);
  *nump = 0;
  if (!order || !seen)
    {
      free (order);
      free (seen);
      return NULL;
    }
  dwg->header.version = dwg->header.from_version;
  if (dwg->dirty_refs)
    dwg_resolve_objectrefs_silent (dwg);
  ms = dwg_model_space_object (dwg);
  ps = dwg_paper_space_object (dwg);
  if (section == ENTITIES_SECTION_INDEX)
    {
      if (ms && ms->fixedtype == DWG_TYPE_BLOCK_HEADER && ms->tio.object)
        preR13_order_block (dwg, ms, order, nump, seen);
      if (ps && ps != ms && ps->fixedtype == DWG_TYPE_BLOCK_HEADER
          && ps->tio.object)
        preR13_order_block (dwg, ps, order, nump, seen);
    }
  else if (section == BLOCKS_SECTION_INDEX)
    {
      for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
        {
          Dwg_Object *hdr = &dwg->object[i];
          Dwg_Object *blk, *endblk;
          // neither the model space, nor the layouts
          if (hdr == ms || hdr == ps || !preR13_block_wanted (dwg, hdr))
            continue;
          blk = get_first_owned_block (hdr);
          endblk = get_last_owned_block (hdr);
          if (!blk || blk->fixedtype != DWG_TYPE_BLOCK || !endblk
              || endblk->fixedtype != DWG_TYPE_ENDBLK)
            {
              LOG_WARN ("Skip the entities of BLOCK_HEADER " FORMAT_HV
                        " without BLOCK or ENDBLK",
                        hdr->handle.value);
              continue;
            }
          // both or none
          if (seen[blk->index] || seen[endblk->index])
            continue;
          preR13_order_push (dwg, blk, order, nump, seen);
          preR13_order_block (dwg, hdr, order, nump, seen);
          preR13_order_push (dwg, endblk, order, nump, seen);
        }
    }
  dwg->header.version = version;
  free (seen);
  return order;
}

// Patch block_offset_r11 in the already written BLOCK_HEADER entry of the
// BLOCK entity, which is written next.
static void
preR13_patch_block_offset (Bit_Chain *restrict dat, Dwg_Data *restrict dwg,
                           const Dwg_Object *restrict obj)
{
  // patch block_offset_r11 in already-written BLOCK_HEADER
  // entry. obj->address was set to size_adr during table
  // encode. R11 layout: flag(1) + name(32) + used(2) = 35
  // bytes offset, before R11 without used and the CRC. r1.x has no table.
  if (dat->version >= R_2_20b && obj->tio.entity->ownerhandle)
    {
      Dwg_Object *_hdr_obj
          = dwg_ref_object (dwg, obj->tio.entity->ownerhandle);
      if (_hdr_obj && _hdr_obj->fixedtype == DWG_TYPE_BLOCK_HEADER
          && _hdr_obj->address)
        {
          size_t patch_pos, entry_sz;
          Dwg_Object_BLOCK_HEADER *_bhdr
              = _hdr_obj->tio.object->tio.BLOCK_HEADER;
          BITCODE_RL off = (dat->byte - dwg->header.blocks_start) & 0xFFFFFFFF;
          if (dat->version > R_2_22)
            off |= 0x40000000;
          _bhdr->block_offset_r11 = off;
          // patch the already-written RL field after the name
          patch_pos = _hdr_obj->address + (dat->version >= R_11 ? 35 : 33);
          entry_sz = _hdr_obj->size ? _hdr_obj->size
                                    : dwg->header.section[SECTION_BLOCK].size;
          if (patch_pos + 4 <= dat->size)
            {
              size_t saved = dat->byte;
              dat->byte = patch_pos;
              bit_write_RL (dat, off);
              if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
                {
                  char *u8 = bit_T_to_utf8 (_bhdr->name);
                  LOG_TRACE ("BLOCK_HEADER(%s)"
                             ".block_offset_r11 = 0x%x"
                             " (patched @0x%zx)\n",
                             u8 ? u8 : "", off, patch_pos);
                  bit_free_T_utf8 (u8, _bhdr->name);
                }
              // re-write CRC of this entry (last 2 bytes)
              if (dat->version >= R_11 && entry_sz >= 2
                  && _hdr_obj->address + entry_sz <= dat->size)
                {
                  BITCODE_RS crc;
                  dat->byte = _hdr_obj->address + entry_sz - 2;
                  crc = bit_calc_CRC (0xC0C1, &dat->chain[_hdr_obj->address],
                                      entry_sz - 2);
                  bit_write_RS (dat, crc);
                  LOG_TRACE ("BLOCK_HEADER entry CRC patched:"
                             " %04X\n",
                             crc);
                }
              dat->byte = saved;
            }
        }
    }
}

// The next ENDBLK from index on, as dwg_get_next_object. The last answer
// is reused for a later index, so a forward walk scans each object once.
// Start with *cache_from = (BITCODE_BL)-1.
static Dwg_Object *
preR13_next_endblk (Dwg_Data *restrict dwg, const BITCODE_BL index,
                    BITCODE_BL *restrict cache_from,
                    Dwg_Object **restrict cache_res)
{
  if (index < *cache_from || (*cache_res && (*cache_res)->index < index))
    *cache_res = dwg_get_next_object (dwg, DWG_TYPE_ENDBLK, index);
  *cache_from = index;
  return *cache_res;
}

// The last INSERT or POLYLINE before index. Only the objects since the
// previous query are scanned again, the rest is its answer.
// Start with *cache_from = 0.
static Dwg_Object *
preR13_prev_owner (Dwg_Data *restrict dwg, const BITCODE_BL index,
                   BITCODE_BL *restrict cache_from,
                   Dwg_Object **restrict cache_res)
{
  const BITCODE_BL stop = index >= *cache_from ? *cache_from : 0;
  Dwg_Object *owner = stop ? *cache_res : NULL;
  for (BITCODE_BL k = index; k > stop; k--)
    {
      if (is_insert_polyline (dwg->object[k - 1].fixedtype))
        {
          owner = &dwg->object[k - 1];
          break;
        }
    }
  *cache_from = index;
  *cache_res = owner;
  return owner;
}

// blocks might be mixed in-between normal entities. from BLOCK to ENDBLK
// extras begin with a jump, until a jump back
static BITCODE_RL
encode_preR13_entities (EntitySectionIndexR11 section, Bit_Chain *restrict dat,
                        Dwg_Data *restrict dwg, int *restrict error)
{
  BITCODE_RL numentities = 0;
  bool in_blocks = false;
  bool past_blocks = false;
  // The entities of a r13+ drawing are placed by their owner, not by their
  // position as with a pre-R13 drawing or an imported DXF.
  const bool by_owner
      = dwg->header.from_version >= R_13b1 && !(dwg->opts & DWG_OPTS_INDXF);
  // r1.x has no sections, its blocks are between the entities. From a
  // source with sections, they are written by section, see dwg_encode().
  const bool sections
      = dat->version >= R_2_20b || dwg->header.from_version >= R_2_20b;
  BITCODE_BL *order = NULL;
  BITCODE_BL num_order = dwg->num_objects;
  BITCODE_BL endblk_from = (BITCODE_BL)-1, owner_from = 0;
  Dwg_Object *endblk_res = NULL, *owner_res = NULL;
  LOG_INFO ("===========================\n"
            "%s from 0x%zx\n",
            section == ENTITIES_SECTION_INDEX ? "Entities"
            : section == BLOCKS_SECTION_INDEX ? "Blocks"
                                              : "Extras",
            dat->byte);
  if (by_owner)
    {
      if (section == EXTRAS_SECTION_INDEX)
        return 0;
      order = preR13_section_order (dwg, section, &num_order);
      if (!order)
        {
          LOG_ERROR ("Out of memory");
          *error |= DWG_ERR_OUTOFMEM;
          return 0;
        }
    }
  for (unsigned index = 0; index < num_order; index++)
    {
      Dwg_Object *obj = &dwg->object[order ? order[index] : index];
      size_t size_pos = 0UL;
      BITCODE_RC entmode = 0;
      Dwg_Object_Ref *ltype = NULL;
      BITCODE_RSd ltype_idx = 0;
      BITCODE_RC flag_r11, extra_r11;
      BITCODE_RS opts_r11;
      // skip table objects or uninitialized entities
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity)
        {
          if (obj->index && obj->fixedtype)
            LOG_HANDLE ("Skip object %s, number: %d, Fixedtype: %d, Addr: %zx "
                        "(0x%zx)\n",
                        obj->name, obj->index, obj->fixedtype, obj->address,
                        dat->byte);
          continue;
        }
      // deleted, i.e. moved to a BLOCK
      if (obj->fixedtype == DWG_TYPE_UNUSED)
        {
          LOG_TRACE (
              "Deleted entity %s, number: %d, type: %d, Addr: %zx (0x%zx)\n",
              obj->name, obj->index, obj->type, obj->address, dat->byte);
        }
      // skip the *MODEL_SPACE and *PAPER_SPACE block/endblk entities of
      // dwg_add_Document, which are not in a pre-R13 DWG. With more tables
      // since R11 they are not the first objects.
      if (obj->type == DWG_TYPE_UNUSED_r11)
        {
          LOG_HANDLE ("Unused entity %s, number: %d, Fixedtype: %d, Addr: %zx "
                      "(0x%zx)\n",
                      obj->name, obj->index, obj->fixedtype, obj->address,
                      dat->byte);
          continue;
        }
      // check if block/extras or entity member
      if (order)
        {
          if (section == BLOCKS_SECTION_INDEX
              && obj->fixedtype == DWG_TYPE_BLOCK)
            preR13_patch_block_offset (dat, dwg, obj);
        }
      else if (sections && section == ENTITIES_SECTION_INDEX)
        {
          // but belongs to a block
          if (obj->fixedtype == DWG_TYPE_BLOCK)
            {
              Dwg_Object *next_endblk = preR13_next_endblk (
                  dwg, obj->index, &endblk_from, &endblk_res);
              if (next_endblk && next_endblk->index > obj->index)
                {
                  index += (next_endblk->index - obj->index);
                  past_blocks = true;
                  LOG_TRACE ("BLOCK: advance to %d. ENDBLK: %d, we are at %d "
                             "Addr: %zx (0x%zx)\n",
                             index + 1, next_endblk->index, obj->index,
                             obj->address, dat->byte);
                  continue;
                }
              else
                {
                  LOG_TRACE ("in BLOCK\n");
                  in_blocks = true;
                }
            }
          if (obj->tio.entity->entmode == 3)
            {
              past_blocks = true;
              LOG_TRACE ("Skip %s in entities section belonging to a block, "
                         "number: %d, "
                         "type: %d, Addr: %zx (0x%zx)\n",
                         obj->name, obj->index, obj->type, obj->address,
                         dat->byte);
              continue;
            }
          // VERTEX/SEQEND children of R13+ polylines have no entmode of
          // their own (0), so they follow the entmode of their owner.
          entmode = obj->tio.entity->entmode;
          // DXF roundtrip may leave VERTEX/SEQEND children of block
          // polylines with entmode=2 (model space).  Scan backwards
          // for the owner POLYLINE/INSERT (like dxf_postprocess_SEQEND)
          // to check its entmode and redirect to the blocks section.
          if (obj->fixedtype == DWG_TYPE_VERTEX_2D
              || obj->fixedtype == DWG_TYPE_VERTEX_3D
              || obj->fixedtype == DWG_TYPE_VERTEX_MESH
              || obj->fixedtype == DWG_TYPE_VERTEX_PFACE
              || obj->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE
              || obj->fixedtype == DWG_TYPE_SEQEND)
            {
              Dwg_Object *owner = preR13_prev_owner (dwg, obj->index,
                                                     &owner_from, &owner_res);
              if (owner && owner->tio.entity)
                entmode = owner->tio.entity->entmode;
              if (owner && owner->tio.entity
                  && owner->tio.entity->entmode == 3)
                {
                  LOG_TRACE ("Skip %s in entities section, owner %s is block "
                             "entity, number: %d\n",
                             obj->name, owner->name, obj->index);
                  continue;
                }
            }
          // extras entities come after all block entities,
          // but mspace entities (entmode==2) may follow blocks in DXF
          // roundtrip
          if (past_blocks && entmode != 2)
            {
              LOG_TRACE ("Skip extras %s in entities section, "
                         "number: %d, type: %d, Addr: %zx (0x%zx)\n",
                         obj->name, obj->index, obj->type, obj->address,
                         dat->byte);
              continue;
            }
          if (in_blocks)
            {
              if (obj->fixedtype == DWG_TYPE_ENDBLK)
                {
                  LOG_TRACE ("out of BLOCK\n");
                  in_blocks = false;
                  continue;
                }
              else
                {
                  LOG_TRACE (
                      "Skip in block %s in entities section, number: %d, "
                      "type: %d, Addr: %zx (0x%zx)\n",
                      obj->name, obj->index, obj->type, obj->address,
                      dat->byte);
                  continue;
                }
            }
        }
      else if (sections && section == BLOCKS_SECTION_INDEX)
        {
          if (obj->fixedtype == DWG_TYPE_BLOCK)
            {
              Dwg_Object *next_endblk = preR13_next_endblk (
                  dwg, obj->index, &endblk_from, &endblk_res);
              if (next_endblk && obj->tio.entity && obj->tio.entity->tio.BLOCK
                  && bit_eq_T (obj->tio.entity->tio.BLOCK->name,
                               "*MODEL_SPACE"))
                {
                  // skip model_space entities
                  int adv = next_endblk->index - obj->index;
                  LOG_TRACE (
                      "Skip %d *MODEL_SPACE block entities, number: %d, "
                      "type: %d, Addr: %zx (0x%zx)\n",
                      adv, obj->index, obj->type, obj->address, dat->byte);
                  index += adv;
                  continue;
                }
              // skip empty BLOCKS, i.e. MODEL_SPACE
              if (next_endblk && next_endblk->index == obj->index + 1)
                {
                  LOG_TRACE ("Skip empty block, number: %d, "
                             "type: %d, Addr: %zx (0x%zx)\n",
                             obj->index, obj->type, obj->address, dat->byte);
                  continue;
                }
              else
                {
                  in_blocks = true;
                  preR13_patch_block_offset (dat, dwg, obj);
                }
            }
          if (obj->fixedtype == DWG_TYPE_ENDBLK)
            {
              LOG_TRACE ("in BLOCK end (ENDBLK), number: %d, "
                         "type: %d, Addr: %zx (0x%zx)\n",
                         obj->index, obj->type, obj->address, dat->byte);
              // in_blocks is still true; ENDBLK is encoded below.
            }
          else if (!in_blocks)
            {
              // Allow VERTEX/SEQEND whose POLYLINE owner has entmode=3
              // (redirected from entities section by the owner check).
              bool owner_is_block_poly = false;
              if (obj->fixedtype == DWG_TYPE_VERTEX_2D
                  || obj->fixedtype == DWG_TYPE_VERTEX_3D
                  || obj->fixedtype == DWG_TYPE_VERTEX_MESH
                  || obj->fixedtype == DWG_TYPE_VERTEX_PFACE
                  || obj->fixedtype == DWG_TYPE_VERTEX_PFACE_FACE
                  || obj->fixedtype == DWG_TYPE_SEQEND)
                {
                  Dwg_Object *owner = preR13_prev_owner (
                      dwg, obj->index, &owner_from, &owner_res);
                  if (owner && owner->tio.entity
                      && owner->tio.entity->entmode == 3)
                    owner_is_block_poly = true;
                }
              if (!owner_is_block_poly)
                {
                  LOG_TRACE ("Skip entity %s in block section, number: %d, "
                             "type: %d, Addr: %zx (0x%zx)\n",
                             obj->name, obj->index, obj->type, obj->address,
                             dat->byte);
                  continue;
                }
            }
        }
      // extras entities come after all block entities in the object list
      if (!order && section == EXTRAS_SECTION_INDEX)
        {
          // the block entities, also those with the R11 paper space flag,
          // which is no entmode 3, from the BLOCK of the blocks section
          if (obj->fixedtype == DWG_TYPE_BLOCK
              && obj->tio.entity->entmode == 3)
            in_blocks = true;
          if (in_blocks || obj->tio.entity->entmode == 3)
            {
              past_blocks = true;
              if (obj->fixedtype == DWG_TYPE_ENDBLK)
                in_blocks = false;
              continue; // skip block entities
            }
          if (!past_blocks || obj->tio.entity->entmode == 2)
            continue; // skip main/mspace entities (entmode==2 goes to
                      // ENTITIES)
        }

      // Entities from R13+ sources which have no pre-R13 equivalent
      // (LWPOLYLINE, MTEXT, ELLIPSE, SPLINE, RAY, ...) would be written with
      // a bogus type and corrupt the file. Drop them.
      if (dwg->header.from_version >= R_13b1
          && fixedtype_to_r11_type (obj->fixedtype) == DWG_TYPE_UNKNOWN_r11)
        {
          LOG_WARN ("Skip %s, number: %d, not representable in pre-R13",
                    obj->name, obj->index);
          continue;
        }
      // a 3DLINE is a LINE before r2.4
      if (obj->fixedtype == DWG_TYPE__3DLINE && dat->version < R_2_4)
        {
          *error |= upconvert_3DLINE_to_LINE (obj);
          obj->tio.entity->opts_r11 = 0; // not the z of the points
        }
      // and those which the version has not
      if (!preR13_has_entity (dwg, obj, dat->version))
        {
          LOG_WARN ("Skip %s, number: %d, not in %s", obj->name, obj->index,
                    dwg_version_type (dat->version));
          continue;
        }
      numentities++;
      obj->address = dat->byte;
      // Pre-r13 SEQEND needs begin_addr_r11 set to the owner's address
      if (dat->version < R_13b1 && obj->fixedtype == DWG_TYPE_SEQEND)
        {
          Dwg_Object *owner = preR13_seqend_owner (dwg, obj);
          if (owner && owner->address)
            {
              obj->tio.entity->tio.SEQEND->begin_addr_r11
                  = (BITCODE_RL)owner->address;
              LOG_TRACE ("SEQEND.begin_addr_r11 = 0x%x (owner %s)\n",
                         (BITCODE_RL)owner->address, owner->name);
            }
        }
      if (obj->fixedtype == DWG_TYPE_MINSERT)
        {
          int err = encode_preR13_MINSERT_to_INSERT (obj);
          if (err)
            {
              LOG_ERROR ("Out of memory");
              *error |= err;
              continue;
            }
        }
      LOG_INFO ("===========================\n"
                "Entity %s, number: %d, Addr: %" PRIuSIZE " (0x%zx)\n",
                obj->name, obj->index, obj->address, dat->byte);
      {
        // Convert modern fixedtype to R11 type for DXF-roundtrip entities
        // An int, since the deleted flag 0x80 is no enum value. A range check
        // instead of == UNUSED || == UNKNOWN: gcc 14.2 -O2 compiled that to a
        // wrong bt + cmovb, which wrote type 0 for the ENDBLK (Debian stable).
        int r11type = (int)fixedtype_to_r11_type (obj->fixedtype);
        // the deleted flag (only for decoded DWG, not for DXF/JSON import
        // where obj->type is the modern fixedtype with unrelated bit 7)
        const bool deleted = (obj->type & 0x80) && obj->type != obj->fixedtype;
        if (r11type <= DWG_TYPE_UNUSED_r11 || r11type >= DWG_TYPE_UNKNOWN_r11)
          r11type = obj->type & 0x7F; // fallback, keep as is
        PRE (R_2_20b)
        {
          // a negative RS if deleted
          bit_write_RS (dat, (BITCODE_RS)(deleted ? -r11type : r11type));
          LOG_INFO ("type: %d [RS]\n", deleted ? -r11type : r11type);
        }
        LATER_VERSIONS
        {
          if (deleted)
            r11type |= 0x80;
          bit_write_RC (dat, (BITCODE_RC)r11type);
          size_pos = dat->byte + 1; // past the flag
          LOG_INFO ("type: %d [RC]\n", (int)r11type);
        }
        if (deleted)
          LOG_INFO ("deleted\n");
      }

      // The option bits of the pre-R13 entities are not stored in a DXF
      // nor in a later DWG: compute them from the field values. A pre-R13
      // DWG has them already and is kept as is.
      SINCE (R_2_20b)
      {
        PRE (R_13b1)
        {
          const bool from_dxf = (dat->opts & DWG_OPTS_INDXF) != 0;
          const bool complete = from_dxf || dwg->header.from_version >= R_13b1;
          dwg_preR13_entity_opts (obj, dat->version, from_dxf, complete);
          if (complete)
            preR13_dwg_from_later (obj);
        }
      }

      // DXF roundtrip may leave block polylines without their VERTEX
      // children (the vertices land in the entities section instead).
      // Clear HAS_ATTRIBS so ODA does not expect VERTEX children here
      // and bail out with "Illegal entity type". Not with a r13+ drawing,
      // there they follow.
      if (!order && section == BLOCKS_SECTION_INDEX
          && (obj->fixedtype == DWG_TYPE_POLYLINE_2D
              || obj->fixedtype == DWG_TYPE_POLYLINE_3D
              || obj->fixedtype == DWG_TYPE_POLYLINE_MESH
              || obj->fixedtype == DWG_TYPE_POLYLINE_PFACE))
        {
          obj->tio.entity->flag_r11 &= ~FLAG_R11_HAS_ATTRIBS;
        }
      // The flags and the linetype of the version, only for the write: r1.x
      // has neither flags nor options, the entity handles are since R10,
      // the paper space and EED since R11. Before R11 ByLayer is the
      // default without linetype.
      flag_r11 = obj->tio.entity->flag_r11;
      opts_r11 = obj->tio.entity->opts_r11;
      extra_r11 = obj->tio.entity->extra_r11;
      PRE (R_2_20b)
      {
        obj->tio.entity->flag_r11 = 0;
        obj->tio.entity->opts_r11 = 0;
        obj->tio.entity->extra_r11 = 0;
      }
      PRE (R_10)
      {
        obj->tio.entity->flag_r11 &= ~FLAG_R11_HAS_HANDLING;
      }
      PRE (R_11)
      {
        obj->tio.entity->flag_r11 &= ~FLAG_R11_HAS_PSPACE;
        obj->tio.entity->extra_r11 = 0;
      }
      if ((obj->tio.entity->flag_r11 & FLAG_R11_HAS_LTYPE)
          && obj->tio.entity->ltype)
        {
          ltype = obj->tio.entity->ltype;
          ltype_idx = ltype->r11_idx;
          ltype->r11_idx = preR13_ltype_index (dwg, ltype);
          if (dat->version < R_11
              && ltype->r11_idx == PRER13_LTYPE_BYLAYER (dat->version))
            obj->tio.entity->flag_r11 &= ~FLAG_R11_HAS_LTYPE;
        }
      // a r1.x INSERT refers to its block by name, later by the index or
      // handle of the BLOCK_HEADER
      if (dat->version < R_2_20b && obj->fixedtype == DWG_TYPE_INSERT
          && bit_empty_T (obj->tio.entity->tio.INSERT->block_name)
          && obj->tio.entity->tio.INSERT->block_header)
        {
          Dwg_Entity_INSERT *ins = obj->tio.entity->tio.INSERT;
          char *name = dwg_handle_name (dwg, "BLOCK", ins->block_header);
          if (name)
            {
              free (ins->block_name);
              ins->block_name = bit_utf8_to_T (name);
              free (name);
            }
        }

#define CASE_ENCODE_TYPE(ty)                                                  \
  case DWG_TYPE_##ty:                                                         \
    *error |= dwg_encode_##ty (dat, obj);                                     \
    break

      switch (obj->fixedtype)
        {
          CASE_ENCODE_TYPE (LINE);
          CASE_ENCODE_TYPE (POINT);
          CASE_ENCODE_TYPE (CIRCLE);
          CASE_ENCODE_TYPE (SHAPE);
          CASE_ENCODE_TYPE (REPEAT);
          CASE_ENCODE_TYPE (ENDREP);
          CASE_ENCODE_TYPE (TEXT);
          CASE_ENCODE_TYPE (ARC);
          CASE_ENCODE_TYPE (TRACE);
          CASE_ENCODE_TYPE (LOAD); /* convert from pre r2.0 */
          CASE_ENCODE_TYPE (SOLID);
          CASE_ENCODE_TYPE (BLOCK);
          CASE_ENCODE_TYPE (ENDBLK);
          CASE_ENCODE_TYPE (INSERT);
          CASE_ENCODE_TYPE (ATTDEF);
          CASE_ENCODE_TYPE (ATTRIB);
          CASE_ENCODE_TYPE (SEQEND);
          CASE_ENCODE_TYPE (JUMP);
          CASE_ENCODE_TYPE (POLYLINE_2D);
          CASE_ENCODE_TYPE (POLYLINE_3D);
          CASE_ENCODE_TYPE (POLYLINE_PFACE);
          CASE_ENCODE_TYPE (POLYLINE_MESH);
          CASE_ENCODE_TYPE (VERTEX_2D);
          CASE_ENCODE_TYPE (VERTEX_3D);
          CASE_ENCODE_TYPE (VERTEX_MESH);
          CASE_ENCODE_TYPE (VERTEX_PFACE);
          CASE_ENCODE_TYPE (VERTEX_PFACE_FACE);
          CASE_ENCODE_TYPE (_3DLINE);
          CASE_ENCODE_TYPE (_3DFACE);
          CASE_ENCODE_TYPE (DIMENSION_ORDINATE);
          CASE_ENCODE_TYPE (DIMENSION_LINEAR);
          CASE_ENCODE_TYPE (DIMENSION_ALIGNED);
          CASE_ENCODE_TYPE (DIMENSION_ANG3PT);
          CASE_ENCODE_TYPE (DIMENSION_ANG2LN);
          CASE_ENCODE_TYPE (DIMENSION_RADIUS);
          CASE_ENCODE_TYPE (DIMENSION_DIAMETER);
          CASE_ENCODE_TYPE (VIEWPORT);
        default:
          DEBUG_HERE;
          LOG_ERROR ("Unknown object type %d", obj->type);
          break;
        }
      obj->tio.entity->flag_r11 = flag_r11;
      obj->tio.entity->opts_r11 = opts_r11;
      obj->tio.entity->extra_r11 = extra_r11;
      if (ltype)
        ltype->r11_idx = ltype_idx;

      if (in_blocks && obj->fixedtype == DWG_TYPE_ENDBLK)
        in_blocks = false;
      else if (!in_blocks && obj->fixedtype == DWG_TYPE_BLOCK)
        in_blocks = true;

      SINCE (R_2_20b)
      {
        // patchup size
        // Pre-R13 entity sizes are fixed. Still always recalculate after
        // JSON import which may have set obj->size from the source.
        size_t pos = dat->byte;
        size_t computed_size = dat->byte - obj->address;
        SINCE (R_11)
        {
          computed_size += 2; // crc16
        }
        if (computed_size > UINT16_MAX)
          {
            LOG_ERROR ("Entity size %" PRIuSIZE " exceeds RS limit (0xFFFF)",
                       computed_size);
            *error |= DWG_ERR_VALUEOUTOFBOUNDS;
            computed_size = UINT16_MAX;
          }
        obj->size = (BITCODE_RL)computed_size;
        dat->byte = size_pos;
        bit_write_RS (dat, (BITCODE_RS)obj->size);
        LOG_TRACE ("-size: %u [RS] (@%" PRIuSIZE ".%u)\n",
                   (unsigned)(BITCODE_RS)obj->size, dat->byte, dat->bit);
        dat->byte = pos;
        SINCE (R_11)
        {
          BITCODE_RS crc = bit_calc_CRC (0xC0C1, &dat->chain[obj->address],
                                         obj->size - 2);
          LOG_TRACE ("crc: %04X [RSx] from 0x%zx-0x%zx\n", crc, obj->address,
                     dat->byte);
          bit_write_RS (dat, crc);
        }
      }
    }
  free (order);
  return numentities;
}

/** dwg_encode_variable_type
 * Encode object by class name, not type. if type > 500.
 * Returns 0 on success, else some Dwg_Error.
 */
static int
dwg_encode_variable_type (Dwg_Data *restrict dwg, Bit_Chain *restrict dat,
                          Dwg_Object *restrict obj)
{
  int is_entity;
  BITCODE_BS oldtype = obj->type;
  Dwg_Class *klass = dwg_encode_get_class (dwg, obj);
  if (!klass)
    return DWG_ERR_INVALIDTYPE;
  is_entity = dwg_class_is_entity (klass);
  // check if it really was an entity
  if ((is_entity && obj->supertype == DWG_SUPERTYPE_OBJECT)
      || (!is_entity && obj->supertype == DWG_SUPERTYPE_ENTITY))
    {
      if (is_dwg_object (obj->name))
        {
          if (is_entity)
            {
              LOG_INFO ("Fixup Class %s item_class_id to %s for %s\n",
                        klass->dxfname, "OBJECT", obj->name);
              klass->item_class_id = 0x1f2;
              if (!klass->dxfname || strNE (klass->dxfname, obj->dxfname))
                {
                  free (klass->dxfname);
                  klass->dxfname = strdup (obj->dxfname);
                }
              is_entity = 0;
            }
          else
            {
              LOG_INFO ("Fixup %s.supertype to %s\n", obj->name, "OBJECT");
              obj->supertype = DWG_SUPERTYPE_OBJECT;
            }
        }
      else if (is_dwg_entity (obj->name))
        {
          if (!is_entity)
            {
              LOG_INFO ("Fixup Class %s item_class_id to %s for %s\n",
                        klass->dxfname, "ENTITY", obj->name);
              klass->item_class_id = 0x1f3;
              if (!klass->dxfname || strNE (klass->dxfname, obj->dxfname))
                {
                  free (klass->dxfname);
                  klass->dxfname = strdup (obj->dxfname);
                }
              is_entity = 1;
            }
          else
            {
              LOG_INFO ("Fixup %s.supertype to %s", obj->name, "ENTITY");
              obj->supertype = DWG_SUPERTYPE_ENTITY;
            }
        }
      else
        {
          LOG_ERROR ("Illegal Class %s is_%s item_class_id for %s",
                     klass->dxfname, is_entity ? "entity" : "object",
                     obj->name);
          return DWG_ERR_INVALIDTYPE;
        }
    }

  if (dwg->opts & DWG_OPTS_IN) // DXF or JSON import
    {
      size_t pos = bit_position (dat);
      /* Should not be triggered. Only when undef ENCODE_UNKNOWN_AS_DUMMY */
      if (is_type_unstable (obj->fixedtype)
          && (/*obj->fixedtype == DWG_TYPE_WIPEOUT || */
              obj->fixedtype == DWG_TYPE_TABLEGEOMETRY))
        {
          LOG_WARN ("Skip broken %s", obj->name); // acad crashes still
          obj->type = is_entity ? DWG_TYPE_UNKNOWN_ENT : DWG_TYPE_PLACEHOLDER;
          klass->dxfname = strdup (is_entity ? "UNKNOWN_ENT" : "UNKNOWN_OBJ");
        }
      if (oldtype != obj->type)
        {
          dat->byte = obj->address;
          dat->bit = 0;
          LOG_TRACE ("fixup Type: %d [BS] @%" PRIuSIZE "\n", obj->type,
                     obj->address);
          bit_write_BS (dat, obj->type); // fixup wrong type
          bit_set_position (dat, pos);
        }
    }

    // clang-format off
  #include "classes.inc"
  // clang-format on

  LOG_WARN ("Unknown Class %s %d %s (0x%x%s)", is_entity ? "entity" : "object",
            klass->number, klass->dxfname, klass->proxyflag,
            klass->is_zombie ? "is_zombie" : "");

#undef WARN_UNHANDLED_CLASS
#undef WARN_UNSTABLE_CLASS

  return DWG_ERR_UNHANDLEDCLASS;
}

bool
dwg_encode_unknown_bits (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  Dwg_Data *restrict dwg = obj->parent;
  if (dwg->header.version == dwg->header.from_version && obj->unknown_bits
      && obj->num_unknown_bits) // cannot calculate
    {
      int len = obj->num_unknown_bits / 8;
      const int mod = obj->num_unknown_bits % 8;
      bit_write_TF (dat, obj->unknown_bits, len);
      if (mod)
        {
          const BITCODE_TF tail = obj->unknown_bits + len;
          for (int i = 0; i < mod; i++)
            bit_write_B (dat, (tail[0] >> i) & 1);
          len++;
        }
      LOG_TRACE ("unknown_bits: %d/%u [TF]\n", len,
                 (unsigned)obj->num_unknown_bits);
      LOG_TRACE_TF (obj->unknown_bits, len);
      return true;
    }
  else
    return false;
}

/* We can re-emit the raw UNKNOWN_ENT/UNKNOWN_OBJ class blob verbatim whenever
   we still hold it (decoded from DWG or imported from JSON) and the target
   version equals the source version, so the bit layout is unchanged. */
static bool
can_emit_raw_unknown (const Dwg_Data *restrict dwg,
                      const Dwg_Object *restrict obj)
{
  return dwg->header.version == dwg->header.from_version && obj->unknown_bits
         && obj->num_unknown_bits;
}

static int
dwg_encode_raw_UNKNOWN_ENT (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  int error;
  Bit_Chain _hdl_dat = { 0 };
  Bit_Chain *hdl_dat = &_hdl_dat;
  Bit_Chain *str_dat = dat;

  LOG_INFO ("Encode entity UNKNOWN_ENT\n");
  bit_chain_init_dat (hdl_dat, 128, dat);
  error = dwg_encode_entity (obj, dat, hdl_dat, str_dat);
  if (error)
    {
      if (hdl_dat != dat && hdl_dat->chain != dat->chain)
        bit_chain_free (hdl_dat);
      return error;
    }
  if (!dwg_encode_unknown_bits (dat, obj))
    {
      if (hdl_dat != dat && hdl_dat->chain != dat->chain)
        bit_chain_free (hdl_dat);
      return DWG_ERR_UNHANDLEDCLASS;
    }
  dwg_encode_unknown_rest (dat, obj);
  if (hdl_dat != dat && hdl_dat->chain != dat->chain)
    bit_chain_free (hdl_dat);
  return 0;
}

static int
dwg_encode_raw_UNKNOWN_OBJ (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  int error;
  Bit_Chain _hdl_dat = { 0 };
  Bit_Chain *hdl_dat = &_hdl_dat;
  Bit_Chain *str_dat = dat;

  LOG_INFO ("Encode object UNKNOWN_OBJ\n");
  bit_chain_init_dat (hdl_dat, 128, dat);
  error = dwg_encode_object (obj, dat, hdl_dat, str_dat);
  if (error)
    {
      if (hdl_dat != dat && hdl_dat->chain != dat->chain)
        bit_chain_free (hdl_dat);
      return error;
    }
  if (!dwg_encode_unknown_bits (dat, obj))
    {
      if (hdl_dat != dat && hdl_dat->chain != dat->chain)
        bit_chain_free (hdl_dat);
      return DWG_ERR_UNHANDLEDCLASS;
    }
  dwg_encode_unknown_rest (dat, obj);
  if (hdl_dat != dat && hdl_dat->chain != dat->chain)
    bit_chain_free (hdl_dat);
  return 0;
}

int
dwg_encode_add_object (Dwg_Object *restrict obj, Bit_Chain *restrict dat,
                       size_t address)
{
  int error = 0;
  size_t end_address = address + obj->size;
  size_t old_handlestream_size_bytes = 0;
  Dwg_Data *dwg = obj->parent;
  // also the unstable classes, which keep and re-emit their raw unknown_bits
  const bool raw_unknown = can_emit_raw_unknown (dwg, obj);
  BITCODE_BL raw_handlestream_size = 0;

  PRE (R_2004)
  {
    if (!address)
      return DWG_ERR_INVALIDDWG;
    assert (address);
  }
  dat->byte = address;
  dat->bit = 0;

  LOG_INFO ("Object number: %lu", (unsigned long)obj->index);
  if (obj->size > DWG_MAX_OBJSIZE)
    {
      LOG_ERROR ("Object size %u overflow, skipped", obj->size);
      // limit the size (oss-fuzz #41021)
      obj->size = 0;
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  if (!dwg_supports_obj (dwg, obj))
    {
      if (dwg->header.version < R_13b1)
        {
          LOG_ERROR ("\nObject %s unsupported, skipped", obj->name);
          return 0;
        }
      else
        {
          LOG_WARN ("\nObject %s unsupported", obj->name);
        }
    }
  // Grow when there is NOT already enough room; the condition was
  // inverted before, leaving the buffer undersized on this path.
  if (dat->byte + obj->size >= dat->size)
    bit_chain_alloc_size (dat, obj->size);

  // First write an approximate size here.
  // Then calculate size from the fields. Either <0x7fff or more.
  // Patch it afterwards and check old<>new size if enough space allocated.
  bit_write_MS (dat, obj->size);
  obj->address = dat->byte;
  PRE (R_2010b)
  {
    bit_write_BS (dat, obj->type);
    LOG_INFO (", Size: " FORMAT_MS " [MS], Type: " FORMAT_BS
              " [BS], Address: %" PRIuSIZE "\n",
              obj->size, obj->type, obj->address);
    // r2007 has the bitsize in the object. Do not trust the one of the
    // source, it is recalculated in START_HANDLE_STREAM and patched.
    if (dat->version >= R_2007 && !raw_unknown)
      {
        obj->bitsize = 0;
        obj->hdlpos = 0;
      }
  }
  LATER_VERSIONS
  {
    if (!obj->handlestream_size && obj->bitsize)
      obj->handlestream_size = obj->size * 8 - obj->bitsize;
    if (raw_unknown)
      raw_handlestream_size = obj->handlestream_size;
    old_handlestream_size_bytes = bit_umc_size (obj->handlestream_size);
    bit_write_UMC (dat, obj->handlestream_size);
    obj->address = dat->byte;
    bit_write_BOT (dat, obj->type);
    LOG_INFO (", Size: " FORMAT_MS " [MS], Hdlsize: " FORMAT_UMC
              " [UMC], Type: %d [BOT], Address: %" PRIuSIZE "\n",
              obj->size, obj->handlestream_size, obj->type, obj->address);
    // clear stale bitsize and handlestream_size from JSON/DXF import,
    // will be recalculated in START_HANDLE_STREAM and the fixup
    obj->bitsize = 0;
    obj->handlestream_size = 0;
  }

  /* Write the specific type to dat */
  switch (obj->fixedtype)
    {
    case DWG_TYPE_TEXT:
      error = dwg_encode_TEXT (dat, obj);
      break;
    case DWG_TYPE_ATTRIB:
      error = dwg_encode_ATTRIB (dat, obj);
      break;
    case DWG_TYPE_ATTDEF:
      error = dwg_encode_ATTDEF (dat, obj);
      break;
    case DWG_TYPE_BLOCK:
      error = dwg_encode_BLOCK (dat, obj);
      break;
    case DWG_TYPE_ENDBLK:
      error = dwg_encode_ENDBLK (dat, obj);
      break;
    case DWG_TYPE_SEQEND:
      error = dwg_encode_SEQEND (dat, obj);
      break;
    case DWG_TYPE_INSERT:
      error = dwg_encode_INSERT (dat, obj);
      break;
    case DWG_TYPE_MINSERT:
      error = dwg_encode_MINSERT (dat, obj);
      break;
    case DWG_TYPE_VERTEX_2D:
      error = dwg_encode_VERTEX_2D (dat, obj);
      break;
    case DWG_TYPE_VERTEX_3D:
      error = dwg_encode_VERTEX_3D (dat, obj);
      break;
    case DWG_TYPE_VERTEX_MESH:
      error = dwg_encode_VERTEX_MESH (dat, obj);
      break;
    case DWG_TYPE_VERTEX_PFACE:
      error = dwg_encode_VERTEX_PFACE (dat, obj);
      break;
    case DWG_TYPE_VERTEX_PFACE_FACE:
      error = dwg_encode_VERTEX_PFACE_FACE (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_2D:
      error = dwg_encode_POLYLINE_2D (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_3D:
      error = dwg_encode_POLYLINE_3D (dat, obj);
      break;
    case DWG_TYPE_ARC:
      error = dwg_encode_ARC (dat, obj);
      break;
    case DWG_TYPE_CIRCLE:
      error = dwg_encode_CIRCLE (dat, obj);
      break;
    case DWG_TYPE_LINE:
      error = dwg_encode_LINE (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_ORDINATE:
      error = dwg_encode_DIMENSION_ORDINATE (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_LINEAR:
      error = dwg_encode_DIMENSION_LINEAR (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_ALIGNED:
      error = dwg_encode_DIMENSION_ALIGNED (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_ANG3PT:
      error = dwg_encode_DIMENSION_ANG3PT (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_ANG2LN:
      error = dwg_encode_DIMENSION_ANG2LN (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_RADIUS:
      error = dwg_encode_DIMENSION_RADIUS (dat, obj);
      break;
    case DWG_TYPE_DIMENSION_DIAMETER:
      error = dwg_encode_DIMENSION_DIAMETER (dat, obj);
      break;
    case DWG_TYPE_POINT:
      error = dwg_encode_POINT (dat, obj);
      break;
    case DWG_TYPE__3DFACE:
      error = dwg_encode__3DFACE (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_PFACE:
      error = dwg_encode_POLYLINE_PFACE (dat, obj);
      break;
    case DWG_TYPE_POLYLINE_MESH:
      error = dwg_encode_POLYLINE_MESH (dat, obj);
      break;
    case DWG_TYPE_SOLID:
      error = dwg_encode_SOLID (dat, obj);
      break;
    case DWG_TYPE_TRACE:
      error = dwg_encode_TRACE (dat, obj);
      break;
    case DWG_TYPE_SHAPE:
      error = dwg_encode_SHAPE (dat, obj);
      break;
    case DWG_TYPE_VIEWPORT:
      error = dwg_encode_VIEWPORT (dat, obj);
      break;
    case DWG_TYPE_ELLIPSE:
      error = dwg_encode_ELLIPSE (dat, obj);
      break;
    case DWG_TYPE_SPLINE:
      error = dwg_encode_SPLINE (dat, obj);
      break;
    case DWG_TYPE_REGION:
#ifndef DEBUG_CLASSES
      // disable_3DSOLID_materials (obj);
#endif
      error = dwg_encode_REGION (dat, obj);
      break;
    case DWG_TYPE__3DSOLID:
#ifndef DEBUG_CLASSES
      // disable_3DSOLID_materials (obj);
#endif
      error = dwg_encode__3DSOLID (dat, obj);
      break;
    case DWG_TYPE_BODY:
#ifndef DEBUG_CLASSES
      // disable_3DSOLID_materials (obj);
#endif
      error = dwg_encode_BODY (dat, obj);
      break;
    case DWG_TYPE_RAY:
      error = dwg_encode_RAY (dat, obj);
      break;
    case DWG_TYPE_XLINE:
      error = dwg_encode_XLINE (dat, obj);
      break;
    case DWG_TYPE_DICTIONARY:
      error = dwg_encode_DICTIONARY (dat, obj);
      break;
    case DWG_TYPE_MTEXT:
      error = dwg_encode_MTEXT (dat, obj);
      break;
    case DWG_TYPE_LEADER:
      error = dwg_encode_LEADER (dat, obj);
      break;
    case DWG_TYPE_TOLERANCE:
      error = dwg_encode_TOLERANCE (dat, obj);
      break;
    case DWG_TYPE_MLINE:
      error = dwg_encode_MLINE (dat, obj);
      break;
    case DWG_TYPE_BLOCK_CONTROL:
      error = dwg_encode_BLOCK_CONTROL (dat, obj);
      break;
    case DWG_TYPE_BLOCK_HEADER:
      error = dwg_encode_BLOCK_HEADER (dat, obj);
      break;
    case DWG_TYPE_LAYER_CONTROL:
      error = dwg_encode_LAYER_CONTROL (dat, obj);
      break;
    case DWG_TYPE_LAYER:
      error = dwg_encode_LAYER (dat, obj);
      break;
    case DWG_TYPE_STYLE_CONTROL:
      error = dwg_encode_STYLE_CONTROL (dat, obj);
      break;
    case DWG_TYPE_STYLE:
      error = dwg_encode_STYLE (dat, obj);
      break;
    case DWG_TYPE_LTYPE_CONTROL:
      error = dwg_encode_LTYPE_CONTROL (dat, obj);
      break;
    case DWG_TYPE_LTYPE:
      error = dwg_encode_LTYPE (dat, obj);
      break;
    case DWG_TYPE_VIEW_CONTROL:
      error = dwg_encode_VIEW_CONTROL (dat, obj);
      break;
    case DWG_TYPE_VIEW:
      error = dwg_encode_VIEW (dat, obj);
      break;
    case DWG_TYPE_UCS_CONTROL:
      error = dwg_encode_UCS_CONTROL (dat, obj);
      break;
    case DWG_TYPE_UCS:
      error = dwg_encode_UCS (dat, obj);
      break;
    case DWG_TYPE_VPORT_CONTROL:
      error = dwg_encode_VPORT_CONTROL (dat, obj);
      break;
    case DWG_TYPE_VPORT:
      error = dwg_encode_VPORT (dat, obj);
      break;
    case DWG_TYPE_APPID_CONTROL:
      error = dwg_encode_APPID_CONTROL (dat, obj);
      break;
    case DWG_TYPE_APPID:
      error = dwg_encode_APPID (dat, obj);
      break;
    case DWG_TYPE_DIMSTYLE_CONTROL:
      error = dwg_encode_DIMSTYLE_CONTROL (dat, obj);
      break;
    case DWG_TYPE_DIMSTYLE:
      error = dwg_encode_DIMSTYLE (dat, obj);
      break;
    case DWG_TYPE_VX_CONTROL:
      error = dwg_encode_VX_CONTROL (dat, obj);
      break;
    case DWG_TYPE_VX_TABLE_RECORD:
      error = dwg_encode_VX_TABLE_RECORD (dat, obj);
      break;
    case DWG_TYPE_GROUP:
      error = dwg_encode_GROUP (dat, obj);
      break;
    case DWG_TYPE_MATERIAL:
      error = dwg_encode_MATERIAL (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_MLINESTYLE:
      if (dat->version >= R_2018 && dat->from_version < R_2018)
        dwg_upgrade_MLINESTYLE (dwg, obj->tio.object->tio.MLINESTYLE);
      else if (dat->version < R_2018 && dat->from_version > R_2018)
        dwg_downgrade_MLINESTYLE (obj->tio.object->tio.MLINESTYLE);
      error = dwg_encode_MLINESTYLE (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_OLE2FRAME:
      error = dwg_encode_OLE2FRAME (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_DUMMY:
      error = dwg_encode_DUMMY (dat, obj);
      break;
    case DWG_TYPE_LONG_TRANSACTION:
      error = dwg_encode_LONG_TRANSACTION (dat, obj);
      break;
    case DWG_TYPE_LWPOLYLINE:
      error = dwg_encode_LWPOLYLINE (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_HATCH:
      error = dwg_encode_HATCH (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_XRECORD:
      error = dwg_encode_XRECORD (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_PLACEHOLDER:
      error = dwg_encode_PLACEHOLDER (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_OLEFRAME:
      error = dwg_encode_OLEFRAME (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_VBA_PROJECT:
      // LOG_ERROR ("Unhandled Object VBA_PROJECT. Has its own AcDb::VBAProject
      // section");
      error = dwg_encode_VBA_PROJECT (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_LAYOUT:
      error |= dwg_encode_LAYOUT (dat, obj);
      (void)dwg_encode_get_class (dwg, obj);
      break;
    case DWG_TYPE_PROXY_ENTITY:
      {
        // the graphics are written as the common preview: set it from the
        // proxy_graphics, e.g. from JSON
        Dwg_Object_Entity *ent = obj->tio.entity;
        Dwg_Entity_PROXY_ENTITY *proxy = ent->tio.PROXY_ENTITY;
        if (proxy && proxy->proxy_graphics && proxy->proxy_graphics_size
            && !ent->preview_size)
          {
            ent->preview = (BITCODE_TF)malloc (proxy->proxy_graphics_size);
            if (ent->preview)
              {
                memcpy (ent->preview, proxy->proxy_graphics,
                        proxy->proxy_graphics_size);
                ent->preview_size = proxy->proxy_graphics_size;
                ent->preview_exists = 1;
              }
          }
      }
      error = dwg_encode_PROXY_ENTITY (dat, obj);
      break;
    case DWG_TYPE_PROXY_OBJECT:
      error = dwg_encode_PROXY_OBJECT (dat, obj);
      break;
    case DWG_TYPE_UNKNOWN_ENT:
      if (can_emit_raw_unknown (dwg, obj))
        error = dwg_encode_raw_UNKNOWN_ENT (dat, obj);
      else
        error = DWG_ERR_UNHANDLEDCLASS;
      break;
    case DWG_TYPE_UNKNOWN_OBJ:
      if (can_emit_raw_unknown (dwg, obj))
        error = dwg_encode_raw_UNKNOWN_OBJ (dat, obj);
      else
        error = DWG_ERR_UNHANDLEDCLASS;
      break;
    /*
    case DWG_TYPE_REPEAT:
      error = dwg_encode_REPEAT (dat, obj);
      break;
    case DWG_TYPE_ENDREP:
      error = dwg_encode_ENDREP (dat, obj);
      break;
    case DWG_TYPE__3DLINE:
      error = dwg_encode__3DLINE (dat, obj);
      break;
    */
    default:
#ifndef DEBUG_CLASSES
      // if (dwg && dwg_dynapi_entity_field (obj->name, "num_materials"))
      //  disable_3DSOLID_materials (obj);
#endif
      if (dwg && obj->type == dwg->layout_type
          && obj->fixedtype == DWG_TYPE_LAYOUT)
        {
          error = dwg_encode_LAYOUT (dat, obj);
          (void)dwg_encode_get_class (dwg, obj);
        }
      else if (dwg != NULL
               && (error = dwg_encode_variable_type (dwg, dat, obj))
                      & DWG_ERR_UNHANDLEDCLASS)
        {
          // by the object's struct, not by its class
          const int is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;

          assert (address);
          dat->byte = address; // restart and write into the UNKNOWN_OBJ object
          dat->bit = 0;

          bit_write_MS (dat, obj->size); // unknown blobs have a known size
          if (dat->version >= R_2010)
            {
              bit_write_UMC (dat, obj->handlestream_size);
              bit_write_BOT (dat, obj->type);
            }
          else
            bit_write_BS (dat, obj->type);

          // from json and dwg can write to these. from dxf not.
          if (is_entity)
            {
              if (obj->bitsize
                  && dwg->header.version == dwg->header.from_version)
                obj->was_bitsize_set = 1;
              error = dwg_encode_UNKNOWN_ENT (dat, obj);
            }
          else
            {
              // skip START_OBJECT_HANDLE_STREAM (see DWG_OBJECT_END)
              // unknown_bits already includes that.
              if (!obj->hdlpos)
                {
                  if (obj->bitsize)
                    {
                      obj->hdlpos = (obj->address * 8) + obj->bitsize;
                      if (dwg->header.version == dwg->header.from_version)
                        obj->was_bitsize_set = 1;
                    }
                  else
                    obj->hdlpos = (obj->address * 8) + obj->num_unknown_bits;
                }
              error = dwg_encode_UNKNOWN_OBJ (dat, obj);
            }
        }
    }
  /* The raw tail contains its original handle stream, but the rewritten
     common data can change the object size. */
  if (raw_unknown && dat->version >= R_2010)
    {
      obj->handlestream_size = raw_handlestream_size;
      obj->was_bitsize_set = 1;
    }

  /* ADD/DXF/JSON/RW across versions: patchup size and bitsize */
  /* Across versions size+bitsize must be recalculated.
     Sizes are unreliable when changing versions. */
  if (!obj->size || dwg->header.from_version != dwg->header.version
      || obj->was_bitsize_set)
    {
      size_t pos = bit_position (dat);
      BITCODE_RL old_size = obj->size;
      if (dwg->header.version < R_2004 || obj->index)
        {
          if (!address)
            return DWG_ERR_INVALIDDWG;
          assert (address);
        }
      if (dat->byte > obj->address)
        {
          // The size and CRC fields are not included in the obj->size
          obj->size = (dat->byte - obj->address) & 0xFFFFFFFF;
          if (dat->bit)
            obj->size++;
        }
      if (raw_unknown && dat->version >= R_2010
          && raw_handlestream_size <= obj->size * 8)
        obj->bitsize = obj->size * 8 - raw_handlestream_size;
      while (dat->byte >= dat->size)
        bit_chain_alloc (dat);
      // assert (obj->bitsize); // on errors
      if (!obj->bitsize
          || (dwg->header.from_version != dwg->header.version
              // and not calculated from HANDLE_STREAM or via unknown_bits
              // already
              && !obj->was_bitsize_set))
        {
          LOG_TRACE ("-bitsize calc from address (no handle) @%" PRIuSIZE
                     ".%u\n",
                     dat->byte - obj->address, dat->bit);
          obj->bitsize = (pos - (obj->address * 8)) & 0xFFFFFFFF;
        }
      bit_set_position (dat, address * 8);
      if (obj->size > UINT32_C (0x7fff) && old_size <= UINT32_C (0x7fff))
        {
          // FIXME with overlarge sizes >0x7fff memmove dat right by 2, one
          // more CRC RS added.
          LOG_INFO (
              "overlarge MS size %lu > 0x7fff (was %lu) @%" PRIuSIZE "\n",
              (unsigned long)obj->size, (unsigned long)old_size, dat->byte);
          // MS size, handlestream size, type, then obj->size data bytes
          {
            const size_t len = (obj->address - dat->byte) + obj->size;
            if (dat->byte + len + 5 > dat->size)
              bit_chain_alloc_size (dat, (dat->byte + len + 5) - dat->size);
            memmove (&dat->chain[dat->byte + 2], &dat->chain[dat->byte], len);
          }
          // obj->size += 2;
          // obj->bitsize += 16;
          obj->address += 2;
          obj->bitsize_pos += 16;
          pos += 16;
        }
      if (obj->size <= UINT32_C (0x7fff) && old_size > UINT32_C (0x7fff))
        {
          // with old overlarge sizes >0x7fff memmove dat left by 2, one RS
          // removed.
          LOG_INFO ("was overlarge MS size %lu => %lu @%" PRIuSIZE "\n",
                    (unsigned long)old_size, (unsigned long)obj->size,
                    dat->byte);
          {
            const size_t len = (obj->address - dat->byte) + obj->size - 2;
            if (dat->byte + len + 7 > dat->size)
              bit_chain_alloc_size (dat, (dat->byte + len + 7) - dat->size);
            memmove (&dat->chain[dat->byte], &dat->chain[dat->byte + 2], len);
          }
          // obj->size -= 2;
          // obj->bitsize -= 16;
          obj->address -= 2;
          obj->bitsize_pos -= 16;
          pos -= 16;
        }
      bit_write_MS (dat, obj->size);
      LOG_TRACE ("-size: %u [MS] @%" PRIuSIZE "\n", obj->size, address);
      SINCE (R_2010b)
      {
        size_t new_handlestream_size_bytes;

        if (!obj->handlestream_size && obj->bitsize)
          obj->handlestream_size = (obj->size * 8) - obj->bitsize;
        new_handlestream_size_bytes = bit_umc_size (obj->handlestream_size);
        if (new_handlestream_size_bytes != old_handlestream_size_bytes)
          {
            long delta = (long)new_handlestream_size_bytes
                         - (long)old_handlestream_size_bytes;
            size_t bot_address = dat->byte + old_handlestream_size_bytes;
            size_t new_bot_address = delta > 0 ? bot_address + (size_t)delta
                                               : bot_address - (size_t)-delta;
            size_t obj_end = (pos + 7) / 8;
            size_t move_size
                = obj_end > bot_address ? obj_end - bot_address : 0;

            LOG_TRACE ("-handlestream_size width: %" PRIuSIZE " => %" PRIuSIZE
                       " @%" PRIuSIZE "\n",
                       old_handlestream_size_bytes,
                       new_handlestream_size_bytes, dat->byte);
            if (delta > 0 && obj_end + (size_t)delta > dat->size)
              bit_chain_alloc_size (dat,
                                    (obj_end + (size_t)delta) - dat->size);
            if (move_size)
              memmove (&dat->chain[new_bot_address], &dat->chain[bot_address],
                       move_size);
            if (delta > 0)
              {
                obj->address += (size_t)delta;
                pos += (size_t)delta * 8;
              }
            else
              {
                obj->address -= (size_t)-delta;
                pos -= (size_t)-delta * 8;
              }
            old_handlestream_size_bytes = new_handlestream_size_bytes;
          }
        bit_write_UMC (dat, obj->handlestream_size);
        obj->address = dat->byte;
        LOG_TRACE ("-handlestream_size: " FORMAT_UMC " [UMC]\n",
                   obj->handlestream_size);
      }
      VERSIONS (R_13b1, R_2007)
      {
        if (obj->bitsize_pos && obj->bitsize)
          {
            bit_set_position (dat, obj->bitsize_pos);
            bit_write_RL (dat, obj->bitsize);
            LOG_TRACE ("-bitsize: %u [RL] @%" PRIuSIZE ".%u\n", obj->bitsize,
                       obj->bitsize_pos / 8, (unsigned)obj->bitsize_pos % 8);
          }
      }
      bit_set_position (dat, pos);
    }

  /* Now 0 padding bits until next byte, and then a RS CRC */
  if (dat->bit)
    LOG_TRACE ("padding: +%d [*B]\n", 8 - dat->bit);
  while (dat->bit)
    bit_write_B (dat, 0);
  end_address = obj->address + obj->size;
  if (end_address != dat->byte)
    {
      if (obj->size)
        {
          LOG_ERROR ("Wrong object size: %" PRIuSIZE " + %u = %" PRIuSIZE
                     " != %" PRIuSIZE ": %ld off",
                     address, obj->size, end_address, dat->byte,
                     (long)(end_address - dat->byte));
          // dat->byte = end_address;
        }
    }
  assert (!dat->bit);
  bit_write_CRC (dat, address, 0xC0C1);
  return error;
}

int
dwg_encode_unknown_rest (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  if (obj->num_unknown_rest && obj->unknown_rest)
    {
      unsigned len = obj->num_unknown_rest / 8;
      const int mod = obj->num_unknown_rest % 8;
      bit_write_TF (dat, obj->unknown_rest, len);
      if (mod)
        {
          const BITCODE_TF tail = obj->unknown_rest + len;
          for (int i = 0; i < mod; i++)
            bit_write_B (dat, (tail[0] >> i) & 1);
          len++;
        }
      LOG_TRACE ("unknown_rest: %u/%u [TF]\n", len,
                 (unsigned)obj->num_unknown_rest);
      LOG_TRACE_TF (obj->unknown_rest, len);
    }
  return 0;
}

/** writes the data part, if there's no raw.
 */
static int
dwg_encode_eed_data (Bit_Chain *restrict dat, Dwg_Eed_Data *restrict data,
                     const int i)
{
  size_t pos = bit_position (dat);
  size_t size;
  if (dat->byte + 24 >= dat->size)
    bit_chain_alloc_size (dat, 24);
  bit_write_RC (dat, data->code);
  LOG_TRACE ("EED[%d] code: %d [RC] ", i, data->code);
  switch (data->code)
    {
    case 0:
      {
        PRE (R_13b1)
        {
          // TU only if from r2007+ DWG, not JSON, DXF
          BITCODE_RS length = data->u.eed_0.is_tu ? data->u.eed_0.length
                                                  : data->u.eed_0_r2007.length;
          char *s;
          if (length + 1 + dat->byte >= dat->size)
            bit_chain_alloc_size (dat, length + 1);
          if (length > 255)
            {
              LOG_ERROR ("eed: overlong string %d stripped", (int)length);
              length = 255;
            }
          if (data->u.eed_0.is_tu)
            {
              char *dest = bit_embed_TU_size (
                  (BITCODE_RS *)&data->u.eed_0_r2007.string, length);
              s = dest;
            }
          else
            {
              s = (char *)data->u.eed_0.string;
            }
          bit_write_RC (dat, length & 0xff);
          bit_write_TF (dat, (unsigned char *)s, length);
          LOG_TRACE ("string: len=" FORMAT_RC " [RC] \"%s\" [TF]",
                     (BITCODE_RC)(length & 0xff), s);
          if (data->u.eed_0.is_tu)
            free (s);
        }
        VERSIONS (R_13b1, R_2004)
        {
          // only if from r2007+ DWG, not JSON, DXF
          if (data->u.eed_0.is_tu)
            {
              BITCODE_RS length = data->u.eed_0_r2007.length;
              BITCODE_RS *s = (BITCODE_RS *)&data->u.eed_0_r2007.string;
              char *dest;
              if (length > 255)
                {
                  LOG_ERROR ("eed: overlong string %d stripped", (int)length);
                  length = 255;
                }
              dest = bit_embed_TU_size (s, length);
              if (!dest)
                return DWG_ERR_OUTOFMEM;
              // the length of the converted string, not of the UTF-16
              length = (BITCODE_RS)strlen (dest);
              if (length > 255)
                length = 255;
              if (length + 5 + dat->byte >= dat->size)
                bit_chain_alloc_size (dat, (length + 5 + dat->byte) - dat->size
                                               + 1);
              bit_write_RC (dat, length);
              bit_write_RS_BE (dat, dat->codepage);
              bit_write_TF (dat, (unsigned char *)dest, length);
              LOG_TRACE ("string: len=" FORMAT_RS " [RC] cp=" FORMAT_RS
                         " [RS_BE] \"%s\" [TF]",
                         length, dat->codepage, dest);
              free (dest);
            }
          else
            {
              if (!*data->u.eed_0.string)
                data->u.eed_0.length = 0;
              if (data->u.eed_0.length + 5 + dat->byte >= dat->size)
                bit_chain_alloc_size (dat, data->u.eed_0.length + 5);
              bit_write_RC (dat, data->u.eed_0.length);
              bit_write_RS_BE (dat, data->u.eed_0.codepage);
              bit_write_TF (dat, (BITCODE_TF)data->u.eed_0.string,
                            data->u.eed_0.length);
              LOG_TRACE ("string: len=" FORMAT_RS " [RC] cp=" FORMAT_RS
                         " [RS_BE] \"%s\" [TF]",
                         data->u.eed_0.length, data->u.eed_0.codepage,
                         data->u.eed_0.string);
            }
        }
        SINCE (R_2007)
        {
          // from ASCII DWG or JSON, DXF
          if (!data->u.eed_0.is_tu)
            {
              BITCODE_RS length = data->u.eed_0.length;
              // the string is in its own codepage, not always UTF-8
              char *str = data->u.eed_0.string;
              char *u8 = bit_TF_contains_high (str, strlen (str))
                             ? bit_TV_to_utf8 (str, data->u.eed_0.codepage)
                             : str;
              BITCODE_TU dest = bit_utf8_to_TU (u8 ? u8 : str, 0);
              if (u8 && u8 != str)
                free (u8);
              LOG_TRACE ("wstring: len=%d [RS] \"%s\" [TU]", (int)length,
                         data->u.eed_0.string);
              // Guard against fuzzer input with embedded NULs where
              // strlen(string) < length, and \U+ escapes which
              // bit_utf8_to_TU expands to fewer chars.  Clamp to the
              // actual converted length.
              {
                size_t tu_len = bit_wcs2len (dest);
                if (length > tu_len)
                  length = (BITCODE_RS)tu_len;
              }
              if ((length * 2) + 5 + dat->byte >= dat->size)
                bit_chain_alloc_size (dat, (length * 2) + 5);
              bit_write_RS (dat, length);
              for (int j = 0; j < length; j++)
                bit_write_RS (dat, dest[j]);
              // data->u.eed_0_r2007.length = length;
              free (dest);
            }
          else
            {
              BITCODE_RS length = data->u.eed_0_r2007.length;
              BITCODE_RS *s = (BITCODE_RS *)&data->u.eed_0_r2007.string;
              if ((length * 2) + 5 + dat->byte >= dat->size)
                bit_chain_alloc_size (dat, (length * 2) + 5);
              bit_write_RS (dat, length);
              for (int j = 0; j < length; j++)
                {
                  // the packed string member is not 2-byte aligned
                  BITCODE_RS c;
                  memcpy (&c, &s[j], sizeof (c));
                  bit_write_RS (dat, c);
                }
#ifdef _WIN32
              LOG_TRACE ("wstring: len=%d [RS] \"" FORMAT_TU "\" [TU]",
                         (int)data->u.eed_0_r2007.length,
                         data->u.eed_0_r2007.string);
#else
              if (DWG_LOGLEVEL >= DWG_LOGLEVEL_TRACE)
                {
                  char *u8 = bit_TU_to_utf8_len (data->u.eed_0_r2007.string,
                                                 data->u.eed_0_r2007.length);
                  LOG_TRACE ("wstring: len=%d [RS] \"%s\" [TU]",
                             (int)data->u.eed_0_r2007.length, u8);
                  free (u8);
                }
#endif
            }
        }
      }
      break;
    case 1:
      bit_write_RS (dat, data->u.eed_1.appid_index);
      LOG_TRACE ("appid_index: " FORMAT_RS " [RS]", data->u.eed_1.appid_index);
      break;
    case 2:
      bit_write_RC (dat, data->u.eed_2.close);
      if (data->u.eed_2.close)
        {
          LOG_TRACE ("close: " FORMAT_RC " [RC]", data->u.eed_2.close);
        }
      else
        {
          LOG_TRACE ("open: " FORMAT_RC " [RC]", data->u.eed_2.close);
        }
      break;
    case 3:
      PRE (R_13b1)
      {
        bit_write_RS (dat, (BITCODE_RS)data->u.eed_3.layer);
        LOG_TRACE ("layer: " FORMAT_RS " [RS]",
                   (BITCODE_RS)data->u.eed_3.layer);
      }
      LATER_VERSIONS
      {
        bit_write_RLL_BE (dat, data->u.eed_3.layer);
        LOG_TRACE ("layer: " FORMAT_HV " [RLL_BE]", data->u.eed_3.layer);
      }
      break;
    case 4:
      if (data->u.eed_4.length + 1 + dat->byte >= dat->size)
        bit_chain_alloc_size (dat, data->u.eed_4.length + 1);
      bit_write_RC (dat, data->u.eed_4.length);
      bit_write_TF (dat, (BITCODE_TF)data->u.eed_4.data, data->u.eed_4.length);
      LOG_TRACE ("binary: ");
      LOG_TRACE_TF (data->u.eed_4.data, data->u.eed_4.length);
      break;
    case 5:
      bit_write_RLL_BE (dat, data->u.eed_5.entity);
      LOG_TRACE ("entity: " FORMAT_HV " [RLL_BE]", data->u.eed_5.entity);
      break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
      bit_write_RD (dat, data->u.eed_10.point.x);
      bit_write_RD (dat, data->u.eed_10.point.y);
      bit_write_RD (dat, data->u.eed_10.point.z);
      LOG_TRACE ("3dpoint: (%f, %f, %f) [3RD]", data->u.eed_10.point.x,
                 data->u.eed_10.point.y, data->u.eed_10.point.z);
      break;
    case 40:
    case 41:
    case 42:
      bit_write_RD (dat, data->u.eed_40.real);
      LOG_TRACE ("real: %f [RD]", data->u.eed_40.real);
      break;
    case 70:
      bit_write_RS (dat, data->u.eed_70.rs);
      LOG_TRACE ("short: " FORMAT_RS " [RS]", data->u.eed_70.rs);
      break;
    case 71:
      bit_write_RL (dat, data->u.eed_71.rl);
      LOG_TRACE ("long: " FORMAT_RL " [RL]", data->u.eed_71.rl);
      break;
    default:
      dat->byte--;
      LOG_ERROR ("unknown EED code %d", data->code);
    }
  size = bit_position (dat) - pos;
  return (size % 8) ? (int)(size / 8) + 1 : (int)(size / 8);
}

#define dat_flush(orig, dat) bit_copy_chain (orig, dat)

/** Either writes the raw part.
    Only members with size have raw and a handle.
    Otherwise (indxf) defer to dwg_encode_eed_data.
    On does_cross_unicode_datversion skip raw, and recalc the sizes.
    TODO downconvert: strip eed and HAS_EED flag for versions which cannot do
   EED.
 */
static int
dwg_encode_eed (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  // size_t off = obj->address;
  // unsigned dat_size = 0;
  Dwg_Handle *last_handle = NULL;
  Bit_Chain dat1 = { 0 };
  int i, num_eed = obj->tio.object->num_eed;
  BITCODE_BS size = 0;
  BITCODE_RS last_size = 0;
  size_t new_size = 0; // may exceed the 16-bit size field, see below
  int did_raw = 0;
  int need_recalc = does_cross_unicode_datversion (dat);

  bit_chain_init_dat (&dat1, 1024, dat);

  // Skip DICTIONARY AE3 AcDsRecords/AcDsSchemas 1070 . 2, wrong ACIS version
  if (dat->opts & DWG_OPTS_INDXF && dat->version < R_2007
      && obj->fixedtype == DWG_TYPE_DICTIONARY && num_eed == 1)
    {
      Dwg_Eed *eed = &obj->tio.object->eed[0];
      if (eed->handle.value == 0x12 && eed->data->code == 70
          && eed->data->u.eed_70.rs > 1)
        {
          LOG_TRACE ("skip AcDs DICTIONARY EED to use ACIS ver 2\n");
          num_eed = 0;
        }
    }

  for (i = 0; i < num_eed; i++)
    {
      Dwg_Eed *eed = &obj->tio.object->eed[i];
      if (eed->size) // start of a new EED appid section
        {
          size = eed->size;
          if (eed->raw && !need_recalc)
            {
              did_raw = 1;
              if (dat->version > R_12)
                {
                  bit_write_BS (dat, size);
                  LOG_TRACE ("EED[%d] size: " FORMAT_BS " [BS]", i, size);
                  LOG_POS
                  bit_write_H (dat, &eed->handle);
                  LOG_TRACE ("EED[%d] handle: " FORMAT_H " [H]", i,
                             ARGS_H (eed->handle));
                  LOG_POS
                }
              else
                {
                  bit_write_RS (dat, size);
                  LOG_TRACE ("EED[%d] size: " FORMAT_RS " [RS]", i, size);
                  LOG_POS
                }
              LOG_TRACE ("EED[%d] raw [TF %d]\n", i, size);
              bit_write_TF (dat, eed->raw, size);
              LOG_TRACE_TF (eed->raw, size);
              new_size = 0;
            }
          // indxf
          else if (eed->data)
            {
              did_raw = 0;
              if (new_size) // flush old
                {

// FIXME DXF import of ACAD EED crashes (GH #244)
// on BLOCK_HEADER with 0 . "DesignCenter Data"
#define EED_ALLOWED                                                           \
  !(dat->opts & DWG_OPTS_INDXF) || !last_handle || last_handle->value != 0x12 \
      || obj->fixedtype != DWG_TYPE_BLOCK_HEADER

                  // The size field is 16-bit: skip an overlong section
                  // instead of writing a wrapped size before all its data.
                  if (new_size > 0xFFFF)
                    {
                      LOG_WARN ("skip overlong EED[%d] size %" PRIuSIZE,
                                last_size, new_size);
                      bit_set_position (&dat1, 0);
                    }
                  else if (EED_ALLOWED)
                    {
                      // not eed->size: this is the first of the next group
                      if (dat->version <= R_12)
                        {
                          bit_write_RS (dat, (BITCODE_RS)new_size);
                          LOG_TRACE ("EED[%d] size: %d [RS]", last_size,
                                     (int)new_size);
                        }
                      else
                        {
                          bit_write_BS (dat, (BITCODE_BS)new_size);
                          LOG_TRACE ("EED[%d] size: %d [BS]", last_size,
                                     (int)new_size);
                          LOG_POS;
                          bit_write_H (dat, last_handle);
                          if (last_handle)
                            LOG_TRACE ("EED[%d] handle: " FORMAT_H " [H]",
                                       last_size, ARGS_H (*last_handle));
                        }
                      LOG_POS;
                      LOG_TRACE ("flush eed_data %" PRIuSIZE ".%d\n",
                                 dat1.byte, dat1.bit);
                      dat_flush (dat, &dat1);
                    }
                  else
                    {
                      LOG_WARN ("skip EED[%d] handle: " FORMAT_H
                                " [H] for DesignCenter Data",
                                last_size, ARGS_H (*last_handle));
                      LOG_POS;
                      dat1.byte = 0;
                    }
                  new_size = 0;
                }
              new_size = dwg_encode_eed_data (&dat1, eed->data, i);
              LOG_POS;
            }
          last_size = i;
          last_handle = &eed->handle;
        }
      // and if not already written by the previous raw (this has size=0)
      else if (!did_raw && eed->data)
        {
          new_size += dwg_encode_eed_data (&dat1, eed->data, i);
          LOG_POS;
        }
    }
  if (new_size && last_handle) // flush remaining rest
    {
      if (new_size > 0xFFFF)
        {
          LOG_WARN ("skip overlong EED[%d] size %" PRIuSIZE, last_size,
                    new_size);
          bit_set_position (&dat1, 0);
        }
      // FIXME HACK, see above
      else if (EED_ALLOWED)
        {
          if (dat->version <= R_12)
            {
              bit_write_RS (dat, (BITCODE_RS)new_size);
              LOG_TRACE ("EED[%d] size: %d [RS]", last_size, (int)new_size);
              LOG_POS;
            }
          else
            {
              bit_write_BS (dat, (BITCODE_BS)new_size);
              LOG_TRACE ("EED[%d] size: %d [BS]", last_size, (int)new_size);
              LOG_POS;
              bit_write_H (dat, last_handle);
              LOG_TRACE ("EED[%d] handle: " FORMAT_H " [H]", last_size,
                         ARGS_H (*last_handle));
              LOG_POS;
            }
          last_handle = NULL;
        }
      else
        {
          LOG_TRACE ("skip EED[%d] handle: " FORMAT_H
                     " [H] for DesignCenter Data",
                     last_size, ARGS_H (*last_handle));
          LOG_POS;
          dat1.byte = 0;
        }
    }
  if (dat1.byte)
    LOG_TRACE ("flush eed_data %" PRIuSIZE ".%d\n", dat1.byte, dat1.bit);
  dat_flush (dat, &dat1);
  if (dat->version > R_12)
    {
      bit_write_BS (dat, 0);
      if (i)
        LOG_TRACE ("EED[%d] size: 0 [BS] (end)\n", i);
    }
  LOG_TRACE ("num_eed: %d\n", num_eed);
  bit_chain_free (&dat1);
  return 0;
}

/* The first common part of every entity.

   The last common part is common_entity_handle_data.spec
   which is read from the hdl stream.
   See DWG_SUPERTYPE_ENTITY in dwg_encode().
 */
int
dwg_encode_entity (Dwg_Object *restrict obj, Bit_Chain *dat,
                   Bit_Chain *restrict hdl_dat, Bit_Chain *str_dat)
{
  int error = 0;
  Dwg_Object_Entity *_ent = obj->tio.entity;
  Dwg_Object_Entity *_obj = _ent;
  Dwg_Data *dwg = _ent->dwg;

  if (!obj || !dat || !_ent)
    return DWG_ERR_INVALIDDWG;

  hdl_dat->from_version = dat->from_version;
  hdl_dat->version = dat->version;
  hdl_dat->opts = dat->opts;

  SINCE (R_2007)
  {
    // Only copy dat to str_dat if str_dat is the same buffer (pre-split).
    // With split streams, str_dat has its own allocated chain.
    if (str_dat->chain == dat->chain)
      *str_dat = *dat;
  }
  VERSIONS (R_2000, R_2007)
  {
    obj->bitsize_pos = bit_position (dat);
    bit_write_RL (dat, obj->bitsize);
    LOG_TRACE ("bitsize: %u [RL] (@%" PRIuSIZE ".%" PRIuSIZE ")\n",
               obj->bitsize, obj->bitsize_pos / 8, obj->bitsize_pos % 8);
  }
  obj->was_bitsize_set = 0;
  if (obj->bitsize)
    {
      obj->hdlpos = (obj->address * 8) + obj->bitsize;
    }
  SINCE (R_2007)
  {
    // The handle stream offset, i.e. end of the object, right after
    // the has_strings bit.
    SINCE (R_2010b)
    {
      if (obj->bitsize)
        {
          obj->hdlpos += 8;
          // LOG_HANDLE ("(bitsize: " FORMAT_RL ", ", obj->bitsize);
          LOG_HANDLE ("hdlpos: %" PRIuSIZE "\n", obj->hdlpos);
        }
    }
    // and set the string stream (restricted to size).
    // skip during encode when bitsize is not yet known.
    if (obj->bitsize && str_dat != dat && str_dat->chain == dat->chain)
      error |= obj_string_stream (dat, obj, str_dat);
  }

  SINCE (R_13b1)
  {
    bit_write_H (dat, &obj->handle);
    LOG_TRACE ("handle: " FORMAT_H " [H 5]", ARGS_H (obj->handle));
    LOG_INSANE (" @%" PRIuSIZE ".%u", dat->byte - obj->address, dat->bit);
    LOG_TRACE ("\n");

    error |= dwg_encode_eed (dat, obj);
  }

  // if (error & (DWG_ERR_INVALIDTYPE|DWG_ERR_VALUEOUTOFBOUNDS))
  //   return error;

  // clang-format off
  #include "common_entity_data.spec"
  // clang-format on

  return error;
}

int
dwg_encode_common_entity_handle_data (Bit_Chain *dat, Bit_Chain *hdl_dat,
                                      Dwg_Object *restrict obj)
{
  Dwg_Object_Entity *_ent;
  // Dwg_Data *dwg = obj->parent;
  Dwg_Object_Entity *_obj;
  BITCODE_BL vcount;
  int error = 0;
  _ent = obj->tio.entity;
  _obj = _ent;

  // clang-format off
  #include "common_entity_handle_data.spec"
  // clang-format on

  return error;
}

static int
encode_preR13_header_variables (Bit_Chain *dat, Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *_obj = &dwg->header_vars;
  Dwg_Object *obj = NULL;
  Bit_Chain *hdl_dat = dat;
  int error = 0;

  // Fix corrupted HANDSEED from EED data with bogus 64-bit handles
  if (_obj->HANDSEED && _obj->HANDSEED->absolute_ref > 0xFFFFFFFF)
    {
      BITCODE_RLL seed = 0;
      for (unsigned i = 0; i < dwg->num_object_refs; i++)
        {
          Dwg_Object_Ref *ref = dwg->object_ref[i];
          if (ref->absolute_ref > seed && ref->absolute_ref <= 0xFFFFFFFF)
            seed = ref->absolute_ref;
        }
      _obj->HANDSEED->absolute_ref = seed + 1;
      LOG_TRACE ("Fix pre-R13 HANDSEED -> " FORMAT_HV "\n",
                 _obj->HANDSEED->absolute_ref);
    }

    // clang-format off
  #include "header_variables_r11.spec"
  // clang-format on

  return error;
}

void
dwg_encode_handleref (Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                      Dwg_Data *restrict dwg, Dwg_Object_Ref *restrict ref)
{
  // this function should receive a Object_Ref without an abs_ref, calculate it
  // and return a Dwg_Handle. This should be a higher level function not sure
  // if the prototype is correct
  assert (obj);
}

/**
 * code:
 *  TYPEDOBJHANDLE:
 *   2 Soft owner
 *   3 Hard owner
 *   4 Soft pointer
 *   5 Hard pointer
 *  OFFSETOBJHANDLE for soft owners or pointers:
 *   6 ref + 1
 *   8 ref - 1
 *   a ref + offset
 *   c ref - offset
 */
void
dwg_encode_handleref_with_code (Bit_Chain *hdl_dat, Dwg_Object *restrict obj,
                                Dwg_Data *restrict dwg,
                                Dwg_Object_Ref *restrict ref,
                                unsigned int code)
{
  if (!ref || !obj)
    return;
  dwg_encode_handleref (hdl_dat, obj, dwg, ref);
  if (ref->absolute_ref == 0 && ref->handleref.code != code)
    {
      /*
       * With TYPEDOBJHANDLE 2-5 the code indicates the type of ownership.
       * With OFFSETOBJHANDLE >5 the handle is stored as an offset from some
       * other handle.
       */
      switch (ref->handleref.code)
        {
        case 0x06:
          ref->absolute_ref = (obj->handle.value + 1);
          break;
        case 0x08:
          ref->absolute_ref = (obj->handle.value - 1);
          break;
        case 0x0A:
          ref->absolute_ref = (obj->handle.value + ref->handleref.value);
          break;
        case 0x0C:
          ref->absolute_ref = (obj->handle.value - ref->handleref.value);
          break;
        case 2:
        case 3:
        case 4:
        case 5:
          ref->absolute_ref = ref->handleref.value;
          break;
        case 0: // ignore (ANYCODE)
          ref->absolute_ref = ref->handleref.value;
          break;
        default:
          LOG_WARN ("Invalid handle pointer code %d", ref->handleref.code);
          break;
        }
    }
}

/* The first common part of every object.

   There is no COMMON_ENTITY_DATA for objects, handles are deferred and flushed
   later. See DWG_SUPERTYPE_OBJECT in dwg_encode().
*/
int
dwg_encode_object (Dwg_Object *restrict obj, Bit_Chain *dat,
                   Bit_Chain *restrict hdl_dat, Bit_Chain *str_dat)
{
  int error = 0;
  // BITCODE_BL vcount;

  hdl_dat->from_version = dat->from_version;
  hdl_dat->version = dat->version;
  hdl_dat->opts = dat->opts;

  {
    Dwg_Object *_obj = obj;
    VERSIONS (R_2000, R_2007)
    {
      obj->bitsize_pos = bit_position (dat);
      FIELD_RL (bitsize, 0);
    }
    obj->was_bitsize_set = 0;
    if (obj->bitsize)
      // the handle stream offset
      obj->hdlpos = (obj->address * 8) + obj->bitsize;
    SINCE (R_2007)
    {
      if (obj->bitsize && str_dat != dat && str_dat->chain == dat->chain)
        obj_string_stream (dat, obj, str_dat);
    }
    if (!_obj || !obj->tio.object)
      return DWG_ERR_INVALIDDWG;

    SINCE (R_13b1)
    {
      bit_write_H (dat, &obj->handle);
      LOG_TRACE ("handle: " FORMAT_H " [H 5]\n", ARGS_H (obj->handle));
      error |= dwg_encode_eed (dat, obj);
    }
    VERSIONS (R_13b1, R_14)
    {
      obj->bitsize_pos = bit_position (dat);
      FIELD_RL (bitsize, 0);
    }
  }

  SINCE (R_13b1)
  {
    Dwg_Object_Object *_obj = obj->tio.object;
    FIELD_BL (num_reactors, 0);
    SINCE (R_2004)
    {
      FIELD_B (is_xdic_missing, 0);
    }
    SINCE (R_2013b)
    {
      FIELD_B (has_ds_data, 0);
    } // AcDs DATA
  }
  return error;
}

AFL_GCC_TOOBIG
static int
dwg_encode_header_variables (Bit_Chain *dat, Bit_Chain *hdl_dat,
                             Bit_Chain *str_dat, Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *_obj = &dwg->header_vars;
  Dwg_Object *obj = NULL;
  Dwg_Version_Type old_from = dat->from_version;
  BITCODE_H last_hdl;
  BITCODE_RLL seed = 0;

  if (!_obj->HANDSEED) // minimal or broken DXF
    {
      dwg->opts |= DWG_OPTS_MINIMAL;
      dat->from_version = (Dwg_Version_Type)((int)dat->version - 1);
      LOG_TRACE ("encode from minimal DXF\n");
      _obj->HANDSEED = (Dwg_Object_Ref *)calloc (1, sizeof (Dwg_Object_Ref));
    }
  // check the object map and all objects for the next available handle
  last_hdl = dwg->num_object_refs ? dwg->object_ref[dwg->num_object_refs - 1]
                                  : NULL;
  if (last_hdl || dwg->num_objects)
    {
      BITCODE_RLL max = 0;
      seed = _obj->HANDSEED->absolute_ref;
      LOG_TRACE ("compute HANDSEED: version=%d, seed=" FORMAT_HV "\n",
                 (int)dat->version, seed);
      if (dat->version <= R_12 && seed > 0xFFFFFFFF)
        seed = 0;
      for (unsigned i = 0; i < dwg->num_object_refs; i++)
        {
          Dwg_Object_Ref *ref = dwg->object_ref[i];
          // ignore corrupted handles (e.g. from EED data), and the seed
          if (ref == _obj->HANDSEED
              || (dat->version <= R_12 && ref->absolute_ref > 0xFFFFFFFF))
            continue;
          if (ref->absolute_ref > max)
            max = ref->absolute_ref;
        }
      // also objects without any incoming reference
      for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
        {
          BITCODE_RLL h = dwg->object[i].handle.value;
          if (dat->version <= R_12 && h > 0xFFFFFFFF)
            continue;
          if (h > max)
            max = h;
        }
      // never decrease a seed already above all handles
      if (seed <= max)
        seed = max + 1;
      _obj->HANDSEED->absolute_ref = seed;
      LOG_TRACE ("-> " FORMAT_HV "\n", seed);
    }
  else
    _obj->HANDSEED->absolute_ref = 0x72E;
  // the header writes the handleref, keep it in sync
  {
    BITCODE_RLL v = _obj->HANDSEED->absolute_ref;
    BITCODE_RC size = 0;
    while (v)
      {
        size++;
        v >>= 8;
      }
    _obj->HANDSEED->handleref.code = 0;
    _obj->HANDSEED->handleref.size = size;
    _obj->HANDSEED->handleref.value = _obj->HANDSEED->absolute_ref;
  }

  // clang-format off
  #include "header_variables.spec"
  // clang-format on

  dat->from_version = old_from;
  return 0;
}
AFL_GCC_POP

int
dwg_encode_xdata (Bit_Chain *restrict dat, Dwg_Object_XRECORD *restrict _obj,
                  unsigned xdata_size)
{
  Dwg_Resbuf *rbuf = _obj->xdata;
  enum RESBUF_VALUE_TYPE type;
  int error = 0;
  int i;
  unsigned j = 0;
  size_t start = dat->byte, end = start + xdata_size;
  Dwg_Data *dwg = _obj->parent->dwg;
  Dwg_Object *obj = &dwg->object[_obj->parent->objid];

  // BITCODE_BL num_xdata = _obj->num_xdata;
  if (dat->opts
      & DWG_OPTS_IN) // loosen the overflow checks on dxf/json imports
    end += xdata_size;
  // the strings change their size between TV and TU: a TV char becomes 2
  // bytes, a TU char up to 7 (\U+XXXX)
  else if ((dat->from_version >= R_2007) != (dat->version >= R_2007))
    end += 3 * (size_t)xdata_size;

  while (rbuf)
    {
      bit_write_RS (dat, rbuf->type);
      LOG_INSANE ("xdata[%u] type: " FORMAT_RS " [RS] @%" PRIuSIZE ".%u\n", j,
                  rbuf->type, dat->byte - obj->address, dat->bit);
      type = dwg_resbuf_value_type (rbuf->type);
      switch (type)
        {
        case DWG_VT_STRING:
          PRE (R_2007)
          {
            if (dat->byte + 3 + rbuf->value.str.size > end)
              break;
            // from TU DWG only
            if (rbuf->value.str.size && rbuf->value.str.is_tu)
              {
                char *news = bit_embed_TU_size (rbuf->value.str.u.wdata,
                                                rbuf->value.str.size);
                // corrupted input may claim a size without a payload
                unsigned len = news ? (unsigned)strlen (news) : 0;
                if (!news && rbuf->value.str.size)
                  LOG_ERROR ("Empty xdata string of size %u",
                             (unsigned)rbuf->value.str.size);
                bit_write_RS (dat, len & 0xFFFF);
                bit_write_RC (dat, rbuf->value.str.codepage);
                if (rbuf->value.str.u.data)
                  bit_write_TF (dat, (BITCODE_TF)news, len);
                else
                  bit_write_TF (dat, (BITCODE_TF) "", 0);
                LOG_TRACE ("xdata[%u]: \"%s\" [TF %u %d]", j,
                           rbuf->value.str.u.data, len, rbuf->type);
                free (news);
              }
            else
              {
                // do we need to convert UTF-8 to codepage?
                if (rbuf->value.str.size > 0 && rbuf->value.str.u.data
                    && dat->opts & DWG_OPTS_INJSON)
                  {
                    // the RS size * 2 might overflow
                    size_t destlen = (size_t)rbuf->value.str.size * 2 + 1;
                    char *dest = (char *)malloc (destlen);
                    while (dest
                           && !bit_utf8_to_TV (
                               dest, (BITCODE_TF)rbuf->value.str.u.data,
                               destlen, rbuf->value.str.size, 0,
                               rbuf->value.str.codepage))
                      {
                        char *tmp = NULL;
                        destlen *= 2;
                        if (destlen <= 0x100000)
                          tmp = (char *)realloc (dest, destlen);
                        if (!tmp)
                          free (dest);
                        dest = tmp;
                      }
                    destlen = dest ? strlen (dest) : 0;
                    if (destlen > 0xFFFF)
                      destlen = 0xFFFF;
                    bit_write_RS (dat, (BITCODE_RS)destlen);
                    bit_write_RC (dat, rbuf->value.str.codepage);
                    if (dest)
                      bit_write_TF (dat, (BITCODE_TF)dest, destlen);
                    free (dest);
                  }
                else
                  {
                    bit_write_RS (dat, rbuf->value.str.size);
                    bit_write_RC (dat, rbuf->value.str.codepage);
                    if (rbuf->value.str.u.data)
                      bit_write_TF (dat, (BITCODE_TF)rbuf->value.str.u.data,
                                    rbuf->value.str.size);
                    else
                      bit_write_TF (dat, (BITCODE_TF) "", 0);
                  }
                LOG_TRACE ("xdata[%u]: \"%s\" [TF %d %d]", j,
                           rbuf->value.str.u.data, rbuf->value.str.size,
                           rbuf->type);
              }
            LOG_POS;
          }
          LATER_VERSIONS
          {
            if (dat->byte + 2 + (2 * rbuf->value.str.size) > end)
              break;
            if (rbuf->value.str.size && !rbuf->value.str.is_tu)
              {
                // TODO: same len when converted to TU? normally yes
                BITCODE_RS size = rbuf->value.str.size;
                BITCODE_TU news;
                // corrupted/fuzzed input may claim a size without a payload
                if (!rbuf->value.str.u.data)
                  {
                    LOG_ERROR ("Empty xdata string of size %u",
                               (unsigned)size);
                    size = 0;
                  }
                news
                    = size ? bit_utf8_to_TU (rbuf->value.str.u.data, 0) : NULL;
                // Guard against fuzzer input with embedded NULs, and
                // \U+ escapes expanded to fewer chars
                if (rbuf->value.str.u.data)
                  {
                    size_t tu_len = bit_wcs2len (news);
                    if (size > tu_len)
                      size = (BITCODE_RS)tu_len;
                  }
                bit_write_RS (dat, size);
                for (i = 0; i < size; i++)
                  bit_write_RS (dat, news[i]);
                LOG_TRACE_TU ("xdata", news, rbuf->type);
                free (news);
              }
            else
              {
                // corrupted/fuzzed input may claim a size without a payload
                if (!rbuf->value.str.u.wdata && rbuf->value.str.size)
                  {
                    LOG_ERROR ("Empty xdata string of size %u",
                               (unsigned)rbuf->value.str.size);
                    bit_write_RS (dat, 0);
                  }
                else
                  {
                    bit_write_RS (dat, rbuf->value.str.size);
                    for (i = 0; i < rbuf->value.str.size; i++)
                      bit_write_RS (dat, rbuf->value.str.u.wdata[i]);
                  }
                // an empty string from a pre-R2007 import is a TV
                if (rbuf->value.str.is_tu)
                  {
                    LOG_TRACE_TU ("xdata", rbuf->value.str.u.wdata,
                                  rbuf->type);
                  }
                else
                  {
                    LOG_TRACE ("xdata: \"%s\" [TV %d]\n",
                               rbuf->value.str.u.data, rbuf->type);
                  }
              }
            LOG_POS;
          }
          break;
        case DWG_VT_REAL:
          if (dat->byte + 8 > end)
            break;
          bit_write_RD (dat, rbuf->value.dbl);
          LOG_TRACE ("xdata[%u]: %f [RD %d]", j, rbuf->value.dbl, rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_BOOL:
        case DWG_VT_INT8:
          bit_write_RC (dat, rbuf->value.i8);
          LOG_TRACE ("xdata[%u]: %d [RC %d]", j, (int)rbuf->value.i8,
                     rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_INT16:
          if (dat->byte + 2 > end)
            break;
          bit_write_RS (dat, rbuf->value.i16);
          LOG_TRACE ("xdata[%u]: " FORMAT_RLd " [RSd %d]", j, rbuf->value.i16,
                     rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_INT32:
          if (dat->byte + 4 > end)
            break;
          bit_write_RL (dat, rbuf->value.i32);
          LOG_TRACE ("xdata[%d]: " FORMAT_RLd " [RLd %d]", j, rbuf->value.i32,
                     rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_INT64:
          if (dat->byte + 8 > end)
            break;
          bit_write_RLL (dat, rbuf->value.i64);
          LOG_TRACE ("xdata[%u]: " FORMAT_RLLd " [RLLd %d]", j,
                     rbuf->value.i64, rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_POINT3D:
          if (dat->byte + 24 > end)
            break;
          bit_write_RD (dat, rbuf->value.pt[0]);
          bit_write_RD (dat, rbuf->value.pt[1]);
          bit_write_RD (dat, rbuf->value.pt[2]);
          LOG_TRACE ("xdata[%u]: (%f,%f,%f) [3RD %d]", j, rbuf->value.pt[0],
                     rbuf->value.pt[1], rbuf->value.pt[2], rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_BINARY:
          if (dat->byte + rbuf->value.str.size > end)
            break;
          // 128 is a tradeoff, which of both data is wrong or right.
          if (!rbuf->value.str.u.data && rbuf->value.str.size > 128)
            {
              LOG_ERROR ("Empty xdata string. Write size %u as 0",
                         (unsigned)rbuf->value.str.size);
              bit_write_RC (dat, 0);
            }
          else
            bit_write_RC (dat, rbuf->value.str.size);
          if (rbuf->value.str.size)
            bit_write_TF (dat, (BITCODE_TF)rbuf->value.str.u.data,
                          rbuf->value.str.size);
          LOG_TRACE ("xdata[%u]: [TF %d %d] ", j, rbuf->value.str.size,
                     rbuf->type);
          LOG_TRACE_TF (rbuf->value.str.u.data, rbuf->value.str.size);
          LOG_POS;
          break;
        case DWG_VT_HANDLE:
        case DWG_VT_OBJECTID:
          if (dat->byte + 8 > end)
            break;
          bit_write_RLL (dat, rbuf->value.absref);
          LOG_TRACE ("xdata[%u]: " FORMAT_HV " [H %d]", j, rbuf->value.absref,
                     rbuf->type);
          LOG_POS;
          break;
        case DWG_VT_INVALID:
        default:
          LOG_ERROR ("Invalid group code in xdata: %d", rbuf->type);
          error = DWG_ERR_INVALIDEED;
          break;
        }
      rbuf = rbuf->nextrb;
      j++;
      if (j >= _obj->num_xdata)
        break;
      if (dat->byte >= end)
        {
          LOG_WARN ("xdata overflow %u", xdata_size);
          break;
        }
    }
  if (_obj->xdata_size != ((dat->byte - start) & 0xFFFFFFFF))
    {
      if (dat->opts & DWG_OPTS_IN) // imprecise xdata_size: calculate
        {
          _obj->xdata_size = (dat->byte - start) & 0xFFFFFFFF;
          LOG_TRACE ("-xdata_size: " FORMAT_BL " (calculated)\n",
                     _obj->xdata_size);
          return error;
        }
      else
        {
          LOG_WARN ("xdata Written %" PRIuSIZE ", expected " FORMAT_BL,
                    dat->byte - start, _obj->xdata_size);
          _obj->xdata_size = (dat->byte - start) & 0xFFFFFFFF;
          return error ? error : 1;
        }
    }
  return 0;
}

// when updating TEXT/ATTDEF/ATTRIB to R_2000
void
dwg_set_dataflags (Dwg_Object *obj)
{
  if (obj->fixedtype == DWG_TYPE_TEXT)
    {
      Dwg_Entity_TEXT *_obj = obj->tio.entity->tio.TEXT;

      // clang-format off
#define _SET_DATAFLAGS                                                        \
  _obj->dataflags = 0xff;                                                     \
  if (_obj->elevation != 0.0)                                                 \
    _obj->dataflags &= ~1;                                                    \
  /* a non-left alignment places the text by its alignment point, even        \
     when it equals the insertion point (as DXF writers that do not           \
     compute the left baseline point write it): left out, it reads back       \
     as 0,0 and the text jumps to the origin */                               \
  if (_obj->alignment_pt.x != _obj->ins_pt.x                                  \
      || _obj->alignment_pt.y != _obj->ins_pt.y                               \
      || _obj->horiz_alignment != 0 || _obj->vert_alignment != 0)             \
    _obj->dataflags &= ~2;                                                    \
  if (_obj->oblique_angle != 0.0)                                             \
    _obj->dataflags &= ~4;                                                    \
  if (_obj->rotation != 0.0)                                                  \
    _obj->dataflags &= ~8;                                                    \
  if (_obj->width_factor != 1.0)                                              \
    _obj->dataflags &= ~0x10;                                                 \
  if (_obj->generation != 0)                                                  \
    _obj->dataflags &= ~0x20;                                                 \
  if (_obj->horiz_alignment != 0)                                             \
    _obj->dataflags &= ~0x40;                                                 \
  if (_obj->vert_alignment != 0)                                              \
    _obj->dataflags &= ~0x80
      // clang-format on

      _SET_DATAFLAGS;
    }
  else if (obj->fixedtype == DWG_TYPE_ATTRIB)
    {
      Dwg_Entity_ATTRIB *_obj = obj->tio.entity->tio.ATTRIB;
      _SET_DATAFLAGS;
    }
  else if (obj->fixedtype == DWG_TYPE_ATTDEF)
    {
      Dwg_Entity_ATTDEF *_obj = obj->tio.entity->tio.ATTDEF;
      _SET_DATAFLAGS;
    }
#undef _SET_DATAFLAGS
}

/* Dispatch to the impl on the type dynamically */
int
dwg_encode_subent (Bit_Chain *dat, Bit_Chain *hdl_dat, Bit_Chain *str_dat,
                   Dwg_Object *restrict obj)
{

#undef DWG_ENTITY
#undef DWG_OBJECT
#define DISPATCH_TYPE(ENT, TOKEN)                                             \
  case DWG_TYPE_##TOKEN:                                                      \
    return dwg_encode_##TOKEN##_impl (dat, hdl_dat, str_dat,                  \
                                      obj->tio.ENT->tio.TOKEN);
#define DWG_ENTITY(name) DISPATCH_TYPE (entity, name)
#define DWG_OBJECT(name) DISPATCH_TYPE (object, name)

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

#undef DWG_ENTITY
#undef DWG_OBJECT

  return DWG_ERR_UNHANDLEDCLASS;
}

#undef IS_ENCODER
