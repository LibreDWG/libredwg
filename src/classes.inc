/* -*- c -*- */
/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2018-2025 Free Software Foundation, Inc.                   */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * classes.inc: the dynamic class dispatcher
 * for all types > 500
 * written by Reini Urban
 */

/**
 * Variable-typed classes and its stability
 */

#ifndef ACTION
# error ACTION define missing: decode, encode, dxf, indxf, print, free, ...
#endif

#define WARN_UNHANDLED_CLASS                                                  \
  LOG_WARN ("Unhandled Class %s %d %s (0x%x%s) %u/" FORMAT_HV,              \
            is_entity ? "entity" : "object", klass->number, klass->dxfname,   \
            klass->proxyflag, klass->is_zombie ? "is_zombie" : "",            \
            obj->index, obj->handle.value)
#define WARN_UNSTABLE_CLASS                                                   \
  LOG_WARN ("Unstable Class %s %d %s (0x%x%s) %u/" FORMAT_HV,               \
            is_entity ? "entity" : "object", klass->number, klass->dxfname,   \
            klass->proxyflag, klass->is_zombie ? "is_zombie" : "",            \
            obj->index, obj->handle.value)
#if defined(IS_FREE) || defined(IS_PRINT)
#  undef WARN_UNSTABLE_CLASS
#  undef WARN_UNHANDLED_CLASS
#  define WARN_UNSTABLE_CLASS
#  define WARN_UNHANDLED_CLASS
#endif

/* decode keeps the dxfname of the DWG class: AutoCAD writes other names
   (MAPIAMMOUDLE, ACMSURFSTANDARDANSI, ...) than ODA/BricsCAD
   (MAPIAMMODULE, ACMSURFTEXTSTANDARDANSI, ...) for the same cppname.
   free and the JSON importer compare the object's dxfname to its class. */
