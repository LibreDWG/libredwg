/* -*- c -*- */
/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2026 Free Software Foundation, Inc.                        */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * aec.c: the AEC classes, Architecture (ADT, ACA).
 * The structs are in dwg-aec.h, the specification in aec.spec.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 *
 * This has the macros for aec.spec, for all actions, and is included as
 * dwg2.spec by decode2.c, encode2.c, free.c, print.c, out_json.c,
 * out_dxf.c and out_dxfb.c. With a shared libredwg these sources are also
 * compiled with AEC_PLUGIN, to the aec plugin: the shared library
 * libredwg-aec, which libredwg loads with the first AEC object, see
 * plugin.c. The static libredwg has the AEC classes built in, via
 * dwg2.spec.
 */

// clang-format off

#include "spec.h"

/* Start of the AEC classes */
/*==========================================================================*/
/* AEC: Architecture (ADT, ACA) objects and entities.

   An AecDb object writes a version, its implementation object (AecImp...)
   and an optional extension array. Every class level then adds its own
   version and fields, the base class first. Owned sub-objects are
   polymorphic: they start with the registered imp class id, or the class
   name.

   The layouts are from the ODA Architecture modules, which write version
   80 (0x50). Older versions are read where the ODA reader shows them, else
   the object stays incomplete.
   The class ids, layouts, names and DXF codes are from the dwgOutFieldsEx,
   dwgInFieldsEx, dxfOutFields and accessor methods of these modules.
 */


/* the last read class version, as AECDbDwgFiler::adtVersion() */
static BITCODE_BS aec_version = 0;
/* the registered class id of the innermost owned object */
static BITCODE_BS aec_leaf_class = 0;
#ifdef IS_DECODER
static unsigned aec_depth = 0;
#  define AEC_MAX_DEPTH 64
#  define AEC_RESET_DEPTH aec_depth = 0
#else
#  define AEC_RESET_DEPTH
#endif

/* The aecc classes extend the owned implementation objects with their
   classes: aecc.c, which is then included after this, with AEC_WITH_AECC. */
#ifdef AEC_WITH_AECC
#  ifdef IS_DECODER
static Dwg_AEC_Type aecc_type_of_classid (const BITCODE_BS classid);
static Dwg_AEC_Type aecc_type_of_name (const char *name);
static size_t aecc_sizeof (const Dwg_AEC_Type type);
#  endif
static int DWG_PRIVATE_N (ACTION, AECC_ImpObj) (
    Dwg_AEC_ImpObj *restrict _obj, Bit_Chain *dat, Bit_Chain *hdl_dat,
    Bit_Chain *str_dat, Dwg_Object *restrict obj);
#  define AEC_EXT_TYPE_OF_CLASSID(id) aecc_type_of_classid (id)
#  define AEC_EXT_TYPE_OF_NAME(name) aecc_type_of_name (name)
#  define AEC_EXT_SIZEOF(type) aecc_sizeof (type)
#  define AEC_EXT_DISPATCH                                                    \
    error |= DWG_PRIVATE_N (ACTION, AECC_ImpObj) (_obj, dat, hdl_dat,         \
                                                  str_dat, (Dwg_Object *)obj)
#else
#  define AEC_EXT_TYPE_OF_CLASSID(id) DWG_AEC_TYPE_NONE
#  define AEC_EXT_TYPE_OF_NAME(name) DWG_AEC_TYPE_NONE
#  define AEC_EXT_SIZEOF(type) 0
#  define AEC_EXT_DISPATCH
#endif

#define DWG_AEC_DECL(name)                                                    \
  static int DWG_PRIVATE_N (ACTION, name) (                                   \
      Dwg_##name *restrict _obj, Bit_Chain *dat, Bit_Chain *hdl_dat,          \
      Bit_Chain *str_dat, Dwg_Object *restrict obj)
#define DWG_AEC_CLASS(name)                                                   \
  DWG_AEC_DECL (name)                                                         \
  {                                                                           \
    BITCODE_BL vcount = 0;                                                    \
    Dwg_Data *dwg = obj->parent;                                              \
    int error = 0;                                                            \
    (void)vcount;                                                             \
    (void)dwg;
#define DWG_AEC_CLASS_END                                                     \
    return error;                                                             \
  }

/* Only the decoder stops at the first unknown part. The object is then
   kept incomplete. */
#ifdef IS_DECODER
#  define AEC_CHECK                                                           \
    if (error & (DWG_ERR_UNHANDLEDCLASS | DWG_ERR_VALUEOUTOFBOUNDS)           \
        || error >= DWG_ERR_CRITICAL)                                         \
      return error
#  define AEC_UNSUPPORTED(cls, reason)                                        \
    LOG_WARN ("Unsupported AEC class " #cls ": " reason);                     \
    return error | DWG_ERR_UNHANDLEDCLASS
#  define AEC_VERSION(cls, minver)                                            \
    FIELD_BS (version, 170);                                                  \
    aec_version = _obj->version;                                              \
    if (_obj->version < minver || _obj->version > 80)                         \
      {                                                                       \
        LOG_WARN ("Unsupported AEC class " #cls " version %u",                \
                  (unsigned)_obj->version);                                   \
        return error | DWG_ERR_UNHANDLEDCLASS;                                \
      }
#else
#  define AEC_CHECK
#  define AEC_UNSUPPORTED(cls, reason)
#  define AEC_VERSION(cls, minver)                                            \
    FIELD_BS (version, 170);                                                  \
    aec_version = _obj->version
#endif

#ifdef IS_JSON
#  define AEC_ARRAY(name)                                                     \
    KEY (name);                                                               \
    ARRAY
#  define AEC_ENDARRAY ENDARRAY
#  define AEC_ITEM FIRSTPREFIX HASH
#  define AEC_ENDITEM ENDHASH
#else
#  define AEC_ARRAY(name)
#  define AEC_ENDARRAY
#  define AEC_ITEM
#  define AEC_ENDITEM
#endif

/* a handle in the data stream, as OdDbDwgFiler::rdDbHandle */
#define AEC_DBHANDLE(name, dxf)                                               \
  {                                                                           \
    Bit_Chain *_hdl_dat = hdl_dat;                                            \
    hdl_dat = dat;                                                            \
    FIELD_HANDLE (name, ANYCODE, dxf);                                        \
    hdl_dat = _hdl_dat;                                                       \
  }

/* a null id */
#define AEC_ISNULL(hdl) (!(hdl) || !(hdl)->absolute_ref)

/* A condition on a string is kept as flag, for its dependent fields. The
   encoder sets it again, as the importers do not keep it. */
#if defined(IS_DECODER) || defined(IS_ENCODER)
static bool
aec_streq (const BITCODE_T str, const char *text)
{
  if (!str)
    return !*text;
  return bit_eq_T (str, text);
}
#  define AEC_STR_FLAG(flag, str) _obj->flag = !bit_empty_T (_obj->str)
#  define AEC_STREQ_FLAG(flag, str, text)                                     \
    _obj->flag = aec_streq (_obj->str, text)
#  define AEC_NULL_FLAG(flag, hdl) _obj->flag = AEC_ISNULL (_obj->hdl)
#else
#  define AEC_NULL_FLAG(flag, hdl)
#  define AEC_STR_FLAG(flag, str)
#  define AEC_STREQ_FLAG(flag, str, text)
#endif

/* The nested structs are JSON records, and nothing in the DXF: there a
   RECORD is a 0 group. */
#ifdef IS_DXF
#  define AEC_RECORD(name)
#else
#  define AEC_RECORD(name) RECORD (name)
#endif
#define AEC_CALL(type, ptr)                                                   \
  error |= DWG_PRIVATE_N (ACTION, type) (ptr, dat, hdl_dat, str_dat, (Dwg_Object *)obj);    \
  AEC_CHECK
/* the base class */
#define AEC_BASE(type)                                                        \
  AEC_RECORD (base);                                                          \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->base, dat, hdl_dat, str_dat,  \
                                         (Dwg_Object *)obj);                                \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* an embedded member */
#define AEC_SUB(name, type)                                                   \
  AEC_RECORD (name);                                                          \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->name, dat, hdl_dat, str_dat,  \
                                         (Dwg_Object *)obj);                                \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* an embedded member of a class which can embed itself again */
#ifdef IS_DECODER
#  define AEC_SUB_REC(name, type)                                             \
    if (aec_depth >= AEC_MAX_DEPTH)                                           \
      {                                                                       \
        LOG_ERROR ("AEC objects nested too deep");                            \
        return error | DWG_ERR_VALUEOUTOFBOUNDS;                              \
      }                                                                       \
    aec_depth++;                                                              \
    AEC_RECORD (name);                                                        \
    error |= DWG_PRIVATE_N (ACTION, type) (&_obj->name, dat, hdl_dat,         \
                                           str_dat, (Dwg_Object *)obj);       \
    ENDRECORD ();                                                             \
    aec_depth--;                                                              \
    AEC_CHECK
#else
#  define AEC_SUB_REC(name, type) AEC_SUB (name, type)
#endif
/* an owned object of any class */
#define AEC_OBJ(name)                                                         \
  AEC_RECORD (name);                                                          \
  error |= DWG_PRIVATE_N (ACTION, AEC_ImpObj) (                               \
      &_obj->name, dat, hdl_dat, str_dat, (Dwg_Object *)obj, DWG_AEC_TYPE_NONE);            \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* an owned object of a fixed class */
#define AEC_TOBJ(name, type)                                                  \
  AEC_RECORD (name);                                                          \
  error |= DWG_PRIVATE_N (ACTION, AEC_ImpObj) (                               \
      &_obj->name, dat, hdl_dat, str_dat, (Dwg_Object *)obj, DWG_AEC_TYPE_##type);          \
  ENDRECORD ();                                                               \
  AEC_CHECK
/* the class chain of the object itself */
#define AEC_TOP(type)                                                         \
  aec_version = 0;                                                            \
  aec_leaf_class = 0;                                                         \
  AEC_RESET_DEPTH;                                                            \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->aec, dat, hdl_dat, str_dat,   \
                                         (Dwg_Object *)obj)

#ifdef IS_DECODER
#  define AEC_ALLOC(name, n, type)                                            \
    if ((int64_t)(n) > AVAIL_BITS (dat))                                      \
      {                                                                       \
        LOG_ERROR ("Invalid AEC " #name " count %u", (unsigned)(n));          \
        return error | DWG_ERR_VALUEOUTOFBOUNDS;                              \
      }                                                                       \
    _obj->name = (n) ? (type *)calloc ((n), sizeof (type)) : NULL;            \
    if ((n) && !_obj->name)                                                   \
      return error | DWG_ERR_OUTOFMEM
#else
#  define AEC_ALLOC(name, n, type)
#endif
#ifdef IS_FREE
#  define AEC_FREE(name)                                                      \
    FREE (_obj->name);                                                        \
    _obj->name = NULL
#else
#  define AEC_FREE(name)
#endif

/* count owned objects of any class */
#define AEC_OBJVEC(name, count, idx)                                          \
  {                                                                           \
    BITCODE_BL idx;                                                           \
    AEC_ALLOC (name, _obj->count, Dwg_AEC_ImpObj);                            \
    AEC_ARRAY (name);                                                         \
    if (_obj->name)                                                           \
      for (idx = 0; idx < (BITCODE_BL)_obj->count; idx++)                     \
        {                                                                     \
          AEC_ITEM;                                                           \
          error |= DWG_PRIVATE_N (ACTION, AEC_ImpObj) (                       \
              &_obj->name[idx], dat, hdl_dat, str_dat, (Dwg_Object *)obj,                   \
              DWG_AEC_TYPE_NONE);                                             \
          AEC_ENDITEM;                                                        \
          AEC_CHECK;                                                          \
        }                                                                     \
    AEC_ENDARRAY;                                                             \
    AEC_FREE (name);                                                          \
  }
/* a repeated group of fields */
#define AEC_REPEAT(count, name, type, idx)                                    \
  {                                                                           \
    BITCODE_BL idx;                                                           \
    const BITCODE_BL idx##_n = (BITCODE_BL)(count);                           \
    AEC_ALLOC (name, idx##_n, type);                                          \
    AEC_ARRAY (name);                                                         \
    if (_obj->name)                                                           \
      for (idx = 0; idx < idx##_n; idx++)                                     \
        {                                                                     \
          AEC_ITEM;
#define AEC_END_REPEAT(name)                                                  \
          AEC_ENDITEM;                                                        \
        }                                                                     \
    AEC_ENDARRAY;                                                             \
    AEC_FREE (name);                                                          \
  }

/* a group of fields, repeated until its first string is the text. The
   last element has only this string. */
#ifdef IS_DECODER
#  define AEC_UNTIL_NEXT(name, numname, type, idx)                            \
    if ((int64_t)idx > AVAIL_BITS (dat))                                      \
      {                                                                       \
        LOG_ERROR ("Invalid AEC " #name ", without end");                     \
        return error | DWG_ERR_VALUEOUTOFBOUNDS;                              \
      }                                                                       \
    _obj->name = (type *)realloc (_obj->name, (idx + 1) * sizeof (type));     \
    if (!_obj->name)                                                          \
      return error | DWG_ERR_OUTOFMEM;                                        \
    memset (&_obj->name[idx], 0, sizeof (type));                              \
    _obj->numname = idx + 1
#else
#  define AEC_UNTIL_NEXT(name, numname, type, idx)                            \
    if (idx >= _obj->numname)                                                 \
      break
#endif
#define AEC_REPEAT_UNTIL(name, numname, type, idx)                            \
  {                                                                           \
    BITCODE_BL idx;                                                           \
    AEC_ARRAY (name);                                                         \
    for (idx = 0;; idx++)                                                     \
      {                                                                       \
        AEC_UNTIL_NEXT (name, numname, type, idx);                            \
        AEC_ITEM;
/* after the string: the end */
#define AEC_UNTIL(flag, str, text)                                            \
        AEC_STREQ_FLAG (flag, str, text);                                     \
        if (_obj->flag)                                                       \
          {                                                                   \
            AEC_ENDITEM;                                                      \
            break;                                                            \
          }
/* the same after a field of another type: the end by its value */
#if defined(IS_DECODER) || defined(IS_ENCODER)
#  define AEC_SET_FLAG(flag, cond) _obj->flag = (cond) ? 1 : 0
#else
#  define AEC_SET_FLAG(flag, cond)
#endif
#define AEC_UNTIL_IF(flag, cond)                                              \
        AEC_SET_FLAG (flag, cond);                                            \
        if (_obj->flag)                                                       \
          {                                                                   \
            AEC_ENDITEM;                                                      \
            break;                                                            \
          }
#define AEC_END_REPEAT_UNTIL(name)                                            \
        AEC_ENDITEM;                                                          \
        AEC_CHECK;                                                            \
      }                                                                       \
    AEC_ENDARRAY;                                                             \
    AEC_FREE (name);                                                          \
  }
/* The encoder writes the end text, when the last element is not the end,
   e.g. without any elements from a DXF, which has none of the fields. */
#ifdef IS_ENCODER
#  define AEC_UNTIL_END(name, numname, flag, text)                            \
    if (!_obj->numname || !_obj->name[_obj->numname - 1].flag)                \
      {                                                                       \
        BITCODE_T _end = bit_utf8_to_T (text);                                \
        bit_write_T (dat->version < R_2007 ? dat : str_dat, _end);            \
        LOG_TRACE (#name " end: \"%s\" [T 0]\n", text);                       \
        free (_end);                                                          \
      }
#else
#  define AEC_UNTIL_END(name, numname, flag, text)
#endif

#if defined (IS_DECODER)
#  define AEC_PT_VECTOR(name, type, size, dxf)                                \
    if (_obj->size > 0)                                                       \
      {                                                                       \
        VECTOR_CHKCOUNT_LV (name, type, _obj->size, dat)                      \
        _obj->name                                                            \
            = (BITCODE_##type *)calloc (_obj->size, sizeof (BITCODE_##type)); \
        if (!_obj->name)                                                      \
          return DWG_ERR_OUTOFMEM;                                            \
        for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)           \
          {                                                                   \
            FIELD_##type (name[vcount], dxf);                                 \
          }                                                                   \
      }
#  define AEC_2RD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2RD, size, dxf)
#  define AEC_2BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2BD, size, dxf)
#  define AEC_3BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 3BD, size, dxf)
#  define AEC_T_VECTOR(name, size, dxf)                                       \
    if (_obj->size > 0)                                                       \
      {                                                                       \
        if ((int64_t)_obj->size > AVAIL_BITS (dat))                           \
          return error | DWG_ERR_VALUEOUTOFBOUNDS;                            \
        _obj->name = (BITCODE_T *)calloc (_obj->size, sizeof (BITCODE_T));    \
        if (!_obj->name)                                                      \
          return DWG_ERR_OUTOFMEM;                                            \
        for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)           \
          {                                                                   \
            FIELD_T (name[vcount], dxf);                                      \
          }                                                                   \
      }
#elif defined (IS_ENCODER)
#  define AEC_PT_VECTOR(name, type, size, dxf)                                \
    if (_obj->name)                                                           \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_##type (name[vcount], dxf);                                   \
        }
#  define AEC_2RD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2RD, size, dxf)
#  define AEC_2BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 2BD, size, dxf)
#  define AEC_3BD_VECTOR(name, size, dxf) AEC_PT_VECTOR (name, 3BD, size, dxf)
#  define AEC_T_VECTOR(name, size, dxf)                                       \
    if (_obj->name)                                                           \
      for (vcount = 0; vcount < (BITCODE_BL)_obj->size; vcount++)             \
        {                                                                     \
          FIELD_T (name[vcount], dxf);                                        \
        }
#else
#  define AEC_2RD_VECTOR(name, size, dxf) FIELD_2RD_VECTOR (name, size, dxf)
#  define AEC_2BD_VECTOR(name, size, dxf) FIELD_2RD_VECTOR (name, size, dxf)
#  define AEC_3BD_VECTOR(name, size, dxf)                                     \
    FIELD_3DPOINT_VECTOR (name, size, dxf)
#  define AEC_T_VECTOR(name, size, dxf) FIELD_VECTOR_T (name, T, size, dxf)
#endif

/* AECECS, OdGeMatrix3d */
#define AEC_ECS(name)                                                         \
  FIELD_3BD (name.origin, 0);                                                 \
  FIELD_3BD (name.xdir, 0);                                                   \
  FIELD_3BD (name.ydir, 0);                                                   \
  FIELD_3BD (name.zdir, 0)
/* OdGePlane */
#define AEC_PLANE(name)                                                       \
  FIELD_B (name.flag, 0);                                                     \
  FIELD_3BD (name.origin, 0);                                                 \
  FIELD_3BD (name.uaxis, 0);                                                  \
  FIELD_3BD (name.vaxis, 0)
/* AECQueryInfo */
#define AEC_QUERYINFO(name)                                                   \
  FIELD_T (name.classname, 0);                                                \
  FIELD_T (name.queryname, 0);                                                \
  FIELD_BL (name.index, 0);                                                   \
  FIELD_T (name.propertyname, 0)

/* The header of an owned object: is it set, and its class.
   The decoder creates the object. */
#ifdef IS_DECODER
#  define AEC_IMPOBJ_CREATE                                                   \
    if (!fixed)                                                               \
      {                                                                       \
        if (_obj->has_classid)                                                \
          _obj->type = aec_type_of_classid (_obj->classid);                   \
        else if (_obj->classname)                                             \
          {                                                                   \
            char *_name = bit_T_to_utf8 (_obj->classname);                    \
            for (vcount = 0; _name && vcount < ARRAY_SIZE (aec_classnames);   \
                 vcount++)                                                    \
              {                                                               \
                if (strEQ (_name, aec_classnames[vcount].name))               \
                  {                                                           \
                    _obj->type = aec_classnames[vcount].type;                 \
                    break;                                                    \
                  }                                                           \
              }                                                               \
            if (_name && _obj->type == DWG_AEC_TYPE_NONE)                     \
              _obj->type = AEC_EXT_TYPE_OF_NAME (_name);                      \
            bit_free_T_utf8 (_name, _obj->classname);                         \
          }                                                                   \
      }                                                                       \
    else                                                                      \
      _obj->type = fixed;                                                     \
    if (_obj->type == DWG_AEC_TYPE_NONE)                                      \
      {                                                                       \
        LOG_WARN ("Unknown AEC class %u", (unsigned)_obj->classid);           \
        return error | DWG_ERR_UNHANDLEDCLASS;                                \
      }                                                                       \
    if (aec_depth >= AEC_MAX_DEPTH)                                           \
      {                                                                       \
        LOG_ERROR ("AEC objects nested too deep");                            \
        return error | DWG_ERR_VALUEOUTOFBOUNDS;                              \
      }                                                                       \
    _obj->obj = calloc (1, aec_sizeof (_obj->type));                          \
    if (!_obj->obj)                                                           \
      return error | DWG_ERR_OUTOFMEM;                                        \
    aec_depth++;
#else
#  define AEC_IMPOBJ_CREATE
#endif

#define AEC_IMPOBJ_HEADER                                                     \
  FIELD_B (is_set, 0);                                                        \
  if (!_obj->is_set)                                                          \
    return error;                                                             \
  if (!fixed)                                                                 \
    {                                                                         \
      FIELD_B (has_classid, 0);                                               \
      if (_obj->has_classid)                                                  \
        {                                                                     \
          FIELD_BS (classid, 0);                                              \
        }                                                                     \
      else                                                                    \
        {                                                                     \
          FIELD_T (classname, 0);                                             \
        }                                                                     \
    }                                                                         \
  AEC_IMPOBJ_CREATE                                                           \
  if (!_obj->obj)                                                             \
    return error;

#define AEC_DISPATCH(type)                                                    \
  error |= DWG_PRIVATE_N (ACTION, type) ((Dwg_##type *)_obj->obj, dat,        \
                                         hdl_dat, str_dat, (Dwg_Object *)obj)
#if defined (IS_FREE)
#  define AEC_IMPOBJ_END                                                      \
    FREE (_obj->obj);                                                         \
    _obj->obj = NULL;
#elif defined (IS_DECODER)
#  define AEC_IMPOBJ_END aec_depth--;
#else
#  define AEC_IMPOBJ_END
#endif
/* End of the AEC classes */

/* The am plugin only uses the macros above */
#ifndef AEC_MACROS_ONLY

DWG_AEC_DECL (ACAECBinRecord);
DWG_AEC_DECL (AECImpObj);
DWG_AEC_DECL (AEC2dSectionHatchRegion);
DWG_AEC_DECL (AECImpArray);
DWG_AEC_DECL (AEC2dSectionSegmentGroup);
DWG_AEC_DECL (AECAbstractTreeNode);
DWG_AEC_DECL (AECAbstractTreeNodeSpace);
DWG_AEC_DECL (AECAnchorToCurveX);
DWG_AEC_DECL (AECAnchorToCurveY);
DWG_AEC_DECL (AECAnchorToCurveZ);
DWG_AEC_DECL (AECImpAreaGroupDefNode);
DWG_AEC_DECL (AECAreaGroupDefNode);
DWG_AEC_DECL (AECAttribute);
DWG_AEC_DECL (AECAttributeAecId);
DWG_AEC_DECL (AECAttributeUnknown1);
DWG_AEC_DECL (AECRailingVerticalComponent);
DWG_AEC_DECL (AECBaluster);
DWG_AEC_DECL (AECBrepFacets);
DWG_AEC_DECL (AECDbEntity);
DWG_AEC_DECL (AECDbGeo);
DWG_AEC_DECL (AECCDbContour);
DWG_AEC_DECL (AECDbObject);
DWG_AEC_DECL (AECDbDictRecord);
DWG_AEC_DECL (AECCDbContourStyle);
DWG_AEC_DECL (AECCDbPoint);
DWG_AEC_DECL (AECDbDispRep);
DWG_AEC_DECL (AECCDbViewContour);
DWG_AEC_DECL (AECCDbViewPoint);
DWG_AEC_DECL (AECGeometryVersionContainer);
DWG_AEC_DECL (AECImpEnt);
DWG_AEC_DECL (AECImpGeo);
DWG_AEC_DECL (AECCImpContour);
DWG_AEC_DECL (AECImpDictRecord);
DWG_AEC_DECL (AECCImpContourStyle);
DWG_AEC_DECL (AECCImpPoint);
DWG_AEC_DECL (AECCViewGrade);
DWG_AEC_DECL (AECClassificationArray);
DWG_AEC_DECL (AECImpTree);
DWG_AEC_DECL (AECClassificationTree);
DWG_AEC_DECL (AECContentBlock);
DWG_AEC_DECL (AECDispComp);
DWG_AEC_DECL (AECDispCompEnt);
DWG_AEC_DECL (AECCustomOpeningBlock);
DWG_AEC_DECL (AECCustomDoorBlock);
DWG_AEC_DECL (AECLayoutNode);
DWG_AEC_DECL (AECCustomGridNode);
DWG_AEC_DECL (AECCustomMemberBlock);
DWG_AEC_DECL (AECCustomOpenFillerBlock);
DWG_AEC_DECL (AECCustomRailingRepresentation);
DWG_AEC_DECL (AECCustomRailingBlock);
DWG_AEC_DECL (AECCustomRailingProfile);
DWG_AEC_DECL (AECCustomWindowBlock);
DWG_AEC_DECL (AECDb2dSection);
DWG_AEC_DECL (AECDb2dSectionStyle);
DWG_AEC_DECL (AECDbAnchor);
DWG_AEC_DECL (AECDbAnchorToRef);
DWG_AEC_DECL (AECDbAnchorEntToLayoutNode);
DWG_AEC_DECL (AECDbAnchorLeadEntToNode);
DWG_AEC_DECL (AECDbAnchorBubToColumnGrid);
DWG_AEC_DECL (AECDbAnchorEntToCurve);
DWG_AEC_DECL (AECDbAnchorEntToEnt);
DWG_AEC_DECL (AECDbAnchorEntToGridAssembly);
DWG_AEC_DECL (AECDbAnchorEntToLayoutCell);
DWG_AEC_DECL (AECDbAnchorEntToLayoutVolume);
DWG_AEC_DECL (AECDbAnchorEntToStairLanding);
DWG_AEC_DECL (AECDbAnchorEntToWall);
DWG_AEC_DECL (AECDbAnchorTagToEnt);
DWG_AEC_DECL (AECDbAnchorExtendedTagToEnt);
DWG_AEC_DECL (AECDbAnchorRailing);
DWG_AEC_DECL (AECDbAnchorFreeRailingToStair);
DWG_AEC_DECL (AECDbAnchorMVBToUCS);
DWG_AEC_DECL (AECDbAnchorOpeningBaseToWall);
DWG_AEC_DECL (AECDbAnchorPointToEnt);
DWG_AEC_DECL (AECDbAnchorRailingToObjects);
DWG_AEC_DECL (AECDbAnchorRailingToStair);
DWG_AEC_DECL (AECDbAnchorToNRef);
DWG_AEC_DECL (AECDbAnchorToRefFreeTrans);
DWG_AEC_DECL (AECDbAnchorToRefFreeTransOpening);
DWG_AEC_DECL (AECDbAnchorToSpaceBoundary);
DWG_AEC_DECL (AECDbAnchorWinAssemblyToWall);
DWG_AEC_DECL (AECDbArea);
DWG_AEC_DECL (AECDbAreaGroup);
DWG_AEC_DECL (AECDbAreaGroupDef);
DWG_AEC_DECL (AECDbAreaGroupStyle);
DWG_AEC_DECL (AECDbAreaModifier);
DWG_AEC_DECL (AECDbAreaProposalNames);
DWG_AEC_DECL (AECDbAreaStyle);
DWG_AEC_DECL (AECDbLayoutTool);
DWG_AEC_DECL (AECDbClipVol);
DWG_AEC_DECL (AECDbBdgElevLine);
DWG_AEC_DECL (AECDbClipVolRes);
DWG_AEC_DECL (AECDbBdgSection);
DWG_AEC_DECL (AECDbBdgSectionLine);
DWG_AEC_DECL (AECDbBlockRef);
DWG_AEC_DECL (AECDbBlockRefPath);
DWG_AEC_DECL (AECDbBlockRefPathDictRec);
DWG_AEC_DECL (AECDbCamera);
DWG_AEC_DECL (AECDbCellLayoutTool);
DWG_AEC_DECL (AECDbLayoutGrid2d);
DWG_AEC_DECL (AECDbCeilingGrid);
DWG_AEC_DECL (AECDbClassificationDef);
DWG_AEC_DECL (AECDbClassificationSystemDef);
DWG_AEC_DECL (AECDbCleanupGroupDef);
DWG_AEC_DECL (AECDbColumnGrid);
DWG_AEC_DECL (AECDbContour);
DWG_AEC_DECL (AECDbGridAssembly);
DWG_AEC_DECL (AECDbCurtainWallLayout);
DWG_AEC_DECL (AECDbGridAssemblyStyle);
DWG_AEC_DECL (AECDbCurtainWallLayoutStyle);
DWG_AEC_DECL (AECDbCurtainWallUnit);
DWG_AEC_DECL (AECDbCurtainWallUnitStyle);
DWG_AEC_DECL (AECDbDcContent);
DWG_AEC_DECL (AECDbDimensionGroup);
DWG_AEC_DECL (AECDbDimensionGroupOverride);
DWG_AEC_DECL (AECDbDimensionStyle);
DWG_AEC_DECL (AECDbDispProps);
DWG_AEC_DECL (AECDbDispProps2dSection);
DWG_AEC_DECL (AECDbDispPropsProfileBased);
DWG_AEC_DECL (AECDbDispPropsArea);
DWG_AEC_DECL (AECDbDispPropsAreaDecomposed);
DWG_AEC_DECL (AECDbDispPropsAreaGroup);
DWG_AEC_DECL (AECDbDispPropsCamera);
DWG_AEC_DECL (AECDbDispPropsClipVol);
DWG_AEC_DECL (AECDbDispPropsClipVolResSubDiv);
DWG_AEC_DECL (AECDbDispPropsDimGroup);
DWG_AEC_DECL (AECDbDispPropsDisplayTheme);
DWG_AEC_DECL (AECDbDispPropsOpeningBase);
DWG_AEC_DECL (AECDbDispPropsDoor);
DWG_AEC_DECL (AECDbDispPropsDoorNominal);
DWG_AEC_DECL (AECDbDispPropsDoorPlanGer);
DWG_AEC_DECL (AECDbDispPropsDoorPlan100);
DWG_AEC_DECL (AECDbDispPropsDoorPlan50);
DWG_AEC_DECL (AECDbDispPropsDoorThresholdPlan);
DWG_AEC_DECL (AECDbDispPropsDoorThresholdSymbolPlan);
DWG_AEC_DECL (AECDbDispPropsEditInPlaceProfile);
DWG_AEC_DECL (AECDbDispPropsEnt);
DWG_AEC_DECL (AECDbDispPropsEntRef);
DWG_AEC_DECL (AECDbDispPropsGridAssemblyModel);
DWG_AEC_DECL (AECDbDispPropsGridAssemblyPlan);
DWG_AEC_DECL (AECDbDispPropsLayoutCurve);
DWG_AEC_DECL (AECDbDispPropsLayoutGrid2d);
DWG_AEC_DECL (AECDbDispPropsLayoutGrid3d);
DWG_AEC_DECL (AECDbDispPropsMaskBlock);
DWG_AEC_DECL (AECDbDispPropsMassElem);
DWG_AEC_DECL (AECDbDispPropsMassElemPlanCommon);
DWG_AEC_DECL (AECDbDispPropsMassGroup);
DWG_AEC_DECL (AECDbDispPropsMassGroupPlanCommon);
DWG_AEC_DECL (AECDbDispPropsMaterial);
DWG_AEC_DECL (AECDbDispPropsOpening);
DWG_AEC_DECL (AECDbDispPropsOpeningPlanCommon);
DWG_AEC_DECL (AECDbDispPropsOpeningPlanCommonHatched);
DWG_AEC_DECL (AECDbDispPropsOpeningSillPlan);
DWG_AEC_DECL (AECDbDispPropsPolygonModel);
DWG_AEC_DECL (AECDbDispPropsPolygonTrueColour);
DWG_AEC_DECL (AECDbDispPropsRailingModel);
DWG_AEC_DECL (AECDbDispPropsRailingPlan);
DWG_AEC_DECL (AECDbDispPropsRailingPlanCommon);
DWG_AEC_DECL (AECDbDispPropsRailingPlan100);
DWG_AEC_DECL (AECDbDispPropsRailingPlan50);
DWG_AEC_DECL (AECDbDispPropsRoof);
DWG_AEC_DECL (AECDbDispPropsSlab);
DWG_AEC_DECL (AECDbDispPropsRoofSlab);
DWG_AEC_DECL (AECDbDispPropsSlabPlan);
DWG_AEC_DECL (AECDbDispPropsRoofSlabPlan);
DWG_AEC_DECL (AECDbDispPropsScheduleTable);
DWG_AEC_DECL (AECDbDispPropsSlice);
DWG_AEC_DECL (AECDbDispPropsSpaceBoundary);
DWG_AEC_DECL (AECDbDispPropsSpaceDecomposed);
DWG_AEC_DECL (AECDbDispPropsSpaceModel);
DWG_AEC_DECL (AECDbDispPropsSpacePlan);
DWG_AEC_DECL (AECDbDispPropsStairModel);
DWG_AEC_DECL (AECDbDispPropsStairPlan);
DWG_AEC_DECL (AECDbDispPropsStairPlanCommon);
DWG_AEC_DECL (AECDbDispPropsStairPlan100);
DWG_AEC_DECL (AECDbDispPropsStairPlan50);
DWG_AEC_DECL (AECDbDispPropsStairPlanOverlapping);
DWG_AEC_DECL (AECDbDispPropsWall);
DWG_AEC_DECL (AECDbDispPropsWallGraph);
DWG_AEC_DECL (AECDbDispPropsWallModel);
DWG_AEC_DECL (AECDbDispPropsWallPlan);
DWG_AEC_DECL (AECDbDispPropsWallSchem);
DWG_AEC_DECL (AECDbDispPropsXSectionCmn);
DWG_AEC_DECL (AECDbDispPropsWallXSection);
DWG_AEC_DECL (AECDbDispPropsWindow);
DWG_AEC_DECL (AECDbDispPropsWindowAssemblySillPlan);
DWG_AEC_DECL (AECDbDispPropsWindowNominal);
DWG_AEC_DECL (AECDbDispPropsWindowPlan100);
DWG_AEC_DECL (AECDbDispPropsWindowPlan50);
DWG_AEC_DECL (AECDbDispPropsWindowSillPlan);
DWG_AEC_DECL (AECDbDispPropsZone);
DWG_AEC_DECL (AECDbDispRep2dSection);
DWG_AEC_DECL (AECDbDispRepAnchor);
DWG_AEC_DECL (AECDbDispRepAnchorEntToNode);
DWG_AEC_DECL (AECDbDispRepAnchorBubToGrid);
DWG_AEC_DECL (AECDbDispRepAnchorBubToGridMdl);
DWG_AEC_DECL (AECDbDispRepAnchorBubToGridRcp);
DWG_AEC_DECL (AECDbDispRepAnchorTagToEnt);
DWG_AEC_DECL (AECDbDispRepAnchorExtendedTagToEnt);
DWG_AEC_DECL (AECDbDispRepProfileBased);
DWG_AEC_DECL (AECDbDispRepArea);
DWG_AEC_DECL (AECDbDispRepArea100);
DWG_AEC_DECL (AECDbDispRepArea50);
DWG_AEC_DECL (AECDbDispRepAreaDecomposed);
DWG_AEC_DECL (AECDbDispRepAreaGroup);
DWG_AEC_DECL (AECDbDispRepAreaGroup100);
DWG_AEC_DECL (AECDbDispRepAreaGroup50);
DWG_AEC_DECL (AECDbDispRepClipVol);
DWG_AEC_DECL (AECDbDispRepClipVolModel);
DWG_AEC_DECL (AECDbDispRepBdgElevLineModel);
DWG_AEC_DECL (AECDbDispRepBdgElevLinePlan);
DWG_AEC_DECL (AECDbDispRepBdgElevLinePlan100);
DWG_AEC_DECL (AECDbDispRepBdgElevLinePlan50);
DWG_AEC_DECL (AECDbDispRepBdgElevLineRcp);
DWG_AEC_DECL (AECDbDispRepBdgSectionLineModel);
DWG_AEC_DECL (AECDbDispRepBdgSectionLinePlan);
DWG_AEC_DECL (AECDbDispRepBdgSectionLinePlan100);
DWG_AEC_DECL (AECDbDispRepBdgSectionLinePlan50);
DWG_AEC_DECL (AECDbDispRepBdgSectionLineRcp);
DWG_AEC_DECL (AECDbDispRepClipVolResult);
DWG_AEC_DECL (AECDbDispRepBdgSectionModel);
DWG_AEC_DECL (AECDbDispRepClipVolResSubDiv);
DWG_AEC_DECL (AECDbDispRepBdgSectionSubDiv);
DWG_AEC_DECL (AECDbDispRepCamera);
DWG_AEC_DECL (AECDbDispRepLayoutGrid2d);
DWG_AEC_DECL (AECDbDispRepCeilingGrid);
DWG_AEC_DECL (AECDbDispRepCeilingGridModel);
DWG_AEC_DECL (AECDbDispRepCeilingGridPlan100);
DWG_AEC_DECL (AECDbDispRepCeilingGridPlan50);
DWG_AEC_DECL (AECDbDispRepCeilingGridRcp);
DWG_AEC_DECL (AECDbDispRepClipVolPlan);
DWG_AEC_DECL (AECDbDispRepColumnGrid);
DWG_AEC_DECL (AECDbDispRepColumnGridModel);
DWG_AEC_DECL (AECDbDispRepColumnGridPlan100);
DWG_AEC_DECL (AECDbDispRepColumnGridPlan50);
DWG_AEC_DECL (AECDbDispRepColumnGridRcp);
DWG_AEC_DECL (AECDbDispRepConfig);
DWG_AEC_DECL (AECDbDispRepGridAssembly);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayout);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutModel);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutPlan);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutPlan100);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutPlan50);
DWG_AEC_DECL (AECDbDispRepCurtainWallLayoutXSection);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnit);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitModel);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitPlan);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitPlan100);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitPlan50);
DWG_AEC_DECL (AECDbDispRepCurtainWallUnitXSection);
DWG_AEC_DECL (AECDbDispRepDimGroup);
DWG_AEC_DECL (AECDbDispRepDimGroupPlan);
DWG_AEC_DECL (AECDbDispRepDimGroupPlan100);
DWG_AEC_DECL (AECDbDispRepDimGroupPlan50);
DWG_AEC_DECL (AECDbDispRepDisplayTheme);
DWG_AEC_DECL (AECDbDispRepOpeningBase);
DWG_AEC_DECL (AECDbDispRepDoor);
DWG_AEC_DECL (AECDbDispRepDoorModel);
DWG_AEC_DECL (AECDbDispRepDoorElev);
DWG_AEC_DECL (AECDbDispRepDoorPlan);
DWG_AEC_DECL (AECDbDispRepDoorNominal);
DWG_AEC_DECL (AECDbDispRepDoorPlan50);
DWG_AEC_DECL (AECDbDispRepDoorPlanHekto);
DWG_AEC_DECL (AECDbDispRepDoorRcp);
DWG_AEC_DECL (AECDbDispRepDoorThresholdPlan);
DWG_AEC_DECL (AECDbDispRepDoorThresholdSymbolPlan);
DWG_AEC_DECL (AECDbDispRepDoorXSection);
DWG_AEC_DECL (AECDbDispRepEditInPlaceProfile);
DWG_AEC_DECL (AECDbDispRepEntRef);
DWG_AEC_DECL (AECDbDispRepLayoutCurve);
DWG_AEC_DECL (AECDbDispRepLayoutGrid3d);
DWG_AEC_DECL (AECDbDispRepMaskBlockRef);
DWG_AEC_DECL (AECDbDispRepMaskBlockRefRcp);
DWG_AEC_DECL (AECDbDispRepMassElem);
DWG_AEC_DECL (AECDbDispRepMassElemModel);
DWG_AEC_DECL (AECDbDispRepMassElemPlanCommon);
DWG_AEC_DECL (AECDbDispRepMassElemPlan100);
DWG_AEC_DECL (AECDbDispRepMassElemPlan50);
DWG_AEC_DECL (AECDbDispRepMassElemSchem);
DWG_AEC_DECL (AECDbDispRepMassElemRcp);
DWG_AEC_DECL (AECDbDispRepMassElemXSection);
DWG_AEC_DECL (AECDbDispRepMassGroup);
DWG_AEC_DECL (AECDbDispRepMassGroupModel);
DWG_AEC_DECL (AECDbDispRepMassGroupPlan);
DWG_AEC_DECL (AECDbDispRepMassGroupPlan100);
DWG_AEC_DECL (AECDbDispRepMassGroupPlan50);
DWG_AEC_DECL (AECDbDispRepMassGroupPlanRcp);
DWG_AEC_DECL (AECDbDispRepMassGroupRcp);
DWG_AEC_DECL (AECDbDispRepMassGroupXSection);
DWG_AEC_DECL (AECDbDispRepMaterial);
DWG_AEC_DECL (AECSDbDispRepMember);
DWG_AEC_DECL (AECDbDispRepMemberXSection);
DWG_AEC_DECL (AECDbDispRepMvBlockRef);
DWG_AEC_DECL (AECDbDispRepMvBlockRefModel);
DWG_AEC_DECL (AECDbDispRepMvBlockRefPlan100);
DWG_AEC_DECL (AECDbDispRepMvBlockRefPlan50);
DWG_AEC_DECL (AECDbDispRepMvBlockRefRcp);
DWG_AEC_DECL (AECDbDispRepOpening);
DWG_AEC_DECL (AECDbDispRepOpeningModel);
DWG_AEC_DECL (AECDbDispRepOpeningPlanCommon);
DWG_AEC_DECL (AECDbDispRepOpeningPlanCommonHatched);
DWG_AEC_DECL (AECDbDispRepOpeningPlan100);
DWG_AEC_DECL (AECDbDispRepOpeningPlan50);
DWG_AEC_DECL (AECDbDispRepOpeningPlanReflected);
DWG_AEC_DECL (AECDbDispRepOpeningSillPlan);
DWG_AEC_DECL (AECDbDispRepPolygon);
DWG_AEC_DECL (AECDbDispRepPolygonModel);
DWG_AEC_DECL (AECDbDispRepPolygonTrueColour);
DWG_AEC_DECL (AECDbDispRepRailing);
DWG_AEC_DECL (AECDbDispRepRailingModel);
DWG_AEC_DECL (AECDbDispRepRailingPlan);
DWG_AEC_DECL (AECDbDispRepRailingPlanCommon);
DWG_AEC_DECL (AECDbDispRepRailingPlan100);
DWG_AEC_DECL (AECDbDispRepRailingPlan50);
DWG_AEC_DECL (AECDbDispRepRailingXSection);
DWG_AEC_DECL (AECDbDispRepRoof);
DWG_AEC_DECL (AECDbDispRepRoofModel);
DWG_AEC_DECL (AECDbDispRepRoofPlan);
DWG_AEC_DECL (AECDbDispRepRoofPlan100);
DWG_AEC_DECL (AECDbDispRepRoofPlan50);
DWG_AEC_DECL (AECDbDispRepRoofPlanRcp);
DWG_AEC_DECL (AECDbDispRepRoofRcp);
DWG_AEC_DECL (AECDbDispRepSlab);
DWG_AEC_DECL (AECDbDispRepRoofSlab);
DWG_AEC_DECL (AECDbDispRepSlabModel);
DWG_AEC_DECL (AECDbDispRepRoofSlabModel);
DWG_AEC_DECL (AECDbDispRepSlabPlan);
DWG_AEC_DECL (AECDbDispRepRoofSlabPlan);
DWG_AEC_DECL (AECDbDispRepRoofSlabPlan100);
DWG_AEC_DECL (AECDbDispRepRoofSlabPlan50);
DWG_AEC_DECL (AECDbDispRepRoofSlabXSection);
DWG_AEC_DECL (AECDbDispRepRoofXSection);
DWG_AEC_DECL (AECDbDispRepScheduleTable);
DWG_AEC_DECL (AECDbDispRepSet);
DWG_AEC_DECL (AECDbDispRepSlabPlan100);
DWG_AEC_DECL (AECDbDispRepSlabPlan50);
DWG_AEC_DECL (AECDbDispRepSlabXSection);
DWG_AEC_DECL (AECDbDispRepSlice);
DWG_AEC_DECL (AECDbDispRepSpace);
DWG_AEC_DECL (AECDbDispRepSpaceBoundary);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryDgrm);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryModel);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryPlan);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryPlan100);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryPlan50);
DWG_AEC_DECL (AECDbDispRepSpaceBoundarySketch);
DWG_AEC_DECL (AECDbDispRepSpaceBoundaryXSection);
DWG_AEC_DECL (AECDbDispRepSpaceDecomposed);
DWG_AEC_DECL (AECDbDispRepSpaceModel);
DWG_AEC_DECL (AECDbDispRepSpacePlan);
DWG_AEC_DECL (AECDbDispRepSpacePlan100);
DWG_AEC_DECL (AECDbDispRepSpacePlan50);
DWG_AEC_DECL (AECDbDispRepSpaceRcp);
DWG_AEC_DECL (AECDbDispRepSpaceVolume);
DWG_AEC_DECL (AECDbDispRepSpaceXSection);
DWG_AEC_DECL (AECDbDispRepStair);
DWG_AEC_DECL (AECDbDispRepStairModel);
DWG_AEC_DECL (AECDbDispRepStairPlan);
DWG_AEC_DECL (AECDbDispRepStairPlanCommon);
DWG_AEC_DECL (AECDbDispRepStairPlan100);
DWG_AEC_DECL (AECDbDispRepStairPlan50);
DWG_AEC_DECL (AECDbDispRepStairPlanOverlapping);
DWG_AEC_DECL (AECDbDispRepStairRcp);
DWG_AEC_DECL (AECDbDispRepStairXSection);
DWG_AEC_DECL (AECDbDispRepWall);
DWG_AEC_DECL (AECDbDispRepWallGraph);
DWG_AEC_DECL (AECDbDispRepWallModel);
DWG_AEC_DECL (AECDbDispRepWallPlan);
DWG_AEC_DECL (AECDbDispRepWallPlan100);
DWG_AEC_DECL (AECDbDispRepWallPlan50);
DWG_AEC_DECL (AECDbDispRepWallRcp);
DWG_AEC_DECL (AECDbDispRepWallSchem);
DWG_AEC_DECL (AECDbDispRepWallXSection);
DWG_AEC_DECL (AECDbDispRepWindow);
DWG_AEC_DECL (AECDbDispRepWindowAssembly);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyModel);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyPlan);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyPlan100);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyPlan50);
DWG_AEC_DECL (AECDbDispRepWindowAssemblySillPlan);
DWG_AEC_DECL (AECDbDispRepWindowAssemblyXSection);
DWG_AEC_DECL (AECDbDispRepWindowModel);
DWG_AEC_DECL (AECDbDispRepWindowElev);
DWG_AEC_DECL (AECDbDispRepWindowPlan);
DWG_AEC_DECL (AECDbDispRepWindowNominal);
DWG_AEC_DECL (AECDbDispRepWindowPlan100);
DWG_AEC_DECL (AECDbDispRepWindowPlan50);
DWG_AEC_DECL (AECDbDispRepWindowRcp);
DWG_AEC_DECL (AECDbDispRepWindowSillPlan);
DWG_AEC_DECL (AECDbDispRepWindowXSection);
DWG_AEC_DECL (AECDbDispRepZone);
DWG_AEC_DECL (AECDbDispRepZonePlan100);
DWG_AEC_DECL (AECDbDispRepZonePlan50);
DWG_AEC_DECL (AECDbDisplayTheme);
DWG_AEC_DECL (AECDbDisplayThemeStyle);
DWG_AEC_DECL (AECDbOpeningBase);
DWG_AEC_DECL (AECDbOpenFiller);
DWG_AEC_DECL (AECDbDoor);
DWG_AEC_DECL (AECDbDoorStyle);
DWG_AEC_DECL (AECDbEndcapStyle);
DWG_AEC_DECL (AECDbEntRef);
DWG_AEC_DECL (AECDbLayerKeyStyle);
DWG_AEC_DECL (AECDbLayoutCurve);
DWG_AEC_DECL (AECDbVolumeLayoutTool);
DWG_AEC_DECL (AECDbLayoutGrid3d);
DWG_AEC_DECL (AECDbListDefinition);
DWG_AEC_DECL (AECDbListItem);
DWG_AEC_DECL (AECDbMaskBlockDef);
DWG_AEC_DECL (AECDbMaskBlockRef);
DWG_AEC_DECL (AECDbMassElem);
DWG_AEC_DECL (AECDbMassElemStyle);
DWG_AEC_DECL (AECDbMassGroup);
DWG_AEC_DECL (AECDbMaterialDef);
DWG_AEC_DECL (AECDbMvBlockDef);
DWG_AEC_DECL (AECDbMvBlockRef);
DWG_AEC_DECL (AECDbMvBlockRefAnnoScaleContextData);
DWG_AEC_DECL (AECDbObjectGeometryVersionContainer);
DWG_AEC_DECL (AECDbObjectIdNotificationData);
DWG_AEC_DECL (AECDbOpening);
DWG_AEC_DECL (AECDbOpeningEndcapStyle);
DWG_AEC_DECL (AECDbPoint);
DWG_AEC_DECL (AECDbPolygon);
DWG_AEC_DECL (AECDbPolygonStyle);
DWG_AEC_DECL (AECDbProfileDef);
DWG_AEC_DECL (AECDbPropSetOverrideContainer);
DWG_AEC_DECL (AECDbPropertySet);
DWG_AEC_DECL (AECDbPropertySetDef);
DWG_AEC_DECL (AECDbRailing);
DWG_AEC_DECL (AECDbRailingStyle);
DWG_AEC_DECL (AECDbRefDoc);
DWG_AEC_DECL (AECDbRoof);
DWG_AEC_DECL (AECDbSlabBase);
DWG_AEC_DECL (AECDbRoofSlab);
DWG_AEC_DECL (AECDbSlabEdgeStyle);
DWG_AEC_DECL (AECDbRoofSlabEdgeStyle);
DWG_AEC_DECL (AECDbSlabStyle);
DWG_AEC_DECL (AECDbRoofSlabStyle);
DWG_AEC_DECL (AECDbScheduleDataFormat);
DWG_AEC_DECL (AECDbScheduleTable);
DWG_AEC_DECL (AECDbScheduleTableStyle);
DWG_AEC_DECL (AECDbSlab);
DWG_AEC_DECL (AECDbSlice);
DWG_AEC_DECL (AECDbSpace);
DWG_AEC_DECL (AECDbSpaceBoundary);
DWG_AEC_DECL (AECDbSpaceModifier);
DWG_AEC_DECL (AECDbSpaceStyle);
DWG_AEC_DECL (AECDbStair);
DWG_AEC_DECL (AECDbStairStyle);
DWG_AEC_DECL (AECDbStairWinderStyle);
DWG_AEC_DECL (AECDbStairWinderType);
DWG_AEC_DECL (AECDbStairWinderTypeBalanced);
DWG_AEC_DECL (AECDbStairWinderTypeManual);
DWG_AEC_DECL (AECDbStairWinderTypeSinglePoint);
DWG_AEC_DECL (AECDbStdSizeOpeningList);
DWG_AEC_DECL (AECDbTextNote);
DWG_AEC_DECL (AECDbVars);
DWG_AEC_DECL (AECDbVarsArchBase);
DWG_AEC_DECL (AECDbVarsDwgSetup);
DWG_AEC_DECL (AECDbVarsMunich);
DWG_AEC_DECL (AECDbWall);
DWG_AEC_DECL (AECDbWallModStyle);
DWG_AEC_DECL (AECDbWallStyle);
DWG_AEC_DECL (AECDbWindow);
DWG_AEC_DECL (AECDbWindowAssembly);
DWG_AEC_DECL (AECDbWindowAssemblyStyle);
DWG_AEC_DECL (AECDbWindowStyle);
DWG_AEC_DECL (AECDbZone);
DWG_AEC_DECL (AECDbZoneDef);
DWG_AEC_DECL (AECDbZoneStyle);
DWG_AEC_DECL (AECDimensionOverride);
DWG_AEC_DECL (AECDimensionOverrideData);
DWG_AEC_DECL (AECDimensionOverrideDataOffset);
DWG_AEC_DECL (AECDimensionOverrideDataTargetExtLinePositions);
DWG_AEC_DECL (AECDimensionOverrideDataText);
DWG_AEC_DECL (AECDimensionOverrideDataVisibility);
DWG_AEC_DECL (AECDimensionOverrideDimTarget);
DWG_AEC_DECL (AECDimensionOverrideExtLine);
DWG_AEC_DECL (AECDimensionOverrideKeyLogical);
DWG_AEC_DECL (AECDimensionOverrideKeyDimTarget);
DWG_AEC_DECL (AECDimensionOverrideKeyDimTargetComponents);
DWG_AEC_DECL (AECDimensionOverrideKeyExtensionLine);
DWG_AEC_DECL (AECDimensionOverrideKeySegment);
DWG_AEC_DECL (AECDimensionOverrideKeySegmentAtIndex);
DWG_AEC_DECL (AECDimensionOverrideSegment);
DWG_AEC_DECL (AECDispComp2dSection);
DWG_AEC_DECL (AECDispCompGaCustom);
DWG_AEC_DECL (AECDispCompHatch);
DWG_AEC_DECL (AECDisplayThemeCellFormat);
DWG_AEC_DECL (AECDisplayThemeComponentBase);
DWG_AEC_DECL (AECDisplayThemeRuleBase);
DWG_AEC_DECL (AECDisplayThemeScheduleDataRule);
DWG_AEC_DECL (AECMuntinsBlock);
DWG_AEC_DECL (AECDoorMuntinsBlock);
DWG_AEC_DECL (AECEdgeJointConnection);
DWG_AEC_DECL (AECFormulaData);
DWG_AEC_DECL (AECFormulaDataProp);
DWG_AEC_DECL (AECFormulaDataQuantity);
DWG_AEC_DECL (AECSpaceSurfaceData);
DWG_AEC_DECL (AECGeProfile);
DWG_AEC_DECL (AECFreeformSpaceSurface);
DWG_AEC_DECL (AECSpaceSurfaceComponent);
DWG_AEC_DECL (AECFreeformSpaceSurfaceComponent);
DWG_AEC_DECL (AECFreeformSpaceSurfaceCurved);
DWG_AEC_DECL (AECFreeformSpaceSurfaceCylinder);
DWG_AEC_DECL (AECFreeformSpaceSurfacePlane);
DWG_AEC_DECL (AECGaCleanup);
DWG_AEC_DECL (AECGaCleanupButt);
DWG_AEC_DECL (AECGaCleanupMitreDouble);
DWG_AEC_DECL (AECGaCleanupMitreSingle);
DWG_AEC_DECL (AECGaComponentSet);
DWG_AEC_DECL (AECGaCustomBlock);
DWG_AEC_DECL (AECGaInterference);
DWG_AEC_DECL (AECGeCompCurve2d);
DWG_AEC_DECL (AECGeSegment2d);
DWG_AEC_DECL (AECGeCompSegment);
DWG_AEC_DECL (AECGeGridAssemblyDef);
DWG_AEC_DECL (AECGeCustomAssemblyDef);
DWG_AEC_DECL (AECGeCustomGrid);
DWG_AEC_DECL (AECGeCustomGridSegment);
DWG_AEC_DECL (AECGeGridUV);
DWG_AEC_DECL (AECGeGridUVRadial);
DWG_AEC_DECL (AECGeGridUVRect);
DWG_AEC_DECL (AECGeGridUVW);
DWG_AEC_DECL (AECGeGridUVWRect);
DWG_AEC_DECL (AECGeNestedGridDef);
DWG_AEC_DECL (AECGeNestedGridDivision);
DWG_AEC_DECL (AECGeNestedGridDivisionByBaseHeights);
DWG_AEC_DECL (AECGeNestedGridDivisionByRise);
DWG_AEC_DECL (AECGeNestedGridDivisionDivideBy);
DWG_AEC_DECL (AECGeNestedGridDivisionManual);
DWG_AEC_DECL (AECGeNestedGridDivisionManualEdgeDef);
DWG_AEC_DECL (AECGeNestedGridDivisionPline);
DWG_AEC_DECL (AECGeNestedGridDivisionRepeat);
DWG_AEC_DECL (AECGeNestedGridEdgeDef);
DWG_AEC_DECL (AECGeNestedGridInfillDef);
DWG_AEC_DECL (AECGeNestedGridInfillArch);
DWG_AEC_DECL (AECGeNestedGridSegment);
DWG_AEC_DECL (AECGeNgCellAssignment);
DWG_AEC_DECL (AECGeNgCellMergeData);
DWG_AEC_DECL (AECGeNgCellOverride);
DWG_AEC_DECL (AECGeNgDivisionOverride);
DWG_AEC_DECL (AECGeNgEdgeAssignment);
DWG_AEC_DECL (AECGeNgEdgeOverride);
DWG_AEC_DECL (AECGeNgEdgeProfileOverride);
DWG_AEC_DECL (AECGePolyline2d);
DWG_AEC_DECL (AECGeRing);
DWG_AEC_DECL (AECGeRoofBody);
DWG_AEC_DECL (AECGeRoofFace);
DWG_AEC_DECL (AECGeRoofLine);
DWG_AEC_DECL (AECGeRoofProfile);
DWG_AEC_DECL (AECGeRoofSegment);
DWG_AEC_DECL (AECGeRoofSolution);
DWG_AEC_DECL (AECGeSlabEdge);
DWG_AEC_DECL (AECGeSlabFace);
DWG_AEC_DECL (AECGeSlabLoop);
DWG_AEC_DECL (AECGraphicsStorage);
DWG_AEC_DECL (AECLayoutCell);
DWG_AEC_DECL (AECGridAssemblyCell);
DWG_AEC_DECL (AEC_OdGeCurve2d);
DWG_AEC_DECL (AECGridAssemblyEdge);
DWG_AEC_DECL (AECImp2dSection);
DWG_AEC_DECL (AECImp2dSectionStyle);
DWG_AEC_DECL (AECImp2dSectionUnkSubObj);
DWG_AEC_DECL (AECImpAnchor);
DWG_AEC_DECL (AECImpAnchorToRef);
DWG_AEC_DECL (AECImpAnchorEntToLayoutNode);
DWG_AEC_DECL (AECImpAnchorLeadEntToNode);
DWG_AEC_DECL (AECImpAnchorBubToColumnGrid);
DWG_AEC_DECL (AECImpAnchorEntToCurve);
DWG_AEC_DECL (AECImpAnchorEntToEnt);
DWG_AEC_DECL (AECImpAnchorEntToGridAssembly);
DWG_AEC_DECL (AECImpAnchorEntToLayoutCell);
DWG_AEC_DECL (AECImpAnchorEntToLayoutVolume);
DWG_AEC_DECL (AECImpAnchorEntToSpaceBoundary);
DWG_AEC_DECL (AECImpAnchorEntToStairLanding);
DWG_AEC_DECL (AECImpAnchorEntToWall);
DWG_AEC_DECL (AECImpAnchorTagToEnt);
DWG_AEC_DECL (AECImpAnchorExtendedTagToEnt);
DWG_AEC_DECL (AECImpAnchorRailing);
DWG_AEC_DECL (AECImpAnchorFreeRailingToStair);
DWG_AEC_DECL (AECImpAnchorMVBToUCS);
DWG_AEC_DECL (AECImpAnchorOpeningBaseToWall);
DWG_AEC_DECL (AECImpAnchorPointToEnt);
DWG_AEC_DECL (AECImpAnchorRailingToObjects);
DWG_AEC_DECL (AECImpAnchorRailingToStair);
DWG_AEC_DECL (AECImpAnchorToNRef);
DWG_AEC_DECL (AECImpAnchorWinAssemblyToWall);
DWG_AEC_DECL (AECImpArea);
DWG_AEC_DECL (AECImpAreaGroup);
DWG_AEC_DECL (AECImpAreaGroupDef);
DWG_AEC_DECL (AECImpAreaGroupStyle);
DWG_AEC_DECL (AECImpAreaModifier);
DWG_AEC_DECL (AECImpAreaProposalNames);
DWG_AEC_DECL (AECImpAreaStyle);
DWG_AEC_DECL (AECImpDimensionChain);
DWG_AEC_DECL (AECImpAssociativeDimensionChain);
DWG_AEC_DECL (AECImpBlockRef);
DWG_AEC_DECL (AECImpBlockRefPathDictRec);
DWG_AEC_DECL (AECImpBody);
DWG_AEC_DECL (AECImpCamera);
DWG_AEC_DECL (AECImpLayoutTool);
DWG_AEC_DECL (AECImpCellLayoutTool);
DWG_AEC_DECL (AECImpClassificationDef);
DWG_AEC_DECL (AECImpClassificationSystemDef);
DWG_AEC_DECL (AECImpCleanupGroupDef);
DWG_AEC_DECL (AECImpClipVol);
DWG_AEC_DECL (AECImpClipVolRes);
DWG_AEC_DECL (AECImpGridAssembly);
DWG_AEC_DECL (AECImpCurtainWallLayout);
DWG_AEC_DECL (AECImpGridAssemblyStyle);
DWG_AEC_DECL (AECImpCurtainWallLayoutStyle);
DWG_AEC_DECL (AECImpCurtainWallUnit);
DWG_AEC_DECL (AECImpCurtainWallUnitStyle);
DWG_AEC_DECL (AECImpDcContent);
DWG_AEC_DECL (AECImpDimensionGroup);
DWG_AEC_DECL (AECImpDimensionStyle);
DWG_AEC_DECL (AECImpDispRepConfig);
DWG_AEC_DECL (AECImpDispRepSet);
DWG_AEC_DECL (AECImpDisplayTheme);
DWG_AEC_DECL (AECImpDisplayThemeStyle);
DWG_AEC_DECL (AECImpOpeningBase);
DWG_AEC_DECL (AECImpOpenFiller);
DWG_AEC_DECL (AECImpDoor);
DWG_AEC_DECL (AECImpDoorStyle);
DWG_AEC_DECL (AECImpEndcapStyle);
DWG_AEC_DECL (AECImpEntRef);
DWG_AEC_DECL (AECImpLayerKeyStyle);
DWG_AEC_DECL (AECImpLayoutCurve);
DWG_AEC_DECL (AECImpLayoutGrid2d);
DWG_AEC_DECL (AECImpVolumeLayoutTool);
DWG_AEC_DECL (AECImpLayoutGrid3d);
DWG_AEC_DECL (AECImpListDefinition);
DWG_AEC_DECL (AECImpMaskBlockDef);
DWG_AEC_DECL (AECImpMaskBlockRef);
DWG_AEC_DECL (AECImpMassElem);
DWG_AEC_DECL (AECImpMassElemArch);
DWG_AEC_DECL (AECImpMassElemBRep);
DWG_AEC_DECL (AECImpMassElemBarrelVault);
DWG_AEC_DECL (AECImpMassElemBox);
DWG_AEC_DECL (AECImpMassElemCone);
DWG_AEC_DECL (AECImpMassElemCylinder);
DWG_AEC_DECL (AECImpMassElemDome);
DWG_AEC_DECL (AECImpMassElemDoric);
DWG_AEC_DECL (AECImpMassElemExtrusion);
DWG_AEC_DECL (AECImpMassElemGable);
DWG_AEC_DECL (AECImpMassElemIsoc);
DWG_AEC_DECL (AECImpMassElemPyramid);
DWG_AEC_DECL (AECImpMassElemRevolution);
DWG_AEC_DECL (AECImpMassElemRightTriangle);
DWG_AEC_DECL (AECImpMassElemSphere);
DWG_AEC_DECL (AECImpMassElemStyle);
DWG_AEC_DECL (AECImpMassGroup);
DWG_AEC_DECL (AECImpMaterialDef);
DWG_AEC_DECL (AECImpMvBlockDef);
DWG_AEC_DECL (AECImpMvBlockRef);
DWG_AEC_DECL (AECImpOpening);
DWG_AEC_DECL (AECImpOpeningEndcapStyle);
DWG_AEC_DECL (AECImpPoint);
DWG_AEC_DECL (AECImpPolygon);
DWG_AEC_DECL (AECImpPolygonStyle);
DWG_AEC_DECL (AECImpProfileDef);
DWG_AEC_DECL (AECImpPropSetOverrideContainer);
DWG_AEC_DECL (AECImpPropertySet);
DWG_AEC_DECL (AECImpPropertySetDef);
DWG_AEC_DECL (AECImpRail);
DWG_AEC_DECL (AECImpRailing);
DWG_AEC_DECL (AECImpRailingPostDef);
DWG_AEC_DECL (AECImpRailingStyle);
DWG_AEC_DECL (AECImpRailingVerticalComponent);
DWG_AEC_DECL (AECImpRailingVerticalCompMassing);
DWG_AEC_DECL (AECImpRoof);
DWG_AEC_DECL (AECUnitType);
DWG_AEC_DECL (AECImpScheduleDataFormat);
DWG_AEC_DECL (AECImpScheduleTable);
DWG_AEC_DECL (AECImpScheduleTableStyle);
DWG_AEC_DECL (AECImpSlab);
DWG_AEC_DECL (AECImpSlabEdgeStyle);
DWG_AEC_DECL (AECImpSlabStyle);
DWG_AEC_DECL (AECImpSlice);
DWG_AEC_DECL (AECImpSpace);
DWG_AEC_DECL (AECImpSpaceProfileBased);
DWG_AEC_DECL (AECImpSpace2d);
DWG_AEC_DECL (AECSpaceGraph);
DWG_AEC_DECL (AECImpSpaceBoundary);
DWG_AEC_DECL (AECImpSpaceExtrusion);
DWG_AEC_DECL (AECImpSpaceFreeform);
DWG_AEC_DECL (AECImpSpaceModifier);
DWG_AEC_DECL (AECImpSpaceStyle);
DWG_AEC_DECL (AECImpStair);
DWG_AEC_DECL (AECImpStairCalculatorData);
DWG_AEC_DECL (AECImpStairCalculatorLimits);
DWG_AEC_DECL (AECImpStairComponent);
DWG_AEC_DECL (AECImpStairCustomComponent);
DWG_AEC_DECL (AECImpStairFlight);
DWG_AEC_DECL (AECImpStairFlightArc);
DWG_AEC_DECL (AECImpStairFlightLinear);
DWG_AEC_DECL (AECImpStairStyle);
DWG_AEC_DECL (AECImpStairTurn);
DWG_AEC_DECL (AECImpStdSizeOpeningList);
DWG_AEC_DECL (AECImpWall);
DWG_AEC_DECL (AECImpWallArc);
DWG_AEC_DECL (AECImpWallLinear);
DWG_AEC_DECL (AECImpWallModStyle);
DWG_AEC_DECL (AECImpWallStyle);
DWG_AEC_DECL (AECImpWindow);
DWG_AEC_DECL (AECImpWindowAssembly);
DWG_AEC_DECL (AECImpWindowAssemblyStyle);
DWG_AEC_DECL (AECImpWindowStyle);
DWG_AEC_DECL (AECImpZone);
DWG_AEC_DECL (AECImpZoneDefNode);
DWG_AEC_DECL (AECZoneDefNode);
DWG_AEC_DECL (AECImpZoneDef);
DWG_AEC_DECL (AECImpZoneStyle);
DWG_AEC_DECL (AECIndexSpecifier);
DWG_AEC_DECL (AECIndexSpecifierBoundaryEdge);
DWG_AEC_DECL (AECIndexSpecifierExplicit);
DWG_AEC_DECL (AECIndexSpecifierLocation);
DWG_AEC_DECL (AECInstanceBasedValue);
DWG_AEC_DECL (AECInterferenceEntityData);
DWG_AEC_DECL (AECInterferenceEntityProfileData);
DWG_AEC_DECL (AECLayerKeyDefinition);
DWG_AEC_DECL (AECLayoutCurveNode);
DWG_AEC_DECL (AECLayoutGrid2dCell);
DWG_AEC_DECL (AECLayoutGrid2dNode);
DWG_AEC_DECL (AECLayoutGrid3dCell);
DWG_AEC_DECL (AECLayoutGrid3dNode);
DWG_AEC_DECL (AECLayoutVolume);
DWG_AEC_DECL (AECLayoutGrid3dVolume);
DWG_AEC_DECL (AECLineWorkComponent);
DWG_AEC_DECL (AECLineWorkRule);
DWG_AEC_DECL (AECMvBlockAttribute);
DWG_AEC_DECL (AECMvBlockDispRepDef);
DWG_AEC_DECL (AECMvBlockViewDefinition);
DWG_AEC_DECL (AECMvBlockViewInstance);
DWG_AEC_DECL (AECOverride);
DWG_AEC_DECL (AECOverrideCalculationModifier);
DWG_AEC_DECL (AECOverrideCanBoundSpaces);
DWG_AEC_DECL (AECOverrideDispProps);
DWG_AEC_DECL (AECOverrideHatchAlignment);
DWG_AEC_DECL (AECOverrideMask);
DWG_AEC_DECL (AECOverrideMaterialAssignment);
DWG_AEC_DECL (AECOverrideScheduleDataLocation);
DWG_AEC_DECL (AECProperty);
DWG_AEC_DECL (AECPropertyDef);
DWG_AEC_DECL (AECPropertyDefAnchor);
DWG_AEC_DECL (AECPropertyDefClassification);
DWG_AEC_DECL (AECPropertyDefFormula);
DWG_AEC_DECL (AECPropertyDefGraphic);
DWG_AEC_DECL (AECPropertyDefLocation);
DWG_AEC_DECL (AECPropertyDefMaterial);
DWG_AEC_DECL (AECPropertyDefProject);
DWG_AEC_DECL (AECRailing);
DWG_AEC_DECL (AECRailingHeightInfo);
DWG_AEC_DECL (AECRailingLowerProfile);
DWG_AEC_DECL (AECRailingPost);
DWG_AEC_DECL (AECRoofComp);
DWG_AEC_DECL (AECSDbDispPropsMember);
DWG_AEC_DECL (AECSDbDispPropsMemberLogical);
DWG_AEC_DECL (AECSDbDispPropsMemberProjected);
DWG_AEC_DECL (AECSDbDispPropsMemberPlan);
DWG_AEC_DECL (AECSDbDispPropsMemberPlanSketch);
DWG_AEC_DECL (AECSDbDispRepMemberProjected);
DWG_AEC_DECL (AECSDbDispRepMemberElevationDesign);
DWG_AEC_DECL (AECSDbDispRepMemberElevationDetail);
DWG_AEC_DECL (AECSDbDispRepMemberLogical);
DWG_AEC_DECL (AECSDbDispRepMemberModel);
DWG_AEC_DECL (AECSDbDispRepMemberModelDesign);
DWG_AEC_DECL (AECSDbDispRepMemberModelDetail);
DWG_AEC_DECL (AECSDbDispRepMemberPlan);
DWG_AEC_DECL (AECSDbDispRepMemberPlan100);
DWG_AEC_DECL (AECSDbDispRepMemberPlan50);
DWG_AEC_DECL (AECSDbDispRepMemberPlanDesign);
DWG_AEC_DECL (AECSDbDispRepMemberPlanDetail);
DWG_AEC_DECL (AECSDbDispRepMemberPlanSketch);
DWG_AEC_DECL (AECSDbMember);
DWG_AEC_DECL (AECSDbMemberNodeShape);
DWG_AEC_DECL (AECSDbMemberStyle);
DWG_AEC_DECL (AECSDbVarsStructureBase);
DWG_AEC_DECL (AECSImpMember);
DWG_AEC_DECL (AECSImpMemberNodeShape);
DWG_AEC_DECL (AECSImpMemberStyle);
DWG_AEC_DECL (AECSMemberBodyModifier);
DWG_AEC_DECL (AECSMemberComponent);
DWG_AEC_DECL (AECSMemberInterference);
DWG_AEC_DECL (AECSMemberNodeComponent);
DWG_AEC_DECL (AECSMemberNodeId);
DWG_AEC_DECL (AECSMemberNodeShapeDef);
DWG_AEC_DECL (AECSTrimPlane);
DWG_AEC_DECL (AECScheduleTableCellFormat);
DWG_AEC_DECL (AECScheduleTableCellFormatOverride);
DWG_AEC_DECL (AECScheduleTableSorting);
DWG_AEC_DECL (AECScheduleTableStyleHeaderNode);
DWG_AEC_DECL (AECScheduleTableStyleColumn);
DWG_AEC_DECL (AECScheduleTableStyleHeaderTreeNode);
DWG_AEC_DECL (AECScheduleTableStyleHeaderTree);
DWG_AEC_DECL (AECSectionSegment);
DWG_AEC_DECL (AECSectionVertex);
DWG_AEC_DECL (AECSlabCustomGeometry);
DWG_AEC_DECL (AECSlabCustomGeometryBody);
DWG_AEC_DECL (AECSlabInterference);
DWG_AEC_DECL (AECSlabStyleComp);
DWG_AEC_DECL (AECSlabStyleCompInstanceBasedValue);
DWG_AEC_DECL (AECSlabStyleCompPos);
DWG_AEC_DECL (AECSpaceEdge);
DWG_AEC_DECL (AECSpaceJoint);
DWG_AEC_DECL (AECSpaceObject);
DWG_AEC_DECL (AECSpaceOverrideCalculationModifier);
DWG_AEC_DECL (AECSpaceSurface);
DWG_AEC_DECL (AECStairBodyModifier);
DWG_AEC_DECL (AECStairCalculatorData);
DWG_AEC_DECL (AECStairCalculatorLimits);
DWG_AEC_DECL (AECStairCompDef);
DWG_AEC_DECL (AECStairComponent);
DWG_AEC_DECL (AECStairCreator);
DWG_AEC_DECL (AECStairCreatorCustom);
DWG_AEC_DECL (AECStairCreatorMultiLanding);
DWG_AEC_DECL (AECStairCreatorSpiral);
DWG_AEC_DECL (AECStairCreatorUShaped);
DWG_AEC_DECL (AECStairCustomComponent);
DWG_AEC_DECL (AECStairCustomTreadDef);
DWG_AEC_DECL (AECStairFlight);
DWG_AEC_DECL (AECStairFlightSpan);
DWG_AEC_DECL (AECStairInterference);
DWG_AEC_DECL (AECStairStringerCompDef);
DWG_AEC_DECL (AECStairTurn);
DWG_AEC_DECL (AECStdSizeOpening);
DWG_AEC_DECL (AEC_OdGeCurve3d);
DWG_AEC_DECL (AECStorageArc);
DWG_AEC_DECL (AECStorageFace);
DWG_AEC_DECL (AECStorageHatch);
DWG_AEC_DECL (AECStoragePline);
DWG_AEC_DECL (AECStoragePoint);
DWG_AEC_DECL (AECStorageShell);
DWG_AEC_DECL (AECSubObj);
DWG_AEC_DECL (AECUnitVar);
DWG_AEC_DECL (AECViewRelatedOverride);
DWG_AEC_DECL (AECWallStyleOverride);
DWG_AEC_DECL (AECWallCleanupRadiusOverride);
DWG_AEC_DECL (AECWallCompOverride);
DWG_AEC_DECL (AECWallCustomGeometry);
DWG_AEC_DECL (AECWallCustomGeometryBody);
DWG_AEC_DECL (AECWallCustomGeometrySweep);
DWG_AEC_DECL (AECWallCutLine);
DWG_AEC_DECL (AECWallCutLineAnchor);
DWG_AEC_DECL (AECWallElev);
DWG_AEC_DECL (AECWallInterference);
DWG_AEC_DECL (AECWallMergeInfo);
DWG_AEC_DECL (AECWallModifier);
DWG_AEC_DECL (AECWallStyleComp);
DWG_AEC_DECL (AECWallStyleCompPos);
DWG_AEC_DECL (AECWallStyleEndcapOverride);
DWG_AEC_DECL (AECWallStylePriorityOverride);
DWG_AEC_DECL (AECWindowMuntinsBlock);
DWG_AEC_DECL (AECZoneInterferenceData);
DWG_AEC_DECL (AecCvViewSection);

#ifdef IS_DECODER
/* the class of a registered imp class id */
static Dwg_AEC_Type
aec_type_of_classid (const BITCODE_BS classid)
{
  switch (classid)
    {
    case 0:
      return DWG_AEC_TYPE_AECAnchorToCurveX;
    case 1:
      return DWG_AEC_TYPE_AECAnchorToCurveY;
    case 2:
      return DWG_AEC_TYPE_AECAnchorToCurveZ;
    case 3:
      return DWG_AEC_TYPE_AECBrepFacets;
    case 7:
      return DWG_AEC_TYPE_AECCustomGridNode;
    case 9:
      return DWG_AEC_TYPE_AECDispCompEnt;
    case 10:
      return DWG_AEC_TYPE_AECDispCompHatch;
    case 11:
      return DWG_AEC_TYPE_AECGeCompCurve2d;
    case 12:
      return DWG_AEC_TYPE_AECGeCustomGrid;
    case 13:
      return DWG_AEC_TYPE_AECGeCustomGridSegment;
    case 16:
      return DWG_AEC_TYPE_AECGeGridUVRadial;
    case 17:
      return DWG_AEC_TYPE_AECGeGridUVRect;
    case 19:
      return DWG_AEC_TYPE_AECGeGridUVWRect;
    case 20:
      return DWG_AEC_TYPE_AECGeNgCellAssignment;
    case 21:
      return DWG_AEC_TYPE_AECGeNestedGridDef;
    case 23:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy;
    case 24:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionManual;
    case 25:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef;
    case 26:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat;
    case 27:
      return DWG_AEC_TYPE_AECGeNestedGridEdgeDef;
    case 28:
      return DWG_AEC_TYPE_AECGeNestedGridSegment;
    case 29:
      return DWG_AEC_TYPE_AECGeNgCellMergeData;
    case 30:
      return DWG_AEC_TYPE_AECGePolyline2d;
    case 31:
      return DWG_AEC_TYPE_AECGeProfile;
    case 32:
      return DWG_AEC_TYPE_AECGeRing;
    case 33:
      return DWG_AEC_TYPE_AECGeSegment2d;
    case 35:
      return DWG_AEC_TYPE_AECGridAssemblyCell;
    case 36:
      return DWG_AEC_TYPE_AECGridAssemblyEdge;
    case 37:
      return DWG_AEC_TYPE_AECImpAnchor;
    case 38:
      return DWG_AEC_TYPE_AECImpAnchorEntToCurve;
    case 39:
      return DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly;
    case 40:
      return DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell;
    case 41:
      return DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode;
    case 42:
      return DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume;
    case 43:
      return DWG_AEC_TYPE_AECImpAnchorLeadEntToNode;
    case 44:
      return DWG_AEC_TYPE_AECImpAnchorToRef;
    case 45:
      return DWG_AEC_TYPE_AECImpArray;
    case 48:
      return DWG_AEC_TYPE_AECImpCamera;
    case 50:
      return DWG_AEC_TYPE_AECImpClipVol;
    case 51:
      return DWG_AEC_TYPE_AECImpClipVolRes;
    case 52:
      return DWG_AEC_TYPE_AECImpDictRecord;
    case 53:
      return DWG_AEC_TYPE_AECImpDispRepConfig;
    case 54:
      return DWG_AEC_TYPE_AECImpDispRepSet;
    case 56:
      return DWG_AEC_TYPE_AECImpEntRef;
    case 60:
      return DWG_AEC_TYPE_AECImpGridAssemblyStyle;
    case 61:
      return DWG_AEC_TYPE_AECImpLayerKeyStyle;
    case 62:
      return DWG_AEC_TYPE_AECImpLayoutCurve;
    case 63:
      return DWG_AEC_TYPE_AECImpLayoutGrid2d;
    case 64:
      return DWG_AEC_TYPE_AECImpLayoutGrid3d;
    case 66:
      return DWG_AEC_TYPE_AECImpMaskBlockDef;
    case 67:
      return DWG_AEC_TYPE_AECImpMaskBlockRef;
    case 70:
      return DWG_AEC_TYPE_AECImpMassElemArch;
    case 71:
      return DWG_AEC_TYPE_AECImpMassElemBarrelVault;
    case 72:
      return DWG_AEC_TYPE_AECImpMassElemBox;
    case 73:
      return DWG_AEC_TYPE_AECImpMassElemBRep;
    case 74:
      return DWG_AEC_TYPE_AECImpMassElemCone;
    case 75:
      return DWG_AEC_TYPE_AECImpMassElemCylinder;
    case 76:
      return DWG_AEC_TYPE_AECImpMassElemDome;
    case 77:
      return DWG_AEC_TYPE_AECImpMassElemDoric;
    case 78:
      return DWG_AEC_TYPE_AECImpMassElemExtrusion;
    case 79:
      return DWG_AEC_TYPE_AECImpMassElemGable;
    case 80:
      return DWG_AEC_TYPE_AECImpMassElemIsoc;
    case 81:
      return DWG_AEC_TYPE_AECImpMassElemPyramid;
    case 82:
      return DWG_AEC_TYPE_AECImpMassElemRevolution;
    case 83:
      return DWG_AEC_TYPE_AECImpMassElemRightTriangle;
    case 84:
      return DWG_AEC_TYPE_AECImpMassElemSphere;
    case 85:
      return DWG_AEC_TYPE_AECImpMassGroup;
    case 86:
      return DWG_AEC_TYPE_AECImpMvBlockDef;
    case 87:
      return DWG_AEC_TYPE_AECImpMvBlockRef;
    case 88:
      return DWG_AEC_TYPE_AECImpObj;
    case 89:
      return DWG_AEC_TYPE_AECImpPolygon;
    case 90:
      return DWG_AEC_TYPE_AECImpPolygonStyle;
    case 91:
      return DWG_AEC_TYPE_AECImpProfileDef;
    case 92:
      return DWG_AEC_TYPE_AECImpSlice;
    case 96:
      return DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge;
    case 97:
      return DWG_AEC_TYPE_AECIndexSpecifierExplicit;
    case 98:
      return DWG_AEC_TYPE_AECIndexSpecifierLocation;
    case 99:
      return DWG_AEC_TYPE_AECLayerKeyDefinition;
    case 101:
      return DWG_AEC_TYPE_AECLayoutCurveNode;
    case 102:
      return DWG_AEC_TYPE_AECLayoutGrid2dCell;
    case 103:
      return DWG_AEC_TYPE_AECLayoutGrid2dNode;
    case 104:
      return DWG_AEC_TYPE_AECLayoutGrid3dCell;
    case 105:
      return DWG_AEC_TYPE_AECLayoutGrid3dNode;
    case 106:
      return DWG_AEC_TYPE_AECLayoutGrid3dVolume;
    case 109:
      return DWG_AEC_TYPE_AECMvBlockAttribute;
    case 110:
      return DWG_AEC_TYPE_AECMvBlockDispRepDef;
    case 111:
      return DWG_AEC_TYPE_AECMvBlockViewDefinition;
    case 112:
      return DWG_AEC_TYPE_AECMvBlockViewInstance;
    case 114:
      return DWG_AEC_TYPE_AECOverrideDispProps;
    case 115:
      return DWG_AEC_TYPE_AECOverrideMask;
    case 116:
      return DWG_AEC_TYPE_AECStorageArc;
    case 117:
      return DWG_AEC_TYPE_AECStorageFace;
    case 118:
      return DWG_AEC_TYPE_AECStoragePline;
    case 119:
      return DWG_AEC_TYPE_AECStorageShell;
    case 122:
      return DWG_AEC_TYPE_AECSectionSegment;
    case 123:
      return DWG_AEC_TYPE_AECSectionVertex;
    case 124:
      return DWG_AEC_TYPE_AECImpAnchorMVBToUCS;
    case 125:
      return DWG_AEC_TYPE_AECDispComp2dSection;
    case 127:
      return DWG_AEC_TYPE_AECGaCleanupButt;
    case 128:
      return DWG_AEC_TYPE_AECGaCleanupMitreDouble;
    case 129:
      return DWG_AEC_TYPE_AECGaCleanupMitreSingle;
    case 130:
      return DWG_AEC_TYPE_AECGaComponentSet;
    case 131:
      return DWG_AEC_TYPE_AECGaInterference;
    case 132:
      return DWG_AEC_TYPE_AECGeCustomAssemblyDef;
    case 134:
      return DWG_AEC_TYPE_AECGeNgCellOverride;
    case 135:
      return DWG_AEC_TYPE_AECGeNgEdgeAssignment;
    case 136:
      return DWG_AEC_TYPE_AECGeNgEdgeOverride;
    case 137:
      return DWG_AEC_TYPE_AECGeNgEdgeProfileOverride;
    case 138:
      return DWG_AEC_TYPE_AECImp2dSection;
    case 139:
      return DWG_AEC_TYPE_AECImp2dSectionStyle;
    case 140:
      return DWG_AEC_TYPE_AECLineWorkComponent;
    case 141:
      return DWG_AEC_TYPE_AECLineWorkRule;
    case 147:
      return DWG_AEC_TYPE_AECImpBlockRefPathDictRec;
    case 148:
      return DWG_AEC_TYPE_AEC2dSectionHatchRegion;
    case 149:
      return DWG_AEC_TYPE_AEC2dSectionSegmentGroup;
    case 150:
      return DWG_AEC_TYPE_AECGeNgDivisionOverride;
    case 155:
      return DWG_AEC_TYPE_AECImpClassificationDef;
    case 156:
      return DWG_AEC_TYPE_AECImpClassificationSystemDef;
    case 163:
      return DWG_AEC_TYPE_AECImpMassElemStyle;
    case 164:
      return DWG_AEC_TYPE_AECImpMaterialDef;
    case 171:
      return DWG_AEC_TYPE_AECOverrideHatchAlignment;
    case 172:
      return DWG_AEC_TYPE_AECOverrideMaterialAssignment;
    case 174:
      return DWG_AEC_TYPE_AECStorageHatch;
    case 179:
      return DWG_AEC_TYPE_AECImpAnchorEntToEnt;
    case 180:
      return DWG_AEC_TYPE_AECInterferenceEntityData;
    case 181:
      return DWG_AEC_TYPE_AECImpPoint;
    case 183:
      return DWG_AEC_TYPE_AECAttributeAecId;
    case 184:
      return DWG_AEC_TYPE_AECImp2dSectionUnkSubObj;
    case 187:
      return DWG_AEC_TYPE_AECClassificationTree;
    case 188:
      return DWG_AEC_TYPE_AECImpListDefinition;
    case 189:
      return DWG_AEC_TYPE_AECDbObjectIdNotificationData;
    case 190:
      return DWG_AEC_TYPE_AECDisplayThemeCellFormat;
    case 191:
      return DWG_AEC_TYPE_AECDisplayThemeComponentBase;
    case 193:
      return DWG_AEC_TYPE_AECImpDisplayTheme;
    case 194:
      return DWG_AEC_TYPE_AECImpDisplayThemeStyle;
    case 196:
      return DWG_AEC_TYPE_AECOverrideCanBoundSpaces;
    case 197:
      return DWG_AEC_TYPE_AECAttributeUnknown1;
    case 198:
      return DWG_AEC_TYPE_AECGeometryVersionContainer;
    case 500:
      return DWG_AEC_TYPE_AECCustomOpeningBlock;
    case 501:
      return DWG_AEC_TYPE_AECCustomOpenFillerBlock;
    case 502:
      return DWG_AEC_TYPE_AECCustomDoorBlock;
    case 503:
      return DWG_AEC_TYPE_AECCustomWindowBlock;
    case 504:
      return DWG_AEC_TYPE_AECWindowMuntinsBlock;
    case 505:
      return DWG_AEC_TYPE_AECContentBlock;
    case 506:
      return DWG_AEC_TYPE_AECEdgeJointConnection;
    case 513:
      return DWG_AEC_TYPE_AECGeSlabLoop;
    case 514:
      return DWG_AEC_TYPE_AECGeNestedGridInfillArch;
    case 515:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionByRise;
    case 516:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights;
    case 517:
      return DWG_AEC_TYPE_AECGeRoofProfile;
    case 518:
      return DWG_AEC_TYPE_AECGeRoofBody;
    case 519:
      return DWG_AEC_TYPE_AECGeRoofFace;
    case 520:
      return DWG_AEC_TYPE_AECGeRoofLine;
    case 522:
      return DWG_AEC_TYPE_AECGeCompSegment;
    case 523:
      return DWG_AEC_TYPE_AECGeRoofSegment;
    case 524:
      return DWG_AEC_TYPE_AECGeSlabEdge;
    case 525:
      return DWG_AEC_TYPE_AECGeSlabFace;
    case 526:
      return DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary;
    case 527:
      return DWG_AEC_TYPE_AECImpAnchorEntToWall;
    case 528:
      return DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall;
    case 529:
      return DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall;
    case 530:
      return DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid;
    case 533:
      return DWG_AEC_TYPE_AECImpAnchorRailingToStair;
    case 534:
      return DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair;
    case 536:
      return DWG_AEC_TYPE_AECImpCleanupGroupDef;
    case 537:
      return DWG_AEC_TYPE_AECImpDoorStyle;
    case 538:
      return DWG_AEC_TYPE_AECImpEndcapStyle;
    case 539:
      return DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle;
    case 540:
      return DWG_AEC_TYPE_AECImpCurtainWallUnitStyle;
    case 541:
      return DWG_AEC_TYPE_AECImpWindowAssemblyStyle;
    case 542:
      return DWG_AEC_TYPE_AECImpSpaceStyle;
    case 543:
      return DWG_AEC_TYPE_AECImpStairStyle;
    case 544:
      return DWG_AEC_TYPE_AECImpRailingStyle;
    case 545:
      return DWG_AEC_TYPE_AECImpStdSizeOpeningList;
    case 546:
      return DWG_AEC_TYPE_AECImpWallModStyle;
    case 547:
      return DWG_AEC_TYPE_AECImpWallStyle;
    case 548:
      return DWG_AEC_TYPE_AECImpWindowStyle;
    case 549:
      return DWG_AEC_TYPE_AECImpDcContent;
    case 550:
      return DWG_AEC_TYPE_AECImpSlabStyle;
    case 551:
      return DWG_AEC_TYPE_AECImpSlabEdgeStyle;
    case 552:
      return DWG_AEC_TYPE_AECImpCurtainWallLayout;
    case 553:
      return DWG_AEC_TYPE_AECImpCurtainWallUnit;
    case 554:
      return DWG_AEC_TYPE_AECImpWindowAssembly;
    case 555:
      return DWG_AEC_TYPE_AECImpSpace;
    case 558:
      return DWG_AEC_TYPE_AECImpDoor;
    case 559:
      return DWG_AEC_TYPE_AECImpWindow;
    case 560:
      return DWG_AEC_TYPE_AECImpOpening;
    case 561:
      return DWG_AEC_TYPE_AECImpRailing;
    case 562:
      return DWG_AEC_TYPE_AECImpRoof;
    case 563:
      return DWG_AEC_TYPE_AECImpSlab;
    case 565:
      return DWG_AEC_TYPE_AECImpSpaceBoundary;
    case 566:
      return DWG_AEC_TYPE_AECImpStair;
    case 568:
      return DWG_AEC_TYPE_AECImpWallArc;
    case 569:
      return DWG_AEC_TYPE_AECImpWallLinear;
    case 570:
      return DWG_AEC_TYPE_AECImpRail;
    case 572:
      return DWG_AEC_TYPE_AECImpRailingVerticalCompMassing;
    case 574:
      return DWG_AEC_TYPE_AECCustomRailingBlock;
    case 575:
      return DWG_AEC_TYPE_AECCustomRailingProfile;
    case 576:
      return DWG_AEC_TYPE_AECImpStairCalculatorData;
    case 577:
      return DWG_AEC_TYPE_AECImpStairCalculatorLimits;
    case 582:
      return DWG_AEC_TYPE_AECRailing;
    case 583:
      return DWG_AEC_TYPE_AECRailingLowerProfile;
    case 585:
      return DWG_AEC_TYPE_AECBaluster;
    case 586:
      return DWG_AEC_TYPE_AECRailingPost;
    case 587:
      return DWG_AEC_TYPE_AECImpRailingPostDef;
    case 588:
      return DWG_AEC_TYPE_AECRoofComp;
    case 589:
      return DWG_AEC_TYPE_AECSpaceEdge;
    case 591:
      return DWG_AEC_TYPE_AECSpaceJoint;
    case 592:
      return DWG_AEC_TYPE_AECSpaceObject;
    case 593:
      return DWG_AEC_TYPE_AECStairCalculatorData;
    case 594:
      return DWG_AEC_TYPE_AECStairCalculatorLimits;
    case 596:
      return DWG_AEC_TYPE_AECStairStringerCompDef;
    case 598:
      return DWG_AEC_TYPE_AECStairCreatorMultiLanding;
    case 599:
      return DWG_AEC_TYPE_AECStairCreatorSpiral;
    case 600:
      return DWG_AEC_TYPE_AECStairCreatorUShaped;
    case 635:
      return DWG_AEC_TYPE_AECStairFlight;
    case 636:
      return DWG_AEC_TYPE_AECStairTurn;
    case 639:
      return DWG_AEC_TYPE_AECImpStairFlightLinear;
    case 640:
      return DWG_AEC_TYPE_AECImpStairFlightArc;
    case 641:
      return DWG_AEC_TYPE_AECImpStairTurn;
    case 642:
      return DWG_AEC_TYPE_AECStdSizeOpening;
    case 644:
      return DWG_AEC_TYPE_AECWallCustomGeometryBody;
    case 645:
      return DWG_AEC_TYPE_AECWallCustomGeometrySweep;
    case 646:
      return DWG_AEC_TYPE_AECWallCutLine;
    case 647:
      return DWG_AEC_TYPE_AECWallCutLineAnchor;
    case 648:
      return DWG_AEC_TYPE_AECWallElev;
    case 649:
      return DWG_AEC_TYPE_AECWallMergeInfo;
    case 650:
      return DWG_AEC_TYPE_AECWallInterference;
    case 651:
      return DWG_AEC_TYPE_AECWallModifier;
    case 652:
      return DWG_AEC_TYPE_AECWallStyleComp;
    case 653:
      return DWG_AEC_TYPE_AECWallStyleCompPos;
    case 655:
      return DWG_AEC_TYPE_AECWallStyleEndcapOverride;
    case 656:
      return DWG_AEC_TYPE_AECWallStylePriorityOverride;
    case 657:
      return DWG_AEC_TYPE_AECWallCleanupRadiusOverride;
    case 658:
      return DWG_AEC_TYPE_AECSlabStyleComp;
    case 659:
      return DWG_AEC_TYPE_AECSlabInterference;
    case 660:
      return DWG_AEC_TYPE_AECDispCompGaCustom;
    case 661:
      return DWG_AEC_TYPE_AECGaCustomBlock;
    case 662:
      return DWG_AEC_TYPE_AECGeNestedGridDivisionPline;
    case 664:
      return DWG_AEC_TYPE_AECDoorMuntinsBlock;
    case 670:
      return DWG_AEC_TYPE_AECImpAnchorEntToStairLanding;
    case 671:
      return DWG_AEC_TYPE_AECImpAnchorRailingToObjects;
    case 674:
      return DWG_AEC_TYPE_AECImpOpeningEndcapStyle;
    case 689:
      return DWG_AEC_TYPE_AECStairFlightSpan;
    case 696:
      return DWG_AEC_TYPE_AECStairCreatorCustom;
    case 697:
      return DWG_AEC_TYPE_AECImpStairCustomComponent;
    case 698:
      return DWG_AEC_TYPE_AECStairCustomTreadDef;
    case 699:
      return DWG_AEC_TYPE_AECSlabStyleCompPos;
    case 702:
      return DWG_AEC_TYPE_AECSlabCustomGeometryBody;
    case 703:
      return DWG_AEC_TYPE_AECSpaceSurface;
    case 704:
      return DWG_AEC_TYPE_AECSpaceSurfaceComponent;
    case 705:
      return DWG_AEC_TYPE_AECStairCustomComponent;
    case 707:
      return DWG_AEC_TYPE_AECImpSpaceModifier;
    case 708:
      return DWG_AEC_TYPE_AECImpZone;
    case 709:
      return DWG_AEC_TYPE_AECImpZoneDef;
    case 711:
      return DWG_AEC_TYPE_AECImpZoneStyle;
    case 712:
      return DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier;
    case 713:
      return DWG_AEC_TYPE_AECZoneDefNode;
    case 716:
      return DWG_AEC_TYPE_AECWallCompOverride;
    case 720:
      return DWG_AEC_TYPE_AECImpSpaceFreeform;
    case 722:
      return DWG_AEC_TYPE_AECImpSpaceExtrusion;
    case 723:
      return DWG_AEC_TYPE_AECImpSpace2d;
    case 1000:
      return DWG_AEC_TYPE_AECImpAnchorTagToEnt;
    case 1001:
      return DWG_AEC_TYPE_AECImpPropertySet;
    case 1002:
      return DWG_AEC_TYPE_AECImpPropertySetDef;
    case 1003:
      return DWG_AEC_TYPE_AECImpScheduleDataFormat;
    case 1006:
      return DWG_AEC_TYPE_AECProperty;
    case 1007:
      return DWG_AEC_TYPE_AECPropertyDef;
    case 1008:
      return DWG_AEC_TYPE_AECImpPropSetOverrideContainer;
    case 1009:
      return DWG_AEC_TYPE_AECOverrideScheduleDataLocation;
    case 1010:
      return DWG_AEC_TYPE_AECPropertyDefClassification;
    case 1011:
      return DWG_AEC_TYPE_AECPropertyDefFormula;
    case 1012:
      return DWG_AEC_TYPE_AECPropertyDefLocation;
    case 1013:
      return DWG_AEC_TYPE_AECPropertyDefMaterial;
    case 1014:
      return DWG_AEC_TYPE_AECPropertyDefProject;
    case 1015:
      return DWG_AEC_TYPE_AECFormulaDataProp;
    case 1016:
      return DWG_AEC_TYPE_AECFormulaDataQuantity;
    case 1018:
      return DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule;
    case 1019:
      return DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt;
    case 1020:
      return DWG_AEC_TYPE_AECPropertyDefAnchor;
    case 1021:
      return DWG_AEC_TYPE_AECPropertyDefGraphic;
    case 1500:
      return DWG_AEC_TYPE_AECImpScheduleTable;
    case 1501:
      return DWG_AEC_TYPE_AECImpScheduleTableStyle;
    case 1502:
      return DWG_AEC_TYPE_AECScheduleTableCellFormat;
    case 1503:
      return DWG_AEC_TYPE_AECScheduleTableCellFormatOverride;
    case 1504:
      return DWG_AEC_TYPE_AECScheduleTableSorting;
    case 1505:
      return DWG_AEC_TYPE_AECScheduleTableStyleColumn;
    case 1507:
      return DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree;
    case 1508:
      return DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode;
    case 2502:
      return DWG_AEC_TYPE_AECStairInterference;
    case 2503:
      return DWG_AEC_TYPE_AECStairBodyModifier;
    case 5000:
      return DWG_AEC_TYPE_AECImpDimensionGroup;
    case 5002:
      return DWG_AEC_TYPE_AECImpDimensionStyle;
    case 5003:
      return DWG_AEC_TYPE_AECImpAssociativeDimensionChain;
    case 5004:
      return DWG_AEC_TYPE_AECImpAnchorToNRef;
    case 5005:
      return DWG_AEC_TYPE_AECViewRelatedOverride;
    case 5006:
      return DWG_AEC_TYPE_AECDimensionOverrideExtLine;
    case 5007:
      return DWG_AEC_TYPE_AECDimensionOverrideSegment;
    case 5008:
      return DWG_AEC_TYPE_AECDimensionOverrideDataOffset;
    case 5009:
      return DWG_AEC_TYPE_AECDimensionOverrideDataText;
    case 5010:
      return DWG_AEC_TYPE_AECDimensionOverrideDataVisibility;
    case 5011:
      return DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine;
    case 5012:
      return DWG_AEC_TYPE_AECDimensionOverrideKeySegment;
    case 5013:
      return DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex;
    case 5014:
      return DWG_AEC_TYPE_AECDimensionOverrideDimTarget;
    case 5015:
      return DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions;
    case 5017:
      return DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents;
    case 5021:
      return DWG_AEC_TYPE_AECImpAnchorPointToEnt;
    case 5500:
      return DWG_AEC_TYPE_AECImpAreaGroupDef;
    case 5501:
      return DWG_AEC_TYPE_AECImpArea;
    case 5502:
      return DWG_AEC_TYPE_AECImpAreaStyle;
    case 5503:
      return DWG_AEC_TYPE_AECImpAreaProposalNames;
    case 5504:
      return DWG_AEC_TYPE_AECImpAreaModifier;
    case 5505:
      return DWG_AEC_TYPE_AECImpAreaGroupStyle;
    case 5506:
      return DWG_AEC_TYPE_AECImpAreaGroup;
    case 5508:
      return DWG_AEC_TYPE_AECAreaGroupDefNode;
    case 5510:
      return DWG_AEC_TYPE_AECOverrideCalculationModifier;
    case 20003:
      return DWG_AEC_TYPE_AECCustomMemberBlock;
    case 20015:
      return DWG_AEC_TYPE_AECSImpMember;
    case 20016:
      return DWG_AEC_TYPE_AECSImpMemberNodeShape;
    case 20017:
      return DWG_AEC_TYPE_AECSImpMemberStyle;
    case 20022:
      return DWG_AEC_TYPE_AECSMemberComponent;
    case 20023:
      return DWG_AEC_TYPE_AECSMemberNodeComponent;
    case 20024:
      return DWG_AEC_TYPE_AECSMemberNodeId;
    case 20025:
      return DWG_AEC_TYPE_AECSMemberNodeShapeDef;
    case 20026:
      return DWG_AEC_TYPE_AECSTrimPlane;
    case 20027:
      return DWG_AEC_TYPE_AECSMemberBodyModifier;
    case 20028:
      return DWG_AEC_TYPE_AECSMemberInterference;
    default:
      return AEC_EXT_TYPE_OF_CLASSID (classid);
    }
}

static const struct aec_classname
{
  const char *const name;
  const Dwg_AEC_Type type;
} aec_classnames[] = {
  { "AECAttributeUnknown1", DWG_AEC_TYPE_AECAttributeUnknown1 },
  { "AECDimensionOverrideDimTarget", DWG_AEC_TYPE_AECDimensionOverrideDimTarget },
  { "AECDimensionOverrideKeyDimTarget", DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget },
  { "AECDimensionOverrideKeyDimTargetComponents", DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents },
  { "AECImp2dSectionUnkSubObj", DWG_AEC_TYPE_AECImp2dSectionUnkSubObj },
  { "AECImpObj", DWG_AEC_TYPE_AECSpaceSurfaceData },
  { "Aec2dSectionHatchRegion", DWG_AEC_TYPE_AEC2dSectionHatchRegion },
  { "Aec2dSectionSegmentGroup", DWG_AEC_TYPE_AEC2dSectionSegmentGroup },
  { "AecAbstractTreeNodeSpace", DWG_AEC_TYPE_AECAbstractTreeNodeSpace },
  { "AecAnchorToCurveX", DWG_AEC_TYPE_AECAnchorToCurveX },
  { "AecAnchorToCurveY", DWG_AEC_TYPE_AECAnchorToCurveY },
  { "AecAnchorToCurveZ", DWG_AEC_TYPE_AECAnchorToCurveZ },
  { "AecAreaGroupDefNode", DWG_AEC_TYPE_AECAreaGroupDefNode },
  { "AecAttribute", DWG_AEC_TYPE_AECAttribute },
  { "AecAttributeAecId", DWG_AEC_TYPE_AECAttributeAecId },
  { "AecBaluster", DWG_AEC_TYPE_AECBaluster },
  { "AecBrepFacets", DWG_AEC_TYPE_AECBrepFacets },
  { "AecClassificationArray", DWG_AEC_TYPE_AECClassificationArray },
  { "AecClassificationTree", DWG_AEC_TYPE_AECClassificationTree },
  { "AecContentBlock", DWG_AEC_TYPE_AECContentBlock },
  { "AecCustomDoorBlock", DWG_AEC_TYPE_AECCustomDoorBlock },
  { "AecCustomGridNode", DWG_AEC_TYPE_AECCustomGridNode },
  { "AecCustomMemberBlock", DWG_AEC_TYPE_AECCustomMemberBlock },
  { "AecCustomOpenFillerBlock", DWG_AEC_TYPE_AECCustomOpenFillerBlock },
  { "AecCustomOpeningBlock", DWG_AEC_TYPE_AECCustomOpeningBlock },
  { "AecCustomRailingBlock", DWG_AEC_TYPE_AECCustomRailingBlock },
  { "AecCustomRailingProfile", DWG_AEC_TYPE_AECCustomRailingProfile },
  { "AecCustomRailingRepresentation", DWG_AEC_TYPE_AECCustomRailingRepresentation },
  { "AecCustomWindowBlock", DWG_AEC_TYPE_AECCustomWindowBlock },
  { "AecDbObjectIdNotificationData", DWG_AEC_TYPE_AECDbObjectIdNotificationData },
  { "AecDimensionOverride", DWG_AEC_TYPE_AECDimensionOverride },
  { "AecDimensionOverrideData", DWG_AEC_TYPE_AECDimensionOverrideData },
  { "AecDimensionOverrideDataOffset", DWG_AEC_TYPE_AECDimensionOverrideDataOffset },
  { "AecDimensionOverrideDataTargetExtLinePositions", DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions },
  { "AecDimensionOverrideDataText", DWG_AEC_TYPE_AECDimensionOverrideDataText },
  { "AecDimensionOverrideDataVisibility", DWG_AEC_TYPE_AECDimensionOverrideDataVisibility },
  { "AecDimensionOverrideExtLine", DWG_AEC_TYPE_AECDimensionOverrideExtLine },
  { "AecDimensionOverrideKeyExtensionLine", DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine },
  { "AecDimensionOverrideKeyLogical", DWG_AEC_TYPE_AECDimensionOverrideKeyLogical },
  { "AecDimensionOverrideKeySegment", DWG_AEC_TYPE_AECDimensionOverrideKeySegment },
  { "AecDimensionOverrideKeySegmentAtIndex", DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex },
  { "AecDimensionOverrideSegment", DWG_AEC_TYPE_AECDimensionOverrideSegment },
  { "AecDispComp", DWG_AEC_TYPE_AECDispComp },
  { "AecDispComp2dSection", DWG_AEC_TYPE_AECDispComp2dSection },
  { "AecDispCompEnt", DWG_AEC_TYPE_AECDispCompEnt },
  { "AecDispCompGaCustom", DWG_AEC_TYPE_AECDispCompGaCustom },
  { "AecDispCompHatch", DWG_AEC_TYPE_AECDispCompHatch },
  { "AecDisplayThemeCellFormat", DWG_AEC_TYPE_AECDisplayThemeCellFormat },
  { "AecDisplayThemeComponentBase", DWG_AEC_TYPE_AECDisplayThemeComponentBase },
  { "AecDisplayThemeRuleBase", DWG_AEC_TYPE_AECDisplayThemeRuleBase },
  { "AecDisplayThemeScheduleDataRule", DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule },
  { "AecDoorMuntinsBlock", DWG_AEC_TYPE_AECDoorMuntinsBlock },
  { "AecEdgeJointConnection", DWG_AEC_TYPE_AECEdgeJointConnection },
  { "AecFormulaDataProp", DWG_AEC_TYPE_AECFormulaDataProp },
  { "AecFormulaDataQuantity", DWG_AEC_TYPE_AECFormulaDataQuantity },
  { "AecFreeformSpaceSurface", DWG_AEC_TYPE_AECFreeformSpaceSurface },
  { "AecFreeformSpaceSurfaceComponent", DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent },
  { "AecFreeformSpaceSurfaceCurved", DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved },
  { "AecFreeformSpaceSurfaceCylinder", DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder },
  { "AecFreeformSpaceSurfacePlane", DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane },
  { "AecGaCleanup", DWG_AEC_TYPE_AECGaCleanup },
  { "AecGaCleanupButt", DWG_AEC_TYPE_AECGaCleanupButt },
  { "AecGaCleanupMitreDouble", DWG_AEC_TYPE_AECGaCleanupMitreDouble },
  { "AecGaCleanupMitreSingle", DWG_AEC_TYPE_AECGaCleanupMitreSingle },
  { "AecGaComponentSet", DWG_AEC_TYPE_AECGaComponentSet },
  { "AecGaCustomBlock", DWG_AEC_TYPE_AECGaCustomBlock },
  { "AecGaInterference", DWG_AEC_TYPE_AECGaInterference },
  { "AecGeCompCurve2d", DWG_AEC_TYPE_AECGeCompCurve2d },
  { "AecGeCompSegment", DWG_AEC_TYPE_AECGeCompSegment },
  { "AecGeCustomAssemblyDef", DWG_AEC_TYPE_AECGeCustomAssemblyDef },
  { "AecGeCustomGrid", DWG_AEC_TYPE_AECGeCustomGrid },
  { "AecGeCustomGridSegment", DWG_AEC_TYPE_AECGeCustomGridSegment },
  { "AecGeGridAssemblyDef", DWG_AEC_TYPE_AECGeGridAssemblyDef },
  { "AecGeGridUV", DWG_AEC_TYPE_AECGeGridUV },
  { "AecGeGridUVRadial", DWG_AEC_TYPE_AECGeGridUVRadial },
  { "AecGeGridUVRect", DWG_AEC_TYPE_AECGeGridUVRect },
  { "AecGeGridUVW", DWG_AEC_TYPE_AECGeGridUVW },
  { "AecGeGridUVWRect", DWG_AEC_TYPE_AECGeGridUVWRect },
  { "AecGeNestedGridDef", DWG_AEC_TYPE_AECGeNestedGridDef },
  { "AecGeNestedGridDivision", DWG_AEC_TYPE_AECGeNestedGridDivision },
  { "AecGeNestedGridDivisionByBaseHeights", DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights },
  { "AecGeNestedGridDivisionByRise", DWG_AEC_TYPE_AECGeNestedGridDivisionByRise },
  { "AecGeNestedGridDivisionDivideBy", DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy },
  { "AecGeNestedGridDivisionManual", DWG_AEC_TYPE_AECGeNestedGridDivisionManual },
  { "AecGeNestedGridDivisionManualEdgeDef", DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef },
  { "AecGeNestedGridDivisionPline", DWG_AEC_TYPE_AECGeNestedGridDivisionPline },
  { "AecGeNestedGridDivisionRepeat", DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat },
  { "AecGeNestedGridEdgeDef", DWG_AEC_TYPE_AECGeNestedGridEdgeDef },
  { "AecGeNestedGridInfillArch", DWG_AEC_TYPE_AECGeNestedGridInfillArch },
  { "AecGeNestedGridInfillDef", DWG_AEC_TYPE_AECGeNestedGridInfillDef },
  { "AecGeNestedGridSegment", DWG_AEC_TYPE_AECGeNestedGridSegment },
  { "AecGeNgCellAssignment", DWG_AEC_TYPE_AECGeNgCellAssignment },
  { "AecGeNgCellMergeData", DWG_AEC_TYPE_AECGeNgCellMergeData },
  { "AecGeNgCellOverride", DWG_AEC_TYPE_AECGeNgCellOverride },
  { "AecGeNgDivisionOverride", DWG_AEC_TYPE_AECGeNgDivisionOverride },
  { "AecGeNgEdgeAssignment", DWG_AEC_TYPE_AECGeNgEdgeAssignment },
  { "AecGeNgEdgeOverride", DWG_AEC_TYPE_AECGeNgEdgeOverride },
  { "AecGeNgEdgeProfileOverride", DWG_AEC_TYPE_AECGeNgEdgeProfileOverride },
  { "AecGePolyline2d", DWG_AEC_TYPE_AECGePolyline2d },
  { "AecGeProfile", DWG_AEC_TYPE_AECGeProfile },
  { "AecGeRing", DWG_AEC_TYPE_AECGeRing },
  { "AecGeRoofBody", DWG_AEC_TYPE_AECGeRoofBody },
  { "AecGeRoofFace", DWG_AEC_TYPE_AECGeRoofFace },
  { "AecGeRoofLine", DWG_AEC_TYPE_AECGeRoofLine },
  { "AecGeRoofProfile", DWG_AEC_TYPE_AECGeRoofProfile },
  { "AecGeRoofSegment", DWG_AEC_TYPE_AECGeRoofSegment },
  { "AecGeRoofSolution", DWG_AEC_TYPE_AECGeRoofSolution },
  { "AecGeSegment2d", DWG_AEC_TYPE_AECGeSegment2d },
  { "AecGeSlabEdge", DWG_AEC_TYPE_AECGeSlabEdge },
  { "AecGeSlabFace", DWG_AEC_TYPE_AECGeSlabFace },
  { "AecGeSlabLoop", DWG_AEC_TYPE_AECGeSlabLoop },
  { "AecGeometryVersionContainer", DWG_AEC_TYPE_AECGeometryVersionContainer },
  { "AecGraphicsStorage", DWG_AEC_TYPE_AECGraphicsStorage },
  { "AecGridAssemblyCell", DWG_AEC_TYPE_AECGridAssemblyCell },
  { "AecGridAssemblyEdge", DWG_AEC_TYPE_AECGridAssemblyEdge },
  { "AecImp2dSection", DWG_AEC_TYPE_AECImp2dSection },
  { "AecImp2dSectionStyle", DWG_AEC_TYPE_AECImp2dSectionStyle },
  { "AecImpAnchor", DWG_AEC_TYPE_AECImpAnchor },
  { "AecImpAnchorBubToColumnGrid", DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid },
  { "AecImpAnchorEntToCurve", DWG_AEC_TYPE_AECImpAnchorEntToCurve },
  { "AecImpAnchorEntToEnt", DWG_AEC_TYPE_AECImpAnchorEntToEnt },
  { "AecImpAnchorEntToGridAssembly", DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly },
  { "AecImpAnchorEntToLayoutCell", DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell },
  { "AecImpAnchorEntToLayoutNode", DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode },
  { "AecImpAnchorEntToLayoutVolume", DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume },
  { "AecImpAnchorEntToSpaceBoundary", DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary },
  { "AecImpAnchorEntToStairLanding", DWG_AEC_TYPE_AECImpAnchorEntToStairLanding },
  { "AecImpAnchorEntToWall", DWG_AEC_TYPE_AECImpAnchorEntToWall },
  { "AecImpAnchorExtendedTagToEnt", DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt },
  { "AecImpAnchorFreeRailingToStair", DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair },
  { "AecImpAnchorLeadEntToNode", DWG_AEC_TYPE_AECImpAnchorLeadEntToNode },
  { "AecImpAnchorMVBToUCS", DWG_AEC_TYPE_AECImpAnchorMVBToUCS },
  { "AecImpAnchorOpeningBaseToWall", DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall },
  { "AecImpAnchorPointToEnt", DWG_AEC_TYPE_AECImpAnchorPointToEnt },
  { "AecImpAnchorRailing", DWG_AEC_TYPE_AECImpAnchorRailing },
  { "AecImpAnchorRailingToObjects", DWG_AEC_TYPE_AECImpAnchorRailingToObjects },
  { "AecImpAnchorRailingToStair", DWG_AEC_TYPE_AECImpAnchorRailingToStair },
  { "AecImpAnchorTagToEnt", DWG_AEC_TYPE_AECImpAnchorTagToEnt },
  { "AecImpAnchorToNRef", DWG_AEC_TYPE_AECImpAnchorToNRef },
  { "AecImpAnchorToRef", DWG_AEC_TYPE_AECImpAnchorToRef },
  { "AecImpAnchorWinAssemblyToWall", DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall },
  { "AecImpArea", DWG_AEC_TYPE_AECImpArea },
  { "AecImpAreaGroup", DWG_AEC_TYPE_AECImpAreaGroup },
  { "AecImpAreaGroupDef", DWG_AEC_TYPE_AECImpAreaGroupDef },
  { "AecImpAreaGroupStyle", DWG_AEC_TYPE_AECImpAreaGroupStyle },
  { "AecImpAreaModifier", DWG_AEC_TYPE_AECImpAreaModifier },
  { "AecImpAreaProposalNames", DWG_AEC_TYPE_AECImpAreaProposalNames },
  { "AecImpAreaStyle", DWG_AEC_TYPE_AECImpAreaStyle },
  { "AecImpArray", DWG_AEC_TYPE_AECImpArray },
  { "AecImpAssociativeDimensionChain", DWG_AEC_TYPE_AECImpAssociativeDimensionChain },
  { "AecImpBlockRef", DWG_AEC_TYPE_AECImpBlockRef },
  { "AecImpBlockRefPathDictRec", DWG_AEC_TYPE_AECImpBlockRefPathDictRec },
  { "AecImpBody", DWG_AEC_TYPE_AECImpBody },
  { "AecImpCamera", DWG_AEC_TYPE_AECImpCamera },
  { "AecImpCellLayoutTool", DWG_AEC_TYPE_AECImpCellLayoutTool },
  { "AecImpClassificationDef", DWG_AEC_TYPE_AECImpClassificationDef },
  { "AecImpClassificationSystemDef", DWG_AEC_TYPE_AECImpClassificationSystemDef },
  { "AecImpCleanupGroupDef", DWG_AEC_TYPE_AECImpCleanupGroupDef },
  { "AecImpClipVol", DWG_AEC_TYPE_AECImpClipVol },
  { "AecImpClipVolRes", DWG_AEC_TYPE_AECImpClipVolRes },
  { "AecImpCurtainWallLayout", DWG_AEC_TYPE_AECImpCurtainWallLayout },
  { "AecImpCurtainWallLayoutStyle", DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle },
  { "AecImpCurtainWallUnit", DWG_AEC_TYPE_AECImpCurtainWallUnit },
  { "AecImpCurtainWallUnitStyle", DWG_AEC_TYPE_AECImpCurtainWallUnitStyle },
  { "AecImpDcContent", DWG_AEC_TYPE_AECImpDcContent },
  { "AecImpDictRecord", DWG_AEC_TYPE_AECImpDictRecord },
  { "AecImpDimensionChain", DWG_AEC_TYPE_AECImpDimensionChain },
  { "AecImpDimensionGroup", DWG_AEC_TYPE_AECImpDimensionGroup },
  { "AecImpDimensionStyle", DWG_AEC_TYPE_AECImpDimensionStyle },
  { "AecImpDispRepConfig", DWG_AEC_TYPE_AECImpDispRepConfig },
  { "AecImpDispRepSet", DWG_AEC_TYPE_AECImpDispRepSet },
  { "AecImpDisplayTheme", DWG_AEC_TYPE_AECImpDisplayTheme },
  { "AecImpDisplayThemeStyle", DWG_AEC_TYPE_AECImpDisplayThemeStyle },
  { "AecImpDoor", DWG_AEC_TYPE_AECImpDoor },
  { "AecImpDoorStyle", DWG_AEC_TYPE_AECImpDoorStyle },
  { "AecImpEndcapStyle", DWG_AEC_TYPE_AECImpEndcapStyle },
  { "AecImpEnt", DWG_AEC_TYPE_AECImpEnt },
  { "AecImpEntRef", DWG_AEC_TYPE_AECImpEntRef },
  { "AecImpGeo", DWG_AEC_TYPE_AECImpGeo },
  { "AecImpGridAssembly", DWG_AEC_TYPE_AECImpGridAssembly },
  { "AecImpGridAssemblyStyle", DWG_AEC_TYPE_AECImpGridAssemblyStyle },
  { "AecImpLayerKeyStyle", DWG_AEC_TYPE_AECImpLayerKeyStyle },
  { "AecImpLayoutCurve", DWG_AEC_TYPE_AECImpLayoutCurve },
  { "AecImpLayoutGrid2d", DWG_AEC_TYPE_AECImpLayoutGrid2d },
  { "AecImpLayoutGrid3d", DWG_AEC_TYPE_AECImpLayoutGrid3d },
  { "AecImpLayoutTool", DWG_AEC_TYPE_AECImpLayoutTool },
  { "AecImpListDefinition", DWG_AEC_TYPE_AECImpListDefinition },
  { "AecImpMaskBlockDef", DWG_AEC_TYPE_AECImpMaskBlockDef },
  { "AecImpMaskBlockRef", DWG_AEC_TYPE_AECImpMaskBlockRef },
  { "AecImpMassElem", DWG_AEC_TYPE_AECImpMassElem },
  { "AecImpMassElemArch", DWG_AEC_TYPE_AECImpMassElemArch },
  { "AecImpMassElemBRep", DWG_AEC_TYPE_AECImpMassElemBRep },
  { "AecImpMassElemBarrelVault", DWG_AEC_TYPE_AECImpMassElemBarrelVault },
  { "AecImpMassElemBox", DWG_AEC_TYPE_AECImpMassElemBox },
  { "AecImpMassElemCone", DWG_AEC_TYPE_AECImpMassElemCone },
  { "AecImpMassElemCylinder", DWG_AEC_TYPE_AECImpMassElemCylinder },
  { "AecImpMassElemDome", DWG_AEC_TYPE_AECImpMassElemDome },
  { "AecImpMassElemDoric", DWG_AEC_TYPE_AECImpMassElemDoric },
  { "AecImpMassElemExtrusion", DWG_AEC_TYPE_AECImpMassElemExtrusion },
  { "AecImpMassElemGable", DWG_AEC_TYPE_AECImpMassElemGable },
  { "AecImpMassElemIsoc", DWG_AEC_TYPE_AECImpMassElemIsoc },
  { "AecImpMassElemPyramid", DWG_AEC_TYPE_AECImpMassElemPyramid },
  { "AecImpMassElemRevolution", DWG_AEC_TYPE_AECImpMassElemRevolution },
  { "AecImpMassElemRightTriangle", DWG_AEC_TYPE_AECImpMassElemRightTriangle },
  { "AecImpMassElemSphere", DWG_AEC_TYPE_AECImpMassElemSphere },
  { "AecImpMassElemStyle", DWG_AEC_TYPE_AECImpMassElemStyle },
  { "AecImpMassGroup", DWG_AEC_TYPE_AECImpMassGroup },
  { "AecImpMaterialDef", DWG_AEC_TYPE_AECImpMaterialDef },
  { "AecImpMvBlockDef", DWG_AEC_TYPE_AECImpMvBlockDef },
  { "AecImpMvBlockRef", DWG_AEC_TYPE_AECImpMvBlockRef },
  { "AecImpObj", DWG_AEC_TYPE_AECImpObj },
  { "AecImpOpenFiller", DWG_AEC_TYPE_AECImpOpenFiller },
  { "AecImpOpening", DWG_AEC_TYPE_AECImpOpening },
  { "AecImpOpeningBase", DWG_AEC_TYPE_AECImpOpeningBase },
  { "AecImpOpeningEndcapStyle", DWG_AEC_TYPE_AECImpOpeningEndcapStyle },
  { "AecImpPoint", DWG_AEC_TYPE_AECImpPoint },
  { "AecImpPolygon", DWG_AEC_TYPE_AECImpPolygon },
  { "AecImpPolygonStyle", DWG_AEC_TYPE_AECImpPolygonStyle },
  { "AecImpProfileDef", DWG_AEC_TYPE_AECImpProfileDef },
  { "AecImpPropSetOverrideContainer", DWG_AEC_TYPE_AECImpPropSetOverrideContainer },
  { "AecImpPropertySet", DWG_AEC_TYPE_AECImpPropertySet },
  { "AecImpPropertySetDef", DWG_AEC_TYPE_AECImpPropertySetDef },
  { "AecImpRail", DWG_AEC_TYPE_AECImpRail },
  { "AecImpRailing", DWG_AEC_TYPE_AECImpRailing },
  { "AecImpRailingPostDef", DWG_AEC_TYPE_AECImpRailingPostDef },
  { "AecImpRailingStyle", DWG_AEC_TYPE_AECImpRailingStyle },
  { "AecImpRailingVerticalCompMassing", DWG_AEC_TYPE_AECImpRailingVerticalCompMassing },
  { "AecImpRailingVerticalComponent", DWG_AEC_TYPE_AECImpRailingVerticalComponent },
  { "AecImpRoof", DWG_AEC_TYPE_AECImpRoof },
  { "AecImpScheduleDataFormat", DWG_AEC_TYPE_AECImpScheduleDataFormat },
  { "AecImpScheduleTable", DWG_AEC_TYPE_AECImpScheduleTable },
  { "AecImpScheduleTableStyle", DWG_AEC_TYPE_AECImpScheduleTableStyle },
  { "AecImpSlab", DWG_AEC_TYPE_AECImpSlab },
  { "AecImpSlabEdgeStyle", DWG_AEC_TYPE_AECImpSlabEdgeStyle },
  { "AecImpSlabStyle", DWG_AEC_TYPE_AECImpSlabStyle },
  { "AecImpSlice", DWG_AEC_TYPE_AECImpSlice },
  { "AecImpSpace", DWG_AEC_TYPE_AECImpSpace },
  { "AecImpSpace2d", DWG_AEC_TYPE_AECImpSpace2d },
  { "AecImpSpaceBoundary", DWG_AEC_TYPE_AECImpSpaceBoundary },
  { "AecImpSpaceExtrusion", DWG_AEC_TYPE_AECImpSpaceExtrusion },
  { "AecImpSpaceFreeform", DWG_AEC_TYPE_AECImpSpaceFreeform },
  { "AecImpSpaceModifier", DWG_AEC_TYPE_AECImpSpaceModifier },
  { "AecImpSpaceProfileBased", DWG_AEC_TYPE_AECImpSpaceProfileBased },
  { "AecImpSpaceStyle", DWG_AEC_TYPE_AECImpSpaceStyle },
  { "AecImpStair", DWG_AEC_TYPE_AECImpStair },
  { "AecImpStairCalculatorData", DWG_AEC_TYPE_AECImpStairCalculatorData },
  { "AecImpStairCalculatorLimits", DWG_AEC_TYPE_AECImpStairCalculatorLimits },
  { "AecImpStairComponent", DWG_AEC_TYPE_AECImpStairComponent },
  { "AecImpStairCustomComponent", DWG_AEC_TYPE_AECImpStairCustomComponent },
  { "AecImpStairFlight", DWG_AEC_TYPE_AECImpStairFlight },
  { "AecImpStairFlightArc", DWG_AEC_TYPE_AECImpStairFlightArc },
  { "AecImpStairFlightLinear", DWG_AEC_TYPE_AECImpStairFlightLinear },
  { "AecImpStairStyle", DWG_AEC_TYPE_AECImpStairStyle },
  { "AecImpStairTurn", DWG_AEC_TYPE_AECImpStairTurn },
  { "AecImpStdSizeOpeningList", DWG_AEC_TYPE_AECImpStdSizeOpeningList },
  { "AecImpTree", DWG_AEC_TYPE_AECImpTree },
  { "AecImpVolumeLayoutTool", DWG_AEC_TYPE_AECImpVolumeLayoutTool },
  { "AecImpWall", DWG_AEC_TYPE_AECImpWall },
  { "AecImpWallArc", DWG_AEC_TYPE_AECImpWallArc },
  { "AecImpWallCompOverride", DWG_AEC_TYPE_AECWallCompOverride },
  { "AecImpWallLinear", DWG_AEC_TYPE_AECImpWallLinear },
  { "AecImpWallModStyle", DWG_AEC_TYPE_AECImpWallModStyle },
  { "AecImpWallStyle", DWG_AEC_TYPE_AECImpWallStyle },
  { "AecImpWindow", DWG_AEC_TYPE_AECImpWindow },
  { "AecImpWindowAssembly", DWG_AEC_TYPE_AECImpWindowAssembly },
  { "AecImpWindowAssemblyStyle", DWG_AEC_TYPE_AECImpWindowAssemblyStyle },
  { "AecImpWindowStyle", DWG_AEC_TYPE_AECImpWindowStyle },
  { "AecImpZone", DWG_AEC_TYPE_AECImpZone },
  { "AecImpZoneDef", DWG_AEC_TYPE_AECImpZoneDef },
  { "AecImpZoneDefNode", DWG_AEC_TYPE_AECImpZoneDefNode },
  { "AecImpZoneStyle", DWG_AEC_TYPE_AECImpZoneStyle },
  { "AecIndexSpecifier", DWG_AEC_TYPE_AECIndexSpecifier },
  { "AecIndexSpecifierBoundaryEdge", DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge },
  { "AecIndexSpecifierExplicit", DWG_AEC_TYPE_AECIndexSpecifierExplicit },
  { "AecIndexSpecifierLocation", DWG_AEC_TYPE_AECIndexSpecifierLocation },
  { "AecInstanceBasedValue", DWG_AEC_TYPE_AECInstanceBasedValue },
  { "AecInterferenceEntityData", DWG_AEC_TYPE_AECInterferenceEntityData },
  { "AecInterferenceEntityProfileData", DWG_AEC_TYPE_AECInterferenceEntityProfileData },
  { "AecLayerKeyDefinition", DWG_AEC_TYPE_AECLayerKeyDefinition },
  { "AecLayoutCell", DWG_AEC_TYPE_AECLayoutCell },
  { "AecLayoutCurveNode", DWG_AEC_TYPE_AECLayoutCurveNode },
  { "AecLayoutGrid2dCell", DWG_AEC_TYPE_AECLayoutGrid2dCell },
  { "AecLayoutGrid2dNode", DWG_AEC_TYPE_AECLayoutGrid2dNode },
  { "AecLayoutGrid3dCell", DWG_AEC_TYPE_AECLayoutGrid3dCell },
  { "AecLayoutGrid3dNode", DWG_AEC_TYPE_AECLayoutGrid3dNode },
  { "AecLayoutGrid3dVolume", DWG_AEC_TYPE_AECLayoutGrid3dVolume },
  { "AecLayoutNode", DWG_AEC_TYPE_AECLayoutNode },
  { "AecLayoutVolume", DWG_AEC_TYPE_AECLayoutVolume },
  { "AecLineWorkComponent", DWG_AEC_TYPE_AECLineWorkComponent },
  { "AecLineWorkRule", DWG_AEC_TYPE_AECLineWorkRule },
  { "AecMuntinsBlock", DWG_AEC_TYPE_AECMuntinsBlock },
  { "AecMvBlockAttribute", DWG_AEC_TYPE_AECMvBlockAttribute },
  { "AecMvBlockDispRepDef", DWG_AEC_TYPE_AECMvBlockDispRepDef },
  { "AecMvBlockViewDefinition", DWG_AEC_TYPE_AECMvBlockViewDefinition },
  { "AecMvBlockViewInstance", DWG_AEC_TYPE_AECMvBlockViewInstance },
  { "AecOverride", DWG_AEC_TYPE_AECOverride },
  { "AecOverrideCalculationModifier", DWG_AEC_TYPE_AECOverrideCalculationModifier },
  { "AecOverrideCanBoundSpaces", DWG_AEC_TYPE_AECOverrideCanBoundSpaces },
  { "AecOverrideDispProps", DWG_AEC_TYPE_AECOverrideDispProps },
  { "AecOverrideHatchAlignment", DWG_AEC_TYPE_AECOverrideHatchAlignment },
  { "AecOverrideMask", DWG_AEC_TYPE_AECOverrideMask },
  { "AecOverrideMaterialAssignment", DWG_AEC_TYPE_AECOverrideMaterialAssignment },
  { "AecOverrideScheduleDataLocation", DWG_AEC_TYPE_AECOverrideScheduleDataLocation },
  { "AecProperty", DWG_AEC_TYPE_AECProperty },
  { "AecPropertyDef", DWG_AEC_TYPE_AECPropertyDef },
  { "AecPropertyDefAnchor", DWG_AEC_TYPE_AECPropertyDefAnchor },
  { "AecPropertyDefClassification", DWG_AEC_TYPE_AECPropertyDefClassification },
  { "AecPropertyDefFormula", DWG_AEC_TYPE_AECPropertyDefFormula },
  { "AecPropertyDefGraphic", DWG_AEC_TYPE_AECPropertyDefGraphic },
  { "AecPropertyDefLocation", DWG_AEC_TYPE_AECPropertyDefLocation },
  { "AecPropertyDefMaterial", DWG_AEC_TYPE_AECPropertyDefMaterial },
  { "AecPropertyDefProject", DWG_AEC_TYPE_AECPropertyDefProject },
  { "AecRailing", DWG_AEC_TYPE_AECRailing },
  { "AecRailingHeightInfo", DWG_AEC_TYPE_AECRailingHeightInfo },
  { "AecRailingLowerProfile", DWG_AEC_TYPE_AECRailingLowerProfile },
  { "AecRailingPost", DWG_AEC_TYPE_AECRailingPost },
  { "AecRailingVerticalComponent", DWG_AEC_TYPE_AECRailingVerticalComponent },
  { "AecRoofComp", DWG_AEC_TYPE_AECRoofComp },
  { "AecScheduleTableCellFormat", DWG_AEC_TYPE_AECScheduleTableCellFormat },
  { "AecScheduleTableCellFormatOverride", DWG_AEC_TYPE_AECScheduleTableCellFormatOverride },
  { "AecScheduleTableSorting", DWG_AEC_TYPE_AECScheduleTableSorting },
  { "AecScheduleTableStyleColumn", DWG_AEC_TYPE_AECScheduleTableStyleColumn },
  { "AecScheduleTableStyleHeaderTree", DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree },
  { "AecScheduleTableStyleHeaderTreeNode", DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode },
  { "AecSectionSegment", DWG_AEC_TYPE_AECSectionSegment },
  { "AecSectionVertex", DWG_AEC_TYPE_AECSectionVertex },
  { "AecSlabCustomGeometry", DWG_AEC_TYPE_AECSlabCustomGeometry },
  { "AecSlabCustomGeometryBody", DWG_AEC_TYPE_AECSlabCustomGeometryBody },
  { "AecSlabInterference", DWG_AEC_TYPE_AECSlabInterference },
  { "AecSlabStyleComp", DWG_AEC_TYPE_AECSlabStyleComp },
  { "AecSlabStyleCompInstanceBasedValue", DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue },
  { "AecSlabStyleCompPos", DWG_AEC_TYPE_AECSlabStyleCompPos },
  { "AecSpaceEdge", DWG_AEC_TYPE_AECSpaceEdge },
  { "AecSpaceGraph", DWG_AEC_TYPE_AECSpaceGraph },
  { "AecSpaceJoint", DWG_AEC_TYPE_AECSpaceJoint },
  { "AecSpaceObject", DWG_AEC_TYPE_AECSpaceObject },
  { "AecSpaceOverrideCalculationModifier", DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier },
  { "AecSpaceSurface", DWG_AEC_TYPE_AECSpaceSurface },
  { "AecSpaceSurfaceComponent", DWG_AEC_TYPE_AECSpaceSurfaceComponent },
  { "AecStairBodyModifier", DWG_AEC_TYPE_AECStairBodyModifier },
  { "AecStairCalculatorData", DWG_AEC_TYPE_AECStairCalculatorData },
  { "AecStairCalculatorLimits", DWG_AEC_TYPE_AECStairCalculatorLimits },
  { "AecStairCompDef", DWG_AEC_TYPE_AECStairCompDef },
  { "AecStairComponent", DWG_AEC_TYPE_AECStairComponent },
  { "AecStairCreator", DWG_AEC_TYPE_AECStairCreator },
  { "AecStairCreatorCustom", DWG_AEC_TYPE_AECStairCreatorCustom },
  { "AecStairCreatorMultiLanding", DWG_AEC_TYPE_AECStairCreatorMultiLanding },
  { "AecStairCreatorSpiral", DWG_AEC_TYPE_AECStairCreatorSpiral },
  { "AecStairCreatorUShaped", DWG_AEC_TYPE_AECStairCreatorUShaped },
  { "AecStairCustomComponent", DWG_AEC_TYPE_AECStairCustomComponent },
  { "AecStairCustomTreadDef", DWG_AEC_TYPE_AECStairCustomTreadDef },
  { "AecStairFlight", DWG_AEC_TYPE_AECStairFlight },
  { "AecStairFlightSpan", DWG_AEC_TYPE_AECStairFlightSpan },
  { "AecStairInterference", DWG_AEC_TYPE_AECStairInterference },
  { "AecStairStringerCompDef", DWG_AEC_TYPE_AECStairStringerCompDef },
  { "AecStairTurn", DWG_AEC_TYPE_AECStairTurn },
  { "AecStdSizeOpening", DWG_AEC_TYPE_AECStdSizeOpening },
  { "AecStorageArc", DWG_AEC_TYPE_AECStorageArc },
  { "AecStorageFace", DWG_AEC_TYPE_AECStorageFace },
  { "AecStorageHatch", DWG_AEC_TYPE_AECStorageHatch },
  { "AecStoragePline", DWG_AEC_TYPE_AECStoragePline },
  { "AecStoragePoint", DWG_AEC_TYPE_AECStoragePoint },
  { "AecStorageShell", DWG_AEC_TYPE_AECStorageShell },
  { "AecUnitType", DWG_AEC_TYPE_AECUnitType },
  { "AecUnitVar", DWG_AEC_TYPE_AECUnitVar },
  { "AecViewRelatedOverride", DWG_AEC_TYPE_AECViewRelatedOverride },
  { "AecWallCleanupRadiusOverride", DWG_AEC_TYPE_AECWallCleanupRadiusOverride },
  { "AecWallCustomGeometry", DWG_AEC_TYPE_AECWallCustomGeometry },
  { "AecWallCustomGeometryBody", DWG_AEC_TYPE_AECWallCustomGeometryBody },
  { "AecWallCustomGeometrySweep", DWG_AEC_TYPE_AECWallCustomGeometrySweep },
  { "AecWallCutLine", DWG_AEC_TYPE_AECWallCutLine },
  { "AecWallCutLineAnchor", DWG_AEC_TYPE_AECWallCutLineAnchor },
  { "AecWallElev", DWG_AEC_TYPE_AECWallElev },
  { "AecWallInterference", DWG_AEC_TYPE_AECWallInterference },
  { "AecWallMergeInfo", DWG_AEC_TYPE_AECWallMergeInfo },
  { "AecWallModifier", DWG_AEC_TYPE_AECWallModifier },
  { "AecWallStyleComp", DWG_AEC_TYPE_AECWallStyleComp },
  { "AecWallStyleCompPos", DWG_AEC_TYPE_AECWallStyleCompPos },
  { "AecWallStyleEndcapOverride", DWG_AEC_TYPE_AECWallStyleEndcapOverride },
  { "AecWallStyleOverride", DWG_AEC_TYPE_AECWallStyleOverride },
  { "AecWallStylePriorityOverride", DWG_AEC_TYPE_AECWallStylePriorityOverride },
  { "AecWindowMuntinsBlock", DWG_AEC_TYPE_AECWindowMuntinsBlock },
  { "AecZoneDefNode", DWG_AEC_TYPE_AECZoneDefNode },
  { "AecZoneInterferenceData", DWG_AEC_TYPE_AECZoneInterferenceData },
  { "AecsImpMember", DWG_AEC_TYPE_AECSImpMember },
  { "AecsImpMemberNodeShape", DWG_AEC_TYPE_AECSImpMemberNodeShape },
  { "AecsImpMemberStyle", DWG_AEC_TYPE_AECSImpMemberStyle },
  { "AecsMemberBodyModifier", DWG_AEC_TYPE_AECSMemberBodyModifier },
  { "AecsMemberComponent", DWG_AEC_TYPE_AECSMemberComponent },
  { "AecsMemberInterference", DWG_AEC_TYPE_AECSMemberInterference },
  { "AecsMemberNodeComponent", DWG_AEC_TYPE_AECSMemberNodeComponent },
  { "AecsMemberNodeId", DWG_AEC_TYPE_AECSMemberNodeId },
  { "AecsMemberNodeShapeDef", DWG_AEC_TYPE_AECSMemberNodeShapeDef },
  { "AecsTrimPlane", DWG_AEC_TYPE_AECSTrimPlane },
};

static size_t
aec_sizeof (const Dwg_AEC_Type type)
{
  switch (type)
    {
    case DWG_AEC_TYPE_ACAECBinRecord:
      return sizeof (Dwg_ACAECBinRecord);
    case DWG_AEC_TYPE_AEC2dSectionHatchRegion:
      return sizeof (Dwg_AEC2dSectionHatchRegion);
    case DWG_AEC_TYPE_AEC2dSectionSegmentGroup:
      return sizeof (Dwg_AEC2dSectionSegmentGroup);
    case DWG_AEC_TYPE_AECAbstractTreeNode:
      return sizeof (Dwg_AECAbstractTreeNode);
    case DWG_AEC_TYPE_AECAbstractTreeNodeSpace:
      return sizeof (Dwg_AECAbstractTreeNodeSpace);
    case DWG_AEC_TYPE_AECAnchorToCurveX:
      return sizeof (Dwg_AECAnchorToCurveX);
    case DWG_AEC_TYPE_AECAnchorToCurveY:
      return sizeof (Dwg_AECAnchorToCurveY);
    case DWG_AEC_TYPE_AECAnchorToCurveZ:
      return sizeof (Dwg_AECAnchorToCurveZ);
    case DWG_AEC_TYPE_AECAreaGroupDefNode:
      return sizeof (Dwg_AECAreaGroupDefNode);
    case DWG_AEC_TYPE_AECAttribute:
      return sizeof (Dwg_AECAttribute);
    case DWG_AEC_TYPE_AECAttributeAecId:
      return sizeof (Dwg_AECAttributeAecId);
    case DWG_AEC_TYPE_AECAttributeUnknown1:
      return sizeof (Dwg_AECAttributeUnknown1);
    case DWG_AEC_TYPE_AECBaluster:
      return sizeof (Dwg_AECBaluster);
    case DWG_AEC_TYPE_AECBrepFacets:
      return sizeof (Dwg_AECBrepFacets);
    case DWG_AEC_TYPE_AECCDbContour:
      return sizeof (Dwg_AECCDbContour);
    case DWG_AEC_TYPE_AECCDbContourStyle:
      return sizeof (Dwg_AECCDbContourStyle);
    case DWG_AEC_TYPE_AECCDbPoint:
      return sizeof (Dwg_AECCDbPoint);
    case DWG_AEC_TYPE_AECCDbViewContour:
      return sizeof (Dwg_AECCDbViewContour);
    case DWG_AEC_TYPE_AECCDbViewPoint:
      return sizeof (Dwg_AECCDbViewPoint);
    case DWG_AEC_TYPE_AECCImpContour:
      return sizeof (Dwg_AECCImpContour);
    case DWG_AEC_TYPE_AECCImpContourStyle:
      return sizeof (Dwg_AECCImpContourStyle);
    case DWG_AEC_TYPE_AECCImpPoint:
      return sizeof (Dwg_AECCImpPoint);
    case DWG_AEC_TYPE_AECCViewGrade:
      return sizeof (Dwg_AECCViewGrade);
    case DWG_AEC_TYPE_AECClassificationArray:
      return sizeof (Dwg_AECClassificationArray);
    case DWG_AEC_TYPE_AECClassificationTree:
      return sizeof (Dwg_AECClassificationTree);
    case DWG_AEC_TYPE_AECContentBlock:
      return sizeof (Dwg_AECContentBlock);
    case DWG_AEC_TYPE_AECCustomDoorBlock:
      return sizeof (Dwg_AECCustomDoorBlock);
    case DWG_AEC_TYPE_AECCustomGridNode:
      return sizeof (Dwg_AECCustomGridNode);
    case DWG_AEC_TYPE_AECCustomMemberBlock:
      return sizeof (Dwg_AECCustomMemberBlock);
    case DWG_AEC_TYPE_AECCustomOpenFillerBlock:
      return sizeof (Dwg_AECCustomOpenFillerBlock);
    case DWG_AEC_TYPE_AECCustomOpeningBlock:
      return sizeof (Dwg_AECCustomOpeningBlock);
    case DWG_AEC_TYPE_AECCustomRailingBlock:
      return sizeof (Dwg_AECCustomRailingBlock);
    case DWG_AEC_TYPE_AECCustomRailingProfile:
      return sizeof (Dwg_AECCustomRailingProfile);
    case DWG_AEC_TYPE_AECCustomRailingRepresentation:
      return sizeof (Dwg_AECCustomRailingRepresentation);
    case DWG_AEC_TYPE_AECCustomWindowBlock:
      return sizeof (Dwg_AECCustomWindowBlock);
    case DWG_AEC_TYPE_AECDb2dSection:
      return sizeof (Dwg_AECDb2dSection);
    case DWG_AEC_TYPE_AECDb2dSectionStyle:
      return sizeof (Dwg_AECDb2dSectionStyle);
    case DWG_AEC_TYPE_AECDbAnchor:
      return sizeof (Dwg_AECDbAnchor);
    case DWG_AEC_TYPE_AECDbAnchorBubToColumnGrid:
      return sizeof (Dwg_AECDbAnchorBubToColumnGrid);
    case DWG_AEC_TYPE_AECDbAnchorEntToCurve:
      return sizeof (Dwg_AECDbAnchorEntToCurve);
    case DWG_AEC_TYPE_AECDbAnchorEntToEnt:
      return sizeof (Dwg_AECDbAnchorEntToEnt);
    case DWG_AEC_TYPE_AECDbAnchorEntToGridAssembly:
      return sizeof (Dwg_AECDbAnchorEntToGridAssembly);
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutCell:
      return sizeof (Dwg_AECDbAnchorEntToLayoutCell);
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutNode:
      return sizeof (Dwg_AECDbAnchorEntToLayoutNode);
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutVolume:
      return sizeof (Dwg_AECDbAnchorEntToLayoutVolume);
    case DWG_AEC_TYPE_AECDbAnchorEntToStairLanding:
      return sizeof (Dwg_AECDbAnchorEntToStairLanding);
    case DWG_AEC_TYPE_AECDbAnchorEntToWall:
      return sizeof (Dwg_AECDbAnchorEntToWall);
    case DWG_AEC_TYPE_AECDbAnchorExtendedTagToEnt:
      return sizeof (Dwg_AECDbAnchorExtendedTagToEnt);
    case DWG_AEC_TYPE_AECDbAnchorFreeRailingToStair:
      return sizeof (Dwg_AECDbAnchorFreeRailingToStair);
    case DWG_AEC_TYPE_AECDbAnchorLeadEntToNode:
      return sizeof (Dwg_AECDbAnchorLeadEntToNode);
    case DWG_AEC_TYPE_AECDbAnchorMVBToUCS:
      return sizeof (Dwg_AECDbAnchorMVBToUCS);
    case DWG_AEC_TYPE_AECDbAnchorOpeningBaseToWall:
      return sizeof (Dwg_AECDbAnchorOpeningBaseToWall);
    case DWG_AEC_TYPE_AECDbAnchorPointToEnt:
      return sizeof (Dwg_AECDbAnchorPointToEnt);
    case DWG_AEC_TYPE_AECDbAnchorRailing:
      return sizeof (Dwg_AECDbAnchorRailing);
    case DWG_AEC_TYPE_AECDbAnchorRailingToObjects:
      return sizeof (Dwg_AECDbAnchorRailingToObjects);
    case DWG_AEC_TYPE_AECDbAnchorRailingToStair:
      return sizeof (Dwg_AECDbAnchorRailingToStair);
    case DWG_AEC_TYPE_AECDbAnchorTagToEnt:
      return sizeof (Dwg_AECDbAnchorTagToEnt);
    case DWG_AEC_TYPE_AECDbAnchorToNRef:
      return sizeof (Dwg_AECDbAnchorToNRef);
    case DWG_AEC_TYPE_AECDbAnchorToRef:
      return sizeof (Dwg_AECDbAnchorToRef);
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTrans:
      return sizeof (Dwg_AECDbAnchorToRefFreeTrans);
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTransOpening:
      return sizeof (Dwg_AECDbAnchorToRefFreeTransOpening);
    case DWG_AEC_TYPE_AECDbAnchorToSpaceBoundary:
      return sizeof (Dwg_AECDbAnchorToSpaceBoundary);
    case DWG_AEC_TYPE_AECDbAnchorWinAssemblyToWall:
      return sizeof (Dwg_AECDbAnchorWinAssemblyToWall);
    case DWG_AEC_TYPE_AECDbArea:
      return sizeof (Dwg_AECDbArea);
    case DWG_AEC_TYPE_AECDbAreaGroup:
      return sizeof (Dwg_AECDbAreaGroup);
    case DWG_AEC_TYPE_AECDbAreaGroupDef:
      return sizeof (Dwg_AECDbAreaGroupDef);
    case DWG_AEC_TYPE_AECDbAreaGroupStyle:
      return sizeof (Dwg_AECDbAreaGroupStyle);
    case DWG_AEC_TYPE_AECDbAreaModifier:
      return sizeof (Dwg_AECDbAreaModifier);
    case DWG_AEC_TYPE_AECDbAreaProposalNames:
      return sizeof (Dwg_AECDbAreaProposalNames);
    case DWG_AEC_TYPE_AECDbAreaStyle:
      return sizeof (Dwg_AECDbAreaStyle);
    case DWG_AEC_TYPE_AECDbBdgElevLine:
      return sizeof (Dwg_AECDbBdgElevLine);
    case DWG_AEC_TYPE_AECDbBdgSection:
      return sizeof (Dwg_AECDbBdgSection);
    case DWG_AEC_TYPE_AECDbBdgSectionLine:
      return sizeof (Dwg_AECDbBdgSectionLine);
    case DWG_AEC_TYPE_AECDbBlockRef:
      return sizeof (Dwg_AECDbBlockRef);
    case DWG_AEC_TYPE_AECDbBlockRefPath:
      return sizeof (Dwg_AECDbBlockRefPath);
    case DWG_AEC_TYPE_AECDbBlockRefPathDictRec:
      return sizeof (Dwg_AECDbBlockRefPathDictRec);
    case DWG_AEC_TYPE_AECDbCamera:
      return sizeof (Dwg_AECDbCamera);
    case DWG_AEC_TYPE_AECDbCeilingGrid:
      return sizeof (Dwg_AECDbCeilingGrid);
    case DWG_AEC_TYPE_AECDbCellLayoutTool:
      return sizeof (Dwg_AECDbCellLayoutTool);
    case DWG_AEC_TYPE_AECDbClassificationDef:
      return sizeof (Dwg_AECDbClassificationDef);
    case DWG_AEC_TYPE_AECDbClassificationSystemDef:
      return sizeof (Dwg_AECDbClassificationSystemDef);
    case DWG_AEC_TYPE_AECDbCleanupGroupDef:
      return sizeof (Dwg_AECDbCleanupGroupDef);
    case DWG_AEC_TYPE_AECDbClipVol:
      return sizeof (Dwg_AECDbClipVol);
    case DWG_AEC_TYPE_AECDbClipVolRes:
      return sizeof (Dwg_AECDbClipVolRes);
    case DWG_AEC_TYPE_AECDbColumnGrid:
      return sizeof (Dwg_AECDbColumnGrid);
    case DWG_AEC_TYPE_AECDbContour:
      return sizeof (Dwg_AECDbContour);
    case DWG_AEC_TYPE_AECDbCurtainWallLayout:
      return sizeof (Dwg_AECDbCurtainWallLayout);
    case DWG_AEC_TYPE_AECDbCurtainWallLayoutStyle:
      return sizeof (Dwg_AECDbCurtainWallLayoutStyle);
    case DWG_AEC_TYPE_AECDbCurtainWallUnit:
      return sizeof (Dwg_AECDbCurtainWallUnit);
    case DWG_AEC_TYPE_AECDbCurtainWallUnitStyle:
      return sizeof (Dwg_AECDbCurtainWallUnitStyle);
    case DWG_AEC_TYPE_AECDbDcContent:
      return sizeof (Dwg_AECDbDcContent);
    case DWG_AEC_TYPE_AECDbDictRecord:
      return sizeof (Dwg_AECDbDictRecord);
    case DWG_AEC_TYPE_AECDbDimensionGroup:
      return sizeof (Dwg_AECDbDimensionGroup);
    case DWG_AEC_TYPE_AECDbDimensionGroupOverride:
      return sizeof (Dwg_AECDbDimensionGroupOverride);
    case DWG_AEC_TYPE_AECDbDimensionStyle:
      return sizeof (Dwg_AECDbDimensionStyle);
    case DWG_AEC_TYPE_AECDbDispProps:
      return sizeof (Dwg_AECDbDispProps);
    case DWG_AEC_TYPE_AECDbDispProps2dSection:
      return sizeof (Dwg_AECDbDispProps2dSection);
    case DWG_AEC_TYPE_AECDbDispPropsArea:
      return sizeof (Dwg_AECDbDispPropsArea);
    case DWG_AEC_TYPE_AECDbDispPropsAreaDecomposed:
      return sizeof (Dwg_AECDbDispPropsAreaDecomposed);
    case DWG_AEC_TYPE_AECDbDispPropsAreaGroup:
      return sizeof (Dwg_AECDbDispPropsAreaGroup);
    case DWG_AEC_TYPE_AECDbDispPropsCamera:
      return sizeof (Dwg_AECDbDispPropsCamera);
    case DWG_AEC_TYPE_AECDbDispPropsClipVol:
      return sizeof (Dwg_AECDbDispPropsClipVol);
    case DWG_AEC_TYPE_AECDbDispPropsClipVolResSubDiv:
      return sizeof (Dwg_AECDbDispPropsClipVolResSubDiv);
    case DWG_AEC_TYPE_AECDbDispPropsDimGroup:
      return sizeof (Dwg_AECDbDispPropsDimGroup);
    case DWG_AEC_TYPE_AECDbDispPropsDisplayTheme:
      return sizeof (Dwg_AECDbDispPropsDisplayTheme);
    case DWG_AEC_TYPE_AECDbDispPropsDoor:
      return sizeof (Dwg_AECDbDispPropsDoor);
    case DWG_AEC_TYPE_AECDbDispPropsDoorNominal:
      return sizeof (Dwg_AECDbDispPropsDoorNominal);
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan100:
      return sizeof (Dwg_AECDbDispPropsDoorPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan50:
      return sizeof (Dwg_AECDbDispPropsDoorPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlanGer:
      return sizeof (Dwg_AECDbDispPropsDoorPlanGer);
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdPlan:
      return sizeof (Dwg_AECDbDispPropsDoorThresholdPlan);
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdSymbolPlan:
      return sizeof (Dwg_AECDbDispPropsDoorThresholdSymbolPlan);
    case DWG_AEC_TYPE_AECDbDispPropsEditInPlaceProfile:
      return sizeof (Dwg_AECDbDispPropsEditInPlaceProfile);
    case DWG_AEC_TYPE_AECDbDispPropsEnt:
      return sizeof (Dwg_AECDbDispPropsEnt);
    case DWG_AEC_TYPE_AECDbDispPropsEntRef:
      return sizeof (Dwg_AECDbDispPropsEntRef);
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyModel:
      return sizeof (Dwg_AECDbDispPropsGridAssemblyModel);
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyPlan:
      return sizeof (Dwg_AECDbDispPropsGridAssemblyPlan);
    case DWG_AEC_TYPE_AECDbDispPropsLayoutCurve:
      return sizeof (Dwg_AECDbDispPropsLayoutCurve);
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid2d:
      return sizeof (Dwg_AECDbDispPropsLayoutGrid2d);
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid3d:
      return sizeof (Dwg_AECDbDispPropsLayoutGrid3d);
    case DWG_AEC_TYPE_AECDbDispPropsMaskBlock:
      return sizeof (Dwg_AECDbDispPropsMaskBlock);
    case DWG_AEC_TYPE_AECDbDispPropsMassElem:
      return sizeof (Dwg_AECDbDispPropsMassElem);
    case DWG_AEC_TYPE_AECDbDispPropsMassElemPlanCommon:
      return sizeof (Dwg_AECDbDispPropsMassElemPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsMassGroup:
      return sizeof (Dwg_AECDbDispPropsMassGroup);
    case DWG_AEC_TYPE_AECDbDispPropsMassGroupPlanCommon:
      return sizeof (Dwg_AECDbDispPropsMassGroupPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsMaterial:
      return sizeof (Dwg_AECDbDispPropsMaterial);
    case DWG_AEC_TYPE_AECDbDispPropsOpening:
      return sizeof (Dwg_AECDbDispPropsOpening);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningBase:
      return sizeof (Dwg_AECDbDispPropsOpeningBase);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommon:
      return sizeof (Dwg_AECDbDispPropsOpeningPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommonHatched:
      return sizeof (Dwg_AECDbDispPropsOpeningPlanCommonHatched);
    case DWG_AEC_TYPE_AECDbDispPropsOpeningSillPlan:
      return sizeof (Dwg_AECDbDispPropsOpeningSillPlan);
    case DWG_AEC_TYPE_AECDbDispPropsPolygonModel:
      return sizeof (Dwg_AECDbDispPropsPolygonModel);
    case DWG_AEC_TYPE_AECDbDispPropsPolygonTrueColour:
      return sizeof (Dwg_AECDbDispPropsPolygonTrueColour);
    case DWG_AEC_TYPE_AECDbDispPropsProfileBased:
      return sizeof (Dwg_AECDbDispPropsProfileBased);
    case DWG_AEC_TYPE_AECDbDispPropsRailingModel:
      return sizeof (Dwg_AECDbDispPropsRailingModel);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan:
      return sizeof (Dwg_AECDbDispPropsRailingPlan);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan100:
      return sizeof (Dwg_AECDbDispPropsRailingPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan50:
      return sizeof (Dwg_AECDbDispPropsRailingPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlanCommon:
      return sizeof (Dwg_AECDbDispPropsRailingPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsRoof:
      return sizeof (Dwg_AECDbDispPropsRoof);
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlab:
      return sizeof (Dwg_AECDbDispPropsRoofSlab);
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlabPlan:
      return sizeof (Dwg_AECDbDispPropsRoofSlabPlan);
    case DWG_AEC_TYPE_AECDbDispPropsScheduleTable:
      return sizeof (Dwg_AECDbDispPropsScheduleTable);
    case DWG_AEC_TYPE_AECDbDispPropsSlab:
      return sizeof (Dwg_AECDbDispPropsSlab);
    case DWG_AEC_TYPE_AECDbDispPropsSlabPlan:
      return sizeof (Dwg_AECDbDispPropsSlabPlan);
    case DWG_AEC_TYPE_AECDbDispPropsSlice:
      return sizeof (Dwg_AECDbDispPropsSlice);
    case DWG_AEC_TYPE_AECDbDispPropsSpaceBoundary:
      return sizeof (Dwg_AECDbDispPropsSpaceBoundary);
    case DWG_AEC_TYPE_AECDbDispPropsSpaceDecomposed:
      return sizeof (Dwg_AECDbDispPropsSpaceDecomposed);
    case DWG_AEC_TYPE_AECDbDispPropsSpaceModel:
      return sizeof (Dwg_AECDbDispPropsSpaceModel);
    case DWG_AEC_TYPE_AECDbDispPropsSpacePlan:
      return sizeof (Dwg_AECDbDispPropsSpacePlan);
    case DWG_AEC_TYPE_AECDbDispPropsStairModel:
      return sizeof (Dwg_AECDbDispPropsStairModel);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan:
      return sizeof (Dwg_AECDbDispPropsStairPlan);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan100:
      return sizeof (Dwg_AECDbDispPropsStairPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan50:
      return sizeof (Dwg_AECDbDispPropsStairPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanCommon:
      return sizeof (Dwg_AECDbDispPropsStairPlanCommon);
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanOverlapping:
      return sizeof (Dwg_AECDbDispPropsStairPlanOverlapping);
    case DWG_AEC_TYPE_AECDbDispPropsWall:
      return sizeof (Dwg_AECDbDispPropsWall);
    case DWG_AEC_TYPE_AECDbDispPropsWallGraph:
      return sizeof (Dwg_AECDbDispPropsWallGraph);
    case DWG_AEC_TYPE_AECDbDispPropsWallModel:
      return sizeof (Dwg_AECDbDispPropsWallModel);
    case DWG_AEC_TYPE_AECDbDispPropsWallPlan:
      return sizeof (Dwg_AECDbDispPropsWallPlan);
    case DWG_AEC_TYPE_AECDbDispPropsWallSchem:
      return sizeof (Dwg_AECDbDispPropsWallSchem);
    case DWG_AEC_TYPE_AECDbDispPropsWallXSection:
      return sizeof (Dwg_AECDbDispPropsWallXSection);
    case DWG_AEC_TYPE_AECDbDispPropsWindow:
      return sizeof (Dwg_AECDbDispPropsWindow);
    case DWG_AEC_TYPE_AECDbDispPropsWindowAssemblySillPlan:
      return sizeof (Dwg_AECDbDispPropsWindowAssemblySillPlan);
    case DWG_AEC_TYPE_AECDbDispPropsWindowNominal:
      return sizeof (Dwg_AECDbDispPropsWindowNominal);
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan100:
      return sizeof (Dwg_AECDbDispPropsWindowPlan100);
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan50:
      return sizeof (Dwg_AECDbDispPropsWindowPlan50);
    case DWG_AEC_TYPE_AECDbDispPropsWindowSillPlan:
      return sizeof (Dwg_AECDbDispPropsWindowSillPlan);
    case DWG_AEC_TYPE_AECDbDispPropsXSectionCmn:
      return sizeof (Dwg_AECDbDispPropsXSectionCmn);
    case DWG_AEC_TYPE_AECDbDispPropsZone:
      return sizeof (Dwg_AECDbDispPropsZone);
    case DWG_AEC_TYPE_AECDbDispRep:
      return sizeof (Dwg_AECDbDispRep);
    case DWG_AEC_TYPE_AECDbDispRep2dSection:
      return sizeof (Dwg_AECDbDispRep2dSection);
    case DWG_AEC_TYPE_AECDbDispRepAnchor:
      return sizeof (Dwg_AECDbDispRepAnchor);
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGrid:
      return sizeof (Dwg_AECDbDispRepAnchorBubToGrid);
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridMdl:
      return sizeof (Dwg_AECDbDispRepAnchorBubToGridMdl);
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridRcp:
      return sizeof (Dwg_AECDbDispRepAnchorBubToGridRcp);
    case DWG_AEC_TYPE_AECDbDispRepAnchorEntToNode:
      return sizeof (Dwg_AECDbDispRepAnchorEntToNode);
    case DWG_AEC_TYPE_AECDbDispRepAnchorExtendedTagToEnt:
      return sizeof (Dwg_AECDbDispRepAnchorExtendedTagToEnt);
    case DWG_AEC_TYPE_AECDbDispRepAnchorTagToEnt:
      return sizeof (Dwg_AECDbDispRepAnchorTagToEnt);
    case DWG_AEC_TYPE_AECDbDispRepArea:
      return sizeof (Dwg_AECDbDispRepArea);
    case DWG_AEC_TYPE_AECDbDispRepArea100:
      return sizeof (Dwg_AECDbDispRepArea100);
    case DWG_AEC_TYPE_AECDbDispRepArea50:
      return sizeof (Dwg_AECDbDispRepArea50);
    case DWG_AEC_TYPE_AECDbDispRepAreaDecomposed:
      return sizeof (Dwg_AECDbDispRepAreaDecomposed);
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup:
      return sizeof (Dwg_AECDbDispRepAreaGroup);
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup100:
      return sizeof (Dwg_AECDbDispRepAreaGroup100);
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup50:
      return sizeof (Dwg_AECDbDispRepAreaGroup50);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineModel:
      return sizeof (Dwg_AECDbDispRepBdgElevLineModel);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan:
      return sizeof (Dwg_AECDbDispRepBdgElevLinePlan);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan100:
      return sizeof (Dwg_AECDbDispRepBdgElevLinePlan100);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan50:
      return sizeof (Dwg_AECDbDispRepBdgElevLinePlan50);
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineRcp:
      return sizeof (Dwg_AECDbDispRepBdgElevLineRcp);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineModel:
      return sizeof (Dwg_AECDbDispRepBdgSectionLineModel);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan:
      return sizeof (Dwg_AECDbDispRepBdgSectionLinePlan);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan100:
      return sizeof (Dwg_AECDbDispRepBdgSectionLinePlan100);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan50:
      return sizeof (Dwg_AECDbDispRepBdgSectionLinePlan50);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineRcp:
      return sizeof (Dwg_AECDbDispRepBdgSectionLineRcp);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionModel:
      return sizeof (Dwg_AECDbDispRepBdgSectionModel);
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionSubDiv:
      return sizeof (Dwg_AECDbDispRepBdgSectionSubDiv);
    case DWG_AEC_TYPE_AECDbDispRepCamera:
      return sizeof (Dwg_AECDbDispRepCamera);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGrid:
      return sizeof (Dwg_AECDbDispRepCeilingGrid);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridModel:
      return sizeof (Dwg_AECDbDispRepCeilingGridModel);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan100:
      return sizeof (Dwg_AECDbDispRepCeilingGridPlan100);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan50:
      return sizeof (Dwg_AECDbDispRepCeilingGridPlan50);
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridRcp:
      return sizeof (Dwg_AECDbDispRepCeilingGridRcp);
    case DWG_AEC_TYPE_AECDbDispRepClipVol:
      return sizeof (Dwg_AECDbDispRepClipVol);
    case DWG_AEC_TYPE_AECDbDispRepClipVolModel:
      return sizeof (Dwg_AECDbDispRepClipVolModel);
    case DWG_AEC_TYPE_AECDbDispRepClipVolPlan:
      return sizeof (Dwg_AECDbDispRepClipVolPlan);
    case DWG_AEC_TYPE_AECDbDispRepClipVolResSubDiv:
      return sizeof (Dwg_AECDbDispRepClipVolResSubDiv);
    case DWG_AEC_TYPE_AECDbDispRepClipVolResult:
      return sizeof (Dwg_AECDbDispRepClipVolResult);
    case DWG_AEC_TYPE_AECDbDispRepColumnGrid:
      return sizeof (Dwg_AECDbDispRepColumnGrid);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridModel:
      return sizeof (Dwg_AECDbDispRepColumnGridModel);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan100:
      return sizeof (Dwg_AECDbDispRepColumnGridPlan100);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan50:
      return sizeof (Dwg_AECDbDispRepColumnGridPlan50);
    case DWG_AEC_TYPE_AECDbDispRepColumnGridRcp:
      return sizeof (Dwg_AECDbDispRepColumnGridRcp);
    case DWG_AEC_TYPE_AECDbDispRepConfig:
      return sizeof (Dwg_AECDbDispRepConfig);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayout:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayout);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutModel:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutModel);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutPlan);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan100:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutPlan100);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan50:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutPlan50);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutXSection:
      return sizeof (Dwg_AECDbDispRepCurtainWallLayoutXSection);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnit:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnit);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitModel:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitModel);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitPlan);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan100:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitPlan100);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan50:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitPlan50);
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitXSection:
      return sizeof (Dwg_AECDbDispRepCurtainWallUnitXSection);
    case DWG_AEC_TYPE_AECDbDispRepDimGroup:
      return sizeof (Dwg_AECDbDispRepDimGroup);
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan:
      return sizeof (Dwg_AECDbDispRepDimGroupPlan);
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan100:
      return sizeof (Dwg_AECDbDispRepDimGroupPlan100);
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan50:
      return sizeof (Dwg_AECDbDispRepDimGroupPlan50);
    case DWG_AEC_TYPE_AECDbDispRepDisplayTheme:
      return sizeof (Dwg_AECDbDispRepDisplayTheme);
    case DWG_AEC_TYPE_AECDbDispRepDoor:
      return sizeof (Dwg_AECDbDispRepDoor);
    case DWG_AEC_TYPE_AECDbDispRepDoorElev:
      return sizeof (Dwg_AECDbDispRepDoorElev);
    case DWG_AEC_TYPE_AECDbDispRepDoorModel:
      return sizeof (Dwg_AECDbDispRepDoorModel);
    case DWG_AEC_TYPE_AECDbDispRepDoorNominal:
      return sizeof (Dwg_AECDbDispRepDoorNominal);
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan:
      return sizeof (Dwg_AECDbDispRepDoorPlan);
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan50:
      return sizeof (Dwg_AECDbDispRepDoorPlan50);
    case DWG_AEC_TYPE_AECDbDispRepDoorPlanHekto:
      return sizeof (Dwg_AECDbDispRepDoorPlanHekto);
    case DWG_AEC_TYPE_AECDbDispRepDoorRcp:
      return sizeof (Dwg_AECDbDispRepDoorRcp);
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdPlan:
      return sizeof (Dwg_AECDbDispRepDoorThresholdPlan);
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdSymbolPlan:
      return sizeof (Dwg_AECDbDispRepDoorThresholdSymbolPlan);
    case DWG_AEC_TYPE_AECDbDispRepDoorXSection:
      return sizeof (Dwg_AECDbDispRepDoorXSection);
    case DWG_AEC_TYPE_AECDbDispRepEditInPlaceProfile:
      return sizeof (Dwg_AECDbDispRepEditInPlaceProfile);
    case DWG_AEC_TYPE_AECDbDispRepEntRef:
      return sizeof (Dwg_AECDbDispRepEntRef);
    case DWG_AEC_TYPE_AECDbDispRepGridAssembly:
      return sizeof (Dwg_AECDbDispRepGridAssembly);
    case DWG_AEC_TYPE_AECDbDispRepLayoutCurve:
      return sizeof (Dwg_AECDbDispRepLayoutCurve);
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid2d:
      return sizeof (Dwg_AECDbDispRepLayoutGrid2d);
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid3d:
      return sizeof (Dwg_AECDbDispRepLayoutGrid3d);
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRef:
      return sizeof (Dwg_AECDbDispRepMaskBlockRef);
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRefRcp:
      return sizeof (Dwg_AECDbDispRepMaskBlockRefRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassElem:
      return sizeof (Dwg_AECDbDispRepMassElem);
    case DWG_AEC_TYPE_AECDbDispRepMassElemModel:
      return sizeof (Dwg_AECDbDispRepMassElemModel);
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan100:
      return sizeof (Dwg_AECDbDispRepMassElemPlan100);
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan50:
      return sizeof (Dwg_AECDbDispRepMassElemPlan50);
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlanCommon:
      return sizeof (Dwg_AECDbDispRepMassElemPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepMassElemRcp:
      return sizeof (Dwg_AECDbDispRepMassElemRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassElemSchem:
      return sizeof (Dwg_AECDbDispRepMassElemSchem);
    case DWG_AEC_TYPE_AECDbDispRepMassElemXSection:
      return sizeof (Dwg_AECDbDispRepMassElemXSection);
    case DWG_AEC_TYPE_AECDbDispRepMassGroup:
      return sizeof (Dwg_AECDbDispRepMassGroup);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupModel:
      return sizeof (Dwg_AECDbDispRepMassGroupModel);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan:
      return sizeof (Dwg_AECDbDispRepMassGroupPlan);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan100:
      return sizeof (Dwg_AECDbDispRepMassGroupPlan100);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan50:
      return sizeof (Dwg_AECDbDispRepMassGroupPlan50);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlanRcp:
      return sizeof (Dwg_AECDbDispRepMassGroupPlanRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupRcp:
      return sizeof (Dwg_AECDbDispRepMassGroupRcp);
    case DWG_AEC_TYPE_AECDbDispRepMassGroupXSection:
      return sizeof (Dwg_AECDbDispRepMassGroupXSection);
    case DWG_AEC_TYPE_AECDbDispRepMaterial:
      return sizeof (Dwg_AECDbDispRepMaterial);
    case DWG_AEC_TYPE_AECDbDispRepMemberXSection:
      return sizeof (Dwg_AECDbDispRepMemberXSection);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRef:
      return sizeof (Dwg_AECDbDispRepMvBlockRef);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefModel:
      return sizeof (Dwg_AECDbDispRepMvBlockRefModel);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan100:
      return sizeof (Dwg_AECDbDispRepMvBlockRefPlan100);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan50:
      return sizeof (Dwg_AECDbDispRepMvBlockRefPlan50);
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefRcp:
      return sizeof (Dwg_AECDbDispRepMvBlockRefRcp);
    case DWG_AEC_TYPE_AECDbDispRepOpening:
      return sizeof (Dwg_AECDbDispRepOpening);
    case DWG_AEC_TYPE_AECDbDispRepOpeningBase:
      return sizeof (Dwg_AECDbDispRepOpeningBase);
    case DWG_AEC_TYPE_AECDbDispRepOpeningModel:
      return sizeof (Dwg_AECDbDispRepOpeningModel);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan100:
      return sizeof (Dwg_AECDbDispRepOpeningPlan100);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan50:
      return sizeof (Dwg_AECDbDispRepOpeningPlan50);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommon:
      return sizeof (Dwg_AECDbDispRepOpeningPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommonHatched:
      return sizeof (Dwg_AECDbDispRepOpeningPlanCommonHatched);
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanReflected:
      return sizeof (Dwg_AECDbDispRepOpeningPlanReflected);
    case DWG_AEC_TYPE_AECDbDispRepOpeningSillPlan:
      return sizeof (Dwg_AECDbDispRepOpeningSillPlan);
    case DWG_AEC_TYPE_AECDbDispRepPolygon:
      return sizeof (Dwg_AECDbDispRepPolygon);
    case DWG_AEC_TYPE_AECDbDispRepPolygonModel:
      return sizeof (Dwg_AECDbDispRepPolygonModel);
    case DWG_AEC_TYPE_AECDbDispRepPolygonTrueColour:
      return sizeof (Dwg_AECDbDispRepPolygonTrueColour);
    case DWG_AEC_TYPE_AECDbDispRepProfileBased:
      return sizeof (Dwg_AECDbDispRepProfileBased);
    case DWG_AEC_TYPE_AECDbDispRepRailing:
      return sizeof (Dwg_AECDbDispRepRailing);
    case DWG_AEC_TYPE_AECDbDispRepRailingModel:
      return sizeof (Dwg_AECDbDispRepRailingModel);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan:
      return sizeof (Dwg_AECDbDispRepRailingPlan);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan100:
      return sizeof (Dwg_AECDbDispRepRailingPlan100);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan50:
      return sizeof (Dwg_AECDbDispRepRailingPlan50);
    case DWG_AEC_TYPE_AECDbDispRepRailingPlanCommon:
      return sizeof (Dwg_AECDbDispRepRailingPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepRailingXSection:
      return sizeof (Dwg_AECDbDispRepRailingXSection);
    case DWG_AEC_TYPE_AECDbDispRepRoof:
      return sizeof (Dwg_AECDbDispRepRoof);
    case DWG_AEC_TYPE_AECDbDispRepRoofModel:
      return sizeof (Dwg_AECDbDispRepRoofModel);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan:
      return sizeof (Dwg_AECDbDispRepRoofPlan);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan100:
      return sizeof (Dwg_AECDbDispRepRoofPlan100);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan50:
      return sizeof (Dwg_AECDbDispRepRoofPlan50);
    case DWG_AEC_TYPE_AECDbDispRepRoofPlanRcp:
      return sizeof (Dwg_AECDbDispRepRoofPlanRcp);
    case DWG_AEC_TYPE_AECDbDispRepRoofRcp:
      return sizeof (Dwg_AECDbDispRepRoofRcp);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlab:
      return sizeof (Dwg_AECDbDispRepRoofSlab);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabModel:
      return sizeof (Dwg_AECDbDispRepRoofSlabModel);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan:
      return sizeof (Dwg_AECDbDispRepRoofSlabPlan);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan100:
      return sizeof (Dwg_AECDbDispRepRoofSlabPlan100);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan50:
      return sizeof (Dwg_AECDbDispRepRoofSlabPlan50);
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabXSection:
      return sizeof (Dwg_AECDbDispRepRoofSlabXSection);
    case DWG_AEC_TYPE_AECDbDispRepRoofXSection:
      return sizeof (Dwg_AECDbDispRepRoofXSection);
    case DWG_AEC_TYPE_AECDbDispRepScheduleTable:
      return sizeof (Dwg_AECDbDispRepScheduleTable);
    case DWG_AEC_TYPE_AECDbDispRepSet:
      return sizeof (Dwg_AECDbDispRepSet);
    case DWG_AEC_TYPE_AECDbDispRepSlab:
      return sizeof (Dwg_AECDbDispRepSlab);
    case DWG_AEC_TYPE_AECDbDispRepSlabModel:
      return sizeof (Dwg_AECDbDispRepSlabModel);
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan:
      return sizeof (Dwg_AECDbDispRepSlabPlan);
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan100:
      return sizeof (Dwg_AECDbDispRepSlabPlan100);
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan50:
      return sizeof (Dwg_AECDbDispRepSlabPlan50);
    case DWG_AEC_TYPE_AECDbDispRepSlabXSection:
      return sizeof (Dwg_AECDbDispRepSlabXSection);
    case DWG_AEC_TYPE_AECDbDispRepSlice:
      return sizeof (Dwg_AECDbDispRepSlice);
    case DWG_AEC_TYPE_AECDbDispRepSpace:
      return sizeof (Dwg_AECDbDispRepSpace);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundary:
      return sizeof (Dwg_AECDbDispRepSpaceBoundary);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryDgrm:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryDgrm);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryModel:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryModel);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryPlan);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan100:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryPlan100);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan50:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryPlan50);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundarySketch:
      return sizeof (Dwg_AECDbDispRepSpaceBoundarySketch);
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryXSection:
      return sizeof (Dwg_AECDbDispRepSpaceBoundaryXSection);
    case DWG_AEC_TYPE_AECDbDispRepSpaceDecomposed:
      return sizeof (Dwg_AECDbDispRepSpaceDecomposed);
    case DWG_AEC_TYPE_AECDbDispRepSpaceModel:
      return sizeof (Dwg_AECDbDispRepSpaceModel);
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan:
      return sizeof (Dwg_AECDbDispRepSpacePlan);
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan100:
      return sizeof (Dwg_AECDbDispRepSpacePlan100);
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan50:
      return sizeof (Dwg_AECDbDispRepSpacePlan50);
    case DWG_AEC_TYPE_AECDbDispRepSpaceRcp:
      return sizeof (Dwg_AECDbDispRepSpaceRcp);
    case DWG_AEC_TYPE_AECDbDispRepSpaceVolume:
      return sizeof (Dwg_AECDbDispRepSpaceVolume);
    case DWG_AEC_TYPE_AECDbDispRepSpaceXSection:
      return sizeof (Dwg_AECDbDispRepSpaceXSection);
    case DWG_AEC_TYPE_AECDbDispRepStair:
      return sizeof (Dwg_AECDbDispRepStair);
    case DWG_AEC_TYPE_AECDbDispRepStairModel:
      return sizeof (Dwg_AECDbDispRepStairModel);
    case DWG_AEC_TYPE_AECDbDispRepStairPlan:
      return sizeof (Dwg_AECDbDispRepStairPlan);
    case DWG_AEC_TYPE_AECDbDispRepStairPlan100:
      return sizeof (Dwg_AECDbDispRepStairPlan100);
    case DWG_AEC_TYPE_AECDbDispRepStairPlan50:
      return sizeof (Dwg_AECDbDispRepStairPlan50);
    case DWG_AEC_TYPE_AECDbDispRepStairPlanCommon:
      return sizeof (Dwg_AECDbDispRepStairPlanCommon);
    case DWG_AEC_TYPE_AECDbDispRepStairPlanOverlapping:
      return sizeof (Dwg_AECDbDispRepStairPlanOverlapping);
    case DWG_AEC_TYPE_AECDbDispRepStairRcp:
      return sizeof (Dwg_AECDbDispRepStairRcp);
    case DWG_AEC_TYPE_AECDbDispRepStairXSection:
      return sizeof (Dwg_AECDbDispRepStairXSection);
    case DWG_AEC_TYPE_AECDbDispRepWall:
      return sizeof (Dwg_AECDbDispRepWall);
    case DWG_AEC_TYPE_AECDbDispRepWallGraph:
      return sizeof (Dwg_AECDbDispRepWallGraph);
    case DWG_AEC_TYPE_AECDbDispRepWallModel:
      return sizeof (Dwg_AECDbDispRepWallModel);
    case DWG_AEC_TYPE_AECDbDispRepWallPlan:
      return sizeof (Dwg_AECDbDispRepWallPlan);
    case DWG_AEC_TYPE_AECDbDispRepWallPlan100:
      return sizeof (Dwg_AECDbDispRepWallPlan100);
    case DWG_AEC_TYPE_AECDbDispRepWallPlan50:
      return sizeof (Dwg_AECDbDispRepWallPlan50);
    case DWG_AEC_TYPE_AECDbDispRepWallRcp:
      return sizeof (Dwg_AECDbDispRepWallRcp);
    case DWG_AEC_TYPE_AECDbDispRepWallSchem:
      return sizeof (Dwg_AECDbDispRepWallSchem);
    case DWG_AEC_TYPE_AECDbDispRepWallXSection:
      return sizeof (Dwg_AECDbDispRepWallXSection);
    case DWG_AEC_TYPE_AECDbDispRepWindow:
      return sizeof (Dwg_AECDbDispRepWindow);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssembly:
      return sizeof (Dwg_AECDbDispRepWindowAssembly);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyModel:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyModel);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan100:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyPlan100);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan50:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyPlan50);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblySillPlan:
      return sizeof (Dwg_AECDbDispRepWindowAssemblySillPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyXSection:
      return sizeof (Dwg_AECDbDispRepWindowAssemblyXSection);
    case DWG_AEC_TYPE_AECDbDispRepWindowElev:
      return sizeof (Dwg_AECDbDispRepWindowElev);
    case DWG_AEC_TYPE_AECDbDispRepWindowModel:
      return sizeof (Dwg_AECDbDispRepWindowModel);
    case DWG_AEC_TYPE_AECDbDispRepWindowNominal:
      return sizeof (Dwg_AECDbDispRepWindowNominal);
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan:
      return sizeof (Dwg_AECDbDispRepWindowPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan100:
      return sizeof (Dwg_AECDbDispRepWindowPlan100);
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan50:
      return sizeof (Dwg_AECDbDispRepWindowPlan50);
    case DWG_AEC_TYPE_AECDbDispRepWindowRcp:
      return sizeof (Dwg_AECDbDispRepWindowRcp);
    case DWG_AEC_TYPE_AECDbDispRepWindowSillPlan:
      return sizeof (Dwg_AECDbDispRepWindowSillPlan);
    case DWG_AEC_TYPE_AECDbDispRepWindowXSection:
      return sizeof (Dwg_AECDbDispRepWindowXSection);
    case DWG_AEC_TYPE_AECDbDispRepZone:
      return sizeof (Dwg_AECDbDispRepZone);
    case DWG_AEC_TYPE_AECDbDispRepZonePlan100:
      return sizeof (Dwg_AECDbDispRepZonePlan100);
    case DWG_AEC_TYPE_AECDbDispRepZonePlan50:
      return sizeof (Dwg_AECDbDispRepZonePlan50);
    case DWG_AEC_TYPE_AECDbDisplayTheme:
      return sizeof (Dwg_AECDbDisplayTheme);
    case DWG_AEC_TYPE_AECDbDisplayThemeStyle:
      return sizeof (Dwg_AECDbDisplayThemeStyle);
    case DWG_AEC_TYPE_AECDbDoor:
      return sizeof (Dwg_AECDbDoor);
    case DWG_AEC_TYPE_AECDbDoorStyle:
      return sizeof (Dwg_AECDbDoorStyle);
    case DWG_AEC_TYPE_AECDbEndcapStyle:
      return sizeof (Dwg_AECDbEndcapStyle);
    case DWG_AEC_TYPE_AECDbEntRef:
      return sizeof (Dwg_AECDbEntRef);
    case DWG_AEC_TYPE_AECDbEntity:
      return sizeof (Dwg_AECDbEntity);
    case DWG_AEC_TYPE_AECDbGeo:
      return sizeof (Dwg_AECDbGeo);
    case DWG_AEC_TYPE_AECDbGridAssembly:
      return sizeof (Dwg_AECDbGridAssembly);
    case DWG_AEC_TYPE_AECDbGridAssemblyStyle:
      return sizeof (Dwg_AECDbGridAssemblyStyle);
    case DWG_AEC_TYPE_AECDbLayerKeyStyle:
      return sizeof (Dwg_AECDbLayerKeyStyle);
    case DWG_AEC_TYPE_AECDbLayoutCurve:
      return sizeof (Dwg_AECDbLayoutCurve);
    case DWG_AEC_TYPE_AECDbLayoutGrid2d:
      return sizeof (Dwg_AECDbLayoutGrid2d);
    case DWG_AEC_TYPE_AECDbLayoutGrid3d:
      return sizeof (Dwg_AECDbLayoutGrid3d);
    case DWG_AEC_TYPE_AECDbLayoutTool:
      return sizeof (Dwg_AECDbLayoutTool);
    case DWG_AEC_TYPE_AECDbListDefinition:
      return sizeof (Dwg_AECDbListDefinition);
    case DWG_AEC_TYPE_AECDbListItem:
      return sizeof (Dwg_AECDbListItem);
    case DWG_AEC_TYPE_AECDbMaskBlockDef:
      return sizeof (Dwg_AECDbMaskBlockDef);
    case DWG_AEC_TYPE_AECDbMaskBlockRef:
      return sizeof (Dwg_AECDbMaskBlockRef);
    case DWG_AEC_TYPE_AECDbMassElem:
      return sizeof (Dwg_AECDbMassElem);
    case DWG_AEC_TYPE_AECDbMassElemStyle:
      return sizeof (Dwg_AECDbMassElemStyle);
    case DWG_AEC_TYPE_AECDbMassGroup:
      return sizeof (Dwg_AECDbMassGroup);
    case DWG_AEC_TYPE_AECDbMaterialDef:
      return sizeof (Dwg_AECDbMaterialDef);
    case DWG_AEC_TYPE_AECDbMvBlockDef:
      return sizeof (Dwg_AECDbMvBlockDef);
    case DWG_AEC_TYPE_AECDbMvBlockRef:
      return sizeof (Dwg_AECDbMvBlockRef);
    case DWG_AEC_TYPE_AECDbMvBlockRefAnnoScaleContextData:
      return sizeof (Dwg_AECDbMvBlockRefAnnoScaleContextData);
    case DWG_AEC_TYPE_AECDbObject:
      return sizeof (Dwg_AECDbObject);
    case DWG_AEC_TYPE_AECDbObjectGeometryVersionContainer:
      return sizeof (Dwg_AECDbObjectGeometryVersionContainer);
    case DWG_AEC_TYPE_AECDbObjectIdNotificationData:
      return sizeof (Dwg_AECDbObjectIdNotificationData);
    case DWG_AEC_TYPE_AECDbOpenFiller:
      return sizeof (Dwg_AECDbOpenFiller);
    case DWG_AEC_TYPE_AECDbOpening:
      return sizeof (Dwg_AECDbOpening);
    case DWG_AEC_TYPE_AECDbOpeningBase:
      return sizeof (Dwg_AECDbOpeningBase);
    case DWG_AEC_TYPE_AECDbOpeningEndcapStyle:
      return sizeof (Dwg_AECDbOpeningEndcapStyle);
    case DWG_AEC_TYPE_AECDbPoint:
      return sizeof (Dwg_AECDbPoint);
    case DWG_AEC_TYPE_AECDbPolygon:
      return sizeof (Dwg_AECDbPolygon);
    case DWG_AEC_TYPE_AECDbPolygonStyle:
      return sizeof (Dwg_AECDbPolygonStyle);
    case DWG_AEC_TYPE_AECDbProfileDef:
      return sizeof (Dwg_AECDbProfileDef);
    case DWG_AEC_TYPE_AECDbPropSetOverrideContainer:
      return sizeof (Dwg_AECDbPropSetOverrideContainer);
    case DWG_AEC_TYPE_AECDbPropertySet:
      return sizeof (Dwg_AECDbPropertySet);
    case DWG_AEC_TYPE_AECDbPropertySetDef:
      return sizeof (Dwg_AECDbPropertySetDef);
    case DWG_AEC_TYPE_AECDbRailing:
      return sizeof (Dwg_AECDbRailing);
    case DWG_AEC_TYPE_AECDbRailingStyle:
      return sizeof (Dwg_AECDbRailingStyle);
    case DWG_AEC_TYPE_AECDbRefDoc:
      return sizeof (Dwg_AECDbRefDoc);
    case DWG_AEC_TYPE_AECDbRoof:
      return sizeof (Dwg_AECDbRoof);
    case DWG_AEC_TYPE_AECDbRoofSlab:
      return sizeof (Dwg_AECDbRoofSlab);
    case DWG_AEC_TYPE_AECDbRoofSlabEdgeStyle:
      return sizeof (Dwg_AECDbRoofSlabEdgeStyle);
    case DWG_AEC_TYPE_AECDbRoofSlabStyle:
      return sizeof (Dwg_AECDbRoofSlabStyle);
    case DWG_AEC_TYPE_AECDbScheduleDataFormat:
      return sizeof (Dwg_AECDbScheduleDataFormat);
    case DWG_AEC_TYPE_AECDbScheduleTable:
      return sizeof (Dwg_AECDbScheduleTable);
    case DWG_AEC_TYPE_AECDbScheduleTableStyle:
      return sizeof (Dwg_AECDbScheduleTableStyle);
    case DWG_AEC_TYPE_AECDbSlab:
      return sizeof (Dwg_AECDbSlab);
    case DWG_AEC_TYPE_AECDbSlabBase:
      return sizeof (Dwg_AECDbSlabBase);
    case DWG_AEC_TYPE_AECDbSlabEdgeStyle:
      return sizeof (Dwg_AECDbSlabEdgeStyle);
    case DWG_AEC_TYPE_AECDbSlabStyle:
      return sizeof (Dwg_AECDbSlabStyle);
    case DWG_AEC_TYPE_AECDbSlice:
      return sizeof (Dwg_AECDbSlice);
    case DWG_AEC_TYPE_AECDbSpace:
      return sizeof (Dwg_AECDbSpace);
    case DWG_AEC_TYPE_AECDbSpaceBoundary:
      return sizeof (Dwg_AECDbSpaceBoundary);
    case DWG_AEC_TYPE_AECDbSpaceModifier:
      return sizeof (Dwg_AECDbSpaceModifier);
    case DWG_AEC_TYPE_AECDbSpaceStyle:
      return sizeof (Dwg_AECDbSpaceStyle);
    case DWG_AEC_TYPE_AECDbStair:
      return sizeof (Dwg_AECDbStair);
    case DWG_AEC_TYPE_AECDbStairStyle:
      return sizeof (Dwg_AECDbStairStyle);
    case DWG_AEC_TYPE_AECDbStairWinderStyle:
      return sizeof (Dwg_AECDbStairWinderStyle);
    case DWG_AEC_TYPE_AECDbStairWinderType:
      return sizeof (Dwg_AECDbStairWinderType);
    case DWG_AEC_TYPE_AECDbStairWinderTypeBalanced:
      return sizeof (Dwg_AECDbStairWinderTypeBalanced);
    case DWG_AEC_TYPE_AECDbStairWinderTypeManual:
      return sizeof (Dwg_AECDbStairWinderTypeManual);
    case DWG_AEC_TYPE_AECDbStairWinderTypeSinglePoint:
      return sizeof (Dwg_AECDbStairWinderTypeSinglePoint);
    case DWG_AEC_TYPE_AECDbStdSizeOpeningList:
      return sizeof (Dwg_AECDbStdSizeOpeningList);
    case DWG_AEC_TYPE_AECDbTextNote:
      return sizeof (Dwg_AECDbTextNote);
    case DWG_AEC_TYPE_AECDbVars:
      return sizeof (Dwg_AECDbVars);
    case DWG_AEC_TYPE_AECDbVarsArchBase:
      return sizeof (Dwg_AECDbVarsArchBase);
    case DWG_AEC_TYPE_AECDbVarsDwgSetup:
      return sizeof (Dwg_AECDbVarsDwgSetup);
    case DWG_AEC_TYPE_AECDbVarsMunich:
      return sizeof (Dwg_AECDbVarsMunich);
    case DWG_AEC_TYPE_AECDbVolumeLayoutTool:
      return sizeof (Dwg_AECDbVolumeLayoutTool);
    case DWG_AEC_TYPE_AECDbWall:
      return sizeof (Dwg_AECDbWall);
    case DWG_AEC_TYPE_AECDbWallModStyle:
      return sizeof (Dwg_AECDbWallModStyle);
    case DWG_AEC_TYPE_AECDbWallStyle:
      return sizeof (Dwg_AECDbWallStyle);
    case DWG_AEC_TYPE_AECDbWindow:
      return sizeof (Dwg_AECDbWindow);
    case DWG_AEC_TYPE_AECDbWindowAssembly:
      return sizeof (Dwg_AECDbWindowAssembly);
    case DWG_AEC_TYPE_AECDbWindowAssemblyStyle:
      return sizeof (Dwg_AECDbWindowAssemblyStyle);
    case DWG_AEC_TYPE_AECDbWindowStyle:
      return sizeof (Dwg_AECDbWindowStyle);
    case DWG_AEC_TYPE_AECDbZone:
      return sizeof (Dwg_AECDbZone);
    case DWG_AEC_TYPE_AECDbZoneDef:
      return sizeof (Dwg_AECDbZoneDef);
    case DWG_AEC_TYPE_AECDbZoneStyle:
      return sizeof (Dwg_AECDbZoneStyle);
    case DWG_AEC_TYPE_AECDimensionOverride:
      return sizeof (Dwg_AECDimensionOverride);
    case DWG_AEC_TYPE_AECDimensionOverrideData:
      return sizeof (Dwg_AECDimensionOverrideData);
    case DWG_AEC_TYPE_AECDimensionOverrideDataOffset:
      return sizeof (Dwg_AECDimensionOverrideDataOffset);
    case DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions:
      return sizeof (Dwg_AECDimensionOverrideDataTargetExtLinePositions);
    case DWG_AEC_TYPE_AECDimensionOverrideDataText:
      return sizeof (Dwg_AECDimensionOverrideDataText);
    case DWG_AEC_TYPE_AECDimensionOverrideDataVisibility:
      return sizeof (Dwg_AECDimensionOverrideDataVisibility);
    case DWG_AEC_TYPE_AECDimensionOverrideDimTarget:
      return sizeof (Dwg_AECDimensionOverrideDimTarget);
    case DWG_AEC_TYPE_AECDimensionOverrideExtLine:
      return sizeof (Dwg_AECDimensionOverrideExtLine);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget:
      return sizeof (Dwg_AECDimensionOverrideKeyDimTarget);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents:
      return sizeof (Dwg_AECDimensionOverrideKeyDimTargetComponents);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine:
      return sizeof (Dwg_AECDimensionOverrideKeyExtensionLine);
    case DWG_AEC_TYPE_AECDimensionOverrideKeyLogical:
      return sizeof (Dwg_AECDimensionOverrideKeyLogical);
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegment:
      return sizeof (Dwg_AECDimensionOverrideKeySegment);
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex:
      return sizeof (Dwg_AECDimensionOverrideKeySegmentAtIndex);
    case DWG_AEC_TYPE_AECDimensionOverrideSegment:
      return sizeof (Dwg_AECDimensionOverrideSegment);
    case DWG_AEC_TYPE_AECDispComp:
      return sizeof (Dwg_AECDispComp);
    case DWG_AEC_TYPE_AECDispComp2dSection:
      return sizeof (Dwg_AECDispComp2dSection);
    case DWG_AEC_TYPE_AECDispCompEnt:
      return sizeof (Dwg_AECDispCompEnt);
    case DWG_AEC_TYPE_AECDispCompGaCustom:
      return sizeof (Dwg_AECDispCompGaCustom);
    case DWG_AEC_TYPE_AECDispCompHatch:
      return sizeof (Dwg_AECDispCompHatch);
    case DWG_AEC_TYPE_AECDisplayThemeCellFormat:
      return sizeof (Dwg_AECDisplayThemeCellFormat);
    case DWG_AEC_TYPE_AECDisplayThemeComponentBase:
      return sizeof (Dwg_AECDisplayThemeComponentBase);
    case DWG_AEC_TYPE_AECDisplayThemeRuleBase:
      return sizeof (Dwg_AECDisplayThemeRuleBase);
    case DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule:
      return sizeof (Dwg_AECDisplayThemeScheduleDataRule);
    case DWG_AEC_TYPE_AECDoorMuntinsBlock:
      return sizeof (Dwg_AECDoorMuntinsBlock);
    case DWG_AEC_TYPE_AECEdgeJointConnection:
      return sizeof (Dwg_AECEdgeJointConnection);
    case DWG_AEC_TYPE_AECFormulaData:
      return sizeof (Dwg_AECFormulaData);
    case DWG_AEC_TYPE_AECFormulaDataProp:
      return sizeof (Dwg_AECFormulaDataProp);
    case DWG_AEC_TYPE_AECFormulaDataQuantity:
      return sizeof (Dwg_AECFormulaDataQuantity);
    case DWG_AEC_TYPE_AECFreeformSpaceSurface:
      return sizeof (Dwg_AECFreeformSpaceSurface);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent:
      return sizeof (Dwg_AECFreeformSpaceSurfaceComponent);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved:
      return sizeof (Dwg_AECFreeformSpaceSurfaceCurved);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder:
      return sizeof (Dwg_AECFreeformSpaceSurfaceCylinder);
    case DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane:
      return sizeof (Dwg_AECFreeformSpaceSurfacePlane);
    case DWG_AEC_TYPE_AECGaCleanup:
      return sizeof (Dwg_AECGaCleanup);
    case DWG_AEC_TYPE_AECGaCleanupButt:
      return sizeof (Dwg_AECGaCleanupButt);
    case DWG_AEC_TYPE_AECGaCleanupMitreDouble:
      return sizeof (Dwg_AECGaCleanupMitreDouble);
    case DWG_AEC_TYPE_AECGaCleanupMitreSingle:
      return sizeof (Dwg_AECGaCleanupMitreSingle);
    case DWG_AEC_TYPE_AECGaComponentSet:
      return sizeof (Dwg_AECGaComponentSet);
    case DWG_AEC_TYPE_AECGaCustomBlock:
      return sizeof (Dwg_AECGaCustomBlock);
    case DWG_AEC_TYPE_AECGaInterference:
      return sizeof (Dwg_AECGaInterference);
    case DWG_AEC_TYPE_AECGeCompCurve2d:
      return sizeof (Dwg_AECGeCompCurve2d);
    case DWG_AEC_TYPE_AECGeCompSegment:
      return sizeof (Dwg_AECGeCompSegment);
    case DWG_AEC_TYPE_AECGeCustomAssemblyDef:
      return sizeof (Dwg_AECGeCustomAssemblyDef);
    case DWG_AEC_TYPE_AECGeCustomGrid:
      return sizeof (Dwg_AECGeCustomGrid);
    case DWG_AEC_TYPE_AECGeCustomGridSegment:
      return sizeof (Dwg_AECGeCustomGridSegment);
    case DWG_AEC_TYPE_AECGeGridAssemblyDef:
      return sizeof (Dwg_AECGeGridAssemblyDef);
    case DWG_AEC_TYPE_AECGeGridUV:
      return sizeof (Dwg_AECGeGridUV);
    case DWG_AEC_TYPE_AECGeGridUVRadial:
      return sizeof (Dwg_AECGeGridUVRadial);
    case DWG_AEC_TYPE_AECGeGridUVRect:
      return sizeof (Dwg_AECGeGridUVRect);
    case DWG_AEC_TYPE_AECGeGridUVW:
      return sizeof (Dwg_AECGeGridUVW);
    case DWG_AEC_TYPE_AECGeGridUVWRect:
      return sizeof (Dwg_AECGeGridUVWRect);
    case DWG_AEC_TYPE_AECGeNestedGridDef:
      return sizeof (Dwg_AECGeNestedGridDef);
    case DWG_AEC_TYPE_AECGeNestedGridDivision:
      return sizeof (Dwg_AECGeNestedGridDivision);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights:
      return sizeof (Dwg_AECGeNestedGridDivisionByBaseHeights);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByRise:
      return sizeof (Dwg_AECGeNestedGridDivisionByRise);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy:
      return sizeof (Dwg_AECGeNestedGridDivisionDivideBy);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManual:
      return sizeof (Dwg_AECGeNestedGridDivisionManual);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef:
      return sizeof (Dwg_AECGeNestedGridDivisionManualEdgeDef);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionPline:
      return sizeof (Dwg_AECGeNestedGridDivisionPline);
    case DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat:
      return sizeof (Dwg_AECGeNestedGridDivisionRepeat);
    case DWG_AEC_TYPE_AECGeNestedGridEdgeDef:
      return sizeof (Dwg_AECGeNestedGridEdgeDef);
    case DWG_AEC_TYPE_AECGeNestedGridInfillArch:
      return sizeof (Dwg_AECGeNestedGridInfillArch);
    case DWG_AEC_TYPE_AECGeNestedGridInfillDef:
      return sizeof (Dwg_AECGeNestedGridInfillDef);
    case DWG_AEC_TYPE_AECGeNestedGridSegment:
      return sizeof (Dwg_AECGeNestedGridSegment);
    case DWG_AEC_TYPE_AECGeNgCellAssignment:
      return sizeof (Dwg_AECGeNgCellAssignment);
    case DWG_AEC_TYPE_AECGeNgCellMergeData:
      return sizeof (Dwg_AECGeNgCellMergeData);
    case DWG_AEC_TYPE_AECGeNgCellOverride:
      return sizeof (Dwg_AECGeNgCellOverride);
    case DWG_AEC_TYPE_AECGeNgDivisionOverride:
      return sizeof (Dwg_AECGeNgDivisionOverride);
    case DWG_AEC_TYPE_AECGeNgEdgeAssignment:
      return sizeof (Dwg_AECGeNgEdgeAssignment);
    case DWG_AEC_TYPE_AECGeNgEdgeOverride:
      return sizeof (Dwg_AECGeNgEdgeOverride);
    case DWG_AEC_TYPE_AECGeNgEdgeProfileOverride:
      return sizeof (Dwg_AECGeNgEdgeProfileOverride);
    case DWG_AEC_TYPE_AECGePolyline2d:
      return sizeof (Dwg_AECGePolyline2d);
    case DWG_AEC_TYPE_AECGeProfile:
      return sizeof (Dwg_AECGeProfile);
    case DWG_AEC_TYPE_AECGeRing:
      return sizeof (Dwg_AECGeRing);
    case DWG_AEC_TYPE_AECGeRoofBody:
      return sizeof (Dwg_AECGeRoofBody);
    case DWG_AEC_TYPE_AECGeRoofFace:
      return sizeof (Dwg_AECGeRoofFace);
    case DWG_AEC_TYPE_AECGeRoofLine:
      return sizeof (Dwg_AECGeRoofLine);
    case DWG_AEC_TYPE_AECGeRoofProfile:
      return sizeof (Dwg_AECGeRoofProfile);
    case DWG_AEC_TYPE_AECGeRoofSegment:
      return sizeof (Dwg_AECGeRoofSegment);
    case DWG_AEC_TYPE_AECGeRoofSolution:
      return sizeof (Dwg_AECGeRoofSolution);
    case DWG_AEC_TYPE_AECGeSegment2d:
      return sizeof (Dwg_AECGeSegment2d);
    case DWG_AEC_TYPE_AECGeSlabEdge:
      return sizeof (Dwg_AECGeSlabEdge);
    case DWG_AEC_TYPE_AECGeSlabFace:
      return sizeof (Dwg_AECGeSlabFace);
    case DWG_AEC_TYPE_AECGeSlabLoop:
      return sizeof (Dwg_AECGeSlabLoop);
    case DWG_AEC_TYPE_AECGeometryVersionContainer:
      return sizeof (Dwg_AECGeometryVersionContainer);
    case DWG_AEC_TYPE_AECGraphicsStorage:
      return sizeof (Dwg_AECGraphicsStorage);
    case DWG_AEC_TYPE_AECGridAssemblyCell:
      return sizeof (Dwg_AECGridAssemblyCell);
    case DWG_AEC_TYPE_AECGridAssemblyEdge:
      return sizeof (Dwg_AECGridAssemblyEdge);
    case DWG_AEC_TYPE_AECImp2dSection:
      return sizeof (Dwg_AECImp2dSection);
    case DWG_AEC_TYPE_AECImp2dSectionStyle:
      return sizeof (Dwg_AECImp2dSectionStyle);
    case DWG_AEC_TYPE_AECImp2dSectionUnkSubObj:
      return sizeof (Dwg_AECImp2dSectionUnkSubObj);
    case DWG_AEC_TYPE_AECImpAnchor:
      return sizeof (Dwg_AECImpAnchor);
    case DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid:
      return sizeof (Dwg_AECImpAnchorBubToColumnGrid);
    case DWG_AEC_TYPE_AECImpAnchorEntToCurve:
      return sizeof (Dwg_AECImpAnchorEntToCurve);
    case DWG_AEC_TYPE_AECImpAnchorEntToEnt:
      return sizeof (Dwg_AECImpAnchorEntToEnt);
    case DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly:
      return sizeof (Dwg_AECImpAnchorEntToGridAssembly);
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell:
      return sizeof (Dwg_AECImpAnchorEntToLayoutCell);
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode:
      return sizeof (Dwg_AECImpAnchorEntToLayoutNode);
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume:
      return sizeof (Dwg_AECImpAnchorEntToLayoutVolume);
    case DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary:
      return sizeof (Dwg_AECImpAnchorEntToSpaceBoundary);
    case DWG_AEC_TYPE_AECImpAnchorEntToStairLanding:
      return sizeof (Dwg_AECImpAnchorEntToStairLanding);
    case DWG_AEC_TYPE_AECImpAnchorEntToWall:
      return sizeof (Dwg_AECImpAnchorEntToWall);
    case DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt:
      return sizeof (Dwg_AECImpAnchorExtendedTagToEnt);
    case DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair:
      return sizeof (Dwg_AECImpAnchorFreeRailingToStair);
    case DWG_AEC_TYPE_AECImpAnchorLeadEntToNode:
      return sizeof (Dwg_AECImpAnchorLeadEntToNode);
    case DWG_AEC_TYPE_AECImpAnchorMVBToUCS:
      return sizeof (Dwg_AECImpAnchorMVBToUCS);
    case DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall:
      return sizeof (Dwg_AECImpAnchorOpeningBaseToWall);
    case DWG_AEC_TYPE_AECImpAnchorPointToEnt:
      return sizeof (Dwg_AECImpAnchorPointToEnt);
    case DWG_AEC_TYPE_AECImpAnchorRailing:
      return sizeof (Dwg_AECImpAnchorRailing);
    case DWG_AEC_TYPE_AECImpAnchorRailingToObjects:
      return sizeof (Dwg_AECImpAnchorRailingToObjects);
    case DWG_AEC_TYPE_AECImpAnchorRailingToStair:
      return sizeof (Dwg_AECImpAnchorRailingToStair);
    case DWG_AEC_TYPE_AECImpAnchorTagToEnt:
      return sizeof (Dwg_AECImpAnchorTagToEnt);
    case DWG_AEC_TYPE_AECImpAnchorToNRef:
      return sizeof (Dwg_AECImpAnchorToNRef);
    case DWG_AEC_TYPE_AECImpAnchorToRef:
      return sizeof (Dwg_AECImpAnchorToRef);
    case DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall:
      return sizeof (Dwg_AECImpAnchorWinAssemblyToWall);
    case DWG_AEC_TYPE_AECImpArea:
      return sizeof (Dwg_AECImpArea);
    case DWG_AEC_TYPE_AECImpAreaGroup:
      return sizeof (Dwg_AECImpAreaGroup);
    case DWG_AEC_TYPE_AECImpAreaGroupDef:
      return sizeof (Dwg_AECImpAreaGroupDef);
    case DWG_AEC_TYPE_AECImpAreaGroupDefNode:
      return sizeof (Dwg_AECImpAreaGroupDefNode);
    case DWG_AEC_TYPE_AECImpAreaGroupStyle:
      return sizeof (Dwg_AECImpAreaGroupStyle);
    case DWG_AEC_TYPE_AECImpAreaModifier:
      return sizeof (Dwg_AECImpAreaModifier);
    case DWG_AEC_TYPE_AECImpAreaProposalNames:
      return sizeof (Dwg_AECImpAreaProposalNames);
    case DWG_AEC_TYPE_AECImpAreaStyle:
      return sizeof (Dwg_AECImpAreaStyle);
    case DWG_AEC_TYPE_AECImpArray:
      return sizeof (Dwg_AECImpArray);
    case DWG_AEC_TYPE_AECImpAssociativeDimensionChain:
      return sizeof (Dwg_AECImpAssociativeDimensionChain);
    case DWG_AEC_TYPE_AECImpBlockRef:
      return sizeof (Dwg_AECImpBlockRef);
    case DWG_AEC_TYPE_AECImpBlockRefPathDictRec:
      return sizeof (Dwg_AECImpBlockRefPathDictRec);
    case DWG_AEC_TYPE_AECImpBody:
      return sizeof (Dwg_AECImpBody);
    case DWG_AEC_TYPE_AECImpCamera:
      return sizeof (Dwg_AECImpCamera);
    case DWG_AEC_TYPE_AECImpCellLayoutTool:
      return sizeof (Dwg_AECImpCellLayoutTool);
    case DWG_AEC_TYPE_AECImpClassificationDef:
      return sizeof (Dwg_AECImpClassificationDef);
    case DWG_AEC_TYPE_AECImpClassificationSystemDef:
      return sizeof (Dwg_AECImpClassificationSystemDef);
    case DWG_AEC_TYPE_AECImpCleanupGroupDef:
      return sizeof (Dwg_AECImpCleanupGroupDef);
    case DWG_AEC_TYPE_AECImpClipVol:
      return sizeof (Dwg_AECImpClipVol);
    case DWG_AEC_TYPE_AECImpClipVolRes:
      return sizeof (Dwg_AECImpClipVolRes);
    case DWG_AEC_TYPE_AECImpCurtainWallLayout:
      return sizeof (Dwg_AECImpCurtainWallLayout);
    case DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle:
      return sizeof (Dwg_AECImpCurtainWallLayoutStyle);
    case DWG_AEC_TYPE_AECImpCurtainWallUnit:
      return sizeof (Dwg_AECImpCurtainWallUnit);
    case DWG_AEC_TYPE_AECImpCurtainWallUnitStyle:
      return sizeof (Dwg_AECImpCurtainWallUnitStyle);
    case DWG_AEC_TYPE_AECImpDcContent:
      return sizeof (Dwg_AECImpDcContent);
    case DWG_AEC_TYPE_AECImpDictRecord:
      return sizeof (Dwg_AECImpDictRecord);
    case DWG_AEC_TYPE_AECImpDimensionChain:
      return sizeof (Dwg_AECImpDimensionChain);
    case DWG_AEC_TYPE_AECImpDimensionGroup:
      return sizeof (Dwg_AECImpDimensionGroup);
    case DWG_AEC_TYPE_AECImpDimensionStyle:
      return sizeof (Dwg_AECImpDimensionStyle);
    case DWG_AEC_TYPE_AECImpDispRepConfig:
      return sizeof (Dwg_AECImpDispRepConfig);
    case DWG_AEC_TYPE_AECImpDispRepSet:
      return sizeof (Dwg_AECImpDispRepSet);
    case DWG_AEC_TYPE_AECImpDisplayTheme:
      return sizeof (Dwg_AECImpDisplayTheme);
    case DWG_AEC_TYPE_AECImpDisplayThemeStyle:
      return sizeof (Dwg_AECImpDisplayThemeStyle);
    case DWG_AEC_TYPE_AECImpDoor:
      return sizeof (Dwg_AECImpDoor);
    case DWG_AEC_TYPE_AECImpDoorStyle:
      return sizeof (Dwg_AECImpDoorStyle);
    case DWG_AEC_TYPE_AECImpEndcapStyle:
      return sizeof (Dwg_AECImpEndcapStyle);
    case DWG_AEC_TYPE_AECImpEnt:
      return sizeof (Dwg_AECImpEnt);
    case DWG_AEC_TYPE_AECImpEntRef:
      return sizeof (Dwg_AECImpEntRef);
    case DWG_AEC_TYPE_AECImpGeo:
      return sizeof (Dwg_AECImpGeo);
    case DWG_AEC_TYPE_AECImpGridAssembly:
      return sizeof (Dwg_AECImpGridAssembly);
    case DWG_AEC_TYPE_AECImpGridAssemblyStyle:
      return sizeof (Dwg_AECImpGridAssemblyStyle);
    case DWG_AEC_TYPE_AECImpLayerKeyStyle:
      return sizeof (Dwg_AECImpLayerKeyStyle);
    case DWG_AEC_TYPE_AECImpLayoutCurve:
      return sizeof (Dwg_AECImpLayoutCurve);
    case DWG_AEC_TYPE_AECImpLayoutGrid2d:
      return sizeof (Dwg_AECImpLayoutGrid2d);
    case DWG_AEC_TYPE_AECImpLayoutGrid3d:
      return sizeof (Dwg_AECImpLayoutGrid3d);
    case DWG_AEC_TYPE_AECImpLayoutTool:
      return sizeof (Dwg_AECImpLayoutTool);
    case DWG_AEC_TYPE_AECImpListDefinition:
      return sizeof (Dwg_AECImpListDefinition);
    case DWG_AEC_TYPE_AECImpMaskBlockDef:
      return sizeof (Dwg_AECImpMaskBlockDef);
    case DWG_AEC_TYPE_AECImpMaskBlockRef:
      return sizeof (Dwg_AECImpMaskBlockRef);
    case DWG_AEC_TYPE_AECImpMassElem:
      return sizeof (Dwg_AECImpMassElem);
    case DWG_AEC_TYPE_AECImpMassElemArch:
      return sizeof (Dwg_AECImpMassElemArch);
    case DWG_AEC_TYPE_AECImpMassElemBRep:
      return sizeof (Dwg_AECImpMassElemBRep);
    case DWG_AEC_TYPE_AECImpMassElemBarrelVault:
      return sizeof (Dwg_AECImpMassElemBarrelVault);
    case DWG_AEC_TYPE_AECImpMassElemBox:
      return sizeof (Dwg_AECImpMassElemBox);
    case DWG_AEC_TYPE_AECImpMassElemCone:
      return sizeof (Dwg_AECImpMassElemCone);
    case DWG_AEC_TYPE_AECImpMassElemCylinder:
      return sizeof (Dwg_AECImpMassElemCylinder);
    case DWG_AEC_TYPE_AECImpMassElemDome:
      return sizeof (Dwg_AECImpMassElemDome);
    case DWG_AEC_TYPE_AECImpMassElemDoric:
      return sizeof (Dwg_AECImpMassElemDoric);
    case DWG_AEC_TYPE_AECImpMassElemExtrusion:
      return sizeof (Dwg_AECImpMassElemExtrusion);
    case DWG_AEC_TYPE_AECImpMassElemGable:
      return sizeof (Dwg_AECImpMassElemGable);
    case DWG_AEC_TYPE_AECImpMassElemIsoc:
      return sizeof (Dwg_AECImpMassElemIsoc);
    case DWG_AEC_TYPE_AECImpMassElemPyramid:
      return sizeof (Dwg_AECImpMassElemPyramid);
    case DWG_AEC_TYPE_AECImpMassElemRevolution:
      return sizeof (Dwg_AECImpMassElemRevolution);
    case DWG_AEC_TYPE_AECImpMassElemRightTriangle:
      return sizeof (Dwg_AECImpMassElemRightTriangle);
    case DWG_AEC_TYPE_AECImpMassElemSphere:
      return sizeof (Dwg_AECImpMassElemSphere);
    case DWG_AEC_TYPE_AECImpMassElemStyle:
      return sizeof (Dwg_AECImpMassElemStyle);
    case DWG_AEC_TYPE_AECImpMassGroup:
      return sizeof (Dwg_AECImpMassGroup);
    case DWG_AEC_TYPE_AECImpMaterialDef:
      return sizeof (Dwg_AECImpMaterialDef);
    case DWG_AEC_TYPE_AECImpMvBlockDef:
      return sizeof (Dwg_AECImpMvBlockDef);
    case DWG_AEC_TYPE_AECImpMvBlockRef:
      return sizeof (Dwg_AECImpMvBlockRef);
    case DWG_AEC_TYPE_AECImpObj:
      return sizeof (Dwg_AECImpObj);
    case DWG_AEC_TYPE_AECImpOpenFiller:
      return sizeof (Dwg_AECImpOpenFiller);
    case DWG_AEC_TYPE_AECImpOpening:
      return sizeof (Dwg_AECImpOpening);
    case DWG_AEC_TYPE_AECImpOpeningBase:
      return sizeof (Dwg_AECImpOpeningBase);
    case DWG_AEC_TYPE_AECImpOpeningEndcapStyle:
      return sizeof (Dwg_AECImpOpeningEndcapStyle);
    case DWG_AEC_TYPE_AECImpPoint:
      return sizeof (Dwg_AECImpPoint);
    case DWG_AEC_TYPE_AECImpPolygon:
      return sizeof (Dwg_AECImpPolygon);
    case DWG_AEC_TYPE_AECImpPolygonStyle:
      return sizeof (Dwg_AECImpPolygonStyle);
    case DWG_AEC_TYPE_AECImpProfileDef:
      return sizeof (Dwg_AECImpProfileDef);
    case DWG_AEC_TYPE_AECImpPropSetOverrideContainer:
      return sizeof (Dwg_AECImpPropSetOverrideContainer);
    case DWG_AEC_TYPE_AECImpPropertySet:
      return sizeof (Dwg_AECImpPropertySet);
    case DWG_AEC_TYPE_AECImpPropertySetDef:
      return sizeof (Dwg_AECImpPropertySetDef);
    case DWG_AEC_TYPE_AECImpRail:
      return sizeof (Dwg_AECImpRail);
    case DWG_AEC_TYPE_AECImpRailing:
      return sizeof (Dwg_AECImpRailing);
    case DWG_AEC_TYPE_AECImpRailingPostDef:
      return sizeof (Dwg_AECImpRailingPostDef);
    case DWG_AEC_TYPE_AECImpRailingStyle:
      return sizeof (Dwg_AECImpRailingStyle);
    case DWG_AEC_TYPE_AECImpRailingVerticalCompMassing:
      return sizeof (Dwg_AECImpRailingVerticalCompMassing);
    case DWG_AEC_TYPE_AECImpRailingVerticalComponent:
      return sizeof (Dwg_AECImpRailingVerticalComponent);
    case DWG_AEC_TYPE_AECImpRoof:
      return sizeof (Dwg_AECImpRoof);
    case DWG_AEC_TYPE_AECImpScheduleDataFormat:
      return sizeof (Dwg_AECImpScheduleDataFormat);
    case DWG_AEC_TYPE_AECImpScheduleTable:
      return sizeof (Dwg_AECImpScheduleTable);
    case DWG_AEC_TYPE_AECImpScheduleTableStyle:
      return sizeof (Dwg_AECImpScheduleTableStyle);
    case DWG_AEC_TYPE_AECImpSlab:
      return sizeof (Dwg_AECImpSlab);
    case DWG_AEC_TYPE_AECImpSlabEdgeStyle:
      return sizeof (Dwg_AECImpSlabEdgeStyle);
    case DWG_AEC_TYPE_AECImpSlabStyle:
      return sizeof (Dwg_AECImpSlabStyle);
    case DWG_AEC_TYPE_AECImpSlice:
      return sizeof (Dwg_AECImpSlice);
    case DWG_AEC_TYPE_AECImpSpace:
      return sizeof (Dwg_AECImpSpace);
    case DWG_AEC_TYPE_AECImpSpace2d:
      return sizeof (Dwg_AECImpSpace2d);
    case DWG_AEC_TYPE_AECImpSpaceBoundary:
      return sizeof (Dwg_AECImpSpaceBoundary);
    case DWG_AEC_TYPE_AECImpSpaceExtrusion:
      return sizeof (Dwg_AECImpSpaceExtrusion);
    case DWG_AEC_TYPE_AECImpSpaceFreeform:
      return sizeof (Dwg_AECImpSpaceFreeform);
    case DWG_AEC_TYPE_AECImpSpaceModifier:
      return sizeof (Dwg_AECImpSpaceModifier);
    case DWG_AEC_TYPE_AECImpSpaceProfileBased:
      return sizeof (Dwg_AECImpSpaceProfileBased);
    case DWG_AEC_TYPE_AECImpSpaceStyle:
      return sizeof (Dwg_AECImpSpaceStyle);
    case DWG_AEC_TYPE_AECImpStair:
      return sizeof (Dwg_AECImpStair);
    case DWG_AEC_TYPE_AECImpStairCalculatorData:
      return sizeof (Dwg_AECImpStairCalculatorData);
    case DWG_AEC_TYPE_AECImpStairCalculatorLimits:
      return sizeof (Dwg_AECImpStairCalculatorLimits);
    case DWG_AEC_TYPE_AECImpStairComponent:
      return sizeof (Dwg_AECImpStairComponent);
    case DWG_AEC_TYPE_AECImpStairCustomComponent:
      return sizeof (Dwg_AECImpStairCustomComponent);
    case DWG_AEC_TYPE_AECImpStairFlight:
      return sizeof (Dwg_AECImpStairFlight);
    case DWG_AEC_TYPE_AECImpStairFlightArc:
      return sizeof (Dwg_AECImpStairFlightArc);
    case DWG_AEC_TYPE_AECImpStairFlightLinear:
      return sizeof (Dwg_AECImpStairFlightLinear);
    case DWG_AEC_TYPE_AECImpStairStyle:
      return sizeof (Dwg_AECImpStairStyle);
    case DWG_AEC_TYPE_AECImpStairTurn:
      return sizeof (Dwg_AECImpStairTurn);
    case DWG_AEC_TYPE_AECImpStdSizeOpeningList:
      return sizeof (Dwg_AECImpStdSizeOpeningList);
    case DWG_AEC_TYPE_AECImpTree:
      return sizeof (Dwg_AECImpTree);
    case DWG_AEC_TYPE_AECImpVolumeLayoutTool:
      return sizeof (Dwg_AECImpVolumeLayoutTool);
    case DWG_AEC_TYPE_AECImpWall:
      return sizeof (Dwg_AECImpWall);
    case DWG_AEC_TYPE_AECImpWallArc:
      return sizeof (Dwg_AECImpWallArc);
    case DWG_AEC_TYPE_AECImpWallLinear:
      return sizeof (Dwg_AECImpWallLinear);
    case DWG_AEC_TYPE_AECImpWallModStyle:
      return sizeof (Dwg_AECImpWallModStyle);
    case DWG_AEC_TYPE_AECImpWallStyle:
      return sizeof (Dwg_AECImpWallStyle);
    case DWG_AEC_TYPE_AECImpWindow:
      return sizeof (Dwg_AECImpWindow);
    case DWG_AEC_TYPE_AECImpWindowAssembly:
      return sizeof (Dwg_AECImpWindowAssembly);
    case DWG_AEC_TYPE_AECImpWindowAssemblyStyle:
      return sizeof (Dwg_AECImpWindowAssemblyStyle);
    case DWG_AEC_TYPE_AECImpWindowStyle:
      return sizeof (Dwg_AECImpWindowStyle);
    case DWG_AEC_TYPE_AECImpZone:
      return sizeof (Dwg_AECImpZone);
    case DWG_AEC_TYPE_AECImpZoneDef:
      return sizeof (Dwg_AECImpZoneDef);
    case DWG_AEC_TYPE_AECImpZoneDefNode:
      return sizeof (Dwg_AECImpZoneDefNode);
    case DWG_AEC_TYPE_AECImpZoneStyle:
      return sizeof (Dwg_AECImpZoneStyle);
    case DWG_AEC_TYPE_AECIndexSpecifier:
      return sizeof (Dwg_AECIndexSpecifier);
    case DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge:
      return sizeof (Dwg_AECIndexSpecifierBoundaryEdge);
    case DWG_AEC_TYPE_AECIndexSpecifierExplicit:
      return sizeof (Dwg_AECIndexSpecifierExplicit);
    case DWG_AEC_TYPE_AECIndexSpecifierLocation:
      return sizeof (Dwg_AECIndexSpecifierLocation);
    case DWG_AEC_TYPE_AECInstanceBasedValue:
      return sizeof (Dwg_AECInstanceBasedValue);
    case DWG_AEC_TYPE_AECInterferenceEntityData:
      return sizeof (Dwg_AECInterferenceEntityData);
    case DWG_AEC_TYPE_AECInterferenceEntityProfileData:
      return sizeof (Dwg_AECInterferenceEntityProfileData);
    case DWG_AEC_TYPE_AECLayerKeyDefinition:
      return sizeof (Dwg_AECLayerKeyDefinition);
    case DWG_AEC_TYPE_AECLayoutCell:
      return sizeof (Dwg_AECLayoutCell);
    case DWG_AEC_TYPE_AECLayoutCurveNode:
      return sizeof (Dwg_AECLayoutCurveNode);
    case DWG_AEC_TYPE_AECLayoutGrid2dCell:
      return sizeof (Dwg_AECLayoutGrid2dCell);
    case DWG_AEC_TYPE_AECLayoutGrid2dNode:
      return sizeof (Dwg_AECLayoutGrid2dNode);
    case DWG_AEC_TYPE_AECLayoutGrid3dCell:
      return sizeof (Dwg_AECLayoutGrid3dCell);
    case DWG_AEC_TYPE_AECLayoutGrid3dNode:
      return sizeof (Dwg_AECLayoutGrid3dNode);
    case DWG_AEC_TYPE_AECLayoutGrid3dVolume:
      return sizeof (Dwg_AECLayoutGrid3dVolume);
    case DWG_AEC_TYPE_AECLayoutNode:
      return sizeof (Dwg_AECLayoutNode);
    case DWG_AEC_TYPE_AECLayoutVolume:
      return sizeof (Dwg_AECLayoutVolume);
    case DWG_AEC_TYPE_AECLineWorkComponent:
      return sizeof (Dwg_AECLineWorkComponent);
    case DWG_AEC_TYPE_AECLineWorkRule:
      return sizeof (Dwg_AECLineWorkRule);
    case DWG_AEC_TYPE_AECMuntinsBlock:
      return sizeof (Dwg_AECMuntinsBlock);
    case DWG_AEC_TYPE_AECMvBlockAttribute:
      return sizeof (Dwg_AECMvBlockAttribute);
    case DWG_AEC_TYPE_AECMvBlockDispRepDef:
      return sizeof (Dwg_AECMvBlockDispRepDef);
    case DWG_AEC_TYPE_AECMvBlockViewDefinition:
      return sizeof (Dwg_AECMvBlockViewDefinition);
    case DWG_AEC_TYPE_AECMvBlockViewInstance:
      return sizeof (Dwg_AECMvBlockViewInstance);
    case DWG_AEC_TYPE_AECOverride:
      return sizeof (Dwg_AECOverride);
    case DWG_AEC_TYPE_AECOverrideCalculationModifier:
      return sizeof (Dwg_AECOverrideCalculationModifier);
    case DWG_AEC_TYPE_AECOverrideCanBoundSpaces:
      return sizeof (Dwg_AECOverrideCanBoundSpaces);
    case DWG_AEC_TYPE_AECOverrideDispProps:
      return sizeof (Dwg_AECOverrideDispProps);
    case DWG_AEC_TYPE_AECOverrideHatchAlignment:
      return sizeof (Dwg_AECOverrideHatchAlignment);
    case DWG_AEC_TYPE_AECOverrideMask:
      return sizeof (Dwg_AECOverrideMask);
    case DWG_AEC_TYPE_AECOverrideMaterialAssignment:
      return sizeof (Dwg_AECOverrideMaterialAssignment);
    case DWG_AEC_TYPE_AECOverrideScheduleDataLocation:
      return sizeof (Dwg_AECOverrideScheduleDataLocation);
    case DWG_AEC_TYPE_AECProperty:
      return sizeof (Dwg_AECProperty);
    case DWG_AEC_TYPE_AECPropertyDef:
      return sizeof (Dwg_AECPropertyDef);
    case DWG_AEC_TYPE_AECPropertyDefAnchor:
      return sizeof (Dwg_AECPropertyDefAnchor);
    case DWG_AEC_TYPE_AECPropertyDefClassification:
      return sizeof (Dwg_AECPropertyDefClassification);
    case DWG_AEC_TYPE_AECPropertyDefFormula:
      return sizeof (Dwg_AECPropertyDefFormula);
    case DWG_AEC_TYPE_AECPropertyDefGraphic:
      return sizeof (Dwg_AECPropertyDefGraphic);
    case DWG_AEC_TYPE_AECPropertyDefLocation:
      return sizeof (Dwg_AECPropertyDefLocation);
    case DWG_AEC_TYPE_AECPropertyDefMaterial:
      return sizeof (Dwg_AECPropertyDefMaterial);
    case DWG_AEC_TYPE_AECPropertyDefProject:
      return sizeof (Dwg_AECPropertyDefProject);
    case DWG_AEC_TYPE_AECRailing:
      return sizeof (Dwg_AECRailing);
    case DWG_AEC_TYPE_AECRailingHeightInfo:
      return sizeof (Dwg_AECRailingHeightInfo);
    case DWG_AEC_TYPE_AECRailingLowerProfile:
      return sizeof (Dwg_AECRailingLowerProfile);
    case DWG_AEC_TYPE_AECRailingPost:
      return sizeof (Dwg_AECRailingPost);
    case DWG_AEC_TYPE_AECRailingVerticalComponent:
      return sizeof (Dwg_AECRailingVerticalComponent);
    case DWG_AEC_TYPE_AECRoofComp:
      return sizeof (Dwg_AECRoofComp);
    case DWG_AEC_TYPE_AECSDbDispPropsMember:
      return sizeof (Dwg_AECSDbDispPropsMember);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberLogical:
      return sizeof (Dwg_AECSDbDispPropsMemberLogical);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlan:
      return sizeof (Dwg_AECSDbDispPropsMemberPlan);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlanSketch:
      return sizeof (Dwg_AECSDbDispPropsMemberPlanSketch);
    case DWG_AEC_TYPE_AECSDbDispPropsMemberProjected:
      return sizeof (Dwg_AECSDbDispPropsMemberProjected);
    case DWG_AEC_TYPE_AECSDbDispRepMember:
      return sizeof (Dwg_AECSDbDispRepMember);
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDesign:
      return sizeof (Dwg_AECSDbDispRepMemberElevationDesign);
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDetail:
      return sizeof (Dwg_AECSDbDispRepMemberElevationDetail);
    case DWG_AEC_TYPE_AECSDbDispRepMemberLogical:
      return sizeof (Dwg_AECSDbDispRepMemberLogical);
    case DWG_AEC_TYPE_AECSDbDispRepMemberModel:
      return sizeof (Dwg_AECSDbDispRepMemberModel);
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDesign:
      return sizeof (Dwg_AECSDbDispRepMemberModelDesign);
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDetail:
      return sizeof (Dwg_AECSDbDispRepMemberModelDetail);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan:
      return sizeof (Dwg_AECSDbDispRepMemberPlan);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan100:
      return sizeof (Dwg_AECSDbDispRepMemberPlan100);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan50:
      return sizeof (Dwg_AECSDbDispRepMemberPlan50);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDesign:
      return sizeof (Dwg_AECSDbDispRepMemberPlanDesign);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDetail:
      return sizeof (Dwg_AECSDbDispRepMemberPlanDetail);
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanSketch:
      return sizeof (Dwg_AECSDbDispRepMemberPlanSketch);
    case DWG_AEC_TYPE_AECSDbDispRepMemberProjected:
      return sizeof (Dwg_AECSDbDispRepMemberProjected);
    case DWG_AEC_TYPE_AECSDbMember:
      return sizeof (Dwg_AECSDbMember);
    case DWG_AEC_TYPE_AECSDbMemberNodeShape:
      return sizeof (Dwg_AECSDbMemberNodeShape);
    case DWG_AEC_TYPE_AECSDbMemberStyle:
      return sizeof (Dwg_AECSDbMemberStyle);
    case DWG_AEC_TYPE_AECSDbVarsStructureBase:
      return sizeof (Dwg_AECSDbVarsStructureBase);
    case DWG_AEC_TYPE_AECSImpMember:
      return sizeof (Dwg_AECSImpMember);
    case DWG_AEC_TYPE_AECSImpMemberNodeShape:
      return sizeof (Dwg_AECSImpMemberNodeShape);
    case DWG_AEC_TYPE_AECSImpMemberStyle:
      return sizeof (Dwg_AECSImpMemberStyle);
    case DWG_AEC_TYPE_AECSMemberBodyModifier:
      return sizeof (Dwg_AECSMemberBodyModifier);
    case DWG_AEC_TYPE_AECSMemberComponent:
      return sizeof (Dwg_AECSMemberComponent);
    case DWG_AEC_TYPE_AECSMemberInterference:
      return sizeof (Dwg_AECSMemberInterference);
    case DWG_AEC_TYPE_AECSMemberNodeComponent:
      return sizeof (Dwg_AECSMemberNodeComponent);
    case DWG_AEC_TYPE_AECSMemberNodeId:
      return sizeof (Dwg_AECSMemberNodeId);
    case DWG_AEC_TYPE_AECSMemberNodeShapeDef:
      return sizeof (Dwg_AECSMemberNodeShapeDef);
    case DWG_AEC_TYPE_AECSTrimPlane:
      return sizeof (Dwg_AECSTrimPlane);
    case DWG_AEC_TYPE_AECScheduleTableCellFormat:
      return sizeof (Dwg_AECScheduleTableCellFormat);
    case DWG_AEC_TYPE_AECScheduleTableCellFormatOverride:
      return sizeof (Dwg_AECScheduleTableCellFormatOverride);
    case DWG_AEC_TYPE_AECScheduleTableSorting:
      return sizeof (Dwg_AECScheduleTableSorting);
    case DWG_AEC_TYPE_AECScheduleTableStyleColumn:
      return sizeof (Dwg_AECScheduleTableStyleColumn);
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderNode:
      return sizeof (Dwg_AECScheduleTableStyleHeaderNode);
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree:
      return sizeof (Dwg_AECScheduleTableStyleHeaderTree);
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode:
      return sizeof (Dwg_AECScheduleTableStyleHeaderTreeNode);
    case DWG_AEC_TYPE_AECSectionSegment:
      return sizeof (Dwg_AECSectionSegment);
    case DWG_AEC_TYPE_AECSectionVertex:
      return sizeof (Dwg_AECSectionVertex);
    case DWG_AEC_TYPE_AECSlabCustomGeometry:
      return sizeof (Dwg_AECSlabCustomGeometry);
    case DWG_AEC_TYPE_AECSlabCustomGeometryBody:
      return sizeof (Dwg_AECSlabCustomGeometryBody);
    case DWG_AEC_TYPE_AECSlabInterference:
      return sizeof (Dwg_AECSlabInterference);
    case DWG_AEC_TYPE_AECSlabStyleComp:
      return sizeof (Dwg_AECSlabStyleComp);
    case DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue:
      return sizeof (Dwg_AECSlabStyleCompInstanceBasedValue);
    case DWG_AEC_TYPE_AECSlabStyleCompPos:
      return sizeof (Dwg_AECSlabStyleCompPos);
    case DWG_AEC_TYPE_AECSpaceEdge:
      return sizeof (Dwg_AECSpaceEdge);
    case DWG_AEC_TYPE_AECSpaceGraph:
      return sizeof (Dwg_AECSpaceGraph);
    case DWG_AEC_TYPE_AECSpaceJoint:
      return sizeof (Dwg_AECSpaceJoint);
    case DWG_AEC_TYPE_AECSpaceObject:
      return sizeof (Dwg_AECSpaceObject);
    case DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier:
      return sizeof (Dwg_AECSpaceOverrideCalculationModifier);
    case DWG_AEC_TYPE_AECSpaceSurface:
      return sizeof (Dwg_AECSpaceSurface);
    case DWG_AEC_TYPE_AECSpaceSurfaceComponent:
      return sizeof (Dwg_AECSpaceSurfaceComponent);
    case DWG_AEC_TYPE_AECSpaceSurfaceData:
      return sizeof (Dwg_AECSpaceSurfaceData);
    case DWG_AEC_TYPE_AECStairBodyModifier:
      return sizeof (Dwg_AECStairBodyModifier);
    case DWG_AEC_TYPE_AECStairCalculatorData:
      return sizeof (Dwg_AECStairCalculatorData);
    case DWG_AEC_TYPE_AECStairCalculatorLimits:
      return sizeof (Dwg_AECStairCalculatorLimits);
    case DWG_AEC_TYPE_AECStairCompDef:
      return sizeof (Dwg_AECStairCompDef);
    case DWG_AEC_TYPE_AECStairComponent:
      return sizeof (Dwg_AECStairComponent);
    case DWG_AEC_TYPE_AECStairCreator:
      return sizeof (Dwg_AECStairCreator);
    case DWG_AEC_TYPE_AECStairCreatorCustom:
      return sizeof (Dwg_AECStairCreatorCustom);
    case DWG_AEC_TYPE_AECStairCreatorMultiLanding:
      return sizeof (Dwg_AECStairCreatorMultiLanding);
    case DWG_AEC_TYPE_AECStairCreatorSpiral:
      return sizeof (Dwg_AECStairCreatorSpiral);
    case DWG_AEC_TYPE_AECStairCreatorUShaped:
      return sizeof (Dwg_AECStairCreatorUShaped);
    case DWG_AEC_TYPE_AECStairCustomComponent:
      return sizeof (Dwg_AECStairCustomComponent);
    case DWG_AEC_TYPE_AECStairCustomTreadDef:
      return sizeof (Dwg_AECStairCustomTreadDef);
    case DWG_AEC_TYPE_AECStairFlight:
      return sizeof (Dwg_AECStairFlight);
    case DWG_AEC_TYPE_AECStairFlightSpan:
      return sizeof (Dwg_AECStairFlightSpan);
    case DWG_AEC_TYPE_AECStairInterference:
      return sizeof (Dwg_AECStairInterference);
    case DWG_AEC_TYPE_AECStairStringerCompDef:
      return sizeof (Dwg_AECStairStringerCompDef);
    case DWG_AEC_TYPE_AECStairTurn:
      return sizeof (Dwg_AECStairTurn);
    case DWG_AEC_TYPE_AECStdSizeOpening:
      return sizeof (Dwg_AECStdSizeOpening);
    case DWG_AEC_TYPE_AECStorageArc:
      return sizeof (Dwg_AECStorageArc);
    case DWG_AEC_TYPE_AECStorageFace:
      return sizeof (Dwg_AECStorageFace);
    case DWG_AEC_TYPE_AECStorageHatch:
      return sizeof (Dwg_AECStorageHatch);
    case DWG_AEC_TYPE_AECStoragePline:
      return sizeof (Dwg_AECStoragePline);
    case DWG_AEC_TYPE_AECStoragePoint:
      return sizeof (Dwg_AECStoragePoint);
    case DWG_AEC_TYPE_AECStorageShell:
      return sizeof (Dwg_AECStorageShell);
    case DWG_AEC_TYPE_AECSubObj:
      return sizeof (Dwg_AECSubObj);
    case DWG_AEC_TYPE_AECUnitType:
      return sizeof (Dwg_AECUnitType);
    case DWG_AEC_TYPE_AECUnitVar:
      return sizeof (Dwg_AECUnitVar);
    case DWG_AEC_TYPE_AECViewRelatedOverride:
      return sizeof (Dwg_AECViewRelatedOverride);
    case DWG_AEC_TYPE_AECWallCleanupRadiusOverride:
      return sizeof (Dwg_AECWallCleanupRadiusOverride);
    case DWG_AEC_TYPE_AECWallCompOverride:
      return sizeof (Dwg_AECWallCompOverride);
    case DWG_AEC_TYPE_AECWallCustomGeometry:
      return sizeof (Dwg_AECWallCustomGeometry);
    case DWG_AEC_TYPE_AECWallCustomGeometryBody:
      return sizeof (Dwg_AECWallCustomGeometryBody);
    case DWG_AEC_TYPE_AECWallCustomGeometrySweep:
      return sizeof (Dwg_AECWallCustomGeometrySweep);
    case DWG_AEC_TYPE_AECWallCutLine:
      return sizeof (Dwg_AECWallCutLine);
    case DWG_AEC_TYPE_AECWallCutLineAnchor:
      return sizeof (Dwg_AECWallCutLineAnchor);
    case DWG_AEC_TYPE_AECWallElev:
      return sizeof (Dwg_AECWallElev);
    case DWG_AEC_TYPE_AECWallInterference:
      return sizeof (Dwg_AECWallInterference);
    case DWG_AEC_TYPE_AECWallMergeInfo:
      return sizeof (Dwg_AECWallMergeInfo);
    case DWG_AEC_TYPE_AECWallModifier:
      return sizeof (Dwg_AECWallModifier);
    case DWG_AEC_TYPE_AECWallStyleComp:
      return sizeof (Dwg_AECWallStyleComp);
    case DWG_AEC_TYPE_AECWallStyleCompPos:
      return sizeof (Dwg_AECWallStyleCompPos);
    case DWG_AEC_TYPE_AECWallStyleEndcapOverride:
      return sizeof (Dwg_AECWallStyleEndcapOverride);
    case DWG_AEC_TYPE_AECWallStyleOverride:
      return sizeof (Dwg_AECWallStyleOverride);
    case DWG_AEC_TYPE_AECWallStylePriorityOverride:
      return sizeof (Dwg_AECWallStylePriorityOverride);
    case DWG_AEC_TYPE_AECWindowMuntinsBlock:
      return sizeof (Dwg_AECWindowMuntinsBlock);
    case DWG_AEC_TYPE_AECZoneDefNode:
      return sizeof (Dwg_AECZoneDefNode);
    case DWG_AEC_TYPE_AECZoneInterferenceData:
      return sizeof (Dwg_AECZoneInterferenceData);
    case DWG_AEC_TYPE_AEC_OdGeCurve2d:
      return sizeof (Dwg_AEC_OdGeCurve2d);
    case DWG_AEC_TYPE_AEC_OdGeCurve3d:
      return sizeof (Dwg_AEC_OdGeCurve3d);
    case DWG_AEC_TYPE_AecCvViewSection:
      return sizeof (Dwg_AecCvViewSection);
    default:
      return AEC_EXT_SIZEOF (type);
    }
}
#endif /* IS_DECODER */

/* any owned implementation object. fixed is the type of a member with a
   fixed class, without the class header. */
static int DWG_PRIVATE_N (ACTION, AEC_ImpObj) (
    Dwg_AEC_ImpObj *restrict _obj, Bit_Chain *dat, Bit_Chain *hdl_dat,
    Bit_Chain *str_dat, Dwg_Object *restrict obj, const Dwg_AEC_Type fixed)
{
  BITCODE_BL vcount = 0;
  Dwg_Data *dwg = obj->parent;
  int error = 0;
  BITCODE_BS leaf_class;
  (void)vcount;
  (void)dwg;
  AEC_IMPOBJ_HEADER
  leaf_class = aec_leaf_class;
  aec_leaf_class = _obj->classid;
  switch (_obj->type)
    {
    case DWG_AEC_TYPE_ACAECBinRecord:
      AEC_DISPATCH (ACAECBinRecord);
      break;
    case DWG_AEC_TYPE_AEC2dSectionHatchRegion:
      AEC_DISPATCH (AEC2dSectionHatchRegion);
      break;
    case DWG_AEC_TYPE_AEC2dSectionSegmentGroup:
      AEC_DISPATCH (AEC2dSectionSegmentGroup);
      break;
    case DWG_AEC_TYPE_AECAbstractTreeNode:
      AEC_DISPATCH (AECAbstractTreeNode);
      break;
    case DWG_AEC_TYPE_AECAbstractTreeNodeSpace:
      AEC_DISPATCH (AECAbstractTreeNodeSpace);
      break;
    case DWG_AEC_TYPE_AECAnchorToCurveX:
      AEC_DISPATCH (AECAnchorToCurveX);
      break;
    case DWG_AEC_TYPE_AECAnchorToCurveY:
      AEC_DISPATCH (AECAnchorToCurveY);
      break;
    case DWG_AEC_TYPE_AECAnchorToCurveZ:
      AEC_DISPATCH (AECAnchorToCurveZ);
      break;
    case DWG_AEC_TYPE_AECAreaGroupDefNode:
      AEC_DISPATCH (AECAreaGroupDefNode);
      break;
    case DWG_AEC_TYPE_AECAttribute:
      AEC_DISPATCH (AECAttribute);
      break;
    case DWG_AEC_TYPE_AECAttributeAecId:
      AEC_DISPATCH (AECAttributeAecId);
      break;
    case DWG_AEC_TYPE_AECAttributeUnknown1:
      AEC_DISPATCH (AECAttributeUnknown1);
      break;
    case DWG_AEC_TYPE_AECBaluster:
      AEC_DISPATCH (AECBaluster);
      break;
    case DWG_AEC_TYPE_AECBrepFacets:
      AEC_DISPATCH (AECBrepFacets);
      break;
    case DWG_AEC_TYPE_AECCDbContour:
      AEC_DISPATCH (AECCDbContour);
      break;
    case DWG_AEC_TYPE_AECCDbContourStyle:
      AEC_DISPATCH (AECCDbContourStyle);
      break;
    case DWG_AEC_TYPE_AECCDbPoint:
      AEC_DISPATCH (AECCDbPoint);
      break;
    case DWG_AEC_TYPE_AECCDbViewContour:
      AEC_DISPATCH (AECCDbViewContour);
      break;
    case DWG_AEC_TYPE_AECCDbViewPoint:
      AEC_DISPATCH (AECCDbViewPoint);
      break;
    case DWG_AEC_TYPE_AECCImpContour:
      AEC_DISPATCH (AECCImpContour);
      break;
    case DWG_AEC_TYPE_AECCImpContourStyle:
      AEC_DISPATCH (AECCImpContourStyle);
      break;
    case DWG_AEC_TYPE_AECCImpPoint:
      AEC_DISPATCH (AECCImpPoint);
      break;
    case DWG_AEC_TYPE_AECCViewGrade:
      AEC_DISPATCH (AECCViewGrade);
      break;
    case DWG_AEC_TYPE_AECClassificationArray:
      AEC_DISPATCH (AECClassificationArray);
      break;
    case DWG_AEC_TYPE_AECClassificationTree:
      AEC_DISPATCH (AECClassificationTree);
      break;
    case DWG_AEC_TYPE_AECContentBlock:
      AEC_DISPATCH (AECContentBlock);
      break;
    case DWG_AEC_TYPE_AECCustomDoorBlock:
      AEC_DISPATCH (AECCustomDoorBlock);
      break;
    case DWG_AEC_TYPE_AECCustomGridNode:
      AEC_DISPATCH (AECCustomGridNode);
      break;
    case DWG_AEC_TYPE_AECCustomMemberBlock:
      AEC_DISPATCH (AECCustomMemberBlock);
      break;
    case DWG_AEC_TYPE_AECCustomOpenFillerBlock:
      AEC_DISPATCH (AECCustomOpenFillerBlock);
      break;
    case DWG_AEC_TYPE_AECCustomOpeningBlock:
      AEC_DISPATCH (AECCustomOpeningBlock);
      break;
    case DWG_AEC_TYPE_AECCustomRailingBlock:
      AEC_DISPATCH (AECCustomRailingBlock);
      break;
    case DWG_AEC_TYPE_AECCustomRailingProfile:
      AEC_DISPATCH (AECCustomRailingProfile);
      break;
    case DWG_AEC_TYPE_AECCustomRailingRepresentation:
      AEC_DISPATCH (AECCustomRailingRepresentation);
      break;
    case DWG_AEC_TYPE_AECCustomWindowBlock:
      AEC_DISPATCH (AECCustomWindowBlock);
      break;
    case DWG_AEC_TYPE_AECDb2dSection:
      AEC_DISPATCH (AECDb2dSection);
      break;
    case DWG_AEC_TYPE_AECDb2dSectionStyle:
      AEC_DISPATCH (AECDb2dSectionStyle);
      break;
    case DWG_AEC_TYPE_AECDbAnchor:
      AEC_DISPATCH (AECDbAnchor);
      break;
    case DWG_AEC_TYPE_AECDbAnchorBubToColumnGrid:
      AEC_DISPATCH (AECDbAnchorBubToColumnGrid);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToCurve:
      AEC_DISPATCH (AECDbAnchorEntToCurve);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToEnt:
      AEC_DISPATCH (AECDbAnchorEntToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToGridAssembly:
      AEC_DISPATCH (AECDbAnchorEntToGridAssembly);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutCell:
      AEC_DISPATCH (AECDbAnchorEntToLayoutCell);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutNode:
      AEC_DISPATCH (AECDbAnchorEntToLayoutNode);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToLayoutVolume:
      AEC_DISPATCH (AECDbAnchorEntToLayoutVolume);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToStairLanding:
      AEC_DISPATCH (AECDbAnchorEntToStairLanding);
      break;
    case DWG_AEC_TYPE_AECDbAnchorEntToWall:
      AEC_DISPATCH (AECDbAnchorEntToWall);
      break;
    case DWG_AEC_TYPE_AECDbAnchorExtendedTagToEnt:
      AEC_DISPATCH (AECDbAnchorExtendedTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorFreeRailingToStair:
      AEC_DISPATCH (AECDbAnchorFreeRailingToStair);
      break;
    case DWG_AEC_TYPE_AECDbAnchorLeadEntToNode:
      AEC_DISPATCH (AECDbAnchorLeadEntToNode);
      break;
    case DWG_AEC_TYPE_AECDbAnchorMVBToUCS:
      AEC_DISPATCH (AECDbAnchorMVBToUCS);
      break;
    case DWG_AEC_TYPE_AECDbAnchorOpeningBaseToWall:
      AEC_DISPATCH (AECDbAnchorOpeningBaseToWall);
      break;
    case DWG_AEC_TYPE_AECDbAnchorPointToEnt:
      AEC_DISPATCH (AECDbAnchorPointToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorRailing:
      AEC_DISPATCH (AECDbAnchorRailing);
      break;
    case DWG_AEC_TYPE_AECDbAnchorRailingToObjects:
      AEC_DISPATCH (AECDbAnchorRailingToObjects);
      break;
    case DWG_AEC_TYPE_AECDbAnchorRailingToStair:
      AEC_DISPATCH (AECDbAnchorRailingToStair);
      break;
    case DWG_AEC_TYPE_AECDbAnchorTagToEnt:
      AEC_DISPATCH (AECDbAnchorTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToNRef:
      AEC_DISPATCH (AECDbAnchorToNRef);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToRef:
      AEC_DISPATCH (AECDbAnchorToRef);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTrans:
      AEC_DISPATCH (AECDbAnchorToRefFreeTrans);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToRefFreeTransOpening:
      AEC_DISPATCH (AECDbAnchorToRefFreeTransOpening);
      break;
    case DWG_AEC_TYPE_AECDbAnchorToSpaceBoundary:
      AEC_DISPATCH (AECDbAnchorToSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbAnchorWinAssemblyToWall:
      AEC_DISPATCH (AECDbAnchorWinAssemblyToWall);
      break;
    case DWG_AEC_TYPE_AECDbArea:
      AEC_DISPATCH (AECDbArea);
      break;
    case DWG_AEC_TYPE_AECDbAreaGroup:
      AEC_DISPATCH (AECDbAreaGroup);
      break;
    case DWG_AEC_TYPE_AECDbAreaGroupDef:
      AEC_DISPATCH (AECDbAreaGroupDef);
      break;
    case DWG_AEC_TYPE_AECDbAreaGroupStyle:
      AEC_DISPATCH (AECDbAreaGroupStyle);
      break;
    case DWG_AEC_TYPE_AECDbAreaModifier:
      AEC_DISPATCH (AECDbAreaModifier);
      break;
    case DWG_AEC_TYPE_AECDbAreaProposalNames:
      AEC_DISPATCH (AECDbAreaProposalNames);
      break;
    case DWG_AEC_TYPE_AECDbAreaStyle:
      AEC_DISPATCH (AECDbAreaStyle);
      break;
    case DWG_AEC_TYPE_AECDbBdgElevLine:
      AEC_DISPATCH (AECDbBdgElevLine);
      break;
    case DWG_AEC_TYPE_AECDbBdgSection:
      AEC_DISPATCH (AECDbBdgSection);
      break;
    case DWG_AEC_TYPE_AECDbBdgSectionLine:
      AEC_DISPATCH (AECDbBdgSectionLine);
      break;
    case DWG_AEC_TYPE_AECDbBlockRef:
      AEC_DISPATCH (AECDbBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbBlockRefPath:
      AEC_DISPATCH (AECDbBlockRefPath);
      break;
    case DWG_AEC_TYPE_AECDbBlockRefPathDictRec:
      AEC_DISPATCH (AECDbBlockRefPathDictRec);
      break;
    case DWG_AEC_TYPE_AECDbCamera:
      AEC_DISPATCH (AECDbCamera);
      break;
    case DWG_AEC_TYPE_AECDbCeilingGrid:
      AEC_DISPATCH (AECDbCeilingGrid);
      break;
    case DWG_AEC_TYPE_AECDbCellLayoutTool:
      AEC_DISPATCH (AECDbCellLayoutTool);
      break;
    case DWG_AEC_TYPE_AECDbClassificationDef:
      AEC_DISPATCH (AECDbClassificationDef);
      break;
    case DWG_AEC_TYPE_AECDbClassificationSystemDef:
      AEC_DISPATCH (AECDbClassificationSystemDef);
      break;
    case DWG_AEC_TYPE_AECDbCleanupGroupDef:
      AEC_DISPATCH (AECDbCleanupGroupDef);
      break;
    case DWG_AEC_TYPE_AECDbClipVol:
      AEC_DISPATCH (AECDbClipVol);
      break;
    case DWG_AEC_TYPE_AECDbClipVolRes:
      AEC_DISPATCH (AECDbClipVolRes);
      break;
    case DWG_AEC_TYPE_AECDbColumnGrid:
      AEC_DISPATCH (AECDbColumnGrid);
      break;
    case DWG_AEC_TYPE_AECDbContour:
      AEC_DISPATCH (AECDbContour);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallLayout:
      AEC_DISPATCH (AECDbCurtainWallLayout);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallLayoutStyle:
      AEC_DISPATCH (AECDbCurtainWallLayoutStyle);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallUnit:
      AEC_DISPATCH (AECDbCurtainWallUnit);
      break;
    case DWG_AEC_TYPE_AECDbCurtainWallUnitStyle:
      AEC_DISPATCH (AECDbCurtainWallUnitStyle);
      break;
    case DWG_AEC_TYPE_AECDbDcContent:
      AEC_DISPATCH (AECDbDcContent);
      break;
    case DWG_AEC_TYPE_AECDbDictRecord:
      AEC_DISPATCH (AECDbDictRecord);
      break;
    case DWG_AEC_TYPE_AECDbDimensionGroup:
      AEC_DISPATCH (AECDbDimensionGroup);
      break;
    case DWG_AEC_TYPE_AECDbDimensionGroupOverride:
      AEC_DISPATCH (AECDbDimensionGroupOverride);
      break;
    case DWG_AEC_TYPE_AECDbDimensionStyle:
      AEC_DISPATCH (AECDbDimensionStyle);
      break;
    case DWG_AEC_TYPE_AECDbDispProps:
      AEC_DISPATCH (AECDbDispProps);
      break;
    case DWG_AEC_TYPE_AECDbDispProps2dSection:
      AEC_DISPATCH (AECDbDispProps2dSection);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsArea:
      AEC_DISPATCH (AECDbDispPropsArea);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsAreaDecomposed:
      AEC_DISPATCH (AECDbDispPropsAreaDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsAreaGroup:
      AEC_DISPATCH (AECDbDispPropsAreaGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsCamera:
      AEC_DISPATCH (AECDbDispPropsCamera);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsClipVol:
      AEC_DISPATCH (AECDbDispPropsClipVol);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsClipVolResSubDiv:
      AEC_DISPATCH (AECDbDispPropsClipVolResSubDiv);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDimGroup:
      AEC_DISPATCH (AECDbDispPropsDimGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDisplayTheme:
      AEC_DISPATCH (AECDbDispPropsDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoor:
      AEC_DISPATCH (AECDbDispPropsDoor);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorNominal:
      AEC_DISPATCH (AECDbDispPropsDoorNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan100:
      AEC_DISPATCH (AECDbDispPropsDoorPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlan50:
      AEC_DISPATCH (AECDbDispPropsDoorPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorPlanGer:
      AEC_DISPATCH (AECDbDispPropsDoorPlanGer);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdPlan:
      AEC_DISPATCH (AECDbDispPropsDoorThresholdPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsDoorThresholdSymbolPlan:
      AEC_DISPATCH (AECDbDispPropsDoorThresholdSymbolPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsEditInPlaceProfile:
      AEC_DISPATCH (AECDbDispPropsEditInPlaceProfile);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsEnt:
      AEC_DISPATCH (AECDbDispPropsEnt);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsEntRef:
      AEC_DISPATCH (AECDbDispPropsEntRef);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyModel:
      AEC_DISPATCH (AECDbDispPropsGridAssemblyModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsGridAssemblyPlan:
      AEC_DISPATCH (AECDbDispPropsGridAssemblyPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsLayoutCurve:
      AEC_DISPATCH (AECDbDispPropsLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid2d:
      AEC_DISPATCH (AECDbDispPropsLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsLayoutGrid3d:
      AEC_DISPATCH (AECDbDispPropsLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMaskBlock:
      AEC_DISPATCH (AECDbDispPropsMaskBlock);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassElem:
      AEC_DISPATCH (AECDbDispPropsMassElem);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassElemPlanCommon:
      AEC_DISPATCH (AECDbDispPropsMassElemPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassGroup:
      AEC_DISPATCH (AECDbDispPropsMassGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMassGroupPlanCommon:
      AEC_DISPATCH (AECDbDispPropsMassGroupPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsMaterial:
      AEC_DISPATCH (AECDbDispPropsMaterial);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpening:
      AEC_DISPATCH (AECDbDispPropsOpening);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningBase:
      AEC_DISPATCH (AECDbDispPropsOpeningBase);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommon:
      AEC_DISPATCH (AECDbDispPropsOpeningPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommonHatched:
      AEC_DISPATCH (AECDbDispPropsOpeningPlanCommonHatched);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsOpeningSillPlan:
      AEC_DISPATCH (AECDbDispPropsOpeningSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsPolygonModel:
      AEC_DISPATCH (AECDbDispPropsPolygonModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsPolygonTrueColour:
      AEC_DISPATCH (AECDbDispPropsPolygonTrueColour);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsProfileBased:
      AEC_DISPATCH (AECDbDispPropsProfileBased);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingModel:
      AEC_DISPATCH (AECDbDispPropsRailingModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan:
      AEC_DISPATCH (AECDbDispPropsRailingPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan100:
      AEC_DISPATCH (AECDbDispPropsRailingPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlan50:
      AEC_DISPATCH (AECDbDispPropsRailingPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRailingPlanCommon:
      AEC_DISPATCH (AECDbDispPropsRailingPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRoof:
      AEC_DISPATCH (AECDbDispPropsRoof);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlab:
      AEC_DISPATCH (AECDbDispPropsRoofSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsRoofSlabPlan:
      AEC_DISPATCH (AECDbDispPropsRoofSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsScheduleTable:
      AEC_DISPATCH (AECDbDispPropsScheduleTable);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSlab:
      AEC_DISPATCH (AECDbDispPropsSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSlabPlan:
      AEC_DISPATCH (AECDbDispPropsSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSlice:
      AEC_DISPATCH (AECDbDispPropsSlice);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpaceBoundary:
      AEC_DISPATCH (AECDbDispPropsSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpaceDecomposed:
      AEC_DISPATCH (AECDbDispPropsSpaceDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpaceModel:
      AEC_DISPATCH (AECDbDispPropsSpaceModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsSpacePlan:
      AEC_DISPATCH (AECDbDispPropsSpacePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairModel:
      AEC_DISPATCH (AECDbDispPropsStairModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan:
      AEC_DISPATCH (AECDbDispPropsStairPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan100:
      AEC_DISPATCH (AECDbDispPropsStairPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlan50:
      AEC_DISPATCH (AECDbDispPropsStairPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanCommon:
      AEC_DISPATCH (AECDbDispPropsStairPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsStairPlanOverlapping:
      AEC_DISPATCH (AECDbDispPropsStairPlanOverlapping);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWall:
      AEC_DISPATCH (AECDbDispPropsWall);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallGraph:
      AEC_DISPATCH (AECDbDispPropsWallGraph);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallModel:
      AEC_DISPATCH (AECDbDispPropsWallModel);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallPlan:
      AEC_DISPATCH (AECDbDispPropsWallPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallSchem:
      AEC_DISPATCH (AECDbDispPropsWallSchem);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWallXSection:
      AEC_DISPATCH (AECDbDispPropsWallXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindow:
      AEC_DISPATCH (AECDbDispPropsWindow);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowAssemblySillPlan:
      AEC_DISPATCH (AECDbDispPropsWindowAssemblySillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowNominal:
      AEC_DISPATCH (AECDbDispPropsWindowNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan100:
      AEC_DISPATCH (AECDbDispPropsWindowPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowPlan50:
      AEC_DISPATCH (AECDbDispPropsWindowPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsWindowSillPlan:
      AEC_DISPATCH (AECDbDispPropsWindowSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsXSectionCmn:
      AEC_DISPATCH (AECDbDispPropsXSectionCmn);
      break;
    case DWG_AEC_TYPE_AECDbDispPropsZone:
      AEC_DISPATCH (AECDbDispPropsZone);
      break;
    case DWG_AEC_TYPE_AECDbDispRep:
      AEC_DISPATCH (AECDbDispRep);
      break;
    case DWG_AEC_TYPE_AECDbDispRep2dSection:
      AEC_DISPATCH (AECDbDispRep2dSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchor:
      AEC_DISPATCH (AECDbDispRepAnchor);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGrid:
      AEC_DISPATCH (AECDbDispRepAnchorBubToGrid);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridMdl:
      AEC_DISPATCH (AECDbDispRepAnchorBubToGridMdl);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridRcp:
      AEC_DISPATCH (AECDbDispRepAnchorBubToGridRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorEntToNode:
      AEC_DISPATCH (AECDbDispRepAnchorEntToNode);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorExtendedTagToEnt:
      AEC_DISPATCH (AECDbDispRepAnchorExtendedTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAnchorTagToEnt:
      AEC_DISPATCH (AECDbDispRepAnchorTagToEnt);
      break;
    case DWG_AEC_TYPE_AECDbDispRepArea:
      AEC_DISPATCH (AECDbDispRepArea);
      break;
    case DWG_AEC_TYPE_AECDbDispRepArea100:
      AEC_DISPATCH (AECDbDispRepArea100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepArea50:
      AEC_DISPATCH (AECDbDispRepArea50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaDecomposed:
      AEC_DISPATCH (AECDbDispRepAreaDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup:
      AEC_DISPATCH (AECDbDispRepAreaGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup100:
      AEC_DISPATCH (AECDbDispRepAreaGroup100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepAreaGroup50:
      AEC_DISPATCH (AECDbDispRepAreaGroup50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineModel:
      AEC_DISPATCH (AECDbDispRepBdgElevLineModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan:
      AEC_DISPATCH (AECDbDispRepBdgElevLinePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan100:
      AEC_DISPATCH (AECDbDispRepBdgElevLinePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan50:
      AEC_DISPATCH (AECDbDispRepBdgElevLinePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgElevLineRcp:
      AEC_DISPATCH (AECDbDispRepBdgElevLineRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineModel:
      AEC_DISPATCH (AECDbDispRepBdgSectionLineModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan:
      AEC_DISPATCH (AECDbDispRepBdgSectionLinePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan100:
      AEC_DISPATCH (AECDbDispRepBdgSectionLinePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan50:
      AEC_DISPATCH (AECDbDispRepBdgSectionLinePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionLineRcp:
      AEC_DISPATCH (AECDbDispRepBdgSectionLineRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionModel:
      AEC_DISPATCH (AECDbDispRepBdgSectionModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepBdgSectionSubDiv:
      AEC_DISPATCH (AECDbDispRepBdgSectionSubDiv);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCamera:
      AEC_DISPATCH (AECDbDispRepCamera);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGrid:
      AEC_DISPATCH (AECDbDispRepCeilingGrid);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridModel:
      AEC_DISPATCH (AECDbDispRepCeilingGridModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan100:
      AEC_DISPATCH (AECDbDispRepCeilingGridPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan50:
      AEC_DISPATCH (AECDbDispRepCeilingGridPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCeilingGridRcp:
      AEC_DISPATCH (AECDbDispRepCeilingGridRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVol:
      AEC_DISPATCH (AECDbDispRepClipVol);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolModel:
      AEC_DISPATCH (AECDbDispRepClipVolModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolPlan:
      AEC_DISPATCH (AECDbDispRepClipVolPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolResSubDiv:
      AEC_DISPATCH (AECDbDispRepClipVolResSubDiv);
      break;
    case DWG_AEC_TYPE_AECDbDispRepClipVolResult:
      AEC_DISPATCH (AECDbDispRepClipVolResult);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGrid:
      AEC_DISPATCH (AECDbDispRepColumnGrid);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridModel:
      AEC_DISPATCH (AECDbDispRepColumnGridModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan100:
      AEC_DISPATCH (AECDbDispRepColumnGridPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridPlan50:
      AEC_DISPATCH (AECDbDispRepColumnGridPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepColumnGridRcp:
      AEC_DISPATCH (AECDbDispRepColumnGridRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepConfig:
      AEC_DISPATCH (AECDbDispRepConfig);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayout:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayout);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutModel:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan100:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan50:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutXSection:
      AEC_DISPATCH (AECDbDispRepCurtainWallLayoutXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnit:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnit);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitModel:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan100:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan50:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitXSection:
      AEC_DISPATCH (AECDbDispRepCurtainWallUnitXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroup:
      AEC_DISPATCH (AECDbDispRepDimGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan:
      AEC_DISPATCH (AECDbDispRepDimGroupPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan100:
      AEC_DISPATCH (AECDbDispRepDimGroupPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDimGroupPlan50:
      AEC_DISPATCH (AECDbDispRepDimGroupPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDisplayTheme:
      AEC_DISPATCH (AECDbDispRepDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoor:
      AEC_DISPATCH (AECDbDispRepDoor);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorElev:
      AEC_DISPATCH (AECDbDispRepDoorElev);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorModel:
      AEC_DISPATCH (AECDbDispRepDoorModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorNominal:
      AEC_DISPATCH (AECDbDispRepDoorNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan:
      AEC_DISPATCH (AECDbDispRepDoorPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorPlan50:
      AEC_DISPATCH (AECDbDispRepDoorPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorPlanHekto:
      AEC_DISPATCH (AECDbDispRepDoorPlanHekto);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorRcp:
      AEC_DISPATCH (AECDbDispRepDoorRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdPlan:
      AEC_DISPATCH (AECDbDispRepDoorThresholdPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorThresholdSymbolPlan:
      AEC_DISPATCH (AECDbDispRepDoorThresholdSymbolPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepDoorXSection:
      AEC_DISPATCH (AECDbDispRepDoorXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepEditInPlaceProfile:
      AEC_DISPATCH (AECDbDispRepEditInPlaceProfile);
      break;
    case DWG_AEC_TYPE_AECDbDispRepEntRef:
      AEC_DISPATCH (AECDbDispRepEntRef);
      break;
    case DWG_AEC_TYPE_AECDbDispRepGridAssembly:
      AEC_DISPATCH (AECDbDispRepGridAssembly);
      break;
    case DWG_AEC_TYPE_AECDbDispRepLayoutCurve:
      AEC_DISPATCH (AECDbDispRepLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid2d:
      AEC_DISPATCH (AECDbDispRepLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECDbDispRepLayoutGrid3d:
      AEC_DISPATCH (AECDbDispRepLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRef:
      AEC_DISPATCH (AECDbDispRepMaskBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMaskBlockRefRcp:
      AEC_DISPATCH (AECDbDispRepMaskBlockRefRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElem:
      AEC_DISPATCH (AECDbDispRepMassElem);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemModel:
      AEC_DISPATCH (AECDbDispRepMassElemModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan100:
      AEC_DISPATCH (AECDbDispRepMassElemPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlan50:
      AEC_DISPATCH (AECDbDispRepMassElemPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemPlanCommon:
      AEC_DISPATCH (AECDbDispRepMassElemPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemRcp:
      AEC_DISPATCH (AECDbDispRepMassElemRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemSchem:
      AEC_DISPATCH (AECDbDispRepMassElemSchem);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassElemXSection:
      AEC_DISPATCH (AECDbDispRepMassElemXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroup:
      AEC_DISPATCH (AECDbDispRepMassGroup);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupModel:
      AEC_DISPATCH (AECDbDispRepMassGroupModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan:
      AEC_DISPATCH (AECDbDispRepMassGroupPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan100:
      AEC_DISPATCH (AECDbDispRepMassGroupPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlan50:
      AEC_DISPATCH (AECDbDispRepMassGroupPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupPlanRcp:
      AEC_DISPATCH (AECDbDispRepMassGroupPlanRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupRcp:
      AEC_DISPATCH (AECDbDispRepMassGroupRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMassGroupXSection:
      AEC_DISPATCH (AECDbDispRepMassGroupXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMaterial:
      AEC_DISPATCH (AECDbDispRepMaterial);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMemberXSection:
      AEC_DISPATCH (AECDbDispRepMemberXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRef:
      AEC_DISPATCH (AECDbDispRepMvBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefModel:
      AEC_DISPATCH (AECDbDispRepMvBlockRefModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan100:
      AEC_DISPATCH (AECDbDispRepMvBlockRefPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan50:
      AEC_DISPATCH (AECDbDispRepMvBlockRefPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepMvBlockRefRcp:
      AEC_DISPATCH (AECDbDispRepMvBlockRefRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpening:
      AEC_DISPATCH (AECDbDispRepOpening);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningBase:
      AEC_DISPATCH (AECDbDispRepOpeningBase);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningModel:
      AEC_DISPATCH (AECDbDispRepOpeningModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan100:
      AEC_DISPATCH (AECDbDispRepOpeningPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlan50:
      AEC_DISPATCH (AECDbDispRepOpeningPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommon:
      AEC_DISPATCH (AECDbDispRepOpeningPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommonHatched:
      AEC_DISPATCH (AECDbDispRepOpeningPlanCommonHatched);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningPlanReflected:
      AEC_DISPATCH (AECDbDispRepOpeningPlanReflected);
      break;
    case DWG_AEC_TYPE_AECDbDispRepOpeningSillPlan:
      AEC_DISPATCH (AECDbDispRepOpeningSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepPolygon:
      AEC_DISPATCH (AECDbDispRepPolygon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepPolygonModel:
      AEC_DISPATCH (AECDbDispRepPolygonModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepPolygonTrueColour:
      AEC_DISPATCH (AECDbDispRepPolygonTrueColour);
      break;
    case DWG_AEC_TYPE_AECDbDispRepProfileBased:
      AEC_DISPATCH (AECDbDispRepProfileBased);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailing:
      AEC_DISPATCH (AECDbDispRepRailing);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingModel:
      AEC_DISPATCH (AECDbDispRepRailingModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan:
      AEC_DISPATCH (AECDbDispRepRailingPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan100:
      AEC_DISPATCH (AECDbDispRepRailingPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlan50:
      AEC_DISPATCH (AECDbDispRepRailingPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingPlanCommon:
      AEC_DISPATCH (AECDbDispRepRailingPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRailingXSection:
      AEC_DISPATCH (AECDbDispRepRailingXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoof:
      AEC_DISPATCH (AECDbDispRepRoof);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofModel:
      AEC_DISPATCH (AECDbDispRepRoofModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan:
      AEC_DISPATCH (AECDbDispRepRoofPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan100:
      AEC_DISPATCH (AECDbDispRepRoofPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlan50:
      AEC_DISPATCH (AECDbDispRepRoofPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofPlanRcp:
      AEC_DISPATCH (AECDbDispRepRoofPlanRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofRcp:
      AEC_DISPATCH (AECDbDispRepRoofRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlab:
      AEC_DISPATCH (AECDbDispRepRoofSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabModel:
      AEC_DISPATCH (AECDbDispRepRoofSlabModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan:
      AEC_DISPATCH (AECDbDispRepRoofSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan100:
      AEC_DISPATCH (AECDbDispRepRoofSlabPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan50:
      AEC_DISPATCH (AECDbDispRepRoofSlabPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofSlabXSection:
      AEC_DISPATCH (AECDbDispRepRoofSlabXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepRoofXSection:
      AEC_DISPATCH (AECDbDispRepRoofXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepScheduleTable:
      AEC_DISPATCH (AECDbDispRepScheduleTable);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSet:
      AEC_DISPATCH (AECDbDispRepSet);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlab:
      AEC_DISPATCH (AECDbDispRepSlab);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabModel:
      AEC_DISPATCH (AECDbDispRepSlabModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan:
      AEC_DISPATCH (AECDbDispRepSlabPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan100:
      AEC_DISPATCH (AECDbDispRepSlabPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabPlan50:
      AEC_DISPATCH (AECDbDispRepSlabPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlabXSection:
      AEC_DISPATCH (AECDbDispRepSlabXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSlice:
      AEC_DISPATCH (AECDbDispRepSlice);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpace:
      AEC_DISPATCH (AECDbDispRepSpace);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundary:
      AEC_DISPATCH (AECDbDispRepSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryDgrm:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryDgrm);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryModel:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan100:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan50:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundarySketch:
      AEC_DISPATCH (AECDbDispRepSpaceBoundarySketch);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryXSection:
      AEC_DISPATCH (AECDbDispRepSpaceBoundaryXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceDecomposed:
      AEC_DISPATCH (AECDbDispRepSpaceDecomposed);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceModel:
      AEC_DISPATCH (AECDbDispRepSpaceModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan:
      AEC_DISPATCH (AECDbDispRepSpacePlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan100:
      AEC_DISPATCH (AECDbDispRepSpacePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpacePlan50:
      AEC_DISPATCH (AECDbDispRepSpacePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceRcp:
      AEC_DISPATCH (AECDbDispRepSpaceRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceVolume:
      AEC_DISPATCH (AECDbDispRepSpaceVolume);
      break;
    case DWG_AEC_TYPE_AECDbDispRepSpaceXSection:
      AEC_DISPATCH (AECDbDispRepSpaceXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStair:
      AEC_DISPATCH (AECDbDispRepStair);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairModel:
      AEC_DISPATCH (AECDbDispRepStairModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlan:
      AEC_DISPATCH (AECDbDispRepStairPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlan100:
      AEC_DISPATCH (AECDbDispRepStairPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlan50:
      AEC_DISPATCH (AECDbDispRepStairPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlanCommon:
      AEC_DISPATCH (AECDbDispRepStairPlanCommon);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairPlanOverlapping:
      AEC_DISPATCH (AECDbDispRepStairPlanOverlapping);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairRcp:
      AEC_DISPATCH (AECDbDispRepStairRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepStairXSection:
      AEC_DISPATCH (AECDbDispRepStairXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWall:
      AEC_DISPATCH (AECDbDispRepWall);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallGraph:
      AEC_DISPATCH (AECDbDispRepWallGraph);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallModel:
      AEC_DISPATCH (AECDbDispRepWallModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallPlan:
      AEC_DISPATCH (AECDbDispRepWallPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallPlan100:
      AEC_DISPATCH (AECDbDispRepWallPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallPlan50:
      AEC_DISPATCH (AECDbDispRepWallPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallRcp:
      AEC_DISPATCH (AECDbDispRepWallRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallSchem:
      AEC_DISPATCH (AECDbDispRepWallSchem);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWallXSection:
      AEC_DISPATCH (AECDbDispRepWallXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindow:
      AEC_DISPATCH (AECDbDispRepWindow);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssembly:
      AEC_DISPATCH (AECDbDispRepWindowAssembly);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyModel:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan100:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan50:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblySillPlan:
      AEC_DISPATCH (AECDbDispRepWindowAssemblySillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowAssemblyXSection:
      AEC_DISPATCH (AECDbDispRepWindowAssemblyXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowElev:
      AEC_DISPATCH (AECDbDispRepWindowElev);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowModel:
      AEC_DISPATCH (AECDbDispRepWindowModel);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowNominal:
      AEC_DISPATCH (AECDbDispRepWindowNominal);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan:
      AEC_DISPATCH (AECDbDispRepWindowPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan100:
      AEC_DISPATCH (AECDbDispRepWindowPlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowPlan50:
      AEC_DISPATCH (AECDbDispRepWindowPlan50);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowRcp:
      AEC_DISPATCH (AECDbDispRepWindowRcp);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowSillPlan:
      AEC_DISPATCH (AECDbDispRepWindowSillPlan);
      break;
    case DWG_AEC_TYPE_AECDbDispRepWindowXSection:
      AEC_DISPATCH (AECDbDispRepWindowXSection);
      break;
    case DWG_AEC_TYPE_AECDbDispRepZone:
      AEC_DISPATCH (AECDbDispRepZone);
      break;
    case DWG_AEC_TYPE_AECDbDispRepZonePlan100:
      AEC_DISPATCH (AECDbDispRepZonePlan100);
      break;
    case DWG_AEC_TYPE_AECDbDispRepZonePlan50:
      AEC_DISPATCH (AECDbDispRepZonePlan50);
      break;
    case DWG_AEC_TYPE_AECDbDisplayTheme:
      AEC_DISPATCH (AECDbDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECDbDisplayThemeStyle:
      AEC_DISPATCH (AECDbDisplayThemeStyle);
      break;
    case DWG_AEC_TYPE_AECDbDoor:
      AEC_DISPATCH (AECDbDoor);
      break;
    case DWG_AEC_TYPE_AECDbDoorStyle:
      AEC_DISPATCH (AECDbDoorStyle);
      break;
    case DWG_AEC_TYPE_AECDbEndcapStyle:
      AEC_DISPATCH (AECDbEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECDbEntRef:
      AEC_DISPATCH (AECDbEntRef);
      break;
    case DWG_AEC_TYPE_AECDbEntity:
      AEC_DISPATCH (AECDbEntity);
      break;
    case DWG_AEC_TYPE_AECDbGeo:
      AEC_DISPATCH (AECDbGeo);
      break;
    case DWG_AEC_TYPE_AECDbGridAssembly:
      AEC_DISPATCH (AECDbGridAssembly);
      break;
    case DWG_AEC_TYPE_AECDbGridAssemblyStyle:
      AEC_DISPATCH (AECDbGridAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECDbLayerKeyStyle:
      AEC_DISPATCH (AECDbLayerKeyStyle);
      break;
    case DWG_AEC_TYPE_AECDbLayoutCurve:
      AEC_DISPATCH (AECDbLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECDbLayoutGrid2d:
      AEC_DISPATCH (AECDbLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECDbLayoutGrid3d:
      AEC_DISPATCH (AECDbLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECDbLayoutTool:
      AEC_DISPATCH (AECDbLayoutTool);
      break;
    case DWG_AEC_TYPE_AECDbListDefinition:
      AEC_DISPATCH (AECDbListDefinition);
      break;
    case DWG_AEC_TYPE_AECDbListItem:
      AEC_DISPATCH (AECDbListItem);
      break;
    case DWG_AEC_TYPE_AECDbMaskBlockDef:
      AEC_DISPATCH (AECDbMaskBlockDef);
      break;
    case DWG_AEC_TYPE_AECDbMaskBlockRef:
      AEC_DISPATCH (AECDbMaskBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbMassElem:
      AEC_DISPATCH (AECDbMassElem);
      break;
    case DWG_AEC_TYPE_AECDbMassElemStyle:
      AEC_DISPATCH (AECDbMassElemStyle);
      break;
    case DWG_AEC_TYPE_AECDbMassGroup:
      AEC_DISPATCH (AECDbMassGroup);
      break;
    case DWG_AEC_TYPE_AECDbMaterialDef:
      AEC_DISPATCH (AECDbMaterialDef);
      break;
    case DWG_AEC_TYPE_AECDbMvBlockDef:
      AEC_DISPATCH (AECDbMvBlockDef);
      break;
    case DWG_AEC_TYPE_AECDbMvBlockRef:
      AEC_DISPATCH (AECDbMvBlockRef);
      break;
    case DWG_AEC_TYPE_AECDbMvBlockRefAnnoScaleContextData:
      AEC_DISPATCH (AECDbMvBlockRefAnnoScaleContextData);
      break;
    case DWG_AEC_TYPE_AECDbObject:
      AEC_DISPATCH (AECDbObject);
      break;
    case DWG_AEC_TYPE_AECDbObjectGeometryVersionContainer:
      AEC_DISPATCH (AECDbObjectGeometryVersionContainer);
      break;
    case DWG_AEC_TYPE_AECDbObjectIdNotificationData:
      AEC_DISPATCH (AECDbObjectIdNotificationData);
      break;
    case DWG_AEC_TYPE_AECDbOpenFiller:
      AEC_DISPATCH (AECDbOpenFiller);
      break;
    case DWG_AEC_TYPE_AECDbOpening:
      AEC_DISPATCH (AECDbOpening);
      break;
    case DWG_AEC_TYPE_AECDbOpeningBase:
      AEC_DISPATCH (AECDbOpeningBase);
      break;
    case DWG_AEC_TYPE_AECDbOpeningEndcapStyle:
      AEC_DISPATCH (AECDbOpeningEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECDbPoint:
      AEC_DISPATCH (AECDbPoint);
      break;
    case DWG_AEC_TYPE_AECDbPolygon:
      AEC_DISPATCH (AECDbPolygon);
      break;
    case DWG_AEC_TYPE_AECDbPolygonStyle:
      AEC_DISPATCH (AECDbPolygonStyle);
      break;
    case DWG_AEC_TYPE_AECDbProfileDef:
      AEC_DISPATCH (AECDbProfileDef);
      break;
    case DWG_AEC_TYPE_AECDbPropSetOverrideContainer:
      AEC_DISPATCH (AECDbPropSetOverrideContainer);
      break;
    case DWG_AEC_TYPE_AECDbPropertySet:
      AEC_DISPATCH (AECDbPropertySet);
      break;
    case DWG_AEC_TYPE_AECDbPropertySetDef:
      AEC_DISPATCH (AECDbPropertySetDef);
      break;
    case DWG_AEC_TYPE_AECDbRailing:
      AEC_DISPATCH (AECDbRailing);
      break;
    case DWG_AEC_TYPE_AECDbRailingStyle:
      AEC_DISPATCH (AECDbRailingStyle);
      break;
    case DWG_AEC_TYPE_AECDbRefDoc:
      AEC_DISPATCH (AECDbRefDoc);
      break;
    case DWG_AEC_TYPE_AECDbRoof:
      AEC_DISPATCH (AECDbRoof);
      break;
    case DWG_AEC_TYPE_AECDbRoofSlab:
      AEC_DISPATCH (AECDbRoofSlab);
      break;
    case DWG_AEC_TYPE_AECDbRoofSlabEdgeStyle:
      AEC_DISPATCH (AECDbRoofSlabEdgeStyle);
      break;
    case DWG_AEC_TYPE_AECDbRoofSlabStyle:
      AEC_DISPATCH (AECDbRoofSlabStyle);
      break;
    case DWG_AEC_TYPE_AECDbScheduleDataFormat:
      AEC_DISPATCH (AECDbScheduleDataFormat);
      break;
    case DWG_AEC_TYPE_AECDbScheduleTable:
      AEC_DISPATCH (AECDbScheduleTable);
      break;
    case DWG_AEC_TYPE_AECDbScheduleTableStyle:
      AEC_DISPATCH (AECDbScheduleTableStyle);
      break;
    case DWG_AEC_TYPE_AECDbSlab:
      AEC_DISPATCH (AECDbSlab);
      break;
    case DWG_AEC_TYPE_AECDbSlabBase:
      AEC_DISPATCH (AECDbSlabBase);
      break;
    case DWG_AEC_TYPE_AECDbSlabEdgeStyle:
      AEC_DISPATCH (AECDbSlabEdgeStyle);
      break;
    case DWG_AEC_TYPE_AECDbSlabStyle:
      AEC_DISPATCH (AECDbSlabStyle);
      break;
    case DWG_AEC_TYPE_AECDbSlice:
      AEC_DISPATCH (AECDbSlice);
      break;
    case DWG_AEC_TYPE_AECDbSpace:
      AEC_DISPATCH (AECDbSpace);
      break;
    case DWG_AEC_TYPE_AECDbSpaceBoundary:
      AEC_DISPATCH (AECDbSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECDbSpaceModifier:
      AEC_DISPATCH (AECDbSpaceModifier);
      break;
    case DWG_AEC_TYPE_AECDbSpaceStyle:
      AEC_DISPATCH (AECDbSpaceStyle);
      break;
    case DWG_AEC_TYPE_AECDbStair:
      AEC_DISPATCH (AECDbStair);
      break;
    case DWG_AEC_TYPE_AECDbStairStyle:
      AEC_DISPATCH (AECDbStairStyle);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderStyle:
      AEC_DISPATCH (AECDbStairWinderStyle);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderType:
      AEC_DISPATCH (AECDbStairWinderType);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderTypeBalanced:
      AEC_DISPATCH (AECDbStairWinderTypeBalanced);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderTypeManual:
      AEC_DISPATCH (AECDbStairWinderTypeManual);
      break;
    case DWG_AEC_TYPE_AECDbStairWinderTypeSinglePoint:
      AEC_DISPATCH (AECDbStairWinderTypeSinglePoint);
      break;
    case DWG_AEC_TYPE_AECDbStdSizeOpeningList:
      AEC_DISPATCH (AECDbStdSizeOpeningList);
      break;
    case DWG_AEC_TYPE_AECDbTextNote:
      AEC_DISPATCH (AECDbTextNote);
      break;
    case DWG_AEC_TYPE_AECDbVars:
      AEC_DISPATCH (AECDbVars);
      break;
    case DWG_AEC_TYPE_AECDbVarsArchBase:
      AEC_DISPATCH (AECDbVarsArchBase);
      break;
    case DWG_AEC_TYPE_AECDbVarsDwgSetup:
      AEC_DISPATCH (AECDbVarsDwgSetup);
      break;
    case DWG_AEC_TYPE_AECDbVarsMunich:
      AEC_DISPATCH (AECDbVarsMunich);
      break;
    case DWG_AEC_TYPE_AECDbVolumeLayoutTool:
      AEC_DISPATCH (AECDbVolumeLayoutTool);
      break;
    case DWG_AEC_TYPE_AECDbWall:
      AEC_DISPATCH (AECDbWall);
      break;
    case DWG_AEC_TYPE_AECDbWallModStyle:
      AEC_DISPATCH (AECDbWallModStyle);
      break;
    case DWG_AEC_TYPE_AECDbWallStyle:
      AEC_DISPATCH (AECDbWallStyle);
      break;
    case DWG_AEC_TYPE_AECDbWindow:
      AEC_DISPATCH (AECDbWindow);
      break;
    case DWG_AEC_TYPE_AECDbWindowAssembly:
      AEC_DISPATCH (AECDbWindowAssembly);
      break;
    case DWG_AEC_TYPE_AECDbWindowAssemblyStyle:
      AEC_DISPATCH (AECDbWindowAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECDbWindowStyle:
      AEC_DISPATCH (AECDbWindowStyle);
      break;
    case DWG_AEC_TYPE_AECDbZone:
      AEC_DISPATCH (AECDbZone);
      break;
    case DWG_AEC_TYPE_AECDbZoneDef:
      AEC_DISPATCH (AECDbZoneDef);
      break;
    case DWG_AEC_TYPE_AECDbZoneStyle:
      AEC_DISPATCH (AECDbZoneStyle);
      break;
    case DWG_AEC_TYPE_AECDimensionOverride:
      AEC_DISPATCH (AECDimensionOverride);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideData:
      AEC_DISPATCH (AECDimensionOverrideData);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataOffset:
      AEC_DISPATCH (AECDimensionOverrideDataOffset);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions:
      AEC_DISPATCH (AECDimensionOverrideDataTargetExtLinePositions);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataText:
      AEC_DISPATCH (AECDimensionOverrideDataText);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDataVisibility:
      AEC_DISPATCH (AECDimensionOverrideDataVisibility);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideDimTarget:
      AEC_DISPATCH (AECDimensionOverrideDimTarget);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideExtLine:
      AEC_DISPATCH (AECDimensionOverrideExtLine);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget:
      AEC_DISPATCH (AECDimensionOverrideKeyDimTarget);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents:
      AEC_DISPATCH (AECDimensionOverrideKeyDimTargetComponents);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine:
      AEC_DISPATCH (AECDimensionOverrideKeyExtensionLine);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeyLogical:
      AEC_DISPATCH (AECDimensionOverrideKeyLogical);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegment:
      AEC_DISPATCH (AECDimensionOverrideKeySegment);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex:
      AEC_DISPATCH (AECDimensionOverrideKeySegmentAtIndex);
      break;
    case DWG_AEC_TYPE_AECDimensionOverrideSegment:
      AEC_DISPATCH (AECDimensionOverrideSegment);
      break;
    case DWG_AEC_TYPE_AECDispComp:
      AEC_DISPATCH (AECDispComp);
      break;
    case DWG_AEC_TYPE_AECDispComp2dSection:
      AEC_DISPATCH (AECDispComp2dSection);
      break;
    case DWG_AEC_TYPE_AECDispCompEnt:
      AEC_DISPATCH (AECDispCompEnt);
      break;
    case DWG_AEC_TYPE_AECDispCompGaCustom:
      AEC_DISPATCH (AECDispCompGaCustom);
      break;
    case DWG_AEC_TYPE_AECDispCompHatch:
      AEC_DISPATCH (AECDispCompHatch);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeCellFormat:
      AEC_DISPATCH (AECDisplayThemeCellFormat);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeComponentBase:
      AEC_DISPATCH (AECDisplayThemeComponentBase);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeRuleBase:
      AEC_DISPATCH (AECDisplayThemeRuleBase);
      break;
    case DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule:
      AEC_DISPATCH (AECDisplayThemeScheduleDataRule);
      break;
    case DWG_AEC_TYPE_AECDoorMuntinsBlock:
      AEC_DISPATCH (AECDoorMuntinsBlock);
      break;
    case DWG_AEC_TYPE_AECEdgeJointConnection:
      AEC_DISPATCH (AECEdgeJointConnection);
      break;
    case DWG_AEC_TYPE_AECFormulaData:
      AEC_DISPATCH (AECFormulaData);
      break;
    case DWG_AEC_TYPE_AECFormulaDataProp:
      AEC_DISPATCH (AECFormulaDataProp);
      break;
    case DWG_AEC_TYPE_AECFormulaDataQuantity:
      AEC_DISPATCH (AECFormulaDataQuantity);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurface:
      AEC_DISPATCH (AECFreeformSpaceSurface);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent:
      AEC_DISPATCH (AECFreeformSpaceSurfaceComponent);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved:
      AEC_DISPATCH (AECFreeformSpaceSurfaceCurved);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder:
      AEC_DISPATCH (AECFreeformSpaceSurfaceCylinder);
      break;
    case DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane:
      AEC_DISPATCH (AECFreeformSpaceSurfacePlane);
      break;
    case DWG_AEC_TYPE_AECGaCleanup:
      AEC_DISPATCH (AECGaCleanup);
      break;
    case DWG_AEC_TYPE_AECGaCleanupButt:
      AEC_DISPATCH (AECGaCleanupButt);
      break;
    case DWG_AEC_TYPE_AECGaCleanupMitreDouble:
      AEC_DISPATCH (AECGaCleanupMitreDouble);
      break;
    case DWG_AEC_TYPE_AECGaCleanupMitreSingle:
      AEC_DISPATCH (AECGaCleanupMitreSingle);
      break;
    case DWG_AEC_TYPE_AECGaComponentSet:
      AEC_DISPATCH (AECGaComponentSet);
      break;
    case DWG_AEC_TYPE_AECGaCustomBlock:
      AEC_DISPATCH (AECGaCustomBlock);
      break;
    case DWG_AEC_TYPE_AECGaInterference:
      AEC_DISPATCH (AECGaInterference);
      break;
    case DWG_AEC_TYPE_AECGeCompCurve2d:
      AEC_DISPATCH (AECGeCompCurve2d);
      break;
    case DWG_AEC_TYPE_AECGeCompSegment:
      AEC_DISPATCH (AECGeCompSegment);
      break;
    case DWG_AEC_TYPE_AECGeCustomAssemblyDef:
      AEC_DISPATCH (AECGeCustomAssemblyDef);
      break;
    case DWG_AEC_TYPE_AECGeCustomGrid:
      AEC_DISPATCH (AECGeCustomGrid);
      break;
    case DWG_AEC_TYPE_AECGeCustomGridSegment:
      AEC_DISPATCH (AECGeCustomGridSegment);
      break;
    case DWG_AEC_TYPE_AECGeGridAssemblyDef:
      AEC_DISPATCH (AECGeGridAssemblyDef);
      break;
    case DWG_AEC_TYPE_AECGeGridUV:
      AEC_DISPATCH (AECGeGridUV);
      break;
    case DWG_AEC_TYPE_AECGeGridUVRadial:
      AEC_DISPATCH (AECGeGridUVRadial);
      break;
    case DWG_AEC_TYPE_AECGeGridUVRect:
      AEC_DISPATCH (AECGeGridUVRect);
      break;
    case DWG_AEC_TYPE_AECGeGridUVW:
      AEC_DISPATCH (AECGeGridUVW);
      break;
    case DWG_AEC_TYPE_AECGeGridUVWRect:
      AEC_DISPATCH (AECGeGridUVWRect);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDef:
      AEC_DISPATCH (AECGeNestedGridDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivision:
      AEC_DISPATCH (AECGeNestedGridDivision);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights:
      AEC_DISPATCH (AECGeNestedGridDivisionByBaseHeights);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionByRise:
      AEC_DISPATCH (AECGeNestedGridDivisionByRise);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy:
      AEC_DISPATCH (AECGeNestedGridDivisionDivideBy);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManual:
      AEC_DISPATCH (AECGeNestedGridDivisionManual);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef:
      AEC_DISPATCH (AECGeNestedGridDivisionManualEdgeDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionPline:
      AEC_DISPATCH (AECGeNestedGridDivisionPline);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat:
      AEC_DISPATCH (AECGeNestedGridDivisionRepeat);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridEdgeDef:
      AEC_DISPATCH (AECGeNestedGridEdgeDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridInfillArch:
      AEC_DISPATCH (AECGeNestedGridInfillArch);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridInfillDef:
      AEC_DISPATCH (AECGeNestedGridInfillDef);
      break;
    case DWG_AEC_TYPE_AECGeNestedGridSegment:
      AEC_DISPATCH (AECGeNestedGridSegment);
      break;
    case DWG_AEC_TYPE_AECGeNgCellAssignment:
      AEC_DISPATCH (AECGeNgCellAssignment);
      break;
    case DWG_AEC_TYPE_AECGeNgCellMergeData:
      AEC_DISPATCH (AECGeNgCellMergeData);
      break;
    case DWG_AEC_TYPE_AECGeNgCellOverride:
      AEC_DISPATCH (AECGeNgCellOverride);
      break;
    case DWG_AEC_TYPE_AECGeNgDivisionOverride:
      AEC_DISPATCH (AECGeNgDivisionOverride);
      break;
    case DWG_AEC_TYPE_AECGeNgEdgeAssignment:
      AEC_DISPATCH (AECGeNgEdgeAssignment);
      break;
    case DWG_AEC_TYPE_AECGeNgEdgeOverride:
      AEC_DISPATCH (AECGeNgEdgeOverride);
      break;
    case DWG_AEC_TYPE_AECGeNgEdgeProfileOverride:
      AEC_DISPATCH (AECGeNgEdgeProfileOverride);
      break;
    case DWG_AEC_TYPE_AECGePolyline2d:
      AEC_DISPATCH (AECGePolyline2d);
      break;
    case DWG_AEC_TYPE_AECGeProfile:
      AEC_DISPATCH (AECGeProfile);
      break;
    case DWG_AEC_TYPE_AECGeRing:
      AEC_DISPATCH (AECGeRing);
      break;
    case DWG_AEC_TYPE_AECGeRoofBody:
      AEC_DISPATCH (AECGeRoofBody);
      break;
    case DWG_AEC_TYPE_AECGeRoofFace:
      AEC_DISPATCH (AECGeRoofFace);
      break;
    case DWG_AEC_TYPE_AECGeRoofLine:
      AEC_DISPATCH (AECGeRoofLine);
      break;
    case DWG_AEC_TYPE_AECGeRoofProfile:
      AEC_DISPATCH (AECGeRoofProfile);
      break;
    case DWG_AEC_TYPE_AECGeRoofSegment:
      AEC_DISPATCH (AECGeRoofSegment);
      break;
    case DWG_AEC_TYPE_AECGeRoofSolution:
      AEC_DISPATCH (AECGeRoofSolution);
      break;
    case DWG_AEC_TYPE_AECGeSegment2d:
      AEC_DISPATCH (AECGeSegment2d);
      break;
    case DWG_AEC_TYPE_AECGeSlabEdge:
      AEC_DISPATCH (AECGeSlabEdge);
      break;
    case DWG_AEC_TYPE_AECGeSlabFace:
      AEC_DISPATCH (AECGeSlabFace);
      break;
    case DWG_AEC_TYPE_AECGeSlabLoop:
      AEC_DISPATCH (AECGeSlabLoop);
      break;
    case DWG_AEC_TYPE_AECGeometryVersionContainer:
      AEC_DISPATCH (AECGeometryVersionContainer);
      break;
    case DWG_AEC_TYPE_AECGraphicsStorage:
      AEC_DISPATCH (AECGraphicsStorage);
      break;
    case DWG_AEC_TYPE_AECGridAssemblyCell:
      AEC_DISPATCH (AECGridAssemblyCell);
      break;
    case DWG_AEC_TYPE_AECGridAssemblyEdge:
      AEC_DISPATCH (AECGridAssemblyEdge);
      break;
    case DWG_AEC_TYPE_AECImp2dSection:
      AEC_DISPATCH (AECImp2dSection);
      break;
    case DWG_AEC_TYPE_AECImp2dSectionStyle:
      AEC_DISPATCH (AECImp2dSectionStyle);
      break;
    case DWG_AEC_TYPE_AECImp2dSectionUnkSubObj:
      AEC_DISPATCH (AECImp2dSectionUnkSubObj);
      break;
    case DWG_AEC_TYPE_AECImpAnchor:
      AEC_DISPATCH (AECImpAnchor);
      break;
    case DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid:
      AEC_DISPATCH (AECImpAnchorBubToColumnGrid);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToCurve:
      AEC_DISPATCH (AECImpAnchorEntToCurve);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToEnt:
      AEC_DISPATCH (AECImpAnchorEntToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly:
      AEC_DISPATCH (AECImpAnchorEntToGridAssembly);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell:
      AEC_DISPATCH (AECImpAnchorEntToLayoutCell);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode:
      AEC_DISPATCH (AECImpAnchorEntToLayoutNode);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume:
      AEC_DISPATCH (AECImpAnchorEntToLayoutVolume);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary:
      AEC_DISPATCH (AECImpAnchorEntToSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToStairLanding:
      AEC_DISPATCH (AECImpAnchorEntToStairLanding);
      break;
    case DWG_AEC_TYPE_AECImpAnchorEntToWall:
      AEC_DISPATCH (AECImpAnchorEntToWall);
      break;
    case DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt:
      AEC_DISPATCH (AECImpAnchorExtendedTagToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair:
      AEC_DISPATCH (AECImpAnchorFreeRailingToStair);
      break;
    case DWG_AEC_TYPE_AECImpAnchorLeadEntToNode:
      AEC_DISPATCH (AECImpAnchorLeadEntToNode);
      break;
    case DWG_AEC_TYPE_AECImpAnchorMVBToUCS:
      AEC_DISPATCH (AECImpAnchorMVBToUCS);
      break;
    case DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall:
      AEC_DISPATCH (AECImpAnchorOpeningBaseToWall);
      break;
    case DWG_AEC_TYPE_AECImpAnchorPointToEnt:
      AEC_DISPATCH (AECImpAnchorPointToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorRailing:
      AEC_DISPATCH (AECImpAnchorRailing);
      break;
    case DWG_AEC_TYPE_AECImpAnchorRailingToObjects:
      AEC_DISPATCH (AECImpAnchorRailingToObjects);
      break;
    case DWG_AEC_TYPE_AECImpAnchorRailingToStair:
      AEC_DISPATCH (AECImpAnchorRailingToStair);
      break;
    case DWG_AEC_TYPE_AECImpAnchorTagToEnt:
      AEC_DISPATCH (AECImpAnchorTagToEnt);
      break;
    case DWG_AEC_TYPE_AECImpAnchorToNRef:
      AEC_DISPATCH (AECImpAnchorToNRef);
      break;
    case DWG_AEC_TYPE_AECImpAnchorToRef:
      AEC_DISPATCH (AECImpAnchorToRef);
      break;
    case DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall:
      AEC_DISPATCH (AECImpAnchorWinAssemblyToWall);
      break;
    case DWG_AEC_TYPE_AECImpArea:
      AEC_DISPATCH (AECImpArea);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroup:
      AEC_DISPATCH (AECImpAreaGroup);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroupDef:
      AEC_DISPATCH (AECImpAreaGroupDef);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroupDefNode:
      AEC_DISPATCH (AECImpAreaGroupDefNode);
      break;
    case DWG_AEC_TYPE_AECImpAreaGroupStyle:
      AEC_DISPATCH (AECImpAreaGroupStyle);
      break;
    case DWG_AEC_TYPE_AECImpAreaModifier:
      AEC_DISPATCH (AECImpAreaModifier);
      break;
    case DWG_AEC_TYPE_AECImpAreaProposalNames:
      AEC_DISPATCH (AECImpAreaProposalNames);
      break;
    case DWG_AEC_TYPE_AECImpAreaStyle:
      AEC_DISPATCH (AECImpAreaStyle);
      break;
    case DWG_AEC_TYPE_AECImpArray:
      AEC_DISPATCH (AECImpArray);
      break;
    case DWG_AEC_TYPE_AECImpAssociativeDimensionChain:
      AEC_DISPATCH (AECImpAssociativeDimensionChain);
      break;
    case DWG_AEC_TYPE_AECImpBlockRef:
      AEC_DISPATCH (AECImpBlockRef);
      break;
    case DWG_AEC_TYPE_AECImpBlockRefPathDictRec:
      AEC_DISPATCH (AECImpBlockRefPathDictRec);
      break;
    case DWG_AEC_TYPE_AECImpBody:
      AEC_DISPATCH (AECImpBody);
      break;
    case DWG_AEC_TYPE_AECImpCamera:
      AEC_DISPATCH (AECImpCamera);
      break;
    case DWG_AEC_TYPE_AECImpCellLayoutTool:
      AEC_DISPATCH (AECImpCellLayoutTool);
      break;
    case DWG_AEC_TYPE_AECImpClassificationDef:
      AEC_DISPATCH (AECImpClassificationDef);
      break;
    case DWG_AEC_TYPE_AECImpClassificationSystemDef:
      AEC_DISPATCH (AECImpClassificationSystemDef);
      break;
    case DWG_AEC_TYPE_AECImpCleanupGroupDef:
      AEC_DISPATCH (AECImpCleanupGroupDef);
      break;
    case DWG_AEC_TYPE_AECImpClipVol:
      AEC_DISPATCH (AECImpClipVol);
      break;
    case DWG_AEC_TYPE_AECImpClipVolRes:
      AEC_DISPATCH (AECImpClipVolRes);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallLayout:
      AEC_DISPATCH (AECImpCurtainWallLayout);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle:
      AEC_DISPATCH (AECImpCurtainWallLayoutStyle);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallUnit:
      AEC_DISPATCH (AECImpCurtainWallUnit);
      break;
    case DWG_AEC_TYPE_AECImpCurtainWallUnitStyle:
      AEC_DISPATCH (AECImpCurtainWallUnitStyle);
      break;
    case DWG_AEC_TYPE_AECImpDcContent:
      AEC_DISPATCH (AECImpDcContent);
      break;
    case DWG_AEC_TYPE_AECImpDictRecord:
      AEC_DISPATCH (AECImpDictRecord);
      break;
    case DWG_AEC_TYPE_AECImpDimensionChain:
      AEC_DISPATCH (AECImpDimensionChain);
      break;
    case DWG_AEC_TYPE_AECImpDimensionGroup:
      AEC_DISPATCH (AECImpDimensionGroup);
      break;
    case DWG_AEC_TYPE_AECImpDimensionStyle:
      AEC_DISPATCH (AECImpDimensionStyle);
      break;
    case DWG_AEC_TYPE_AECImpDispRepConfig:
      AEC_DISPATCH (AECImpDispRepConfig);
      break;
    case DWG_AEC_TYPE_AECImpDispRepSet:
      AEC_DISPATCH (AECImpDispRepSet);
      break;
    case DWG_AEC_TYPE_AECImpDisplayTheme:
      AEC_DISPATCH (AECImpDisplayTheme);
      break;
    case DWG_AEC_TYPE_AECImpDisplayThemeStyle:
      AEC_DISPATCH (AECImpDisplayThemeStyle);
      break;
    case DWG_AEC_TYPE_AECImpDoor:
      AEC_DISPATCH (AECImpDoor);
      break;
    case DWG_AEC_TYPE_AECImpDoorStyle:
      AEC_DISPATCH (AECImpDoorStyle);
      break;
    case DWG_AEC_TYPE_AECImpEndcapStyle:
      AEC_DISPATCH (AECImpEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECImpEnt:
      AEC_DISPATCH (AECImpEnt);
      break;
    case DWG_AEC_TYPE_AECImpEntRef:
      AEC_DISPATCH (AECImpEntRef);
      break;
    case DWG_AEC_TYPE_AECImpGeo:
      AEC_DISPATCH (AECImpGeo);
      break;
    case DWG_AEC_TYPE_AECImpGridAssembly:
      AEC_DISPATCH (AECImpGridAssembly);
      break;
    case DWG_AEC_TYPE_AECImpGridAssemblyStyle:
      AEC_DISPATCH (AECImpGridAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECImpLayerKeyStyle:
      AEC_DISPATCH (AECImpLayerKeyStyle);
      break;
    case DWG_AEC_TYPE_AECImpLayoutCurve:
      AEC_DISPATCH (AECImpLayoutCurve);
      break;
    case DWG_AEC_TYPE_AECImpLayoutGrid2d:
      AEC_DISPATCH (AECImpLayoutGrid2d);
      break;
    case DWG_AEC_TYPE_AECImpLayoutGrid3d:
      AEC_DISPATCH (AECImpLayoutGrid3d);
      break;
    case DWG_AEC_TYPE_AECImpLayoutTool:
      AEC_DISPATCH (AECImpLayoutTool);
      break;
    case DWG_AEC_TYPE_AECImpListDefinition:
      AEC_DISPATCH (AECImpListDefinition);
      break;
    case DWG_AEC_TYPE_AECImpMaskBlockDef:
      AEC_DISPATCH (AECImpMaskBlockDef);
      break;
    case DWG_AEC_TYPE_AECImpMaskBlockRef:
      AEC_DISPATCH (AECImpMaskBlockRef);
      break;
    case DWG_AEC_TYPE_AECImpMassElem:
      AEC_DISPATCH (AECImpMassElem);
      break;
    case DWG_AEC_TYPE_AECImpMassElemArch:
      AEC_DISPATCH (AECImpMassElemArch);
      break;
    case DWG_AEC_TYPE_AECImpMassElemBRep:
      AEC_DISPATCH (AECImpMassElemBRep);
      break;
    case DWG_AEC_TYPE_AECImpMassElemBarrelVault:
      AEC_DISPATCH (AECImpMassElemBarrelVault);
      break;
    case DWG_AEC_TYPE_AECImpMassElemBox:
      AEC_DISPATCH (AECImpMassElemBox);
      break;
    case DWG_AEC_TYPE_AECImpMassElemCone:
      AEC_DISPATCH (AECImpMassElemCone);
      break;
    case DWG_AEC_TYPE_AECImpMassElemCylinder:
      AEC_DISPATCH (AECImpMassElemCylinder);
      break;
    case DWG_AEC_TYPE_AECImpMassElemDome:
      AEC_DISPATCH (AECImpMassElemDome);
      break;
    case DWG_AEC_TYPE_AECImpMassElemDoric:
      AEC_DISPATCH (AECImpMassElemDoric);
      break;
    case DWG_AEC_TYPE_AECImpMassElemExtrusion:
      AEC_DISPATCH (AECImpMassElemExtrusion);
      break;
    case DWG_AEC_TYPE_AECImpMassElemGable:
      AEC_DISPATCH (AECImpMassElemGable);
      break;
    case DWG_AEC_TYPE_AECImpMassElemIsoc:
      AEC_DISPATCH (AECImpMassElemIsoc);
      break;
    case DWG_AEC_TYPE_AECImpMassElemPyramid:
      AEC_DISPATCH (AECImpMassElemPyramid);
      break;
    case DWG_AEC_TYPE_AECImpMassElemRevolution:
      AEC_DISPATCH (AECImpMassElemRevolution);
      break;
    case DWG_AEC_TYPE_AECImpMassElemRightTriangle:
      AEC_DISPATCH (AECImpMassElemRightTriangle);
      break;
    case DWG_AEC_TYPE_AECImpMassElemSphere:
      AEC_DISPATCH (AECImpMassElemSphere);
      break;
    case DWG_AEC_TYPE_AECImpMassElemStyle:
      AEC_DISPATCH (AECImpMassElemStyle);
      break;
    case DWG_AEC_TYPE_AECImpMassGroup:
      AEC_DISPATCH (AECImpMassGroup);
      break;
    case DWG_AEC_TYPE_AECImpMaterialDef:
      AEC_DISPATCH (AECImpMaterialDef);
      break;
    case DWG_AEC_TYPE_AECImpMvBlockDef:
      AEC_DISPATCH (AECImpMvBlockDef);
      break;
    case DWG_AEC_TYPE_AECImpMvBlockRef:
      AEC_DISPATCH (AECImpMvBlockRef);
      break;
    case DWG_AEC_TYPE_AECImpObj:
      AEC_DISPATCH (AECImpObj);
      break;
    case DWG_AEC_TYPE_AECImpOpenFiller:
      AEC_DISPATCH (AECImpOpenFiller);
      break;
    case DWG_AEC_TYPE_AECImpOpening:
      AEC_DISPATCH (AECImpOpening);
      break;
    case DWG_AEC_TYPE_AECImpOpeningBase:
      AEC_DISPATCH (AECImpOpeningBase);
      break;
    case DWG_AEC_TYPE_AECImpOpeningEndcapStyle:
      AEC_DISPATCH (AECImpOpeningEndcapStyle);
      break;
    case DWG_AEC_TYPE_AECImpPoint:
      AEC_DISPATCH (AECImpPoint);
      break;
    case DWG_AEC_TYPE_AECImpPolygon:
      AEC_DISPATCH (AECImpPolygon);
      break;
    case DWG_AEC_TYPE_AECImpPolygonStyle:
      AEC_DISPATCH (AECImpPolygonStyle);
      break;
    case DWG_AEC_TYPE_AECImpProfileDef:
      AEC_DISPATCH (AECImpProfileDef);
      break;
    case DWG_AEC_TYPE_AECImpPropSetOverrideContainer:
      AEC_DISPATCH (AECImpPropSetOverrideContainer);
      break;
    case DWG_AEC_TYPE_AECImpPropertySet:
      AEC_DISPATCH (AECImpPropertySet);
      break;
    case DWG_AEC_TYPE_AECImpPropertySetDef:
      AEC_DISPATCH (AECImpPropertySetDef);
      break;
    case DWG_AEC_TYPE_AECImpRail:
      AEC_DISPATCH (AECImpRail);
      break;
    case DWG_AEC_TYPE_AECImpRailing:
      AEC_DISPATCH (AECImpRailing);
      break;
    case DWG_AEC_TYPE_AECImpRailingPostDef:
      AEC_DISPATCH (AECImpRailingPostDef);
      break;
    case DWG_AEC_TYPE_AECImpRailingStyle:
      AEC_DISPATCH (AECImpRailingStyle);
      break;
    case DWG_AEC_TYPE_AECImpRailingVerticalCompMassing:
      AEC_DISPATCH (AECImpRailingVerticalCompMassing);
      break;
    case DWG_AEC_TYPE_AECImpRailingVerticalComponent:
      AEC_DISPATCH (AECImpRailingVerticalComponent);
      break;
    case DWG_AEC_TYPE_AECImpRoof:
      AEC_DISPATCH (AECImpRoof);
      break;
    case DWG_AEC_TYPE_AECImpScheduleDataFormat:
      AEC_DISPATCH (AECImpScheduleDataFormat);
      break;
    case DWG_AEC_TYPE_AECImpScheduleTable:
      AEC_DISPATCH (AECImpScheduleTable);
      break;
    case DWG_AEC_TYPE_AECImpScheduleTableStyle:
      AEC_DISPATCH (AECImpScheduleTableStyle);
      break;
    case DWG_AEC_TYPE_AECImpSlab:
      AEC_DISPATCH (AECImpSlab);
      break;
    case DWG_AEC_TYPE_AECImpSlabEdgeStyle:
      AEC_DISPATCH (AECImpSlabEdgeStyle);
      break;
    case DWG_AEC_TYPE_AECImpSlabStyle:
      AEC_DISPATCH (AECImpSlabStyle);
      break;
    case DWG_AEC_TYPE_AECImpSlice:
      AEC_DISPATCH (AECImpSlice);
      break;
    case DWG_AEC_TYPE_AECImpSpace:
      AEC_DISPATCH (AECImpSpace);
      break;
    case DWG_AEC_TYPE_AECImpSpace2d:
      AEC_DISPATCH (AECImpSpace2d);
      break;
    case DWG_AEC_TYPE_AECImpSpaceBoundary:
      AEC_DISPATCH (AECImpSpaceBoundary);
      break;
    case DWG_AEC_TYPE_AECImpSpaceExtrusion:
      AEC_DISPATCH (AECImpSpaceExtrusion);
      break;
    case DWG_AEC_TYPE_AECImpSpaceFreeform:
      AEC_DISPATCH (AECImpSpaceFreeform);
      break;
    case DWG_AEC_TYPE_AECImpSpaceModifier:
      AEC_DISPATCH (AECImpSpaceModifier);
      break;
    case DWG_AEC_TYPE_AECImpSpaceProfileBased:
      AEC_DISPATCH (AECImpSpaceProfileBased);
      break;
    case DWG_AEC_TYPE_AECImpSpaceStyle:
      AEC_DISPATCH (AECImpSpaceStyle);
      break;
    case DWG_AEC_TYPE_AECImpStair:
      AEC_DISPATCH (AECImpStair);
      break;
    case DWG_AEC_TYPE_AECImpStairCalculatorData:
      AEC_DISPATCH (AECImpStairCalculatorData);
      break;
    case DWG_AEC_TYPE_AECImpStairCalculatorLimits:
      AEC_DISPATCH (AECImpStairCalculatorLimits);
      break;
    case DWG_AEC_TYPE_AECImpStairComponent:
      AEC_DISPATCH (AECImpStairComponent);
      break;
    case DWG_AEC_TYPE_AECImpStairCustomComponent:
      AEC_DISPATCH (AECImpStairCustomComponent);
      break;
    case DWG_AEC_TYPE_AECImpStairFlight:
      AEC_DISPATCH (AECImpStairFlight);
      break;
    case DWG_AEC_TYPE_AECImpStairFlightArc:
      AEC_DISPATCH (AECImpStairFlightArc);
      break;
    case DWG_AEC_TYPE_AECImpStairFlightLinear:
      AEC_DISPATCH (AECImpStairFlightLinear);
      break;
    case DWG_AEC_TYPE_AECImpStairStyle:
      AEC_DISPATCH (AECImpStairStyle);
      break;
    case DWG_AEC_TYPE_AECImpStairTurn:
      AEC_DISPATCH (AECImpStairTurn);
      break;
    case DWG_AEC_TYPE_AECImpStdSizeOpeningList:
      AEC_DISPATCH (AECImpStdSizeOpeningList);
      break;
    case DWG_AEC_TYPE_AECImpTree:
      AEC_DISPATCH (AECImpTree);
      break;
    case DWG_AEC_TYPE_AECImpVolumeLayoutTool:
      AEC_DISPATCH (AECImpVolumeLayoutTool);
      break;
    case DWG_AEC_TYPE_AECImpWall:
      AEC_DISPATCH (AECImpWall);
      break;
    case DWG_AEC_TYPE_AECImpWallArc:
      AEC_DISPATCH (AECImpWallArc);
      break;
    case DWG_AEC_TYPE_AECImpWallLinear:
      AEC_DISPATCH (AECImpWallLinear);
      break;
    case DWG_AEC_TYPE_AECImpWallModStyle:
      AEC_DISPATCH (AECImpWallModStyle);
      break;
    case DWG_AEC_TYPE_AECImpWallStyle:
      AEC_DISPATCH (AECImpWallStyle);
      break;
    case DWG_AEC_TYPE_AECImpWindow:
      AEC_DISPATCH (AECImpWindow);
      break;
    case DWG_AEC_TYPE_AECImpWindowAssembly:
      AEC_DISPATCH (AECImpWindowAssembly);
      break;
    case DWG_AEC_TYPE_AECImpWindowAssemblyStyle:
      AEC_DISPATCH (AECImpWindowAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECImpWindowStyle:
      AEC_DISPATCH (AECImpWindowStyle);
      break;
    case DWG_AEC_TYPE_AECImpZone:
      AEC_DISPATCH (AECImpZone);
      break;
    case DWG_AEC_TYPE_AECImpZoneDef:
      AEC_DISPATCH (AECImpZoneDef);
      break;
    case DWG_AEC_TYPE_AECImpZoneDefNode:
      AEC_DISPATCH (AECImpZoneDefNode);
      break;
    case DWG_AEC_TYPE_AECImpZoneStyle:
      AEC_DISPATCH (AECImpZoneStyle);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifier:
      AEC_DISPATCH (AECIndexSpecifier);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge:
      AEC_DISPATCH (AECIndexSpecifierBoundaryEdge);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifierExplicit:
      AEC_DISPATCH (AECIndexSpecifierExplicit);
      break;
    case DWG_AEC_TYPE_AECIndexSpecifierLocation:
      AEC_DISPATCH (AECIndexSpecifierLocation);
      break;
    case DWG_AEC_TYPE_AECInstanceBasedValue:
      AEC_DISPATCH (AECInstanceBasedValue);
      break;
    case DWG_AEC_TYPE_AECInterferenceEntityData:
      AEC_DISPATCH (AECInterferenceEntityData);
      break;
    case DWG_AEC_TYPE_AECInterferenceEntityProfileData:
      AEC_DISPATCH (AECInterferenceEntityProfileData);
      break;
    case DWG_AEC_TYPE_AECLayerKeyDefinition:
      AEC_DISPATCH (AECLayerKeyDefinition);
      break;
    case DWG_AEC_TYPE_AECLayoutCell:
      AEC_DISPATCH (AECLayoutCell);
      break;
    case DWG_AEC_TYPE_AECLayoutCurveNode:
      AEC_DISPATCH (AECLayoutCurveNode);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid2dCell:
      AEC_DISPATCH (AECLayoutGrid2dCell);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid2dNode:
      AEC_DISPATCH (AECLayoutGrid2dNode);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid3dCell:
      AEC_DISPATCH (AECLayoutGrid3dCell);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid3dNode:
      AEC_DISPATCH (AECLayoutGrid3dNode);
      break;
    case DWG_AEC_TYPE_AECLayoutGrid3dVolume:
      AEC_DISPATCH (AECLayoutGrid3dVolume);
      break;
    case DWG_AEC_TYPE_AECLayoutNode:
      AEC_DISPATCH (AECLayoutNode);
      break;
    case DWG_AEC_TYPE_AECLayoutVolume:
      AEC_DISPATCH (AECLayoutVolume);
      break;
    case DWG_AEC_TYPE_AECLineWorkComponent:
      AEC_DISPATCH (AECLineWorkComponent);
      break;
    case DWG_AEC_TYPE_AECLineWorkRule:
      AEC_DISPATCH (AECLineWorkRule);
      break;
    case DWG_AEC_TYPE_AECMuntinsBlock:
      AEC_DISPATCH (AECMuntinsBlock);
      break;
    case DWG_AEC_TYPE_AECMvBlockAttribute:
      AEC_DISPATCH (AECMvBlockAttribute);
      break;
    case DWG_AEC_TYPE_AECMvBlockDispRepDef:
      AEC_DISPATCH (AECMvBlockDispRepDef);
      break;
    case DWG_AEC_TYPE_AECMvBlockViewDefinition:
      AEC_DISPATCH (AECMvBlockViewDefinition);
      break;
    case DWG_AEC_TYPE_AECMvBlockViewInstance:
      AEC_DISPATCH (AECMvBlockViewInstance);
      break;
    case DWG_AEC_TYPE_AECOverride:
      AEC_DISPATCH (AECOverride);
      break;
    case DWG_AEC_TYPE_AECOverrideCalculationModifier:
      AEC_DISPATCH (AECOverrideCalculationModifier);
      break;
    case DWG_AEC_TYPE_AECOverrideCanBoundSpaces:
      AEC_DISPATCH (AECOverrideCanBoundSpaces);
      break;
    case DWG_AEC_TYPE_AECOverrideDispProps:
      AEC_DISPATCH (AECOverrideDispProps);
      break;
    case DWG_AEC_TYPE_AECOverrideHatchAlignment:
      AEC_DISPATCH (AECOverrideHatchAlignment);
      break;
    case DWG_AEC_TYPE_AECOverrideMask:
      AEC_DISPATCH (AECOverrideMask);
      break;
    case DWG_AEC_TYPE_AECOverrideMaterialAssignment:
      AEC_DISPATCH (AECOverrideMaterialAssignment);
      break;
    case DWG_AEC_TYPE_AECOverrideScheduleDataLocation:
      AEC_DISPATCH (AECOverrideScheduleDataLocation);
      break;
    case DWG_AEC_TYPE_AECProperty:
      AEC_DISPATCH (AECProperty);
      break;
    case DWG_AEC_TYPE_AECPropertyDef:
      AEC_DISPATCH (AECPropertyDef);
      break;
    case DWG_AEC_TYPE_AECPropertyDefAnchor:
      AEC_DISPATCH (AECPropertyDefAnchor);
      break;
    case DWG_AEC_TYPE_AECPropertyDefClassification:
      AEC_DISPATCH (AECPropertyDefClassification);
      break;
    case DWG_AEC_TYPE_AECPropertyDefFormula:
      AEC_DISPATCH (AECPropertyDefFormula);
      break;
    case DWG_AEC_TYPE_AECPropertyDefGraphic:
      AEC_DISPATCH (AECPropertyDefGraphic);
      break;
    case DWG_AEC_TYPE_AECPropertyDefLocation:
      AEC_DISPATCH (AECPropertyDefLocation);
      break;
    case DWG_AEC_TYPE_AECPropertyDefMaterial:
      AEC_DISPATCH (AECPropertyDefMaterial);
      break;
    case DWG_AEC_TYPE_AECPropertyDefProject:
      AEC_DISPATCH (AECPropertyDefProject);
      break;
    case DWG_AEC_TYPE_AECRailing:
      AEC_DISPATCH (AECRailing);
      break;
    case DWG_AEC_TYPE_AECRailingHeightInfo:
      AEC_DISPATCH (AECRailingHeightInfo);
      break;
    case DWG_AEC_TYPE_AECRailingLowerProfile:
      AEC_DISPATCH (AECRailingLowerProfile);
      break;
    case DWG_AEC_TYPE_AECRailingPost:
      AEC_DISPATCH (AECRailingPost);
      break;
    case DWG_AEC_TYPE_AECRailingVerticalComponent:
      AEC_DISPATCH (AECRailingVerticalComponent);
      break;
    case DWG_AEC_TYPE_AECRoofComp:
      AEC_DISPATCH (AECRoofComp);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMember:
      AEC_DISPATCH (AECSDbDispPropsMember);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberLogical:
      AEC_DISPATCH (AECSDbDispPropsMemberLogical);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlan:
      AEC_DISPATCH (AECSDbDispPropsMemberPlan);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberPlanSketch:
      AEC_DISPATCH (AECSDbDispPropsMemberPlanSketch);
      break;
    case DWG_AEC_TYPE_AECSDbDispPropsMemberProjected:
      AEC_DISPATCH (AECSDbDispPropsMemberProjected);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMember:
      AEC_DISPATCH (AECSDbDispRepMember);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDesign:
      AEC_DISPATCH (AECSDbDispRepMemberElevationDesign);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberElevationDetail:
      AEC_DISPATCH (AECSDbDispRepMemberElevationDetail);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberLogical:
      AEC_DISPATCH (AECSDbDispRepMemberLogical);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberModel:
      AEC_DISPATCH (AECSDbDispRepMemberModel);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDesign:
      AEC_DISPATCH (AECSDbDispRepMemberModelDesign);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberModelDetail:
      AEC_DISPATCH (AECSDbDispRepMemberModelDetail);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan:
      AEC_DISPATCH (AECSDbDispRepMemberPlan);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan100:
      AEC_DISPATCH (AECSDbDispRepMemberPlan100);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlan50:
      AEC_DISPATCH (AECSDbDispRepMemberPlan50);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDesign:
      AEC_DISPATCH (AECSDbDispRepMemberPlanDesign);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanDetail:
      AEC_DISPATCH (AECSDbDispRepMemberPlanDetail);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberPlanSketch:
      AEC_DISPATCH (AECSDbDispRepMemberPlanSketch);
      break;
    case DWG_AEC_TYPE_AECSDbDispRepMemberProjected:
      AEC_DISPATCH (AECSDbDispRepMemberProjected);
      break;
    case DWG_AEC_TYPE_AECSDbMember:
      AEC_DISPATCH (AECSDbMember);
      break;
    case DWG_AEC_TYPE_AECSDbMemberNodeShape:
      AEC_DISPATCH (AECSDbMemberNodeShape);
      break;
    case DWG_AEC_TYPE_AECSDbMemberStyle:
      AEC_DISPATCH (AECSDbMemberStyle);
      break;
    case DWG_AEC_TYPE_AECSDbVarsStructureBase:
      AEC_DISPATCH (AECSDbVarsStructureBase);
      break;
    case DWG_AEC_TYPE_AECSImpMember:
      AEC_DISPATCH (AECSImpMember);
      break;
    case DWG_AEC_TYPE_AECSImpMemberNodeShape:
      AEC_DISPATCH (AECSImpMemberNodeShape);
      break;
    case DWG_AEC_TYPE_AECSImpMemberStyle:
      AEC_DISPATCH (AECSImpMemberStyle);
      break;
    case DWG_AEC_TYPE_AECSMemberBodyModifier:
      AEC_DISPATCH (AECSMemberBodyModifier);
      break;
    case DWG_AEC_TYPE_AECSMemberComponent:
      AEC_DISPATCH (AECSMemberComponent);
      break;
    case DWG_AEC_TYPE_AECSMemberInterference:
      AEC_DISPATCH (AECSMemberInterference);
      break;
    case DWG_AEC_TYPE_AECSMemberNodeComponent:
      AEC_DISPATCH (AECSMemberNodeComponent);
      break;
    case DWG_AEC_TYPE_AECSMemberNodeId:
      AEC_DISPATCH (AECSMemberNodeId);
      break;
    case DWG_AEC_TYPE_AECSMemberNodeShapeDef:
      AEC_DISPATCH (AECSMemberNodeShapeDef);
      break;
    case DWG_AEC_TYPE_AECSTrimPlane:
      AEC_DISPATCH (AECSTrimPlane);
      break;
    case DWG_AEC_TYPE_AECScheduleTableCellFormat:
      AEC_DISPATCH (AECScheduleTableCellFormat);
      break;
    case DWG_AEC_TYPE_AECScheduleTableCellFormatOverride:
      AEC_DISPATCH (AECScheduleTableCellFormatOverride);
      break;
    case DWG_AEC_TYPE_AECScheduleTableSorting:
      AEC_DISPATCH (AECScheduleTableSorting);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleColumn:
      AEC_DISPATCH (AECScheduleTableStyleColumn);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderNode:
      AEC_DISPATCH (AECScheduleTableStyleHeaderNode);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree:
      AEC_DISPATCH (AECScheduleTableStyleHeaderTree);
      break;
    case DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode:
      AEC_DISPATCH (AECScheduleTableStyleHeaderTreeNode);
      break;
    case DWG_AEC_TYPE_AECSectionSegment:
      AEC_DISPATCH (AECSectionSegment);
      break;
    case DWG_AEC_TYPE_AECSectionVertex:
      AEC_DISPATCH (AECSectionVertex);
      break;
    case DWG_AEC_TYPE_AECSlabCustomGeometry:
      AEC_DISPATCH (AECSlabCustomGeometry);
      break;
    case DWG_AEC_TYPE_AECSlabCustomGeometryBody:
      AEC_DISPATCH (AECSlabCustomGeometryBody);
      break;
    case DWG_AEC_TYPE_AECSlabInterference:
      AEC_DISPATCH (AECSlabInterference);
      break;
    case DWG_AEC_TYPE_AECSlabStyleComp:
      AEC_DISPATCH (AECSlabStyleComp);
      break;
    case DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue:
      AEC_DISPATCH (AECSlabStyleCompInstanceBasedValue);
      break;
    case DWG_AEC_TYPE_AECSlabStyleCompPos:
      AEC_DISPATCH (AECSlabStyleCompPos);
      break;
    case DWG_AEC_TYPE_AECSpaceEdge:
      AEC_DISPATCH (AECSpaceEdge);
      break;
    case DWG_AEC_TYPE_AECSpaceGraph:
      AEC_DISPATCH (AECSpaceGraph);
      break;
    case DWG_AEC_TYPE_AECSpaceJoint:
      AEC_DISPATCH (AECSpaceJoint);
      break;
    case DWG_AEC_TYPE_AECSpaceObject:
      AEC_DISPATCH (AECSpaceObject);
      break;
    case DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier:
      AEC_DISPATCH (AECSpaceOverrideCalculationModifier);
      break;
    case DWG_AEC_TYPE_AECSpaceSurface:
      AEC_DISPATCH (AECSpaceSurface);
      break;
    case DWG_AEC_TYPE_AECSpaceSurfaceComponent:
      AEC_DISPATCH (AECSpaceSurfaceComponent);
      break;
    case DWG_AEC_TYPE_AECSpaceSurfaceData:
      AEC_DISPATCH (AECSpaceSurfaceData);
      break;
    case DWG_AEC_TYPE_AECStairBodyModifier:
      AEC_DISPATCH (AECStairBodyModifier);
      break;
    case DWG_AEC_TYPE_AECStairCalculatorData:
      AEC_DISPATCH (AECStairCalculatorData);
      break;
    case DWG_AEC_TYPE_AECStairCalculatorLimits:
      AEC_DISPATCH (AECStairCalculatorLimits);
      break;
    case DWG_AEC_TYPE_AECStairCompDef:
      AEC_DISPATCH (AECStairCompDef);
      break;
    case DWG_AEC_TYPE_AECStairComponent:
      AEC_DISPATCH (AECStairComponent);
      break;
    case DWG_AEC_TYPE_AECStairCreator:
      AEC_DISPATCH (AECStairCreator);
      break;
    case DWG_AEC_TYPE_AECStairCreatorCustom:
      AEC_DISPATCH (AECStairCreatorCustom);
      break;
    case DWG_AEC_TYPE_AECStairCreatorMultiLanding:
      AEC_DISPATCH (AECStairCreatorMultiLanding);
      break;
    case DWG_AEC_TYPE_AECStairCreatorSpiral:
      AEC_DISPATCH (AECStairCreatorSpiral);
      break;
    case DWG_AEC_TYPE_AECStairCreatorUShaped:
      AEC_DISPATCH (AECStairCreatorUShaped);
      break;
    case DWG_AEC_TYPE_AECStairCustomComponent:
      AEC_DISPATCH (AECStairCustomComponent);
      break;
    case DWG_AEC_TYPE_AECStairCustomTreadDef:
      AEC_DISPATCH (AECStairCustomTreadDef);
      break;
    case DWG_AEC_TYPE_AECStairFlight:
      AEC_DISPATCH (AECStairFlight);
      break;
    case DWG_AEC_TYPE_AECStairFlightSpan:
      AEC_DISPATCH (AECStairFlightSpan);
      break;
    case DWG_AEC_TYPE_AECStairInterference:
      AEC_DISPATCH (AECStairInterference);
      break;
    case DWG_AEC_TYPE_AECStairStringerCompDef:
      AEC_DISPATCH (AECStairStringerCompDef);
      break;
    case DWG_AEC_TYPE_AECStairTurn:
      AEC_DISPATCH (AECStairTurn);
      break;
    case DWG_AEC_TYPE_AECStdSizeOpening:
      AEC_DISPATCH (AECStdSizeOpening);
      break;
    case DWG_AEC_TYPE_AECStorageArc:
      AEC_DISPATCH (AECStorageArc);
      break;
    case DWG_AEC_TYPE_AECStorageFace:
      AEC_DISPATCH (AECStorageFace);
      break;
    case DWG_AEC_TYPE_AECStorageHatch:
      AEC_DISPATCH (AECStorageHatch);
      break;
    case DWG_AEC_TYPE_AECStoragePline:
      AEC_DISPATCH (AECStoragePline);
      break;
    case DWG_AEC_TYPE_AECStoragePoint:
      AEC_DISPATCH (AECStoragePoint);
      break;
    case DWG_AEC_TYPE_AECStorageShell:
      AEC_DISPATCH (AECStorageShell);
      break;
    case DWG_AEC_TYPE_AECSubObj:
      AEC_DISPATCH (AECSubObj);
      break;
    case DWG_AEC_TYPE_AECUnitType:
      AEC_DISPATCH (AECUnitType);
      break;
    case DWG_AEC_TYPE_AECUnitVar:
      AEC_DISPATCH (AECUnitVar);
      break;
    case DWG_AEC_TYPE_AECViewRelatedOverride:
      AEC_DISPATCH (AECViewRelatedOverride);
      break;
    case DWG_AEC_TYPE_AECWallCleanupRadiusOverride:
      AEC_DISPATCH (AECWallCleanupRadiusOverride);
      break;
    case DWG_AEC_TYPE_AECWallCompOverride:
      AEC_DISPATCH (AECWallCompOverride);
      break;
    case DWG_AEC_TYPE_AECWallCustomGeometry:
      AEC_DISPATCH (AECWallCustomGeometry);
      break;
    case DWG_AEC_TYPE_AECWallCustomGeometryBody:
      AEC_DISPATCH (AECWallCustomGeometryBody);
      break;
    case DWG_AEC_TYPE_AECWallCustomGeometrySweep:
      AEC_DISPATCH (AECWallCustomGeometrySweep);
      break;
    case DWG_AEC_TYPE_AECWallCutLine:
      AEC_DISPATCH (AECWallCutLine);
      break;
    case DWG_AEC_TYPE_AECWallCutLineAnchor:
      AEC_DISPATCH (AECWallCutLineAnchor);
      break;
    case DWG_AEC_TYPE_AECWallElev:
      AEC_DISPATCH (AECWallElev);
      break;
    case DWG_AEC_TYPE_AECWallInterference:
      AEC_DISPATCH (AECWallInterference);
      break;
    case DWG_AEC_TYPE_AECWallMergeInfo:
      AEC_DISPATCH (AECWallMergeInfo);
      break;
    case DWG_AEC_TYPE_AECWallModifier:
      AEC_DISPATCH (AECWallModifier);
      break;
    case DWG_AEC_TYPE_AECWallStyleComp:
      AEC_DISPATCH (AECWallStyleComp);
      break;
    case DWG_AEC_TYPE_AECWallStyleCompPos:
      AEC_DISPATCH (AECWallStyleCompPos);
      break;
    case DWG_AEC_TYPE_AECWallStyleEndcapOverride:
      AEC_DISPATCH (AECWallStyleEndcapOverride);
      break;
    case DWG_AEC_TYPE_AECWallStyleOverride:
      AEC_DISPATCH (AECWallStyleOverride);
      break;
    case DWG_AEC_TYPE_AECWallStylePriorityOverride:
      AEC_DISPATCH (AECWallStylePriorityOverride);
      break;
    case DWG_AEC_TYPE_AECWindowMuntinsBlock:
      AEC_DISPATCH (AECWindowMuntinsBlock);
      break;
    case DWG_AEC_TYPE_AECZoneDefNode:
      AEC_DISPATCH (AECZoneDefNode);
      break;
    case DWG_AEC_TYPE_AECZoneInterferenceData:
      AEC_DISPATCH (AECZoneInterferenceData);
      break;
    case DWG_AEC_TYPE_AEC_OdGeCurve2d:
      AEC_DISPATCH (AEC_OdGeCurve2d);
      break;
    case DWG_AEC_TYPE_AEC_OdGeCurve3d:
      AEC_DISPATCH (AEC_OdGeCurve3d);
      break;
    case DWG_AEC_TYPE_AecCvViewSection:
      AEC_DISPATCH (AecCvViewSection);
      break;
    default:
      AEC_EXT_DISPATCH;
      break;
    }
  aec_leaf_class = leaf_class;
  AEC_IMPOBJ_END
  return error;
}

#include "aec.spec"

#ifdef AEC_PLUGIN

/* The entries of the aec plugin, one per action: dwg_decode_AEC,
   dwg_encode_AEC, ... They dispatch by the type of the object. */
#  undef DWG_ENTITY
#  undef DWG_OBJECT
#  define DWG_ENTITY(token)                                                   \
    case DWG_TYPE_##token:                                                    \
      return DWG_FUNC_N (ACTION, token) (dat, obj);
#  define DWG_OBJECT(token) DWG_ENTITY (token)

EXPORT int DWG_FUNC_N (ACTION, AEC) (Bit_Chain *restrict dat,
                                     Dwg_Object *restrict obj);
EXPORT int
DWG_FUNC_N (ACTION, AEC) (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
#  ifdef IS_FREE
  /* the versions of the dwg, for the common data */
  pdat = *dat;
#  endif
  switch (obj->fixedtype)
    {
#  include "aec.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}

#  ifdef IS_FREE
#    undef DWG_ENTITY
#    define DWG_ENTITY(token)                                                 \
      case DWG_TYPE_##token:                                                  \
        return DWG_PRIVATE_N (ACTION, token) (dat, dat, dat, obj);

/* Frees only the fields, not the object */
EXPORT int DWG_PRIVATE_N (ACTION, AEC) (Bit_Chain *restrict dat,
                                        Dwg_Object *restrict obj);
EXPORT int
DWG_PRIVATE_N (ACTION, AEC) (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  pdat = *dat;
  switch (obj->fixedtype)
    {
#    include "aec.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}
#  endif

#  ifdef IS_DECODER
/* The plugin must be of the same libredwg */
EXPORT unsigned long dwg_abi_AEC (void);
EXPORT unsigned long
dwg_abi_AEC (void)
{
  return DWG_PLUGIN_ABI;
}
#  endif

#endif /* AEC_PLUGIN */
#endif /* AEC_MACROS_ONLY */
// clang-format on