#define CLASS_DXFNAME(action, _dxfname)                                       \
  ((strEQc (_XSTR (action), "decode") && klass->dxfname)                     \
       ? klass->dxfname                                                       \
       : (char *)#_dxfname)
/* The class must name the object's own type: the action reads obj by
   the struct of the class's type, while importers and the add API
   allocate it by the object's name. decode sets the type right before. */
#ifndef CLASS_NOT_OF_OBJECT
#  define CLASS_NOT_OF_OBJECT return DWG_ERR_UNHANDLEDCLASS
#endif
#define CHECK_OBJECT_TYPE(_name) \
  if (obj->fixedtype != DWG_TYPE_##_name) \
    { \
      LOG_ERROR ("Class %s is not of %s %u/" FORMAT_HV, #_name, \
                 obj->name ? obj->name : "?", obj->index, obj->handle.value); \
      CLASS_NOT_OF_OBJECT; \
    }

/* An unhandled class is not decoded, except for the DXF and JSON importers,
   which create the object by its name: free those. */
#ifndef UNHANDLED_CLASS_RETURN
#  define UNHANDLED_CLASS_RETURN return DWG_ERR_UNHANDLEDCLASS
#endif

#define DISALLOW_DXF(action, _name) \
  (strEQc (_XSTR(action), "dxf")) ? DWG_ERR_NOTYETSUPPORTED :
#define ALLOW_DXF(action, _name)

#ifdef DEBUG_CLASSES
# define DEBUGGING_DXF(action, name)                 ALLOW_DXF(action, name)
# define DEBUGGING_CLASS(action, name)               UNSTABLE_CLASS(action, name)
# define DEBUGGING_CLASS_DXF(action, name, _dxfname) UNSTABLE_CLASS_DXF(action, name, _dxfname)
# define DEBUGGING_CLASS_CPP(action, name, _cppname) UNSTABLE_CLASS_CPP(action, name, _cppname)
# define DEBUGGING_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    UNSTABLE_CLASS_CPP_ALLOW_DXF(action, name, _dxfname, _cppname)
# define DEBUGGING_DXF_JSON(action, name)            ALLOW_DXF(action, name)
#else
# define DEBUGGING_DXF(action, name)                 DISALLOW_DXF(action, name)
/* Neither DXF groups nor an importer for the JSON fields: no DXF, and to
   JSON as an unknown object, with its raw bits */
# define DEBUGGING_DXF_JSON(action, name) \
  (strEQc (_XSTR(action), "dxf")) ? DWG_ERR_NOTYETSUPPORTED : \
  (strEQc (_XSTR(action), "json")) ? DWG_ERR_UNHANDLEDCLASS :
# define DEBUGGING_CLASS(action, name)               UNHANDLED_CLASS(action, name)
# define DEBUGGING_CLASS_DXF(action, name, _dxfname) UNHANDLED_CLASS_DXF(action, name, _dxfname)
# define DEBUGGING_CLASS_CPP(action, name, _cppname) UNHANDLED_CLASS_CPP(action, name, _cppname)
# define DEBUGGING_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    UNHANDLED_CLASS_CPP(action, name, _cppname)
#endif

/* The classes of the verticals. With a shared library they are in a plugin,
   which is loaded with the first of them. Without the plugin they stay
   unhandled. See plugin.c
   _dxf is ALLOW_DXF, DISALLOW_DXF or DEBUGGING_DXF. */
#ifdef USE_PLUGINS
# define PLUGIN_CLASS_IF(_plugin, _cond, _dxf, action, _name, _dxfname) \
  if (_cond) \
    { \
      if (!dwg_plugin_load (DWG_PLUGIN_##_plugin)) \
        { \
          WARN_UNHANDLED_CLASS; \
          if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
            obj->name = (char*) #_name; \
            obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
            obj->klass = klass; \
          } \
          UNHANDLED_CLASS_RETURN; \
        } \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return _dxf (action, _name) \
             dwg_plugin_call (DWG_PLUGIN_##_plugin, _XSTR(action), dat, \
                              (Dwg_Object *)obj); \
    }
#endif
/* Most of them are debugging classes */
#if defined(DEBUG_CLASSES) && defined(USE_PLUGINS)
# define PLUGIN_CLASS(_plugin, action, _name) \
    PLUGIN_CLASS_IF (_plugin, klass->dxfname && strEQc (klass->dxfname, #_name), \
                     ALLOW_DXF, action, _name, _name)
# define PLUGIN_CLASS_CPP_DXF(_plugin, action, _name, _dxfname, _cppname) \
    PLUGIN_CLASS_IF (_plugin, CLASS_CPPNAME_EQ (#_cppname), ALLOW_DXF, action, \
                     _name, _dxfname)
#else
# define PLUGIN_CLASS(_plugin, action, name) DEBUGGING_CLASS(action, name)
# define PLUGIN_CLASS_CPP_DXF(_plugin, action, name, _dxfname, _cppname) \
    DEBUGGING_CLASS_CPP_DXF(action, name, _dxfname, _cppname)
#endif
/* The unstable classes of a plugin are also in a release, and built in
   without plugins. Only with all DXF groups known the DXF is allowed. */
#ifdef USE_PLUGINS
# define UNSTABLE_PLUGIN_CLASS(_plugin, action, _name) \
    PLUGIN_CLASS_IF (_plugin, klass->dxfname && strEQc (klass->dxfname, #_name), \
                     DEBUGGING_DXF, action, _name, _name)
# define UNSTABLE_PLUGIN_CLASS_ALLOW_DXF(_plugin, action, _name) \
    PLUGIN_CLASS_IF (_plugin, klass->dxfname && strEQc (klass->dxfname, #_name), \
                     ALLOW_DXF, action, _name, _name)
# define UNSTABLE_PLUGIN_CLASS_CPP_DXF_ALLOW_DXF(_plugin, action, _name, \
                                                _dxfname, _cppname) \
    PLUGIN_CLASS_IF (_plugin, CLASS_CPPNAME_EQ (#_cppname), ALLOW_DXF, \
                     action, _name, _dxfname)
#else
# define UNSTABLE_PLUGIN_CLASS(_plugin, action, name) UNSTABLE_CLASS(action, name)
# define UNSTABLE_PLUGIN_CLASS_ALLOW_DXF(_plugin, action, name) \
    UNSTABLE_CLASS_ALLOW_DXF(action, name)
# define UNSTABLE_PLUGIN_CLASS_CPP_DXF_ALLOW_DXF(_plugin, action, _name, \
                                                _dxfname, _cppname) \
    UNSTABLE_CLASS_IF (CLASS_CPPNAME_EQ (#_cppname), ALLOW_DXF, action, \
                       _name, _dxfname)
#endif
/* The unstable classes of the verticals have objects in the test drawings
   which are read and written back alike, and most of their fields are
   named. The others are debugging classes.
   They have no DXF groups, and not all their nested structs are read back
   from JSON. So in a release they are not written to a DXF, and to JSON as
   unknown objects with their raw bits, as the debugging classes are. */
#ifdef USE_PLUGINS
# define UNSTABLE_VERTICAL_CLASS(_plugin, action, _name) \
    PLUGIN_CLASS_IF (_plugin, klass->dxfname && strEQc (klass->dxfname, #_name), \
                     DEBUGGING_DXF_JSON, action, _name, _name)
# define UNSTABLE_VERTICAL_CLASS_CPP_DXF(_plugin, action, _name, _dxfname, _cppname) \
    PLUGIN_CLASS_IF (_plugin, CLASS_CPPNAME_EQ (#_cppname), DEBUGGING_DXF_JSON, \
                     action, _name, _dxfname)
#else
# define UNSTABLE_VERTICAL_CLASS(_plugin, action, _name) \
    UNSTABLE_CLASS_IF (klass->dxfname && strEQc (klass->dxfname, #_name), \
                       DEBUGGING_DXF_JSON, action, _name, _name)
# define UNSTABLE_VERTICAL_CLASS_CPP_DXF(_plugin, action, _name, _dxfname, _cppname) \
    UNSTABLE_CLASS_IF (CLASS_CPPNAME_EQ (#_cppname), DEBUGGING_DXF_JSON, \
                       action, _name, _dxfname)
#endif
/* libredwg-aec: Architecture */
#define AEC_CLASS(action, name) PLUGIN_CLASS(AEC, action, name)
#define AEC_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    PLUGIN_CLASS_CPP_DXF(AEC, action, name, _dxfname, _cppname)
#define AEC_UNSTABLE_CLASS(action, name) UNSTABLE_VERTICAL_CLASS(AEC, action, name)
#define AEC_UNSTABLE_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    UNSTABLE_VERTICAL_CLASS_CPP_DXF(AEC, action, name, _dxfname, _cppname)
/* libredwg-aecc: Civil 3D */
#define AECC_CLASS(action, name) PLUGIN_CLASS(AECC, action, name)
#define AECC_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    PLUGIN_CLASS_CPP_DXF(AECC, action, name, _dxfname, _cppname)
#define AECC_UNSTABLE_CLASS(action, name) UNSTABLE_VERTICAL_CLASS(AECC, action, name)
/* libredwg-am: Mechanical */
#define AM_CLASS(action, name) PLUGIN_CLASS(AM, action, name)
#define AM_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    PLUGIN_CLASS_CPP_DXF(AM, action, name, _dxfname, _cppname)
#define AM_UNSTABLE_CLASS(action, name) UNSTABLE_VERTICAL_CLASS(AM, action, name)
#define AM_UNSTABLE_CLASS_CPP_DXF(action, name, _dxfname, _cppname) \
    UNSTABLE_VERTICAL_CLASS_CPP_DXF(AM, action, name, _dxfname, _cppname)
/* With all fields named, and the DXF groups as ODA/BricsCAD write them */
#define AM_UNSTABLE_CLASS_ALLOW_DXF(action, name) \
    UNSTABLE_PLUGIN_CLASS_ALLOW_DXF(AM, action, name)
#define AM_UNSTABLE_CLASS_CPP_DXF_ALLOW_DXF(action, name, _dxfname, _cppname) \
    UNSTABLE_PLUGIN_CLASS_CPP_DXF_ALLOW_DXF(AM, action, name, _dxfname, \
                                            _cppname)
/* libredwg-acid: Inventor. Only unstable classes */
#define ACID_CLASS(action, name) UNSTABLE_PLUGIN_CLASS(ACID, action, name)
#define ACID_CLASS_ALLOW_DXF(action, name) \
    UNSTABLE_PLUGIN_CLASS_ALLOW_DXF(ACID, action, name)

/* The C++ class name is a string of any encoding (TU with r2007+) */
#define CLASS_CPPNAME_EQ(name)                                                \
  (klass->cppname && bit_eq_T (klass->cppname, name))

#define STABLE_CLASS(action, _name) \
  if (klass->dxfname && strEQc (klass->dxfname, #_name)) \
    { \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define STABLE_CLASS_DXF(action, _name, _dxfname) \
  if (klass->dxfname && strEQc (klass->dxfname, #_dxfname)) \
    { \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define STABLE_CLASS_CPP(action, _name, _cppname) \
  if (klass->cppname && bit_eq_T (klass->cppname, #_name)) \
    { \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define UNSTABLE_CLASS(action, _name) \
  if (klass->dxfname && strEQc (klass->dxfname, #_name)) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DEBUGGING_DXF(action, name) DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define UNSTABLE_CLASS_DXF(action, _name, _dxfname) \
  if (klass->dxfname && strEQc (klass->dxfname, #_dxfname)) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DEBUGGING_DXF(action, name) DWG_FUNC_N(action,_name) (dat, obj); \
    }
/* Unstable for DWG, but its DXF in- and output is supported. */
#define UNSTABLE_CLASS_ALLOW_DXF(action, _name) \
  if (klass->dxfname && strEQc (klass->dxfname, #_name)) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define UNSTABLE_CLASS_DXF_ALLOW_DXF(action, _name, _dxfname) \
  if (klass->dxfname && strEQc (klass->dxfname, #_dxfname)) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define UNSTABLE_CLASS_CPP_ALLOW_DXF(action, _name, _dxfname, _cppname)  \
  if (CLASS_CPPNAME_EQ (#_cppname)) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define UNSTABLE_CLASS_CPP(action, _name, _cppname) \
  if (CLASS_CPPNAME_EQ (#_cppname)) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return DEBUGGING_DXF(action, name) DWG_FUNC_N(action,_name) (dat, obj); \
    }
/* An unstable class by any condition and gate for the DXF and JSON */
#define UNSTABLE_CLASS_IF(_cond, _dxf, action, _name, _dxfname) \
  if (_cond) \
    { \
      WARN_UNSTABLE_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->fixedtype = DWG_TYPE_##_name; \
        obj->klass = klass; \
      } \
      CHECK_OBJECT_TYPE (_name) \
      return _dxf (action, _name) DWG_FUNC_N(action,_name) (dat, obj); \
    }
#define UNHANDLED_CLASS(action, _name) \
  if (klass->dxfname && strEQc (klass->dxfname, #_name)) \
    { \
      WARN_UNHANDLED_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->klass = klass; \
      } \
      UNHANDLED_CLASS_RETURN; \
    }
#define UNHANDLED_CLASS_DXF(action, _name, _dxfname) \
  if (klass->dxfname && strEQc (klass->dxfname, #_dxfname)) \
    { \
      WARN_UNHANDLED_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _dxfname); \
        obj->klass = klass; \
      } \
      UNHANDLED_CLASS_RETURN; \
    }
#define UNHANDLED_CLASS_CPP(action, _name, _cppname) \
  if (CLASS_CPPNAME_EQ (#_cppname)) \
    { \
      WARN_UNHANDLED_CLASS; \
      if (strEQc (_XSTR(action), "decode") || !memcmp (_XSTR(action), "in", 2)) { \
        obj->name = (char*) #_name; \
        obj->dxfname = CLASS_DXFNAME (action, _name); \
        obj->klass = klass; \
      } \
      UNHANDLED_CLASS_RETURN; \
    }

  /* Entities */
  STABLE_CLASS    (ACTION, CAMERA)    /* not persistent in a DWG */
  STABLE_CLASS    (ACTION, IMAGE)
  STABLE_CLASS    (ACTION, LIGHT)
  STABLE_CLASS    (ACTION, LWPOLYLINE)
  STABLE_CLASS    (ACTION, HATCH)
  STABLE_CLASS    (ACTION, ACIDBLOCKREFERENCE) /* Inventor, an INSERT */
  STABLE_CLASS    (ACTION, MESH)
  STABLE_CLASS    (ACTION, MULTILEADER)
  STABLE_CLASS    (ACTION, OLE2FRAME)
  STABLE_CLASS    (ACTION, SECTIONOBJECT)
  STABLE_CLASS    (ACTION, PDFUNDERLAY)
  STABLE_CLASS    (ACTION, DGNUNDERLAY)
  STABLE_CLASS    (ACTION, DWFUNDERLAY)
  // The DXF record name of some producers, with the AcDb*Reference C++ name
  STABLE_CLASS_DXF(ACTION, PDFUNDERLAY, PDFREFERENCE)
  STABLE_CLASS_DXF(ACTION, DGNUNDERLAY, DGNREFERENCE)
  STABLE_CLASS_DXF(ACTION, DWFUNDERLAY, DWFREFERENCE)
  // preR13
  STABLE_CLASS    (ACTION, REPEAT)
  STABLE_CLASS    (ACTION, ENDREP)
  STABLE_CLASS_DXF(ACTION, _3DLINE, 3DLINE)
  STABLE_CLASS    (ACTION, JUMP)

  /* Objects */
  STABLE_CLASS    (ACTION, ACSH_BOOLEAN_CLASS)
  STABLE_CLASS    (ACTION, ACSH_BOX_CLASS)
  STABLE_CLASS    (ACTION, ACSH_CONE_CLASS)
  STABLE_CLASS    (ACTION, ACSH_CYLINDER_CLASS)
  STABLE_CLASS    (ACTION, ACSH_EXTRUSION_CLASS)
  STABLE_CLASS    (ACTION, ACSH_FILLET_CLASS)
  STABLE_CLASS    (ACTION, ACSH_HISTORY_CLASS)
  STABLE_CLASS    (ACTION, ACSH_SPHERE_CLASS)
  STABLE_CLASS    (ACTION, ACSH_TORUS_CLASS)
  STABLE_CLASS    (ACTION, ACSH_WEDGE_CLASS) // the same as box
  STABLE_CLASS    (ACTION, ARC_DIMENSION)     /* ent */
  STABLE_CLASS_DXF(ACTION, ASSOC2DCONSTRAINTGROUP, ACDBASSOC2DCONSTRAINTGROUP)
  STABLE_CLASS_DXF(ACTION, ASSOCACTION, ACDBASSOCACTION)
  STABLE_CLASS    (ACTION, ASSOCDIMDEPENDENCYBODY)
  STABLE_CLASS_DXF(ACTION, ASSOCDEPENDENCY, ACDBASSOCDEPENDENCY)
  STABLE_CLASS_DXF(ACTION, ASSOCGEOMDEPENDENCY, ACDBASSOCGEOMDEPENDENCY)
  STABLE_CLASS_DXF(ACTION, ASSOCNETWORK, ACDBASSOCNETWORK)
  STABLE_CLASS_DXF(ACTION, ASSOCVALUEDEPENDENCY, ACDBASSOCVALUEDEPENDENCY)
  STABLE_CLASS_DXF(ACTION, ASSOCVARIABLE, ACDBASSOCVARIABLE)
  STABLE_CLASS    (ACTION, BLOCKHORIZONTALCONSTRAINTPARAMETER)
  STABLE_CLASS    (ACTION, BLOCKVERTICALCONSTRAINTPARAMETER)
  STABLE_CLASS    (ACTION, BLOCKPARAMDEPENDENCYBODY)
  STABLE_CLASS_DXF(ACTION, BLOCKREPRESENTATION, ACDB_BLOCKREPRESENTATION_DATA)
  STABLE_CLASS_DXF(ACTION, ALDIMOBJECTCONTEXTDATA, ACDB_ALDIMOBJECTCONTEXTDATA_CLASS)
  STABLE_CLASS_DXF(ACTION, MTEXTOBJECTCONTEXTDATA, ACDB_MTEXTOBJECTCONTEXTDATA_CLASS)
  STABLE_CLASS_DXF(ACTION, BLKREFOBJECTCONTEXTDATA, ACDB_BLKREFOBJECTCONTEXTDATA_CLASS)
  STABLE_CLASS_DXF(ACTION, LEADEROBJECTCONTEXTDATA, ACDB_LEADEROBJECTCONTEXTDATA_CLASS)
  STABLE_CLASS_DXF(ACTION, TEXTOBJECTCONTEXTDATA,  ACDB_TEXTOBJECTCONTEXTDATA_CLASS)
  STABLE_CLASS    (ACTION, BLOCKGRIPLOCATIONCOMPONENT) // AcDbBlockGripExpr
  STABLE_CLASS    (ACTION, BLOCKALIGNMENTPARAMETER)
  STABLE_CLASS    (ACTION, BLOCKALIGNMENTGRIP)
  STABLE_CLASS    (ACTION, BLOCKBASEPOINTPARAMETER)
  STABLE_CLASS    (ACTION, BLOCKFLIPACTION)
  STABLE_CLASS    (ACTION, BLOCKFLIPPARAMETER)
  STABLE_CLASS    (ACTION, BLOCKFLIPGRIP)
  STABLE_CLASS    (ACTION, BLOCKLINEARGRIP)
  STABLE_CLASS    (ACTION, BLOCKLOOKUPGRIP)
  STABLE_CLASS    (ACTION, BLOCKROTATIONGRIP)
  STABLE_CLASS    (ACTION, BLOCKMOVEACTION)
  STABLE_CLASS    (ACTION, BLOCKROTATEACTION)
  STABLE_CLASS    (ACTION, BLOCKSCALEACTION)
  STABLE_CLASS    (ACTION, BLOCKVISIBILITYGRIP)
  STABLE_CLASS    (ACTION, CELLSTYLEMAP)
  STABLE_CLASS    (ACTION, DATATABLE)
  STABLE_CLASS    (ACTION, DICTIONARYVAR)
  STABLE_CLASS    (ACTION, DIMASSOC)
  STABLE_CLASS_DXF(ACTION, DICTIONARYWDFLT, ACDBDICTIONARYWDFLT)
  STABLE_CLASS_DXF(ACTION, DYNAMICBLOCKPURGEPREVENTER, ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION)
  STABLE_CLASS_DXF(ACTION, EVALUATION_GRAPH, ACAD_EVALUATION_GRAPH)
  STABLE_CLASS    (ACTION, FIELD)
  STABLE_CLASS    (ACTION, FIELDLIST)
  STABLE_CLASS    (ACTION, GEODATA)
  STABLE_CLASS    (ACTION, GROUP)
  STABLE_CLASS    (ACTION, IDBUFFER)
  STABLE_CLASS    (ACTION, INDEX)
  STABLE_CLASS    (ACTION, IMAGEDEF)
  STABLE_CLASS    (ACTION, IMAGEDEF_REACTOR)
  STABLE_CLASS    (ACTION, LAYER_INDEX)
  STABLE_CLASS    (ACTION, LAYER_FILTER)
  STABLE_CLASS    (ACTION, LAYOUT)       // includes PLOTSETTINGS
  STABLE_CLASS    (ACTION, MATERIAL)
  STABLE_CLASS    (ACTION, MENTALRAYRENDERSETTINGS) // not exported by Teigha
  STABLE_CLASS    (ACTION, MLEADERSTYLE)
  STABLE_CLASS_DXF(ACTION, PERSUBENTMGR, ACDBPERSSUBENTMANAGER)
  STABLE_CLASS    (ACTION, PDFDEFINITION)
  STABLE_CLASS    (ACTION, DGNDEFINITION)
  STABLE_CLASS    (ACTION, DWFDEFINITION)
  STABLE_CLASS_DXF(ACTION, PLACEHOLDER, ACDBPLACEHOLDER)
  STABLE_CLASS    (ACTION, PLOTSETTINGS)
  STABLE_CLASS    (ACTION, RASTERVARIABLES)
  STABLE_CLASS    (ACTION, RAPIDRTRENDERSETTINGS)
  STABLE_CLASS    (ACTION, RENDERENVIRONMENT)
  STABLE_CLASS    (ACTION, RENDERGLOBAL)
  STABLE_CLASS    (ACTION, SCALE)
  STABLE_CLASS    (ACTION, SECTION_MANAGER)
  STABLE_CLASS    (ACTION, SKYLIGHT_BACKGROUND)
  STABLE_CLASS_DXF(ACTION, DETAILVIEWSTYLE, ACDBDETAILVIEWSTYLE) // excellent coverage
  STABLE_CLASS_DXF(ACTION, SECTIONVIEWSTYLE, ACDBSECTIONVIEWSTYLE)
  STABLE_CLASS    (ACTION, SORTENTSTABLE)
  STABLE_CLASS    (ACTION, SPATIAL_FILTER)
  STABLE_CLASS    (ACTION, SUN)
  STABLE_CLASS_DXF(ACTION, TABLE, ACAD_TABLE) /* ent, r2010+ needs subclassing */
  STABLE_CLASS    (ACTION, TABLEGEOMETRY)
  STABLE_CLASS    (ACTION, TABLESTYLE)
  STABLE_CLASS    (ACTION, VBA_PROJECT)
  STABLE_CLASS    (ACTION, VISUALSTYLE)
  STABLE_CLASS    (ACTION, WIPEOUT)   /* ent, stable but causes acad redraw to crash (GH #244) */
  STABLE_CLASS    (ACTION, WIPEOUTVARIABLES)
  STABLE_CLASS    (ACTION, XRECORD)

  // almost stable. with DXF in/out
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ARCALIGNEDTEXT)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, LARGE_RADIAL_DIMENSION) /* ent */
  // the class dxfname may be TABLE, but AutoCAD writes the objects as TABLECONTENT
  UNSTABLE_CLASS_CPP_ALLOW_DXF (ACTION, TABLECONTENT, TABLECONTENT, AcDbTableContent)
  //UNSTABLE_CLASS_ALLOW_DXF (ACTION, TABLECONTENT)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, HELIX) /* ent, with DXF in/out */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, EXTRUDEDSURFACE) /* ent, with DXF in/out */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, REVOLVEDSURFACE) /* ent, with DXF in/out */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, NURBSURFACE)     /* ent, with DXF in/out */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, LOFTEDSURFACE)   /* ent, with DXF in/out */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, SWEPTSURFACE)    /* ent, with DXF in/out */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, PLANESURFACE)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, SURFACE) /* ent, a plain AcDbSurface */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, SPATIAL_INDEX)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_BREP_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_CHAMFER_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_LOFT_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_PYRAMID_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_SUBENT_MATERIAL_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_REVOLVE_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACSH_SWEEP_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BREAKDATA)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BREAKPOINTREF)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKLINEARPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKROTATIONPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKVISIBILITYPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKSTRETCHACTION)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, SECTION_SETTINGS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, RENDERSETTINGS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, RENDERENTRY)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKALIGNEDCONSTRAINTPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKANGULARCONSTRAINTPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKDIAMETRICCONSTRAINTPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKLINEARCONSTRAINTPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKRADIALCONSTRAINTPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKUSERPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, DBCOLOR)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, DATALINK)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, LAYOUTPRINTCONFIG) /* ent. CSD_APP, probably a mistake as ent */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, LIGHTLIST)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, GROUND_PLANE_BACKGROUND)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, GRADIENT_BACKGROUND)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, IMAGE_BACKGROUND)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, SOLID_BACKGROUND)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, IBL_BACKGROUND, RAPIDRTRENDERENVIRONMENT)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, MLEADEROBJECTCONTEXTDATA, ACDB_MLEADEROBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, MTEXTATTRIBUTEOBJECTCONTEXTDATA, ACDB_MTEXTATTRIBUTEOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, FCFOBJECTCONTEXTDATA, ACDB_FCFOBJECTCONTEXTDATA_CLASS)

  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCEXTRUDEDSURFACEACTIONBODY, ACDBASSOCEXTRUDEDSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCLOFTEDSURFACEACTIONBODY, ACDBASSOCLOFTEDSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCREVOLVEDSURFACEACTIONBODY, ACDBASSOCREVOLVEDSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCBLENDSURFACEACTIONBODY, ACDBASSOCBLENDSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCEXTENDSURFACEACTIONBODY, ACDBASSOCEXTENDSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCFILLETSURFACEACTIONBODY, ACDBASSOCFILLETSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCNETWORKSURFACEACTIONBODY, ACDBASSOCNETWORKSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCOFFSETSURFACEACTIONBODY, ACDBASSOCOFFSETSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCPATCHSURFACEACTIONBODY, ACDBASSOCPATCHSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCTRIMSURFACEACTIONBODY, ACDBASSOCTRIMSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCPATHACTIONPARAM, ACDBASSOCPATHACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCALIGNEDDIMACTIONBODY, ACDBASSOCALIGNEDDIMACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOC3POINTANGULARDIMACTIONBODY, ACDBASSOC3POINTANGULARDIMACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCARRAYACTIONBODY, ACDBASSOCARRAYACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCMLEADERACTIONBODY, ACDBASSOCMLEADERACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCORDINATEDIMACTIONBODY, ACDBASSOCORDINATEDIMACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCROTATEDDIMACTIONBODY, ACDBASSOCROTATEDDIMACTIONBODY)
  // by cppname: ODA registers it with the dxfname
  // ACDbAssocRestoreEntityStateActionBody
  UNSTABLE_CLASS_CPP_ALLOW_DXF (ACTION, ASSOCRESTOREENTITYSTATEACTIONBODY, ACDBASSOCRESTOREENTITYSTATEACTIONBODY, AcDbAssocRestoreEntityStateActionBody)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCSWEPTSURFACEACTIONBODY, ACDBASSOCSWEPTSURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCEDGEACTIONPARAM, ACDBASSOCEDGEACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCACTIONPARAM, ACDBASSOCACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCCOMPOUNDACTIONPARAM, ACDBASSOCCOMPOUNDACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCFACEACTIONPARAM, ACDBASSOCFACEACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCOBJECTACTIONPARAM, ACDBASSOCOBJECTACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCVERTEXACTIONPARAM, ACDBASSOCVERTEXACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCOSNAPPOINTREFACTIONPARAM, ACDBASSOCOSNAPPOINTREFACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCPOINTREFACTIONPARAM, ACDBASSOCPOINTREFACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCASMBODYACTIONPARAM, ACDBASSOCASMBODYACTIONPARAM)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCARRAYMODIFYPARAMETERS, ACDBASSOCARRAYMODIFYPARAMETERS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCARRAYPATHPARAMETERS, ACDBASSOCARRAYPATHPARAMETERS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCARRAYPOLARPARAMETERS, ACDBASSOCARRAYPOLARPARAMETERS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCARRAYRECTANGULARPARAMETERS, ACDBASSOCARRAYRECTANGULARPARAMETERS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCPERSSUBENTMANAGER, ACDBASSOCPERSSUBENTMANAGER)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCPLANESURFACEACTIONBODY, ACDBASSOCPLANESURFACEACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUD, POINTCLOUD)	/* ent */
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUD, ACDBPOINTCLOUD)	/* ent */
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDEX, POINTCLOUDEX)	/* ent */
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDEX, ACDBPOINTCLOUDEX)	/* ent */
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEF, POINTCLOUDDEF)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEF, ACDBPOINTCLOUDDEF)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEFEX, POINTCLOUDDEFEX)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEFEX, ACDBPOINTCLOUDDEFEX)
  // as registered
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEFEX, ACDBPOINTCLOUDDEF_EX)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEF_REACTOR, POINTCLOUDDEF_REACTOR)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEF_REACTOR, ACDBPOINTCLOUDDEF_REACTOR)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEF_REACTOR_EX, POINTCLOUDDEF_REACTOR_EX)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDDEF_REACTOR_EX, ACDBPOINTCLOUDDEF_REACTOR_EX)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDCOLORMAP, POINTCLOUDCOLORMAP)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTCLOUDCOLORMAP, ACDBPOINTCLOUDCOLORMAP)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, PROXY_OBJECT, ACAD_PROXY_OBJECT)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, DYNAMICBLOCKPROXYNODE, ACDB_DYNAMICBLOCKPROXYNODE)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKXYPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKPOLARPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKPOLARGRIP)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKARRAYACTION)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKPOINTPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKXYGRIP)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKLOOKUPPARAMETER)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKLOOKUPACTION)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKPOLARSTRETCHACTION)

  // unstable/undertested.
  // not enough coverage, but assumed mostly ok. field names may change.
  // OBJECT_PTR has no fields in the DXF, as ODA. PARTIAL_VIEWING_INDEX has
  // no DXF form, out_dxf writes it as a proxy, as ODA.
  UNSTABLE_CLASS_ALLOW_DXF     (ACTION, OBJECT_PTR)
  UNSTABLE_CLASS_CPP_ALLOW_DXF (ACTION, OBJECT_PTR, OBJECT_PTR, CAseDLPNTableRecord)
  //UNSTABLE_CLASS     (ACTION, PARTIAL_VIEWING_FILTER)
  UNSTABLE_CLASS     (ACTION, PARTIAL_VIEWING_INDEX)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCBOOLOPERACTIONBODY, ACDBASSOCBOOLOPERACTIONBODY)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCCLONEANDPOSITIONENTITYACTIONBODY, ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCCOORDSYSTEMACTIONPARAM, ACDBASSOCCOORDSYSTEMACTIONPARAM)
  // sic: the DXF name misses the D of SOLID
  UNSTABLE_CLASS_DXF (ACTION, ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY, ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCINVENTORPERSSUBENTIDMANAGER, ACDBASSOCINVENTORPERSSUBENTIDMANAGER)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCPOSITIONENTITYACTIONBODY, ACDBASSOCPOSITIONENTITYACTIONBODY)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCTRIMMINGBODYACTIONPARAM, ACDBASSOCTRIMMINGBODYACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCTRIMMINGPATHACTIONPARAM, ACDBASSOCTRIMMINGPATHACTIONPARAM)
  // registered as AcDbGeoMapDef
  UNSTABLE_CLASS_DXF (ACTION, GEOMAPDEF, AcDbGeoMapDef)
  UNSTABLE_CLASS_DXF (ACTION, GEOMAPDEF, ACDBGEOMAPDEF)
  UNSTABLE_CLASS_DXF (ACTION, IDWSTREAM, ACDBIDWSTREAM)
  UNSTABLE_CLASS_DXF (ACTION, IDWVERSION, ACDBIDWVERSION)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, GEOPOSITIONMARKER, POSITIONMARKER) /* ent */
  // by cppname: ODA registers it with the dxfname AcDbNavisworksModelDef
  UNSTABLE_CLASS_CPP_ALLOW_DXF (ACTION, NAVISWORKSMODELDEF, ACDBNAVISWORKSMODELDEF, AcDbNavisworksModelDef)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, MPOLYGON) /* ent, hatch-like */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, RTEXT) /* ent expresstools */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKPROPERTIESTABLEGRIP)
  // the empty block editor shells, without fields
  UNSTABLE_CLASS     (ACTION, ALIGNMENTPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, BASEPOINTPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, FLIPPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, LINEARPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, POINTPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, ROTATIONPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, VISIBILITYPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, FLIPGRIPENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, LINEARGRIPENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, POLARGRIPENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, ROTATIONGRIPENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, VISIBILITYGRIPENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, XYGRIPENTITY) /* ent */
  UNSTABLE_CLASS     (ACTION, XYPARAMETERENTITY) /* ent */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, BLOCKPROPERTIESTABLE)
  // by cppname, with the dxfname "Coordination Model" of AutoCAD and ODA
  UNSTABLE_CLASS_CPP_ALLOW_DXF (ACTION, NAVISWORKSMODEL, Coordination Model, AcDbNavisworksModel) /* ent */
  // AutoCAD Mechanical, no DXF form (AutoCAD and ODA write proxies)
  UNSTABLE_CLASS      (ACTION, ACMECOMMANDHISTORY)
  UNSTABLE_CLASS      (ACTION, ACMESCOPE)
  UNSTABLE_CLASS      (ACTION, ACMESTATEMGR)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, CURVEPATH, ACDBCURVEPATH)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, MOTIONPATH, ACDBMOTIONPATH)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, POINTPATH, ACDBPOINTPATH)
  // registered with the mixed-case class name as dxfname
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, CENTERMARKACTIONBODY, AcDbCenterMarkActionBody)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, CENTERLINEACTIONBODY, AcDbCenterLineActionBody)

  // coverage exists, but broken and being worked on. needs -DDEBUG_CLASSES. See also
  // examples/unknown with all the unknown blobs of these.
  // PROXY_ENTITY has a fixed type
  // DXF output skipped, but some INDXF are done.
  DEBUGGING_CLASS     (ACTION, SUNSTUDY)          // almost

  DEBUGGING_CLASS     (ACTION, GEOMAPIMAGE)  // LiveMap image overlay
  // layout from acdb23.dll, but ODA drops it (its dxfInFields is a stub)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCARRAYMODIFYACTIONBODY, ACDBASSOCARRAYMODIFYACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCEDGECHAMFERACTIONBODY, ACDbAssocEDGECHAMFERACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCEDGEFILLETACTIONBODY, ASSOCEDGEFILLETACTIONBODY)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ASSOCVIEWREPACTIONBODY, ACDBASSOCVIEWREPACTIONBODY)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWREPACTIONPARAM, ACDBASSOCVIEWREPACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWBORDERACTIONPARAM, ACDBASSOCVIEWBORDERACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWSYMBOLACTIONPARAM, ACDBASSOCVIEWSYMBOLACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWSTYLEACTIONPARAM, ACDBASSOCVIEWSTYLEACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWLABELACTIONPARAM, ACDBASSOCVIEWLABELACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWREPHATCHACTIONPARAM, ACDBASSOCVIEWREPHATCHACTIONPARAM)
  UNSTABLE_CLASS_DXF (ACTION, ASSOCVIEWREPHATCHMANAGER, ACDBASSOCVIEWREPHATCHMANAGER)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCBALLOONACTIONBODY, ACDBASSOCBALLOONACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCFDMLEADERACTIONBODY, ACDBASSOCFDMLEADERACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCBENDIDACTIONBODY, ACDBASSOCBENDIDACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCBENDNODEACTIONBODY, ACDBASSOCBENDNODEACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCREFTABLEACTIONBODY, ACDBASSOCREFTABLEACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCBENDTABLEACTIONBODY, ACDBASSOCBENDTABLEACTIONBODY)
  DEBUGGING_CLASS_DXF (ACTION, ASSOCPARTSLISTACTIONBODY, ACDBASSOCPARTSLISTACTIONBODY)
  UNSTABLE_CLASS_DXF (ACTION, SYNERGYMAPPINGS, ACDBSYNERGYMAPPINGS)
  UNSTABLE_CLASS_DXF (ACTION, NOTETEMPLATEDATA, ACDBNOTETEMPLATEDATA)
  UNSTABLE_CLASS_DXF (ACTION, REDIRECTIONSSTREAM, ACDBREDIRECTIONSSTREAM)
  UNSTABLE_CLASS_DXF (ACTION, REFERENCEDATA, ACDBREFERENCEDATA)
  UNSTABLE_CLASS_DXF (ACTION, FUSIONBULLETIN, ACDBFUSIONBULLETIN)
  UNSTABLE_CLASS_DXF (ACTION, SYNERGYBULLETIN, ACDBSYNERGYBULLETIN)
  DEBUGGING_CLASS     (ACTION, CONTEXTDATAMANAGER)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ANNOTSCALEOBJECTCONTEXTDATA, ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ANGDIMOBJECTCONTEXTDATA, ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, DMDIMOBJECTCONTEXTDATA, ACDB_DMDIMOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, ORDDIMOBJECTCONTEXTDATA, ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, RADIMOBJECTCONTEXTDATA, ACDB_RADIMOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS_DXF_ALLOW_DXF (ACTION, RADIMLGOBJECTCONTEXTDATA, ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS)
  UNSTABLE_CLASS     (ACTION, ACSH_SUBENT_COLOR_CLASS)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, CSACDOCUMENTOPTIONS)
  UNSTABLE_CLASS     (ACTION, LSDEFINITION)
  UNSTABLE_CLASS     (ACTION, LSCOMPOUNDCOMPONENT)
  UNSTABLE_CLASS     (ACTION, LSSTROKEPATTERNCOMPONENT)
  UNSTABLE_CLASS     (ACTION, LSINTERNALCOMPONENT)
  UNSTABLE_CLASS     (ACTION, LSPOINTCOMPONENT)
  UNSTABLE_CLASS     (ACTION, LSSYMBOLCOMPONENT)
  DEBUGGING_CLASS_DXF (ACTION, SMARTCENTERACTIONBODYBASE, AcDbSmartCenterActionBodyBase)
  DEBUGGING_CLASS_DXF (ACTION, SMARTCENTERACTIONBODY, AcDbSmartCenterActionBody)
  DEBUGGING_CLASS_DXF (ACTION, CENTERMARKPATTERNACTIONBODY, AcDbCenterMarkPatternActionBody)
  DEBUGGING_CLASS_DXF (ACTION, EDGEEXTENSIONACTIONBODY, AcDbEdgeExtensionActionBody)
  UNSTABLE_CLASS_IF (CLASS_CPPNAME_EQ ("AcDbViewBorder"), DEBUGGING_DXF, ACTION, DRAWINGVIEW, DRAWINGVIEW)
  UNSTABLE_CLASS_IF (CLASS_CPPNAME_EQ ("AcDbViewRepModelSpaceViewSelSet"), DEBUGGING_DXF, ACTION, SYMODELSPACEVIEWSELSET, ACDBSYMODELSPACEVIEWSELSET)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPCUTDEFINITION, ACDBVIEWREPCUTDEFINITION)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPDETAILDEFINITION, ACDBVIEWREPDETAILDEFINITION)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPFUSIONSOURCE, ACDBVIEWREPFUSIONSOURCE)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPIMAGE, ACDBVIEWREPIMAGE)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPINVENTORSOURCE, ACDBVIEWREPINVENTORSOURCE)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPMODELPLANEDEF, ACDBVIEWREPMODELPLANEDEF)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPMODELSPACESOURCE, ACDBVIEWREPMODELSPACESOURCE)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPORIENTATION, ACDBVIEWREPORIENTATION)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPORIENTATIONDEF, ACDBVIEWREPORIENTATIONDEF)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPPROJECTIONDEF, ACDBVIEWREPPROJECTIONDEF)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPSECTIONDEFINITION, ACDBVIEWREPSECTIONDEFINITION)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPSOURCE, ACDBVIEWREPSOURCE)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPSOURCEMGR, ACDBVIEWREPSOURCEMGR)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPSTANDARD, ACDBVIEWREPSTANDARD)
  DEBUGGING_CLASS_DXF (ACTION, VIEWREP, ACDBVIEWREP)
  UNSTABLE_CLASS_DXF (ACTION, VIEWREPBLOCKREFERENCE, ACDBVIEWREPBLOCKREFERENCE) /* ent, an INSERT */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, SECTIONLINE) /* ent, AcDbSectionSymbol */
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, DETAILBOUNDARY) /* ent, AcDbDetailSymbol */
  DEBUGGING_CLASS_DXF (ACTION, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER, ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER) /* ent */
  DEBUGGING_CLASS_DXF (ACTION, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER, ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER) /* ent */
  DEBUGGING_CLASS_DXF (ACTION, ASSOCEXTERNALPERSSUBENTIDHOLDER, ACDBASSOCEXTERNALPERSSUBENTIDHOLDER) /* ent */
  DEBUGGING_CLASS     (ACTION, TVDEVICEPROPERTIES)

  // unimplemented, passed through. coverage exists mostly, but documentation not.
  // DXF output skipped
  UNHANDLED_CLASS     (ACTION, PROXY_LWPOLYLINE) 		/* ent */
  AM_UNSTABLE_CLASS   (ACTION, ACDMBODYINSTANCEDATA)
  AM_UNSTABLE_CLASS   (ACTION, ACDMDISPLAYATTRIBS)
  AM_UNSTABLE_CLASS   (ACTION, ACDMPARTVIEWDATA)
  AM_CLASS            (ACTION, ACDMVIEWGEOM)
  AM_CLASS            (ACTION, ACDMVWEDARC)
  AM_CLASS            (ACTION, ACDMVWEDCIRC)
  AM_CLASS            (ACTION, ACDMVWEDELLIPSE)
  AM_CLASS            (ACTION, ACDMVWEDLINE)
  AM_CLASS            (ACTION, ACDMVWEDSPLINE)
  UNHANDLED_CLASS     (ACTION, ACDSRECORD)
  UNHANDLED_CLASS     (ACTION, ACDSSCHEMA)
  UNHANDLED_CLASS     (ACTION, NPOCOLLECTION)
  UNHANDLED_CLASS_DXF (ACTION, XREFPANELOBJECT, EXACXREFPANELOBJECT)
  UNHANDLED_CLASS     (ACTION, FLIPACTIONENTITY) // AcDbBlockFlipActionEntity
  UNHANDLED_CLASS     (ACTION, MOVEACTIONENTITY)
  UNHANDLED_CLASS     (ACTION, ROTATEACTIONENTITY)
  UNHANDLED_CLASS     (ACTION, SCALEACTIONENTITY)
  UNHANDLED_CLASS     (ACTION, STRETCHACTIONENTITY)

/* Missing DXF names:
ACAD_PROXY_ENTITY
ACAD_PROXY_OBJECT
ARRAY
ATTBLOCKREF
ATTDYNBLOCKREF
BLOCKREF
DYNBLOCKREF
XREF
CENTERMARK
CENTERLINE

// Declared are these DXF names, but not yet added:
ACAD_PROXY_OBJECT_WRAPPER
*/

  UNHANDLED_CLASS     (ACTION, ABSHDRAWINGSETTINGS)
  UNHANDLED_CLASS     (ACTION, ACAECUSTOBJ)
  UNHANDLED_CLASS     (ACTION, ACAEEEMGROBJ)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCOMP)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCOMPDEF)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCOMPDEFMGR)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCOMPENT)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCOMPENTCLONE)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCONTEXT)
  AM_UNSTABLE_CLASS   (ACTION, ACAMCONTEXTMODELER)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGBOMSTANDARDANSI, ACMBOMSTANDARDANSI, AcmBOMStdANSI)
  AM_CLASS_CPP_DXF    (ACTION, ACAMGBOMSTANDARDBSI, ACMBOMSTANDARDBSI, AcmBOMStdBSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGBOMSTANDARDCSN, ACMBOMSTANDARDCSN, AcmBOMStdCSN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGBOMSTANDARDDIN, ACMBOMSTANDARDDIN, AcmBOMStdDIN)
  AM_CLASS_CPP_DXF    (ACTION, ACAMGBOMSTANDARDGB, ACMBOMSTANDARDGB, AcmBOMStdGB)
  AM_CLASS_CPP_DXF    (ACTION, ACAMGBOMSTANDARDGOST, ACMBOMSTANDARDGOST, AcmBOMStdGOST)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGBOMSTANDARDISO, ACMBOMSTANDARDISO, AcmBOMStdISO)
  AM_CLASS_CPP_DXF    (ACTION, ACAMGBOMSTANDARDJIS, ACMBOMSTANDARDJIS, AcmBOMStdJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGDIMSTD)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGFILTERDAT)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGFILTEREDHOLECHART)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGHOLECHARTCOMPLETETABLE)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGHOLECHARTORIGIN)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGHOLECHARTOVERVIEWTABLE)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGHOLECHARTPOINT)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDANSI, ACAMGHOLECHARTSTDANSI, AcAmgHoleChartStdANSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDBSI, ACAMGHOLECHARTSTDBSI, AcAmgHoleChartStdBSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDCSN, ACAMGHOLECHARTSTDCSN, AcAmgHoleChartStdCSN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDDIN, ACAMGHOLECHARTSTDDIN, AcAmgHoleChartStdDIN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDGB, ACAMGHOLECHARTSTDGB, AcAmgHoleChartStdGB)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDGOST, ACAMGHOLECHARTSTDGOST, AcAmgHoleChartStdGOST)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDISO, ACAMGHOLECHARTSTDISO, AcAmgHoleChartStdISO)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACAMGHOLECHARTSTANDARDJIS, ACAMGHOLECHARTSTDJIS, AcAmgHoleChartStdJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGLAYSTD)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGRCOMPDEF)
  UNHANDLED_CLASS     (ACTION, ACAMGRCOMPDEFSET)
  AM_UNSTABLE_CLASS   (ACTION, ACAMGTITLESTD)
  UNHANDLED_CLASS     (ACTION, ACAMMVDBACKUPOBJECT)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACAMPROJECT)
  AM_UNSTABLE_CLASS   (ACTION, ACAMSHAFTCOMPDEF)
  AM_UNSTABLE_CLASS   (ACTION, ACAMSTDPCOMPDEF)
  UNHANDLED_CLASS     (ACTION, ACAMWBLOCKTEMPENTS)
  UNHANDLED_CLASS     (ACTION, ACARRAYJIGENTITY)
  AM_UNSTABLE_CLASS   (ACTION, ACCMCONTEXT)
  AM_UNSTABLE_CLASS   (ACTION, ACDBCIRCARCRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBCYLINDERRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBDATTGTRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBDIMENSIONRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBELLIPSERES)
  UNHANDLED_CLASS     (ACTION, ACDBENTITYCACHE)
  AM_UNSTABLE_CLASS   (ACTION, ACDBFCFRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBLINERES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBNURBCURVERES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBOPPOLYLINERES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBPOINTRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBPOLYLINERES)
  AM_CLASS            (ACTION, ACDBRESOBJECT)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSOLCIRCARCRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSOLELLIPEDGERES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSOLLINEDGRES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSOLPLANERES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSOLSPLINEEDGERES)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSTDPARTRES_ARC)
  AM_UNSTABLE_CLASS   (ACTION, ACDBSTDPARTRES_LINE)
  UNHANDLED_CLASS     (ACTION, ACDB_HATCHSCALECONTEXTDATA_CLASS)
  UNHANDLED_CLASS     (ACTION, ACDB_HATCHVIEWCONTEXTDATA_CLASS)
  UNHANDLED_CLASS     (ACTION, ACDB_PROXY_ENTITY_DATA)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACGREFACADMASTER)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACGREFMASTER)
  ACID_CLASS          (ACTION, ACIDCOMPLEXENTITY)
  ACID_CLASS          (ACTION, ACIDINTERNALVERSION)
  ACID_CLASS          (ACTION, ACIDMAPPINGS)
  ACID_CLASS          (ACTION, ACIDOBJECTTONOTIFY)
  ACID_CLASS_ALLOW_DXF (ACTION, ACIDSTREAM) /* the only one with DXF groups */
  ACID_CLASS          (ACTION, ACIDVERSION)
  ACID_CLASS          (ACTION, ACIDVIEWARC) /* ent */
  ACID_CLASS          (ACTION, ACIDVIEWCIRCLE) /* ent */
  ACID_CLASS          (ACTION, ACIDVIEWELLIPSE) /* ent */
  ACID_CLASS          (ACTION, ACIDVIEWLINE) /* ent */
  ACID_CLASS          (ACTION, ACIDVIEWSPLINE) /* ent */
  AM_UNSTABLE_CLASS   (ACTION, ACIMDBLSTATICVAR)
  AM_UNSTABLE_CLASS   (ACTION, ACIMINTSTATICVAR)
  AM_UNSTABLE_CLASS   (ACTION, ACIMINTSYSVAR)
  AM_UNSTABLE_CLASS   (ACTION, ACIMREALSYSVAR)
  AM_UNSTABLE_CLASS   (ACTION, ACIMSTATICVAR)
  AM_UNSTABLE_CLASS   (ACTION, ACIMSTRSTATICVAR)
  AM_UNSTABLE_CLASS   (ACTION, ACIMSTRSYSVAR)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACIMSYSVARMAN)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMANOOTATIONVIEWSTANDARDJIS)
  UNHANDLED_CLASS     (ACTION, ACMAPLEGENDDBOBJECT)
  UNHANDLED_CLASS     (ACTION, ACMAPLEGENDITEMDBOBJECT)
  UNHANDLED_CLASS     (ACTION, ACMAPMAPVIEWPORTDBOBJECT)
  UNHANDLED_CLASS     (ACTION, ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMBALLOON)
  AM_UNSTABLE_CLASS   (ACTION, ACMBOM)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMBOMROW)
  AM_UNSTABLE_CLASS   (ACTION, ACMBOMROWSTRUCT)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMCENTERLINESTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATADICTIONARY)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATAENTRY)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMDATAENTRYBLOCK)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATAENTRYPART)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMID)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDBSI2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDCSN2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDDIN2008)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDISO2012)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMSTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMDATUMTARGET)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDCSN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMDETAILSTANDARDCUSTOM, ACMDETAILTANDARDCUSTOM, AmdtDetailSymStdCustom)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMDETAILSTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMDIMBREAKPERSREACTOR)
  AM_UNSTABLE_CLASS   (ACTION, ACMEDGRAPH)
  AM_UNSTABLE_CLASS   (ACTION, ACMEDGRNODE)
  UNHANDLED_CLASS     (ACTION, ACMEDRAWINGMAN)
  UNHANDLED_CLASS     (ACTION, ACMEVIEW)
  UNHANDLED_CLASS     (ACTION, ACME_DATABASE)
  UNHANDLED_CLASS     (ACTION, ACME_DOCUMENT)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFRAME)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDANSI82)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDBSI2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDCSN2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDDIN2008)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDGB2008)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDISO2004)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDISO2012)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMFCFSTANDARDJIS98)
  AM_UNSTABLE_CLASS   (ACTION, ACMFEATID)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDANSI82)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDBSI2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDCSN2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDDIN2008)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDDIN2012)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDGB2008)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDISO2004)
  AM_UNSTABLE_CLASS   (ACTION, ACMIDSTANDARDISO2012)
  AM_CLASS_CPP_DXF    (ACTION, ACMIDSTDJIS, ACMIDSTANDARDJIS, AcmIdStdJIS)
  AM_CLASS            (ACTION, ACMIDSTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMJOINT)
  AM_UNSTABLE_CLASS   (ACTION, ACMJOINTSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMMARKSTAMPSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMNOTESTANDARDJIS)
  AM_CLASS            (ACTION, ACMPARAMPROPMGR)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMPARTLIST)
  AM_UNSTABLE_CLASS   (ACTION, ACMPARTREF)
  UNHANDLED_CLASS     (ACTION, ACMPICKOBJ)
  AM_CLASS            (ACTION, ACMPPTEMPLATEMGR)
  AM_CLASS            (ACTION, ACMPPVIEWDATAFILER)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDANSI, ACMSECTIONSTANDARDANSI, AmdtSectionSymStdANSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDBSI, ACMSECTIONSTANDARDBSI, AmdtSectionSymStdBSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDBSI2001, ACMSECTIONSTANDARDBSI2001, AmdtSectionSymStdBSI2001)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDCSN, ACMSECTIONSTANDARDCSN, AmdtSectionSymStdCSN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDCSN2002, ACMSECTIONSTANDARDCSN2002, AmdtSectionSymStdCSN2002)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDCUSTOM, ACMSECTIONSTANDARDCUSTOM, AmdtSectionSymStdCustom)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDDIN, ACMSECTIONSTANDARDDIN, AmdtSectionSymStdDIN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDGB, ACMSECTIONSTANDARDGB, AmdtSectionSymStdGB)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDGB1998, ACMSECTIONSTANDARDGB1998, AmdtSectionSymStdGB1998)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDGOST, ACMSECTIONSTANDARDGOST, AmdtSectionSymStdGOST)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDISO, ACMSECTIONSTANDARDISO, AmdtSectionSymStdISO)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDISO2001, ACMSECTIONSTANDARDISO2001, AmdtSectionSymStdISO2001)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSECTIONSYMSTANDARDJIS, ACMSECTIONSTANDARDJIS, AmdtSectionSymStdJIS)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMSTANDARDBSI)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMSTANDARDCSN)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMSTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMSTANDARDGOST)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMSTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMSURFSTANDARDGB2006)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, ACMSURFSYM)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDANSI, ACMSURFSTANDARDANSI, AcmSurfTextStdANSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDBSI, ACMSURFSTANDARDBSI, AcmSurfTextStdBSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDBSI2002, ACMSURFSTANDARDBSI2002, AcmSurfTextStdBSI2002)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDCSN, ACMSURFSTANDARDCSN, AcmSurfTextStdCSN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDDIN, ACMSURFSTANDARDDIN, AcmSurfTextStdDIN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDDIN2002, ACMSURFSTANDARDDIN2002, AcmSurfTextStdDIN2002)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDGB, ACMSURFSTANDARDGB, AcmSurfTextStdGB)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDGOST, ACMSURFSTANDARDGOST, AcmSurfTextStdGOST)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDGOST2002, ACMSURFSTANDARDGOST2002, AcmSurfTextStdGOST2002)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDISO, ACMSURFSTANDARDISO, AcmSurfTextStdISO)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDISO2002, ACMSURFSTANDARDISO2002, AcmSurfTextStdISO2002)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDJIS, ACMSURFSTANDARDJIS, AcmSurfTextStdJIS)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMSURFTEXTSTANDARDJIS2003, ACMSURFSTANDARDJIS2003, AcmSurfTextStdJIS2003)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDGB)
  AM_CLASS            (ACTION, ACMTAPERSTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMTAPERSYM)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDANSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDBSI)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDCSN)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, ACMTHREADLINESTANDARDJIS)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDANSI, ACMWELDSTANDARDANSI, AcmWeldingStdANSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDBSI, ACMWELDSTANDARDBSI, AcmWeldingStdBSI)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDCSN, ACMWELDSTANDARDCSN, AcmWeldingStdCSN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDDIN, ACMWELDSTANDARDDIN, AcmWeldingStdDIN)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDGB, ACMWELDSTANDARDGB, AcmWeldingStdGB)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDGOST, ACMWELDSTANDARDGOST, AcmWeldingStdGOST)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDISO, ACMWELDSTANDARDISO, AcmWeldingStdISO)
  AM_UNSTABLE_CLASS_CPP_DXF (ACTION, ACMWELDINGSTANDARDJIS, ACMWELDSTANDARDJIS, AcmWeldingStdJIS)
  AM_UNSTABLE_CLASS   (ACTION, ACMWELDSTANDARDDIN2014)
  AM_UNSTABLE_CLASS   (ACTION, ACMWELDSTANDARDISO2013)
  AM_UNSTABLE_CLASS   (ACTION, ACMWELDSTANDARDISO2019)
  AM_UNSTABLE_CLASS   (ACTION, ACMWELDSTANDARDJIS2016)
  AM_UNSTABLE_CLASS   (ACTION, ACMWELDSYM)
  AM_UNSTABLE_CLASS   (ACTION, ACRFATTGENMGR)
  AM_UNSTABLE_CLASS   (ACTION, ACRFINSADJ)
  AM_UNSTABLE_CLASS   (ACTION, ACRFINSADJUSTERMGR)
  AM_UNSTABLE_CLASS   (ACTION, ACRFMCADAPIATTHOLDER)
  AM_UNSTABLE_CLASS   (ACTION, ACRFOBJATTMGR)
  AM_UNSTABLE_CLASS   (ACTION, ACRFVPORTINSADJ)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_2D_XREF_MGR)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_BASIC_VIEW)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_BASIC_VIEW_DEF)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_COMPLEX_HIDE_SITUATION)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_COMP_VIEW_DEF)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_COMP_VIEW_INST)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_DETAIL_VIEW)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_DETAIL_VIEW_DEF)
  UNHANDLED_CLASS     (ACTION, AC_AM_DIRTY_NODES)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_HIDE_SITUATION)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_MAPPER_CACHE)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_MASTER_VIEW_DEF)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_MVD_DEP_MGR)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_OVERRIDE_FILTER)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_PROPS_OVERRIDE)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_SHAFT_HIDE_SITUATION)
  AM_UNSTABLE_CLASS   (ACTION, AC_AM_STDP_VIEW_DEF)
  UNHANDLED_CLASS     (ACTION, AC_AM_TRANSFORM_GHOST)
  UNHANDLED_CLASS     (ACTION, ADAPPL)
  AECC_CLASS          (ACTION, AECCU_COL_BLOCK)
  AECC_CLASS          (ACTION, AECCU_COL_CONNECTOR)
  AECC_CLASS          (ACTION, AECCU_COL_CON_COINCIDENT)
  AECC_CLASS          (ACTION, AECCU_COL_CON_CONCENTRIC)
  AECC_CLASS          (ACTION, AECCU_COL_CON_EQUAL_DISTANCE)
  AECC_CLASS          (ACTION, AECCU_COL_CON_EQUAL_RADIUS)
  AECC_CLASS          (ACTION, AECCU_COL_CON_MIDPOINT)
  AECC_CLASS          (ACTION, AECCU_COL_CON_NORMAL)
  AECC_CLASS          (ACTION, AECCU_COL_CON_PARALLEL)
  AECC_CLASS          (ACTION, AECCU_COL_CON_PERPENDICULAR)
  AECC_CLASS          (ACTION, AECCU_COL_CON_SYMMETRIC)
  AECC_CLASS          (ACTION, AECCU_COL_CON_TANGENT)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_ANGLE)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_DIAMETER)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_DISTANCE)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_LENGTH)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_MAJOR_RADIUS)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_MINOR_RADIUS)
  AECC_CLASS          (ACTION, AECCU_COL_DIM_RADIUS)
  AECC_CLASS          (ACTION, AECCU_COL_GEOMETRY_CIRCARC2D)
  AECC_CLASS          (ACTION, AECCU_COL_GEOMETRY_ELLIPARC2D)
  AECC_CLASS          (ACTION, AECCU_COL_GEOMETRY_LINE2D)
  AECC_CLASS          (ACTION, AECCU_COL_GEOMETRY_POINT2D)
  AECC_CLASS          (ACTION, AECCU_COL_LAYOUTDATA)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_ADD)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_CUTPLANE)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_EXTRUSION)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_GROUP)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_PATH)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_SUBTRACT)
  AECC_CLASS          (ACTION, AECCU_COL_MODIFIER_TRANSITION)
  AECC_CLASS          (ACTION, AECCU_COL_PROFILE)
  AECC_CLASS          (ACTION, AECCU_COL_PROFILE_REL)
  AECC_CLASS          (ACTION, AECCU_COL_WORKPLANE)
  AECC_CLASS          (ACTION, AECCU_COL_WORKPLANE_REF)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_CANT_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_CURVE_LABEL)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_ALIGNMENT_DESIGNSPEED_LABELING, AECC_ALIGNMENT_DESIGNSPEED_LABEL_GROUP, AeccDbAlignmentDesignSpeedLabeling)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ALIGNMENT_DESIGN_CHECK_SET)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_ALIGNMENT_GEOMPOINT_LABELING, AECC_ALIGNMENT_GEOMPOINT_LABEL_GROUP, AeccDbAlignmentGeomPointLabeling)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_INDEXED_PI_LABEL)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ALIGNMENT_LABEL_SET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ALIGNMENT_LABEL_SET_EXT)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_ALIGNMENT_MINOR_STATION_LABELING, AECC_ALIGNMENT_MINOR_STATION_LABEL_GROUP, AeccDbAlignmentMinorStationLabeling)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ALIGNMENT_PARCEL_NODE)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_PI_LABEL)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_PI_LABELING)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_SPIRAL_LABEL)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_ALIGNMENT_STAEQU_LABELING, AECC_ALIGNMENT_STAEQU_LABEL_GROUP, AeccDbAlignmentStaEquLabeling)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_ALIGNMENT_STATION_LABELING, AECC_ALIGNMENT_STATION_LABEL_GROUP, AeccDbAlignmentStationLabeling)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ALIGNMENT_STYLE)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_TABLE)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_TANGENT_LABEL)
  AECC_CLASS          (ACTION, AECC_ALIGNMENT_VAGEOMPOINT_LABELING)
  AECC_CLASS          (ACTION, AECC_ANNOTATION)
  AECC_CLASS          (ACTION, AECC_APPURTENANCE)
  AECC_CLASS          (ACTION, AECC_APPURTENANCE_LABEL)
  AECC_CLASS          (ACTION, AECC_APPURTENANCE_PROFILE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_APPURTENANCE_STYLE)
  AECC_CLASS          (ACTION, AECC_ASSEMBLY)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ASSEMBLY_STYLE)
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, AECC_ASSOC_ACTION) // in the core
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, AECC_ASSOC_DEPENDENCY) // in the core
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, AECC_ASSOC_DEPENDENCY_BODY) // in the core
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, AECC_ASSOC_INTERSECTION_ACTION_BODY) // in the core
  UNSTABLE_CLASS_ALLOW_DXF (ACTION, AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY) // in the core
  AECC_CLASS          (ACTION, AECC_AUTO_CORRIDOR_FEATURE_LINE)
  AECC_CLASS          (ACTION, AECC_AUTO_FEATURE_LABELING)
  AECC_CLASS          (ACTION, AECC_AUTO_FEATURE_LINE)
  AECC_CLASS          (ACTION, AECC_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_BAND_STYLE_SET)
  AECC_CLASS          (ACTION, AECC_BUILDINGELEMENTCOL)
  AECC_CLASS          (ACTION, AECC_BUILDINGSITE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_BUILDING_SITE_STYLE)
  AECC_CLASS          (ACTION, AECC_CANT_BAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_CANT_DIAGRAM_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_CANT_DIAGRAM_VIEW_STYLE)
  AECC_CLASS          (ACTION, AECC_CATCHMENT)
  AECC_CLASS          (ACTION, AECC_CATCHMENTAREA_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_CATCHMENT_STYLE)
  AECC_CLASS          (ACTION, AECC_CIVILBASESTATE)
  AECC_CLASS          (ACTION, AECC_CIVIL_VIEWPORT_CONFIG)
  AECC_UNSTABLE_CLASS (ACTION, AECC_CLASS_FOLDER_NODE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_CLASS_NODE)
  AECC_CLASS          (ACTION, AECC_COGO_BAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_COGO_POINT)
  AEC_CLASS           (ACTION, AECC_CONTOUR)
  AEC_UNSTABLE_CLASS  (ACTION, AECC_CONTOURVIEW)
  AEC_CLASS           (ACTION, AECC_CONTOUR_STYLE)
  AECC_CLASS          (ACTION, AECC_CORRIDOR)
  AECC_UNSTABLE_CLASS (ACTION, AECC_CORRIDOR_STYLE)
  AECC_CLASS          (ACTION, AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_CROSSING__PIPE_PROFILE_LABEL, AECC_PIPE_CROSSING_PROFILE_LABEL, AeccDbCrossingPipeProfileLabel)
  AECC_CLASS          (ACTION, AECC_CSVGRID)
  AECC_CLASS          (ACTION, AECC_CSV_VIEWPORT_CONFIG)
  AECC_CLASS          (ACTION, AECC_CURVE_TABLE)
  AECC_CLASS          (ACTION, AECC_DBMARKER_STYLE_BLOCK_MAP)
  AECC_CLASS          (ACTION, AECC_DB_CFDBDATA)
  AECC_CLASS          (ACTION, AECC_DB_CFDB_BOUNDED_VOL_SURFACE)
  AECC_CLASS          (ACTION, AECC_DB_CFDB_VOLUME_SET)
  AECC_CLASS          (ACTION, AECC_DB_CFDB_VOLUME_SURFACE)
  AECC_CLASS          (ACTION, AECC_DB_FIXED_ARC_HLPT)
  AECC_CLASS          (ACTION, AECC_DB_FIXED_PARABOLA_HLPT)
  AECC_CLASS          (ACTION, AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK)
  AECC_CLASS          (ACTION, AECC_DB_FLOAT_TANGENT_GRADELEN)
  AECC_CLASS          (ACTION, AECC_DICT_RECORD)
  AECC_CLASS          (ACTION, AECC_DISP_REP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_CURVE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_PI_LABEL)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_DISP_REP_ALIGNMENT_PI_LABELING, AECC_DISP_REP_ALIGNMENT_PI_LABEL_GROUP, AeccDbViewAlignmentPILabeling)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_APPURTENANCE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_APPURTENANCE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_APPURTENANCE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_ASSEMBLY)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_FEATURE_LINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_FEATURE_LINE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_BUILDINGSITE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_BUILDINGUTIL_CONNECTOR)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CANT_DIAGRAM_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CATCHMENT_AREA)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CATCHMENT_AREA_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CORRIDOR)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_CSVSTATIONSLIDER)
  AECC_CLASS          (ACTION, AECC_DISP_REP_CURVE_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FACE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FEATURE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FEATURE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FEATURE_LINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FEATURE_LINE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FEATURE_LINE_PROFILE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FEATURE_LINE_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FITTING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FITTING_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FITTING_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FITTING_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_FLOW_SEGMENT_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GENERAL_SEGMENT_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GRADING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GRAPH)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GRAPHPROFILE_NETWORKPART)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GRID_SURFACE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_GRID_SURFACE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_HYDRO_REGION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_INTERFERENCE_CHECK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_INTERFERENCE_PART)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_INTERFERENCE_PART_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_INTERSECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_INTERSECTION_LOCATION_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_LEGEND_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL)
  AECC_CLASS          (ACTION, AECC_DISP_REP_LINE_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_LOTLINE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_MASSHAULLINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_MASS_HAUL_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_MATCHLINE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_MATCH_LINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_MATERIAL_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_NETWORK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_NOTE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_OFFSET_ELEV_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PARCEL_BOUNDARY)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PARCEL_FACE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PARCEL_SEGMENT)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PARCEL_SEGMENT_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PARCEL_SEGMENT_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PARCEL_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPE_SECTION_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PIPE_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_POINT_ENT)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_POINT_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_POINT_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSUREPIPENETWORK)
  AECC_CLASS          (ACTION, AECC_DISP_REP_PRESSURE_PART_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSURE_PART_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSURE_PIPE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSURE_PIPE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSURE_PIPE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE_CROSSING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE_CROSSING_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE_PROJECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE_PROJECTION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE)
  AECC_CLASS          (ACTION, AECC_DISP_REP_REHAB_NOTE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_REHAB_WARNING_MARKER)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_RIGHT_OF_WAY)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SAMPLELINE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SAMPLE_LINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SAMPLE_LINE_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_CORRIDOR)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_CROSSING_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_PIPENETWORK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_PROJECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_PROJECTION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SHEET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SPANNING_PIPE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_STATION_ELEV_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_STRUCTURE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_STRUCTURE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_STRUCTURE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_STRUCTURE_PROFILE_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_STRUCTURE_SECTION_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SUBASSEMBLY)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW)
  AECC_CLASS          (ACTION, AECC_DISP_REP_SURFACE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SURFACE_ELEVATION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SURFACE_SLOPE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SVFIGURE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SVFIGURE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SVFIGURE_PROFILE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SVFIGURE_SECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_SVNETWORK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_TANGENT_INTERSECTION_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_TIN_SURFACE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_TIN_SURFACE_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_CSV)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VIEWFRAME_LABELING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_DISP_REP_VIEW_FRAME)
  AECC_CLASS          (ACTION, AECC_DISTANCE_BAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_ENTITY)
  AECC_CLASS          (ACTION, AECC_ENTITYCIRCLEINFOS)
  AECC_CLASS          (ACTION, AECC_ENTITYEXTENDPARAM)
  AECC_CLASS          (ACTION, AECC_EXTERNAL_REFERENCE)
  AECC_CLASS          (ACTION, AECC_EXTERNAL_REFERENCE_NODE)
  AECC_CLASS          (ACTION, AECC_EXTRAPOLATE_SURFACE_OP_OBJECT)
  AECC_CLASS          (ACTION, AECC_FCCL_INFOS)
  AECC_CLASS          (ACTION, AECC_FEATURE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_FEATURELINE_STYLE)
  AECC_CLASS          (ACTION, AECC_FEATURE_LABEL)
  AECC_CLASS          (ACTION, AECC_FEATURE_LINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_FEATURE_STYLE)
  AECC_CLASS          (ACTION, AECC_FITTING)
  AECC_CLASS          (ACTION, AECC_FITTING_LABEL)
  AECC_CLASS          (ACTION, AECC_FITTING_PROFILE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_FITTING_STYLE)
  AECC_CLASS          (ACTION, AECC_FLOWPATH_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_FORMAT_MANAGER_OBJECT)
  AECC_CLASS          (ACTION, AECC_GENERAL_NOTE_LABEL)
  AECC_CLASS          (ACTION, AECC_GENERAL_SEGMENT_LABEL)
  AECC_CLASS          (ACTION, AECC_GEO)
  AECC_CLASS          (ACTION, AECC_GEO_AEC)
  AEC_UNSTABLE_CLASS  (ACTION, AECC_GRADEVIEW)
  AECC_CLASS          (ACTION, AECC_GRADING)
  AECC_UNSTABLE_CLASS (ACTION, AECC_GRADING_CRITERIA)
  AECC_UNSTABLE_CLASS (ACTION, AECC_GRADING_CRITERIA_SET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_GRADING_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_GRADING_STYLE)
  AECC_CLASS          (ACTION, AECC_GRAPH)
  AECC_CLASS          (ACTION, AECC_GRAPH_PROFILE_NETWORK_PART)
  AECC_CLASS          (ACTION, AECC_GRAPH_PROFILE_PRESSURE_PART)
  AECC_CLASS          (ACTION, AECC_GRAPH_SECTION_VIEW)
  AECC_CLASS          (ACTION, AECC_GRAPH_STYLE)
  AECC_CLASS          (ACTION, AECC_GRID_SURFACE)
  AECC_CLASS          (ACTION, AECC_HORIZONTALGEOMETRYBAND_LABELGROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_IMPORT_STORM_SEWER_DEFAULTS)
  AECC_CLASS          (ACTION, AECC_INTERFERENCE)
  AECC_CLASS          (ACTION, AECC_INTERFERENCE_CHECK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_INTERFERENCE_STYLE)
  AECC_CLASS          (ACTION, AECC_INTERNAL_POINTS_API)
  AECC_CLASS          (ACTION, AECC_INTERSECTION)
  AECC_CLASS          (ACTION, AECC_INTERSECTION_BASE)
  AECC_CLASS          (ACTION, AECC_INTERSECTION_LOCATION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_INTERSECTION_STYLE)
  AECC_CLASS          (ACTION, AECC_LABEL)
  AECC_CLASS          (ACTION, AECC_LABELING)
  AECC_CLASS          (ACTION, AECC_LABEL_BLOCK_STYLE)
  AECC_CLASS          (ACTION, AECC_LABEL_COLLECTOR_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_LABEL_NODE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_LABEL_RADIAL_LINE_STYLE)
  AECC_CLASS          (ACTION, AECC_LABEL_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_LABEL_TEXT_ITERATOR_STYLE)
  AECC_CLASS          (ACTION, AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE)
  AECC_CLASS          (ACTION, AECC_LABEL_TEXT_STYLE)
  AECC_CLASS          (ACTION, AECC_LABEL_TICK_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_LABEL_VECTOR_ARROW_STYLE)
  AECC_CLASS          (ACTION, AECC_LEGEND_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_LEGEND_TABLE_STYLE)
  AECC_CLASS          (ACTION, AECC_LINE_TABLE)
  AECC_CLASS          (ACTION, AECC_LOCAL_COORDINATE_SYSTEM)
  AECC_CLASS          (ACTION, AECC_MAPCHECK)
  AECC_CLASS          (ACTION, AECC_MARKER_STYLE)
  AECC_CLASS          (ACTION, AECC_MASSHAULLINE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_MASS_HAUL_LINE_STYLE)
  AECC_CLASS          (ACTION, AECC_MASS_HAUL_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_MASS_HAUL_VIEW_STYLE)
  AECC_CLASS          (ACTION, AECC_MATCHLINE)
  AECC_CLASS          (ACTION, AECC_MATCHLINE_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_MATCHLINE_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_MATERIAL_STYLE)
  AECC_CLASS          (ACTION, AECC_NAME_TEMPLATES_NODE)
  AECC_CLASS          (ACTION, AECC_NAME_TEMPLATES_ROOT)
  AECC_CLASS          (ACTION, AECC_NETWORK)
  AECC_CLASS          (ACTION, AECC_NETWORK_BASE)
  AECC_CLASS          (ACTION, AECC_NETWORK_PART)
  AECC_UNSTABLE_CLASS (ACTION, AECC_NETWORK_PART_CATALOG_DEF_NODE)
  AECC_CLASS          (ACTION, AECC_NETWORK_PART_CONNECTOR)
  AECC_CLASS          (ACTION, AECC_NETWORK_PART_DEF)
  AECC_UNSTABLE_CLASS (ACTION, AECC_NETWORK_PART_FAMILY_ITEM)
  AECC_UNSTABLE_CLASS (ACTION, AECC_NETWORK_PART_LIST)
  AECC_CLASS          (ACTION, AECC_NETWORK_PART_RULES)
  AECC_CLASS          (ACTION, AECC_NETWORK_PIPE_RUNS)
  AECC_UNSTABLE_CLASS (ACTION, AECC_NETWORK_RULE)
  AECC_CLASS          (ACTION, AECC_NETWORK_TRUESECTION)
  AECC_CLASS          (ACTION, AECC_NOTIFICATIONINFOS)
  AECC_CLASS          (ACTION, AECC_OBJECT)
  AECC_CLASS          (ACTION, AECC_OFFSET_ELEVATION_LABEL)
  AECC_CLASS          (ACTION, AECC_PARCEL)
  AECC_CLASS          (ACTION, AECC_PARCEL_FACE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PARCEL_NODE)
  AECC_CLASS          (ACTION, AECC_PARCEL_SEGMENT)
  AECC_CLASS          (ACTION, AECC_PARCEL_SEGMENT_LABEL)
  AECC_CLASS          (ACTION, AECC_PARCEL_SEGMENT_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PARCEL_STYLE)
  AECC_CLASS          (ACTION, AECC_PARCEL_TABLE)
  AECC_CLASS          (ACTION, AECC_PART_PROFILE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PART_PROPERTY_MAPPINGS)
  AECC_CLASS          (ACTION, AECC_PART_SECTION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PART_SIZE_FILTER)
  AECC_CLASS          (ACTION, AECC_PIPE)
  AECC_CLASS          (ACTION, AECC_PIPENETWORKBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_PIPE_LABEL)
  AECC_CLASS          (ACTION, AECC_PIPE_PROFILE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PIPE_RULES)
  AECC_CLASS          (ACTION, AECC_PIPE_SECTION_LABEL)
  AECC_CLASS          (ACTION, AECC_PIPE_STRUCTURE_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PIPE_STYLE)
  AECC_CLASS          (ACTION, AECC_PIPE_STYLE_BASE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PIPE_STYLE_EXTENSION)
  AECC_CLASS          (ACTION, AECC_PLANPROD)
  AEC_CLASS           (ACTION, AECC_POINT)
  AECC_CLASS          (ACTION, AECC_POINTCLOUD_DATA)
  AECC_CLASS          (ACTION, AECC_POINTCLOUD_DATA_IMPL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_POINTCLOUD_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AECC_POINTVIEW)
  AECC_CLASS          (ACTION, AECC_POINT_DESCRIPTION_KEY2)
  AECC_CLASS          (ACTION, AECC_POINT_DESCRIPTION_KEY_SET)
  AECC_CLASS          (ACTION, AECC_POINT_DESCRIPTION_KEY_SET_NODE)
  AECC_CLASS          (ACTION, AECC_POINT_GROUP)
  AECC_CLASS          (ACTION, AECC_POINT_GROUP_NODE)
  AECC_CLASS          (ACTION, AECC_POINT_NODE)
  AECC_CLASS          (ACTION, AECC_POINT_PG)
  AECC_UNSTABLE_CLASS (ACTION, AECC_POINT_STYLE)
  AECC_CLASS          (ACTION, AECC_POINT_TABLE)
  AECC_CLASS          (ACTION, AECC_PPRESSURENETWORKBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_PRESSUREPART_LABEL)
  AECC_CLASS          (ACTION, AECC_PRESSUREPIPE)
  AECC_CLASS          (ACTION, AECC_PRESSUREPIPES_NETWORK)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_PRESSUREPIPE_LABEL, AECC_PRESSURE_PIPE_LABEL, AeccDbPressurePipeLabel)
  AECC_CLASS          (ACTION, AECC_PRESSURE_PART)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PRESSURE_PART_LIST)
  AECC_CLASS          (ACTION, AECC_PRESSURE_PART_SECTION_LABEL)
  AECC_CLASS          (ACTION, AECC_PRESSURE_PART_TABLE)
  AECC_CLASS          (ACTION, AECC_PRESSURE_PIPE_PROFILE_LABEL)
  AECC_CLASS          (ACTION, AECC_PRESSURE_PIPE_SECTION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PRESSURE_PIPE_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE)
  AECC_CLASS          (ACTION, AECC_PROFILEBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_PROFILEDATABAND_LABELGROUP)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_PROFILEPROJECTION_LABEL, AECC_PROFILE_PROJECTION_LABEL, AeccDbProfileProjectionLabel)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILESECTIONENTITY_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE_CROSSING)
  AECC_CLASS          (ACTION, AECC_PROFILE_CROSSING_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_DESIGN_CHECK_SET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_LABEL_SET)
  AECC_CLASS          (ACTION, AECC_PROFILE_PROJECTION)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_BAND_STYLE_SET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_CANT_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW_COGO_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_DATA_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW_DEPTH_LABEL)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_PROFILE_VIEW_SPEED_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_QUANTITY_TAKEOFF_CRITERIA)
  AECC_CLASS          (ACTION, AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION)
  AECC_CLASS          (ACTION, AECC_QUERY_STATEMENT)
  AECC_CLASS          (ACTION, AECC_REFERENCED_ITEM_HOST)
  AECC_CLASS          (ACTION, AECC_REFERENCED_STYLE_CACHE)
  AECC_CLASS          (ACTION, AECC_REFERENCED_STYLE_INFO_HOST)
  AECC_CLASS          (ACTION, AECC_REFERENCED_STYLE_INFO_INDEX)
  AECC_CLASS          (ACTION, AECC_REFERENCED_TEMPLATE_HOST)
  AECC_CLASS          (ACTION, AECC_REFERENCED_TEMPLATE_RECORD_LIST)
  AECC_CLASS          (ACTION, AECC_REGION_PERSISTENT_REACTOR)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ROADWAYLINK_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ROADWAYMARKER_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ROADWAYSHAPE_STYLE)
  AECC_CLASS          (ACTION, AECC_ROADWAYSTATE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ROADWAY_STYLE_SET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_ROOT_SETTINGS_NODE)
  AECC_CLASS          (ACTION, AECC_RUNTIMESTATE)
  AECC_CLASS          (ACTION, AECC_SAMPLELINE_LABELING)
  AECC_CLASS          (ACTION, AECC_SAMPLE_LINE)
  AECC_CLASS          (ACTION, AECC_SAMPLE_LINE_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SAMPLE_LINE_GROUP_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SAMPLE_LINE_STYLE)
  AECC_CLASS          (ACTION, AECC_SECTION)
  AECC_CLASS          (ACTION, AECC_SECTIONALDTABAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_SECTIONBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_SECTIONDATABAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_SECTIONSEGMENTBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_SECTION_CORRIDOR)
  AECC_CLASS          (ACTION, AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_SECTION_CROSSING_LABEL)
  AECC_CLASS          (ACTION, AECC_SECTION_GRADEBREAK_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_SECTION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SECTION_LABEL_SET)
  AECC_CLASS          (ACTION, AECC_SECTION_MINOR_OFFSET_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_SECTION_OFFSET_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_SECTION_PIPE_NETWORK)
  AECC_CLASS          (ACTION, AECC_SECTION_PRESSUREPIPE_NETWORK)
  AECC_CLASS          (ACTION, AECC_SECTION_PROJECTION)
  AECC_CLASS          (ACTION, AECC_SECTION_PROJECTION_LABEL)
  AECC_CLASS          (ACTION, AECC_SECTION_SEGMENT_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SECTION_STYLE)
  AECC_CLASS          (ACTION, AECC_SECTION_VIEW_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SECTION_VIEW_BAND_STYLE_SET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SECTION_VIEW_DATA_BAND_STYLE)
  AECC_CLASS          (ACTION, AECC_SECTION_VIEW_DEPTH_LABEL)
  AECC_CLASS          (ACTION, AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SECTION_VIEW_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SETTINGS_NODE)
  AECC_CLASS          (ACTION, AECC_SHEET)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SHEET_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SLOPE_PATTERN_STYLE)
  AECC_CLASS          (ACTION, AECC_SPANNING_PIPE_LABEL)
  AECC_CLASS          (ACTION, AECC_SPANNING_PIPE_PROFILE_LABEL)
  AECC_CLASS          (ACTION, AECC_SPEED_BAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_STATION_ELEVATION_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_STATION_FORMAT_STYLE)
  AECC_CLASS          (ACTION, AECC_STATION_OFFSET_LABEL)
  AECC_CLASS          (ACTION, AECC_STRUCTURE)
  AECC_CLASS          (ACTION, AECC_STRUCTURE_LABEL)
  AECC_CLASS          (ACTION, AECC_STRUCTURE_PROFILE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_STRUCTURE_RULES)
  AECC_CLASS          (ACTION, AECC_STRUCTURE_SECTION_LABEL)
  AECC_CLASS          (ACTION, AECC_STR_CATCHMENT_AREA_GROUP)
  AECC_CLASS          (ACTION, AECC_STR_CATCHMENT_AREA_GROUPS)
  AECC_UNSTABLE_CLASS (ACTION, AECC_STUCTURE_STYLE)
  AECC_CLASS          (ACTION, AECC_STYLE)
  AECC_CLASS          (ACTION, AECC_SUBASSEMBLY)
  AECC_CLASS          (ACTION, AECC_SUBASSEMBLY_STYLE)
  AECC_CLASS          (ACTION, AECC_SUPERELEVATIONBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_SUPERELEVATION_DIAGRAM_VIEW)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE)
  AECC_CLASS          (ACTION, AECC_SURFACE)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_SURFACE_CONTOUR_LABELING, AECC_SURFACE_CONTOUR_LABEL_GROUP, AeccDbSurfaceContourLabeling)
  AECC_CLASS          (ACTION, AECC_SURFACE_ELEVATION_LABEL)
  AECC_CLASS          (ACTION, AECC_SURFACE_SLOPE_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SURFACE_STYLE)
  AECC_CLASS          (ACTION, AECC_SURVERY_FIGURE_LABEL)
  AECC_CLASS          (ACTION, AECC_SVFIGURE)
  AECC_CLASS          (ACTION, AECC_SVFIGURE_SEGMENT_LABEL)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SVFIGURE_STYLE)
  AECC_CLASS          (ACTION, AECC_SVNETWORK)
  AECC_UNSTABLE_CLASS (ACTION, AECC_SVNETWORK_STYLE)
  AECC_CLASS          (ACTION, AECC_TABLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_TABLE_STYLE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_TAG_MANAGER)
  AECC_CLASS          (ACTION, AECC_TIN_SURFACE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_TREE_NODE)
  AECC_CLASS          (ACTION, AECC_TREE_NODE_CLONE_HELPER)
  AECC_CLASS          (ACTION, AECC_USED_PROPERTYSET_PATH_HOST)
  AECC_CLASS          (ACTION, AECC_USER_DEFINED_ATTRIBUTE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION)
  AECC_CLASS          (ACTION, AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_VALIGNMENT_LABELING, AECC_VALIGNMENT_LABELGROUP, AeccDbVAlignmentLabeling)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_VALIGNMENT_LABELGROUP, AECC_VALIGNMENT_HAGEOMPOINT_LABEL_GROUP, AeccDbVAlignmentHAGeomPointLabeling)
  AECC_CLASS          (ACTION, AECC_VALIGNMENT_LINE_LABEL_GROUP)
  AECC_CLASS_CPP_DXF  (ACTION, AECC_VALIGNMENT_MINOR_STATION_LABELGROUP, AECC_VALIGNMENT_MINOR_STATION_LABEL_GROUP, AeccDbVAlignmentMinorStationLabeling)
  AECC_CLASS          (ACTION, AECC_VALIGNMENT_PVI_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_VALIGNMENT_STATION_LABEL_GROUP)
  AECC_UNSTABLE_CLASS (ACTION, AECC_VALIGNMENT_STYLE_EXTENSION)
  AECC_CLASS          (ACTION, AECC_VERTICALGEOMETRYBAND_LABELGROUP)
  AECC_CLASS          (ACTION, AECC_VIEWFRAME)
  AECC_CLASS          (ACTION, AECC_VIEWFRAME_LABEL_GROUP)
  AECC_CLASS          (ACTION, AECC_VIEWPORT_CONFIG)
  AECC_CLASS          (ACTION, AECC_VIEWPORT_NODE)
  AECC_UNSTABLE_CLASS (ACTION, AECC_VIEW_FRAME_STYLE)
  AECC_CLASS          (ACTION, AECC_XTREE_NODE)
  UNHANDLED_CLASS     (ACTION, AECIDBCOLOR) // AeciDbColor / AeciIb
  UNHANDLED_CLASS     (ACTION, AECIDBCOLORMAP) // AeciDbColormap / AeciIb
  UNHANDLED_CLASS     (ACTION, AECIDBEMBEDDEDIMAGEDATA) // AeciDbEmbeddedImageData / AeciIb
  UNHANDLED_CLASS     (ACTION, AECIDBEMBEDDEDRASTERIMAGE) // AeciDbEmbeddedRasterImage / AeciIb
  UNHANDLED_CLASS     (ACTION, AECIDBEMBEDDEDRASTERIMAGEDEF) // AeciDbEmbeddedRasterImageDef / AeciIb
  UNHANDLED_CLASS     (ACTION, AECIDBRASTERIMAGEDEF) // AeciDbRasterImageDef / AeciIb
  AEC_CLASS           (ACTION, AECMX_DB_DISP_REP_DIM_GROUP)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_PROPS_MEMBER)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_PROPS_MEMBER_LOGICAL)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_PROPS_MEMBER_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_PROPS_MEMBER_PLAN_SKETCH)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_PROPS_MEMBER_PROJECTED)
  AEC_CLASS           (ACTION, AECS_DISP_REP_MEMBER)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_ELEVATION_DESIGN)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_ELEVATION_DETAIL)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_LOGICAL)
  AEC_CLASS           (ACTION, AECS_DISP_REP_MEMBER_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_MODEL_DESIGN)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_MODEL_DETAIL)
  AEC_CLASS           (ACTION, AECS_DISP_REP_MEMBER_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_PLAN_DESIGN)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_PLAN_DETAIL)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_DISP_REP_MEMBER_PLAN_SKETCH)
  AEC_CLASS           (ACTION, AECS_DISP_REP_MEMBER_PROJECTED)
  AEC_CLASS           (ACTION, AECS_MEMBER)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_MEMBER_NODE_SHAPE)
  AEC_UNSTABLE_CLASS  (ACTION, AECS_MEMBER_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_2DSECTION_STYLE)
  AEC_CLASS           (ACTION, AEC_2D_SECTION)
  AEC_CLASS           (ACTION, AEC_AECDBAREAGROUPDEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBAREAGROUPSTYLE)
  AEC_CLASS           (ACTION, AEC_AECDBAREAMODIFIER)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBAREAPROPOSALNAMES)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBAREASTYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPAREA100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPAREA50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPAREAGROUP100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPAREAGROUP50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPBDGELEVLINEPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPBDGELEVLINEPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPBDGSECTIONLINEPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPBDGSECTIONLINEPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCEILINGGRIDPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCEILINGGRIDPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCOLUMNGRIDPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCOLUMNGRIDPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCURTAINWALLUNITPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCURTAINWALLUNITPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPCURTAINWALLUNITXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPDOORXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPMASSELEMXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPMEMBERXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPMVBLOCKREFPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPMVBLOCKREFPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPROOFPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPROOFPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPROOFSLABPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPROOFSLABPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPROOFSLABXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPROOFXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSLABPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSLABPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSLABXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSPACEBOUNDARYPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSPACEBOUNDARYPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSPACEBOUNDARYXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSPACEPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSPACEPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPSPACEXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPWALLPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPWALLPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPWINDOWXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPZONE100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBDISPREPZONE50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBZONEDEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_AECDBZONESTYLE)
  AEC_CLASS           (ACTION, AEC_AECSDBDISPREPMEMBERPLAN100)
  AEC_CLASS           (ACTION, AEC_AECSDBDISPREPMEMBERPLAN50)
  AEC_CLASS           (ACTION, AEC_ANCHOR)
  AEC_CLASS           (ACTION, AEC_ANCHORTOREFFREETRANS)
  AEC_CLASS           (ACTION, AEC_ANCHORTOREFFREETRANSOPENING)
  AEC_CLASS           (ACTION, AEC_ANCHOR_BUB_TO_COLGRID)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_CURVE)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_ENT)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_LAYOUT_CELL)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_LAYOUT_NODE)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_SPACEBOUNDARY)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_STAIR_LANDING)
  AEC_CLASS           (ACTION, AEC_ANCHOR_ENT_TO_WALL)
  AEC_CLASS           (ACTION, AEC_ANCHOR_EXTENDED_TAG_TO_ENT)
  AEC_CLASS           (ACTION, AEC_ANCHOR_FREE_RAILING_TO_STAIR)
  AEC_CLASS           (ACTION, AEC_ANCHOR_LEAD_ENT_TO_NODE)
  AEC_CLASS           (ACTION, AEC_ANCHOR_MVB_TO_UCS)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_ANCHOR_OPENINGBASE_TO_WALL)
  AEC_CLASS           (ACTION, AEC_ANCHOR_POINT_TO_ENT)
  AEC_CLASS           (ACTION, AEC_ANCHOR_RAILING)
  AEC_CLASS           (ACTION, AEC_ANCHOR_RAILING_TO_STAIR)
  AEC_CLASS           (ACTION, AEC_ANCHOR_TAG_TO_ENT)
  AEC_CLASS           (ACTION, AEC_ANCHOR_TO_N_REF)
  AEC_CLASS           (ACTION, AEC_ANCHOR_TO_REF)
  AEC_CLASS           (ACTION, AEC_ANCHOR_WINASSEMBLY_TO_WALL)
  AEC_CLASS           (ACTION, AEC_AREA)
  AEC_CLASS           (ACTION, AEC_AREAGROUP)
  AEC_CLASS           (ACTION, AEC_BDG_ELEVLINE)
  AEC_CLASS           (ACTION, AEC_BDG_SECTION)
  AEC_CLASS           (ACTION, AEC_BDG_SECTIONLINE)
  AEC_CLASS           (ACTION, AEC_BLOCK_REF)
  AEC_CLASS           (ACTION, AEC_BLOCK_REF_PATH)
  AEC_CLASS           (ACTION, AEC_BLOCK_REF_PATH_DICT_REC)
  AEC_CLASS           (ACTION, AEC_CAMERA)
  AEC_CLASS           (ACTION, AEC_CEILING_GRID)
  AEC_CLASS           (ACTION, AEC_CELL_LAYOUT_TOOL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_CLASSIFICATION_DEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_CLASSIFICATION_SYSTEM_DEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_CLEANUP_GROUP_DEF)
  AEC_CLASS           (ACTION, AEC_CLIP_VOLUME)
  AEC_CLASS           (ACTION, AEC_CLIP_VOLUME_RESULT)
  AEC_CLASS           (ACTION, AEC_COLUMN_GRID)
  AEC_CLASS           (ACTION, AEC_CURTAIN_WALL_LAYOUT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_CURTAIN_WALL_LAYOUT_STYLE)
  AEC_CLASS           (ACTION, AEC_CURTAIN_WALL_UNIT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_CURTAIN_WALL_UNIT_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_CVSECTIONVIEW)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DB_DISP_REP_DIM_GROUP_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DB_DISP_REP_DIM_GROUP_PLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DB_DISP_REP_DIM_GROUP_PLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DC_CONTENT)
  AEC_CLASS           (ACTION, AEC_DICT_RECORD)
  AEC_CLASS           (ACTION, AEC_DIMENSION_GROUP)
  AEC_CLASS           (ACTION, AEC_DIMGROUP_OVERRIDE_CONTAINER)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DIM_STYLE)
  AEC_CLASS           (ACTION, AEC_DISPLAYTHEME)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPLAYTHEME_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSXSECTIONCOMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSXSECTIONWALL)
  AEC_CLASS           (ACTION, AEC_DISP_PROPS)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_2D_SECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_AREA)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_AREAGROUP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_AREA_DECOMPOSED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_CAMERA)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_CLIP_VOLUME)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_CLIP_VOLUME_RESULT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DIM)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DISPLAYTHEME)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DOOR)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DOOR_NOMINAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DOOR_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DOOR_PLAN_50)
  AEC_CLASS           (ACTION, AEC_DISP_PROPS_DOOR_PLAN_GER)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_ENT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_ENT_REF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_LAYOUT_CURVE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_LAYOUT_GRID2D)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_LAYOUT_GRID3D)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_MASKBLOCK)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_MASS_ELEM_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_MASS_GROUP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_MATERIAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_OPENING)
  AEC_CLASS           (ACTION, AEC_DISP_PROPS_OPENINGBASE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_POLYGON_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_POLYGON_TRUECOLOUR)
  AEC_CLASS           (ACTION, AEC_DISP_PROPS_PROFILEBASED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_RAILING_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_RAILING_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_ROOF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_ROOFSLAB)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_ROOFSLAB_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SCHEDULE_TABLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SLAB)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SLAB_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SLICE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SPACE_BOUNDARY)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SPACE_DECOMPOSED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SPACE_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_SPACE_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_STAIR_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_STAIR_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WALL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WALL_GRAPH)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WALL_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WALL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WALL_SCHEM)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WINDOW)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WINDOW_NOMINAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WINDOW_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WINDOW_PLAN_50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_WINDOW_SILL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_PROPS_ZONE)
  AEC_CLASS           (ACTION, AEC_DISP_REP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_2D_SECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPMASSELEMPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPMASSELEMPLAN50)
  AEC_CLASS           (ACTION, AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPOPENINGPLAN100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPOPENINGPLAN50)
  AEC_CLASS           (ACTION, AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON)
  AEC_CLASS           (ACTION, AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR_BUB_TO_GRID)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR_ENT_TO_NODE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ANCHOR_TAG_TO_ENT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_AREA)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_AREAGROUP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_AREA_DECOMPOSED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_ELEVLINE_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_ELEVLINE_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_ELEVLINE_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_SECTIONLINE_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_SECTIONLINE_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_SECTIONLINE_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_SECTION_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_BDG_SECTION_SUBDIV)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CAMERA)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CEILING_GRID)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CEILING_GRID_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CEILING_GRID_RCP)
  AEC_CLASS           (ACTION, AEC_DISP_REP_CLIP_VOLUME)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CLIP_VOLUME_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CLIP_VOLUME_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CLIP_VOLUME_RESULT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_BLOCK)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CIRCARC2D)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONCOINCIDENT)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONCONCENTRIC)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONEQUALDISTANCE)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONEQUALRADIUS)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONMIDPOINT)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONNECTOR)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONNORMAL)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONPARALLEL)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONPERPENDICULAR)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONSYMMETRIC)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_CONTANGENT)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_DIMANGLE)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_DIMDIAMETER)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_DIMDISTANCE)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_DIMLENGTH)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_DIMMAJORRADIUS)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_DIMMINORRADIUS)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_ELLIPARC2D)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_LAYOUTDATA)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_LINE2D)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_ADD)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_CUTPLANE)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_EXTRUSION)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_GROUP)
  UNHANDLED_CLASS     (ACTION, AEC_DISP_REP_COL_MODIFIER_LOFT)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_PATH)
  UNHANDLED_CLASS     (ACTION, AEC_DISP_REP_COL_MODIFIER_REVOLVE)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_SUBTRACT)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_MODIFIER_TRANSITION)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_POINT2D)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_PROFILE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_COLUMN_GRID)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_COLUMN_GRID_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_COLUMN_GRID_RCP)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_WORKPLANE)
  AECC_CLASS          (ACTION, AEC_DISP_REP_COL_WORKPLANE_REF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CONFIG)
  AEC_CLASS           (ACTION, AEC_DISP_REP_CURTAIN_WALL_LAYOUT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN)
  AEC_CLASS           (ACTION, AEC_DISP_REP_CURTAIN_WALL_UNIT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN)
  AECC_CLASS          (ACTION, AEC_DISP_REP_DCM_DIMRADIUS)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DISPLAYTHEME)
  AEC_CLASS           (ACTION, AEC_DISP_REP_DOOR)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_ELEV)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_NOMINAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_PLAN_50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_PLAN_HEKTO)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_THRESHOLD_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_EDITINPLACEPROFILE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ENT_REF)
  AEC_CLASS           (ACTION, AEC_DISP_REP_GRID_ASSEMBLY)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_LAYOUT_CURVE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_LAYOUT_GRID2D)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_LAYOUT_GRID3D)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASKBLOCK_REF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASKBLOCK_REF_RCP)
  AEC_CLASS           (ACTION, AEC_DISP_REP_MASS_ELEM)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASS_ELEM_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASS_ELEM_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASS_ELEM_SCHEM)
  AEC_CLASS           (ACTION, AEC_DISP_REP_MASS_GROUP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASS_GROUP_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASS_GROUP_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MASS_GROUP_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MATERIAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MVBLOCK_REF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MVBLOCK_REF_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_MVBLOCK_REF_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_OPENING)
  AEC_CLASS           (ACTION, AEC_DISP_REP_OPENINGBASE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_OPENING_MODEL)
  AEC_CLASS           (ACTION, AEC_DISP_REP_POLYGON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_POLYGON_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_POLYGON_TRUECOLOUR)
  AEC_CLASS           (ACTION, AEC_DISP_REP_PROFILEBASED)
  AEC_CLASS           (ACTION, AEC_DISP_REP_RAILING)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_RAILING_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_RAILING_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_RAILING_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_RAILING_PLAN_50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ROOF_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ROOF_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ROOF_RCP)
  AEC_CLASS           (ACTION, AEC_DISP_REP_RAILING_PLAN_COMMON)
  AEC_CLASS           (ACTION, AEC_DISP_REP_ROOF)
  AEC_CLASS           (ACTION, AEC_DISP_REP_ROOFSLAB)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ROOFSLAB_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ROOFSLAB_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SCHEDULE_TABLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SET)
  AEC_CLASS           (ACTION, AEC_DISP_REP_SLAB)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SLAB_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SLAB_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SLICE)
  AEC_CLASS           (ACTION, AEC_DISP_REP_SPACE)
  AEC_CLASS           (ACTION, AEC_DISP_REP_SPACE_BOUNDARY)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_BOUNDARY_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_BOUNDARY_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_BOUNDARY_SCHEM)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_DECOMPOSED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_SPACE_VOLUME)
  AEC_CLASS           (ACTION, AEC_DISP_REP_STAIR)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_STAIR_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_STAIR_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_STAIR_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_STAIR_PLAN_50)
  AEC_CLASS           (ACTION, AEC_DISP_REP_STAIR_PLAN_COMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_STAIR_PLAN_OVERLAPPING)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_STAIR_RCP)
  AEC_CLASS           (ACTION, AEC_DISP_REP_WALL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WALL_GRAPH)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WALL_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WALL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WALL_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WALL_SCHEM)
  AEC_CLASS           (ACTION, AEC_DISP_REP_WINDOW_ASSEMBLY)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN)
  AEC_CLASS           (ACTION, AEC_DISP_REP_WINDOW)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_ELEV)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_MODEL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_NOMINAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_PLAN_50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_RCP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_WINDOW_SILL_PLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_REP_ZONE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPMASSGROUPXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPRAILINGXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPSTAIRXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPREPWALLXSECTION)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSMASSELEMPLANCOMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSMASSGROUPPLANCOMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSOPENINGPLANCOMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSOPENINGPLANCOMMONHATCHED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISPROPSOPENINGSILLPLAN)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_ROPS_RAILING_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_ROPS_RAILING_PLAN_50)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_ROPS_RAILING_PLAN_COMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_ROPS_STAIR_PLAN_100)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DISP_ROPS_STAIR_PLAN_50)
  AEC_CLASS           (ACTION, AEC_DISP_ROPS_STAIR_PLAN_COMMON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DOOR)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_DOOR_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_ENDCAP_STYLE)
  AEC_CLASS           (ACTION, AEC_ENTITY)
  AEC_CLASS           (ACTION, AEC_ENT_REF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_FRAME_DEF)
  AEC_CLASS           (ACTION, AEC_GEO)
  AEC_CLASS           (ACTION, AEC_GRID_ASSEMBLY)
  AEC_CLASS           (ACTION, AEC_GRID_ASSEMBLY_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_LAYERKEY_STYLE)
  AEC_CLASS           (ACTION, AEC_LAYOUT_CURVE)
  AEC_CLASS           (ACTION, AEC_LAYOUT_GRID2D)
  AEC_CLASS           (ACTION, AEC_LAYOUT_GRID3D)
  AEC_CLASS           (ACTION, AEC_LAYOUT_TOOL)
  AEC_UNSTABLE_CLASS_CPP_DXF (ACTION, AEC_LIST_ITEM, AEC_LIST_DEF, AecDbListItem)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_LIST_DEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_MASKBLOCK_DEF)
  AEC_CLASS           (ACTION, AEC_MASKBLOCK_REF)
  AEC_CLASS           (ACTION, AEC_MASS_ELEM)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_MASS_ELEM_STYLE)
  AEC_CLASS           (ACTION, AEC_MASS_GROUP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_MATERIAL_DEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_MVBLOCK_DEF)
  AEC_CLASS           (ACTION, AEC_MVBLOCK_REF)
  UNHANDLED_CLASS     (ACTION, AEC_NOTIFICATION_TRACKER)
  AEC_CLASS           (ACTION, AEC_OBJECT)
  AEC_CLASS           (ACTION, AEC_OBJECT_GEOMETRY_VERSION_CONTAINER)
  AEC_CLASS           (ACTION, AEC_OPENFILLER)
  AEC_CLASS           (ACTION, AEC_OPENING)
  AEC_CLASS           (ACTION, AEC_OPENINGBASE)
  AEC_CLASS           (ACTION, AEC_POINT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_POLYGON)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_POLYGON_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_PROFILE_DEF)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_PROPERTY_SET_DEF)
  AEC_CLASS           (ACTION, AEC_PROP_SET_OVERRIDE_CONTAINER)
  AEC_CLASS           (ACTION, AEC_RAILING)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_RAILING_STYLE)
  UNHANDLED_CLASS     (ACTION, AEC_REFEDIT_STATUS_TRACKER) // AecDbRefEditStatusTracker / AecArchBase80|...)
  AEC_CLASS           (ACTION, AEC_REF_DOC)
  AEC_CLASS           (ACTION, AEC_ROOF)
  AEC_CLASS           (ACTION, AEC_ROOFSLAB)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_ROOFSLABEDGE_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_ROOFSLAB_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_SCHEDULE_DATA_FORMAT)
  AEC_CLASS           (ACTION, AEC_SCHEDULE_TABLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_SCHEDULE_TABLE_STYLE)
  AEC_CLASS           (ACTION, AEC_SLAB)
  AEC_CLASS           (ACTION, AEC_SLABBASE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_SLABEDGE_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_SLAB_STYLE)
  AEC_CLASS           (ACTION, AEC_SLICE)
  AEC_CLASS           (ACTION, AEC_SPACE)
  AEC_CLASS           (ACTION, AEC_SPACE_BOUNDARY)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_SPACE_STYLES)
  AEC_CLASS           (ACTION, AEC_STAIR)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_STAIR_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_STAIR_WINDER_STYLE)
  AEC_CLASS           (ACTION, AEC_STAIR_WINDER_TYPE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_STAIR_WINDER_TYPE_BALANCED)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_STAIR_WINDER_TYPE_MANUAL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_STAIR_WINDER_TYPE_SINGLE_POINT)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_STDSIZE_OPENINGS)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_TEXT_NOTE)
  AEC_CLASS           (ACTION, AEC_VARS)
  UNHANDLED_CLASS     (ACTION, AEC_VARS_AECBBLDSRV)
  AECC_CLASS          (ACTION, AEC_VARS_AECBCOL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_VARS_ARCHBASE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_VARS_DWG_SETUP)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_VARS_MUNICH)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_VARS_STRUCTUREBASE)
  AEC_CLASS           (ACTION, AEC_VOLUME_LAYOUT_TOOL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_WALL)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_WALLMOD_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_WALL_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_WINDOW)
  AEC_CLASS           (ACTION, AEC_WINDOW_ASSEMBLY)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_WINDOW_ASSEMBLY_STYLE)
  AEC_UNSTABLE_CLASS  (ACTION, AEC_WINDOW_STYLE)
  AEC_CLASS           (ACTION, AEC_ZONE)
  UNHANDLED_CLASS     (ACTION, ALIGNMENTGRIPENTITY)
  AM_UNSTABLE_CLASS   (ACTION, AMCONTEXTMGR)
  AM_CLASS            (ACTION, AMDTACMWBLOCKBOMENTITY)
  UNHANDLED_CLASS     (ACTION, AMDTADMENUSTATE)
  UNHANDLED_CLASS     (ACTION, AMDTAMMENUSTATE)
  AM_UNSTABLE_CLASS   (ACTION, AMDTANNOTATIONLABEL)
  UNHANDLED_CLASS     (ACTION, AMDTBROWSERDBTAB)
  AM_UNSTABLE_CLASS   (ACTION, AMDTDETAILSYM)
  AM_UNSTABLE_CLASS   (ACTION, AMDTDETAILSYMLABEL)
  UNHANDLED_CLASS     (ACTION, AMDTDMMENUSTATE)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGELIBOBJECT)
  AM_CLASS            (ACTION, AMDTEDGELIBRARY)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDDIN)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDDIN13715)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDGB)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDGOST)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDGOST13715)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDISO)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDISO13715)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESTANDARDJIS)
  AM_UNSTABLE_CLASS   (ACTION, AMDTEDGESYM)
  AM_UNSTABLE_CLASS   (ACTION, AMDTFCFLIBOBJECT)
  AM_CLASS            (ACTION, AMDTFCFLIBRARY)
  AM_UNSTABLE_CLASS   (ACTION, AMDTFORMULAUPDATEDISPATCHER)
  AM_UNSTABLE_CLASS   (ACTION, AMDTGROUPOBJECT)
  AM_UNSTABLE_CLASS   (ACTION, AMDTINTERNALREACTOR)
  AM_UNSTABLE_CLASS   (ACTION, AMDTITEMFILTER)
  AM_UNSTABLE_CLASS   (ACTION, AMDTITEMFILTERBALLOONEDONLY)
  AM_UNSTABLE_CLASS   (ACTION, AMDTITEMFILTERCUSTOM)
  AM_UNSTABLE_CLASS   (ACTION, AMDTITEMFILTERPARTS)
  AM_UNSTABLE_CLASS   (ACTION, AMDTITEMFILTERSTDPARTS)
  AM_UNSTABLE_CLASS   (ACTION, AMDTJOINTLIBOBJECT)
  AM_CLASS            (ACTION, AMDTJOINTLIBRARY)
  UNHANDLED_CLASS     (ACTION, AMDTMCOMMENUSTATE)
  UNHANDLED_CLASS     (ACTION, AMDTMENUSTATEMGR)
  AM_UNSTABLE_CLASS   (ACTION, AMDTNAMEDATTR)
  AM_UNSTABLE_CLASS   (ACTION, AMDTNOTE)
  AM_UNSTABLE_CLASS   (ACTION, AMDTNOTETEMPLATEDB)
  AM_UNSTABLE_CLASS   (ACTION, AMDTRANGEFLTR)
  AM_UNSTABLE_CLASS   (ACTION, AMDTSECTIONSYM)
  AM_UNSTABLE_CLASS   (ACTION, AMDTSECTIONSYMLABEL)
  AM_UNSTABLE_CLASS   (ACTION, AMDTSHEETFLTR)
  AM_CLASS            (ACTION, AMDTSURFPROCESS)
  AM_UNSTABLE_CLASS   (ACTION, AMDTSURFTEXTLIBOBJECT)
  AM_CLASS            (ACTION, AMDTSURFTEXTLIBRARY)
  AM_UNSTABLE_CLASS   (ACTION, AMDTSYSATTR)
  AM_UNSTABLE_CLASS   (ACTION, AMDTVIEWFLTR)
  AM_UNSTABLE_CLASS   (ACTION, AMDTWELDINGLIBOBJECT)
  AM_CLASS            (ACTION, AMDTWELDINGLIBRARY)
  AM_CLASS            (ACTION, AMGCAMSYMDIAGRAM)
  AM_CLASS            (ACTION, AMGCAMSYMFLATCAM)
  AM_CLASS            (ACTION, AMGCAMSYMFOLLOWER)
  AM_CLASS            (ACTION, AMGCAMSYMTABLE)
  AM_UNSTABLE_CLASS   (ACTION, AMGOBJPROPCFG)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, AMGSETTINGSOBJ)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, AMIMASTER)
  AM_CLASS            (ACTION, AM_ADCIRCTRLINE)
  AM_CLASS            (ACTION, AM_ADLINCTRLINE)
  AM_UNSTABLE_CLASS   (ACTION, AM_BASE_VIEW)
  AM_UNSTABLE_CLASS   (ACTION, AM_BASE_VIEW_ORIENT)
  AM_UNSTABLE_CLASS   (ACTION, AM_CLDFLTS)
  AM_UNSTABLE_CLASS   (ACTION, AM_DRAWING_MGR)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, AM_DWGMGR_NAME)
  AM_UNSTABLE_CLASS   (ACTION, AM_DWG_DOCUMENT)
  AM_UNSTABLE_CLASS   (ACTION, AM_DWG_SHEET)
  AM_UNSTABLE_CLASS   (ACTION, AM_DWG_VIEWPORT)
  AM_UNSTABLE_CLASS   (ACTION, AM_GREF_AXIS)
  AM_UNSTABLE_CLASS   (ACTION, AM_GREF_PLANE)
  AM_UNSTABLE_CLASS   (ACTION, AM_ORTHO_VIEW)
  AM_UNSTABLE_CLASS   (ACTION, AM_ORTHO_VIEW_ORIENT)
  AM_UNSTABLE_CLASS   (ACTION, AM_VIEWDIMDIAMETER)
  AM_UNSTABLE_CLASS   (ACTION, AM_VIEWDIMLINEAR)
  AM_UNSTABLE_CLASS   (ACTION, AM_VIEWDIMPARMAP)
  AM_UNSTABLE_CLASS   (ACTION, AM_VIEW_DISPLAY)
  AM_UNSTABLE_CLASS   (ACTION, AM_VIEW_SELECT_FILTER)
  AM_UNSTABLE_CLASS   (ACTION, AM_VWNOTEADAPTER)
  UNHANDLED_CLASS     (ACTION, BINRECORD)
  UNHANDLED_CLASS     (ACTION, CAMSCATALOGAPPOBJECT)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, CAMSSTRUCTBTNSTATE)
  UNHANDLED_CLASS     (ACTION, CATALOGSTATE)
  UNHANDLED_CLASS     (ACTION, CBROWSERAPPOBJECT)
  UNHANDLED_CLASS     (ACTION, DEPMGR) // AcAdDepMgr / DesignerAssemblies)
  UNHANDLED_CLASS     (ACTION, DMBASEELEMENT) // AcMapDMBaseElement / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMDEFAULTSTYLE) // AcMapDMDefaultStyle / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMFASTDISPLAYELEMENT) // AcMapDMGisVectorElement / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMGROUP) // AcMapDMGroup / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMLEGEND)
  UNHANDLED_CLASS     (ACTION, DMMAP) // AcMapDMMap / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMMAPMANAGER) // AcMapDMMapManager / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMSTYLECATEGORY) // AcMapDMStyleCategory / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMSTYLELIBRARY) // AcMapDMStyleLibrary / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMSTYLEREFERENCE) // AcMapDMStyleReference / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMSTYLIZEDENTITIESTABLE) // AcMapDMStylizedEntitiesTable / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DMSURROGATESTYLESETS) // AcMapDMSurrogateStyleSets / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, DM_PLACEHOLDER) // AcDmSelsetPlaceholder / McadcomServices)
  UNHANDLED_CLASS     (ACTION, EXACTERMXREFMAP) // ExAcTermXrefMap / EXAC_SERVICE)
  UNHANDLED_CLASS     (ACTION, EXACXREFPANELOBJECT) // ExAcXREFPanelObject / EXAC_ESW)
  UNHANDLED_CLASS     (ACTION, EXPO_NOTIFYBLOCK)
  UNHANDLED_CLASS     (ACTION, EXPO_NOTIFYHALL)
  UNHANDLED_CLASS     (ACTION, EXPO_NOTIFYPILLAR)
  UNHANDLED_CLASS     (ACTION, EXPO_NOTIFYSTAND)
  UNHANDLED_CLASS     (ACTION, EXPO_NOTIFYSTANDNOPOLY)
  UNHANDLED_CLASS     (ACTION, GSMANAGER) // AcMeGSManager / AcMeServices
  AM_UNSTABLE_CLASS   (ACTION, IM_STATIC_MAN)
  UNHANDLED_CLASS     (ACTION, IRD_DSC_DICT)
  UNHANDLED_CLASS     (ACTION, IRD_DSC_RECORD)
  UNHANDLED_CLASS     (ACTION, IRD_OBJ_RECORD)
  UNHANDLED_CLASS     (ACTION, LEGENDENTITY) // AcMapVectorLegendEntity / AcMapDisplayManagement)
  UNHANDLED_CLASS     (ACTION, MAPFSMRVOBJECT)
  UNHANDLED_CLASS_CPP (ACTION, MAPGWSUNDOOBJECT, AcMapGWSUndoRecorder) // AcMapFeatureSourceManager
  AM_CLASS_CPP_DXF    (ACTION, MAPIAMMODULE, MAPIAMMOUDLE, MApiAmModule)
  UNHANDLED_CLASS     (ACTION, MAPMETADATAOBJECT)
  UNHANDLED_CLASS     (ACTION, MAPRESOURCEMANAGEROBJECT)
  UNHANDLED_CLASS     (ACTION, McDbContainer2)
  UNHANDLED_CLASS     (ACTION, McDbMarker)
  UNHANDLED_CLASS     (ACTION, NAMEDAPPL)
  AM_UNSTABLE_CLASS   (ACTION, NEWSTDPARTPARLIST)
  UNHANDLED_CLASS     (ACTION, NOTEPOSITION / mcsDbObjectNotePosition)
  UNHANDLED_CLASS     (ACTION, OBJCLONER)
  UNHANDLED_CLASS     (ACTION, PARAMMGR)
  UNHANDLED_CLASS     (ACTION, PARAMSCOPE)
  UNHANDLED_CLASS     (ACTION, PILLAR)
  AM_UNSTABLE_CLASS_ALLOW_DXF (ACTION, STDPART2D)
  AM_UNSTABLE_CLASS   (ACTION, SYSTEM_VAR_BASE)
  UNHANDLED_CLASS     (ACTION, TCH_ARROW)
  UNHANDLED_CLASS     (ACTION, TCH_AXIS_LABEL)
  UNHANDLED_CLASS     (ACTION, TCH_BLOCK_INSERT)
  UNHANDLED_CLASS     (ACTION, TCH_COLUMN)
  UNHANDLED_CLASS     (ACTION, TCH_DBCONFIG)
  UNHANDLED_CLASS     (ACTION, TCH_DIMENSION2)
  UNHANDLED_CLASS     (ACTION, TCH_DRAWINGINDEX)
  UNHANDLED_CLASS     (ACTION, TCH_HANDRAIL)
  UNHANDLED_CLASS     (ACTION, TCH_LINESTAIR)
  UNHANDLED_CLASS     (ACTION, TCH_OPENING)
  UNHANDLED_CLASS     (ACTION, TCH_RECTSTAIR)
  UNHANDLED_CLASS     (ACTION, TCH_SLAB)
  UNHANDLED_CLASS     (ACTION, TCH_SPACE)
  UNHANDLED_CLASS     (ACTION, TCH_TEXT)
  UNHANDLED_CLASS     (ACTION, TCH_WALL)
  UNHANDLED_CLASS     (ACTION, TGrupoPuntos)
  UNHANDLED_CLASS     (ACTION, VAACIMAGEINVENTORY)
  UNHANDLED_CLASS     (ACTION, VAACXREFPANELOBJECT)
