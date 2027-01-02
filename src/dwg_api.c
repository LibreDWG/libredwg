/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2013,2018-2025 Free Software Foundation, Inc.              */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * dwg_api.c: external C API
 *
 * written by Gaganjyot Singh
 * modified by Reini Urban
 */

#include "config.h"
#ifdef HAVE_SINCOS
#  define _GNU_SOURCE 1
#endif
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <math.h>
#include <time.h>
#include <ctype.h>
#include <assert.h>
#include <stdarg.h>
#ifdef HAVE_WCTYPE_H
#  include <wctype.h>
#endif
#ifdef HAVE_MALLOC_H
#  include <malloc.h>
#endif

#include "dwg.h"
#define _DWG_API_C
#include "common.h"
#define DWG_LOGLEVEL loglevel
#include "logging.h"
#include "dwg_api.h"

#include "bits.h"
#include "classes.h"
#include "decode.h"
#include "encode.h"
#include "geom.h"
#include "acis.h"
#include "hash.h"

#undef NEED_VPORT_FOR_MODEL_LAYOUT

static unsigned nodeid = 0;

/* Non-public imports */
/* I don't want to export these. */
BITCODE_H dwg_find_tablehandle_silent (Dwg_Data *restrict dwg,
                                       const char *restrict name,
                                       const char *restrict table);
/* Initialization hack only */
void dwg_set_next_hdl (Dwg_Data *dwg, BITCODE_RLL value);
void dwg_set_next_objhandle (Dwg_Object *obj);
void ordered_ref_sort (Dwg_Data *dwg);
/* from dxfclasses */
int dwg_dxfclass_require (Dwg_Data *restrict dwg,
                          const char *restrict dxfname);

// #ifdef USE_WRITE
/* internally used only by dwg_add_POLYLINE* only */
// fixme: Dwg_Entity_POLYLINE_2D* as 1st owner arg
Dwg_Entity_VERTEX_2D *
dwg_add_VERTEX_2D (Dwg_Entity_POLYLINE_2D *restrict pline,
                   const dwg_point_2d *restrict point) __nonnull_all;
Dwg_Entity_VERTEX_3D *
dwg_add_VERTEX_3D (Dwg_Entity_POLYLINE_3D *restrict pline,
                   const dwg_point_3d *restrict point) __nonnull_all;
Dwg_Entity_VERTEX_MESH *
dwg_add_VERTEX_MESH (Dwg_Entity_POLYLINE_MESH *restrict pline,
                     const dwg_point_3d *restrict point) __nonnull_all;
Dwg_Entity_VERTEX_PFACE *
dwg_add_VERTEX_PFACE (Dwg_Entity_POLYLINE_PFACE *restrict pline,
                      const dwg_point_3d *restrict point) __nonnull_all;
Dwg_Entity_VERTEX_PFACE_FACE *
dwg_add_VERTEX_PFACE_FACE (Dwg_Entity_POLYLINE_PFACE *restrict pline,
                           const dwg_face vertind) __nonnull_all;

// #endif

/* Generic version api. dwg_api_version_string and dwg_api_package_string are
   in the generated version.c, so that the other objects do not depend on the
   version */
EXPORT int
dwg_api_version (void)
{
  return LIBREDWG_VERSION;
}
EXPORT int
dwg_api_version_major (void)
{
  return LIBREDWG_VERSION_MAJOR;
}
EXPORT int
dwg_api_version_minor (void)
{
  return LIBREDWG_VERSION_MINOR;
}
EXPORT bool
dwg_api_version_is_release (void)
{
#ifdef IS_RELEASE
  const char *s = dwg_api_version_string ();
  int count_dots = 0; // 0.13.3 vs 0.13.3.7539.2_0c711
  if (!s)
    return false;
  while (*s)
    {
      if (*s == '.')
        count_dots++;
      s++;
    }
  return count_dots < 3; // not patched, has a tag.
#else
  return false;
#endif
}
EXPORT const char *
dwg_api_so_version (void)
{
  return LIBREDWG_SO_VERSION;
}

/**
 * Return an object fieldvalue
 */
#ifndef HAVE_NONNULL
#  define dwg_get_OBJECT(name, OBJECT)                                        \
    EXPORT bool dwg_get_##OBJECT (const dwg_##name *restrict name,            \
                                  const char *restrict fieldname,             \
                                  void *restrict out)                         \
    {                                                                         \
      if (name && fieldname && out)                                           \
        return dwg_dynapi_entity_value ((void *)name, #OBJECT, fieldname,     \
                                        out, NULL);                           \
      else                                                                    \
        return false;                                                         \
    }                                                                         \
    EXPORT bool dwg_set_##OBJECT (const dwg_##name *restrict name,            \
                                  const char *restrict fieldname,             \
                                  void *restrict value)                       \
    {                                                                         \
      if (name && fieldname && value)                                         \
        return dwg_dynapi_entity_set_value ((void *)name, #OBJECT, fieldname, \
                                            value, 0);                        \
      else                                                                    \
        return false;                                                         \
    }
#else
#  define dwg_get_OBJECT(name, OBJECT)                                        \
    EXPORT bool dwg_get_##OBJECT (const dwg_##name *restrict name,            \
                                  const char *restrict fieldname,             \
                                  void *restrict out)                         \
    {                                                                         \
      return dwg_dynapi_entity_value ((void *)name, #OBJECT, fieldname, out,  \
                                      NULL);                                  \
    }                                                                         \
    EXPORT bool dwg_set_##OBJECT (const dwg_##name *restrict name,            \
                                  const char *restrict fieldname,             \
                                  void *restrict value)                       \
    {                                                                         \
      return dwg_dynapi_entity_set_value ((void *)name, #OBJECT, fieldname,   \
                                          value, 0);                          \
    }
#endif

#ifdef __AFL_COMPILER
// clang-format: off

/* Most API functions are now auto-generated, but excluded
   from afl-fuzz, because there would be too many.
   These are the exceptions, needed in dwgwrite, ... */

EXPORT
dwg_get_OBJECT (ent_circle, CIRCLE)
dwg_get_OBJECT (ent_line, LINE)

CAST_DWG_OBJECT_TO_ENTITY (INSERT)
CAST_DWG_OBJECT_TO_ENTITY (LINE)
CAST_DWG_OBJECT_TO_ENTITY (CIRCLE)
CAST_DWG_OBJECT_TO_ENTITY (TEXT)
CAST_DWG_OBJECT_TO_ENTITY (ARC)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_2D)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_3D)
CAST_DWG_OBJECT_TO_OBJECT (BLOCK_HEADER)

// clang-format: on
#endif

#ifndef __AFL_COMPILER

// clang-format: off
dwg_get_OBJECT (ent__3dface, _3DFACE)
dwg_get_OBJECT (ent__3dsolid, _3DSOLID)
dwg_get_OBJECT (ent_arc, ARC)
dwg_get_OBJECT (ent_attdef, ATTDEF)
dwg_get_OBJECT (ent_attrib, ATTRIB)
dwg_get_OBJECT (ent_block, BLOCK)
dwg_get_OBJECT (ent_circle, CIRCLE)
dwg_get_OBJECT (ent_dim_aligned, DIMENSION_ALIGNED)
dwg_get_OBJECT (ent_dim_ang2ln, DIMENSION_ANG2LN)
dwg_get_OBJECT (ent_dim_ang3pt, DIMENSION_ANG3PT)
dwg_get_OBJECT (ent_dim_diameter, DIMENSION_DIAMETER)
dwg_get_OBJECT (ent_dim_linear, DIMENSION_LINEAR)
dwg_get_OBJECT (ent_dim_ordinate, DIMENSION_ORDINATE)
dwg_get_OBJECT (ent_dim_radius, DIMENSION_RADIUS)
dwg_get_OBJECT (ent_ellipse, ELLIPSE)
dwg_get_OBJECT (ent_endblk, ENDBLK)
dwg_get_OBJECT (ent_insert, INSERT)
dwg_get_OBJECT (ent_leader, LEADER)
dwg_get_OBJECT (ent_line, LINE)
dwg_get_OBJECT (ent_load, LOAD)
dwg_get_OBJECT (ent_minsert, MINSERT)
dwg_get_OBJECT (ent_mline, MLINE)
dwg_get_OBJECT (ent_mtext, MTEXT)
dwg_get_OBJECT (ent_oleframe, OLEFRAME)
dwg_get_OBJECT (ent_point, POINT)
dwg_get_OBJECT (ent_polyline_2d, POLYLINE_2D)
dwg_get_OBJECT (ent_polyline_3d, POLYLINE_3D)
dwg_get_OBJECT (ent_polyline_mesh, POLYLINE_MESH)
dwg_get_OBJECT (ent_polyline_pface, POLYLINE_PFACE)
dwg_get_OBJECT (ent_proxy_entity, PROXY_ENTITY)
dwg_get_OBJECT (ent_ray, RAY)
dwg_get_OBJECT (ent_seqend, SEQEND)
dwg_get_OBJECT (ent_shape, SHAPE)
dwg_get_OBJECT (ent_solid, SOLID)
dwg_get_OBJECT (ent_spline, SPLINE)
dwg_get_OBJECT (ent_text, TEXT)
dwg_get_OBJECT (ent_tolerance, TOLERANCE)
dwg_get_OBJECT (ent_trace, TRACE)
dwg_get_OBJECT (ent_unknown_ent, UNKNOWN_ENT)
dwg_get_OBJECT (ent_vertex_2d, VERTEX_2D)
dwg_get_OBJECT (ent_vertex_3d, VERTEX_3D)
dwg_get_OBJECT (ent_vert_pface_face, VERTEX_PFACE_FACE)
dwg_get_OBJECT (ent_viewport, VIEWPORT)

/* Start auto-generated content. Do not touch. */
// clang-format: off
/* untyped > 500 */
dwg_get_OBJECT (ent_acidblockreference, ACIDBLOCKREFERENCE)
dwg_get_OBJECT (ent_arc_dimension, ARC_DIMENSION)
dwg_get_OBJECT (ent_camera, CAMERA)
dwg_get_OBJECT (ent_dgnunderlay, DGNUNDERLAY)
dwg_get_OBJECT (ent_dwfunderlay, DWFUNDERLAY)
dwg_get_OBJECT (ent_endrep, ENDREP)
dwg_get_OBJECT (ent_hatch, HATCH)
dwg_get_OBJECT (ent_image, IMAGE)
dwg_get_OBJECT (ent_jump, JUMP)
dwg_get_OBJECT (ent_light, LIGHT)
dwg_get_OBJECT (ent_lwpline, LWPOLYLINE)
dwg_get_OBJECT (ent_mesh, MESH)
dwg_get_OBJECT (ent_mleader, MULTILEADER)
dwg_get_OBJECT (ent_ole2frame, OLE2FRAME)
dwg_get_OBJECT (ent_pdfunderlay, PDFUNDERLAY)
dwg_get_OBJECT (ent_repeat, REPEAT)
dwg_get_OBJECT (ent_sectionobject, SECTIONOBJECT)
dwg_get_OBJECT (ent_table, TABLE)
dwg_get_OBJECT (ent_wipeout, WIPEOUT)
/* unstable */
dwg_get_OBJECT (ent_acamcompent, ACAMCOMPENT)
dwg_get_OBJECT (ent_acamcompentclone, ACAMCOMPENTCLONE)
dwg_get_OBJECT (ent_acamgholechartcompletetable, ACAMGHOLECHARTCOMPLETETABLE)
dwg_get_OBJECT (ent_acamgholechartorigin, ACAMGHOLECHARTORIGIN)
dwg_get_OBJECT (ent_acamgholechartoverviewtable, ACAMGHOLECHARTOVERVIEWTABLE)
dwg_get_OBJECT (ent_acamgholechartpoint, ACAMGHOLECHARTPOINT)
dwg_get_OBJECT (ent_acidcomplexentity, ACIDCOMPLEXENTITY)
dwg_get_OBJECT (ent_acidviewarc, ACIDVIEWARC)
dwg_get_OBJECT (ent_acidviewcircle, ACIDVIEWCIRCLE)
dwg_get_OBJECT (ent_acidviewellipse, ACIDVIEWELLIPSE)
dwg_get_OBJECT (ent_acidviewline, ACIDVIEWLINE)
dwg_get_OBJECT (ent_acidviewspline, ACIDVIEWSPLINE)
dwg_get_OBJECT (ent_acmballoon, ACMBALLOON)
dwg_get_OBJECT (ent_acmdatumid, ACMDATUMID)
dwg_get_OBJECT (ent_acmdatumtarget, ACMDATUMTARGET)
dwg_get_OBJECT (ent_acmfcframe, ACMFCFRAME)
dwg_get_OBJECT (ent_acmfeatid, ACMFEATID)
dwg_get_OBJECT (ent_acmjoint, ACMJOINT)
dwg_get_OBJECT (ent_acmpartlist, ACMPARTLIST)
dwg_get_OBJECT (ent_acmpartref, ACMPARTREF)
dwg_get_OBJECT (ent_acmsurfsym, ACMSURFSYM)
dwg_get_OBJECT (ent_acmtapersym, ACMTAPERSYM)
dwg_get_OBJECT (ent_acmweldsym, ACMWELDSYM)
dwg_get_OBJECT (ent_aecc_cogo_point, AECC_COGO_POINT)
dwg_get_OBJECT (ent_aecc_graph_profile_network_part, AECC_GRAPH_PROFILE_NETWORK_PART)
dwg_get_OBJECT (ent_aecc_interference, AECC_INTERFERENCE)
dwg_get_OBJECT (ent_aecc_interference_check, AECC_INTERFERENCE_CHECK)
dwg_get_OBJECT (ent_aecc_network, AECC_NETWORK)
dwg_get_OBJECT (ent_aecc_network_base, AECC_NETWORK_BASE)
dwg_get_OBJECT (ent_aecc_network_part, AECC_NETWORK_PART)
dwg_get_OBJECT (ent_aecc_network_part_connector, AECC_NETWORK_PART_CONNECTOR)
dwg_get_OBJECT (ent_aecc_part_profile_label, AECC_PART_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_part_section_label, AECC_PART_SECTION_LABEL)
dwg_get_OBJECT (ent_aecc_pipe, AECC_PIPE)
dwg_get_OBJECT (ent_aecc_pipe_label, AECC_PIPE_LABEL)
dwg_get_OBJECT (ent_aecc_pipe_profile_label, AECC_PIPE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_pipe_section_label, AECC_PIPE_SECTION_LABEL)
dwg_get_OBJECT (ent_aecc_roadwaystate, AECC_ROADWAYSTATE)
dwg_get_OBJECT (ent_aecc_sampleline_labeling, AECC_SAMPLELINE_LABELING)
dwg_get_OBJECT (ent_aecc_section_gradebreak_label_group, AECC_SECTION_GRADEBREAK_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_section_label_group, AECC_SECTION_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_section_minor_offset_label_group, AECC_SECTION_MINOR_OFFSET_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_section_offset_label_group, AECC_SECTION_OFFSET_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_section_pipe_network, AECC_SECTION_PIPE_NETWORK)
dwg_get_OBJECT (ent_aecc_section_segment_label_group, AECC_SECTION_SEGMENT_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_sheet, AECC_SHEET)
dwg_get_OBJECT (ent_aecc_spanning_pipe_label, AECC_SPANNING_PIPE_LABEL)
dwg_get_OBJECT (ent_aecc_spanning_pipe_profile_label, AECC_SPANNING_PIPE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_structure, AECC_STRUCTURE)
dwg_get_OBJECT (ent_aecc_structure_label, AECC_STRUCTURE_LABEL)
dwg_get_OBJECT (ent_aecc_structure_profile_label, AECC_STRUCTURE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_structure_section_label, AECC_STRUCTURE_SECTION_LABEL)
dwg_get_OBJECT (ent_aec_door, AEC_DOOR)
dwg_get_OBJECT (ent_aec_polygon, AEC_POLYGON)
dwg_get_OBJECT (ent_aec_wall, AEC_WALL)
dwg_get_OBJECT (ent_aec_window, AEC_WINDOW)
dwg_get_OBJECT (ent_alignmentparameterentity, ALIGNMENTPARAMETERENTITY)
dwg_get_OBJECT (ent_amdtannotationlabel, AMDTANNOTATIONLABEL)
dwg_get_OBJECT (ent_amdtdetailsym, AMDTDETAILSYM)
dwg_get_OBJECT (ent_amdtdetailsymlabel, AMDTDETAILSYMLABEL)
dwg_get_OBJECT (ent_amdtedgesym, AMDTEDGESYM)
dwg_get_OBJECT (ent_amdtnote, AMDTNOTE)
dwg_get_OBJECT (ent_amdtsectionsym, AMDTSECTIONSYM)
dwg_get_OBJECT (ent_amdtsectionsymlabel, AMDTSECTIONSYMLABEL)
dwg_get_OBJECT (ent_arcalignedtext, ARCALIGNEDTEXT)
dwg_get_OBJECT (ent_basepointparameterentity, BASEPOINTPARAMETERENTITY)
dwg_get_OBJECT (ent_detailboundary, DETAILBOUNDARY)
dwg_get_OBJECT (ent_extrudedsurface, EXTRUDEDSURFACE)
dwg_get_OBJECT (ent_flipgripentity, FLIPGRIPENTITY)
dwg_get_OBJECT (ent_flipparameterentity, FLIPPARAMETERENTITY)
dwg_get_OBJECT (ent_geopositionmarker, GEOPOSITIONMARKER)
dwg_get_OBJECT (ent_helix, HELIX)
dwg_get_OBJECT (ent_large_radial_dimension, LARGE_RADIAL_DIMENSION)
dwg_get_OBJECT (ent_layoutprintconfig, LAYOUTPRINTCONFIG)
dwg_get_OBJECT (ent_lineargripentity, LINEARGRIPENTITY)
dwg_get_OBJECT (ent_linearparameterentity, LINEARPARAMETERENTITY)
dwg_get_OBJECT (ent_loftedsurface, LOFTEDSURFACE)
dwg_get_OBJECT (ent_mpolygon, MPOLYGON)
dwg_get_OBJECT (ent_navisworksmodel, NAVISWORKSMODEL)
dwg_get_OBJECT (ent_nurbsurface, NURBSURFACE)
dwg_get_OBJECT (ent_planesurface, PLANESURFACE)
dwg_get_OBJECT (ent_pointcloud, POINTCLOUD)
dwg_get_OBJECT (ent_pointcloudex, POINTCLOUDEX)
dwg_get_OBJECT (ent_pointparameterentity, POINTPARAMETERENTITY)
dwg_get_OBJECT (ent_polargripentity, POLARGRIPENTITY)
dwg_get_OBJECT (ent_revolvedsurface, REVOLVEDSURFACE)
dwg_get_OBJECT (ent_rotationgripentity, ROTATIONGRIPENTITY)
dwg_get_OBJECT (ent_rotationparameterentity, ROTATIONPARAMETERENTITY)
dwg_get_OBJECT (ent_rtext, RTEXT)
dwg_get_OBJECT (ent_sectionline, SECTIONLINE)
dwg_get_OBJECT (ent_stdpart2d, STDPART2D)
dwg_get_OBJECT (ent_surface, SURFACE)
dwg_get_OBJECT (ent_sweptsurface, SWEPTSURFACE)
dwg_get_OBJECT (ent_viewrepblockreference, VIEWREPBLOCKREFERENCE)
dwg_get_OBJECT (ent_viewrepimage, VIEWREPIMAGE)
dwg_get_OBJECT (ent_visibilitygripentity, VISIBILITYGRIPENTITY)
dwg_get_OBJECT (ent_visibilityparameterentity, VISIBILITYPARAMETERENTITY)
dwg_get_OBJECT (ent_xygripentity, XYGRIPENTITY)
dwg_get_OBJECT (ent_xyparameterentity, XYPARAMETERENTITY)
#  ifdef DEBUG_CLASSES
dwg_get_OBJECT (ent_acdmviewgeom, ACDMVIEWGEOM)
dwg_get_OBJECT (ent_acdmvwedarc, ACDMVWEDARC)
dwg_get_OBJECT (ent_acdmvwedcirc, ACDMVWEDCIRC)
dwg_get_OBJECT (ent_acdmvwedellipse, ACDMVWEDELLIPSE)
dwg_get_OBJECT (ent_acdmvwedline, ACDMVWEDLINE)
dwg_get_OBJECT (ent_acdmvwedspline, ACDMVWEDSPLINE)
dwg_get_OBJECT (ent_aeccu_col_block, AECCU_COL_BLOCK)
dwg_get_OBJECT (ent_aeccu_col_connector, AECCU_COL_CONNECTOR)
dwg_get_OBJECT (ent_aeccu_col_con_coincident, AECCU_COL_CON_COINCIDENT)
dwg_get_OBJECT (ent_aeccu_col_con_concentric, AECCU_COL_CON_CONCENTRIC)
dwg_get_OBJECT (ent_aeccu_col_con_equal_distance, AECCU_COL_CON_EQUAL_DISTANCE)
dwg_get_OBJECT (ent_aeccu_col_con_equal_radius, AECCU_COL_CON_EQUAL_RADIUS)
dwg_get_OBJECT (ent_aeccu_col_con_midpoint, AECCU_COL_CON_MIDPOINT)
dwg_get_OBJECT (ent_aeccu_col_con_normal, AECCU_COL_CON_NORMAL)
dwg_get_OBJECT (ent_aeccu_col_con_parallel, AECCU_COL_CON_PARALLEL)
dwg_get_OBJECT (ent_aeccu_col_con_perpendicular, AECCU_COL_CON_PERPENDICULAR)
dwg_get_OBJECT (ent_aeccu_col_con_symmetric, AECCU_COL_CON_SYMMETRIC)
dwg_get_OBJECT (ent_aeccu_col_con_tangent, AECCU_COL_CON_TANGENT)
dwg_get_OBJECT (ent_aeccu_col_dim_angle, AECCU_COL_DIM_ANGLE)
dwg_get_OBJECT (ent_aeccu_col_dim_diameter, AECCU_COL_DIM_DIAMETER)
dwg_get_OBJECT (ent_aeccu_col_dim_distance, AECCU_COL_DIM_DISTANCE)
dwg_get_OBJECT (ent_aeccu_col_dim_length, AECCU_COL_DIM_LENGTH)
dwg_get_OBJECT (ent_aeccu_col_dim_major_radius, AECCU_COL_DIM_MAJOR_RADIUS)
dwg_get_OBJECT (ent_aeccu_col_dim_minor_radius, AECCU_COL_DIM_MINOR_RADIUS)
dwg_get_OBJECT (ent_aeccu_col_dim_radius, AECCU_COL_DIM_RADIUS)
dwg_get_OBJECT (ent_aeccu_col_geometry_circarc2d, AECCU_COL_GEOMETRY_CIRCARC2D)
dwg_get_OBJECT (ent_aeccu_col_geometry_elliparc2d, AECCU_COL_GEOMETRY_ELLIPARC2D)
dwg_get_OBJECT (ent_aeccu_col_geometry_line2d, AECCU_COL_GEOMETRY_LINE2D)
dwg_get_OBJECT (ent_aeccu_col_geometry_point2d, AECCU_COL_GEOMETRY_POINT2D)
dwg_get_OBJECT (ent_aeccu_col_layoutdata, AECCU_COL_LAYOUTDATA)
dwg_get_OBJECT (ent_aeccu_col_modifier_add, AECCU_COL_MODIFIER_ADD)
dwg_get_OBJECT (ent_aeccu_col_modifier_cutplane, AECCU_COL_MODIFIER_CUTPLANE)
dwg_get_OBJECT (ent_aeccu_col_modifier_extrusion, AECCU_COL_MODIFIER_EXTRUSION)
dwg_get_OBJECT (ent_aeccu_col_modifier_group, AECCU_COL_MODIFIER_GROUP)
dwg_get_OBJECT (ent_aeccu_col_modifier_path, AECCU_COL_MODIFIER_PATH)
dwg_get_OBJECT (ent_aeccu_col_modifier_subtract, AECCU_COL_MODIFIER_SUBTRACT)
dwg_get_OBJECT (ent_aeccu_col_modifier_transition, AECCU_COL_MODIFIER_TRANSITION)
dwg_get_OBJECT (ent_aeccu_col_profile, AECCU_COL_PROFILE)
dwg_get_OBJECT (ent_aeccu_col_workplane, AECCU_COL_WORKPLANE)
dwg_get_OBJECT (ent_aeccu_col_workplane_ref, AECCU_COL_WORKPLANE_REF)
dwg_get_OBJECT (ent_aecc_alignment, AECC_ALIGNMENT)
dwg_get_OBJECT (ent_aecc_alignment_cant_label_group, AECC_ALIGNMENT_CANT_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_alignment_curve_label, AECC_ALIGNMENT_CURVE_LABEL)
dwg_get_OBJECT (ent_aecc_alignment_designspeed_labeling, AECC_ALIGNMENT_DESIGNSPEED_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_geompoint_labeling, AECC_ALIGNMENT_GEOMPOINT_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_indexed_pi_label, AECC_ALIGNMENT_INDEXED_PI_LABEL)
dwg_get_OBJECT (ent_aecc_alignment_labeling, AECC_ALIGNMENT_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_minor_station_labeling, AECC_ALIGNMENT_MINOR_STATION_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_pi_label, AECC_ALIGNMENT_PI_LABEL)
dwg_get_OBJECT (ent_aecc_alignment_pi_labeling, AECC_ALIGNMENT_PI_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_spiral_label, AECC_ALIGNMENT_SPIRAL_LABEL)
dwg_get_OBJECT (ent_aecc_alignment_staequ_labeling, AECC_ALIGNMENT_STAEQU_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_station_labeling, AECC_ALIGNMENT_STATION_LABELING)
dwg_get_OBJECT (ent_aecc_alignment_superelevation_label_group, AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_alignment_table, AECC_ALIGNMENT_TABLE)
dwg_get_OBJECT (ent_aecc_alignment_tangent_label, AECC_ALIGNMENT_TANGENT_LABEL)
dwg_get_OBJECT (ent_aecc_alignment_vageompoint_labeling, AECC_ALIGNMENT_VAGEOMPOINT_LABELING)
dwg_get_OBJECT (ent_aecc_appurtenance, AECC_APPURTENANCE)
dwg_get_OBJECT (ent_aecc_appurtenance_label, AECC_APPURTENANCE_LABEL)
dwg_get_OBJECT (ent_aecc_appurtenance_profile_label, AECC_APPURTENANCE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_assembly, AECC_ASSEMBLY)
dwg_get_OBJECT (ent_aecc_auto_corridor_feature_line, AECC_AUTO_CORRIDOR_FEATURE_LINE)
dwg_get_OBJECT (ent_aecc_auto_feature_labeling, AECC_AUTO_FEATURE_LABELING)
dwg_get_OBJECT (ent_aecc_auto_feature_line, AECC_AUTO_FEATURE_LINE)
dwg_get_OBJECT (ent_aecc_buildingsite, AECC_BUILDINGSITE)
dwg_get_OBJECT (ent_aecc_cant_band_labelgroup, AECC_CANT_BAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_cant_diagram_view, AECC_CANT_DIAGRAM_VIEW)
dwg_get_OBJECT (ent_aecc_catchment, AECC_CATCHMENT)
dwg_get_OBJECT (ent_aecc_catchmentarea_label, AECC_CATCHMENTAREA_LABEL)
dwg_get_OBJECT (ent_aecc_civilbasestate, AECC_CIVILBASESTATE)
dwg_get_OBJECT (ent_aecc_cogo_band_labelgroup, AECC_COGO_BAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_contour, AECC_CONTOUR)
dwg_get_OBJECT (ent_aecc_corridor, AECC_CORRIDOR)
dwg_get_OBJECT (ent_aecc_crossing_pressure_pipe_profile_label, AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_crossing__pipe_profile_label, AECC_CROSSING__PIPE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_csvgrid, AECC_CSVGRID)
dwg_get_OBJECT (ent_aecc_curve_table, AECC_CURVE_TABLE)
dwg_get_OBJECT (ent_aecc_distance_band_labelgroup, AECC_DISTANCE_BAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_entity, AECC_ENTITY)
dwg_get_OBJECT (ent_aecc_feature, AECC_FEATURE)
dwg_get_OBJECT (ent_aecc_feature_label, AECC_FEATURE_LABEL)
dwg_get_OBJECT (ent_aecc_feature_line, AECC_FEATURE_LINE)
dwg_get_OBJECT (ent_aecc_fitting, AECC_FITTING)
dwg_get_OBJECT (ent_aecc_fitting_label, AECC_FITTING_LABEL)
dwg_get_OBJECT (ent_aecc_fitting_profile_label, AECC_FITTING_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_flowpath_label, AECC_FLOWPATH_LABEL)
dwg_get_OBJECT (ent_aecc_general_note_label, AECC_GENERAL_NOTE_LABEL)
dwg_get_OBJECT (ent_aecc_general_segment_label, AECC_GENERAL_SEGMENT_LABEL)
dwg_get_OBJECT (ent_aecc_geo, AECC_GEO)
dwg_get_OBJECT (ent_aecc_geo_aec, AECC_GEO_AEC)
dwg_get_OBJECT (ent_aecc_grading, AECC_GRADING)
dwg_get_OBJECT (ent_aecc_graph, AECC_GRAPH)
dwg_get_OBJECT (ent_aecc_graph_profile_pressure_part, AECC_GRAPH_PROFILE_PRESSURE_PART)
dwg_get_OBJECT (ent_aecc_graph_section_view, AECC_GRAPH_SECTION_VIEW)
dwg_get_OBJECT (ent_aecc_grid_surface, AECC_GRID_SURFACE)
dwg_get_OBJECT (ent_aecc_horizontalgeometryband_labelgroup, AECC_HORIZONTALGEOMETRYBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_intersection, AECC_INTERSECTION)
dwg_get_OBJECT (ent_aecc_intersection_base, AECC_INTERSECTION_BASE)
dwg_get_OBJECT (ent_aecc_intersection_location_label, AECC_INTERSECTION_LOCATION_LABEL)
dwg_get_OBJECT (ent_aecc_label, AECC_LABEL)
dwg_get_OBJECT (ent_aecc_labeling, AECC_LABELING)
dwg_get_OBJECT (ent_aecc_legend_table, AECC_LEGEND_TABLE)
dwg_get_OBJECT (ent_aecc_line_table, AECC_LINE_TABLE)
dwg_get_OBJECT (ent_aecc_masshaulline, AECC_MASSHAULLINE)
dwg_get_OBJECT (ent_aecc_mass_haul_view, AECC_MASS_HAUL_VIEW)
dwg_get_OBJECT (ent_aecc_matchline, AECC_MATCHLINE)
dwg_get_OBJECT (ent_aecc_matchline_label_group, AECC_MATCHLINE_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_offset_elevation_label, AECC_OFFSET_ELEVATION_LABEL)
dwg_get_OBJECT (ent_aecc_parcel, AECC_PARCEL)
dwg_get_OBJECT (ent_aecc_parcel_face_label, AECC_PARCEL_FACE_LABEL)
dwg_get_OBJECT (ent_aecc_parcel_segment, AECC_PARCEL_SEGMENT)
dwg_get_OBJECT (ent_aecc_parcel_segment_label, AECC_PARCEL_SEGMENT_LABEL)
dwg_get_OBJECT (ent_aecc_parcel_segment_table, AECC_PARCEL_SEGMENT_TABLE)
dwg_get_OBJECT (ent_aecc_parcel_table, AECC_PARCEL_TABLE)
dwg_get_OBJECT (ent_aecc_pipenetworkband_labelgroup, AECC_PIPENETWORKBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_pipe_structure_table, AECC_PIPE_STRUCTURE_TABLE)
dwg_get_OBJECT (ent_aecc_planprod, AECC_PLANPROD)
dwg_get_OBJECT (ent_aecc_point, AECC_POINT)
dwg_get_OBJECT (ent_aecc_point_group, AECC_POINT_GROUP)
dwg_get_OBJECT (ent_aecc_point_table, AECC_POINT_TABLE)
dwg_get_OBJECT (ent_aecc_ppressurenetworkband_labelgroup, AECC_PPRESSURENETWORKBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_pressurepart_label, AECC_PRESSUREPART_LABEL)
dwg_get_OBJECT (ent_aecc_pressurepipe, AECC_PRESSUREPIPE)
dwg_get_OBJECT (ent_aecc_pressurepipes_network, AECC_PRESSUREPIPES_NETWORK)
dwg_get_OBJECT (ent_aecc_pressurepipe_label, AECC_PRESSUREPIPE_LABEL)
dwg_get_OBJECT (ent_aecc_pressure_part, AECC_PRESSURE_PART)
dwg_get_OBJECT (ent_aecc_pressure_part_section_label, AECC_PRESSURE_PART_SECTION_LABEL)
dwg_get_OBJECT (ent_aecc_pressure_part_table, AECC_PRESSURE_PART_TABLE)
dwg_get_OBJECT (ent_aecc_pressure_pipe_profile_label, AECC_PRESSURE_PIPE_PROFILE_LABEL)
dwg_get_OBJECT (ent_aecc_pressure_pipe_section_label, AECC_PRESSURE_PIPE_SECTION_LABEL)
dwg_get_OBJECT (ent_aecc_profile, AECC_PROFILE)
dwg_get_OBJECT (ent_aecc_profileband_labelgroup, AECC_PROFILEBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_profiledataband_labelgroup, AECC_PROFILEDATABAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_profileprojection_label, AECC_PROFILEPROJECTION_LABEL)
dwg_get_OBJECT (ent_aecc_profile_crossing, AECC_PROFILE_CROSSING)
dwg_get_OBJECT (ent_aecc_profile_crossing_label, AECC_PROFILE_CROSSING_LABEL)
dwg_get_OBJECT (ent_aecc_profile_projection, AECC_PROFILE_PROJECTION)
dwg_get_OBJECT (ent_aecc_profile_view, AECC_PROFILE_VIEW)
dwg_get_OBJECT (ent_aecc_profile_view_depth_label, AECC_PROFILE_VIEW_DEPTH_LABEL)
dwg_get_OBJECT (ent_aecc_quantity_takeoff_aggregate_table, AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE)
dwg_get_OBJECT (ent_aecc_quantity_takeoff_material_section, AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION)
dwg_get_OBJECT (ent_aecc_runtimestate, AECC_RUNTIMESTATE)
dwg_get_OBJECT (ent_aecc_sample_line, AECC_SAMPLE_LINE)
dwg_get_OBJECT (ent_aecc_sample_line_group, AECC_SAMPLE_LINE_GROUP)
dwg_get_OBJECT (ent_aecc_section, AECC_SECTION)
dwg_get_OBJECT (ent_aecc_sectionaldtaband_labelgroup, AECC_SECTIONALDTABAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_sectionband_labelgroup, AECC_SECTIONBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_sectiondataband_labelgroup, AECC_SECTIONDATABAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_sectionsegmentband_labelgroup, AECC_SECTIONSEGMENTBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_section_corridor, AECC_SECTION_CORRIDOR)
dwg_get_OBJECT (ent_aecc_section_corridor_point_label_group, AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_section_crossing_label, AECC_SECTION_CROSSING_LABEL)
dwg_get_OBJECT (ent_aecc_section_pressurepipe_network, AECC_SECTION_PRESSUREPIPE_NETWORK)
dwg_get_OBJECT (ent_aecc_section_projection, AECC_SECTION_PROJECTION)
dwg_get_OBJECT (ent_aecc_section_projection_label, AECC_SECTION_PROJECTION_LABEL)
dwg_get_OBJECT (ent_aecc_section_view_depth_label, AECC_SECTION_VIEW_DEPTH_LABEL)
dwg_get_OBJECT (ent_aecc_section_view_quantity_takeoff_table, AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
dwg_get_OBJECT (ent_aecc_speed_band_labelgroup, AECC_SPEED_BAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_station_elevation_label, AECC_STATION_ELEVATION_LABEL)
dwg_get_OBJECT (ent_aecc_station_offset_label, AECC_STATION_OFFSET_LABEL)
dwg_get_OBJECT (ent_aecc_subassembly, AECC_SUBASSEMBLY)
dwg_get_OBJECT (ent_aecc_superelevationband_labelgroup, AECC_SUPERELEVATIONBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_superelevation_diagram_view, AECC_SUPERELEVATION_DIAGRAM_VIEW)
dwg_get_OBJECT (ent_aecc_surface, AECC_SURFACE)
dwg_get_OBJECT (ent_aecc_surface_contour_labeling, AECC_SURFACE_CONTOUR_LABELING)
dwg_get_OBJECT (ent_aecc_surface_elevation_label, AECC_SURFACE_ELEVATION_LABEL)
dwg_get_OBJECT (ent_aecc_surface_slope_label, AECC_SURFACE_SLOPE_LABEL)
dwg_get_OBJECT (ent_aecc_survery_figure_label, AECC_SURVERY_FIGURE_LABEL)
dwg_get_OBJECT (ent_aecc_svfigure, AECC_SVFIGURE)
dwg_get_OBJECT (ent_aecc_svfigure_segment_label, AECC_SVFIGURE_SEGMENT_LABEL)
dwg_get_OBJECT (ent_aecc_svnetwork, AECC_SVNETWORK)
dwg_get_OBJECT (ent_aecc_table, AECC_TABLE)
dwg_get_OBJECT (ent_aecc_tin_surface, AECC_TIN_SURFACE)
dwg_get_OBJECT (ent_aecc_valignment_crestcurve_label_group, AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_valignment_labelgroup, AECC_VALIGNMENT_LABELGROUP)
dwg_get_OBJECT (ent_aecc_valignment_labeling, AECC_VALIGNMENT_LABELING)
dwg_get_OBJECT (ent_aecc_valignment_line_label_group, AECC_VALIGNMENT_LINE_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_valignment_minor_station_labelgroup, AECC_VALIGNMENT_MINOR_STATION_LABELGROUP)
dwg_get_OBJECT (ent_aecc_valignment_pvi_label_group, AECC_VALIGNMENT_PVI_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_valignment_sagcurve_label_group, AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_valignment_station_label_group, AECC_VALIGNMENT_STATION_LABEL_GROUP)
dwg_get_OBJECT (ent_aecc_verticalgeometryband_labelgroup, AECC_VERTICALGEOMETRYBAND_LABELGROUP)
dwg_get_OBJECT (ent_aecc_viewframe, AECC_VIEWFRAME)
dwg_get_OBJECT (ent_aecc_viewframe_label_group, AECC_VIEWFRAME_LABEL_GROUP)
dwg_get_OBJECT (ent_aecs_member, AECS_MEMBER)
dwg_get_OBJECT (ent_aec_2d_section, AEC_2D_SECTION)
dwg_get_OBJECT (ent_aec_area, AEC_AREA)
dwg_get_OBJECT (ent_aec_areagroup, AEC_AREAGROUP)
dwg_get_OBJECT (ent_aec_bdg_elevline, AEC_BDG_ELEVLINE)
dwg_get_OBJECT (ent_aec_bdg_section, AEC_BDG_SECTION)
dwg_get_OBJECT (ent_aec_bdg_sectionline, AEC_BDG_SECTIONLINE)
dwg_get_OBJECT (ent_aec_block_ref, AEC_BLOCK_REF)
dwg_get_OBJECT (ent_aec_camera, AEC_CAMERA)
dwg_get_OBJECT (ent_aec_ceiling_grid, AEC_CEILING_GRID)
dwg_get_OBJECT (ent_aec_cell_layout_tool, AEC_CELL_LAYOUT_TOOL)
dwg_get_OBJECT (ent_aec_clip_volume, AEC_CLIP_VOLUME)
dwg_get_OBJECT (ent_aec_clip_volume_result, AEC_CLIP_VOLUME_RESULT)
dwg_get_OBJECT (ent_aec_column_grid, AEC_COLUMN_GRID)
dwg_get_OBJECT (ent_aec_curtain_wall_layout, AEC_CURTAIN_WALL_LAYOUT)
dwg_get_OBJECT (ent_aec_curtain_wall_unit, AEC_CURTAIN_WALL_UNIT)
dwg_get_OBJECT (ent_aec_dim_group, AEC_DIMENSION_GROUP)
dwg_get_OBJECT (ent_aec_displaytheme, AEC_DISPLAYTHEME)
dwg_get_OBJECT (ent_aec_entity, AEC_ENTITY)
dwg_get_OBJECT (ent_aec_ent_ref, AEC_ENT_REF)
dwg_get_OBJECT (ent_aec_geo, AEC_GEO)
dwg_get_OBJECT (ent_aec_grid_assembly, AEC_GRID_ASSEMBLY)
dwg_get_OBJECT (ent_aec_layout_curve, AEC_LAYOUT_CURVE)
dwg_get_OBJECT (ent_aec_layout_grid2d, AEC_LAYOUT_GRID2D)
dwg_get_OBJECT (ent_aec_layout_grid3d, AEC_LAYOUT_GRID3D)
dwg_get_OBJECT (ent_aec_layout_tool, AEC_LAYOUT_TOOL)
dwg_get_OBJECT (ent_aec_maskblock_ref, AEC_MASKBLOCK_REF)
dwg_get_OBJECT (ent_aec_mass_elem, AEC_MASS_ELEM)
dwg_get_OBJECT (ent_aec_mass_group, AEC_MASS_GROUP)
dwg_get_OBJECT (ent_aec_mvblock_ref, AEC_MVBLOCK_REF)
dwg_get_OBJECT (ent_aec_openfiller, AEC_OPENFILLER)
dwg_get_OBJECT (ent_aec_opening, AEC_OPENING)
dwg_get_OBJECT (ent_aec_openingbase, AEC_OPENINGBASE)
dwg_get_OBJECT (ent_aec_point, AEC_POINT)
dwg_get_OBJECT (ent_aec_railing, AEC_RAILING)
dwg_get_OBJECT (ent_aec_roof, AEC_ROOF)
dwg_get_OBJECT (ent_aec_roofslab, AEC_ROOFSLAB)
dwg_get_OBJECT (ent_aec_schedule_table, AEC_SCHEDULE_TABLE)
dwg_get_OBJECT (ent_aec_slab, AEC_SLAB)
dwg_get_OBJECT (ent_aec_slabbase, AEC_SLABBASE)
dwg_get_OBJECT (ent_aec_slice, AEC_SLICE)
dwg_get_OBJECT (ent_aec_space, AEC_SPACE)
dwg_get_OBJECT (ent_aec_space_boundary, AEC_SPACE_BOUNDARY)
dwg_get_OBJECT (ent_aec_stair, AEC_STAIR)
dwg_get_OBJECT (ent_aec_volume_layout_tool, AEC_VOLUME_LAYOUT_TOOL)
dwg_get_OBJECT (ent_aec_window_assembly, AEC_WINDOW_ASSEMBLY)
dwg_get_OBJECT (ent_aec_zone, AEC_ZONE)
dwg_get_OBJECT (ent_amdtacmwblockbomentity, AMDTACMWBLOCKBOMENTITY)
dwg_get_OBJECT (ent_amgcamsymdiagram, AMGCAMSYMDIAGRAM)
dwg_get_OBJECT (ent_amgcamsymflatcam, AMGCAMSYMFLATCAM)
dwg_get_OBJECT (ent_amgcamsymfollower, AMGCAMSYMFOLLOWER)
dwg_get_OBJECT (ent_amgcamsymtable, AMGCAMSYMTABLE)
dwg_get_OBJECT (ent_assocexternalperssubentidholder, ASSOCEXTERNALPERSSUBENTIDHOLDER)
dwg_get_OBJECT (ent_assocprojectedentityperssubentidholder, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER)
dwg_get_OBJECT (ent_assocviewrepprovisionalperssubentidmanager, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER)
dwg_get_OBJECT (ent_geomapimage, GEOMAPIMAGE)
#  endif

dwg_get_OBJECT (obj_appid, APPID)
dwg_get_OBJECT (obj_appid_control, APPID_CONTROL)
dwg_get_OBJECT (obj_block_control, BLOCK_CONTROL)
dwg_get_OBJECT (obj_block_header, BLOCK_HEADER)
dwg_get_OBJECT (obj_dictionary, DICTIONARY)
dwg_get_OBJECT (obj_dimstyle, DIMSTYLE)
dwg_get_OBJECT (obj_dimstyle_control, DIMSTYLE_CONTROL)
dwg_get_OBJECT (obj_dummy, DUMMY)
dwg_get_OBJECT (obj_layer, LAYER)
dwg_get_OBJECT (obj_layer_control, LAYER_CONTROL)
dwg_get_OBJECT (obj_long_transaction, LONG_TRANSACTION)
dwg_get_OBJECT (obj_ltype, LTYPE)
dwg_get_OBJECT (obj_ltype_control, LTYPE_CONTROL)
dwg_get_OBJECT (obj_mlinestyle, MLINESTYLE)
dwg_get_OBJECT (obj_style, STYLE)
dwg_get_OBJECT (obj_style_control, STYLE_CONTROL)
dwg_get_OBJECT (obj_symodelspaceviewselset, SYMODELSPACEVIEWSELSET)
dwg_get_OBJECT (obj_ucs, UCS)
dwg_get_OBJECT (obj_ucs_control, UCS_CONTROL)
dwg_get_OBJECT (obj_unknown_obj, UNKNOWN_OBJ)
dwg_get_OBJECT (obj_view, VIEW)
dwg_get_OBJECT (obj_view_control, VIEW_CONTROL)
dwg_get_OBJECT (obj_vport, VPORT)
dwg_get_OBJECT (obj_vport_control, VPORT_CONTROL)
dwg_get_OBJECT (obj_vx_control, VX_CONTROL)
dwg_get_OBJECT (obj_vx_table_record, VX_TABLE_RECORD)
/* untyped > 500 */
dwg_get_OBJECT (obj_acsh_boolean_class, ACSH_BOOLEAN_CLASS)
dwg_get_OBJECT (obj_acsh_box_class, ACSH_BOX_CLASS)
dwg_get_OBJECT (obj_acsh_cone_class, ACSH_CONE_CLASS)
dwg_get_OBJECT (obj_acsh_cylinder_class, ACSH_CYLINDER_CLASS)
dwg_get_OBJECT (obj_acsh_extrusion_class, ACSH_EXTRUSION_CLASS)
dwg_get_OBJECT (obj_acsh_fillet_class, ACSH_FILLET_CLASS)
dwg_get_OBJECT (obj_acsh_history_class, ACSH_HISTORY_CLASS)
dwg_get_OBJECT (obj_acsh_sphere_class, ACSH_SPHERE_CLASS)
dwg_get_OBJECT (obj_acsh_torus_class, ACSH_TORUS_CLASS)
dwg_get_OBJECT (obj_acsh_wedge_class, ACSH_WEDGE_CLASS)
dwg_get_OBJECT (obj_aldimobjectcontextdata, ALDIMOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_assoc2dconstraintgroup, ASSOC2DCONSTRAINTGROUP)
dwg_get_OBJECT (obj_assocaction, ASSOCACTION)
dwg_get_OBJECT (obj_assocdependency, ASSOCDEPENDENCY)
dwg_get_OBJECT (obj_assocdimdependencybody, ASSOCDIMDEPENDENCYBODY)
dwg_get_OBJECT (obj_assocgeomdependency, ASSOCGEOMDEPENDENCY)
dwg_get_OBJECT (obj_assocnetwork, ASSOCNETWORK)
dwg_get_OBJECT (obj_assocvaluedependency, ASSOCVALUEDEPENDENCY)
dwg_get_OBJECT (obj_assocvariable, ASSOCVARIABLE)
dwg_get_OBJECT (obj_blkrefobjectcontextdata, BLKREFOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_blockalignmentgrip, BLOCKALIGNMENTGRIP)
dwg_get_OBJECT (obj_blockalignmentparameter, BLOCKALIGNMENTPARAMETER)
dwg_get_OBJECT (obj_blockbasepointparameter, BLOCKBASEPOINTPARAMETER)
dwg_get_OBJECT (obj_blockflipaction, BLOCKFLIPACTION)
dwg_get_OBJECT (obj_blockflipgrip, BLOCKFLIPGRIP)
dwg_get_OBJECT (obj_blockflipparameter, BLOCKFLIPPARAMETER)
dwg_get_OBJECT (obj_blockgriplocationcomponent, BLOCKGRIPLOCATIONCOMPONENT)
dwg_get_OBJECT (obj_blockhorizontalconstraintparameter, BLOCKHORIZONTALCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blocklineargrip, BLOCKLINEARGRIP)
dwg_get_OBJECT (obj_blocklookupgrip, BLOCKLOOKUPGRIP)
dwg_get_OBJECT (obj_blockmoveaction, BLOCKMOVEACTION)
dwg_get_OBJECT (obj_blockparamdependencybody, BLOCKPARAMDEPENDENCYBODY)
dwg_get_OBJECT (obj_blockrepresentation, BLOCKREPRESENTATION)
dwg_get_OBJECT (obj_blockrotateaction, BLOCKROTATEACTION)
dwg_get_OBJECT (obj_blockrotationgrip, BLOCKROTATIONGRIP)
dwg_get_OBJECT (obj_blockscaleaction, BLOCKSCALEACTION)
dwg_get_OBJECT (obj_blockverticalconstraintparameter, BLOCKVERTICALCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blockvisibilitygrip, BLOCKVISIBILITYGRIP)
dwg_get_OBJECT (obj_cellstylemap, CELLSTYLEMAP)
dwg_get_OBJECT (obj_datatable, DATATABLE)
dwg_get_OBJECT (obj_detailviewstyle, DETAILVIEWSTYLE)
dwg_get_OBJECT (obj_dictionaryvar, DICTIONARYVAR)
dwg_get_OBJECT (obj_dictionarywdflt, DICTIONARYWDFLT)
dwg_get_OBJECT (obj_dimassoc, DIMASSOC)
dwg_get_OBJECT (obj_dynamicblockpurgepreventer, DYNAMICBLOCKPURGEPREVENTER)
dwg_get_OBJECT (obj_evaluation_graph, EVALUATION_GRAPH)
dwg_get_OBJECT (obj_field, FIELD)
dwg_get_OBJECT (obj_fieldlist, FIELDLIST)
dwg_get_OBJECT (obj_geodata, GEODATA)
dwg_get_OBJECT (obj_group, GROUP)
dwg_get_OBJECT (obj_idbuffer, IDBUFFER)
dwg_get_OBJECT (obj_imagedef, IMAGEDEF)
dwg_get_OBJECT (obj_imagedef_reactor, IMAGEDEF_REACTOR)
dwg_get_OBJECT (obj_index, INDEX)
dwg_get_OBJECT (obj_layer_filter, LAYER_FILTER)
dwg_get_OBJECT (obj_layer_index, LAYER_INDEX)
dwg_get_OBJECT (obj_layout, LAYOUT)
dwg_get_OBJECT (obj_leaderobjectcontextdata, LEADEROBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_material, MATERIAL)
dwg_get_OBJECT (obj_mentalrayrendersettings, MENTALRAYRENDERSETTINGS)
dwg_get_OBJECT (obj_mleaderstyle, MLEADERSTYLE)
dwg_get_OBJECT (obj_mtextobjectcontextdata, MTEXTOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_persubentmgr, PERSUBENTMGR)
dwg_get_OBJECT (obj_placeholder, PLACEHOLDER)
dwg_get_OBJECT (obj_plotsettings, PLOTSETTINGS)
dwg_get_OBJECT (obj_rapidrtrendersettings, RAPIDRTRENDERSETTINGS)
dwg_get_OBJECT (obj_rastervariables, RASTERVARIABLES)
dwg_get_OBJECT (obj_renderenvironment, RENDERENVIRONMENT)
dwg_get_OBJECT (obj_renderglobal, RENDERGLOBAL)
dwg_get_OBJECT (obj_scale, SCALE)
dwg_get_OBJECT (obj_sectionviewstyle, SECTIONVIEWSTYLE)
dwg_get_OBJECT (obj_section_manager, SECTION_MANAGER)
dwg_get_OBJECT (obj_skylight_background, SKYLIGHT_BACKGROUND)
dwg_get_OBJECT (obj_sortentstable, SORTENTSTABLE)
dwg_get_OBJECT (obj_spatial_filter, SPATIAL_FILTER)
dwg_get_OBJECT (obj_sun, SUN)
dwg_get_OBJECT (obj_tablegeometry, TABLEGEOMETRY)
dwg_get_OBJECT (obj_tablestyle, TABLESTYLE)
dwg_get_OBJECT (obj_textobjectcontextdata, TEXTOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_vba_project, VBA_PROJECT)
dwg_get_OBJECT (obj_visualstyle, VISUALSTYLE)
dwg_get_OBJECT (obj_wipeoutvariables, WIPEOUTVARIABLES)
dwg_get_OBJECT (obj_xrecord, XRECORD)
dwg_get_OBJECT (obj_pdfdefinition, PDFDEFINITION)
dwg_get_OBJECT (obj_dgndefinition, DGNDEFINITION)
dwg_get_OBJECT (obj_dwfdefinition, DWFDEFINITION)
/* unstable */
dwg_get_OBJECT (obj_acamcomp, ACAMCOMP)
dwg_get_OBJECT (obj_acamcompdef, ACAMCOMPDEF)
dwg_get_OBJECT (obj_acamcompdefmgr, ACAMCOMPDEFMGR)
dwg_get_OBJECT (obj_acamcontext, ACAMCONTEXT)
dwg_get_OBJECT (obj_acamcontextmodeler, ACAMCONTEXTMODELER)
dwg_get_OBJECT (obj_acamgbomstandardansi, ACAMGBOMSTANDARDANSI)
dwg_get_OBJECT (obj_acamgbomstandardcsn, ACAMGBOMSTANDARDCSN)
dwg_get_OBJECT (obj_acamgbomstandarddin, ACAMGBOMSTANDARDDIN)
dwg_get_OBJECT (obj_acamgbomstandardiso, ACAMGBOMSTANDARDISO)
dwg_get_OBJECT (obj_acamgdimstd, ACAMGDIMSTD)
dwg_get_OBJECT (obj_acamgfilterdat, ACAMGFILTERDAT)
dwg_get_OBJECT (obj_acamgfilteredholechart, ACAMGFILTEREDHOLECHART)
dwg_get_OBJECT (obj_acamgholechartstandardansi, ACAMGHOLECHARTSTANDARDANSI)
dwg_get_OBJECT (obj_acamgholechartstandardbsi, ACAMGHOLECHARTSTANDARDBSI)
dwg_get_OBJECT (obj_acamgholechartstandardcsn, ACAMGHOLECHARTSTANDARDCSN)
dwg_get_OBJECT (obj_acamgholechartstandarddin, ACAMGHOLECHARTSTANDARDDIN)
dwg_get_OBJECT (obj_acamgholechartstandardgb, ACAMGHOLECHARTSTANDARDGB)
dwg_get_OBJECT (obj_acamgholechartstandardgost, ACAMGHOLECHARTSTANDARDGOST)
dwg_get_OBJECT (obj_acamgholechartstandardiso, ACAMGHOLECHARTSTANDARDISO)
dwg_get_OBJECT (obj_acamgholechartstandardjis, ACAMGHOLECHARTSTANDARDJIS)
dwg_get_OBJECT (obj_acamglaystd, ACAMGLAYSTD)
dwg_get_OBJECT (obj_acamgrcompdef, ACAMGRCOMPDEF)
dwg_get_OBJECT (obj_acamgtitlestd, ACAMGTITLESTD)
dwg_get_OBJECT (obj_acamproject, ACAMPROJECT)
dwg_get_OBJECT (obj_acamshaftcompdef, ACAMSHAFTCOMPDEF)
dwg_get_OBJECT (obj_acamstdpcompdef, ACAMSTDPCOMPDEF)
dwg_get_OBJECT (obj_accmcontext, ACCMCONTEXT)
dwg_get_OBJECT (obj_acdbcircarcres, ACDBCIRCARCRES)
dwg_get_OBJECT (obj_acdbcylinderres, ACDBCYLINDERRES)
dwg_get_OBJECT (obj_acdbdattgtres, ACDBDATTGTRES)
dwg_get_OBJECT (obj_acdbdimensionres, ACDBDIMENSIONRES)
dwg_get_OBJECT (obj_acdbellipseres, ACDBELLIPSERES)
dwg_get_OBJECT (obj_acdbfcfres, ACDBFCFRES)
dwg_get_OBJECT (obj_acdblineres, ACDBLINERES)
dwg_get_OBJECT (obj_acdbnurbcurveres, ACDBNURBCURVERES)
dwg_get_OBJECT (obj_acdboppolylineres, ACDBOPPOLYLINERES)
dwg_get_OBJECT (obj_acdbpointres, ACDBPOINTRES)
dwg_get_OBJECT (obj_acdbpolylineres, ACDBPOLYLINERES)
dwg_get_OBJECT (obj_acdbsolcircarcres, ACDBSOLCIRCARCRES)
dwg_get_OBJECT (obj_acdbsolellipedgeres, ACDBSOLELLIPEDGERES)
dwg_get_OBJECT (obj_acdbsollinedgres, ACDBSOLLINEDGRES)
dwg_get_OBJECT (obj_acdbsolplaneres, ACDBSOLPLANERES)
dwg_get_OBJECT (obj_acdbsolsplineedgeres, ACDBSOLSPLINEEDGERES)
dwg_get_OBJECT (obj_acdbstdpartres_arc, ACDBSTDPARTRES_ARC)
dwg_get_OBJECT (obj_acdbstdpartres_line, ACDBSTDPARTRES_LINE)
dwg_get_OBJECT (obj_acdmbodyinstancedata, ACDMBODYINSTANCEDATA)
dwg_get_OBJECT (obj_acdmdisplayattribs, ACDMDISPLAYATTRIBS)
dwg_get_OBJECT (obj_acdmpartviewdata, ACDMPARTVIEWDATA)
dwg_get_OBJECT (obj_acgrefacadmaster, ACGREFACADMASTER)
dwg_get_OBJECT (obj_acgrefmaster, ACGREFMASTER)
dwg_get_OBJECT (obj_acidinternalversion, ACIDINTERNALVERSION)
dwg_get_OBJECT (obj_acidmappings, ACIDMAPPINGS)
dwg_get_OBJECT (obj_acidobjecttonotify, ACIDOBJECTTONOTIFY)
dwg_get_OBJECT (obj_acidstream, ACIDSTREAM)
dwg_get_OBJECT (obj_acidversion, ACIDVERSION)
dwg_get_OBJECT (obj_acimdblstaticvar, ACIMDBLSTATICVAR)
dwg_get_OBJECT (obj_acimintstaticvar, ACIMINTSTATICVAR)
dwg_get_OBJECT (obj_acimintsysvar, ACIMINTSYSVAR)
dwg_get_OBJECT (obj_acimrealsysvar, ACIMREALSYSVAR)
dwg_get_OBJECT (obj_acimstaticvar, ACIMSTATICVAR)
dwg_get_OBJECT (obj_acimstrstaticvar, ACIMSTRSTATICVAR)
dwg_get_OBJECT (obj_acimstrsysvar, ACIMSTRSYSVAR)
dwg_get_OBJECT (obj_acimsysvarman, ACIMSYSVARMAN)
dwg_get_OBJECT (obj_acmanootationviewstandardansi, ACMANOOTATIONVIEWSTANDARDANSI)
dwg_get_OBJECT (obj_acmanootationviewstandardbsi, ACMANOOTATIONVIEWSTANDARDBSI)
dwg_get_OBJECT (obj_acmanootationviewstandardcsn, ACMANOOTATIONVIEWSTANDARDCSN)
dwg_get_OBJECT (obj_acmanootationviewstandarddin, ACMANOOTATIONVIEWSTANDARDDIN)
dwg_get_OBJECT (obj_acmanootationviewstandardgb, ACMANOOTATIONVIEWSTANDARDGB)
dwg_get_OBJECT (obj_acmanootationviewstandardiso, ACMANOOTATIONVIEWSTANDARDISO)
dwg_get_OBJECT (obj_acmanootationviewstandardjis, ACMANOOTATIONVIEWSTANDARDJIS)
dwg_get_OBJECT (obj_acmbom, ACMBOM)
dwg_get_OBJECT (obj_acmbomrow, ACMBOMROW)
dwg_get_OBJECT (obj_acmbomrowstruct, ACMBOMROWSTRUCT)
dwg_get_OBJECT (obj_acmcenterlinestandardansi, ACMCENTERLINESTANDARDANSI)
dwg_get_OBJECT (obj_acmcenterlinestandardbsi, ACMCENTERLINESTANDARDBSI)
dwg_get_OBJECT (obj_acmcenterlinestandardcsn, ACMCENTERLINESTANDARDCSN)
dwg_get_OBJECT (obj_acmcenterlinestandarddin, ACMCENTERLINESTANDARDDIN)
dwg_get_OBJECT (obj_acmcenterlinestandardgb, ACMCENTERLINESTANDARDGB)
dwg_get_OBJECT (obj_acmcenterlinestandardiso, ACMCENTERLINESTANDARDISO)
dwg_get_OBJECT (obj_acmcenterlinestandardjis, ACMCENTERLINESTANDARDJIS)
dwg_get_OBJECT (obj_acmdatadictionary, ACMDATADICTIONARY)
dwg_get_OBJECT (obj_acmdataentry, ACMDATAENTRY)
dwg_get_OBJECT (obj_acmdataentryblock, ACMDATAENTRYBLOCK)
dwg_get_OBJECT (obj_acmdataentrypart, ACMDATAENTRYPART)
dwg_get_OBJECT (obj_acmdatumstandardansi, ACMDATUMSTANDARDANSI)
dwg_get_OBJECT (obj_acmdatumstandardbsi, ACMDATUMSTANDARDBSI)
dwg_get_OBJECT (obj_acmdatumstandardbsi2013, ACMDATUMSTANDARDBSI2013)
dwg_get_OBJECT (obj_acmdatumstandardcsn, ACMDATUMSTANDARDCSN)
dwg_get_OBJECT (obj_acmdatumstandardcsn2013, ACMDATUMSTANDARDCSN2013)
dwg_get_OBJECT (obj_acmdatumstandarddin, ACMDATUMSTANDARDDIN)
dwg_get_OBJECT (obj_acmdatumstandarddin2008, ACMDATUMSTANDARDDIN2008)
dwg_get_OBJECT (obj_acmdatumstandardgb, ACMDATUMSTANDARDGB)
dwg_get_OBJECT (obj_acmdatumstandardgost, ACMDATUMSTANDARDGOST)
dwg_get_OBJECT (obj_acmdatumstandardiso, ACMDATUMSTANDARDISO)
dwg_get_OBJECT (obj_acmdatumstandardiso2012, ACMDATUMSTANDARDISO2012)
dwg_get_OBJECT (obj_acmdatumstandardjis, ACMDATUMSTANDARDJIS)
dwg_get_OBJECT (obj_acmdetailstandardansi, ACMDETAILSTANDARDANSI)
dwg_get_OBJECT (obj_acmdetailstandardbsi, ACMDETAILSTANDARDBSI)
dwg_get_OBJECT (obj_acmdetailstandardcsn, ACMDETAILSTANDARDCSN)
dwg_get_OBJECT (obj_acmdetailstandardcustom, ACMDETAILSTANDARDCUSTOM)
dwg_get_OBJECT (obj_acmdetailstandarddin, ACMDETAILSTANDARDDIN)
dwg_get_OBJECT (obj_acmdetailstandardgb, ACMDETAILSTANDARDGB)
dwg_get_OBJECT (obj_acmdetailstandardgost, ACMDETAILSTANDARDGOST)
dwg_get_OBJECT (obj_acmdetailstandardiso, ACMDETAILSTANDARDISO)
dwg_get_OBJECT (obj_acmdetailstandardjis, ACMDETAILSTANDARDJIS)
dwg_get_OBJECT (obj_acmdimbreakpersreactor, ACMDIMBREAKPERSREACTOR)
dwg_get_OBJECT (obj_acmecommandhistory, ACMECOMMANDHISTORY)
dwg_get_OBJECT (obj_acmedgraph, ACMEDGRAPH)
dwg_get_OBJECT (obj_acmedgrnode, ACMEDGRNODE)
dwg_get_OBJECT (obj_acmescope, ACMESCOPE)
dwg_get_OBJECT (obj_acmestatemgr, ACMESTATEMGR)
dwg_get_OBJECT (obj_acmfcfstandardansi, ACMFCFSTANDARDANSI)
dwg_get_OBJECT (obj_acmfcfstandardansi82, ACMFCFSTANDARDANSI82)
dwg_get_OBJECT (obj_acmfcfstandardbsi, ACMFCFSTANDARDBSI)
dwg_get_OBJECT (obj_acmfcfstandardbsi2013, ACMFCFSTANDARDBSI2013)
dwg_get_OBJECT (obj_acmfcfstandardcsn, ACMFCFSTANDARDCSN)
dwg_get_OBJECT (obj_acmfcfstandardcsn2013, ACMFCFSTANDARDCSN2013)
dwg_get_OBJECT (obj_acmfcfstandarddin, ACMFCFSTANDARDDIN)
dwg_get_OBJECT (obj_acmfcfstandarddin2008, ACMFCFSTANDARDDIN2008)
dwg_get_OBJECT (obj_acmfcfstandardgb, ACMFCFSTANDARDGB)
dwg_get_OBJECT (obj_acmfcfstandardgb2008, ACMFCFSTANDARDGB2008)
dwg_get_OBJECT (obj_acmfcfstandardgost, ACMFCFSTANDARDGOST)
dwg_get_OBJECT (obj_acmfcfstandardiso, ACMFCFSTANDARDISO)
dwg_get_OBJECT (obj_acmfcfstandardiso2004, ACMFCFSTANDARDISO2004)
dwg_get_OBJECT (obj_acmfcfstandardiso2012, ACMFCFSTANDARDISO2012)
dwg_get_OBJECT (obj_acmfcfstandardjis, ACMFCFSTANDARDJIS)
dwg_get_OBJECT (obj_acmfcfstandardjis98, ACMFCFSTANDARDJIS98)
dwg_get_OBJECT (obj_acmidstandardansi, ACMIDSTANDARDANSI)
dwg_get_OBJECT (obj_acmidstandardansi82, ACMIDSTANDARDANSI82)
dwg_get_OBJECT (obj_acmidstandardbsi, ACMIDSTANDARDBSI)
dwg_get_OBJECT (obj_acmidstandardbsi2013, ACMIDSTANDARDBSI2013)
dwg_get_OBJECT (obj_acmidstandardcsn, ACMIDSTANDARDCSN)
dwg_get_OBJECT (obj_acmidstandardcsn2013, ACMIDSTANDARDCSN2013)
dwg_get_OBJECT (obj_acmidstandarddin, ACMIDSTANDARDDIN)
dwg_get_OBJECT (obj_acmidstandarddin2008, ACMIDSTANDARDDIN2008)
dwg_get_OBJECT (obj_acmidstandarddin2012, ACMIDSTANDARDDIN2012)
dwg_get_OBJECT (obj_acmidstandardgb, ACMIDSTANDARDGB)
dwg_get_OBJECT (obj_acmidstandardgb2008, ACMIDSTANDARDGB2008)
dwg_get_OBJECT (obj_acmidstandardgost, ACMIDSTANDARDGOST)
dwg_get_OBJECT (obj_acmidstandardiso, ACMIDSTANDARDISO)
dwg_get_OBJECT (obj_acmidstandardiso2004, ACMIDSTANDARDISO2004)
dwg_get_OBJECT (obj_acmidstandardiso2012, ACMIDSTANDARDISO2012)
dwg_get_OBJECT (obj_acmjointstandardgost, ACMJOINTSTANDARDGOST)
dwg_get_OBJECT (obj_acmmarkstampstandardgost, ACMMARKSTAMPSTANDARDGOST)
dwg_get_OBJECT (obj_acmnotestandardansi, ACMNOTESTANDARDANSI)
dwg_get_OBJECT (obj_acmnotestandardbsi, ACMNOTESTANDARDBSI)
dwg_get_OBJECT (obj_acmnotestandardcsn, ACMNOTESTANDARDCSN)
dwg_get_OBJECT (obj_acmnotestandarddin, ACMNOTESTANDARDDIN)
dwg_get_OBJECT (obj_acmnotestandardgb, ACMNOTESTANDARDGB)
dwg_get_OBJECT (obj_acmnotestandardgost, ACMNOTESTANDARDGOST)
dwg_get_OBJECT (obj_acmnotestandardiso, ACMNOTESTANDARDISO)
dwg_get_OBJECT (obj_acmnotestandardjis, ACMNOTESTANDARDJIS)
dwg_get_OBJECT (obj_acmsectionsymstandardansi, ACMSECTIONSYMSTANDARDANSI)
dwg_get_OBJECT (obj_acmsectionsymstandardbsi, ACMSECTIONSYMSTANDARDBSI)
dwg_get_OBJECT (obj_acmsectionsymstandardbsi2001, ACMSECTIONSYMSTANDARDBSI2001)
dwg_get_OBJECT (obj_acmsectionsymstandardcsn, ACMSECTIONSYMSTANDARDCSN)
dwg_get_OBJECT (obj_acmsectionsymstandardcsn2002, ACMSECTIONSYMSTANDARDCSN2002)
dwg_get_OBJECT (obj_acmsectionsymstandardcustom, ACMSECTIONSYMSTANDARDCUSTOM)
dwg_get_OBJECT (obj_acmsectionsymstandarddin, ACMSECTIONSYMSTANDARDDIN)
dwg_get_OBJECT (obj_acmsectionsymstandardgb, ACMSECTIONSYMSTANDARDGB)
dwg_get_OBJECT (obj_acmsectionsymstandardgb1998, ACMSECTIONSYMSTANDARDGB1998)
dwg_get_OBJECT (obj_acmsectionsymstandardgost, ACMSECTIONSYMSTANDARDGOST)
dwg_get_OBJECT (obj_acmsectionsymstandardiso, ACMSECTIONSYMSTANDARDISO)
dwg_get_OBJECT (obj_acmsectionsymstandardiso2001, ACMSECTIONSYMSTANDARDISO2001)
dwg_get_OBJECT (obj_acmsectionsymstandardjis, ACMSECTIONSYMSTANDARDJIS)
dwg_get_OBJECT (obj_acmstandardansi, ACMSTANDARDANSI)
dwg_get_OBJECT (obj_acmstandardbsi, ACMSTANDARDBSI)
dwg_get_OBJECT (obj_acmstandardcsn, ACMSTANDARDCSN)
dwg_get_OBJECT (obj_acmstandarddin, ACMSTANDARDDIN)
dwg_get_OBJECT (obj_acmstandardgb, ACMSTANDARDGB)
dwg_get_OBJECT (obj_acmstandardgost, ACMSTANDARDGOST)
dwg_get_OBJECT (obj_acmstandardiso, ACMSTANDARDISO)
dwg_get_OBJECT (obj_acmstandardjis, ACMSTANDARDJIS)
dwg_get_OBJECT (obj_acmsurfstandardgb2006, ACMSURFSTANDARDGB2006)
dwg_get_OBJECT (obj_acmsurftextstandardansi, ACMSURFTEXTSTANDARDANSI)
dwg_get_OBJECT (obj_acmsurftextstandardbsi, ACMSURFTEXTSTANDARDBSI)
dwg_get_OBJECT (obj_acmsurftextstandardbsi2002, ACMSURFTEXTSTANDARDBSI2002)
dwg_get_OBJECT (obj_acmsurftextstandardcsn, ACMSURFTEXTSTANDARDCSN)
dwg_get_OBJECT (obj_acmsurftextstandarddin, ACMSURFTEXTSTANDARDDIN)
dwg_get_OBJECT (obj_acmsurftextstandarddin2002, ACMSURFTEXTSTANDARDDIN2002)
dwg_get_OBJECT (obj_acmsurftextstandardgb, ACMSURFTEXTSTANDARDGB)
dwg_get_OBJECT (obj_acmsurftextstandardgost, ACMSURFTEXTSTANDARDGOST)
dwg_get_OBJECT (obj_acmsurftextstandardgost2002, ACMSURFTEXTSTANDARDGOST2002)
dwg_get_OBJECT (obj_acmsurftextstandardiso, ACMSURFTEXTSTANDARDISO)
dwg_get_OBJECT (obj_acmsurftextstandardiso2002, ACMSURFTEXTSTANDARDISO2002)
dwg_get_OBJECT (obj_acmsurftextstandardjis, ACMSURFTEXTSTANDARDJIS)
dwg_get_OBJECT (obj_acmsurftextstandardjis2003, ACMSURFTEXTSTANDARDJIS2003)
dwg_get_OBJECT (obj_acmtaperstandardansi, ACMTAPERSTANDARDANSI)
dwg_get_OBJECT (obj_acmtaperstandardbsi, ACMTAPERSTANDARDBSI)
dwg_get_OBJECT (obj_acmtaperstandardcsn, ACMTAPERSTANDARDCSN)
dwg_get_OBJECT (obj_acmtaperstandarddin, ACMTAPERSTANDARDDIN)
dwg_get_OBJECT (obj_acmtaperstandardgb, ACMTAPERSTANDARDGB)
dwg_get_OBJECT (obj_acmtaperstandardiso, ACMTAPERSTANDARDISO)
dwg_get_OBJECT (obj_acmtaperstandardjis, ACMTAPERSTANDARDJIS)
dwg_get_OBJECT (obj_acmthreadlinestandardansi, ACMTHREADLINESTANDARDANSI)
dwg_get_OBJECT (obj_acmthreadlinestandardbsi, ACMTHREADLINESTANDARDBSI)
dwg_get_OBJECT (obj_acmthreadlinestandardcsn, ACMTHREADLINESTANDARDCSN)
dwg_get_OBJECT (obj_acmthreadlinestandarddin, ACMTHREADLINESTANDARDDIN)
dwg_get_OBJECT (obj_acmthreadlinestandardgb, ACMTHREADLINESTANDARDGB)
dwg_get_OBJECT (obj_acmthreadlinestandardiso, ACMTHREADLINESTANDARDISO)
dwg_get_OBJECT (obj_acmthreadlinestandardjis, ACMTHREADLINESTANDARDJIS)
dwg_get_OBJECT (obj_acmweldingstandardansi, ACMWELDINGSTANDARDANSI)
dwg_get_OBJECT (obj_acmweldingstandardbsi, ACMWELDINGSTANDARDBSI)
dwg_get_OBJECT (obj_acmweldingstandardcsn, ACMWELDINGSTANDARDCSN)
dwg_get_OBJECT (obj_acmweldingstandarddin, ACMWELDINGSTANDARDDIN)
dwg_get_OBJECT (obj_acmweldingstandardgb, ACMWELDINGSTANDARDGB)
dwg_get_OBJECT (obj_acmweldingstandardgost, ACMWELDINGSTANDARDGOST)
dwg_get_OBJECT (obj_acmweldingstandardiso, ACMWELDINGSTANDARDISO)
dwg_get_OBJECT (obj_acmweldingstandardjis, ACMWELDINGSTANDARDJIS)
dwg_get_OBJECT (obj_acmweldstandarddin2014, ACMWELDSTANDARDDIN2014)
dwg_get_OBJECT (obj_acmweldstandardiso2013, ACMWELDSTANDARDISO2013)
dwg_get_OBJECT (obj_acmweldstandardiso2019, ACMWELDSTANDARDISO2019)
dwg_get_OBJECT (obj_acmweldstandardjis2016, ACMWELDSTANDARDJIS2016)
dwg_get_OBJECT (obj_acrfattgenmgr, ACRFATTGENMGR)
dwg_get_OBJECT (obj_acrfinsadj, ACRFINSADJ)
dwg_get_OBJECT (obj_acrfinsadjustermgr, ACRFINSADJUSTERMGR)
dwg_get_OBJECT (obj_acrfmcadapiattholder, ACRFMCADAPIATTHOLDER)
dwg_get_OBJECT (obj_acrfobjattmgr, ACRFOBJATTMGR)
dwg_get_OBJECT (obj_acrfvportinsadj, ACRFVPORTINSADJ)
dwg_get_OBJECT (obj_acsh_brep_class, ACSH_BREP_CLASS)
dwg_get_OBJECT (obj_acsh_chamfer_class, ACSH_CHAMFER_CLASS)
dwg_get_OBJECT (obj_acsh_loft_class, ACSH_LOFT_CLASS)
dwg_get_OBJECT (obj_acsh_pyramid_class, ACSH_PYRAMID_CLASS)
dwg_get_OBJECT (obj_acsh_revolve_class, ACSH_REVOLVE_CLASS)
dwg_get_OBJECT (obj_acsh_subent_color_class, ACSH_SUBENT_COLOR_CLASS)
dwg_get_OBJECT (obj_acsh_subent_material_class, ACSH_SUBENT_MATERIAL_CLASS)
dwg_get_OBJECT (obj_acsh_sweep_class, ACSH_SWEEP_CLASS)
dwg_get_OBJECT (obj_ac_am_2d_xref_mgr, AC_AM_2D_XREF_MGR)
dwg_get_OBJECT (obj_ac_am_basic_view, AC_AM_BASIC_VIEW)
dwg_get_OBJECT (obj_ac_am_basic_view_def, AC_AM_BASIC_VIEW_DEF)
dwg_get_OBJECT (obj_ac_am_complex_hide_situation, AC_AM_COMPLEX_HIDE_SITUATION)
dwg_get_OBJECT (obj_ac_am_comp_view_def, AC_AM_COMP_VIEW_DEF)
dwg_get_OBJECT (obj_ac_am_comp_view_inst, AC_AM_COMP_VIEW_INST)
dwg_get_OBJECT (obj_ac_am_detail_view, AC_AM_DETAIL_VIEW)
dwg_get_OBJECT (obj_ac_am_detail_view_def, AC_AM_DETAIL_VIEW_DEF)
dwg_get_OBJECT (obj_ac_am_hide_situation, AC_AM_HIDE_SITUATION)
dwg_get_OBJECT (obj_ac_am_mapper_cache, AC_AM_MAPPER_CACHE)
dwg_get_OBJECT (obj_ac_am_master_view_def, AC_AM_MASTER_VIEW_DEF)
dwg_get_OBJECT (obj_ac_am_mvd_dep_mgr, AC_AM_MVD_DEP_MGR)
dwg_get_OBJECT (obj_ac_am_override_filter, AC_AM_OVERRIDE_FILTER)
dwg_get_OBJECT (obj_ac_am_props_override, AC_AM_PROPS_OVERRIDE)
dwg_get_OBJECT (obj_ac_am_shaft_hide_situation, AC_AM_SHAFT_HIDE_SITUATION)
dwg_get_OBJECT (obj_ac_am_stdp_view_def, AC_AM_STDP_VIEW_DEF)
dwg_get_OBJECT (obj_aecc_alignment_design_check_set, AECC_ALIGNMENT_DESIGN_CHECK_SET)
dwg_get_OBJECT (obj_aecc_alignment_label_set, AECC_ALIGNMENT_LABEL_SET)
dwg_get_OBJECT (obj_aecc_alignment_label_set_ext, AECC_ALIGNMENT_LABEL_SET_EXT)
dwg_get_OBJECT (obj_aecc_alignment_parcel_node, AECC_ALIGNMENT_PARCEL_NODE)
dwg_get_OBJECT (obj_aecc_alignment_style, AECC_ALIGNMENT_STYLE)
dwg_get_OBJECT (obj_aecc_appurtenance_style, AECC_APPURTENANCE_STYLE)
dwg_get_OBJECT (obj_aecc_assembly_style, AECC_ASSEMBLY_STYLE)
dwg_get_OBJECT (obj_aecc_assoc_action, AECC_ASSOC_ACTION)
dwg_get_OBJECT (obj_aecc_assoc_dependency, AECC_ASSOC_DEPENDENCY)
dwg_get_OBJECT (obj_aecc_assoc_dependency_body, AECC_ASSOC_DEPENDENCY_BODY)
dwg_get_OBJECT (obj_aecc_assoc_intersection_action_body, AECC_ASSOC_INTERSECTION_ACTION_BODY)
dwg_get_OBJECT (obj_aecc_assoc_pvilocking_alignaligninter_action_body, AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY)
dwg_get_OBJECT (obj_aecc_building_site_style, AECC_BUILDING_SITE_STYLE)
dwg_get_OBJECT (obj_aecc_cant_diagram_view_style, AECC_CANT_DIAGRAM_VIEW_STYLE)
dwg_get_OBJECT (obj_aecc_catchment_style, AECC_CATCHMENT_STYLE)
dwg_get_OBJECT (obj_aecc_class_folder_node, AECC_CLASS_FOLDER_NODE)
dwg_get_OBJECT (obj_aecc_class_node, AECC_CLASS_NODE)
dwg_get_OBJECT (obj_aecc_contourview, AECC_CONTOURVIEW)
dwg_get_OBJECT (obj_aecc_corridor_style, AECC_CORRIDOR_STYLE)
dwg_get_OBJECT (obj_aecc_dbmarker_style_block_map, AECC_DBMARKER_STYLE_BLOCK_MAP)
dwg_get_OBJECT (obj_aecc_db_fixed_arc_hlpt, AECC_DB_FIXED_ARC_HLPT)
dwg_get_OBJECT (obj_aecc_db_fixed_parabola_hlpt, AECC_DB_FIXED_PARABOLA_HLPT)
dwg_get_OBJECT (obj_aecc_db_fixed_parabola_hlptpatspeak, AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK)
dwg_get_OBJECT (obj_aecc_db_float_tangent_gradelen, AECC_DB_FLOAT_TANGENT_GRADELEN)
dwg_get_OBJECT (obj_aecc_dict_record, AECC_DICT_RECORD)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment, AECC_DISP_REP_ALIGNMENT)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_cant_label_group, AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_csv, AECC_DISP_REP_ALIGNMENT_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_curve_label, AECC_DISP_REP_ALIGNMENT_CURVE_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_designspeed_label_group, AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_geompt_label_group, AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_indexed_pi_label, AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_minor_station_label_group, AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_pi_label, AECC_DISP_REP_ALIGNMENT_PI_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_spiral_label, AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_staequ_label_group, AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_station_label_group, AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_station_offset_label, AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_superelevation_label_group, AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_table, AECC_DISP_REP_ALIGNMENT_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_tangent_label, AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_alignment_vertical_geompt_labeling, AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_appurtenance, AECC_DISP_REP_APPURTENANCE)
dwg_get_OBJECT (obj_aecc_disp_rep_appurtenance_csv, AECC_DISP_REP_APPURTENANCE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_appurtenance_labeling, AECC_DISP_REP_APPURTENANCE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_appurtenance_profile_labeling, AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_assembly, AECC_DISP_REP_ASSEMBLY)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_corridor_feature_line, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_corridor_feature_line_profile, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_corridor_feature_line_section, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_feature_line, AECC_DISP_REP_AUTO_FEATURE_LINE)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_feature_line_csv, AECC_DISP_REP_AUTO_FEATURE_LINE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_feature_line_profile, AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE)
dwg_get_OBJECT (obj_aecc_disp_rep_auto_feature_line_section, AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_buildingsite, AECC_DISP_REP_BUILDINGSITE)
dwg_get_OBJECT (obj_aecc_disp_rep_buildingutil_connector, AECC_DISP_REP_BUILDINGUTIL_CONNECTOR)
dwg_get_OBJECT (obj_aecc_disp_rep_cant_diagram_view, AECC_DISP_REP_CANT_DIAGRAM_VIEW)
dwg_get_OBJECT (obj_aecc_disp_rep_catchment_area, AECC_DISP_REP_CATCHMENT_AREA)
dwg_get_OBJECT (obj_aecc_disp_rep_catchment_area_label, AECC_DISP_REP_CATCHMENT_AREA_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_corridor, AECC_DISP_REP_CORRIDOR)
dwg_get_OBJECT (obj_aecc_disp_rep_crossing_pipe_profile_labeling, AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_crossing_pressure_pipe_profile_labeling, AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_csvstationslider, AECC_DISP_REP_CSVSTATIONSLIDER)
dwg_get_OBJECT (obj_aecc_disp_rep_face, AECC_DISP_REP_FACE)
dwg_get_OBJECT (obj_aecc_disp_rep_feature, AECC_DISP_REP_FEATURE)
dwg_get_OBJECT (obj_aecc_disp_rep_feature_label, AECC_DISP_REP_FEATURE_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_feature_line, AECC_DISP_REP_FEATURE_LINE)
dwg_get_OBJECT (obj_aecc_disp_rep_feature_line_csv, AECC_DISP_REP_FEATURE_LINE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_feature_line_profile, AECC_DISP_REP_FEATURE_LINE_PROFILE)
dwg_get_OBJECT (obj_aecc_disp_rep_feature_line_section, AECC_DISP_REP_FEATURE_LINE_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_fitting, AECC_DISP_REP_FITTING)
dwg_get_OBJECT (obj_aecc_disp_rep_fitting_csv, AECC_DISP_REP_FITTING_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_fitting_labeling, AECC_DISP_REP_FITTING_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_fitting_profile_labeling, AECC_DISP_REP_FITTING_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_flow_segment_label, AECC_DISP_REP_FLOW_SEGMENT_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_general_segment_label, AECC_DISP_REP_GENERAL_SEGMENT_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_grading, AECC_DISP_REP_GRADING)
dwg_get_OBJECT (obj_aecc_disp_rep_graph, AECC_DISP_REP_GRAPH)
dwg_get_OBJECT (obj_aecc_disp_rep_graphprofile_networkpart, AECC_DISP_REP_GRAPHPROFILE_NETWORKPART)
dwg_get_OBJECT (obj_aecc_disp_rep_graphprofile_pressurepart, AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART)
dwg_get_OBJECT (obj_aecc_disp_rep_grid_surface, AECC_DISP_REP_GRID_SURFACE)
dwg_get_OBJECT (obj_aecc_disp_rep_grid_surface_csv, AECC_DISP_REP_GRID_SURFACE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_horgeometry_band_label_group, AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_hydro_region, AECC_DISP_REP_HYDRO_REGION)
dwg_get_OBJECT (obj_aecc_disp_rep_interference_check, AECC_DISP_REP_INTERFERENCE_CHECK)
dwg_get_OBJECT (obj_aecc_disp_rep_interference_part, AECC_DISP_REP_INTERFERENCE_PART)
dwg_get_OBJECT (obj_aecc_disp_rep_interference_part_section, AECC_DISP_REP_INTERFERENCE_PART_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_intersection, AECC_DISP_REP_INTERSECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_intersection_location_labeling, AECC_DISP_REP_INTERSECTION_LOCATION_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_labeling, AECC_DISP_REP_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_legend_table, AECC_DISP_REP_LEGEND_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_line_between_points_label, AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_lotline_csv, AECC_DISP_REP_LOTLINE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_masshaulline, AECC_DISP_REP_MASSHAULLINE)
dwg_get_OBJECT (obj_aecc_disp_rep_mass_haul_view, AECC_DISP_REP_MASS_HAUL_VIEW)
dwg_get_OBJECT (obj_aecc_disp_rep_matchline_labeling, AECC_DISP_REP_MATCHLINE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_match_line, AECC_DISP_REP_MATCH_LINE)
dwg_get_OBJECT (obj_aecc_disp_rep_material_section, AECC_DISP_REP_MATERIAL_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_network, AECC_DISP_REP_NETWORK)
dwg_get_OBJECT (obj_aecc_disp_rep_note_label, AECC_DISP_REP_NOTE_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_offset_elev_label, AECC_DISP_REP_OFFSET_ELEV_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_parcel_boundary, AECC_DISP_REP_PARCEL_BOUNDARY)
dwg_get_OBJECT (obj_aecc_disp_rep_parcel_face_label, AECC_DISP_REP_PARCEL_FACE_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_parcel_segment, AECC_DISP_REP_PARCEL_SEGMENT)
dwg_get_OBJECT (obj_aecc_disp_rep_parcel_segment_label, AECC_DISP_REP_PARCEL_SEGMENT_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_parcel_segment_table, AECC_DISP_REP_PARCEL_SEGMENT_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_parcel_table, AECC_DISP_REP_PARCEL_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_pipe, AECC_DISP_REP_PIPE)
dwg_get_OBJECT (obj_aecc_disp_rep_pipenetwork_band_label_group, AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_pipe_csv, AECC_DISP_REP_PIPE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_pipe_labeling, AECC_DISP_REP_PIPE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_pipe_profile_labeling, AECC_DISP_REP_PIPE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_pipe_section_labeling, AECC_DISP_REP_PIPE_SECTION_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_pipe_table, AECC_DISP_REP_PIPE_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_point_ent, AECC_DISP_REP_POINT_ENT)
dwg_get_OBJECT (obj_aecc_disp_rep_point_group, AECC_DISP_REP_POINT_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_point_table, AECC_DISP_REP_POINT_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_pressurepipenetwork, AECC_DISP_REP_PRESSUREPIPENETWORK)
dwg_get_OBJECT (obj_aecc_disp_rep_pressure_part_table, AECC_DISP_REP_PRESSURE_PART_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_pressure_pipe, AECC_DISP_REP_PRESSURE_PIPE)
dwg_get_OBJECT (obj_aecc_disp_rep_pressure_pipe_csv, AECC_DISP_REP_PRESSURE_PIPE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_pressure_pipe_labeling, AECC_DISP_REP_PRESSURE_PIPE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_pressure_pipe_profile_labeling, AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_pressure_pipe_section_labeling, AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_profile, AECC_DISP_REP_PROFILE)
dwg_get_OBJECT (obj_aecc_disp_rep_profiledata_band_label_group, AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_profile_crossing, AECC_DISP_REP_PROFILE_CROSSING)
dwg_get_OBJECT (obj_aecc_disp_rep_profile_crossing_label, AECC_DISP_REP_PROFILE_CROSSING_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_profile_projection, AECC_DISP_REP_PROFILE_PROJECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_profile_projection_label, AECC_DISP_REP_PROFILE_PROJECTION_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_profile_view, AECC_DISP_REP_PROFILE_VIEW)
dwg_get_OBJECT (obj_aecc_disp_rep_profile_view_depth_label, AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_quantity_takeoff_aggregate_earthwork_table, AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_rehab_warning_marker, AECC_DISP_REP_REHAB_WARNING_MARKER)
dwg_get_OBJECT (obj_aecc_disp_rep_right_of_way, AECC_DISP_REP_RIGHT_OF_WAY)
dwg_get_OBJECT (obj_aecc_disp_rep_sampleline_labeling, AECC_DISP_REP_SAMPLELINE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_sample_line, AECC_DISP_REP_SAMPLE_LINE)
dwg_get_OBJECT (obj_aecc_disp_rep_sample_line_group, AECC_DISP_REP_SAMPLE_LINE_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section, AECC_DISP_REP_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_sectionaldata_band_label_group, AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_sectiondata_band_label_group, AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_sectionsegment_band_label_group, AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section_corridor, AECC_DISP_REP_SECTION_CORRIDOR)
dwg_get_OBJECT (obj_aecc_disp_rep_section_corridor_point_label_group, AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section_crossing_label, AECC_DISP_REP_SECTION_CROSSING_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_section_gradebreak_label_group, AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section_minor_offset_label_group, AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section_offset_label_group, AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section_pipenetwork, AECC_DISP_REP_SECTION_PIPENETWORK)
dwg_get_OBJECT (obj_aecc_disp_rep_section_pressurepipenetwork, AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK)
dwg_get_OBJECT (obj_aecc_disp_rep_section_projection, AECC_DISP_REP_SECTION_PROJECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_section_projection_label, AECC_DISP_REP_SECTION_PROJECTION_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_section_segment_label_group, AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_section_view, AECC_DISP_REP_SECTION_VIEW)
dwg_get_OBJECT (obj_aecc_disp_rep_section_view_depth_label, AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_section_view_quantity_takeoff_table, AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_sheet, AECC_DISP_REP_SHEET)
dwg_get_OBJECT (obj_aecc_disp_rep_spanning_pipe_labeling, AECC_DISP_REP_SPANNING_PIPE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_spanning_pipe_profile_labeling, AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_station_elev_label, AECC_DISP_REP_STATION_ELEV_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_structure, AECC_DISP_REP_STRUCTURE)
dwg_get_OBJECT (obj_aecc_disp_rep_structure_csv, AECC_DISP_REP_STRUCTURE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_structure_labeling, AECC_DISP_REP_STRUCTURE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_structure_profile_labeling, AECC_DISP_REP_STRUCTURE_PROFILE_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_structure_section_labeling, AECC_DISP_REP_STRUCTURE_SECTION_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_subassembly, AECC_DISP_REP_SUBASSEMBLY)
dwg_get_OBJECT (obj_aecc_disp_rep_superelevation_band_label_group, AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_superelevation_diagram_view, AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW)
dwg_get_OBJECT (obj_aecc_disp_rep_surface_contour_label_group, AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_surface_elevation_label, AECC_DISP_REP_SURFACE_ELEVATION_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_surface_slope_label, AECC_DISP_REP_SURFACE_SLOPE_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_survey_figure_label_group, AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_svfigure, AECC_DISP_REP_SVFIGURE)
dwg_get_OBJECT (obj_aecc_disp_rep_svfigure_csv, AECC_DISP_REP_SVFIGURE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_svfigure_profile, AECC_DISP_REP_SVFIGURE_PROFILE)
dwg_get_OBJECT (obj_aecc_disp_rep_svfigure_section, AECC_DISP_REP_SVFIGURE_SECTION)
dwg_get_OBJECT (obj_aecc_disp_rep_svfigure_segment_label, AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL)
dwg_get_OBJECT (obj_aecc_disp_rep_svnetwork, AECC_DISP_REP_SVNETWORK)
dwg_get_OBJECT (obj_aecc_disp_rep_tangent_intersection_table, AECC_DISP_REP_TANGENT_INTERSECTION_TABLE)
dwg_get_OBJECT (obj_aecc_disp_rep_tin_surface, AECC_DISP_REP_TIN_SURFACE)
dwg_get_OBJECT (obj_aecc_disp_rep_tin_surface_csv, AECC_DISP_REP_TIN_SURFACE_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_crestcurve_label_group, AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_csv, AECC_DISP_REP_VALIGNMENT_CSV)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_hageompt_label_group, AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_line_label_group, AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_minor_station_label_group, AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_pvi_label_group, AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_sagcurve_label_group, AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_valignment_station_label_group, AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_verticalgeometry_band_label_group, AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP)
dwg_get_OBJECT (obj_aecc_disp_rep_viewframe_labeling, AECC_DISP_REP_VIEWFRAME_LABELING)
dwg_get_OBJECT (obj_aecc_disp_rep_view_frame, AECC_DISP_REP_VIEW_FRAME)
dwg_get_OBJECT (obj_aecc_entitycircleinfos, AECC_ENTITYCIRCLEINFOS)
dwg_get_OBJECT (obj_aecc_entityextendparam, AECC_ENTITYEXTENDPARAM)
dwg_get_OBJECT (obj_aecc_external_reference, AECC_EXTERNAL_REFERENCE)
dwg_get_OBJECT (obj_aecc_external_reference_node, AECC_EXTERNAL_REFERENCE_NODE)
dwg_get_OBJECT (obj_aecc_extrapolate_surface_op_object, AECC_EXTRAPOLATE_SURFACE_OP_OBJECT)
dwg_get_OBJECT (obj_aecc_fccl_infos, AECC_FCCL_INFOS)
dwg_get_OBJECT (obj_aecc_featureline_style, AECC_FEATURELINE_STYLE)
dwg_get_OBJECT (obj_aecc_feature_style, AECC_FEATURE_STYLE)
dwg_get_OBJECT (obj_aecc_fitting_style, AECC_FITTING_STYLE)
dwg_get_OBJECT (obj_aecc_format_manager_object, AECC_FORMAT_MANAGER_OBJECT)
dwg_get_OBJECT (obj_aecc_gradeview, AECC_GRADEVIEW)
dwg_get_OBJECT (obj_aecc_grading_criteria, AECC_GRADING_CRITERIA)
dwg_get_OBJECT (obj_aecc_grading_criteria_set, AECC_GRADING_CRITERIA_SET)
dwg_get_OBJECT (obj_aecc_grading_group, AECC_GRADING_GROUP)
dwg_get_OBJECT (obj_aecc_grading_style, AECC_GRADING_STYLE)
dwg_get_OBJECT (obj_aecc_import_storm_sewer_defaults, AECC_IMPORT_STORM_SEWER_DEFAULTS)
dwg_get_OBJECT (obj_aecc_interference_style, AECC_INTERFERENCE_STYLE)
dwg_get_OBJECT (obj_aecc_intersection_style, AECC_INTERSECTION_STYLE)
dwg_get_OBJECT (obj_aecc_label_node, AECC_LABEL_NODE)
dwg_get_OBJECT (obj_aecc_label_radial_line_style, AECC_LABEL_RADIAL_LINE_STYLE)
dwg_get_OBJECT (obj_aecc_label_text_iterator_curve_or_spiral_style, AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE)
dwg_get_OBJECT (obj_aecc_label_text_iterator_style, AECC_LABEL_TEXT_ITERATOR_STYLE)
dwg_get_OBJECT (obj_aecc_label_vector_arrow_style, AECC_LABEL_VECTOR_ARROW_STYLE)
dwg_get_OBJECT (obj_aecc_legend_table_style, AECC_LEGEND_TABLE_STYLE)
dwg_get_OBJECT (obj_aecc_mapcheck, AECC_MAPCHECK)
dwg_get_OBJECT (obj_aecc_mass_haul_line_style, AECC_MASS_HAUL_LINE_STYLE)
dwg_get_OBJECT (obj_aecc_mass_haul_view_style, AECC_MASS_HAUL_VIEW_STYLE)
dwg_get_OBJECT (obj_aecc_matchline_style, AECC_MATCHLINE_STYLE)
dwg_get_OBJECT (obj_aecc_material_style, AECC_MATERIAL_STYLE)
dwg_get_OBJECT (obj_aecc_name_templates_node, AECC_NAME_TEMPLATES_NODE)
dwg_get_OBJECT (obj_aecc_name_templates_root, AECC_NAME_TEMPLATES_ROOT)
dwg_get_OBJECT (obj_aecc_network_part_catalog_def_node, AECC_NETWORK_PART_CATALOG_DEF_NODE)
dwg_get_OBJECT (obj_aecc_network_part_def, AECC_NETWORK_PART_DEF)
dwg_get_OBJECT (obj_aecc_network_part_family_item, AECC_NETWORK_PART_FAMILY_ITEM)
dwg_get_OBJECT (obj_aecc_network_part_list, AECC_NETWORK_PART_LIST)
dwg_get_OBJECT (obj_aecc_network_part_rules, AECC_NETWORK_PART_RULES)
dwg_get_OBJECT (obj_aecc_network_rule, AECC_NETWORK_RULE)
dwg_get_OBJECT (obj_aecc_notificationinfos, AECC_NOTIFICATIONINFOS)
dwg_get_OBJECT (obj_aecc_object, AECC_OBJECT)
dwg_get_OBJECT (obj_aecc_parcel_node, AECC_PARCEL_NODE)
dwg_get_OBJECT (obj_aecc_parcel_style, AECC_PARCEL_STYLE)
dwg_get_OBJECT (obj_aecc_part_property_mappings, AECC_PART_PROPERTY_MAPPINGS)
dwg_get_OBJECT (obj_aecc_part_size_filter, AECC_PART_SIZE_FILTER)
dwg_get_OBJECT (obj_aecc_pipe_rules, AECC_PIPE_RULES)
dwg_get_OBJECT (obj_aecc_pipe_style, AECC_PIPE_STYLE)
dwg_get_OBJECT (obj_aecc_pipe_style_base, AECC_PIPE_STYLE_BASE)
dwg_get_OBJECT (obj_aecc_pipe_style_extension, AECC_PIPE_STYLE_EXTENSION)
dwg_get_OBJECT (obj_aecc_pointcloud_data_impl, AECC_POINTCLOUD_DATA_IMPL)
dwg_get_OBJECT (obj_aecc_pointcloud_style, AECC_POINTCLOUD_STYLE)
dwg_get_OBJECT (obj_aecc_pointview, AECC_POINTVIEW)
dwg_get_OBJECT (obj_aecc_point_description_key2, AECC_POINT_DESCRIPTION_KEY2)
dwg_get_OBJECT (obj_aecc_point_description_key_set, AECC_POINT_DESCRIPTION_KEY_SET)
dwg_get_OBJECT (obj_aecc_point_description_key_set_node, AECC_POINT_DESCRIPTION_KEY_SET_NODE)
dwg_get_OBJECT (obj_aecc_point_group_node, AECC_POINT_GROUP_NODE)
dwg_get_OBJECT (obj_aecc_point_node, AECC_POINT_NODE)
dwg_get_OBJECT (obj_aecc_point_pg, AECC_POINT_PG)
dwg_get_OBJECT (obj_aecc_point_style, AECC_POINT_STYLE)
dwg_get_OBJECT (obj_aecc_pressure_part_list, AECC_PRESSURE_PART_LIST)
dwg_get_OBJECT (obj_aecc_pressure_pipe_style, AECC_PRESSURE_PIPE_STYLE)
dwg_get_OBJECT (obj_aecc_profilesectionentity_style, AECC_PROFILESECTIONENTITY_STYLE)
dwg_get_OBJECT (obj_aecc_profile_design_check_set, AECC_PROFILE_DESIGN_CHECK_SET)
dwg_get_OBJECT (obj_aecc_profile_label_set, AECC_PROFILE_LABEL_SET)
dwg_get_OBJECT (obj_aecc_profile_style, AECC_PROFILE_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_band_style_set, AECC_PROFILE_VIEW_BAND_STYLE_SET)
dwg_get_OBJECT (obj_aecc_profile_view_cant_band_style, AECC_PROFILE_VIEW_CANT_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_data_band_style, AECC_PROFILE_VIEW_DATA_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_horizontal_geometry_band_style, AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_pipe_network_band_style, AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_pressure_network_band_style, AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_sectional_data_band_style, AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_style, AECC_PROFILE_VIEW_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_superelevation_diagram_band_style, AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_profile_view_vertical_geometry_band_style, AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_quantity_takeoff_criteria, AECC_QUANTITY_TAKEOFF_CRITERIA)
dwg_get_OBJECT (obj_aecc_query_statement, AECC_QUERY_STATEMENT)
dwg_get_OBJECT (obj_aecc_region_persistent_reactor, AECC_REGION_PERSISTENT_REACTOR)
dwg_get_OBJECT (obj_aecc_roadwaylink_style, AECC_ROADWAYLINK_STYLE)
dwg_get_OBJECT (obj_aecc_roadwaymarker_style, AECC_ROADWAYMARKER_STYLE)
dwg_get_OBJECT (obj_aecc_roadwayshape_style, AECC_ROADWAYSHAPE_STYLE)
dwg_get_OBJECT (obj_aecc_roadway_style_set, AECC_ROADWAY_STYLE_SET)
dwg_get_OBJECT (obj_aecc_root_settings_node, AECC_ROOT_SETTINGS_NODE)
dwg_get_OBJECT (obj_aecc_sample_line_group_style, AECC_SAMPLE_LINE_GROUP_STYLE)
dwg_get_OBJECT (obj_aecc_sample_line_style, AECC_SAMPLE_LINE_STYLE)
dwg_get_OBJECT (obj_aecc_section_label_set, AECC_SECTION_LABEL_SET)
dwg_get_OBJECT (obj_aecc_section_style, AECC_SECTION_STYLE)
dwg_get_OBJECT (obj_aecc_section_view_band_style_set, AECC_SECTION_VIEW_BAND_STYLE_SET)
dwg_get_OBJECT (obj_aecc_section_view_data_band_style, AECC_SECTION_VIEW_DATA_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_section_view_road_surface_band_style, AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE)
dwg_get_OBJECT (obj_aecc_section_view_style, AECC_SECTION_VIEW_STYLE)
dwg_get_OBJECT (obj_aecc_settings_node, AECC_SETTINGS_NODE)
dwg_get_OBJECT (obj_aecc_sheet_style, AECC_SHEET_STYLE)
dwg_get_OBJECT (obj_aecc_slope_pattern_style, AECC_SLOPE_PATTERN_STYLE)
dwg_get_OBJECT (obj_aecc_station_format_style, AECC_STATION_FORMAT_STYLE)
dwg_get_OBJECT (obj_aecc_structure_rules, AECC_STRUCTURE_RULES)
dwg_get_OBJECT (obj_aecc_stucture_style, AECC_STUCTURE_STYLE)
dwg_get_OBJECT (obj_aecc_superelevation_diagram_view_style, AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE)
dwg_get_OBJECT (obj_aecc_surface_style, AECC_SURFACE_STYLE)
dwg_get_OBJECT (obj_aecc_svfigure_style, AECC_SVFIGURE_STYLE)
dwg_get_OBJECT (obj_aecc_svnetwork_style, AECC_SVNETWORK_STYLE)
dwg_get_OBJECT (obj_aecc_table_style, AECC_TABLE_STYLE)
dwg_get_OBJECT (obj_aecc_tag_manager, AECC_TAG_MANAGER)
dwg_get_OBJECT (obj_aecc_tree_node, AECC_TREE_NODE)
dwg_get_OBJECT (obj_aecc_tree_node_clone_helper, AECC_TREE_NODE_CLONE_HELPER)
dwg_get_OBJECT (obj_aecc_used_propertyset_path_host, AECC_USED_PROPERTYSET_PATH_HOST)
dwg_get_OBJECT (obj_aecc_user_defined_attribute_classification, AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION)
dwg_get_OBJECT (obj_aecc_valignment_style_extension, AECC_VALIGNMENT_STYLE_EXTENSION)
dwg_get_OBJECT (obj_aecc_viewport_node, AECC_VIEWPORT_NODE)
dwg_get_OBJECT (obj_aecc_view_frame_style, AECC_VIEW_FRAME_STYLE)
dwg_get_OBJECT (obj_aecc_xtree_node, AECC_XTREE_NODE)
dwg_get_OBJECT (obj_aecs_disp_props_member, AECS_DISP_PROPS_MEMBER)
dwg_get_OBJECT (obj_aecs_disp_props_member_logical, AECS_DISP_PROPS_MEMBER_LOGICAL)
dwg_get_OBJECT (obj_aecs_disp_props_member_plan, AECS_DISP_PROPS_MEMBER_PLAN)
dwg_get_OBJECT (obj_aecs_disp_props_member_plan_sketch, AECS_DISP_PROPS_MEMBER_PLAN_SKETCH)
dwg_get_OBJECT (obj_aecs_disp_props_member_projected, AECS_DISP_PROPS_MEMBER_PROJECTED)
dwg_get_OBJECT (obj_aecs_disp_rep_member_elevation_design, AECS_DISP_REP_MEMBER_ELEVATION_DESIGN)
dwg_get_OBJECT (obj_aecs_disp_rep_member_elevation_detail, AECS_DISP_REP_MEMBER_ELEVATION_DETAIL)
dwg_get_OBJECT (obj_aecs_disp_rep_member_logical, AECS_DISP_REP_MEMBER_LOGICAL)
dwg_get_OBJECT (obj_aecs_disp_rep_member_model_design, AECS_DISP_REP_MEMBER_MODEL_DESIGN)
dwg_get_OBJECT (obj_aecs_disp_rep_member_model_detail, AECS_DISP_REP_MEMBER_MODEL_DETAIL)
dwg_get_OBJECT (obj_aecs_disp_rep_member_plan_design, AECS_DISP_REP_MEMBER_PLAN_DESIGN)
dwg_get_OBJECT (obj_aecs_disp_rep_member_plan_detail, AECS_DISP_REP_MEMBER_PLAN_DETAIL)
dwg_get_OBJECT (obj_aecs_disp_rep_member_plan_sketch, AECS_DISP_REP_MEMBER_PLAN_SKETCH)
dwg_get_OBJECT (obj_aecs_member_node_shape, AECS_MEMBER_NODE_SHAPE)
dwg_get_OBJECT (obj_aecs_member_style, AECS_MEMBER_STYLE)
dwg_get_OBJECT (obj_aec_2dsection_style, AEC_2DSECTION_STYLE)
dwg_get_OBJECT (obj_aec_aecdbareagroupstyle, AEC_AECDBAREAGROUPSTYLE)
dwg_get_OBJECT (obj_aec_aecdbareaproposalnames, AEC_AECDBAREAPROPOSALNAMES)
dwg_get_OBJECT (obj_aec_aecdbareastyle, AEC_AECDBAREASTYLE)
dwg_get_OBJECT (obj_aec_aecdbdispreparea100, AEC_AECDBDISPREPAREA100)
dwg_get_OBJECT (obj_aec_aecdbdispreparea50, AEC_AECDBDISPREPAREA50)
dwg_get_OBJECT (obj_aec_aecdbdisprepareagroup100, AEC_AECDBDISPREPAREAGROUP100)
dwg_get_OBJECT (obj_aec_aecdbdisprepareagroup50, AEC_AECDBDISPREPAREAGROUP50)
dwg_get_OBJECT (obj_aec_aecdbdisprepbdgelevlineplan100, AEC_AECDBDISPREPBDGELEVLINEPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepbdgelevlineplan50, AEC_AECDBDISPREPBDGELEVLINEPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepbdgsectionlineplan100, AEC_AECDBDISPREPBDGSECTIONLINEPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepbdgsectionlineplan50, AEC_AECDBDISPREPBDGSECTIONLINEPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepceilinggridplan100, AEC_AECDBDISPREPCEILINGGRIDPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepceilinggridplan50, AEC_AECDBDISPREPCEILINGGRIDPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepcolumngridplan100, AEC_AECDBDISPREPCOLUMNGRIDPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepcolumngridplan50, AEC_AECDBDISPREPCOLUMNGRIDPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepcurtainwalllayoutplan100, AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepcurtainwalllayoutplan50, AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepcurtainwalllayoutxsection, AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepcurtainwallunitplan100, AEC_AECDBDISPREPCURTAINWALLUNITPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepcurtainwallunitplan50, AEC_AECDBDISPREPCURTAINWALLUNITPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepcurtainwallunitxsection, AEC_AECDBDISPREPCURTAINWALLUNITXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepdoorxsection, AEC_AECDBDISPREPDOORXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepmasselemxsection, AEC_AECDBDISPREPMASSELEMXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepmemberxsection, AEC_AECDBDISPREPMEMBERXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepmvblockrefplan100, AEC_AECDBDISPREPMVBLOCKREFPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepmvblockrefplan50, AEC_AECDBDISPREPMVBLOCKREFPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdispreproofplan100, AEC_AECDBDISPREPROOFPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdispreproofplan50, AEC_AECDBDISPREPROOFPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdispreproofslabplan100, AEC_AECDBDISPREPROOFSLABPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdispreproofslabplan50, AEC_AECDBDISPREPROOFSLABPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdispreproofslabxsection, AEC_AECDBDISPREPROOFSLABXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdispreproofxsection, AEC_AECDBDISPREPROOFXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepslabplan100, AEC_AECDBDISPREPSLABPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepslabplan50, AEC_AECDBDISPREPSLABPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepslabxsection, AEC_AECDBDISPREPSLABXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepspaceboundaryplan100, AEC_AECDBDISPREPSPACEBOUNDARYPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepspaceboundaryplan50, AEC_AECDBDISPREPSPACEBOUNDARYPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepspaceboundaryxsection, AEC_AECDBDISPREPSPACEBOUNDARYXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepspaceplan100, AEC_AECDBDISPREPSPACEPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepspaceplan50, AEC_AECDBDISPREPSPACEPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepspacexsection, AEC_AECDBDISPREPSPACEXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepwallplan100, AEC_AECDBDISPREPWALLPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepwallplan50, AEC_AECDBDISPREPWALLPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepwindowassemblyplan100, AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100)
dwg_get_OBJECT (obj_aec_aecdbdisprepwindowassemblyplan50, AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50)
dwg_get_OBJECT (obj_aec_aecdbdisprepwindowassemblyxsection, AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepwindowxsection, AEC_AECDBDISPREPWINDOWXSECTION)
dwg_get_OBJECT (obj_aec_aecdbdisprepzone100, AEC_AECDBDISPREPZONE100)
dwg_get_OBJECT (obj_aec_aecdbdisprepzone50, AEC_AECDBDISPREPZONE50)
dwg_get_OBJECT (obj_aec_aecdbzonedef, AEC_AECDBZONEDEF)
dwg_get_OBJECT (obj_aec_aecdbzonestyle, AEC_AECDBZONESTYLE)
dwg_get_OBJECT (obj_aec_anchor_openingbase_to_wall, AEC_ANCHOR_OPENINGBASE_TO_WALL)
dwg_get_OBJECT (obj_aec_classification_def, AEC_CLASSIFICATION_DEF)
dwg_get_OBJECT (obj_aec_classification_system_def, AEC_CLASSIFICATION_SYSTEM_DEF)
dwg_get_OBJECT (obj_aec_cleanup_group_def, AEC_CLEANUP_GROUP_DEF)
dwg_get_OBJECT (obj_aec_curtain_wall_layout_style, AEC_CURTAIN_WALL_LAYOUT_STYLE)
dwg_get_OBJECT (obj_aec_curtain_wall_unit_style, AEC_CURTAIN_WALL_UNIT_STYLE)
dwg_get_OBJECT (obj_aec_cvsectionview, AEC_CVSECTIONVIEW)
dwg_get_OBJECT (obj_aec_db_disp_rep_dim_group_plan, AEC_DB_DISP_REP_DIM_GROUP_PLAN)
dwg_get_OBJECT (obj_aec_db_disp_rep_dim_group_plan100, AEC_DB_DISP_REP_DIM_GROUP_PLAN100)
dwg_get_OBJECT (obj_aec_db_disp_rep_dim_group_plan50, AEC_DB_DISP_REP_DIM_GROUP_PLAN50)
dwg_get_OBJECT (obj_aec_dc_content, AEC_DC_CONTENT)
dwg_get_OBJECT (obj_aec_dim_style, AEC_DIM_STYLE)
dwg_get_OBJECT (obj_aec_displaytheme_style, AEC_DISPLAYTHEME_STYLE)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepmasselemplan100, AEC_DISPREPAECDBDISPREPMASSELEMPLAN100)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepmasselemplan50, AEC_DISPREPAECDBDISPREPMASSELEMPLAN50)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepmassgroupplan100, AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepmassgroupplan50, AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepopeningplan100, AEC_DISPREPAECDBDISPREPOPENINGPLAN100)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepopeningplan50, AEC_DISPREPAECDBDISPREPOPENINGPLAN50)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepopeningplanreflected, AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED)
dwg_get_OBJECT (obj_aec_disprepaecdbdisprepopeningsillplan, AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN)
dwg_get_OBJECT (obj_aec_disprepmassgroupxsection, AEC_DISPREPMASSGROUPXSECTION)
dwg_get_OBJECT (obj_aec_dispreprailingxsection, AEC_DISPREPRAILINGXSECTION)
dwg_get_OBJECT (obj_aec_disprepstairxsection, AEC_DISPREPSTAIRXSECTION)
dwg_get_OBJECT (obj_aec_disprepwallxsection, AEC_DISPREPWALLXSECTION)
dwg_get_OBJECT (obj_aec_dispropsmasselemplancommon, AEC_DISPROPSMASSELEMPLANCOMMON)
dwg_get_OBJECT (obj_aec_dispropsmassgroupplancommon, AEC_DISPROPSMASSGROUPPLANCOMMON)
dwg_get_OBJECT (obj_aec_dispropsopeningplancommon, AEC_DISPROPSOPENINGPLANCOMMON)
dwg_get_OBJECT (obj_aec_dispropsopeningplancommonhatched, AEC_DISPROPSOPENINGPLANCOMMONHATCHED)
dwg_get_OBJECT (obj_aec_dispropsopeningsillplan, AEC_DISPROPSOPENINGSILLPLAN)
dwg_get_OBJECT (obj_aec_dispropsxsectioncommon, AEC_DISPROPSXSECTIONCOMMON)
dwg_get_OBJECT (obj_aec_dispropsxsectionwall, AEC_DISPROPSXSECTIONWALL)
dwg_get_OBJECT (obj_aec_disp_props_2d_section, AEC_DISP_PROPS_2D_SECTION)
dwg_get_OBJECT (obj_aec_disp_props_area, AEC_DISP_PROPS_AREA)
dwg_get_OBJECT (obj_aec_disp_props_areagroup, AEC_DISP_PROPS_AREAGROUP)
dwg_get_OBJECT (obj_aec_disp_props_area_decomposed, AEC_DISP_PROPS_AREA_DECOMPOSED)
dwg_get_OBJECT (obj_aec_disp_props_camera, AEC_DISP_PROPS_CAMERA)
dwg_get_OBJECT (obj_aec_disp_props_clip_volume, AEC_DISP_PROPS_CLIP_VOLUME)
dwg_get_OBJECT (obj_aec_disp_props_clip_volume_result, AEC_DISP_PROPS_CLIP_VOLUME_RESULT)
dwg_get_OBJECT (obj_aec_disp_props_dim, AEC_DISP_PROPS_DIM)
dwg_get_OBJECT (obj_aec_disp_props_displaytheme, AEC_DISP_PROPS_DISPLAYTHEME)
dwg_get_OBJECT (obj_aec_disp_props_door, AEC_DISP_PROPS_DOOR)
dwg_get_OBJECT (obj_aec_disp_props_door_nominal, AEC_DISP_PROPS_DOOR_NOMINAL)
dwg_get_OBJECT (obj_aec_disp_props_door_plan_100, AEC_DISP_PROPS_DOOR_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_props_door_plan_50, AEC_DISP_PROPS_DOOR_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_props_door_threshold_plan, AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_door_threshold_symbol_plan, AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_editinplaceprofile_model, AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_ent, AEC_DISP_PROPS_ENT)
dwg_get_OBJECT (obj_aec_disp_props_ent_ref, AEC_DISP_PROPS_ENT_REF)
dwg_get_OBJECT (obj_aec_disp_props_grid_assembly_model, AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_grid_assembly_plan, AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_layout_curve, AEC_DISP_PROPS_LAYOUT_CURVE)
dwg_get_OBJECT (obj_aec_disp_props_layout_grid2d, AEC_DISP_PROPS_LAYOUT_GRID2D)
dwg_get_OBJECT (obj_aec_disp_props_layout_grid3d, AEC_DISP_PROPS_LAYOUT_GRID3D)
dwg_get_OBJECT (obj_aec_disp_props_maskblock, AEC_DISP_PROPS_MASKBLOCK)
dwg_get_OBJECT (obj_aec_disp_props_mass_elem_model, AEC_DISP_PROPS_MASS_ELEM_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_mass_group, AEC_DISP_PROPS_MASS_GROUP)
dwg_get_OBJECT (obj_aec_disp_props_material, AEC_DISP_PROPS_MATERIAL)
dwg_get_OBJECT (obj_aec_disp_props_opening, AEC_DISP_PROPS_OPENING)
dwg_get_OBJECT (obj_aec_disp_props_polygon_model, AEC_DISP_PROPS_POLYGON_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_polygon_truecolour, AEC_DISP_PROPS_POLYGON_TRUECOLOUR)
dwg_get_OBJECT (obj_aec_disp_props_railing_model, AEC_DISP_PROPS_RAILING_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_railing_plan, AEC_DISP_PROPS_RAILING_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_roof, AEC_DISP_PROPS_ROOF)
dwg_get_OBJECT (obj_aec_disp_props_roofslab, AEC_DISP_PROPS_ROOFSLAB)
dwg_get_OBJECT (obj_aec_disp_props_roofslab_plan, AEC_DISP_PROPS_ROOFSLAB_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_schedule_table, AEC_DISP_PROPS_SCHEDULE_TABLE)
dwg_get_OBJECT (obj_aec_disp_props_slab, AEC_DISP_PROPS_SLAB)
dwg_get_OBJECT (obj_aec_disp_props_slab_plan, AEC_DISP_PROPS_SLAB_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_slice, AEC_DISP_PROPS_SLICE)
dwg_get_OBJECT (obj_aec_disp_props_space_boundary, AEC_DISP_PROPS_SPACE_BOUNDARY)
dwg_get_OBJECT (obj_aec_disp_props_space_decomposed, AEC_DISP_PROPS_SPACE_DECOMPOSED)
dwg_get_OBJECT (obj_aec_disp_props_space_model, AEC_DISP_PROPS_SPACE_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_space_plan, AEC_DISP_PROPS_SPACE_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_stair_model, AEC_DISP_PROPS_STAIR_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_stair_plan, AEC_DISP_PROPS_STAIR_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_stair_plan_overlapping, AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING)
dwg_get_OBJECT (obj_aec_disp_props_wall, AEC_DISP_PROPS_WALL)
dwg_get_OBJECT (obj_aec_disp_props_wall_graph, AEC_DISP_PROPS_WALL_GRAPH)
dwg_get_OBJECT (obj_aec_disp_props_wall_model, AEC_DISP_PROPS_WALL_MODEL)
dwg_get_OBJECT (obj_aec_disp_props_wall_plan, AEC_DISP_PROPS_WALL_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_wall_schem, AEC_DISP_PROPS_WALL_SCHEM)
dwg_get_OBJECT (obj_aec_disp_props_window, AEC_DISP_PROPS_WINDOW)
dwg_get_OBJECT (obj_aec_disp_props_window_assembly_sill_plan, AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_window_nominal, AEC_DISP_PROPS_WINDOW_NOMINAL)
dwg_get_OBJECT (obj_aec_disp_props_window_plan_100, AEC_DISP_PROPS_WINDOW_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_props_window_plan_50, AEC_DISP_PROPS_WINDOW_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_props_window_sill_plan, AEC_DISP_PROPS_WINDOW_SILL_PLAN)
dwg_get_OBJECT (obj_aec_disp_props_zone, AEC_DISP_PROPS_ZONE)
dwg_get_OBJECT (obj_aec_disp_rep_2d_section, AEC_DISP_REP_2D_SECTION)
dwg_get_OBJECT (obj_aec_disp_rep_anchor, AEC_DISP_REP_ANCHOR)
dwg_get_OBJECT (obj_aec_disp_rep_anchor_bub_to_grid, AEC_DISP_REP_ANCHOR_BUB_TO_GRID)
dwg_get_OBJECT (obj_aec_disp_rep_anchor_bub_to_grid_model, AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_anchor_bub_to_grid_rcp, AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_anchor_ent_to_node, AEC_DISP_REP_ANCHOR_ENT_TO_NODE)
dwg_get_OBJECT (obj_aec_disp_rep_anchor_ext_tag_to_ent, AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT)
dwg_get_OBJECT (obj_aec_disp_rep_anchor_tag_to_ent, AEC_DISP_REP_ANCHOR_TAG_TO_ENT)
dwg_get_OBJECT (obj_aec_disp_rep_area, AEC_DISP_REP_AREA)
dwg_get_OBJECT (obj_aec_disp_rep_areagroup, AEC_DISP_REP_AREAGROUP)
dwg_get_OBJECT (obj_aec_disp_rep_area_decomposed, AEC_DISP_REP_AREA_DECOMPOSED)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_elevline_model, AEC_DISP_REP_BDG_ELEVLINE_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_elevline_plan, AEC_DISP_REP_BDG_ELEVLINE_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_elevline_rcp, AEC_DISP_REP_BDG_ELEVLINE_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_sectionline_model, AEC_DISP_REP_BDG_SECTIONLINE_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_sectionline_plan, AEC_DISP_REP_BDG_SECTIONLINE_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_sectionline_rcp, AEC_DISP_REP_BDG_SECTIONLINE_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_section_model, AEC_DISP_REP_BDG_SECTION_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_bdg_section_subdiv, AEC_DISP_REP_BDG_SECTION_SUBDIV)
dwg_get_OBJECT (obj_aec_disp_rep_camera, AEC_DISP_REP_CAMERA)
dwg_get_OBJECT (obj_aec_disp_rep_ceiling_grid, AEC_DISP_REP_CEILING_GRID)
dwg_get_OBJECT (obj_aec_disp_rep_ceiling_grid_model, AEC_DISP_REP_CEILING_GRID_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_ceiling_grid_rcp, AEC_DISP_REP_CEILING_GRID_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_clip_volume_model, AEC_DISP_REP_CLIP_VOLUME_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_clip_volume_plan, AEC_DISP_REP_CLIP_VOLUME_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_clip_volume_result, AEC_DISP_REP_CLIP_VOLUME_RESULT)
dwg_get_OBJECT (obj_aec_disp_rep_clip_volume_result_subdiv, AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV)
dwg_get_OBJECT (obj_aec_disp_rep_column_grid, AEC_DISP_REP_COLUMN_GRID)
dwg_get_OBJECT (obj_aec_disp_rep_column_grid_model, AEC_DISP_REP_COLUMN_GRID_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_column_grid_rcp, AEC_DISP_REP_COLUMN_GRID_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_config, AEC_DISP_REP_CONFIG)
dwg_get_OBJECT (obj_aec_disp_rep_curtain_wall_layout_model, AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_curtain_wall_layout_plan, AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_curtain_wall_unit_model, AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_curtain_wall_unit_plan, AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_displaytheme, AEC_DISP_REP_DISPLAYTHEME)
dwg_get_OBJECT (obj_aec_disp_rep_door_elev, AEC_DISP_REP_DOOR_ELEV)
dwg_get_OBJECT (obj_aec_disp_rep_door_model, AEC_DISP_REP_DOOR_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_door_nominal, AEC_DISP_REP_DOOR_NOMINAL)
dwg_get_OBJECT (obj_aec_disp_rep_door_plan, AEC_DISP_REP_DOOR_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_door_plan_50, AEC_DISP_REP_DOOR_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_rep_door_plan_hekto, AEC_DISP_REP_DOOR_PLAN_HEKTO)
dwg_get_OBJECT (obj_aec_disp_rep_door_rcp, AEC_DISP_REP_DOOR_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_door_threshold_plan, AEC_DISP_REP_DOOR_THRESHOLD_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_door_threshold_symbol_plan, AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_editinplaceprofile, AEC_DISP_REP_EDITINPLACEPROFILE)
dwg_get_OBJECT (obj_aec_disp_rep_ent_ref, AEC_DISP_REP_ENT_REF)
dwg_get_OBJECT (obj_aec_disp_rep_layout_curve, AEC_DISP_REP_LAYOUT_CURVE)
dwg_get_OBJECT (obj_aec_disp_rep_layout_grid2d, AEC_DISP_REP_LAYOUT_GRID2D)
dwg_get_OBJECT (obj_aec_disp_rep_layout_grid3d, AEC_DISP_REP_LAYOUT_GRID3D)
dwg_get_OBJECT (obj_aec_disp_rep_maskblock_ref, AEC_DISP_REP_MASKBLOCK_REF)
dwg_get_OBJECT (obj_aec_disp_rep_maskblock_ref_rcp, AEC_DISP_REP_MASKBLOCK_REF_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_mass_elem_model, AEC_DISP_REP_MASS_ELEM_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_mass_elem_rcp, AEC_DISP_REP_MASS_ELEM_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_mass_elem_schem, AEC_DISP_REP_MASS_ELEM_SCHEM)
dwg_get_OBJECT (obj_aec_disp_rep_mass_group_model, AEC_DISP_REP_MASS_GROUP_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_mass_group_plan, AEC_DISP_REP_MASS_GROUP_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_mass_group_rcp, AEC_DISP_REP_MASS_GROUP_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_material, AEC_DISP_REP_MATERIAL)
dwg_get_OBJECT (obj_aec_disp_rep_mvblock_ref, AEC_DISP_REP_MVBLOCK_REF)
dwg_get_OBJECT (obj_aec_disp_rep_mvblock_ref_model, AEC_DISP_REP_MVBLOCK_REF_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_mvblock_ref_rcp, AEC_DISP_REP_MVBLOCK_REF_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_opening, AEC_DISP_REP_OPENING)
dwg_get_OBJECT (obj_aec_disp_rep_opening_model, AEC_DISP_REP_OPENING_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_polygon_model, AEC_DISP_REP_POLYGON_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_polygon_truecolour, AEC_DISP_REP_POLYGON_TRUECOLOUR)
dwg_get_OBJECT (obj_aec_disp_rep_railing_model, AEC_DISP_REP_RAILING_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_railing_plan, AEC_DISP_REP_RAILING_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_railing_plan_100, AEC_DISP_REP_RAILING_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_rep_railing_plan_50, AEC_DISP_REP_RAILING_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_rep_roofslab_model, AEC_DISP_REP_ROOFSLAB_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_roofslab_plan, AEC_DISP_REP_ROOFSLAB_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_roof_model, AEC_DISP_REP_ROOF_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_roof_plan, AEC_DISP_REP_ROOF_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_roof_rcp, AEC_DISP_REP_ROOF_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_schedule_table, AEC_DISP_REP_SCHEDULE_TABLE)
dwg_get_OBJECT (obj_aec_disp_rep_set, AEC_DISP_REP_SET)
dwg_get_OBJECT (obj_aec_disp_rep_slab_model, AEC_DISP_REP_SLAB_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_slab_plan, AEC_DISP_REP_SLAB_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_slice, AEC_DISP_REP_SLICE)
dwg_get_OBJECT (obj_aec_disp_rep_space_boundary_diagram, AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM)
dwg_get_OBJECT (obj_aec_disp_rep_space_boundary_model, AEC_DISP_REP_SPACE_BOUNDARY_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_space_boundary_plan, AEC_DISP_REP_SPACE_BOUNDARY_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_space_boundary_schem, AEC_DISP_REP_SPACE_BOUNDARY_SCHEM)
dwg_get_OBJECT (obj_aec_disp_rep_space_decomposed, AEC_DISP_REP_SPACE_DECOMPOSED)
dwg_get_OBJECT (obj_aec_disp_rep_space_model, AEC_DISP_REP_SPACE_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_space_plan, AEC_DISP_REP_SPACE_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_space_rcp, AEC_DISP_REP_SPACE_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_space_volume, AEC_DISP_REP_SPACE_VOLUME)
dwg_get_OBJECT (obj_aec_disp_rep_stair_model, AEC_DISP_REP_STAIR_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_stair_plan, AEC_DISP_REP_STAIR_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_stair_plan_100, AEC_DISP_REP_STAIR_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_rep_stair_plan_50, AEC_DISP_REP_STAIR_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_rep_stair_plan_overlapping, AEC_DISP_REP_STAIR_PLAN_OVERLAPPING)
dwg_get_OBJECT (obj_aec_disp_rep_stair_rcp, AEC_DISP_REP_STAIR_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_wall_graph, AEC_DISP_REP_WALL_GRAPH)
dwg_get_OBJECT (obj_aec_disp_rep_wall_model, AEC_DISP_REP_WALL_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_wall_plan, AEC_DISP_REP_WALL_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_wall_rcp, AEC_DISP_REP_WALL_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_wall_schem, AEC_DISP_REP_WALL_SCHEM)
dwg_get_OBJECT (obj_aec_disp_rep_windowassembly_sill_plan, AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_window_assembly_model, AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_window_assembly_plan, AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_window_elev, AEC_DISP_REP_WINDOW_ELEV)
dwg_get_OBJECT (obj_aec_disp_rep_window_model, AEC_DISP_REP_WINDOW_MODEL)
dwg_get_OBJECT (obj_aec_disp_rep_window_nominal, AEC_DISP_REP_WINDOW_NOMINAL)
dwg_get_OBJECT (obj_aec_disp_rep_window_plan, AEC_DISP_REP_WINDOW_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_window_plan_100, AEC_DISP_REP_WINDOW_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_rep_window_plan_50, AEC_DISP_REP_WINDOW_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_rep_window_rcp, AEC_DISP_REP_WINDOW_RCP)
dwg_get_OBJECT (obj_aec_disp_rep_window_sill_plan, AEC_DISP_REP_WINDOW_SILL_PLAN)
dwg_get_OBJECT (obj_aec_disp_rep_zone, AEC_DISP_REP_ZONE)
dwg_get_OBJECT (obj_aec_disp_rops_railing_plan_100, AEC_DISP_ROPS_RAILING_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_rops_railing_plan_50, AEC_DISP_ROPS_RAILING_PLAN_50)
dwg_get_OBJECT (obj_aec_disp_rops_railing_plan_common, AEC_DISP_ROPS_RAILING_PLAN_COMMON)
dwg_get_OBJECT (obj_aec_disp_rops_stair_plan_100, AEC_DISP_ROPS_STAIR_PLAN_100)
dwg_get_OBJECT (obj_aec_disp_rops_stair_plan_50, AEC_DISP_ROPS_STAIR_PLAN_50)
dwg_get_OBJECT (obj_aec_door_style, AEC_DOOR_STYLE)
dwg_get_OBJECT (obj_aec_endcap_style, AEC_ENDCAP_STYLE)
dwg_get_OBJECT (obj_aec_frame_def, AEC_FRAME_DEF)
dwg_get_OBJECT (obj_aec_layerkey_style, AEC_LAYERKEY_STYLE)
dwg_get_OBJECT (obj_aec_list_def, AEC_LIST_DEF)
dwg_get_OBJECT (obj_aec_list_item, AEC_LIST_ITEM)
dwg_get_OBJECT (obj_aec_maskblock_def, AEC_MASKBLOCK_DEF)
dwg_get_OBJECT (obj_aec_mass_elem_style, AEC_MASS_ELEM_STYLE)
dwg_get_OBJECT (obj_aec_material_def, AEC_MATERIAL_DEF)
dwg_get_OBJECT (obj_aec_mvblock_def, AEC_MVBLOCK_DEF)
dwg_get_OBJECT (obj_aec_object_geometry_version_container, AEC_OBJECT_GEOMETRY_VERSION_CONTAINER)
dwg_get_OBJECT (obj_aec_polygon_style, AEC_POLYGON_STYLE)
dwg_get_OBJECT (obj_aec_profile_def, AEC_PROFILE_DEF)
dwg_get_OBJECT (obj_aec_property_set_def, AEC_PROPERTY_SET_DEF)
dwg_get_OBJECT (obj_aec_railing_style, AEC_RAILING_STYLE)
dwg_get_OBJECT (obj_aec_roofslabedge_style, AEC_ROOFSLABEDGE_STYLE)
dwg_get_OBJECT (obj_aec_roofslab_style, AEC_ROOFSLAB_STYLE)
dwg_get_OBJECT (obj_aec_schedule_data_format, AEC_SCHEDULE_DATA_FORMAT)
dwg_get_OBJECT (obj_aec_schedule_table_style, AEC_SCHEDULE_TABLE_STYLE)
dwg_get_OBJECT (obj_aec_slabedge_style, AEC_SLABEDGE_STYLE)
dwg_get_OBJECT (obj_aec_slab_style, AEC_SLAB_STYLE)
dwg_get_OBJECT (obj_aec_space_styles, AEC_SPACE_STYLES)
dwg_get_OBJECT (obj_aec_stair_style, AEC_STAIR_STYLE)
dwg_get_OBJECT (obj_aec_stair_winder_style, AEC_STAIR_WINDER_STYLE)
dwg_get_OBJECT (obj_aec_stair_winder_type_balanced, AEC_STAIR_WINDER_TYPE_BALANCED)
dwg_get_OBJECT (obj_aec_stair_winder_type_manual, AEC_STAIR_WINDER_TYPE_MANUAL)
dwg_get_OBJECT (obj_aec_stair_winder_type_single_point, AEC_STAIR_WINDER_TYPE_SINGLE_POINT)
dwg_get_OBJECT (obj_aec_stdsize_openings, AEC_STDSIZE_OPENINGS)
dwg_get_OBJECT (obj_aec_text_note, AEC_TEXT_NOTE)
dwg_get_OBJECT (obj_aec_vars_archbase, AEC_VARS_ARCHBASE)
dwg_get_OBJECT (obj_aec_vars_dwg_setup, AEC_VARS_DWG_SETUP)
dwg_get_OBJECT (obj_aec_vars_munich, AEC_VARS_MUNICH)
dwg_get_OBJECT (obj_aec_vars_structurebase, AEC_VARS_STRUCTUREBASE)
dwg_get_OBJECT (obj_aec_wallmod_style, AEC_WALLMOD_STYLE)
dwg_get_OBJECT (obj_aec_wall_style, AEC_WALL_STYLE)
dwg_get_OBJECT (obj_aec_window_assembly_style, AEC_WINDOW_ASSEMBLY_STYLE)
dwg_get_OBJECT (obj_aec_window_style, AEC_WINDOW_STYLE)
dwg_get_OBJECT (obj_amcontextmgr, AMCONTEXTMGR)
dwg_get_OBJECT (obj_amdtedgelibobject, AMDTEDGELIBOBJECT)
dwg_get_OBJECT (obj_amdtedgestandarddin, AMDTEDGESTANDARDDIN)
dwg_get_OBJECT (obj_amdtedgestandarddin13715, AMDTEDGESTANDARDDIN13715)
dwg_get_OBJECT (obj_amdtedgestandardgb, AMDTEDGESTANDARDGB)
dwg_get_OBJECT (obj_amdtedgestandardgost, AMDTEDGESTANDARDGOST)
dwg_get_OBJECT (obj_amdtedgestandardgost13715, AMDTEDGESTANDARDGOST13715)
dwg_get_OBJECT (obj_amdtedgestandardiso, AMDTEDGESTANDARDISO)
dwg_get_OBJECT (obj_amdtedgestandardiso13715, AMDTEDGESTANDARDISO13715)
dwg_get_OBJECT (obj_amdtedgestandardjis, AMDTEDGESTANDARDJIS)
dwg_get_OBJECT (obj_amdtfcflibobject, AMDTFCFLIBOBJECT)
dwg_get_OBJECT (obj_amdtformulaupdatedispatcher, AMDTFORMULAUPDATEDISPATCHER)
dwg_get_OBJECT (obj_amdtgroupobject, AMDTGROUPOBJECT)
dwg_get_OBJECT (obj_amdtinternalreactor, AMDTINTERNALREACTOR)
dwg_get_OBJECT (obj_amdtitemfilter, AMDTITEMFILTER)
dwg_get_OBJECT (obj_amdtitemfilterballoonedonly, AMDTITEMFILTERBALLOONEDONLY)
dwg_get_OBJECT (obj_amdtitemfiltercustom, AMDTITEMFILTERCUSTOM)
dwg_get_OBJECT (obj_amdtitemfilterparts, AMDTITEMFILTERPARTS)
dwg_get_OBJECT (obj_amdtitemfilterstdparts, AMDTITEMFILTERSTDPARTS)
dwg_get_OBJECT (obj_amdtjointlibobject, AMDTJOINTLIBOBJECT)
dwg_get_OBJECT (obj_amdtnamedattr, AMDTNAMEDATTR)
dwg_get_OBJECT (obj_amdtnotetemplatedb, AMDTNOTETEMPLATEDB)
dwg_get_OBJECT (obj_amdtrangefltr, AMDTRANGEFLTR)
dwg_get_OBJECT (obj_amdtsheetfltr, AMDTSHEETFLTR)
dwg_get_OBJECT (obj_amdtsurftextlibobject, AMDTSURFTEXTLIBOBJECT)
dwg_get_OBJECT (obj_amdtsysattr, AMDTSYSATTR)
dwg_get_OBJECT (obj_amdtviewfltr, AMDTVIEWFLTR)
dwg_get_OBJECT (obj_amdtweldinglibobject, AMDTWELDINGLIBOBJECT)
dwg_get_OBJECT (obj_amgobjpropcfg, AMGOBJPROPCFG)
dwg_get_OBJECT (obj_amgsettingsobj, AMGSETTINGSOBJ)
dwg_get_OBJECT (obj_amimaster, AMIMASTER)
dwg_get_OBJECT (obj_am_base_view, AM_BASE_VIEW)
dwg_get_OBJECT (obj_am_base_view_orient, AM_BASE_VIEW_ORIENT)
dwg_get_OBJECT (obj_am_cldflts, AM_CLDFLTS)
dwg_get_OBJECT (obj_am_drawing_mgr, AM_DRAWING_MGR)
dwg_get_OBJECT (obj_am_dwgmgr_name, AM_DWGMGR_NAME)
dwg_get_OBJECT (obj_am_dwg_document, AM_DWG_DOCUMENT)
dwg_get_OBJECT (obj_am_dwg_sheet, AM_DWG_SHEET)
dwg_get_OBJECT (obj_am_dwg_viewport, AM_DWG_VIEWPORT)
dwg_get_OBJECT (obj_am_gref_axis, AM_GREF_AXIS)
dwg_get_OBJECT (obj_am_gref_plane, AM_GREF_PLANE)
dwg_get_OBJECT (obj_am_ortho_view, AM_ORTHO_VIEW)
dwg_get_OBJECT (obj_am_ortho_view_orient, AM_ORTHO_VIEW_ORIENT)
dwg_get_OBJECT (obj_am_viewdimdiameter, AM_VIEWDIMDIAMETER)
dwg_get_OBJECT (obj_am_viewdimlinear, AM_VIEWDIMLINEAR)
dwg_get_OBJECT (obj_am_viewdimparmap, AM_VIEWDIMPARMAP)
dwg_get_OBJECT (obj_am_view_display, AM_VIEW_DISPLAY)
dwg_get_OBJECT (obj_am_view_select_filter, AM_VIEW_SELECT_FILTER)
dwg_get_OBJECT (obj_am_vwnoteadapter, AM_VWNOTEADAPTER)
dwg_get_OBJECT (obj_angdimobjectcontextdata, ANGDIMOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_annotscaleobjectcontextdata, ANNOTSCALEOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_assoc3pointangulardimactionbody, ASSOC3POINTANGULARDIMACTIONBODY)
dwg_get_OBJECT (obj_assocactionparam, ASSOCACTIONPARAM)
dwg_get_OBJECT (obj_assocaligneddimactionbody, ASSOCALIGNEDDIMACTIONBODY)
dwg_get_OBJECT (obj_assocarrayactionbody, ASSOCARRAYACTIONBODY)
dwg_get_OBJECT (obj_assocasmbodyactionparam, ASSOCASMBODYACTIONPARAM)
dwg_get_OBJECT (obj_assocblendsurfaceactionbody, ASSOCBLENDSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocbooloperactionbody, ASSOCBOOLOPERACTIONBODY)
dwg_get_OBJECT (obj_assoccloneandpositionentityactionbody, ASSOCCLONEANDPOSITIONENTITYACTIONBODY)
dwg_get_OBJECT (obj_assoccompoundactionparam, ASSOCCOMPOUNDACTIONPARAM)
dwg_get_OBJECT (obj_assoccoordsystemactionparam, ASSOCCOORDSYSTEMACTIONPARAM)
dwg_get_OBJECT (obj_assocedgeactionparam, ASSOCEDGEACTIONPARAM)
dwg_get_OBJECT (obj_assocextendsurfaceactionbody, ASSOCEXTENDSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocextrudedsurfaceactionbody, ASSOCEXTRUDEDSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocfaceactionparam, ASSOCFACEACTIONPARAM)
dwg_get_OBJECT (obj_assocfilletsurfaceactionbody, ASSOCFILLETSURFACEACTIONBODY)
dwg_get_OBJECT (obj_associmpliedsurfaceorsolidactionbody, ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY)
dwg_get_OBJECT (obj_associnventorperssubentidmanager, ASSOCINVENTORPERSSUBENTIDMANAGER)
dwg_get_OBJECT (obj_assocloftedsurfaceactionbody, ASSOCLOFTEDSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocmleaderactionbody, ASSOCMLEADERACTIONBODY)
dwg_get_OBJECT (obj_assocnetworksurfaceactionbody, ASSOCNETWORKSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocobjectactionparam, ASSOCOBJECTACTIONPARAM)
dwg_get_OBJECT (obj_assocoffsetsurfaceactionbody, ASSOCOFFSETSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocordinatedimactionbody, ASSOCORDINATEDIMACTIONBODY)
dwg_get_OBJECT (obj_assocosnappointrefactionparam, ASSOCOSNAPPOINTREFACTIONPARAM)
dwg_get_OBJECT (obj_assocpatchsurfaceactionbody, ASSOCPATCHSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocpathactionparam, ASSOCPATHACTIONPARAM)
dwg_get_OBJECT (obj_assocperssubentmanager, ASSOCPERSSUBENTMANAGER)
dwg_get_OBJECT (obj_assocplanesurfaceactionbody, ASSOCPLANESURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocpointrefactionparam, ASSOCPOINTREFACTIONPARAM)
dwg_get_OBJECT (obj_assocpositionentityactionbody, ASSOCPOSITIONENTITYACTIONBODY)
dwg_get_OBJECT (obj_assocrestoreentitystateactionbody, ASSOCRESTOREENTITYSTATEACTIONBODY)
dwg_get_OBJECT (obj_assocrevolvedsurfaceactionbody, ASSOCREVOLVEDSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocrotateddimactionbody, ASSOCROTATEDDIMACTIONBODY)
dwg_get_OBJECT (obj_assocsweptsurfaceactionbody, ASSOCSWEPTSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assoctrimmingbodyactionparam, ASSOCTRIMMINGBODYACTIONPARAM)
dwg_get_OBJECT (obj_assoctrimmingpathactionparam, ASSOCTRIMMINGPATHACTIONPARAM)
dwg_get_OBJECT (obj_assoctrimsurfaceactionbody, ASSOCTRIMSURFACEACTIONBODY)
dwg_get_OBJECT (obj_assocvertexactionparam, ASSOCVERTEXACTIONPARAM)
dwg_get_OBJECT (obj_assocviewborderactionparam, ASSOCVIEWBORDERACTIONPARAM)
dwg_get_OBJECT (obj_assocviewlabelactionparam, ASSOCVIEWLABELACTIONPARAM)
dwg_get_OBJECT (obj_assocviewrepactionbody, ASSOCVIEWREPACTIONBODY)
dwg_get_OBJECT (obj_assocviewrepactionparam, ASSOCVIEWREPACTIONPARAM)
dwg_get_OBJECT (obj_assocviewrephatchactionparam, ASSOCVIEWREPHATCHACTIONPARAM)
dwg_get_OBJECT (obj_assocviewrephatchmanager, ASSOCVIEWREPHATCHMANAGER)
dwg_get_OBJECT (obj_assocviewstyleactionparam, ASSOCVIEWSTYLEACTIONPARAM)
dwg_get_OBJECT (obj_assocviewsymbolactionparam, ASSOCVIEWSYMBOLACTIONPARAM)
dwg_get_OBJECT (obj_blockalignedconstraintparameter, BLOCKALIGNEDCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blockangularconstraintparameter, BLOCKANGULARCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blockarrayaction, BLOCKARRAYACTION)
dwg_get_OBJECT (obj_blockdiametricconstraintparameter, BLOCKDIAMETRICCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blocklinearconstraintparameter, BLOCKLINEARCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blocklinearparameter, BLOCKLINEARPARAMETER)
dwg_get_OBJECT (obj_blocklookupaction, BLOCKLOOKUPACTION)
dwg_get_OBJECT (obj_blocklookupparameter, BLOCKLOOKUPPARAMETER)
dwg_get_OBJECT (obj_blockpointparameter, BLOCKPOINTPARAMETER)
dwg_get_OBJECT (obj_blockpolargrip, BLOCKPOLARGRIP)
dwg_get_OBJECT (obj_blockpolarparameter, BLOCKPOLARPARAMETER)
dwg_get_OBJECT (obj_blockpolarstretchaction, BLOCKPOLARSTRETCHACTION)
dwg_get_OBJECT (obj_blockpropertiestable, BLOCKPROPERTIESTABLE)
dwg_get_OBJECT (obj_blockpropertiestablegrip, BLOCKPROPERTIESTABLEGRIP)
dwg_get_OBJECT (obj_blockradialconstraintparameter, BLOCKRADIALCONSTRAINTPARAMETER)
dwg_get_OBJECT (obj_blockrotationparameter, BLOCKROTATIONPARAMETER)
dwg_get_OBJECT (obj_blockstretchaction, BLOCKSTRETCHACTION)
dwg_get_OBJECT (obj_blockuserparameter, BLOCKUSERPARAMETER)
dwg_get_OBJECT (obj_blockvisibilityparameter, BLOCKVISIBILITYPARAMETER)
dwg_get_OBJECT (obj_blockxygrip, BLOCKXYGRIP)
dwg_get_OBJECT (obj_blockxyparameter, BLOCKXYPARAMETER)
dwg_get_OBJECT (obj_breakdata, BREAKDATA)
dwg_get_OBJECT (obj_breakpointref, BREAKPOINTREF)
dwg_get_OBJECT (obj_camsstructbtnstate, CAMSSTRUCTBTNSTATE)
dwg_get_OBJECT (obj_centerlineactionbody, CENTERLINEACTIONBODY)
dwg_get_OBJECT (obj_centermarkactionbody, CENTERMARKACTIONBODY)
dwg_get_OBJECT (obj_csacdocumentoptions, CSACDOCUMENTOPTIONS)
dwg_get_OBJECT (obj_curvepath, CURVEPATH)
dwg_get_OBJECT (obj_datalink, DATALINK)
dwg_get_OBJECT (obj_dbcolor, DBCOLOR)
dwg_get_OBJECT (obj_dmdimobjectcontextdata, DMDIMOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_dynamicblockproxynode, DYNAMICBLOCKPROXYNODE)
dwg_get_OBJECT (obj_fcfobjectcontextdata, FCFOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_fusionbulletin, FUSIONBULLETIN)
dwg_get_OBJECT (obj_geomapdef, GEOMAPDEF)
dwg_get_OBJECT (obj_gradient_background, GRADIENT_BACKGROUND)
dwg_get_OBJECT (obj_ground_plane_background, GROUND_PLANE_BACKGROUND)
dwg_get_OBJECT (obj_ibl_background, IBL_BACKGROUND)
dwg_get_OBJECT (obj_idwstream, IDWSTREAM)
dwg_get_OBJECT (obj_idwversion, IDWVERSION)
dwg_get_OBJECT (obj_image_background, IMAGE_BACKGROUND)
dwg_get_OBJECT (obj_im_static_man, IM_STATIC_MAN)
dwg_get_OBJECT (obj_lightlist, LIGHTLIST)
dwg_get_OBJECT (obj_lscompoundcomponent, LSCOMPOUNDCOMPONENT)
dwg_get_OBJECT (obj_lsdefinition, LSDEFINITION)
dwg_get_OBJECT (obj_lsinternalcomponent, LSINTERNALCOMPONENT)
dwg_get_OBJECT (obj_lspointcomponent, LSPOINTCOMPONENT)
dwg_get_OBJECT (obj_lsstrokepatterncomponent, LSSTROKEPATTERNCOMPONENT)
dwg_get_OBJECT (obj_lssymbolcomponent, LSSYMBOLCOMPONENT)
dwg_get_OBJECT (obj_mleaderobjectcontextdata, MLEADEROBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_motionpath, MOTIONPATH)
dwg_get_OBJECT (obj_mtextattributeobjectcontextdata, MTEXTATTRIBUTEOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_navisworksmodeldef, NAVISWORKSMODELDEF)
dwg_get_OBJECT (obj_newstdpartparlist, NEWSTDPARTPARLIST)
dwg_get_OBJECT (obj_notetemplatedata, NOTETEMPLATEDATA)
dwg_get_OBJECT (obj_object_ptr, OBJECT_PTR)
dwg_get_OBJECT (obj_orddimobjectcontextdata, ORDDIMOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_partial_viewing_index, PARTIAL_VIEWING_INDEX)
dwg_get_OBJECT (obj_pointcloudcolormap, POINTCLOUDCOLORMAP)
dwg_get_OBJECT (obj_pointclouddef, POINTCLOUDDEF)
dwg_get_OBJECT (obj_pointclouddefex, POINTCLOUDDEFEX)
dwg_get_OBJECT (obj_pointclouddef_reactor, POINTCLOUDDEF_REACTOR)
dwg_get_OBJECT (obj_pointclouddef_reactor_ex, POINTCLOUDDEF_REACTOR_EX)
dwg_get_OBJECT (obj_pointpath, POINTPATH)
dwg_get_OBJECT (obj_proxy_object, PROXY_OBJECT)
dwg_get_OBJECT (obj_radimlgobjectcontextdata, RADIMLGOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_radimobjectcontextdata, RADIMOBJECTCONTEXTDATA)
dwg_get_OBJECT (obj_redirectionsstream, REDIRECTIONSSTREAM)
dwg_get_OBJECT (obj_referencedata, REFERENCEDATA)
dwg_get_OBJECT (obj_renderentry, RENDERENTRY)
dwg_get_OBJECT (obj_rendersettings, RENDERSETTINGS)
dwg_get_OBJECT (obj_section_settings, SECTION_SETTINGS)
dwg_get_OBJECT (obj_solid_background, SOLID_BACKGROUND)
dwg_get_OBJECT (obj_spatial_index, SPATIAL_INDEX)
dwg_get_OBJECT (obj_synergybulletin, SYNERGYBULLETIN)
dwg_get_OBJECT (obj_synergymappings, SYNERGYMAPPINGS)
dwg_get_OBJECT (obj_system_var_base, SYSTEM_VAR_BASE)
dwg_get_OBJECT (obj_tablecontent, TABLECONTENT)
dwg_get_OBJECT (obj_viewrepcutdefinition, VIEWREPCUTDEFINITION)
dwg_get_OBJECT (obj_viewrepdetaildefinition, VIEWREPDETAILDEFINITION)
dwg_get_OBJECT (obj_viewrepfusionsource, VIEWREPFUSIONSOURCE)
dwg_get_OBJECT (obj_viewrepinventorsource, VIEWREPINVENTORSOURCE)
dwg_get_OBJECT (obj_viewrepmodelplanedef, VIEWREPMODELPLANEDEF)
dwg_get_OBJECT (obj_viewrepmodelspacesource, VIEWREPMODELSPACESOURCE)
dwg_get_OBJECT (obj_viewreporientation, VIEWREPORIENTATION)
dwg_get_OBJECT (obj_viewreporientationdef, VIEWREPORIENTATIONDEF)
dwg_get_OBJECT (obj_viewrepprojectiondef, VIEWREPPROJECTIONDEF)
dwg_get_OBJECT (obj_viewrepsectiondefinition, VIEWREPSECTIONDEFINITION)
dwg_get_OBJECT (obj_viewrepsource, VIEWREPSOURCE)
dwg_get_OBJECT (obj_viewrepsourcemgr, VIEWREPSOURCEMGR)
dwg_get_OBJECT (obj_viewrepstandard, VIEWREPSTANDARD)
dwg_get_OBJECT (obj_assocarraymodifyparameters, ASSOCARRAYMODIFYPARAMETERS)
dwg_get_OBJECT (obj_assocarraypathparameters, ASSOCARRAYPATHPARAMETERS)
dwg_get_OBJECT (obj_assocarraypolarparameters, ASSOCARRAYPOLARPARAMETERS)
dwg_get_OBJECT (obj_assocarrayrectangularparameters, ASSOCARRAYRECTANGULARPARAMETERS)
#  ifdef DEBUG_CLASSES
  dwg_get_OBJECT (obj_acamgbomstandardbsi, ACAMGBOMSTANDARDBSI)
  dwg_get_OBJECT (obj_acamgbomstandardgb, ACAMGBOMSTANDARDGB)
  dwg_get_OBJECT (obj_acamgbomstandardgost, ACAMGBOMSTANDARDGOST)
  dwg_get_OBJECT (obj_acamgbomstandardjis, ACAMGBOMSTANDARDJIS)
  dwg_get_OBJECT (obj_acdbresobject, ACDBRESOBJECT)
  dwg_get_OBJECT (obj_acmidstandardjis, ACMIDSTANDARDJIS)
  dwg_get_OBJECT (obj_acmidstdjis, ACMIDSTDJIS)
  dwg_get_OBJECT (obj_acmparampropmgr, ACMPARAMPROPMGR)
  dwg_get_OBJECT (obj_acmpptemplatemgr, ACMPPTEMPLATEMGR)
  dwg_get_OBJECT (obj_acmppviewdatafiler, ACMPPVIEWDATAFILER)
  dwg_get_OBJECT (obj_acmtaperstandardgost, ACMTAPERSTANDARDGOST)
  dwg_get_OBJECT (obj_aeccu_col_profile_rel, AECCU_COL_PROFILE_REL)
  dwg_get_OBJECT (obj_aecc_annotation, AECC_ANNOTATION)
  dwg_get_OBJECT (obj_aecc_band_style, AECC_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_band_style_set, AECC_BAND_STYLE_SET)
  dwg_get_OBJECT (obj_aecc_buildingelementcol, AECC_BUILDINGELEMENTCOL)
  dwg_get_OBJECT (obj_aecc_civil_viewport_config, AECC_CIVIL_VIEWPORT_CONFIG)
  dwg_get_OBJECT (obj_aecc_contour_style, AECC_CONTOUR_STYLE)
  dwg_get_OBJECT (obj_aecc_csv_viewport_config, AECC_CSV_VIEWPORT_CONFIG)
  dwg_get_OBJECT (obj_aecc_db_cfdbdata, AECC_DB_CFDBDATA)
  dwg_get_OBJECT (obj_aecc_db_cfdb_bounded_vol_surface, AECC_DB_CFDB_BOUNDED_VOL_SURFACE)
  dwg_get_OBJECT (obj_aecc_db_cfdb_volume_set, AECC_DB_CFDB_VOLUME_SET)
  dwg_get_OBJECT (obj_aecc_db_cfdb_volume_surface, AECC_DB_CFDB_VOLUME_SURFACE)
  dwg_get_OBJECT (obj_aecc_disp_rep, AECC_DISP_REP)
  dwg_get_OBJECT (obj_aecc_disp_rep_alignment_pi_labeling, AECC_DISP_REP_ALIGNMENT_PI_LABELING)
  dwg_get_OBJECT (obj_aecc_disp_rep_curve_table, AECC_DISP_REP_CURVE_TABLE)
  dwg_get_OBJECT (obj_aecc_disp_rep_line_table, AECC_DISP_REP_LINE_TABLE)
  dwg_get_OBJECT (obj_aecc_disp_rep_pressure_part_csv, AECC_DISP_REP_PRESSURE_PART_CSV)
  dwg_get_OBJECT (obj_aecc_disp_rep_rehab_note_label, AECC_DISP_REP_REHAB_NOTE_LABEL)
  dwg_get_OBJECT (obj_aecc_disp_rep_surface, AECC_DISP_REP_SURFACE)
  dwg_get_OBJECT (obj_aecc_graph_style, AECC_GRAPH_STYLE)
  dwg_get_OBJECT (obj_aecc_internal_points_api, AECC_INTERNAL_POINTS_API)
  dwg_get_OBJECT (obj_aecc_label_block_style, AECC_LABEL_BLOCK_STYLE)
  dwg_get_OBJECT (obj_aecc_label_collector_style, AECC_LABEL_COLLECTOR_STYLE)
  dwg_get_OBJECT (obj_aecc_label_style, AECC_LABEL_STYLE)
  dwg_get_OBJECT (obj_aecc_label_text_propfieldobject_style, AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE)
  dwg_get_OBJECT (obj_aecc_label_text_style, AECC_LABEL_TEXT_STYLE)
  dwg_get_OBJECT (obj_aecc_label_tick_style, AECC_LABEL_TICK_STYLE)
  dwg_get_OBJECT (obj_aecc_local_coordinate_system, AECC_LOCAL_COORDINATE_SYSTEM)
  dwg_get_OBJECT (obj_aecc_marker_style, AECC_MARKER_STYLE)
  dwg_get_OBJECT (obj_aecc_network_pipe_runs, AECC_NETWORK_PIPE_RUNS)
  dwg_get_OBJECT (obj_aecc_network_truesection, AECC_NETWORK_TRUESECTION)
  dwg_get_OBJECT (obj_aecc_pointcloud_data, AECC_POINTCLOUD_DATA)
  dwg_get_OBJECT (obj_aecc_profile_view_band_style, AECC_PROFILE_VIEW_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_profile_view_cogo_band_style, AECC_PROFILE_VIEW_COGO_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_profile_view_distance_band_style, AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_profile_view_road_design_band_style, AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_profile_view_speed_band_style, AECC_PROFILE_VIEW_SPEED_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_referenced_item_host, AECC_REFERENCED_ITEM_HOST)
  dwg_get_OBJECT (obj_aecc_referenced_style_cache, AECC_REFERENCED_STYLE_CACHE)
  dwg_get_OBJECT (obj_aecc_referenced_style_info_host, AECC_REFERENCED_STYLE_INFO_HOST)
  dwg_get_OBJECT (obj_aecc_referenced_style_info_index, AECC_REFERENCED_STYLE_INFO_INDEX)
  dwg_get_OBJECT (obj_aecc_referenced_template_host, AECC_REFERENCED_TEMPLATE_HOST)
  dwg_get_OBJECT (obj_aecc_referenced_template_record_list, AECC_REFERENCED_TEMPLATE_RECORD_LIST)
  dwg_get_OBJECT (obj_aecc_section_view_band_style, AECC_SECTION_VIEW_BAND_STYLE)
  dwg_get_OBJECT (obj_aecc_str_catchment_area_group, AECC_STR_CATCHMENT_AREA_GROUP)
  dwg_get_OBJECT (obj_aecc_str_catchment_area_groups, AECC_STR_CATCHMENT_AREA_GROUPS)
  dwg_get_OBJECT (obj_aecc_style, AECC_STYLE)
  dwg_get_OBJECT (obj_aecc_subassembly_style, AECC_SUBASSEMBLY_STYLE)
  dwg_get_OBJECT (obj_aecc_user_defined_attribute, AECC_USER_DEFINED_ATTRIBUTE)
  dwg_get_OBJECT (obj_aecc_viewport_config, AECC_VIEWPORT_CONFIG)
  dwg_get_OBJECT (obj_aecmx_db_disp_rep_dim_group, AECMX_DB_DISP_REP_DIM_GROUP)
  dwg_get_OBJECT (obj_aecs_disp_rep_member, AECS_DISP_REP_MEMBER)
  dwg_get_OBJECT (obj_aecs_disp_rep_member_model, AECS_DISP_REP_MEMBER_MODEL)
  dwg_get_OBJECT (obj_aecs_disp_rep_member_plan, AECS_DISP_REP_MEMBER_PLAN)
  dwg_get_OBJECT (obj_aecs_disp_rep_member_projected, AECS_DISP_REP_MEMBER_PROJECTED)
  dwg_get_OBJECT (obj_aec_aecdbareagroupdef, AEC_AECDBAREAGROUPDEF)
  dwg_get_OBJECT (obj_aec_aecdbareamodifier, AEC_AECDBAREAMODIFIER)
  dwg_get_OBJECT (obj_aec_aecsdbdisprepmemberplan100, AEC_AECSDBDISPREPMEMBERPLAN100)
  dwg_get_OBJECT (obj_aec_aecsdbdisprepmemberplan50, AEC_AECSDBDISPREPMEMBERPLAN50)
  dwg_get_OBJECT (obj_aec_anchor, AEC_ANCHOR)
  dwg_get_OBJECT (obj_aec_anchortoreffreetrans, AEC_ANCHORTOREFFREETRANS)
  dwg_get_OBJECT (obj_aec_anchortoreffreetransopening, AEC_ANCHORTOREFFREETRANSOPENING)
  dwg_get_OBJECT (obj_aec_anchor_bub_to_colgrid, AEC_ANCHOR_BUB_TO_COLGRID)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_curve, AEC_ANCHOR_ENT_TO_CURVE)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_ent, AEC_ANCHOR_ENT_TO_ENT)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_grid_assembly, AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_layout_cell, AEC_ANCHOR_ENT_TO_LAYOUT_CELL)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_layout_node, AEC_ANCHOR_ENT_TO_LAYOUT_NODE)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_layout_volume, AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_spaceboundary, AEC_ANCHOR_ENT_TO_SPACEBOUNDARY)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_stair_landing, AEC_ANCHOR_ENT_TO_STAIR_LANDING)
  dwg_get_OBJECT (obj_aec_anchor_ent_to_wall, AEC_ANCHOR_ENT_TO_WALL)
  dwg_get_OBJECT (obj_aec_anchor_extended_tag_to_ent, AEC_ANCHOR_EXTENDED_TAG_TO_ENT)
  dwg_get_OBJECT (obj_aec_anchor_free_railing_to_stair, AEC_ANCHOR_FREE_RAILING_TO_STAIR)
  dwg_get_OBJECT (obj_aec_anchor_lead_ent_to_node, AEC_ANCHOR_LEAD_ENT_TO_NODE)
  dwg_get_OBJECT (obj_aec_anchor_mvb_to_ucs, AEC_ANCHOR_MVB_TO_UCS)
  dwg_get_OBJECT (obj_aec_anchor_point_to_ent, AEC_ANCHOR_POINT_TO_ENT)
  dwg_get_OBJECT (obj_aec_anchor_railing, AEC_ANCHOR_RAILING)
  dwg_get_OBJECT (obj_aec_anchor_railing_to_stair, AEC_ANCHOR_RAILING_TO_STAIR)
  dwg_get_OBJECT (obj_aec_anchor_tag_to_ent, AEC_ANCHOR_TAG_TO_ENT)
  dwg_get_OBJECT (obj_aec_anchor_to_n_ref, AEC_ANCHOR_TO_N_REF)
  dwg_get_OBJECT (obj_aec_anchor_to_ref, AEC_ANCHOR_TO_REF)
  dwg_get_OBJECT (obj_aec_anchor_winassembly_to_wall, AEC_ANCHOR_WINASSEMBLY_TO_WALL)
  dwg_get_OBJECT (obj_aec_block_ref_path, AEC_BLOCK_REF_PATH)
  dwg_get_OBJECT (obj_aec_block_ref_path_dict_rec, AEC_BLOCK_REF_PATH_DICT_REC)
  dwg_get_OBJECT (obj_aec_dict_record, AEC_DICT_RECORD)
  dwg_get_OBJECT (obj_aec_dimgroup_override_container, AEC_DIMGROUP_OVERRIDE_CONTAINER)
  dwg_get_OBJECT (obj_aec_disprepaecdbdisprepmasselemplancommon, AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON)
  dwg_get_OBJECT (obj_aec_disprepaecdbdisprepopeningplancommon, AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON)
  dwg_get_OBJECT (obj_aec_disprepaecdbdisprepopeningplancommonhatched, AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED)
  dwg_get_OBJECT (obj_aec_disp_props, AEC_DISP_PROPS)
  dwg_get_OBJECT (obj_aec_disp_props_door_plan_ger, AEC_DISP_PROPS_DOOR_PLAN_GER)
  dwg_get_OBJECT (obj_aec_disp_props_openingbase, AEC_DISP_PROPS_OPENINGBASE)
  dwg_get_OBJECT (obj_aec_disp_props_profilebased, AEC_DISP_PROPS_PROFILEBASED)
  dwg_get_OBJECT (obj_aec_disp_rep, AEC_DISP_REP)
  dwg_get_OBJECT (obj_aec_disp_rep_clip_volume, AEC_DISP_REP_CLIP_VOLUME)
  dwg_get_OBJECT (obj_aec_disp_rep_col_block, AEC_DISP_REP_COL_BLOCK)
  dwg_get_OBJECT (obj_aec_disp_rep_col_circarc2d, AEC_DISP_REP_COL_CIRCARC2D)
  dwg_get_OBJECT (obj_aec_disp_rep_col_concoincident, AEC_DISP_REP_COL_CONCOINCIDENT)
  dwg_get_OBJECT (obj_aec_disp_rep_col_conconcentric, AEC_DISP_REP_COL_CONCONCENTRIC)
  dwg_get_OBJECT (obj_aec_disp_rep_col_conequaldistance, AEC_DISP_REP_COL_CONEQUALDISTANCE)
  dwg_get_OBJECT (obj_aec_disp_rep_col_conequalradius, AEC_DISP_REP_COL_CONEQUALRADIUS)
  dwg_get_OBJECT (obj_aec_disp_rep_col_conmidpoint, AEC_DISP_REP_COL_CONMIDPOINT)
  dwg_get_OBJECT (obj_aec_disp_rep_col_connector, AEC_DISP_REP_COL_CONNECTOR)
  dwg_get_OBJECT (obj_aec_disp_rep_col_connormal, AEC_DISP_REP_COL_CONNORMAL)
  dwg_get_OBJECT (obj_aec_disp_rep_col_conparallel, AEC_DISP_REP_COL_CONPARALLEL)
  dwg_get_OBJECT (obj_aec_disp_rep_col_conperpendicular, AEC_DISP_REP_COL_CONPERPENDICULAR)
  dwg_get_OBJECT (obj_aec_disp_rep_col_consymmetric, AEC_DISP_REP_COL_CONSYMMETRIC)
  dwg_get_OBJECT (obj_aec_disp_rep_col_contangent, AEC_DISP_REP_COL_CONTANGENT)
  dwg_get_OBJECT (obj_aec_disp_rep_col_dimangle, AEC_DISP_REP_COL_DIMANGLE)
  dwg_get_OBJECT (obj_aec_disp_rep_col_dimdiameter, AEC_DISP_REP_COL_DIMDIAMETER)
  dwg_get_OBJECT (obj_aec_disp_rep_col_dimdistance, AEC_DISP_REP_COL_DIMDISTANCE)
  dwg_get_OBJECT (obj_aec_disp_rep_col_dimlength, AEC_DISP_REP_COL_DIMLENGTH)
  dwg_get_OBJECT (obj_aec_disp_rep_col_dimmajorradius, AEC_DISP_REP_COL_DIMMAJORRADIUS)
  dwg_get_OBJECT (obj_aec_disp_rep_col_dimminorradius, AEC_DISP_REP_COL_DIMMINORRADIUS)
  dwg_get_OBJECT (obj_aec_disp_rep_col_elliparc2d, AEC_DISP_REP_COL_ELLIPARC2D)
  dwg_get_OBJECT (obj_aec_disp_rep_col_layoutdata, AEC_DISP_REP_COL_LAYOUTDATA)
  dwg_get_OBJECT (obj_aec_disp_rep_col_line2d, AEC_DISP_REP_COL_LINE2D)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier, AEC_DISP_REP_COL_MODIFIER)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_add, AEC_DISP_REP_COL_MODIFIER_ADD)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_cutplane, AEC_DISP_REP_COL_MODIFIER_CUTPLANE)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_extrusion, AEC_DISP_REP_COL_MODIFIER_EXTRUSION)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_group, AEC_DISP_REP_COL_MODIFIER_GROUP)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_path, AEC_DISP_REP_COL_MODIFIER_PATH)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_subtract, AEC_DISP_REP_COL_MODIFIER_SUBTRACT)
  dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_transition, AEC_DISP_REP_COL_MODIFIER_TRANSITION)
  dwg_get_OBJECT (obj_aec_disp_rep_col_point2d, AEC_DISP_REP_COL_POINT2D)
  dwg_get_OBJECT (obj_aec_disp_rep_col_profile, AEC_DISP_REP_COL_PROFILE)
  dwg_get_OBJECT (obj_aec_disp_rep_col_workplane, AEC_DISP_REP_COL_WORKPLANE)
  dwg_get_OBJECT (obj_aec_disp_rep_col_workplane_ref, AEC_DISP_REP_COL_WORKPLANE_REF)
  dwg_get_OBJECT (obj_aec_disp_rep_curtain_wall_layout, AEC_DISP_REP_CURTAIN_WALL_LAYOUT)
  dwg_get_OBJECT (obj_aec_disp_rep_curtain_wall_unit, AEC_DISP_REP_CURTAIN_WALL_UNIT)
  dwg_get_OBJECT (obj_aec_disp_rep_dcm_dimradius, AEC_DISP_REP_DCM_DIMRADIUS)
  dwg_get_OBJECT (obj_aec_disp_rep_door, AEC_DISP_REP_DOOR)
  dwg_get_OBJECT (obj_aec_disp_rep_grid_assembly, AEC_DISP_REP_GRID_ASSEMBLY)
  dwg_get_OBJECT (obj_aec_disp_rep_mass_elem, AEC_DISP_REP_MASS_ELEM)
  dwg_get_OBJECT (obj_aec_disp_rep_mass_group, AEC_DISP_REP_MASS_GROUP)
  dwg_get_OBJECT (obj_aec_disp_rep_openingbase, AEC_DISP_REP_OPENINGBASE)
  dwg_get_OBJECT (obj_aec_disp_rep_polygon, AEC_DISP_REP_POLYGON)
  dwg_get_OBJECT (obj_aec_disp_rep_profilebased, AEC_DISP_REP_PROFILEBASED)
  dwg_get_OBJECT (obj_aec_disp_rep_railing, AEC_DISP_REP_RAILING)
  dwg_get_OBJECT (obj_aec_disp_rep_railing_plan_common, AEC_DISP_REP_RAILING_PLAN_COMMON)
  dwg_get_OBJECT (obj_aec_disp_rep_roof, AEC_DISP_REP_ROOF)
  dwg_get_OBJECT (obj_aec_disp_rep_roofslab, AEC_DISP_REP_ROOFSLAB)
  dwg_get_OBJECT (obj_aec_disp_rep_slab, AEC_DISP_REP_SLAB)
  dwg_get_OBJECT (obj_aec_disp_rep_space, AEC_DISP_REP_SPACE)
  dwg_get_OBJECT (obj_aec_disp_rep_space_boundary, AEC_DISP_REP_SPACE_BOUNDARY)
  dwg_get_OBJECT (obj_aec_disp_rep_stair, AEC_DISP_REP_STAIR)
  dwg_get_OBJECT (obj_aec_disp_rep_stair_plan_common, AEC_DISP_REP_STAIR_PLAN_COMMON)
  dwg_get_OBJECT (obj_aec_disp_rep_wall, AEC_DISP_REP_WALL)
  dwg_get_OBJECT (obj_aec_disp_rep_window, AEC_DISP_REP_WINDOW)
  dwg_get_OBJECT (obj_aec_disp_rep_window_assembly, AEC_DISP_REP_WINDOW_ASSEMBLY)
  dwg_get_OBJECT (obj_aec_disp_rops_stair_plan_common, AEC_DISP_ROPS_STAIR_PLAN_COMMON)
  dwg_get_OBJECT (obj_aec_grid_assembly_style, AEC_GRID_ASSEMBLY_STYLE)
  dwg_get_OBJECT (obj_aec_object, AEC_OBJECT)
  dwg_get_OBJECT (obj_aec_prop_set_override_container, AEC_PROP_SET_OVERRIDE_CONTAINER)
  dwg_get_OBJECT (obj_aec_ref_doc, AEC_REF_DOC)
  dwg_get_OBJECT (obj_aec_stair_winder_type, AEC_STAIR_WINDER_TYPE)
  dwg_get_OBJECT (obj_aec_vars, AEC_VARS)
  dwg_get_OBJECT (obj_aec_vars_aecbcol, AEC_VARS_AECBCOL)
  dwg_get_OBJECT (obj_amdtedgelibrary, AMDTEDGELIBRARY)
  dwg_get_OBJECT (obj_amdtfcflibrary, AMDTFCFLIBRARY)
  dwg_get_OBJECT (obj_amdtjointlibrary, AMDTJOINTLIBRARY)
  dwg_get_OBJECT (obj_amdtsurfprocess, AMDTSURFPROCESS)
  dwg_get_OBJECT (obj_amdtsurftextlibrary, AMDTSURFTEXTLIBRARY)
  dwg_get_OBJECT (obj_amdtweldinglibrary, AMDTWELDINGLIBRARY)
  dwg_get_OBJECT (obj_am_adcirctrline, AM_ADCIRCTRLINE)
  dwg_get_OBJECT (obj_am_adlinctrline, AM_ADLINCTRLINE)
  dwg_get_OBJECT (obj_assocarraymodifyactionbody, ASSOCARRAYMODIFYACTIONBODY)
  dwg_get_OBJECT (obj_assocballoonactionbody, ASSOCBALLOONACTIONBODY)
  dwg_get_OBJECT (obj_assocbendidactionbody, ASSOCBENDIDACTIONBODY)
  dwg_get_OBJECT (obj_assocbendnodeactionbody, ASSOCBENDNODEACTIONBODY)
  dwg_get_OBJECT (obj_assocbendtableactionbody, ASSOCBENDTABLEACTIONBODY)
  dwg_get_OBJECT (obj_assocedgechamferactionbody, ASSOCEDGECHAMFERACTIONBODY)
  dwg_get_OBJECT (obj_assocedgefilletactionbody, ASSOCEDGEFILLETACTIONBODY)
  dwg_get_OBJECT (obj_assocfdmleaderactionbody, ASSOCFDMLEADERACTIONBODY)
  dwg_get_OBJECT (obj_assocpartslistactionbody, ASSOCPARTSLISTACTIONBODY)
  dwg_get_OBJECT (obj_assocreftableactionbody, ASSOCREFTABLEACTIONBODY)
  dwg_get_OBJECT (obj_centermarkpatternactionbody, CENTERMARKPATTERNACTIONBODY)
  dwg_get_OBJECT (obj_contextdatamanager, CONTEXTDATAMANAGER)
  dwg_get_OBJECT (obj_edgeextensionactionbody, EDGEEXTENSIONACTIONBODY)
  dwg_get_OBJECT (obj_mapiammodule, MAPIAMMODULE)
  dwg_get_OBJECT (obj_smartcenteractionbody, SMARTCENTERACTIONBODY)
  dwg_get_OBJECT (obj_smartcenteractionbodybase, SMARTCENTERACTIONBODYBASE)
  dwg_get_OBJECT (obj_sunstudy, SUNSTUDY)
  dwg_get_OBJECT (obj_tvdeviceproperties, TVDEVICEPROPERTIES)
  dwg_get_OBJECT (obj_viewrep, VIEWREP)
  //dwg_get_OBJECT (obj_abshdrawingsettings, ABSHDRAWINGSETTINGS)
  //dwg_get_OBJECT (obj_acaecustobj, ACAECUSTOBJ)
  //dwg_get_OBJECT (obj_acaeeemgrobj, ACAEEEMGROBJ)
  //dwg_get_OBJECT (obj_acamgrcompdefset, ACAMGRCOMPDEFSET)
  //dwg_get_OBJECT (obj_acammvdbackupobject, ACAMMVDBACKUPOBJECT)
  //dwg_get_OBJECT (obj_acamwblocktempents, ACAMWBLOCKTEMPENTS)
  //dwg_get_OBJECT (obj_acarrayjigentity, ACARRAYJIGENTITY)
  //dwg_get_OBJECT (obj_acdbentitycache, ACDBENTITYCACHE)
  //dwg_get_OBJECT (obj_acdb_hatchscalecontextdata_class, ACDB_HATCHSCALECONTEXTDATA_CLASS)
  //dwg_get_OBJECT (obj_acdb_hatchviewcontextdata_class, ACDB_HATCHVIEWCONTEXTDATA_CLASS)
  //dwg_get_OBJECT (obj_acdb_proxy_entity_data, ACDB_PROXY_ENTITY_DATA)
  //dwg_get_OBJECT (obj_acdsrecord, ACDSRECORD)
  //dwg_get_OBJECT (obj_acdsschema, ACDSSCHEMA)
  //dwg_get_OBJECT (obj_acmaplegenddbobject, ACMAPLEGENDDBOBJECT)
  //dwg_get_OBJECT (obj_acmaplegenditemdbobject, ACMAPLEGENDITEMDBOBJECT)
  //dwg_get_OBJECT (obj_acmapmapviewportdbobject, ACMAPMAPVIEWPORTDBOBJECT)
  //dwg_get_OBJECT (obj_acmapprintlayoutelementdbobjectcontainer, ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER)
  //dwg_get_OBJECT (obj_acmedrawingman, ACMEDRAWINGMAN)
  //dwg_get_OBJECT (obj_acmeview, ACMEVIEW)
  //dwg_get_OBJECT (obj_acme_database, ACME_DATABASE)
  //dwg_get_OBJECT (obj_acme_document, ACME_DOCUMENT)
  //dwg_get_OBJECT (obj_acmpickobj, ACMPICKOBJ)
  //dwg_get_OBJECT (obj_ac_am_dirty_nodes, AC_AM_DIRTY_NODES)
  //dwg_get_OBJECT (obj_ac_am_transform_ghost, AC_AM_TRANSFORM_GHOST)
  //dwg_get_OBJECT (obj_adappl, ADAPPL)
  //dwg_get_OBJECT (obj_aecidbcolor, AECIDBCOLOR)
  //dwg_get_OBJECT (obj_aecidbcolormap, AECIDBCOLORMAP)
  //dwg_get_OBJECT (obj_aecidbembeddedimagedata, AECIDBEMBEDDEDIMAGEDATA)
  //dwg_get_OBJECT (obj_aecidbembeddedrasterimage, AECIDBEMBEDDEDRASTERIMAGE)
  //dwg_get_OBJECT (obj_aecidbembeddedrasterimagedef, AECIDBEMBEDDEDRASTERIMAGEDEF)
  //dwg_get_OBJECT (obj_aecidbrasterimagedef, AECIDBRASTERIMAGEDEF)
  //dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_loft, AEC_DISP_REP_COL_MODIFIER_LOFT)
  //dwg_get_OBJECT (obj_aec_disp_rep_col_modifier_revolve, AEC_DISP_REP_COL_MODIFIER_REVOLVE)
  //dwg_get_OBJECT (obj_aec_notification_tracker, AEC_NOTIFICATION_TRACKER)
  //dwg_get_OBJECT (obj_aec_refedit_status_tracker, AEC_REFEDIT_STATUS_TRACKER)
  //dwg_get_OBJECT (obj_aec_vars_aecbbldsrv, AEC_VARS_AECBBLDSRV)
  //dwg_get_OBJECT (obj_alignmentgripentity, ALIGNMENTGRIPENTITY)
  //dwg_get_OBJECT (obj_amdtadmenustate, AMDTADMENUSTATE)
  //dwg_get_OBJECT (obj_amdtammenustate, AMDTAMMENUSTATE)
  //dwg_get_OBJECT (obj_amdtbrowserdbtab, AMDTBROWSERDBTAB)
  //dwg_get_OBJECT (obj_amdtdmmenustate, AMDTDMMENUSTATE)
  //dwg_get_OBJECT (obj_amdtmcommenustate, AMDTMCOMMENUSTATE)
  //dwg_get_OBJECT (obj_amdtmenustatemgr, AMDTMENUSTATEMGR)
  //dwg_get_OBJECT (obj_binrecord, BINRECORD)
  //dwg_get_OBJECT (obj_camscatalogappobject, CAMSCATALOGAPPOBJECT)
  //dwg_get_OBJECT (obj_catalogstate, CATALOGSTATE)
  //dwg_get_OBJECT (obj_cbrowserappobject, CBROWSERAPPOBJECT)
  //dwg_get_OBJECT (obj_depmgr, DEPMGR)
  //dwg_get_OBJECT (obj_dmbaseelement, DMBASEELEMENT)
  //dwg_get_OBJECT (obj_dmdefaultstyle, DMDEFAULTSTYLE)
  //dwg_get_OBJECT (obj_dmfastdisplayelement, DMFASTDISPLAYELEMENT)
  //dwg_get_OBJECT (obj_dmgroup, DMGROUP)
  //dwg_get_OBJECT (obj_dmlegend, DMLEGEND)
  //dwg_get_OBJECT (obj_dmmap, DMMAP)
  //dwg_get_OBJECT (obj_dmmapmanager, DMMAPMANAGER)
  //dwg_get_OBJECT (obj_dmstylecategory, DMSTYLECATEGORY)
  //dwg_get_OBJECT (obj_dmstylelibrary, DMSTYLELIBRARY)
  //dwg_get_OBJECT (obj_dmstylereference, DMSTYLEREFERENCE)
  //dwg_get_OBJECT (obj_dmstylizedentitiestable, DMSTYLIZEDENTITIESTABLE)
  //dwg_get_OBJECT (obj_dmsurrogatestylesets, DMSURROGATESTYLESETS)
  //dwg_get_OBJECT (obj_dm_placeholder, DM_PLACEHOLDER)
  //dwg_get_OBJECT (obj_exactermxrefmap, EXACTERMXREFMAP)
  //dwg_get_OBJECT (obj_exacxrefpanelobject, EXACXREFPANELOBJECT)
  //dwg_get_OBJECT (obj_expo_notifyblock, EXPO_NOTIFYBLOCK)
  //dwg_get_OBJECT (obj_expo_notifyhall, EXPO_NOTIFYHALL)
  //dwg_get_OBJECT (obj_expo_notifypillar, EXPO_NOTIFYPILLAR)
  //dwg_get_OBJECT (obj_expo_notifystand, EXPO_NOTIFYSTAND)
  //dwg_get_OBJECT (obj_expo_notifystandnopoly, EXPO_NOTIFYSTANDNOPOLY)
  //dwg_get_OBJECT (obj_flipactionentity, FLIPACTIONENTITY)
  //dwg_get_OBJECT (obj_gsmanager, GSMANAGER)
  //dwg_get_OBJECT (obj_ird_dsc_dict, IRD_DSC_DICT)
  //dwg_get_OBJECT (obj_ird_dsc_record, IRD_DSC_RECORD)
  //dwg_get_OBJECT (obj_ird_obj_record, IRD_OBJ_RECORD)
  //dwg_get_OBJECT (obj_legendentity, LEGENDENTITY)
  //dwg_get_OBJECT (obj_mapfsmrvobject, MAPFSMRVOBJECT)
  //dwg_get_OBJECT (obj_mapgwsundoobject, MAPGWSUNDOOBJECT)
  //dwg_get_OBJECT (obj_mapmetadataobject, MAPMETADATAOBJECT)
  //dwg_get_OBJECT (obj_mapresourcemanagerobject, MAPRESOURCEMANAGEROBJECT)
  //dwg_get_OBJECT (obj_moveactionentity, MOVEACTIONENTITY)
  //dwg_get_OBJECT (obj_mcdbcontainer2, McDbContainer2)
  //dwg_get_OBJECT (obj_mcdbmarker, McDbMarker)
  //dwg_get_OBJECT (obj_namedappl, NAMEDAPPL)
  //dwg_get_OBJECT (obj_npocollection, NPOCOLLECTION)
  //dwg_get_OBJECT (obj_objcloner, OBJCLONER)
  //dwg_get_OBJECT (obj_parammgr, PARAMMGR)
  //dwg_get_OBJECT (obj_paramscope, PARAMSCOPE)
  //dwg_get_OBJECT (obj_pillar, PILLAR)
  //dwg_get_OBJECT (obj_rotateactionentity, ROTATEACTIONENTITY)
  //dwg_get_OBJECT (obj_scaleactionentity, SCALEACTIONENTITY)
  //dwg_get_OBJECT (obj_stretchactionentity, STRETCHACTIONENTITY)
  //dwg_get_OBJECT (obj_tch_arrow, TCH_ARROW)
  //dwg_get_OBJECT (obj_tch_axis_label, TCH_AXIS_LABEL)
  //dwg_get_OBJECT (obj_tch_block_insert, TCH_BLOCK_INSERT)
  //dwg_get_OBJECT (obj_tch_column, TCH_COLUMN)
  //dwg_get_OBJECT (obj_tch_dbconfig, TCH_DBCONFIG)
  //dwg_get_OBJECT (obj_tch_dimension2, TCH_DIMENSION2)
  //dwg_get_OBJECT (obj_tch_drawingindex, TCH_DRAWINGINDEX)
  //dwg_get_OBJECT (obj_tch_handrail, TCH_HANDRAIL)
  //dwg_get_OBJECT (obj_tch_linestair, TCH_LINESTAIR)
  //dwg_get_OBJECT (obj_tch_opening, TCH_OPENING)
  //dwg_get_OBJECT (obj_tch_rectstair, TCH_RECTSTAIR)
  //dwg_get_OBJECT (obj_tch_slab, TCH_SLAB)
  //dwg_get_OBJECT (obj_tch_space, TCH_SPACE)
  //dwg_get_OBJECT (obj_tch_text, TCH_TEXT)
  //dwg_get_OBJECT (obj_tch_wall, TCH_WALL)
  //dwg_get_OBJECT (obj_tgrupopuntos, TGrupoPuntos)
  //dwg_get_OBJECT (obj_vaacimageinventory, VAACIMAGEINVENTORY)
  //dwg_get_OBJECT (obj_vaacxrefpanelobject, VAACXREFPANELOBJECT)
  //dwg_get_OBJECT (obj_xrefpanelobject, XREFPANELOBJECT)
#  endif
// clang-format: on

/********************************************************************
 * Functions to return NULL-terminated array of all owned entities  *
 ********************************************************************/

/**
 * \fn Dwg_Entity_ENTITY* dwg_getall_ENTITY(Dwg_Object_Ref *hdr)
 * \code
 * Usage:
 * Dwg_Entity_TEXT* texts = dwg_getall_TEXT (text,
 *                                           dwg->header_vars.mspace_block);
 * \endcode
 * \param[in]    hdr Dwg_Object_Ref     to a BLOCK_CONTROL obj
 * \return       malloced NULL-terminated array
 *
 * Extracts all entities of this type from a block header (mspace or pspace),
 * and returns a malloced NULL-terminated array.
 */
// clang-format: off
//< \fn Dwg_Entity_TEXT* dwg_getall_TEXT (Dwg_Object_Ref *hdr)
DWG_GETALL_ENTITY (_3DFACE)
DWG_GETALL_ENTITY (_3DLINE)
DWG_GETALL_ENTITY (_3DSOLID)
DWG_GETALL_ENTITY (ACIDBLOCKREFERENCE)
DWG_GETALL_ENTITY (ARC)
DWG_GETALL_ENTITY (ARC_DIMENSION)
DWG_GETALL_ENTITY (ATTDEF)
DWG_GETALL_ENTITY (ATTRIB)
DWG_GETALL_ENTITY (BLOCK)
DWG_GETALL_ENTITY (BODY)
DWG_GETALL_ENTITY (CAMERA)
DWG_GETALL_ENTITY (CIRCLE)
DWG_GETALL_ENTITY (DGNUNDERLAY)
DWG_GETALL_ENTITY (DIMENSION_ALIGNED)
DWG_GETALL_ENTITY (DIMENSION_ANG2LN)
DWG_GETALL_ENTITY (DIMENSION_ANG3PT)
DWG_GETALL_ENTITY (DIMENSION_DIAMETER)
DWG_GETALL_ENTITY (DIMENSION_LINEAR)
DWG_GETALL_ENTITY (DIMENSION_ORDINATE)
DWG_GETALL_ENTITY (DIMENSION_RADIUS)
DWG_GETALL_ENTITY (DRAWINGVIEW)
DWG_GETALL_ENTITY (DWFUNDERLAY)
DWG_GETALL_ENTITY (ELLIPSE)
DWG_GETALL_ENTITY (ENDBLK)
DWG_GETALL_ENTITY (ENDREP)
DWG_GETALL_ENTITY (HATCH)
DWG_GETALL_ENTITY (IMAGE)
DWG_GETALL_ENTITY (INSERT)
DWG_GETALL_ENTITY (JUMP)
DWG_GETALL_ENTITY (LEADER)
DWG_GETALL_ENTITY (LIGHT)
DWG_GETALL_ENTITY (LINE)
DWG_GETALL_ENTITY (LOAD)
DWG_GETALL_ENTITY (LWPOLYLINE)
DWG_GETALL_ENTITY (MESH)
DWG_GETALL_ENTITY (MINSERT)
DWG_GETALL_ENTITY (MLINE)
DWG_GETALL_ENTITY (MTEXT)
DWG_GETALL_ENTITY (MULTILEADER)
DWG_GETALL_ENTITY (OLE2FRAME)
DWG_GETALL_ENTITY (OLEFRAME)
DWG_GETALL_ENTITY (PDFUNDERLAY)
DWG_GETALL_ENTITY (POINT)
DWG_GETALL_ENTITY (POLYLINE_2D)
DWG_GETALL_ENTITY (POLYLINE_3D)
DWG_GETALL_ENTITY (POLYLINE_MESH)
DWG_GETALL_ENTITY (POLYLINE_PFACE)
DWG_GETALL_ENTITY (PROXY_ENTITY)
DWG_GETALL_ENTITY (RAY)
DWG_GETALL_ENTITY (REGION)
DWG_GETALL_ENTITY (REPEAT)
DWG_GETALL_ENTITY (SECTIONOBJECT)
DWG_GETALL_ENTITY (SEQEND)
DWG_GETALL_ENTITY (SHAPE)
DWG_GETALL_ENTITY (SOLID)
DWG_GETALL_ENTITY (SPLINE)
DWG_GETALL_ENTITY (TABLE)
DWG_GETALL_ENTITY (TEXT)
DWG_GETALL_ENTITY (TOLERANCE)
DWG_GETALL_ENTITY (TRACE)
DWG_GETALL_ENTITY (UNKNOWN_ENT)
DWG_GETALL_ENTITY (VERTEX_2D)
DWG_GETALL_ENTITY (VERTEX_3D)
DWG_GETALL_ENTITY (VERTEX_MESH)
DWG_GETALL_ENTITY (VERTEX_PFACE)
DWG_GETALL_ENTITY (VERTEX_PFACE_FACE)
DWG_GETALL_ENTITY (VIEWPORT)
DWG_GETALL_ENTITY (WIPEOUT)
DWG_GETALL_ENTITY (XLINE)
/* unstable */
DWG_GETALL_ENTITY (ACAMCOMPENT)
DWG_GETALL_ENTITY (ACAMCOMPENTCLONE)
DWG_GETALL_ENTITY (ACAMGHOLECHARTCOMPLETETABLE)
DWG_GETALL_ENTITY (ACAMGHOLECHARTORIGIN)
DWG_GETALL_ENTITY (ACAMGHOLECHARTOVERVIEWTABLE)
DWG_GETALL_ENTITY (ACAMGHOLECHARTPOINT)
DWG_GETALL_ENTITY (ACIDCOMPLEXENTITY)
DWG_GETALL_ENTITY (ACIDVIEWARC)
DWG_GETALL_ENTITY (ACIDVIEWCIRCLE)
DWG_GETALL_ENTITY (ACIDVIEWELLIPSE)
DWG_GETALL_ENTITY (ACIDVIEWLINE)
DWG_GETALL_ENTITY (ACIDVIEWSPLINE)
DWG_GETALL_ENTITY (ACMBALLOON)
DWG_GETALL_ENTITY (ACMDATUMID)
DWG_GETALL_ENTITY (ACMDATUMTARGET)
DWG_GETALL_ENTITY (ACMFCFRAME)
DWG_GETALL_ENTITY (ACMFEATID)
DWG_GETALL_ENTITY (ACMJOINT)
DWG_GETALL_ENTITY (ACMPARTLIST)
DWG_GETALL_ENTITY (ACMPARTREF)
DWG_GETALL_ENTITY (ACMSURFSYM)
DWG_GETALL_ENTITY (ACMTAPERSYM)
DWG_GETALL_ENTITY (ACMWELDSYM)
DWG_GETALL_ENTITY (AECC_COGO_POINT)
DWG_GETALL_ENTITY (AECC_GRAPH_PROFILE_NETWORK_PART)
DWG_GETALL_ENTITY (AECC_INTERFERENCE)
DWG_GETALL_ENTITY (AECC_INTERFERENCE_CHECK)
DWG_GETALL_ENTITY (AECC_NETWORK)
DWG_GETALL_ENTITY (AECC_NETWORK_BASE)
DWG_GETALL_ENTITY (AECC_NETWORK_PART)
DWG_GETALL_ENTITY (AECC_NETWORK_PART_CONNECTOR)
DWG_GETALL_ENTITY (AECC_PART_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_PART_SECTION_LABEL)
DWG_GETALL_ENTITY (AECC_PIPE)
DWG_GETALL_ENTITY (AECC_PIPE_LABEL)
DWG_GETALL_ENTITY (AECC_PIPE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_PIPE_SECTION_LABEL)
DWG_GETALL_ENTITY (AECC_ROADWAYSTATE)
DWG_GETALL_ENTITY (AECC_SAMPLELINE_LABELING)
DWG_GETALL_ENTITY (AECC_SECTION_GRADEBREAK_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_SECTION_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_SECTION_MINOR_OFFSET_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_SECTION_OFFSET_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_SECTION_PIPE_NETWORK)
DWG_GETALL_ENTITY (AECC_SECTION_SEGMENT_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_SHEET)
DWG_GETALL_ENTITY (AECC_SPANNING_PIPE_LABEL)
DWG_GETALL_ENTITY (AECC_SPANNING_PIPE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_STRUCTURE)
DWG_GETALL_ENTITY (AECC_STRUCTURE_LABEL)
DWG_GETALL_ENTITY (AECC_STRUCTURE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_STRUCTURE_SECTION_LABEL)
DWG_GETALL_ENTITY (AEC_DOOR)
DWG_GETALL_ENTITY (AEC_POLYGON)
DWG_GETALL_ENTITY (AEC_WALL)
DWG_GETALL_ENTITY (AEC_WINDOW)
DWG_GETALL_ENTITY (ALIGNMENTPARAMETERENTITY)
DWG_GETALL_ENTITY (AMDTANNOTATIONLABEL)
DWG_GETALL_ENTITY (AMDTDETAILSYM)
DWG_GETALL_ENTITY (AMDTDETAILSYMLABEL)
DWG_GETALL_ENTITY (AMDTEDGESYM)
DWG_GETALL_ENTITY (AMDTNOTE)
DWG_GETALL_ENTITY (AMDTSECTIONSYM)
DWG_GETALL_ENTITY (AMDTSECTIONSYMLABEL)
DWG_GETALL_ENTITY (ARCALIGNEDTEXT)
DWG_GETALL_ENTITY (BASEPOINTPARAMETERENTITY)
DWG_GETALL_ENTITY (DETAILBOUNDARY)
DWG_GETALL_ENTITY (EXTRUDEDSURFACE)
DWG_GETALL_ENTITY (FLIPGRIPENTITY)
DWG_GETALL_ENTITY (FLIPPARAMETERENTITY)
DWG_GETALL_ENTITY (GEOPOSITIONMARKER)
DWG_GETALL_ENTITY (HELIX)
DWG_GETALL_ENTITY (LARGE_RADIAL_DIMENSION)
DWG_GETALL_ENTITY (LAYOUTPRINTCONFIG)
DWG_GETALL_ENTITY (LINEARGRIPENTITY)
DWG_GETALL_ENTITY (LINEARPARAMETERENTITY)
DWG_GETALL_ENTITY (LOFTEDSURFACE)
DWG_GETALL_ENTITY (MPOLYGON)
DWG_GETALL_ENTITY (NAVISWORKSMODEL)
DWG_GETALL_ENTITY (NURBSURFACE)
DWG_GETALL_ENTITY (PLANESURFACE)
DWG_GETALL_ENTITY (POINTCLOUD)
DWG_GETALL_ENTITY (POINTCLOUDEX)
DWG_GETALL_ENTITY (POINTPARAMETERENTITY)
DWG_GETALL_ENTITY (POLARGRIPENTITY)
DWG_GETALL_ENTITY (REVOLVEDSURFACE)
DWG_GETALL_ENTITY (ROTATIONGRIPENTITY)
DWG_GETALL_ENTITY (ROTATIONPARAMETERENTITY)
DWG_GETALL_ENTITY (RTEXT)
DWG_GETALL_ENTITY (SECTIONLINE)
DWG_GETALL_ENTITY (STDPART2D)
DWG_GETALL_ENTITY (SURFACE)
DWG_GETALL_ENTITY (SWEPTSURFACE)
DWG_GETALL_ENTITY (VIEWREPBLOCKREFERENCE)
DWG_GETALL_ENTITY (VIEWREPIMAGE)
DWG_GETALL_ENTITY (VISIBILITYGRIPENTITY)
DWG_GETALL_ENTITY (VISIBILITYPARAMETERENTITY)
DWG_GETALL_ENTITY (XYGRIPENTITY)
DWG_GETALL_ENTITY (XYPARAMETERENTITY)
/* debugging */
DWG_GETALL_ENTITY (ACDMVIEWGEOM)
DWG_GETALL_ENTITY (ACDMVWEDARC)
DWG_GETALL_ENTITY (ACDMVWEDCIRC)
DWG_GETALL_ENTITY (ACDMVWEDELLIPSE)
DWG_GETALL_ENTITY (ACDMVWEDLINE)
DWG_GETALL_ENTITY (ACDMVWEDSPLINE)
DWG_GETALL_ENTITY (AECCU_COL_BLOCK)
DWG_GETALL_ENTITY (AECCU_COL_CONNECTOR)
DWG_GETALL_ENTITY (AECCU_COL_CON_COINCIDENT)
DWG_GETALL_ENTITY (AECCU_COL_CON_CONCENTRIC)
DWG_GETALL_ENTITY (AECCU_COL_CON_EQUAL_DISTANCE)
DWG_GETALL_ENTITY (AECCU_COL_CON_EQUAL_RADIUS)
DWG_GETALL_ENTITY (AECCU_COL_CON_MIDPOINT)
DWG_GETALL_ENTITY (AECCU_COL_CON_NORMAL)
DWG_GETALL_ENTITY (AECCU_COL_CON_PARALLEL)
DWG_GETALL_ENTITY (AECCU_COL_CON_PERPENDICULAR)
DWG_GETALL_ENTITY (AECCU_COL_CON_SYMMETRIC)
DWG_GETALL_ENTITY (AECCU_COL_CON_TANGENT)
DWG_GETALL_ENTITY (AECCU_COL_DIM_ANGLE)
DWG_GETALL_ENTITY (AECCU_COL_DIM_DIAMETER)
DWG_GETALL_ENTITY (AECCU_COL_DIM_DISTANCE)
DWG_GETALL_ENTITY (AECCU_COL_DIM_LENGTH)
DWG_GETALL_ENTITY (AECCU_COL_DIM_MAJOR_RADIUS)
DWG_GETALL_ENTITY (AECCU_COL_DIM_MINOR_RADIUS)
DWG_GETALL_ENTITY (AECCU_COL_DIM_RADIUS)
DWG_GETALL_ENTITY (AECCU_COL_GEOMETRY_CIRCARC2D)
DWG_GETALL_ENTITY (AECCU_COL_GEOMETRY_ELLIPARC2D)
DWG_GETALL_ENTITY (AECCU_COL_GEOMETRY_LINE2D)
DWG_GETALL_ENTITY (AECCU_COL_GEOMETRY_POINT2D)
DWG_GETALL_ENTITY (AECCU_COL_LAYOUTDATA)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_ADD)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_CUTPLANE)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_EXTRUSION)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_GROUP)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_PATH)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_SUBTRACT)
DWG_GETALL_ENTITY (AECCU_COL_MODIFIER_TRANSITION)
DWG_GETALL_ENTITY (AECCU_COL_PROFILE)
DWG_GETALL_ENTITY (AECCU_COL_WORKPLANE)
DWG_GETALL_ENTITY (AECCU_COL_WORKPLANE_REF)
DWG_GETALL_ENTITY (AECC_ALIGNMENT)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_CANT_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_CURVE_LABEL)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_DESIGNSPEED_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_GEOMPOINT_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_INDEXED_PI_LABEL)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_MINOR_STATION_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_PI_LABEL)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_PI_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_SPIRAL_LABEL)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_STAEQU_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_STATION_LABELING)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_TABLE)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_TANGENT_LABEL)
DWG_GETALL_ENTITY (AECC_ALIGNMENT_VAGEOMPOINT_LABELING)
DWG_GETALL_ENTITY (AECC_APPURTENANCE)
DWG_GETALL_ENTITY (AECC_APPURTENANCE_LABEL)
DWG_GETALL_ENTITY (AECC_APPURTENANCE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_ASSEMBLY)
DWG_GETALL_ENTITY (AECC_AUTO_CORRIDOR_FEATURE_LINE)
DWG_GETALL_ENTITY (AECC_AUTO_FEATURE_LABELING)
DWG_GETALL_ENTITY (AECC_AUTO_FEATURE_LINE)
DWG_GETALL_ENTITY (AECC_BUILDINGSITE)
DWG_GETALL_ENTITY (AECC_CANT_BAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_CANT_DIAGRAM_VIEW)
DWG_GETALL_ENTITY (AECC_CATCHMENT)
DWG_GETALL_ENTITY (AECC_CATCHMENTAREA_LABEL)
DWG_GETALL_ENTITY (AECC_CIVILBASESTATE)
DWG_GETALL_ENTITY (AECC_COGO_BAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_CONTOUR)
DWG_GETALL_ENTITY (AECC_CORRIDOR)
DWG_GETALL_ENTITY (AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_CROSSING__PIPE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_CSVGRID)
DWG_GETALL_ENTITY (AECC_CURVE_TABLE)
DWG_GETALL_ENTITY (AECC_DISTANCE_BAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_ENTITY)
DWG_GETALL_ENTITY (AECC_FEATURE)
DWG_GETALL_ENTITY (AECC_FEATURE_LABEL)
DWG_GETALL_ENTITY (AECC_FEATURE_LINE)
DWG_GETALL_ENTITY (AECC_FITTING)
DWG_GETALL_ENTITY (AECC_FITTING_LABEL)
DWG_GETALL_ENTITY (AECC_FITTING_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_FLOWPATH_LABEL)
DWG_GETALL_ENTITY (AECC_GENERAL_NOTE_LABEL)
DWG_GETALL_ENTITY (AECC_GENERAL_SEGMENT_LABEL)
DWG_GETALL_ENTITY (AECC_GEO)
DWG_GETALL_ENTITY (AECC_GEO_AEC)
DWG_GETALL_ENTITY (AECC_GRADING)
DWG_GETALL_ENTITY (AECC_GRAPH)
DWG_GETALL_ENTITY (AECC_GRAPH_PROFILE_PRESSURE_PART)
DWG_GETALL_ENTITY (AECC_GRAPH_SECTION_VIEW)
DWG_GETALL_ENTITY (AECC_GRID_SURFACE)
DWG_GETALL_ENTITY (AECC_HORIZONTALGEOMETRYBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_INTERSECTION)
DWG_GETALL_ENTITY (AECC_INTERSECTION_BASE)
DWG_GETALL_ENTITY (AECC_INTERSECTION_LOCATION_LABEL)
DWG_GETALL_ENTITY (AECC_LABEL)
DWG_GETALL_ENTITY (AECC_LABELING)
DWG_GETALL_ENTITY (AECC_LEGEND_TABLE)
DWG_GETALL_ENTITY (AECC_LINE_TABLE)
DWG_GETALL_ENTITY (AECC_MASSHAULLINE)
DWG_GETALL_ENTITY (AECC_MASS_HAUL_VIEW)
DWG_GETALL_ENTITY (AECC_MATCHLINE)
DWG_GETALL_ENTITY (AECC_MATCHLINE_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_OFFSET_ELEVATION_LABEL)
DWG_GETALL_ENTITY (AECC_PARCEL)
DWG_GETALL_ENTITY (AECC_PARCEL_FACE_LABEL)
DWG_GETALL_ENTITY (AECC_PARCEL_SEGMENT)
DWG_GETALL_ENTITY (AECC_PARCEL_SEGMENT_LABEL)
DWG_GETALL_ENTITY (AECC_PARCEL_SEGMENT_TABLE)
DWG_GETALL_ENTITY (AECC_PARCEL_TABLE)
DWG_GETALL_ENTITY (AECC_PIPENETWORKBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_PIPE_STRUCTURE_TABLE)
DWG_GETALL_ENTITY (AECC_PLANPROD)
DWG_GETALL_ENTITY (AECC_POINT)
DWG_GETALL_ENTITY (AECC_POINT_GROUP)
DWG_GETALL_ENTITY (AECC_POINT_TABLE)
DWG_GETALL_ENTITY (AECC_PPRESSURENETWORKBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_PRESSUREPART_LABEL)
DWG_GETALL_ENTITY (AECC_PRESSUREPIPE)
DWG_GETALL_ENTITY (AECC_PRESSUREPIPES_NETWORK)
DWG_GETALL_ENTITY (AECC_PRESSUREPIPE_LABEL)
DWG_GETALL_ENTITY (AECC_PRESSURE_PART)
DWG_GETALL_ENTITY (AECC_PRESSURE_PART_SECTION_LABEL)
DWG_GETALL_ENTITY (AECC_PRESSURE_PART_TABLE)
DWG_GETALL_ENTITY (AECC_PRESSURE_PIPE_PROFILE_LABEL)
DWG_GETALL_ENTITY (AECC_PRESSURE_PIPE_SECTION_LABEL)
DWG_GETALL_ENTITY (AECC_PROFILE)
DWG_GETALL_ENTITY (AECC_PROFILEBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_PROFILEDATABAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_PROFILEPROJECTION_LABEL)
DWG_GETALL_ENTITY (AECC_PROFILE_CROSSING)
DWG_GETALL_ENTITY (AECC_PROFILE_CROSSING_LABEL)
DWG_GETALL_ENTITY (AECC_PROFILE_PROJECTION)
DWG_GETALL_ENTITY (AECC_PROFILE_VIEW)
DWG_GETALL_ENTITY (AECC_PROFILE_VIEW_DEPTH_LABEL)
DWG_GETALL_ENTITY (AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE)
DWG_GETALL_ENTITY (AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION)
DWG_GETALL_ENTITY (AECC_RUNTIMESTATE)
DWG_GETALL_ENTITY (AECC_SAMPLE_LINE)
DWG_GETALL_ENTITY (AECC_SAMPLE_LINE_GROUP)
DWG_GETALL_ENTITY (AECC_SECTION)
DWG_GETALL_ENTITY (AECC_SECTIONALDTABAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_SECTIONBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_SECTIONDATABAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_SECTIONSEGMENTBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_SECTION_CORRIDOR)
DWG_GETALL_ENTITY (AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_SECTION_CROSSING_LABEL)
DWG_GETALL_ENTITY (AECC_SECTION_PRESSUREPIPE_NETWORK)
DWG_GETALL_ENTITY (AECC_SECTION_PROJECTION)
DWG_GETALL_ENTITY (AECC_SECTION_PROJECTION_LABEL)
DWG_GETALL_ENTITY (AECC_SECTION_VIEW_DEPTH_LABEL)
DWG_GETALL_ENTITY (AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
DWG_GETALL_ENTITY (AECC_SPEED_BAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_STATION_ELEVATION_LABEL)
DWG_GETALL_ENTITY (AECC_STATION_OFFSET_LABEL)
DWG_GETALL_ENTITY (AECC_SUBASSEMBLY)
DWG_GETALL_ENTITY (AECC_SUPERELEVATIONBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_SUPERELEVATION_DIAGRAM_VIEW)
DWG_GETALL_ENTITY (AECC_SURFACE)
DWG_GETALL_ENTITY (AECC_SURFACE_CONTOUR_LABELING)
DWG_GETALL_ENTITY (AECC_SURFACE_ELEVATION_LABEL)
DWG_GETALL_ENTITY (AECC_SURFACE_SLOPE_LABEL)
DWG_GETALL_ENTITY (AECC_SURVERY_FIGURE_LABEL)
DWG_GETALL_ENTITY (AECC_SVFIGURE)
DWG_GETALL_ENTITY (AECC_SVFIGURE_SEGMENT_LABEL)
DWG_GETALL_ENTITY (AECC_SVNETWORK)
DWG_GETALL_ENTITY (AECC_TABLE)
DWG_GETALL_ENTITY (AECC_TIN_SURFACE)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_LABELGROUP)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_LABELING)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_LINE_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_MINOR_STATION_LABELGROUP)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_PVI_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_VALIGNMENT_STATION_LABEL_GROUP)
DWG_GETALL_ENTITY (AECC_VERTICALGEOMETRYBAND_LABELGROUP)
DWG_GETALL_ENTITY (AECC_VIEWFRAME)
DWG_GETALL_ENTITY (AECC_VIEWFRAME_LABEL_GROUP)
DWG_GETALL_ENTITY (AECS_MEMBER)
DWG_GETALL_ENTITY (AEC_2D_SECTION)
DWG_GETALL_ENTITY (AEC_AREA)
DWG_GETALL_ENTITY (AEC_AREAGROUP)
DWG_GETALL_ENTITY (AEC_BDG_ELEVLINE)
DWG_GETALL_ENTITY (AEC_BDG_SECTION)
DWG_GETALL_ENTITY (AEC_BDG_SECTIONLINE)
DWG_GETALL_ENTITY (AEC_BLOCK_REF)
DWG_GETALL_ENTITY (AEC_CAMERA)
DWG_GETALL_ENTITY (AEC_CEILING_GRID)
DWG_GETALL_ENTITY (AEC_CELL_LAYOUT_TOOL)
DWG_GETALL_ENTITY (AEC_CLIP_VOLUME)
DWG_GETALL_ENTITY (AEC_CLIP_VOLUME_RESULT)
DWG_GETALL_ENTITY (AEC_COLUMN_GRID)
DWG_GETALL_ENTITY (AEC_CURTAIN_WALL_LAYOUT)
DWG_GETALL_ENTITY (AEC_CURTAIN_WALL_UNIT)
DWG_GETALL_ENTITY (AEC_DIMENSION_GROUP)
DWG_GETALL_ENTITY (AEC_DISPLAYTHEME)
DWG_GETALL_ENTITY (AEC_ENTITY)
DWG_GETALL_ENTITY (AEC_ENT_REF)
DWG_GETALL_ENTITY (AEC_GEO)
DWG_GETALL_ENTITY (AEC_GRID_ASSEMBLY)
DWG_GETALL_ENTITY (AEC_LAYOUT_CURVE)
DWG_GETALL_ENTITY (AEC_LAYOUT_GRID2D)
DWG_GETALL_ENTITY (AEC_LAYOUT_GRID3D)
DWG_GETALL_ENTITY (AEC_LAYOUT_TOOL)
DWG_GETALL_ENTITY (AEC_MASKBLOCK_REF)
DWG_GETALL_ENTITY (AEC_MASS_ELEM)
DWG_GETALL_ENTITY (AEC_MASS_GROUP)
DWG_GETALL_ENTITY (AEC_MVBLOCK_REF)
DWG_GETALL_ENTITY (AEC_OPENFILLER)
DWG_GETALL_ENTITY (AEC_OPENING)
DWG_GETALL_ENTITY (AEC_OPENINGBASE)
DWG_GETALL_ENTITY (AEC_POINT)
DWG_GETALL_ENTITY (AEC_RAILING)
DWG_GETALL_ENTITY (AEC_ROOF)
DWG_GETALL_ENTITY (AEC_ROOFSLAB)
DWG_GETALL_ENTITY (AEC_SCHEDULE_TABLE)
DWG_GETALL_ENTITY (AEC_SLAB)
DWG_GETALL_ENTITY (AEC_SLABBASE)
DWG_GETALL_ENTITY (AEC_SLICE)
DWG_GETALL_ENTITY (AEC_SPACE)
DWG_GETALL_ENTITY (AEC_SPACE_BOUNDARY)
DWG_GETALL_ENTITY (AEC_STAIR)
DWG_GETALL_ENTITY (AEC_VOLUME_LAYOUT_TOOL)
DWG_GETALL_ENTITY (AEC_WINDOW_ASSEMBLY)
DWG_GETALL_ENTITY (AEC_ZONE)
DWG_GETALL_ENTITY (AMDTACMWBLOCKBOMENTITY)
DWG_GETALL_ENTITY (AMGCAMSYMDIAGRAM)
DWG_GETALL_ENTITY (AMGCAMSYMFLATCAM)
DWG_GETALL_ENTITY (AMGCAMSYMFOLLOWER)
DWG_GETALL_ENTITY (AMGCAMSYMTABLE)
DWG_GETALL_ENTITY (ASSOCEXTERNALPERSSUBENTIDHOLDER)
DWG_GETALL_ENTITY (ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER)
DWG_GETALL_ENTITY (ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER)
DWG_GETALL_ENTITY (GEOMAPIMAGE)

// clang-format: on
/********************************************************************
 *     Functions to return NULL-terminated array of all objects     *
 ********************************************************************/

/**
 * \fn Dwg_Object_OBJECT dwg_getall_OBJECT(Dwg_Data *dwg)
 * Extracts all objects of this type from a dwg, and returns a malloced
 * NULL-terminated array.
 */

// clang-format: off
DWG_GETALL_OBJECT (ACSH_BOOLEAN_CLASS)
DWG_GETALL_OBJECT (ACSH_BOX_CLASS)
DWG_GETALL_OBJECT (ACSH_CONE_CLASS)
DWG_GETALL_OBJECT (ACSH_CYLINDER_CLASS)
DWG_GETALL_OBJECT (ACSH_EXTRUSION_CLASS)
DWG_GETALL_OBJECT (ACSH_FILLET_CLASS)
DWG_GETALL_OBJECT (ACSH_HISTORY_CLASS)
DWG_GETALL_OBJECT (ACSH_SPHERE_CLASS)
DWG_GETALL_OBJECT (ACSH_TORUS_CLASS)
DWG_GETALL_OBJECT (ACSH_WEDGE_CLASS)
DWG_GETALL_OBJECT (ALDIMOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (APPID)
DWG_GETALL_OBJECT (APPID_CONTROL)
DWG_GETALL_OBJECT (ASSOC2DCONSTRAINTGROUP)
DWG_GETALL_OBJECT (ASSOCACTION)
DWG_GETALL_OBJECT (ASSOCDEPENDENCY)
DWG_GETALL_OBJECT (ASSOCDIMDEPENDENCYBODY)
DWG_GETALL_OBJECT (ASSOCGEOMDEPENDENCY)
DWG_GETALL_OBJECT (ASSOCNETWORK)
DWG_GETALL_OBJECT (ASSOCVALUEDEPENDENCY)
DWG_GETALL_OBJECT (ASSOCVARIABLE)
DWG_GETALL_OBJECT (BLKREFOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (BLOCKALIGNMENTGRIP)
DWG_GETALL_OBJECT (BLOCKALIGNMENTPARAMETER)
DWG_GETALL_OBJECT (BLOCKBASEPOINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKFLIPACTION)
DWG_GETALL_OBJECT (BLOCKFLIPGRIP)
DWG_GETALL_OBJECT (BLOCKFLIPPARAMETER)
DWG_GETALL_OBJECT (BLOCKGRIPLOCATIONCOMPONENT)
DWG_GETALL_OBJECT (BLOCKHORIZONTALCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKLINEARGRIP)
DWG_GETALL_OBJECT (BLOCKLOOKUPGRIP)
DWG_GETALL_OBJECT (BLOCKMOVEACTION)
DWG_GETALL_OBJECT (BLOCKPARAMDEPENDENCYBODY)
DWG_GETALL_OBJECT (BLOCKREPRESENTATION)
DWG_GETALL_OBJECT (BLOCKROTATEACTION)
DWG_GETALL_OBJECT (BLOCKROTATIONGRIP)
DWG_GETALL_OBJECT (BLOCKSCALEACTION)
DWG_GETALL_OBJECT (BLOCKVERTICALCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKVISIBILITYGRIP)
DWG_GETALL_OBJECT (BLOCK_CONTROL)
DWG_GETALL_OBJECT (BLOCK_HEADER)
DWG_GETALL_OBJECT (CELLSTYLEMAP)
DWG_GETALL_OBJECT (DATATABLE)
DWG_GETALL_OBJECT (DETAILVIEWSTYLE)
DWG_GETALL_OBJECT (DICTIONARY)
DWG_GETALL_OBJECT (DICTIONARYVAR)
DWG_GETALL_OBJECT (DICTIONARYWDFLT)
DWG_GETALL_OBJECT (DIMASSOC)
DWG_GETALL_OBJECT (DIMSTYLE)
DWG_GETALL_OBJECT (DIMSTYLE_CONTROL)
DWG_GETALL_OBJECT (DUMMY)
DWG_GETALL_OBJECT (DYNAMICBLOCKPURGEPREVENTER)
DWG_GETALL_OBJECT (EVALUATION_GRAPH)
DWG_GETALL_OBJECT (FIELD)
DWG_GETALL_OBJECT (FIELDLIST)
DWG_GETALL_OBJECT (GEODATA)
DWG_GETALL_OBJECT (GROUP)
DWG_GETALL_OBJECT (IDBUFFER)
DWG_GETALL_OBJECT (IMAGEDEF)
DWG_GETALL_OBJECT (IMAGEDEF_REACTOR)
DWG_GETALL_OBJECT (INDEX)
DWG_GETALL_OBJECT (LAYER)
DWG_GETALL_OBJECT (LAYER_CONTROL)
DWG_GETALL_OBJECT (LAYER_FILTER)
DWG_GETALL_OBJECT (LAYER_INDEX)
DWG_GETALL_OBJECT (LAYOUT)
DWG_GETALL_OBJECT (LEADEROBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (LONG_TRANSACTION)
DWG_GETALL_OBJECT (LTYPE)
DWG_GETALL_OBJECT (LTYPE_CONTROL)
DWG_GETALL_OBJECT (MATERIAL)
DWG_GETALL_OBJECT (MENTALRAYRENDERSETTINGS)
DWG_GETALL_OBJECT (MLEADERSTYLE)
DWG_GETALL_OBJECT (MLINESTYLE)
DWG_GETALL_OBJECT (MTEXTOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (PERSUBENTMGR)
DWG_GETALL_OBJECT (PLACEHOLDER)
DWG_GETALL_OBJECT (PLOTSETTINGS)
DWG_GETALL_OBJECT (RAPIDRTRENDERSETTINGS)
DWG_GETALL_OBJECT (RASTERVARIABLES)
DWG_GETALL_OBJECT (RENDERENVIRONMENT)
DWG_GETALL_OBJECT (RENDERGLOBAL)
DWG_GETALL_OBJECT (SCALE)
DWG_GETALL_OBJECT (SECTIONVIEWSTYLE)
DWG_GETALL_OBJECT (SECTION_MANAGER)
DWG_GETALL_OBJECT (SKYLIGHT_BACKGROUND)
DWG_GETALL_OBJECT (SORTENTSTABLE)
DWG_GETALL_OBJECT (SPATIAL_FILTER)
DWG_GETALL_OBJECT (STYLE)
DWG_GETALL_OBJECT (STYLE_CONTROL)
DWG_GETALL_OBJECT (SUN)
DWG_GETALL_OBJECT (SYMODELSPACEVIEWSELSET)
DWG_GETALL_OBJECT (TABLEGEOMETRY)
DWG_GETALL_OBJECT (TABLESTYLE)
DWG_GETALL_OBJECT (TEXTOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (UCS)
DWG_GETALL_OBJECT (UCS_CONTROL)
DWG_GETALL_OBJECT (UNKNOWN_OBJ)
DWG_GETALL_OBJECT (VBA_PROJECT)
DWG_GETALL_OBJECT (VIEW)
DWG_GETALL_OBJECT (VIEW_CONTROL)
DWG_GETALL_OBJECT (VISUALSTYLE)
DWG_GETALL_OBJECT (VPORT)
DWG_GETALL_OBJECT (VPORT_CONTROL)
DWG_GETALL_OBJECT (VX_CONTROL)
DWG_GETALL_OBJECT (VX_TABLE_RECORD)
DWG_GETALL_OBJECT (WIPEOUTVARIABLES)
DWG_GETALL_OBJECT (XRECORD)
DWG_GETALL_OBJECT (PDFDEFINITION)
DWG_GETALL_OBJECT (DGNDEFINITION)
DWG_GETALL_OBJECT (DWFDEFINITION)
/* unstable */
DWG_GETALL_OBJECT (ACAMCOMP)
DWG_GETALL_OBJECT (ACAMCOMPDEF)
DWG_GETALL_OBJECT (ACAMCOMPDEFMGR)
DWG_GETALL_OBJECT (ACAMCONTEXT)
DWG_GETALL_OBJECT (ACAMCONTEXTMODELER)
DWG_GETALL_OBJECT (ACAMGBOMSTANDARDANSI)
DWG_GETALL_OBJECT (ACAMGBOMSTANDARDCSN)
DWG_GETALL_OBJECT (ACAMGBOMSTANDARDDIN)
DWG_GETALL_OBJECT (ACAMGBOMSTANDARDISO)
DWG_GETALL_OBJECT (ACAMGDIMSTD)
DWG_GETALL_OBJECT (ACAMGFILTERDAT)
DWG_GETALL_OBJECT (ACAMGFILTEREDHOLECHART)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDANSI)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDBSI)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDCSN)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDDIN)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDGB)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDGOST)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDISO)
DWG_GETALL_OBJECT (ACAMGHOLECHARTSTANDARDJIS)
DWG_GETALL_OBJECT (ACAMGLAYSTD)
DWG_GETALL_OBJECT (ACAMGRCOMPDEF)
DWG_GETALL_OBJECT (ACAMGTITLESTD)
DWG_GETALL_OBJECT (ACAMPROJECT)
DWG_GETALL_OBJECT (ACAMSHAFTCOMPDEF)
DWG_GETALL_OBJECT (ACAMSTDPCOMPDEF)
DWG_GETALL_OBJECT (ACCMCONTEXT)
DWG_GETALL_OBJECT (ACDBCIRCARCRES)
DWG_GETALL_OBJECT (ACDBCYLINDERRES)
DWG_GETALL_OBJECT (ACDBDATTGTRES)
DWG_GETALL_OBJECT (ACDBDIMENSIONRES)
DWG_GETALL_OBJECT (ACDBELLIPSERES)
DWG_GETALL_OBJECT (ACDBFCFRES)
DWG_GETALL_OBJECT (ACDBLINERES)
DWG_GETALL_OBJECT (ACDBNURBCURVERES)
DWG_GETALL_OBJECT (ACDBOPPOLYLINERES)
DWG_GETALL_OBJECT (ACDBPOINTRES)
DWG_GETALL_OBJECT (ACDBPOLYLINERES)
DWG_GETALL_OBJECT (ACDBSOLCIRCARCRES)
DWG_GETALL_OBJECT (ACDBSOLELLIPEDGERES)
DWG_GETALL_OBJECT (ACDBSOLLINEDGRES)
DWG_GETALL_OBJECT (ACDBSOLPLANERES)
DWG_GETALL_OBJECT (ACDBSOLSPLINEEDGERES)
DWG_GETALL_OBJECT (ACDBSTDPARTRES_ARC)
DWG_GETALL_OBJECT (ACDBSTDPARTRES_LINE)
DWG_GETALL_OBJECT (ACDMBODYINSTANCEDATA)
DWG_GETALL_OBJECT (ACDMDISPLAYATTRIBS)
DWG_GETALL_OBJECT (ACDMPARTVIEWDATA)
DWG_GETALL_OBJECT (ACGREFACADMASTER)
DWG_GETALL_OBJECT (ACGREFMASTER)
DWG_GETALL_OBJECT (ACIDINTERNALVERSION)
DWG_GETALL_OBJECT (ACIDMAPPINGS)
DWG_GETALL_OBJECT (ACIDOBJECTTONOTIFY)
DWG_GETALL_OBJECT (ACIDSTREAM)
DWG_GETALL_OBJECT (ACIDVERSION)
DWG_GETALL_OBJECT (ACIMDBLSTATICVAR)
DWG_GETALL_OBJECT (ACIMINTSTATICVAR)
DWG_GETALL_OBJECT (ACIMINTSYSVAR)
DWG_GETALL_OBJECT (ACIMREALSYSVAR)
DWG_GETALL_OBJECT (ACIMSTATICVAR)
DWG_GETALL_OBJECT (ACIMSTRSTATICVAR)
DWG_GETALL_OBJECT (ACIMSTRSYSVAR)
DWG_GETALL_OBJECT (ACIMSYSVARMAN)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDANSI)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDBSI)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDCSN)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDDIN)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDGB)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDISO)
DWG_GETALL_OBJECT (ACMANOOTATIONVIEWSTANDARDJIS)
DWG_GETALL_OBJECT (ACMBOM)
DWG_GETALL_OBJECT (ACMBOMROW)
DWG_GETALL_OBJECT (ACMBOMROWSTRUCT)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDANSI)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDBSI)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDCSN)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDDIN)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDGB)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDISO)
DWG_GETALL_OBJECT (ACMCENTERLINESTANDARDJIS)
DWG_GETALL_OBJECT (ACMDATADICTIONARY)
DWG_GETALL_OBJECT (ACMDATAENTRY)
DWG_GETALL_OBJECT (ACMDATAENTRYBLOCK)
DWG_GETALL_OBJECT (ACMDATAENTRYPART)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDANSI)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDBSI)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDBSI2013)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDCSN)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDCSN2013)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDDIN)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDDIN2008)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDGB)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDGOST)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDISO)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDISO2012)
DWG_GETALL_OBJECT (ACMDATUMSTANDARDJIS)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDANSI)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDBSI)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDCSN)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDCUSTOM)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDDIN)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDGB)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDGOST)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDISO)
DWG_GETALL_OBJECT (ACMDETAILSTANDARDJIS)
DWG_GETALL_OBJECT (ACMDIMBREAKPERSREACTOR)
DWG_GETALL_OBJECT (ACMECOMMANDHISTORY)
DWG_GETALL_OBJECT (ACMEDGRAPH)
DWG_GETALL_OBJECT (ACMEDGRNODE)
DWG_GETALL_OBJECT (ACMESCOPE)
DWG_GETALL_OBJECT (ACMESTATEMGR)
DWG_GETALL_OBJECT (ACMFCFSTANDARDANSI)
DWG_GETALL_OBJECT (ACMFCFSTANDARDANSI82)
DWG_GETALL_OBJECT (ACMFCFSTANDARDBSI)
DWG_GETALL_OBJECT (ACMFCFSTANDARDBSI2013)
DWG_GETALL_OBJECT (ACMFCFSTANDARDCSN)
DWG_GETALL_OBJECT (ACMFCFSTANDARDCSN2013)
DWG_GETALL_OBJECT (ACMFCFSTANDARDDIN)
DWG_GETALL_OBJECT (ACMFCFSTANDARDDIN2008)
DWG_GETALL_OBJECT (ACMFCFSTANDARDGB)
DWG_GETALL_OBJECT (ACMFCFSTANDARDGB2008)
DWG_GETALL_OBJECT (ACMFCFSTANDARDGOST)
DWG_GETALL_OBJECT (ACMFCFSTANDARDISO)
DWG_GETALL_OBJECT (ACMFCFSTANDARDISO2004)
DWG_GETALL_OBJECT (ACMFCFSTANDARDISO2012)
DWG_GETALL_OBJECT (ACMFCFSTANDARDJIS)
DWG_GETALL_OBJECT (ACMFCFSTANDARDJIS98)
DWG_GETALL_OBJECT (ACMIDSTANDARDANSI)
DWG_GETALL_OBJECT (ACMIDSTANDARDANSI82)
DWG_GETALL_OBJECT (ACMIDSTANDARDBSI)
DWG_GETALL_OBJECT (ACMIDSTANDARDBSI2013)
DWG_GETALL_OBJECT (ACMIDSTANDARDCSN)
DWG_GETALL_OBJECT (ACMIDSTANDARDCSN2013)
DWG_GETALL_OBJECT (ACMIDSTANDARDDIN)
DWG_GETALL_OBJECT (ACMIDSTANDARDDIN2008)
DWG_GETALL_OBJECT (ACMIDSTANDARDDIN2012)
DWG_GETALL_OBJECT (ACMIDSTANDARDGB)
DWG_GETALL_OBJECT (ACMIDSTANDARDGB2008)
DWG_GETALL_OBJECT (ACMIDSTANDARDGOST)
DWG_GETALL_OBJECT (ACMIDSTANDARDISO)
DWG_GETALL_OBJECT (ACMIDSTANDARDISO2004)
DWG_GETALL_OBJECT (ACMIDSTANDARDISO2012)
DWG_GETALL_OBJECT (ACMJOINTSTANDARDGOST)
DWG_GETALL_OBJECT (ACMMARKSTAMPSTANDARDGOST)
DWG_GETALL_OBJECT (ACMNOTESTANDARDANSI)
DWG_GETALL_OBJECT (ACMNOTESTANDARDBSI)
DWG_GETALL_OBJECT (ACMNOTESTANDARDCSN)
DWG_GETALL_OBJECT (ACMNOTESTANDARDDIN)
DWG_GETALL_OBJECT (ACMNOTESTANDARDGB)
DWG_GETALL_OBJECT (ACMNOTESTANDARDGOST)
DWG_GETALL_OBJECT (ACMNOTESTANDARDISO)
DWG_GETALL_OBJECT (ACMNOTESTANDARDJIS)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDANSI)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDBSI)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDBSI2001)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDCSN)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDCSN2002)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDCUSTOM)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDDIN)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDGB)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDGB1998)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDGOST)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDISO)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDISO2001)
DWG_GETALL_OBJECT (ACMSECTIONSYMSTANDARDJIS)
DWG_GETALL_OBJECT (ACMSTANDARDANSI)
DWG_GETALL_OBJECT (ACMSTANDARDBSI)
DWG_GETALL_OBJECT (ACMSTANDARDCSN)
DWG_GETALL_OBJECT (ACMSTANDARDDIN)
DWG_GETALL_OBJECT (ACMSTANDARDGB)
DWG_GETALL_OBJECT (ACMSTANDARDGOST)
DWG_GETALL_OBJECT (ACMSTANDARDISO)
DWG_GETALL_OBJECT (ACMSTANDARDJIS)
DWG_GETALL_OBJECT (ACMSURFSTANDARDGB2006)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDANSI)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDBSI)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDBSI2002)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDCSN)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDDIN)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDDIN2002)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDGB)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDGOST)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDGOST2002)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDISO)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDISO2002)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDJIS)
DWG_GETALL_OBJECT (ACMSURFTEXTSTANDARDJIS2003)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDANSI)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDBSI)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDCSN)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDDIN)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDGB)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDISO)
DWG_GETALL_OBJECT (ACMTAPERSTANDARDJIS)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDANSI)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDBSI)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDCSN)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDDIN)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDGB)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDISO)
DWG_GETALL_OBJECT (ACMTHREADLINESTANDARDJIS)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDANSI)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDBSI)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDCSN)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDDIN)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDGB)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDGOST)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDISO)
DWG_GETALL_OBJECT (ACMWELDINGSTANDARDJIS)
DWG_GETALL_OBJECT (ACMWELDSTANDARDDIN2014)
DWG_GETALL_OBJECT (ACMWELDSTANDARDISO2013)
DWG_GETALL_OBJECT (ACMWELDSTANDARDISO2019)
DWG_GETALL_OBJECT (ACMWELDSTANDARDJIS2016)
DWG_GETALL_OBJECT (ACRFATTGENMGR)
DWG_GETALL_OBJECT (ACRFINSADJ)
DWG_GETALL_OBJECT (ACRFINSADJUSTERMGR)
DWG_GETALL_OBJECT (ACRFMCADAPIATTHOLDER)
DWG_GETALL_OBJECT (ACRFOBJATTMGR)
DWG_GETALL_OBJECT (ACRFVPORTINSADJ)
DWG_GETALL_OBJECT (ACSH_BREP_CLASS)
DWG_GETALL_OBJECT (ACSH_CHAMFER_CLASS)
DWG_GETALL_OBJECT (ACSH_LOFT_CLASS)
DWG_GETALL_OBJECT (ACSH_PYRAMID_CLASS)
DWG_GETALL_OBJECT (ACSH_REVOLVE_CLASS)
DWG_GETALL_OBJECT (ACSH_SUBENT_COLOR_CLASS)
DWG_GETALL_OBJECT (ACSH_SUBENT_MATERIAL_CLASS)
DWG_GETALL_OBJECT (ACSH_SWEEP_CLASS)
DWG_GETALL_OBJECT (AC_AM_2D_XREF_MGR)
DWG_GETALL_OBJECT (AC_AM_BASIC_VIEW)
DWG_GETALL_OBJECT (AC_AM_BASIC_VIEW_DEF)
DWG_GETALL_OBJECT (AC_AM_COMPLEX_HIDE_SITUATION)
DWG_GETALL_OBJECT (AC_AM_COMP_VIEW_DEF)
DWG_GETALL_OBJECT (AC_AM_COMP_VIEW_INST)
DWG_GETALL_OBJECT (AC_AM_DETAIL_VIEW)
DWG_GETALL_OBJECT (AC_AM_DETAIL_VIEW_DEF)
DWG_GETALL_OBJECT (AC_AM_HIDE_SITUATION)
DWG_GETALL_OBJECT (AC_AM_MAPPER_CACHE)
DWG_GETALL_OBJECT (AC_AM_MASTER_VIEW_DEF)
DWG_GETALL_OBJECT (AC_AM_MVD_DEP_MGR)
DWG_GETALL_OBJECT (AC_AM_OVERRIDE_FILTER)
DWG_GETALL_OBJECT (AC_AM_PROPS_OVERRIDE)
DWG_GETALL_OBJECT (AC_AM_SHAFT_HIDE_SITUATION)
DWG_GETALL_OBJECT (AC_AM_STDP_VIEW_DEF)
DWG_GETALL_OBJECT (AECC_ALIGNMENT_DESIGN_CHECK_SET)
DWG_GETALL_OBJECT (AECC_ALIGNMENT_LABEL_SET)
DWG_GETALL_OBJECT (AECC_ALIGNMENT_LABEL_SET_EXT)
DWG_GETALL_OBJECT (AECC_ALIGNMENT_PARCEL_NODE)
DWG_GETALL_OBJECT (AECC_ALIGNMENT_STYLE)
DWG_GETALL_OBJECT (AECC_APPURTENANCE_STYLE)
DWG_GETALL_OBJECT (AECC_ASSEMBLY_STYLE)
DWG_GETALL_OBJECT (AECC_ASSOC_ACTION)
DWG_GETALL_OBJECT (AECC_ASSOC_DEPENDENCY)
DWG_GETALL_OBJECT (AECC_ASSOC_DEPENDENCY_BODY)
DWG_GETALL_OBJECT (AECC_ASSOC_INTERSECTION_ACTION_BODY)
DWG_GETALL_OBJECT (AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY)
DWG_GETALL_OBJECT (AECC_BUILDING_SITE_STYLE)
DWG_GETALL_OBJECT (AECC_CANT_DIAGRAM_VIEW_STYLE)
DWG_GETALL_OBJECT (AECC_CATCHMENT_STYLE)
DWG_GETALL_OBJECT (AECC_CLASS_FOLDER_NODE)
DWG_GETALL_OBJECT (AECC_CLASS_NODE)
DWG_GETALL_OBJECT (AECC_CONTOURVIEW)
DWG_GETALL_OBJECT (AECC_CORRIDOR_STYLE)
DWG_GETALL_OBJECT (AECC_DBMARKER_STYLE_BLOCK_MAP)
DWG_GETALL_OBJECT (AECC_DB_FIXED_ARC_HLPT)
DWG_GETALL_OBJECT (AECC_DB_FIXED_PARABOLA_HLPT)
DWG_GETALL_OBJECT (AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK)
DWG_GETALL_OBJECT (AECC_DB_FLOAT_TANGENT_GRADELEN)
DWG_GETALL_OBJECT (AECC_DICT_RECORD)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_CURVE_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_PI_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_APPURTENANCE)
DWG_GETALL_OBJECT (AECC_DISP_REP_APPURTENANCE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_APPURTENANCE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_ASSEMBLY)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE)
DWG_GETALL_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_BUILDINGSITE)
DWG_GETALL_OBJECT (AECC_DISP_REP_BUILDINGUTIL_CONNECTOR)
DWG_GETALL_OBJECT (AECC_DISP_REP_CANT_DIAGRAM_VIEW)
DWG_GETALL_OBJECT (AECC_DISP_REP_CATCHMENT_AREA)
DWG_GETALL_OBJECT (AECC_DISP_REP_CATCHMENT_AREA_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_CORRIDOR)
DWG_GETALL_OBJECT (AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_CSVSTATIONSLIDER)
DWG_GETALL_OBJECT (AECC_DISP_REP_FACE)
DWG_GETALL_OBJECT (AECC_DISP_REP_FEATURE)
DWG_GETALL_OBJECT (AECC_DISP_REP_FEATURE_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_FEATURE_LINE)
DWG_GETALL_OBJECT (AECC_DISP_REP_FEATURE_LINE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_FEATURE_LINE_PROFILE)
DWG_GETALL_OBJECT (AECC_DISP_REP_FEATURE_LINE_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_FITTING)
DWG_GETALL_OBJECT (AECC_DISP_REP_FITTING_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_FITTING_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_FITTING_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_FLOW_SEGMENT_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_GENERAL_SEGMENT_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_GRADING)
DWG_GETALL_OBJECT (AECC_DISP_REP_GRAPH)
DWG_GETALL_OBJECT (AECC_DISP_REP_GRAPHPROFILE_NETWORKPART)
DWG_GETALL_OBJECT (AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART)
DWG_GETALL_OBJECT (AECC_DISP_REP_GRID_SURFACE)
DWG_GETALL_OBJECT (AECC_DISP_REP_GRID_SURFACE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_HYDRO_REGION)
DWG_GETALL_OBJECT (AECC_DISP_REP_INTERFERENCE_CHECK)
DWG_GETALL_OBJECT (AECC_DISP_REP_INTERFERENCE_PART)
DWG_GETALL_OBJECT (AECC_DISP_REP_INTERFERENCE_PART_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_INTERSECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_INTERSECTION_LOCATION_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_LEGEND_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_LOTLINE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_MASSHAULLINE)
DWG_GETALL_OBJECT (AECC_DISP_REP_MASS_HAUL_VIEW)
DWG_GETALL_OBJECT (AECC_DISP_REP_MATCHLINE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_MATCH_LINE)
DWG_GETALL_OBJECT (AECC_DISP_REP_MATERIAL_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_NETWORK)
DWG_GETALL_OBJECT (AECC_DISP_REP_NOTE_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_OFFSET_ELEV_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_PARCEL_BOUNDARY)
DWG_GETALL_OBJECT (AECC_DISP_REP_PARCEL_FACE_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT)
DWG_GETALL_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PARCEL_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPE_SECTION_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PIPE_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_POINT_ENT)
DWG_GETALL_OBJECT (AECC_DISP_REP_POINT_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_POINT_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSUREPIPENETWORK)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PART_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PIPE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE_CROSSING)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE_CROSSING_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE_PROJECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE_PROJECTION_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE_VIEW)
DWG_GETALL_OBJECT (AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_REHAB_WARNING_MARKER)
DWG_GETALL_OBJECT (AECC_DISP_REP_RIGHT_OF_WAY)
DWG_GETALL_OBJECT (AECC_DISP_REP_SAMPLELINE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_SAMPLE_LINE)
DWG_GETALL_OBJECT (AECC_DISP_REP_SAMPLE_LINE_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_CORRIDOR)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_CROSSING_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_PIPENETWORK)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_PROJECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_PROJECTION_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_VIEW)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_SHEET)
DWG_GETALL_OBJECT (AECC_DISP_REP_SPANNING_PIPE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_STATION_ELEV_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_STRUCTURE)
DWG_GETALL_OBJECT (AECC_DISP_REP_STRUCTURE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_STRUCTURE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_STRUCTURE_PROFILE_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_STRUCTURE_SECTION_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_SUBASSEMBLY)
DWG_GETALL_OBJECT (AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW)
DWG_GETALL_OBJECT (AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SURFACE_ELEVATION_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_SURFACE_SLOPE_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_SVFIGURE)
DWG_GETALL_OBJECT (AECC_DISP_REP_SVFIGURE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_SVFIGURE_PROFILE)
DWG_GETALL_OBJECT (AECC_DISP_REP_SVFIGURE_SECTION)
DWG_GETALL_OBJECT (AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL)
DWG_GETALL_OBJECT (AECC_DISP_REP_SVNETWORK)
DWG_GETALL_OBJECT (AECC_DISP_REP_TANGENT_INTERSECTION_TABLE)
DWG_GETALL_OBJECT (AECC_DISP_REP_TIN_SURFACE)
DWG_GETALL_OBJECT (AECC_DISP_REP_TIN_SURFACE_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_CSV)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP)
DWG_GETALL_OBJECT (AECC_DISP_REP_VIEWFRAME_LABELING)
DWG_GETALL_OBJECT (AECC_DISP_REP_VIEW_FRAME)
DWG_GETALL_OBJECT (AECC_ENTITYCIRCLEINFOS)
DWG_GETALL_OBJECT (AECC_ENTITYEXTENDPARAM)
DWG_GETALL_OBJECT (AECC_EXTERNAL_REFERENCE)
DWG_GETALL_OBJECT (AECC_EXTERNAL_REFERENCE_NODE)
DWG_GETALL_OBJECT (AECC_EXTRAPOLATE_SURFACE_OP_OBJECT)
DWG_GETALL_OBJECT (AECC_FCCL_INFOS)
DWG_GETALL_OBJECT (AECC_FEATURELINE_STYLE)
DWG_GETALL_OBJECT (AECC_FEATURE_STYLE)
DWG_GETALL_OBJECT (AECC_FITTING_STYLE)
DWG_GETALL_OBJECT (AECC_FORMAT_MANAGER_OBJECT)
DWG_GETALL_OBJECT (AECC_GRADEVIEW)
DWG_GETALL_OBJECT (AECC_GRADING_CRITERIA)
DWG_GETALL_OBJECT (AECC_GRADING_CRITERIA_SET)
DWG_GETALL_OBJECT (AECC_GRADING_GROUP)
DWG_GETALL_OBJECT (AECC_GRADING_STYLE)
DWG_GETALL_OBJECT (AECC_IMPORT_STORM_SEWER_DEFAULTS)
DWG_GETALL_OBJECT (AECC_INTERFERENCE_STYLE)
DWG_GETALL_OBJECT (AECC_INTERSECTION_STYLE)
DWG_GETALL_OBJECT (AECC_LABEL_NODE)
DWG_GETALL_OBJECT (AECC_LABEL_RADIAL_LINE_STYLE)
DWG_GETALL_OBJECT (AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE)
DWG_GETALL_OBJECT (AECC_LABEL_TEXT_ITERATOR_STYLE)
DWG_GETALL_OBJECT (AECC_LABEL_VECTOR_ARROW_STYLE)
DWG_GETALL_OBJECT (AECC_LEGEND_TABLE_STYLE)
DWG_GETALL_OBJECT (AECC_MAPCHECK)
DWG_GETALL_OBJECT (AECC_MASS_HAUL_LINE_STYLE)
DWG_GETALL_OBJECT (AECC_MASS_HAUL_VIEW_STYLE)
DWG_GETALL_OBJECT (AECC_MATCHLINE_STYLE)
DWG_GETALL_OBJECT (AECC_MATERIAL_STYLE)
DWG_GETALL_OBJECT (AECC_NAME_TEMPLATES_NODE)
DWG_GETALL_OBJECT (AECC_NAME_TEMPLATES_ROOT)
DWG_GETALL_OBJECT (AECC_NETWORK_PART_CATALOG_DEF_NODE)
DWG_GETALL_OBJECT (AECC_NETWORK_PART_DEF)
DWG_GETALL_OBJECT (AECC_NETWORK_PART_FAMILY_ITEM)
DWG_GETALL_OBJECT (AECC_NETWORK_PART_LIST)
DWG_GETALL_OBJECT (AECC_NETWORK_PART_RULES)
DWG_GETALL_OBJECT (AECC_NETWORK_RULE)
DWG_GETALL_OBJECT (AECC_NOTIFICATIONINFOS)
DWG_GETALL_OBJECT (AECC_OBJECT)
DWG_GETALL_OBJECT (AECC_PARCEL_NODE)
DWG_GETALL_OBJECT (AECC_PARCEL_STYLE)
DWG_GETALL_OBJECT (AECC_PART_PROPERTY_MAPPINGS)
DWG_GETALL_OBJECT (AECC_PART_SIZE_FILTER)
DWG_GETALL_OBJECT (AECC_PIPE_RULES)
DWG_GETALL_OBJECT (AECC_PIPE_STYLE)
DWG_GETALL_OBJECT (AECC_PIPE_STYLE_BASE)
DWG_GETALL_OBJECT (AECC_PIPE_STYLE_EXTENSION)
DWG_GETALL_OBJECT (AECC_POINTCLOUD_DATA_IMPL)
DWG_GETALL_OBJECT (AECC_POINTCLOUD_STYLE)
DWG_GETALL_OBJECT (AECC_POINTVIEW)
DWG_GETALL_OBJECT (AECC_POINT_DESCRIPTION_KEY2)
DWG_GETALL_OBJECT (AECC_POINT_DESCRIPTION_KEY_SET)
DWG_GETALL_OBJECT (AECC_POINT_DESCRIPTION_KEY_SET_NODE)
DWG_GETALL_OBJECT (AECC_POINT_GROUP_NODE)
DWG_GETALL_OBJECT (AECC_POINT_NODE)
DWG_GETALL_OBJECT (AECC_POINT_PG)
DWG_GETALL_OBJECT (AECC_POINT_STYLE)
DWG_GETALL_OBJECT (AECC_PRESSURE_PART_LIST)
DWG_GETALL_OBJECT (AECC_PRESSURE_PIPE_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILESECTIONENTITY_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_DESIGN_CHECK_SET)
DWG_GETALL_OBJECT (AECC_PROFILE_LABEL_SET)
DWG_GETALL_OBJECT (AECC_PROFILE_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_BAND_STYLE_SET)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_CANT_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_DATA_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_QUANTITY_TAKEOFF_CRITERIA)
DWG_GETALL_OBJECT (AECC_QUERY_STATEMENT)
DWG_GETALL_OBJECT (AECC_REGION_PERSISTENT_REACTOR)
DWG_GETALL_OBJECT (AECC_ROADWAYLINK_STYLE)
DWG_GETALL_OBJECT (AECC_ROADWAYMARKER_STYLE)
DWG_GETALL_OBJECT (AECC_ROADWAYSHAPE_STYLE)
DWG_GETALL_OBJECT (AECC_ROADWAY_STYLE_SET)
DWG_GETALL_OBJECT (AECC_ROOT_SETTINGS_NODE)
DWG_GETALL_OBJECT (AECC_SAMPLE_LINE_GROUP_STYLE)
DWG_GETALL_OBJECT (AECC_SAMPLE_LINE_STYLE)
DWG_GETALL_OBJECT (AECC_SECTION_LABEL_SET)
DWG_GETALL_OBJECT (AECC_SECTION_STYLE)
DWG_GETALL_OBJECT (AECC_SECTION_VIEW_BAND_STYLE_SET)
DWG_GETALL_OBJECT (AECC_SECTION_VIEW_DATA_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE)
DWG_GETALL_OBJECT (AECC_SECTION_VIEW_STYLE)
DWG_GETALL_OBJECT (AECC_SETTINGS_NODE)
DWG_GETALL_OBJECT (AECC_SHEET_STYLE)
DWG_GETALL_OBJECT (AECC_SLOPE_PATTERN_STYLE)
DWG_GETALL_OBJECT (AECC_STATION_FORMAT_STYLE)
DWG_GETALL_OBJECT (AECC_STRUCTURE_RULES)
DWG_GETALL_OBJECT (AECC_STUCTURE_STYLE)
DWG_GETALL_OBJECT (AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE)
DWG_GETALL_OBJECT (AECC_SURFACE_STYLE)
DWG_GETALL_OBJECT (AECC_SVFIGURE_STYLE)
DWG_GETALL_OBJECT (AECC_SVNETWORK_STYLE)
DWG_GETALL_OBJECT (AECC_TABLE_STYLE)
DWG_GETALL_OBJECT (AECC_TAG_MANAGER)
DWG_GETALL_OBJECT (AECC_TREE_NODE)
DWG_GETALL_OBJECT (AECC_TREE_NODE_CLONE_HELPER)
DWG_GETALL_OBJECT (AECC_USED_PROPERTYSET_PATH_HOST)
DWG_GETALL_OBJECT (AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION)
DWG_GETALL_OBJECT (AECC_VALIGNMENT_STYLE_EXTENSION)
DWG_GETALL_OBJECT (AECC_VIEWPORT_NODE)
DWG_GETALL_OBJECT (AECC_VIEW_FRAME_STYLE)
DWG_GETALL_OBJECT (AECC_XTREE_NODE)
DWG_GETALL_OBJECT (AECS_DISP_PROPS_MEMBER)
DWG_GETALL_OBJECT (AECS_DISP_PROPS_MEMBER_LOGICAL)
DWG_GETALL_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN)
DWG_GETALL_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN_SKETCH)
DWG_GETALL_OBJECT (AECS_DISP_PROPS_MEMBER_PROJECTED)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DESIGN)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DETAIL)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_LOGICAL)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DESIGN)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DETAIL)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DESIGN)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DETAIL)
DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_PLAN_SKETCH)
DWG_GETALL_OBJECT (AECS_MEMBER_NODE_SHAPE)
DWG_GETALL_OBJECT (AECS_MEMBER_STYLE)
DWG_GETALL_OBJECT (AEC_2DSECTION_STYLE)
DWG_GETALL_OBJECT (AEC_AECDBAREAGROUPSTYLE)
DWG_GETALL_OBJECT (AEC_AECDBAREAPROPOSALNAMES)
DWG_GETALL_OBJECT (AEC_AECDBAREASTYLE)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPAREA100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPAREA50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPAREAGROUP100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPAREAGROUP50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPDOORXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPMASSELEMXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPMEMBERXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPROOFPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPROOFPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPROOFSLABXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPROOFXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSLABPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSLABPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSLABXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSPACEPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSPACEPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPSPACEXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPWALLPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPWALLPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPWINDOWXSECTION)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPZONE100)
DWG_GETALL_OBJECT (AEC_AECDBDISPREPZONE50)
DWG_GETALL_OBJECT (AEC_AECDBZONEDEF)
DWG_GETALL_OBJECT (AEC_AECDBZONESTYLE)
DWG_GETALL_OBJECT (AEC_ANCHOR_OPENINGBASE_TO_WALL)
DWG_GETALL_OBJECT (AEC_CLASSIFICATION_DEF)
DWG_GETALL_OBJECT (AEC_CLASSIFICATION_SYSTEM_DEF)
DWG_GETALL_OBJECT (AEC_CLEANUP_GROUP_DEF)
DWG_GETALL_OBJECT (AEC_CURTAIN_WALL_LAYOUT_STYLE)
DWG_GETALL_OBJECT (AEC_CURTAIN_WALL_UNIT_STYLE)
DWG_GETALL_OBJECT (AEC_CVSECTIONVIEW)
DWG_GETALL_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN)
DWG_GETALL_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN100)
DWG_GETALL_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN50)
DWG_GETALL_OBJECT (AEC_DC_CONTENT)
DWG_GETALL_OBJECT (AEC_DIM_STYLE)
DWG_GETALL_OBJECT (AEC_DISPLAYTHEME_STYLE)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN100)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN50)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN100)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN50)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED)
DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN)
DWG_GETALL_OBJECT (AEC_DISPREPMASSGROUPXSECTION)
DWG_GETALL_OBJECT (AEC_DISPREPRAILINGXSECTION)
DWG_GETALL_OBJECT (AEC_DISPREPSTAIRXSECTION)
DWG_GETALL_OBJECT (AEC_DISPREPWALLXSECTION)
DWG_GETALL_OBJECT (AEC_DISPROPSMASSELEMPLANCOMMON)
DWG_GETALL_OBJECT (AEC_DISPROPSMASSGROUPPLANCOMMON)
DWG_GETALL_OBJECT (AEC_DISPROPSOPENINGPLANCOMMON)
DWG_GETALL_OBJECT (AEC_DISPROPSOPENINGPLANCOMMONHATCHED)
DWG_GETALL_OBJECT (AEC_DISPROPSOPENINGSILLPLAN)
DWG_GETALL_OBJECT (AEC_DISPROPSXSECTIONCOMMON)
DWG_GETALL_OBJECT (AEC_DISPROPSXSECTIONWALL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_2D_SECTION)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_AREA)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_AREAGROUP)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_AREA_DECOMPOSED)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_CAMERA)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME_RESULT)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DIM)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DISPLAYTHEME)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR_NOMINAL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_ENT)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_ENT_REF)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_LAYOUT_CURVE)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID2D)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID3D)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_MASKBLOCK)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_MASS_ELEM_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_MASS_GROUP)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_MATERIAL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_OPENING)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_POLYGON_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_POLYGON_TRUECOLOUR)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_RAILING_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_RAILING_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_ROOF)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_ROOFSLAB)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_ROOFSLAB_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SCHEDULE_TABLE)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SLAB)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SLAB_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SLICE)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SPACE_BOUNDARY)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SPACE_DECOMPOSED)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SPACE_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_SPACE_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_STAIR_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_STAIR_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WALL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WALL_GRAPH)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WALL_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WALL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WALL_SCHEM)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WINDOW)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WINDOW_NOMINAL)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_WINDOW_SILL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_PROPS_ZONE)
DWG_GETALL_OBJECT (AEC_DISP_REP_2D_SECTION)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR_ENT_TO_NODE)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT)
DWG_GETALL_OBJECT (AEC_DISP_REP_ANCHOR_TAG_TO_ENT)
DWG_GETALL_OBJECT (AEC_DISP_REP_AREA)
DWG_GETALL_OBJECT (AEC_DISP_REP_AREAGROUP)
DWG_GETALL_OBJECT (AEC_DISP_REP_AREA_DECOMPOSED)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_SECTION_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_BDG_SECTION_SUBDIV)
DWG_GETALL_OBJECT (AEC_DISP_REP_CAMERA)
DWG_GETALL_OBJECT (AEC_DISP_REP_CEILING_GRID)
DWG_GETALL_OBJECT (AEC_DISP_REP_CEILING_GRID_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_CEILING_GRID_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_CLIP_VOLUME_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_CLIP_VOLUME_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT)
DWG_GETALL_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV)
DWG_GETALL_OBJECT (AEC_DISP_REP_COLUMN_GRID)
DWG_GETALL_OBJECT (AEC_DISP_REP_COLUMN_GRID_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_COLUMN_GRID_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_CONFIG)
DWG_GETALL_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_DISPLAYTHEME)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_ELEV)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_NOMINAL)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_PLAN_HEKTO)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_EDITINPLACEPROFILE)
DWG_GETALL_OBJECT (AEC_DISP_REP_ENT_REF)
DWG_GETALL_OBJECT (AEC_DISP_REP_LAYOUT_CURVE)
DWG_GETALL_OBJECT (AEC_DISP_REP_LAYOUT_GRID2D)
DWG_GETALL_OBJECT (AEC_DISP_REP_LAYOUT_GRID3D)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASKBLOCK_REF)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASKBLOCK_REF_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_ELEM_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_ELEM_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_ELEM_SCHEM)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_GROUP_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_GROUP_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_GROUP_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_MATERIAL)
DWG_GETALL_OBJECT (AEC_DISP_REP_MVBLOCK_REF)
DWG_GETALL_OBJECT (AEC_DISP_REP_MVBLOCK_REF_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_MVBLOCK_REF_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_OPENING)
DWG_GETALL_OBJECT (AEC_DISP_REP_OPENING_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_POLYGON_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_POLYGON_TRUECOLOUR)
DWG_GETALL_OBJECT (AEC_DISP_REP_RAILING_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_RAILING_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_RAILING_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_REP_RAILING_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_REP_ROOFSLAB_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_ROOFSLAB_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_ROOF_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_ROOF_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_ROOF_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_SCHEDULE_TABLE)
DWG_GETALL_OBJECT (AEC_DISP_REP_SET)
DWG_GETALL_OBJECT (AEC_DISP_REP_SLAB_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_SLAB_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_SLICE)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_SCHEM)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_DECOMPOSED)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_VOLUME)
DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_PLAN_OVERLAPPING)
DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_WALL_GRAPH)
DWG_GETALL_OBJECT (AEC_DISP_REP_WALL_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_WALL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_WALL_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_WALL_SCHEM)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_ELEV)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_MODEL)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_NOMINAL)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_RCP)
DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_SILL_PLAN)
DWG_GETALL_OBJECT (AEC_DISP_REP_ZONE)
DWG_GETALL_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_50)
DWG_GETALL_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_COMMON)
DWG_GETALL_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_100)
DWG_GETALL_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_50)
DWG_GETALL_OBJECT (AEC_DOOR_STYLE)
DWG_GETALL_OBJECT (AEC_ENDCAP_STYLE)
DWG_GETALL_OBJECT (AEC_FRAME_DEF)
DWG_GETALL_OBJECT (AEC_LAYERKEY_STYLE)
DWG_GETALL_OBJECT (AEC_LIST_DEF)
DWG_GETALL_OBJECT (AEC_LIST_ITEM)
DWG_GETALL_OBJECT (AEC_MASKBLOCK_DEF)
DWG_GETALL_OBJECT (AEC_MASS_ELEM_STYLE)
DWG_GETALL_OBJECT (AEC_MATERIAL_DEF)
DWG_GETALL_OBJECT (AEC_MVBLOCK_DEF)
DWG_GETALL_OBJECT (AEC_OBJECT_GEOMETRY_VERSION_CONTAINER)
DWG_GETALL_OBJECT (AEC_POLYGON_STYLE)
DWG_GETALL_OBJECT (AEC_PROFILE_DEF)
DWG_GETALL_OBJECT (AEC_PROPERTY_SET_DEF)
DWG_GETALL_OBJECT (AEC_RAILING_STYLE)
DWG_GETALL_OBJECT (AEC_ROOFSLABEDGE_STYLE)
DWG_GETALL_OBJECT (AEC_ROOFSLAB_STYLE)
DWG_GETALL_OBJECT (AEC_SCHEDULE_DATA_FORMAT)
DWG_GETALL_OBJECT (AEC_SCHEDULE_TABLE_STYLE)
DWG_GETALL_OBJECT (AEC_SLABEDGE_STYLE)
DWG_GETALL_OBJECT (AEC_SLAB_STYLE)
DWG_GETALL_OBJECT (AEC_SPACE_STYLES)
DWG_GETALL_OBJECT (AEC_STAIR_STYLE)
DWG_GETALL_OBJECT (AEC_STAIR_WINDER_STYLE)
DWG_GETALL_OBJECT (AEC_STAIR_WINDER_TYPE_BALANCED)
DWG_GETALL_OBJECT (AEC_STAIR_WINDER_TYPE_MANUAL)
DWG_GETALL_OBJECT (AEC_STAIR_WINDER_TYPE_SINGLE_POINT)
DWG_GETALL_OBJECT (AEC_STDSIZE_OPENINGS)
DWG_GETALL_OBJECT (AEC_TEXT_NOTE)
DWG_GETALL_OBJECT (AEC_VARS_ARCHBASE)
DWG_GETALL_OBJECT (AEC_VARS_DWG_SETUP)
DWG_GETALL_OBJECT (AEC_VARS_MUNICH)
DWG_GETALL_OBJECT (AEC_VARS_STRUCTUREBASE)
DWG_GETALL_OBJECT (AEC_WALLMOD_STYLE)
DWG_GETALL_OBJECT (AEC_WALL_STYLE)
DWG_GETALL_OBJECT (AEC_WINDOW_ASSEMBLY_STYLE)
DWG_GETALL_OBJECT (AEC_WINDOW_STYLE)
DWG_GETALL_OBJECT (AMCONTEXTMGR)
DWG_GETALL_OBJECT (AMDTEDGELIBOBJECT)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDDIN)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDDIN13715)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDGB)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDGOST)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDGOST13715)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDISO)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDISO13715)
DWG_GETALL_OBJECT (AMDTEDGESTANDARDJIS)
DWG_GETALL_OBJECT (AMDTFCFLIBOBJECT)
DWG_GETALL_OBJECT (AMDTFORMULAUPDATEDISPATCHER)
DWG_GETALL_OBJECT (AMDTGROUPOBJECT)
DWG_GETALL_OBJECT (AMDTINTERNALREACTOR)
DWG_GETALL_OBJECT (AMDTITEMFILTER)
DWG_GETALL_OBJECT (AMDTITEMFILTERBALLOONEDONLY)
DWG_GETALL_OBJECT (AMDTITEMFILTERCUSTOM)
DWG_GETALL_OBJECT (AMDTITEMFILTERPARTS)
DWG_GETALL_OBJECT (AMDTITEMFILTERSTDPARTS)
DWG_GETALL_OBJECT (AMDTJOINTLIBOBJECT)
DWG_GETALL_OBJECT (AMDTNAMEDATTR)
DWG_GETALL_OBJECT (AMDTNOTETEMPLATEDB)
DWG_GETALL_OBJECT (AMDTRANGEFLTR)
DWG_GETALL_OBJECT (AMDTSHEETFLTR)
DWG_GETALL_OBJECT (AMDTSURFTEXTLIBOBJECT)
DWG_GETALL_OBJECT (AMDTSYSATTR)
DWG_GETALL_OBJECT (AMDTVIEWFLTR)
DWG_GETALL_OBJECT (AMDTWELDINGLIBOBJECT)
DWG_GETALL_OBJECT (AMGOBJPROPCFG)
DWG_GETALL_OBJECT (AMGSETTINGSOBJ)
DWG_GETALL_OBJECT (AMIMASTER)
DWG_GETALL_OBJECT (AM_BASE_VIEW)
DWG_GETALL_OBJECT (AM_BASE_VIEW_ORIENT)
DWG_GETALL_OBJECT (AM_CLDFLTS)
DWG_GETALL_OBJECT (AM_DRAWING_MGR)
DWG_GETALL_OBJECT (AM_DWGMGR_NAME)
DWG_GETALL_OBJECT (AM_DWG_DOCUMENT)
DWG_GETALL_OBJECT (AM_DWG_SHEET)
DWG_GETALL_OBJECT (AM_DWG_VIEWPORT)
DWG_GETALL_OBJECT (AM_GREF_AXIS)
DWG_GETALL_OBJECT (AM_GREF_PLANE)
DWG_GETALL_OBJECT (AM_ORTHO_VIEW)
DWG_GETALL_OBJECT (AM_ORTHO_VIEW_ORIENT)
DWG_GETALL_OBJECT (AM_VIEWDIMDIAMETER)
DWG_GETALL_OBJECT (AM_VIEWDIMLINEAR)
DWG_GETALL_OBJECT (AM_VIEWDIMPARMAP)
DWG_GETALL_OBJECT (AM_VIEW_DISPLAY)
DWG_GETALL_OBJECT (AM_VIEW_SELECT_FILTER)
DWG_GETALL_OBJECT (AM_VWNOTEADAPTER)
DWG_GETALL_OBJECT (ANGDIMOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (ANNOTSCALEOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (ASSOC3POINTANGULARDIMACTIONBODY)
DWG_GETALL_OBJECT (ASSOCACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCALIGNEDDIMACTIONBODY)
DWG_GETALL_OBJECT (ASSOCARRAYACTIONBODY)
DWG_GETALL_OBJECT (ASSOCASMBODYACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCBLENDSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCBOOLOPERACTIONBODY)
DWG_GETALL_OBJECT (ASSOCCLONEANDPOSITIONENTITYACTIONBODY)
DWG_GETALL_OBJECT (ASSOCCOMPOUNDACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCCOORDSYSTEMACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCEDGEACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCEXTENDSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCEXTRUDEDSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCFACEACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCFILLETSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY)
DWG_GETALL_OBJECT (ASSOCINVENTORPERSSUBENTIDMANAGER)
DWG_GETALL_OBJECT (ASSOCLOFTEDSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCMLEADERACTIONBODY)
DWG_GETALL_OBJECT (ASSOCNETWORKSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCOBJECTACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCOFFSETSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCORDINATEDIMACTIONBODY)
DWG_GETALL_OBJECT (ASSOCOSNAPPOINTREFACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCPATCHSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCPATHACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCPERSSUBENTMANAGER)
DWG_GETALL_OBJECT (ASSOCPLANESURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCPOINTREFACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCPOSITIONENTITYACTIONBODY)
DWG_GETALL_OBJECT (ASSOCRESTOREENTITYSTATEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCREVOLVEDSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCROTATEDDIMACTIONBODY)
DWG_GETALL_OBJECT (ASSOCSWEPTSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCTRIMMINGBODYACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCTRIMMINGPATHACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCTRIMSURFACEACTIONBODY)
DWG_GETALL_OBJECT (ASSOCVERTEXACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCVIEWBORDERACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCVIEWLABELACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCVIEWREPACTIONBODY)
DWG_GETALL_OBJECT (ASSOCVIEWREPACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCVIEWREPHATCHACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCVIEWREPHATCHMANAGER)
DWG_GETALL_OBJECT (ASSOCVIEWSTYLEACTIONPARAM)
DWG_GETALL_OBJECT (ASSOCVIEWSYMBOLACTIONPARAM)
DWG_GETALL_OBJECT (BLOCKALIGNEDCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKANGULARCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKARRAYACTION)
DWG_GETALL_OBJECT (BLOCKDIAMETRICCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKLINEARCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKLINEARPARAMETER)
DWG_GETALL_OBJECT (BLOCKLOOKUPACTION)
DWG_GETALL_OBJECT (BLOCKLOOKUPPARAMETER)
DWG_GETALL_OBJECT (BLOCKPOINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKPOLARGRIP)
DWG_GETALL_OBJECT (BLOCKPOLARPARAMETER)
DWG_GETALL_OBJECT (BLOCKPOLARSTRETCHACTION)
DWG_GETALL_OBJECT (BLOCKPROPERTIESTABLE)
DWG_GETALL_OBJECT (BLOCKPROPERTIESTABLEGRIP)
DWG_GETALL_OBJECT (BLOCKRADIALCONSTRAINTPARAMETER)
DWG_GETALL_OBJECT (BLOCKROTATIONPARAMETER)
DWG_GETALL_OBJECT (BLOCKSTRETCHACTION)
DWG_GETALL_OBJECT (BLOCKUSERPARAMETER)
DWG_GETALL_OBJECT (BLOCKVISIBILITYPARAMETER)
DWG_GETALL_OBJECT (BLOCKXYGRIP)
DWG_GETALL_OBJECT (BLOCKXYPARAMETER)
DWG_GETALL_OBJECT (BREAKDATA)
DWG_GETALL_OBJECT (BREAKPOINTREF)
DWG_GETALL_OBJECT (CAMSSTRUCTBTNSTATE)
DWG_GETALL_OBJECT (CENTERLINEACTIONBODY)
DWG_GETALL_OBJECT (CENTERMARKACTIONBODY)
DWG_GETALL_OBJECT (CSACDOCUMENTOPTIONS)
DWG_GETALL_OBJECT (CURVEPATH)
DWG_GETALL_OBJECT (DATALINK)
DWG_GETALL_OBJECT (DBCOLOR)
DWG_GETALL_OBJECT (DMDIMOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (DYNAMICBLOCKPROXYNODE)
DWG_GETALL_OBJECT (FCFOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (FUSIONBULLETIN)
DWG_GETALL_OBJECT (GEOMAPDEF)
DWG_GETALL_OBJECT (GRADIENT_BACKGROUND)
DWG_GETALL_OBJECT (GROUND_PLANE_BACKGROUND)
DWG_GETALL_OBJECT (IBL_BACKGROUND)
DWG_GETALL_OBJECT (IDWSTREAM)
DWG_GETALL_OBJECT (IDWVERSION)
DWG_GETALL_OBJECT (IMAGE_BACKGROUND)
DWG_GETALL_OBJECT (IM_STATIC_MAN)
DWG_GETALL_OBJECT (LIGHTLIST)
DWG_GETALL_OBJECT (LSCOMPOUNDCOMPONENT)
DWG_GETALL_OBJECT (LSDEFINITION)
DWG_GETALL_OBJECT (LSINTERNALCOMPONENT)
DWG_GETALL_OBJECT (LSPOINTCOMPONENT)
DWG_GETALL_OBJECT (LSSTROKEPATTERNCOMPONENT)
DWG_GETALL_OBJECT (LSSYMBOLCOMPONENT)
DWG_GETALL_OBJECT (MLEADEROBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (MOTIONPATH)
DWG_GETALL_OBJECT (MTEXTATTRIBUTEOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (NAVISWORKSMODELDEF)
DWG_GETALL_OBJECT (NEWSTDPARTPARLIST)
DWG_GETALL_OBJECT (NOTETEMPLATEDATA)
DWG_GETALL_OBJECT (OBJECT_PTR)
DWG_GETALL_OBJECT (ORDDIMOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (PARTIAL_VIEWING_INDEX)
DWG_GETALL_OBJECT (POINTCLOUDCOLORMAP)
DWG_GETALL_OBJECT (POINTCLOUDDEF)
DWG_GETALL_OBJECT (POINTCLOUDDEFEX)
DWG_GETALL_OBJECT (POINTCLOUDDEF_REACTOR)
DWG_GETALL_OBJECT (POINTCLOUDDEF_REACTOR_EX)
DWG_GETALL_OBJECT (POINTPATH)
DWG_GETALL_OBJECT (PROXY_OBJECT)
DWG_GETALL_OBJECT (RADIMLGOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (RADIMOBJECTCONTEXTDATA)
DWG_GETALL_OBJECT (REDIRECTIONSSTREAM)
DWG_GETALL_OBJECT (REFERENCEDATA)
DWG_GETALL_OBJECT (RENDERENTRY)
DWG_GETALL_OBJECT (RENDERSETTINGS)
DWG_GETALL_OBJECT (SECTION_SETTINGS)
DWG_GETALL_OBJECT (SOLID_BACKGROUND)
DWG_GETALL_OBJECT (SPATIAL_INDEX)
DWG_GETALL_OBJECT (SYNERGYBULLETIN)
DWG_GETALL_OBJECT (SYNERGYMAPPINGS)
DWG_GETALL_OBJECT (SYSTEM_VAR_BASE)
DWG_GETALL_OBJECT (TABLECONTENT)
DWG_GETALL_OBJECT (VIEWREPCUTDEFINITION)
DWG_GETALL_OBJECT (VIEWREPDETAILDEFINITION)
DWG_GETALL_OBJECT (VIEWREPFUSIONSOURCE)
DWG_GETALL_OBJECT (VIEWREPINVENTORSOURCE)
DWG_GETALL_OBJECT (VIEWREPMODELPLANEDEF)
DWG_GETALL_OBJECT (VIEWREPMODELSPACESOURCE)
DWG_GETALL_OBJECT (VIEWREPORIENTATION)
DWG_GETALL_OBJECT (VIEWREPORIENTATIONDEF)
DWG_GETALL_OBJECT (VIEWREPPROJECTIONDEF)
DWG_GETALL_OBJECT (VIEWREPSECTIONDEFINITION)
DWG_GETALL_OBJECT (VIEWREPSOURCE)
DWG_GETALL_OBJECT (VIEWREPSOURCEMGR)
DWG_GETALL_OBJECT (VIEWREPSTANDARD)
DWG_GETALL_OBJECT (ASSOCARRAYMODIFYPARAMETERS)
DWG_GETALL_OBJECT (ASSOCARRAYPATHPARAMETERS)
DWG_GETALL_OBJECT (ASSOCARRAYPOLARPARAMETERS)
DWG_GETALL_OBJECT (ASSOCARRAYRECTANGULARPARAMETERS)
#ifdef DEBUG_CLASSES
  DWG_GETALL_OBJECT (ACAMGBOMSTANDARDBSI)
  DWG_GETALL_OBJECT (ACAMGBOMSTANDARDGB)
  DWG_GETALL_OBJECT (ACAMGBOMSTANDARDGOST)
  DWG_GETALL_OBJECT (ACAMGBOMSTANDARDJIS)
  DWG_GETALL_OBJECT (ACDBRESOBJECT)
  DWG_GETALL_OBJECT (ACMIDSTANDARDJIS)
  DWG_GETALL_OBJECT (ACMIDSTDJIS)
  DWG_GETALL_OBJECT (ACMPARAMPROPMGR)
  DWG_GETALL_OBJECT (ACMPPTEMPLATEMGR)
  DWG_GETALL_OBJECT (ACMPPVIEWDATAFILER)
  DWG_GETALL_OBJECT (ACMTAPERSTANDARDGOST)
  DWG_GETALL_OBJECT (AECCU_COL_PROFILE_REL)
  DWG_GETALL_OBJECT (AECC_ANNOTATION)
  DWG_GETALL_OBJECT (AECC_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_BAND_STYLE_SET)
  DWG_GETALL_OBJECT (AECC_BUILDINGELEMENTCOL)
  DWG_GETALL_OBJECT (AECC_CIVIL_VIEWPORT_CONFIG)
  DWG_GETALL_OBJECT (AECC_CONTOUR_STYLE)
  DWG_GETALL_OBJECT (AECC_CSV_VIEWPORT_CONFIG)
  DWG_GETALL_OBJECT (AECC_DB_CFDBDATA)
  DWG_GETALL_OBJECT (AECC_DB_CFDB_BOUNDED_VOL_SURFACE)
  DWG_GETALL_OBJECT (AECC_DB_CFDB_VOLUME_SET)
  DWG_GETALL_OBJECT (AECC_DB_CFDB_VOLUME_SURFACE)
  DWG_GETALL_OBJECT (AECC_DISP_REP)
  DWG_GETALL_OBJECT (AECC_DISP_REP_ALIGNMENT_PI_LABELING)
  DWG_GETALL_OBJECT (AECC_DISP_REP_CURVE_TABLE)
  DWG_GETALL_OBJECT (AECC_DISP_REP_LINE_TABLE)
  DWG_GETALL_OBJECT (AECC_DISP_REP_PRESSURE_PART_CSV)
  DWG_GETALL_OBJECT (AECC_DISP_REP_REHAB_NOTE_LABEL)
  DWG_GETALL_OBJECT (AECC_DISP_REP_SURFACE)
  DWG_GETALL_OBJECT (AECC_GRAPH_STYLE)
  DWG_GETALL_OBJECT (AECC_INTERNAL_POINTS_API)
  DWG_GETALL_OBJECT (AECC_LABEL_BLOCK_STYLE)
  DWG_GETALL_OBJECT (AECC_LABEL_COLLECTOR_STYLE)
  DWG_GETALL_OBJECT (AECC_LABEL_STYLE)
  DWG_GETALL_OBJECT (AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE)
  DWG_GETALL_OBJECT (AECC_LABEL_TEXT_STYLE)
  DWG_GETALL_OBJECT (AECC_LABEL_TICK_STYLE)
  DWG_GETALL_OBJECT (AECC_LOCAL_COORDINATE_SYSTEM)
  DWG_GETALL_OBJECT (AECC_MARKER_STYLE)
  DWG_GETALL_OBJECT (AECC_NETWORK_PIPE_RUNS)
  DWG_GETALL_OBJECT (AECC_NETWORK_TRUESECTION)
  DWG_GETALL_OBJECT (AECC_POINTCLOUD_DATA)
  DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_COGO_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_PROFILE_VIEW_SPEED_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_REFERENCED_ITEM_HOST)
  DWG_GETALL_OBJECT (AECC_REFERENCED_STYLE_CACHE)
  DWG_GETALL_OBJECT (AECC_REFERENCED_STYLE_INFO_HOST)
  DWG_GETALL_OBJECT (AECC_REFERENCED_STYLE_INFO_INDEX)
  DWG_GETALL_OBJECT (AECC_REFERENCED_TEMPLATE_HOST)
  DWG_GETALL_OBJECT (AECC_REFERENCED_TEMPLATE_RECORD_LIST)
  DWG_GETALL_OBJECT (AECC_SECTION_VIEW_BAND_STYLE)
  DWG_GETALL_OBJECT (AECC_STR_CATCHMENT_AREA_GROUP)
  DWG_GETALL_OBJECT (AECC_STR_CATCHMENT_AREA_GROUPS)
  DWG_GETALL_OBJECT (AECC_STYLE)
  DWG_GETALL_OBJECT (AECC_SUBASSEMBLY_STYLE)
  DWG_GETALL_OBJECT (AECC_USER_DEFINED_ATTRIBUTE)
  DWG_GETALL_OBJECT (AECC_VIEWPORT_CONFIG)
  DWG_GETALL_OBJECT (AECMX_DB_DISP_REP_DIM_GROUP)
  DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER)
  DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_MODEL)
  DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_PLAN)
  DWG_GETALL_OBJECT (AECS_DISP_REP_MEMBER_PROJECTED)
  DWG_GETALL_OBJECT (AEC_AECDBAREAGROUPDEF)
  DWG_GETALL_OBJECT (AEC_AECDBAREAMODIFIER)
  DWG_GETALL_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN100)
  DWG_GETALL_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN50)
  DWG_GETALL_OBJECT (AEC_ANCHOR)
  DWG_GETALL_OBJECT (AEC_ANCHORTOREFFREETRANS)
  DWG_GETALL_OBJECT (AEC_ANCHORTOREFFREETRANSOPENING)
  DWG_GETALL_OBJECT (AEC_ANCHOR_BUB_TO_COLGRID)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_CURVE)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_ENT)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_CELL)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_NODE)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_SPACEBOUNDARY)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_STAIR_LANDING)
  DWG_GETALL_OBJECT (AEC_ANCHOR_ENT_TO_WALL)
  DWG_GETALL_OBJECT (AEC_ANCHOR_EXTENDED_TAG_TO_ENT)
  DWG_GETALL_OBJECT (AEC_ANCHOR_FREE_RAILING_TO_STAIR)
  DWG_GETALL_OBJECT (AEC_ANCHOR_LEAD_ENT_TO_NODE)
  DWG_GETALL_OBJECT (AEC_ANCHOR_MVB_TO_UCS)
  DWG_GETALL_OBJECT (AEC_ANCHOR_POINT_TO_ENT)
  DWG_GETALL_OBJECT (AEC_ANCHOR_RAILING)
  DWG_GETALL_OBJECT (AEC_ANCHOR_RAILING_TO_STAIR)
  DWG_GETALL_OBJECT (AEC_ANCHOR_TAG_TO_ENT)
  DWG_GETALL_OBJECT (AEC_ANCHOR_TO_N_REF)
  DWG_GETALL_OBJECT (AEC_ANCHOR_TO_REF)
  DWG_GETALL_OBJECT (AEC_ANCHOR_WINASSEMBLY_TO_WALL)
  DWG_GETALL_OBJECT (AEC_BLOCK_REF_PATH)
  DWG_GETALL_OBJECT (AEC_BLOCK_REF_PATH_DICT_REC)
  DWG_GETALL_OBJECT (AEC_DICT_RECORD)
  DWG_GETALL_OBJECT (AEC_DIMGROUP_OVERRIDE_CONTAINER)
  DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON)
  DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON)
  DWG_GETALL_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED)
  DWG_GETALL_OBJECT (AEC_DISP_PROPS)
  DWG_GETALL_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_GER)
  DWG_GETALL_OBJECT (AEC_DISP_PROPS_OPENINGBASE)
  DWG_GETALL_OBJECT (AEC_DISP_PROPS_PROFILEBASED)
  DWG_GETALL_OBJECT (AEC_DISP_REP)
  DWG_GETALL_OBJECT (AEC_DISP_REP_CLIP_VOLUME)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_BLOCK)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CIRCARC2D)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONCOINCIDENT)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONCONCENTRIC)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONEQUALDISTANCE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONEQUALRADIUS)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONMIDPOINT)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONNECTOR)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONNORMAL)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONPARALLEL)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONPERPENDICULAR)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONSYMMETRIC)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_CONTANGENT)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_DIMANGLE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_DIMDIAMETER)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_DIMDISTANCE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_DIMLENGTH)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_DIMMAJORRADIUS)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_DIMMINORRADIUS)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_ELLIPARC2D)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_LAYOUTDATA)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_LINE2D)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_ADD)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_CUTPLANE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_EXTRUSION)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_GROUP)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_PATH)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_SUBTRACT)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_TRANSITION)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_POINT2D)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_PROFILE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_WORKPLANE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_COL_WORKPLANE_REF)
  DWG_GETALL_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT)
  DWG_GETALL_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT)
  DWG_GETALL_OBJECT (AEC_DISP_REP_DCM_DIMRADIUS)
  DWG_GETALL_OBJECT (AEC_DISP_REP_DOOR)
  DWG_GETALL_OBJECT (AEC_DISP_REP_GRID_ASSEMBLY)
  DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_ELEM)
  DWG_GETALL_OBJECT (AEC_DISP_REP_MASS_GROUP)
  DWG_GETALL_OBJECT (AEC_DISP_REP_OPENINGBASE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_POLYGON)
  DWG_GETALL_OBJECT (AEC_DISP_REP_PROFILEBASED)
  DWG_GETALL_OBJECT (AEC_DISP_REP_RAILING)
  DWG_GETALL_OBJECT (AEC_DISP_REP_RAILING_PLAN_COMMON)
  DWG_GETALL_OBJECT (AEC_DISP_REP_ROOF)
  DWG_GETALL_OBJECT (AEC_DISP_REP_ROOFSLAB)
  DWG_GETALL_OBJECT (AEC_DISP_REP_SLAB)
  DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE)
  DWG_GETALL_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY)
  DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR)
  DWG_GETALL_OBJECT (AEC_DISP_REP_STAIR_PLAN_COMMON)
  DWG_GETALL_OBJECT (AEC_DISP_REP_WALL)
  DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW)
  DWG_GETALL_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY)
  DWG_GETALL_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_COMMON)
  DWG_GETALL_OBJECT (AEC_GRID_ASSEMBLY_STYLE)
  DWG_GETALL_OBJECT (AEC_OBJECT)
  DWG_GETALL_OBJECT (AEC_PROP_SET_OVERRIDE_CONTAINER)
  DWG_GETALL_OBJECT (AEC_REF_DOC)
  DWG_GETALL_OBJECT (AEC_STAIR_WINDER_TYPE)
  DWG_GETALL_OBJECT (AEC_VARS)
  DWG_GETALL_OBJECT (AEC_VARS_AECBCOL)
  DWG_GETALL_OBJECT (AMDTEDGELIBRARY)
  DWG_GETALL_OBJECT (AMDTFCFLIBRARY)
  DWG_GETALL_OBJECT (AMDTJOINTLIBRARY)
  DWG_GETALL_OBJECT (AMDTSURFPROCESS)
  DWG_GETALL_OBJECT (AMDTSURFTEXTLIBRARY)
  DWG_GETALL_OBJECT (AMDTWELDINGLIBRARY)
  DWG_GETALL_OBJECT (AM_ADCIRCTRLINE)
  DWG_GETALL_OBJECT (AM_ADLINCTRLINE)
  DWG_GETALL_OBJECT (ASSOCARRAYMODIFYACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCBALLOONACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCBENDIDACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCBENDNODEACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCBENDTABLEACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCEDGECHAMFERACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCEDGEFILLETACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCFDMLEADERACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCPARTSLISTACTIONBODY)
  DWG_GETALL_OBJECT (ASSOCREFTABLEACTIONBODY)
  DWG_GETALL_OBJECT (CENTERMARKPATTERNACTIONBODY)
  DWG_GETALL_OBJECT (CONTEXTDATAMANAGER)
  DWG_GETALL_OBJECT (EDGEEXTENSIONACTIONBODY)
  DWG_GETALL_OBJECT (MAPIAMMODULE)
  DWG_GETALL_OBJECT (SMARTCENTERACTIONBODY)
  DWG_GETALL_OBJECT (SMARTCENTERACTIONBODYBASE)
  DWG_GETALL_OBJECT (SUNSTUDY)
  DWG_GETALL_OBJECT (TVDEVICEPROPERTIES)
  DWG_GETALL_OBJECT (VIEWREP)
  //DWG_GETALL_OBJECT (ABSHDRAWINGSETTINGS)
  //DWG_GETALL_OBJECT (ACAECUSTOBJ)
  //DWG_GETALL_OBJECT (ACAEEEMGROBJ)
  //DWG_GETALL_OBJECT (ACAMGRCOMPDEFSET)
  //DWG_GETALL_OBJECT (ACAMMVDBACKUPOBJECT)
  //DWG_GETALL_OBJECT (ACAMWBLOCKTEMPENTS)
  //DWG_GETALL_OBJECT (ACARRAYJIGENTITY)
  //DWG_GETALL_OBJECT (ACDBENTITYCACHE)
  //DWG_GETALL_OBJECT (ACDB_HATCHSCALECONTEXTDATA_CLASS)
  //DWG_GETALL_OBJECT (ACDB_HATCHVIEWCONTEXTDATA_CLASS)
  //DWG_GETALL_OBJECT (ACDB_PROXY_ENTITY_DATA)
  //DWG_GETALL_OBJECT (ACDSRECORD)
  //DWG_GETALL_OBJECT (ACDSSCHEMA)
  //DWG_GETALL_OBJECT (ACMAPLEGENDDBOBJECT)
  //DWG_GETALL_OBJECT (ACMAPLEGENDITEMDBOBJECT)
  //DWG_GETALL_OBJECT (ACMAPMAPVIEWPORTDBOBJECT)
  //DWG_GETALL_OBJECT (ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER)
  //DWG_GETALL_OBJECT (ACMEDRAWINGMAN)
  //DWG_GETALL_OBJECT (ACMEVIEW)
  //DWG_GETALL_OBJECT (ACME_DATABASE)
  //DWG_GETALL_OBJECT (ACME_DOCUMENT)
  //DWG_GETALL_OBJECT (ACMPICKOBJ)
  //DWG_GETALL_OBJECT (AC_AM_DIRTY_NODES)
  //DWG_GETALL_OBJECT (AC_AM_TRANSFORM_GHOST)
  //DWG_GETALL_OBJECT (ADAPPL)
  //DWG_GETALL_OBJECT (AECIDBCOLOR)
  //DWG_GETALL_OBJECT (AECIDBCOLORMAP)
  //DWG_GETALL_OBJECT (AECIDBEMBEDDEDIMAGEDATA)
  //DWG_GETALL_OBJECT (AECIDBEMBEDDEDRASTERIMAGE)
  //DWG_GETALL_OBJECT (AECIDBEMBEDDEDRASTERIMAGEDEF)
  //DWG_GETALL_OBJECT (AECIDBRASTERIMAGEDEF)
  //DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_LOFT)
  //DWG_GETALL_OBJECT (AEC_DISP_REP_COL_MODIFIER_REVOLVE)
  //DWG_GETALL_OBJECT (AEC_NOTIFICATION_TRACKER)
  //DWG_GETALL_OBJECT (AEC_REFEDIT_STATUS_TRACKER)
  //DWG_GETALL_OBJECT (AEC_VARS_AECBBLDSRV)
  //DWG_GETALL_OBJECT (ALIGNMENTGRIPENTITY)
  //DWG_GETALL_OBJECT (AMDTADMENUSTATE)
  //DWG_GETALL_OBJECT (AMDTAMMENUSTATE)
  //DWG_GETALL_OBJECT (AMDTBROWSERDBTAB)
  //DWG_GETALL_OBJECT (AMDTDMMENUSTATE)
  //DWG_GETALL_OBJECT (AMDTMCOMMENUSTATE)
  //DWG_GETALL_OBJECT (AMDTMENUSTATEMGR)
  //DWG_GETALL_OBJECT (BINRECORD)
  //DWG_GETALL_OBJECT (CAMSCATALOGAPPOBJECT)
  //DWG_GETALL_OBJECT (CATALOGSTATE)
  //DWG_GETALL_OBJECT (CBROWSERAPPOBJECT)
  //DWG_GETALL_OBJECT (DEPMGR)
  //DWG_GETALL_OBJECT (DMBASEELEMENT)
  //DWG_GETALL_OBJECT (DMDEFAULTSTYLE)
  //DWG_GETALL_OBJECT (DMFASTDISPLAYELEMENT)
  //DWG_GETALL_OBJECT (DMGROUP)
  //DWG_GETALL_OBJECT (DMLEGEND)
  //DWG_GETALL_OBJECT (DMMAP)
  //DWG_GETALL_OBJECT (DMMAPMANAGER)
  //DWG_GETALL_OBJECT (DMSTYLECATEGORY)
  //DWG_GETALL_OBJECT (DMSTYLELIBRARY)
  //DWG_GETALL_OBJECT (DMSTYLEREFERENCE)
  //DWG_GETALL_OBJECT (DMSTYLIZEDENTITIESTABLE)
  //DWG_GETALL_OBJECT (DMSURROGATESTYLESETS)
  //DWG_GETALL_OBJECT (DM_PLACEHOLDER)
  //DWG_GETALL_OBJECT (EXACTERMXREFMAP)
  //DWG_GETALL_OBJECT (EXACXREFPANELOBJECT)
  //DWG_GETALL_OBJECT (EXPO_NOTIFYBLOCK)
  //DWG_GETALL_OBJECT (EXPO_NOTIFYHALL)
  //DWG_GETALL_OBJECT (EXPO_NOTIFYPILLAR)
  //DWG_GETALL_OBJECT (EXPO_NOTIFYSTAND)
  //DWG_GETALL_OBJECT (EXPO_NOTIFYSTANDNOPOLY)
  //DWG_GETALL_OBJECT (FLIPACTIONENTITY)
  //DWG_GETALL_OBJECT (GSMANAGER)
  //DWG_GETALL_OBJECT (IRD_DSC_DICT)
  //DWG_GETALL_OBJECT (IRD_DSC_RECORD)
  //DWG_GETALL_OBJECT (IRD_OBJ_RECORD)
  //DWG_GETALL_OBJECT (LEGENDENTITY)
  //DWG_GETALL_OBJECT (MAPFSMRVOBJECT)
  //DWG_GETALL_OBJECT (MAPGWSUNDOOBJECT)
  //DWG_GETALL_OBJECT (MAPMETADATAOBJECT)
  //DWG_GETALL_OBJECT (MAPRESOURCEMANAGEROBJECT)
  //DWG_GETALL_OBJECT (MOVEACTIONENTITY)
  //DWG_GETALL_OBJECT (McDbContainer2)
  //DWG_GETALL_OBJECT (McDbMarker)
  //DWG_GETALL_OBJECT (NAMEDAPPL)
  //DWG_GETALL_OBJECT (NPOCOLLECTION)
  //DWG_GETALL_OBJECT (OBJCLONER)
  //DWG_GETALL_OBJECT (PARAMMGR)
  //DWG_GETALL_OBJECT (PARAMSCOPE)
  //DWG_GETALL_OBJECT (PILLAR)
  //DWG_GETALL_OBJECT (ROTATEACTIONENTITY)
  //DWG_GETALL_OBJECT (SCALEACTIONENTITY)
  //DWG_GETALL_OBJECT (STRETCHACTIONENTITY)
  //DWG_GETALL_OBJECT (TCH_ARROW)
  //DWG_GETALL_OBJECT (TCH_AXIS_LABEL)
  //DWG_GETALL_OBJECT (TCH_BLOCK_INSERT)
  //DWG_GETALL_OBJECT (TCH_COLUMN)
  //DWG_GETALL_OBJECT (TCH_DBCONFIG)
  //DWG_GETALL_OBJECT (TCH_DIMENSION2)
  //DWG_GETALL_OBJECT (TCH_DRAWINGINDEX)
  //DWG_GETALL_OBJECT (TCH_HANDRAIL)
  //DWG_GETALL_OBJECT (TCH_LINESTAIR)
  //DWG_GETALL_OBJECT (TCH_OPENING)
  //DWG_GETALL_OBJECT (TCH_RECTSTAIR)
  //DWG_GETALL_OBJECT (TCH_SLAB)
  //DWG_GETALL_OBJECT (TCH_SPACE)
  //DWG_GETALL_OBJECT (TCH_TEXT)
  //DWG_GETALL_OBJECT (TCH_WALL)
  //DWG_GETALL_OBJECT (TGrupoPuntos)
  //DWG_GETALL_OBJECT (VAACIMAGEINVENTORY)
  //DWG_GETALL_OBJECT (VAACXREFPANELOBJECT)
  //DWG_GETALL_OBJECT (XREFPANELOBJECT)
#endif

// clang-format: on
/*******************************************************************
 *     Functions created from macro to cast dwg_object to entity     *
 *                 Usage :- dwg_object_to_ENTITY(),                  *
 *                where ENTITY can be LINE or CIRCLE                 *
 ********************************************************************/

/**
 * \fn Dwg_Entity_ENTITY *dwg_object_to_ENTITY(Dwg_Object *obj)
 * cast a Dwg_Object to Entity
 */
// clang-format: off
/* fixed <500 */
CAST_DWG_OBJECT_TO_ENTITY (_3DFACE)
CAST_DWG_OBJECT_TO_ENTITY (_3DLINE)
CAST_DWG_OBJECT_TO_ENTITY (_3DSOLID)
CAST_DWG_OBJECT_TO_ENTITY (ARC)
CAST_DWG_OBJECT_TO_ENTITY (ATTDEF)
CAST_DWG_OBJECT_TO_ENTITY (ATTRIB)
CAST_DWG_OBJECT_TO_ENTITY (BLOCK)
CAST_DWG_OBJECT_TO_ENTITY (BODY)
CAST_DWG_OBJECT_TO_ENTITY (CIRCLE)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_ALIGNED)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_ANG2LN)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_ANG3PT)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_DIAMETER)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_LINEAR)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_ORDINATE)
CAST_DWG_OBJECT_TO_ENTITY (DIMENSION_RADIUS)
CAST_DWG_OBJECT_TO_ENTITY (DRAWINGVIEW)
CAST_DWG_OBJECT_TO_ENTITY (ELLIPSE)
CAST_DWG_OBJECT_TO_ENTITY (ENDBLK)
CAST_DWG_OBJECT_TO_ENTITY (INSERT)
CAST_DWG_OBJECT_TO_ENTITY (LEADER)
CAST_DWG_OBJECT_TO_ENTITY (LINE)
CAST_DWG_OBJECT_TO_ENTITY (LOAD)
CAST_DWG_OBJECT_TO_ENTITY (MINSERT)
CAST_DWG_OBJECT_TO_ENTITY (MLINE)
CAST_DWG_OBJECT_TO_ENTITY (MTEXT)
CAST_DWG_OBJECT_TO_ENTITY (OLEFRAME)
CAST_DWG_OBJECT_TO_ENTITY (POINT)
CAST_DWG_OBJECT_TO_ENTITY (POLYLINE_2D)
CAST_DWG_OBJECT_TO_ENTITY (POLYLINE_3D)
CAST_DWG_OBJECT_TO_ENTITY (POLYLINE_MESH)
CAST_DWG_OBJECT_TO_ENTITY (POLYLINE_PFACE)
CAST_DWG_OBJECT_TO_ENTITY (PROXY_ENTITY)
CAST_DWG_OBJECT_TO_ENTITY (RAY)
CAST_DWG_OBJECT_TO_ENTITY (REGION)
CAST_DWG_OBJECT_TO_ENTITY (SEQEND)
CAST_DWG_OBJECT_TO_ENTITY (SHAPE)
CAST_DWG_OBJECT_TO_ENTITY (SOLID)
CAST_DWG_OBJECT_TO_ENTITY (SPLINE)
CAST_DWG_OBJECT_TO_ENTITY (TEXT)
CAST_DWG_OBJECT_TO_ENTITY (TOLERANCE)
CAST_DWG_OBJECT_TO_ENTITY (TRACE)
CAST_DWG_OBJECT_TO_ENTITY (UNKNOWN_ENT)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_2D)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_3D)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_MESH)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_PFACE)
CAST_DWG_OBJECT_TO_ENTITY (VERTEX_PFACE_FACE)
CAST_DWG_OBJECT_TO_ENTITY (VIEWPORT)
CAST_DWG_OBJECT_TO_ENTITY (XLINE)
/* untyped > 500 */
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDBLOCKREFERENCE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ARC_DIMENSION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (CAMERA)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (DGNUNDERLAY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (DWFUNDERLAY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ENDREP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (HATCH)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (IMAGE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (JUMP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LIGHT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LWPOLYLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (MESH)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (MULTILEADER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (OLE2FRAME)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (PDFUNDERLAY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (REPEAT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (SECTIONOBJECT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (WIPEOUT)
/* unstable */
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACAMCOMPENT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACAMCOMPENTCLONE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACAMGHOLECHARTCOMPLETETABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACAMGHOLECHARTORIGIN)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACAMGHOLECHARTOVERVIEWTABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACAMGHOLECHARTPOINT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDCOMPLEXENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDVIEWARC)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDVIEWCIRCLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDVIEWELLIPSE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDVIEWLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACIDVIEWSPLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMBALLOON)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMDATUMID)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMDATUMTARGET)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMFCFRAME)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMFEATID)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMJOINT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMPARTLIST)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMPARTREF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMSURFSYM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMTAPERSYM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACMWELDSYM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_COGO_POINT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GRAPH_PROFILE_NETWORK_PART)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_INTERFERENCE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_INTERFERENCE_CHECK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_NETWORK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_NETWORK_BASE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_NETWORK_PART)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_NETWORK_PART_CONNECTOR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PART_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PART_SECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PIPE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PIPE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PIPE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PIPE_SECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ROADWAYSTATE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SAMPLELINE_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_GRADEBREAK_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_MINOR_OFFSET_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_OFFSET_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_PIPE_NETWORK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_SEGMENT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SHEET)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SPANNING_PIPE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SPANNING_PIPE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_STRUCTURE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_STRUCTURE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_STRUCTURE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_STRUCTURE_SECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_DOOR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_POLYGON)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_WALL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_WINDOW)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ALIGNMENTPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTANNOTATIONLABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTDETAILSYM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTDETAILSYMLABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTEDGESYM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTNOTE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTSECTIONSYM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTSECTIONSYMLABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ARCALIGNEDTEXT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (BASEPOINTPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (DETAILBOUNDARY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (EXTRUDEDSURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (FLIPGRIPENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (FLIPPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (GEOPOSITIONMARKER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (HELIX)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LARGE_RADIAL_DIMENSION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LAYOUTPRINTCONFIG)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LINEARGRIPENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LINEARPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (LOFTEDSURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (MPOLYGON)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (NAVISWORKSMODEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (NURBSURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (PLANESURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (POINTCLOUD)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (POINTCLOUDEX)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (POINTPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (POLARGRIPENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (REVOLVEDSURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ROTATIONGRIPENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ROTATIONPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (RTEXT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (SECTIONLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (STDPART2D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (SURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (SWEPTSURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (VIEWREPBLOCKREFERENCE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (VIEWREPIMAGE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (VISIBILITYGRIPENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (VISIBILITYPARAMETERENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (XYGRIPENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (XYPARAMETERENTITY)
#  ifdef DEBUG_CLASSES
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACDMVIEWGEOM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACDMVWEDARC)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACDMVWEDCIRC)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACDMVWEDELLIPSE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACDMVWEDLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ACDMVWEDSPLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_BLOCK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CONNECTOR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_COINCIDENT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_CONCENTRIC)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_EQUAL_DISTANCE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_EQUAL_RADIUS)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_MIDPOINT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_NORMAL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_PARALLEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_PERPENDICULAR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_SYMMETRIC)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_CON_TANGENT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_ANGLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_DIAMETER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_DISTANCE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_LENGTH)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_MAJOR_RADIUS)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_MINOR_RADIUS)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_DIM_RADIUS)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_GEOMETRY_CIRCARC2D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_GEOMETRY_ELLIPARC2D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_GEOMETRY_LINE2D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_GEOMETRY_POINT2D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_LAYOUTDATA)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_ADD)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_CUTPLANE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_EXTRUSION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_PATH)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_SUBTRACT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_MODIFIER_TRANSITION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_PROFILE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_WORKPLANE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECCU_COL_WORKPLANE_REF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_CANT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_CURVE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_DESIGNSPEED_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_GEOMPOINT_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_INDEXED_PI_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_MINOR_STATION_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_PI_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_PI_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_SPIRAL_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_STAEQU_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_STATION_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_TANGENT_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ALIGNMENT_VAGEOMPOINT_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_APPURTENANCE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_APPURTENANCE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_APPURTENANCE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ASSEMBLY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_AUTO_CORRIDOR_FEATURE_LINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_AUTO_FEATURE_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_AUTO_FEATURE_LINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_BUILDINGSITE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CANT_BAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CANT_DIAGRAM_VIEW)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CATCHMENT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CATCHMENTAREA_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CIVILBASESTATE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_COGO_BAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CONTOUR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CORRIDOR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CROSSING__PIPE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CSVGRID)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_CURVE_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_DISTANCE_BAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_ENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FEATURE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FEATURE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FEATURE_LINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FITTING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FITTING_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FITTING_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_FLOWPATH_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GENERAL_NOTE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GENERAL_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GEO)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GEO_AEC)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GRADING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GRAPH)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GRAPH_PROFILE_PRESSURE_PART)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GRAPH_SECTION_VIEW)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_GRID_SURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_HORIZONTALGEOMETRYBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_INTERSECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_INTERSECTION_BASE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_INTERSECTION_LOCATION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_LEGEND_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_LINE_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_MASSHAULLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_MASS_HAUL_VIEW)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_MATCHLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_MATCHLINE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_OFFSET_ELEVATION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PARCEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PARCEL_FACE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PARCEL_SEGMENT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PARCEL_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PARCEL_SEGMENT_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PARCEL_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PIPENETWORKBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PIPE_STRUCTURE_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PLANPROD)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_POINT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_POINT_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_POINT_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PPRESSURENETWORKBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSUREPART_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSUREPIPE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSUREPIPES_NETWORK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSUREPIPE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSURE_PART)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSURE_PART_SECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSURE_PART_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSURE_PIPE_PROFILE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PRESSURE_PIPE_SECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILEBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILEDATABAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILEPROJECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILE_CROSSING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILE_CROSSING_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILE_PROJECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILE_VIEW)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_PROFILE_VIEW_DEPTH_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_RUNTIMESTATE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SAMPLE_LINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SAMPLE_LINE_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTIONALDTABAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTIONBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTIONDATABAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTIONSEGMENTBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_CORRIDOR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_CROSSING_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_PRESSUREPIPE_NETWORK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_PROJECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_PROJECTION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_VIEW_DEPTH_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SPEED_BAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_STATION_ELEVATION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_STATION_OFFSET_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SUBASSEMBLY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SUPERELEVATIONBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SUPERELEVATION_DIAGRAM_VIEW)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SURFACE_CONTOUR_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SURFACE_ELEVATION_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SURFACE_SLOPE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SURVERY_FIGURE_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SVFIGURE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SVFIGURE_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_SVNETWORK)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_TIN_SURFACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_LABELING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_LINE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_MINOR_STATION_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_PVI_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VALIGNMENT_STATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VERTICALGEOMETRYBAND_LABELGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VIEWFRAME)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECC_VIEWFRAME_LABEL_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AECS_MEMBER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_2D_SECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_AREA)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_AREAGROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_BDG_ELEVLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_BDG_SECTION)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_BDG_SECTIONLINE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_BLOCK_REF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CAMERA)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CEILING_GRID)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CELL_LAYOUT_TOOL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CLIP_VOLUME)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CLIP_VOLUME_RESULT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_COLUMN_GRID)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CURTAIN_WALL_LAYOUT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_CURTAIN_WALL_UNIT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_DIMENSION_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_DISPLAYTHEME)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_ENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_ENT_REF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_GEO)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_GRID_ASSEMBLY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_LAYOUT_CURVE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_LAYOUT_GRID2D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_LAYOUT_GRID3D)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_LAYOUT_TOOL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_MASKBLOCK_REF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_MASS_ELEM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_MASS_GROUP)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_MVBLOCK_REF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_OPENFILLER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_OPENING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_OPENINGBASE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_POINT)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_RAILING)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_ROOF)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_ROOFSLAB)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_SCHEDULE_TABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_SLAB)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_SLABBASE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_SLICE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_SPACE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_SPACE_BOUNDARY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_STAIR)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_VOLUME_LAYOUT_TOOL)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_WINDOW_ASSEMBLY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AEC_ZONE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMDTACMWBLOCKBOMENTITY)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMGCAMSYMDIAGRAM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMGCAMSYMFLATCAM)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMGCAMSYMFOLLOWER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (AMGCAMSYMTABLE)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ASSOCEXTERNALPERSSUBENTIDHOLDER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER)
CAST_DWG_OBJECT_TO_ENTITY_BYNAME (GEOMAPIMAGE)
#  endif

// clang-format: on
/*******************************************************************
 *     Functions created from macro to cast dwg object to object     *
 *                 Usage :- dwg_object_to_OBJECT(),                  *
 *            where OBJECT can be LAYER or BLOCK_HEADER              *
 ********************************************************************/
/**
 * \fn Dwg_Object_OBJECT *dwg_object_to_OBJECT(Dwg_Object *obj)
 * cast a Dwg_Object to Object
 */
// clang-format: off
CAST_DWG_OBJECT_TO_OBJECT (ACSH_BOOLEAN_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_BOX_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_CONE_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_CYLINDER_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_EXTRUSION_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_FILLET_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_HISTORY_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_SPHERE_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_TORUS_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_WEDGE_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ALDIMOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (APPID)
CAST_DWG_OBJECT_TO_OBJECT (APPID_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (ASSOC2DCONSTRAINTGROUP)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCACTION)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCDEPENDENCY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCDIMDEPENDENCYBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCGEOMDEPENDENCY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCNETWORK)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVALUEDEPENDENCY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVARIABLE)
CAST_DWG_OBJECT_TO_OBJECT (BLKREFOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKALIGNMENTGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKALIGNMENTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKBASEPOINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKFLIPACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKFLIPGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKFLIPPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKGRIPLOCATIONCOMPONENT)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKHORIZONTALCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKLINEARGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKLOOKUPGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKMOVEACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPARAMDEPENDENCYBODY)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKREPRESENTATION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKROTATEACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKROTATIONGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKSCALEACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKVERTICALCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKVISIBILITYGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCK_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (BLOCK_HEADER)
CAST_DWG_OBJECT_TO_OBJECT (CELLSTYLEMAP)
CAST_DWG_OBJECT_TO_OBJECT (DATATABLE)
CAST_DWG_OBJECT_TO_OBJECT (DETAILVIEWSTYLE)
CAST_DWG_OBJECT_TO_OBJECT (DICTIONARY)
CAST_DWG_OBJECT_TO_OBJECT (DICTIONARYVAR)
CAST_DWG_OBJECT_TO_OBJECT (DICTIONARYWDFLT)
CAST_DWG_OBJECT_TO_OBJECT (DIMASSOC)
CAST_DWG_OBJECT_TO_OBJECT (DIMSTYLE)
CAST_DWG_OBJECT_TO_OBJECT (DIMSTYLE_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (DUMMY)
CAST_DWG_OBJECT_TO_OBJECT (DYNAMICBLOCKPURGEPREVENTER)
CAST_DWG_OBJECT_TO_OBJECT (EVALUATION_GRAPH)
CAST_DWG_OBJECT_TO_OBJECT (FIELD)
CAST_DWG_OBJECT_TO_OBJECT (FIELDLIST)
CAST_DWG_OBJECT_TO_OBJECT (GEODATA)
CAST_DWG_OBJECT_TO_OBJECT (GROUP)
CAST_DWG_OBJECT_TO_OBJECT (IDBUFFER)
CAST_DWG_OBJECT_TO_OBJECT (IMAGEDEF)
CAST_DWG_OBJECT_TO_OBJECT (IMAGEDEF_REACTOR)
CAST_DWG_OBJECT_TO_OBJECT (INDEX)
CAST_DWG_OBJECT_TO_OBJECT (LAYER)
CAST_DWG_OBJECT_TO_OBJECT (LAYER_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (LAYER_FILTER)
CAST_DWG_OBJECT_TO_OBJECT (LAYER_INDEX)
CAST_DWG_OBJECT_TO_OBJECT (LAYOUT)
CAST_DWG_OBJECT_TO_OBJECT (LEADEROBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (LONG_TRANSACTION)
CAST_DWG_OBJECT_TO_OBJECT (LTYPE)
CAST_DWG_OBJECT_TO_OBJECT (LTYPE_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (MATERIAL)
CAST_DWG_OBJECT_TO_OBJECT (MENTALRAYRENDERSETTINGS)
CAST_DWG_OBJECT_TO_OBJECT (MLEADERSTYLE)
CAST_DWG_OBJECT_TO_OBJECT (MLINESTYLE)
CAST_DWG_OBJECT_TO_OBJECT (MTEXTOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (PERSUBENTMGR)
CAST_DWG_OBJECT_TO_OBJECT (PLACEHOLDER)
CAST_DWG_OBJECT_TO_OBJECT (PLOTSETTINGS)
CAST_DWG_OBJECT_TO_OBJECT (RAPIDRTRENDERSETTINGS)
CAST_DWG_OBJECT_TO_OBJECT (RASTERVARIABLES)
CAST_DWG_OBJECT_TO_OBJECT (RENDERENVIRONMENT)
CAST_DWG_OBJECT_TO_OBJECT (RENDERGLOBAL)
CAST_DWG_OBJECT_TO_OBJECT (SCALE)
CAST_DWG_OBJECT_TO_OBJECT (SECTIONVIEWSTYLE)
CAST_DWG_OBJECT_TO_OBJECT (SECTION_MANAGER)
CAST_DWG_OBJECT_TO_OBJECT (SKYLIGHT_BACKGROUND)
CAST_DWG_OBJECT_TO_OBJECT (SORTENTSTABLE)
CAST_DWG_OBJECT_TO_OBJECT (SPATIAL_FILTER)
CAST_DWG_OBJECT_TO_OBJECT (STYLE)
CAST_DWG_OBJECT_TO_OBJECT (STYLE_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (SUN)
CAST_DWG_OBJECT_TO_OBJECT (SYMODELSPACEVIEWSELSET)
CAST_DWG_OBJECT_TO_OBJECT (TABLEGEOMETRY)
CAST_DWG_OBJECT_TO_OBJECT (TABLESTYLE)
CAST_DWG_OBJECT_TO_OBJECT (TEXTOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (UCS)
CAST_DWG_OBJECT_TO_OBJECT (UCS_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (UNKNOWN_OBJ)
CAST_DWG_OBJECT_TO_OBJECT (VBA_PROJECT)
CAST_DWG_OBJECT_TO_OBJECT (VIEW)
CAST_DWG_OBJECT_TO_OBJECT (VIEW_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (VISUALSTYLE)
CAST_DWG_OBJECT_TO_OBJECT (VPORT)
CAST_DWG_OBJECT_TO_OBJECT (VPORT_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (VX_CONTROL)
CAST_DWG_OBJECT_TO_OBJECT (VX_TABLE_RECORD)
CAST_DWG_OBJECT_TO_OBJECT (WIPEOUTVARIABLES)
CAST_DWG_OBJECT_TO_OBJECT (XRECORD)
CAST_DWG_OBJECT_TO_OBJECT (PDFDEFINITION)
CAST_DWG_OBJECT_TO_OBJECT (DGNDEFINITION)
CAST_DWG_OBJECT_TO_OBJECT (DWFDEFINITION)
/* unstable */
CAST_DWG_OBJECT_TO_OBJECT (ACAMCOMP)
CAST_DWG_OBJECT_TO_OBJECT (ACAMCOMPDEF)
CAST_DWG_OBJECT_TO_OBJECT (ACAMCOMPDEFMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACAMCONTEXT)
CAST_DWG_OBJECT_TO_OBJECT (ACAMCONTEXTMODELER)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGDIMSTD)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGFILTERDAT)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGFILTEREDHOLECHART)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGHOLECHARTSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGLAYSTD)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGRCOMPDEF)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGTITLESTD)
CAST_DWG_OBJECT_TO_OBJECT (ACAMPROJECT)
CAST_DWG_OBJECT_TO_OBJECT (ACAMSHAFTCOMPDEF)
CAST_DWG_OBJECT_TO_OBJECT (ACAMSTDPCOMPDEF)
CAST_DWG_OBJECT_TO_OBJECT (ACCMCONTEXT)
CAST_DWG_OBJECT_TO_OBJECT (ACDBCIRCARCRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBCYLINDERRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBDATTGTRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBDIMENSIONRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBELLIPSERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBFCFRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBLINERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBNURBCURVERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBOPPOLYLINERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBPOINTRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBPOLYLINERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSOLCIRCARCRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSOLELLIPEDGERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSOLLINEDGRES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSOLPLANERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSOLSPLINEEDGERES)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSTDPARTRES_ARC)
CAST_DWG_OBJECT_TO_OBJECT (ACDBSTDPARTRES_LINE)
CAST_DWG_OBJECT_TO_OBJECT (ACDMBODYINSTANCEDATA)
CAST_DWG_OBJECT_TO_OBJECT (ACDMDISPLAYATTRIBS)
CAST_DWG_OBJECT_TO_OBJECT (ACDMPARTVIEWDATA)
CAST_DWG_OBJECT_TO_OBJECT (ACGREFACADMASTER)
CAST_DWG_OBJECT_TO_OBJECT (ACGREFMASTER)
CAST_DWG_OBJECT_TO_OBJECT (ACIDINTERNALVERSION)
CAST_DWG_OBJECT_TO_OBJECT (ACIDMAPPINGS)
CAST_DWG_OBJECT_TO_OBJECT (ACIDOBJECTTONOTIFY)
CAST_DWG_OBJECT_TO_OBJECT (ACIDSTREAM)
CAST_DWG_OBJECT_TO_OBJECT (ACIDVERSION)
CAST_DWG_OBJECT_TO_OBJECT (ACIMDBLSTATICVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMINTSTATICVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMINTSYSVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMREALSYSVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMSTATICVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMSTRSTATICVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMSTRSYSVAR)
CAST_DWG_OBJECT_TO_OBJECT (ACIMSYSVARMAN)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMANOOTATIONVIEWSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMBOM)
CAST_DWG_OBJECT_TO_OBJECT (ACMBOMROW)
CAST_DWG_OBJECT_TO_OBJECT (ACMBOMROWSTRUCT)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMCENTERLINESTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATADICTIONARY)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATAENTRY)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATAENTRYBLOCK)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATAENTRYPART)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDBSI2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDCSN2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDDIN2008)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDISO2012)
CAST_DWG_OBJECT_TO_OBJECT (ACMDATUMSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDCUSTOM)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMDETAILSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMDIMBREAKPERSREACTOR)
CAST_DWG_OBJECT_TO_OBJECT (ACMECOMMANDHISTORY)
CAST_DWG_OBJECT_TO_OBJECT (ACMEDGRAPH)
CAST_DWG_OBJECT_TO_OBJECT (ACMEDGRNODE)
CAST_DWG_OBJECT_TO_OBJECT (ACMESCOPE)
CAST_DWG_OBJECT_TO_OBJECT (ACMESTATEMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDANSI82)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDBSI2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDCSN2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDDIN2008)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDGB2008)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDISO2004)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDISO2012)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMFCFSTANDARDJIS98)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDANSI82)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDBSI2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDCSN2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDDIN2008)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDDIN2012)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDGB2008)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDISO2004)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDISO2012)
CAST_DWG_OBJECT_TO_OBJECT (ACMJOINTSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMMARKSTAMPSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMNOTESTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDBSI2001)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDCSN2002)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDCUSTOM)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDGB1998)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDISO2001)
CAST_DWG_OBJECT_TO_OBJECT (ACMSECTIONSYMSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFSTANDARDGB2006)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDBSI2002)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDDIN2002)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDGOST2002)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDISO2002)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMSURFTEXTSTANDARDJIS2003)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMTHREADLINESTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDANSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDCSN)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDINGSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDSTANDARDDIN2014)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDSTANDARDISO2013)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDSTANDARDISO2019)
CAST_DWG_OBJECT_TO_OBJECT (ACMWELDSTANDARDJIS2016)
CAST_DWG_OBJECT_TO_OBJECT (ACRFATTGENMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACRFINSADJ)
CAST_DWG_OBJECT_TO_OBJECT (ACRFINSADJUSTERMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACRFMCADAPIATTHOLDER)
CAST_DWG_OBJECT_TO_OBJECT (ACRFOBJATTMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACRFVPORTINSADJ)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_BREP_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_CHAMFER_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_LOFT_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_PYRAMID_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_REVOLVE_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_SUBENT_COLOR_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_SUBENT_MATERIAL_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (ACSH_SWEEP_CLASS)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_2D_XREF_MGR)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_BASIC_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_BASIC_VIEW_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_COMPLEX_HIDE_SITUATION)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_COMP_VIEW_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_COMP_VIEW_INST)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_DETAIL_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_DETAIL_VIEW_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_HIDE_SITUATION)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_MAPPER_CACHE)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_MASTER_VIEW_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_MVD_DEP_MGR)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_OVERRIDE_FILTER)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_PROPS_OVERRIDE)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_SHAFT_HIDE_SITUATION)
CAST_DWG_OBJECT_TO_OBJECT (AC_AM_STDP_VIEW_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ALIGNMENT_DESIGN_CHECK_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ALIGNMENT_LABEL_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ALIGNMENT_LABEL_SET_EXT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ALIGNMENT_PARCEL_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ALIGNMENT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_APPURTENANCE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ASSEMBLY_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ASSOC_ACTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ASSOC_DEPENDENCY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ASSOC_DEPENDENCY_BODY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ASSOC_INTERSECTION_ACTION_BODY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_BUILDING_SITE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CANT_DIAGRAM_VIEW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CATCHMENT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CLASS_FOLDER_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CLASS_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CONTOURVIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CORRIDOR_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DBMARKER_STYLE_BLOCK_MAP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_FIXED_ARC_HLPT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_FIXED_PARABOLA_HLPT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_FLOAT_TANGENT_GRADELEN)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DICT_RECORD)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_CURVE_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_PI_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_APPURTENANCE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_APPURTENANCE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_APPURTENANCE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ASSEMBLY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_BUILDINGSITE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_BUILDINGUTIL_CONNECTOR)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CANT_DIAGRAM_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CATCHMENT_AREA)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CATCHMENT_AREA_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CORRIDOR)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CSVSTATIONSLIDER)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FACE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FEATURE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FEATURE_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FEATURE_LINE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FEATURE_LINE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FEATURE_LINE_PROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FEATURE_LINE_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FITTING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FITTING_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FITTING_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FITTING_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_FLOW_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GENERAL_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GRADING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GRAPH)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GRAPHPROFILE_NETWORKPART)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GRID_SURFACE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_GRID_SURFACE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_HYDRO_REGION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_INTERFERENCE_CHECK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_INTERFERENCE_PART)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_INTERFERENCE_PART_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_INTERSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_INTERSECTION_LOCATION_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_LEGEND_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_LOTLINE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_MASSHAULLINE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_MASS_HAUL_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_MATCHLINE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_MATCH_LINE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_MATERIAL_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_NETWORK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_NOTE_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_OFFSET_ELEV_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PARCEL_BOUNDARY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PARCEL_FACE_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PARCEL_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPE_SECTION_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PIPE_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_POINT_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_POINT_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_POINT_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSUREPIPENETWORK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PART_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PIPE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE_CROSSING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE_CROSSING_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE_PROJECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE_PROJECTION_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_REHAB_WARNING_MARKER)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_RIGHT_OF_WAY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SAMPLELINE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SAMPLE_LINE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SAMPLE_LINE_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_CORRIDOR)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_CROSSING_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_PIPENETWORK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_PROJECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_PROJECTION_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SHEET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SPANNING_PIPE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_STATION_ELEV_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_STRUCTURE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_STRUCTURE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_STRUCTURE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_STRUCTURE_PROFILE_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_STRUCTURE_SECTION_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SUBASSEMBLY)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SURFACE_ELEVATION_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SURFACE_SLOPE_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SVFIGURE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SVFIGURE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SVFIGURE_PROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SVFIGURE_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SVNETWORK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_TANGENT_INTERSECTION_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_TIN_SURFACE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_TIN_SURFACE_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VIEWFRAME_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_VIEW_FRAME)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ENTITYCIRCLEINFOS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ENTITYEXTENDPARAM)
CAST_DWG_OBJECT_TO_OBJECT (AECC_EXTERNAL_REFERENCE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_EXTERNAL_REFERENCE_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_EXTRAPOLATE_SURFACE_OP_OBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_FCCL_INFOS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_FEATURELINE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_FEATURE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_FITTING_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_FORMAT_MANAGER_OBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_GRADEVIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_GRADING_CRITERIA)
CAST_DWG_OBJECT_TO_OBJECT (AECC_GRADING_CRITERIA_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_GRADING_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_GRADING_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_IMPORT_STORM_SEWER_DEFAULTS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_INTERFERENCE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_INTERSECTION_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_RADIAL_LINE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_TEXT_ITERATOR_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_VECTOR_ARROW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LEGEND_TABLE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_MAPCHECK)
CAST_DWG_OBJECT_TO_OBJECT (AECC_MASS_HAUL_LINE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_MASS_HAUL_VIEW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_MATCHLINE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_MATERIAL_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NAME_TEMPLATES_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NAME_TEMPLATES_ROOT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_PART_CATALOG_DEF_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_PART_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_PART_FAMILY_ITEM)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_PART_LIST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_PART_RULES)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_RULE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NOTIFICATIONINFOS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_OBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PARCEL_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PARCEL_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PART_PROPERTY_MAPPINGS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PART_SIZE_FILTER)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PIPE_RULES)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PIPE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PIPE_STYLE_BASE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PIPE_STYLE_EXTENSION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINTCLOUD_DATA_IMPL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINTCLOUD_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINTVIEW)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_DESCRIPTION_KEY2)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_DESCRIPTION_KEY_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_DESCRIPTION_KEY_SET_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_GROUP_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_PG)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PRESSURE_PART_LIST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PRESSURE_PIPE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILESECTIONENTITY_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_DESIGN_CHECK_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_LABEL_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_BAND_STYLE_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_CANT_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_DATA_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_QUANTITY_TAKEOFF_CRITERIA)
CAST_DWG_OBJECT_TO_OBJECT (AECC_QUERY_STATEMENT)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REGION_PERSISTENT_REACTOR)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ROADWAYLINK_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ROADWAYMARKER_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ROADWAYSHAPE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ROADWAY_STYLE_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ROOT_SETTINGS_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SAMPLE_LINE_GROUP_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SAMPLE_LINE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_LABEL_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_VIEW_BAND_STYLE_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_VIEW_DATA_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_VIEW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SETTINGS_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SHEET_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SLOPE_PATTERN_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_STATION_FORMAT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_STRUCTURE_RULES)
CAST_DWG_OBJECT_TO_OBJECT (AECC_STUCTURE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SURFACE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SVFIGURE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SVNETWORK_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_TABLE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_TAG_MANAGER)
CAST_DWG_OBJECT_TO_OBJECT (AECC_TREE_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_TREE_NODE_CLONE_HELPER)
CAST_DWG_OBJECT_TO_OBJECT (AECC_USED_PROPERTYSET_PATH_HOST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_VALIGNMENT_STYLE_EXTENSION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_VIEWPORT_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_VIEW_FRAME_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_XTREE_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_PROPS_MEMBER)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_PROPS_MEMBER_LOGICAL)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN_SKETCH)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_PROPS_MEMBER_PROJECTED)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DESIGN)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DETAIL)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_LOGICAL)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DESIGN)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DETAIL)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DESIGN)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DETAIL)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_PLAN_SKETCH)
CAST_DWG_OBJECT_TO_OBJECT (AECS_MEMBER_NODE_SHAPE)
CAST_DWG_OBJECT_TO_OBJECT (AECS_MEMBER_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_2DSECTION_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBAREAGROUPSTYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBAREAPROPOSALNAMES)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBAREASTYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPAREA100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPAREA50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPAREAGROUP100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPAREAGROUP50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPDOORXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPMASSELEMXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPMEMBERXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPROOFPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPROOFPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPROOFSLABXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPROOFXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSLABPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSLABPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSLABXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSPACEPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSPACEPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPSPACEXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPWALLPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPWALLPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPWINDOWXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPZONE100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBDISPREPZONE50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBZONEDEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBZONESTYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_OPENINGBASE_TO_WALL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_CLASSIFICATION_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_CLASSIFICATION_SYSTEM_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_CLEANUP_GROUP_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_CURTAIN_WALL_LAYOUT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_CURTAIN_WALL_UNIT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_CVSECTIONVIEW)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DC_CONTENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DIM_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPLAYTHEME_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPMASSGROUPXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPRAILINGXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPSTAIRXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPWALLXSECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSMASSELEMPLANCOMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSMASSGROUPPLANCOMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSOPENINGPLANCOMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSOPENINGPLANCOMMONHATCHED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSOPENINGSILLPLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSXSECTIONCOMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPROPSXSECTIONWALL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_2D_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_AREA)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_AREAGROUP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_AREA_DECOMPOSED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_CAMERA)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME_RESULT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DIM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DISPLAYTHEME)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR_NOMINAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_ENT_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_LAYOUT_CURVE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID2D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID3D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_MASKBLOCK)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_MASS_ELEM_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_MASS_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_MATERIAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_OPENING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_POLYGON_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_POLYGON_TRUECOLOUR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_RAILING_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_RAILING_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_ROOF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_ROOFSLAB)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_ROOFSLAB_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SCHEDULE_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SLAB)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SLAB_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SLICE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SPACE_BOUNDARY)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SPACE_DECOMPOSED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SPACE_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_SPACE_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_STAIR_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_STAIR_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WALL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WALL_GRAPH)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WALL_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WALL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WALL_SCHEM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WINDOW)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WINDOW_NOMINAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_WINDOW_SILL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_ZONE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_2D_SECTION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR_ENT_TO_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ANCHOR_TAG_TO_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_AREA)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_AREAGROUP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_AREA_DECOMPOSED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_SECTION_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_BDG_SECTION_SUBDIV)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CAMERA)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CEILING_GRID)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CEILING_GRID_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CEILING_GRID_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CLIP_VOLUME_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CLIP_VOLUME_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COLUMN_GRID)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COLUMN_GRID_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COLUMN_GRID_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CONFIG)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DISPLAYTHEME)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_ELEV)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_NOMINAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_PLAN_HEKTO)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_EDITINPLACEPROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ENT_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_LAYOUT_CURVE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_LAYOUT_GRID2D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_LAYOUT_GRID3D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASKBLOCK_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASKBLOCK_REF_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_ELEM_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_ELEM_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_ELEM_SCHEM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_GROUP_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_GROUP_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_GROUP_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MATERIAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MVBLOCK_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MVBLOCK_REF_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MVBLOCK_REF_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_OPENING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_OPENING_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_POLYGON_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_POLYGON_TRUECOLOUR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_RAILING_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_RAILING_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_RAILING_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_RAILING_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOFSLAB_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOFSLAB_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOF_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOF_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOF_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SCHEDULE_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SET)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SLAB_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SLAB_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SLICE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_SCHEM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_DECOMPOSED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_VOLUME)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_PLAN_OVERLAPPING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WALL_GRAPH)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WALL_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WALL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WALL_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WALL_SCHEM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_ELEV)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_NOMINAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_RCP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_SILL_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ZONE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_COMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DOOR_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ENDCAP_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_FRAME_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_LAYERKEY_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_LIST_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_LIST_ITEM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_MASKBLOCK_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_MASS_ELEM_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_MATERIAL_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_MVBLOCK_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_OBJECT_GEOMETRY_VERSION_CONTAINER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_POLYGON_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_PROFILE_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_PROPERTY_SET_DEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_RAILING_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ROOFSLABEDGE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ROOFSLAB_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_SCHEDULE_DATA_FORMAT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_SCHEDULE_TABLE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_SLABEDGE_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_SLAB_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_SPACE_STYLES)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STAIR_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STAIR_WINDER_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STAIR_WINDER_TYPE_BALANCED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STAIR_WINDER_TYPE_MANUAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STAIR_WINDER_TYPE_SINGLE_POINT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STDSIZE_OPENINGS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_TEXT_NOTE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS_ARCHBASE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS_DWG_SETUP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS_MUNICH)
CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS_STRUCTUREBASE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_WALLMOD_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_WALL_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_WINDOW_ASSEMBLY_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_WINDOW_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AMCONTEXTMGR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGELIBOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDDIN)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDDIN13715)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDGOST13715)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDISO)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDISO13715)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGESTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (AMDTFCFLIBOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AMDTFORMULAUPDATEDISPATCHER)
CAST_DWG_OBJECT_TO_OBJECT (AMDTGROUPOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AMDTINTERNALREACTOR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTITEMFILTER)
CAST_DWG_OBJECT_TO_OBJECT (AMDTITEMFILTERBALLOONEDONLY)
CAST_DWG_OBJECT_TO_OBJECT (AMDTITEMFILTERCUSTOM)
CAST_DWG_OBJECT_TO_OBJECT (AMDTITEMFILTERPARTS)
CAST_DWG_OBJECT_TO_OBJECT (AMDTITEMFILTERSTDPARTS)
CAST_DWG_OBJECT_TO_OBJECT (AMDTJOINTLIBOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AMDTNAMEDATTR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTNOTETEMPLATEDB)
CAST_DWG_OBJECT_TO_OBJECT (AMDTRANGEFLTR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTSHEETFLTR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTSURFTEXTLIBOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AMDTSYSATTR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTVIEWFLTR)
CAST_DWG_OBJECT_TO_OBJECT (AMDTWELDINGLIBOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AMGOBJPROPCFG)
CAST_DWG_OBJECT_TO_OBJECT (AMGSETTINGSOBJ)
CAST_DWG_OBJECT_TO_OBJECT (AMIMASTER)
CAST_DWG_OBJECT_TO_OBJECT (AM_BASE_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AM_BASE_VIEW_ORIENT)
CAST_DWG_OBJECT_TO_OBJECT (AM_CLDFLTS)
CAST_DWG_OBJECT_TO_OBJECT (AM_DRAWING_MGR)
CAST_DWG_OBJECT_TO_OBJECT (AM_DWGMGR_NAME)
CAST_DWG_OBJECT_TO_OBJECT (AM_DWG_DOCUMENT)
CAST_DWG_OBJECT_TO_OBJECT (AM_DWG_SHEET)
CAST_DWG_OBJECT_TO_OBJECT (AM_DWG_VIEWPORT)
CAST_DWG_OBJECT_TO_OBJECT (AM_GREF_AXIS)
CAST_DWG_OBJECT_TO_OBJECT (AM_GREF_PLANE)
CAST_DWG_OBJECT_TO_OBJECT (AM_ORTHO_VIEW)
CAST_DWG_OBJECT_TO_OBJECT (AM_ORTHO_VIEW_ORIENT)
CAST_DWG_OBJECT_TO_OBJECT (AM_VIEWDIMDIAMETER)
CAST_DWG_OBJECT_TO_OBJECT (AM_VIEWDIMLINEAR)
CAST_DWG_OBJECT_TO_OBJECT (AM_VIEWDIMPARMAP)
CAST_DWG_OBJECT_TO_OBJECT (AM_VIEW_DISPLAY)
CAST_DWG_OBJECT_TO_OBJECT (AM_VIEW_SELECT_FILTER)
CAST_DWG_OBJECT_TO_OBJECT (AM_VWNOTEADAPTER)
CAST_DWG_OBJECT_TO_OBJECT (ANGDIMOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (ANNOTSCALEOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (ASSOC3POINTANGULARDIMACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCALIGNEDDIMACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCARRAYACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCASMBODYACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCBLENDSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCBOOLOPERACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCCLONEANDPOSITIONENTITYACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCCOMPOUNDACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCCOORDSYSTEMACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCEDGEACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCEXTENDSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCEXTRUDEDSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCFACEACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCFILLETSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCINVENTORPERSSUBENTIDMANAGER)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCLOFTEDSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCMLEADERACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCNETWORKSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCOBJECTACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCOFFSETSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCORDINATEDIMACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCOSNAPPOINTREFACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPATCHSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPATHACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPERSSUBENTMANAGER)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPLANESURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPOINTREFACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPOSITIONENTITYACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCRESTOREENTITYSTATEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCREVOLVEDSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCROTATEDDIMACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCSWEPTSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCTRIMMINGBODYACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCTRIMMINGPATHACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCTRIMSURFACEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVERTEXACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWBORDERACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWLABELACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWREPACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWREPACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWREPHATCHACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWREPHATCHMANAGER)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWSTYLEACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCVIEWSYMBOLACTIONPARAM)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKALIGNEDCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKANGULARCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKARRAYACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKDIAMETRICCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKLINEARCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKLINEARPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKLOOKUPACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKLOOKUPPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPOINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPOLARGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPOLARPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPOLARSTRETCHACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPROPERTIESTABLE)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKPROPERTIESTABLEGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKRADIALCONSTRAINTPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKROTATIONPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKSTRETCHACTION)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKUSERPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKVISIBILITYPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKXYGRIP)
CAST_DWG_OBJECT_TO_OBJECT (BLOCKXYPARAMETER)
CAST_DWG_OBJECT_TO_OBJECT (BREAKDATA)
CAST_DWG_OBJECT_TO_OBJECT (BREAKPOINTREF)
CAST_DWG_OBJECT_TO_OBJECT (CAMSSTRUCTBTNSTATE)
CAST_DWG_OBJECT_TO_OBJECT (CENTERLINEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (CENTERMARKACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (CSACDOCUMENTOPTIONS)
CAST_DWG_OBJECT_TO_OBJECT (CURVEPATH)
CAST_DWG_OBJECT_TO_OBJECT (DATALINK)
CAST_DWG_OBJECT_TO_OBJECT (DBCOLOR)
CAST_DWG_OBJECT_TO_OBJECT (DMDIMOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (DYNAMICBLOCKPROXYNODE)
CAST_DWG_OBJECT_TO_OBJECT (FCFOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (FUSIONBULLETIN)
CAST_DWG_OBJECT_TO_OBJECT (GEOMAPDEF)
CAST_DWG_OBJECT_TO_OBJECT (GRADIENT_BACKGROUND)
CAST_DWG_OBJECT_TO_OBJECT (GROUND_PLANE_BACKGROUND)
CAST_DWG_OBJECT_TO_OBJECT (IBL_BACKGROUND)
CAST_DWG_OBJECT_TO_OBJECT (IDWSTREAM)
CAST_DWG_OBJECT_TO_OBJECT (IDWVERSION)
CAST_DWG_OBJECT_TO_OBJECT (IMAGE_BACKGROUND)
CAST_DWG_OBJECT_TO_OBJECT (IM_STATIC_MAN)
CAST_DWG_OBJECT_TO_OBJECT (LIGHTLIST)
CAST_DWG_OBJECT_TO_OBJECT (LSCOMPOUNDCOMPONENT)
CAST_DWG_OBJECT_TO_OBJECT (LSDEFINITION)
CAST_DWG_OBJECT_TO_OBJECT (LSINTERNALCOMPONENT)
CAST_DWG_OBJECT_TO_OBJECT (LSPOINTCOMPONENT)
CAST_DWG_OBJECT_TO_OBJECT (LSSTROKEPATTERNCOMPONENT)
CAST_DWG_OBJECT_TO_OBJECT (LSSYMBOLCOMPONENT)
CAST_DWG_OBJECT_TO_OBJECT (MLEADEROBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (MOTIONPATH)
CAST_DWG_OBJECT_TO_OBJECT (MTEXTATTRIBUTEOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (NAVISWORKSMODELDEF)
CAST_DWG_OBJECT_TO_OBJECT (NEWSTDPARTPARLIST)
CAST_DWG_OBJECT_TO_OBJECT (NOTETEMPLATEDATA)
CAST_DWG_OBJECT_TO_OBJECT (OBJECT_PTR)
CAST_DWG_OBJECT_TO_OBJECT (ORDDIMOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (PARTIAL_VIEWING_INDEX)
CAST_DWG_OBJECT_TO_OBJECT (POINTCLOUDCOLORMAP)
CAST_DWG_OBJECT_TO_OBJECT (POINTCLOUDDEF)
CAST_DWG_OBJECT_TO_OBJECT (POINTCLOUDDEFEX)
CAST_DWG_OBJECT_TO_OBJECT (POINTCLOUDDEF_REACTOR)
CAST_DWG_OBJECT_TO_OBJECT (POINTCLOUDDEF_REACTOR_EX)
CAST_DWG_OBJECT_TO_OBJECT (POINTPATH)
CAST_DWG_OBJECT_TO_OBJECT (PROXY_OBJECT)
CAST_DWG_OBJECT_TO_OBJECT (RADIMLGOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (RADIMOBJECTCONTEXTDATA)
CAST_DWG_OBJECT_TO_OBJECT (REDIRECTIONSSTREAM)
CAST_DWG_OBJECT_TO_OBJECT (REFERENCEDATA)
CAST_DWG_OBJECT_TO_OBJECT (RENDERENTRY)
CAST_DWG_OBJECT_TO_OBJECT (RENDERSETTINGS)
CAST_DWG_OBJECT_TO_OBJECT (SECTION_SETTINGS)
CAST_DWG_OBJECT_TO_OBJECT (SOLID_BACKGROUND)
CAST_DWG_OBJECT_TO_OBJECT (SPATIAL_INDEX)
CAST_DWG_OBJECT_TO_OBJECT (SYNERGYBULLETIN)
CAST_DWG_OBJECT_TO_OBJECT (SYNERGYMAPPINGS)
CAST_DWG_OBJECT_TO_OBJECT (SYSTEM_VAR_BASE)
CAST_DWG_OBJECT_TO_OBJECT (TABLECONTENT)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPCUTDEFINITION)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPDETAILDEFINITION)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPFUSIONSOURCE)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPINVENTORSOURCE)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPMODELPLANEDEF)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPMODELSPACESOURCE)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPORIENTATION)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPORIENTATIONDEF)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPPROJECTIONDEF)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPSECTIONDEFINITION)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPSOURCE)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPSOURCEMGR)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREPSTANDARD)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCARRAYMODIFYPARAMETERS)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCARRAYPATHPARAMETERS)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCARRAYPOLARPARAMETERS)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCARRAYRECTANGULARPARAMETERS)
#  ifdef DEBUG_CLASSES
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDBSI)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDGB)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (ACAMGBOMSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACDBRESOBJECT)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTANDARDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMIDSTDJIS)
CAST_DWG_OBJECT_TO_OBJECT (ACMPARAMPROPMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACMPPTEMPLATEMGR)
CAST_DWG_OBJECT_TO_OBJECT (ACMPPVIEWDATAFILER)
CAST_DWG_OBJECT_TO_OBJECT (ACMTAPERSTANDARDGOST)
CAST_DWG_OBJECT_TO_OBJECT (AECCU_COL_PROFILE_REL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_ANNOTATION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_BAND_STYLE_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_BUILDINGELEMENTCOL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CIVIL_VIEWPORT_CONFIG)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CONTOUR_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_CSV_VIEWPORT_CONFIG)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_CFDBDATA)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_CFDB_BOUNDED_VOL_SURFACE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_CFDB_VOLUME_SET)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DB_CFDB_VOLUME_SURFACE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_ALIGNMENT_PI_LABELING)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_CURVE_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_LINE_TABLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_PRESSURE_PART_CSV)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_REHAB_NOTE_LABEL)
CAST_DWG_OBJECT_TO_OBJECT (AECC_DISP_REP_SURFACE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_GRAPH_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_INTERNAL_POINTS_API)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_BLOCK_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_COLLECTOR_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_TEXT_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LABEL_TICK_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_LOCAL_COORDINATE_SYSTEM)
CAST_DWG_OBJECT_TO_OBJECT (AECC_MARKER_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_PIPE_RUNS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_NETWORK_TRUESECTION)
CAST_DWG_OBJECT_TO_OBJECT (AECC_POINTCLOUD_DATA)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_COGO_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_PROFILE_VIEW_SPEED_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REFERENCED_ITEM_HOST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REFERENCED_STYLE_CACHE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REFERENCED_STYLE_INFO_HOST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REFERENCED_STYLE_INFO_INDEX)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REFERENCED_TEMPLATE_HOST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_REFERENCED_TEMPLATE_RECORD_LIST)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SECTION_VIEW_BAND_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_STR_CATCHMENT_AREA_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECC_STR_CATCHMENT_AREA_GROUPS)
CAST_DWG_OBJECT_TO_OBJECT (AECC_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_SUBASSEMBLY_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_USER_DEFINED_ATTRIBUTE)
CAST_DWG_OBJECT_TO_OBJECT (AECC_VIEWPORT_CONFIG)
CAST_DWG_OBJECT_TO_OBJECT (AECMX_DB_DISP_REP_DIM_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_MODEL)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_PLAN)
CAST_DWG_OBJECT_TO_OBJECT (AECS_DISP_REP_MEMBER_PROJECTED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBAREAGROUPDEF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECDBAREAMODIFIER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN100)
CAST_DWG_OBJECT_TO_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN50)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHORTOREFFREETRANS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHORTOREFFREETRANSOPENING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_BUB_TO_COLGRID)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_CURVE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_CELL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_SPACEBOUNDARY)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_STAIR_LANDING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_ENT_TO_WALL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_EXTENDED_TAG_TO_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_FREE_RAILING_TO_STAIR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_LEAD_ENT_TO_NODE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_MVB_TO_UCS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_POINT_TO_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_RAILING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_RAILING_TO_STAIR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_TAG_TO_ENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_TO_N_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_TO_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_ANCHOR_WINASSEMBLY_TO_WALL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_BLOCK_REF_PATH)
CAST_DWG_OBJECT_TO_OBJECT (AEC_BLOCK_REF_PATH_DICT_REC)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DICT_RECORD)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DIMGROUP_OVERRIDE_CONTAINER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_GER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_OPENINGBASE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_PROPS_PROFILEBASED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CLIP_VOLUME)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_BLOCK)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CIRCARC2D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONCOINCIDENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONCONCENTRIC)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONEQUALDISTANCE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONEQUALRADIUS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONMIDPOINT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONNECTOR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONNORMAL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONPARALLEL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONPERPENDICULAR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONSYMMETRIC)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_CONTANGENT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_DIMANGLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_DIMDIAMETER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_DIMDISTANCE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_DIMLENGTH)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_DIMMAJORRADIUS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_DIMMINORRADIUS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_ELLIPARC2D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_LAYOUTDATA)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_LINE2D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_ADD)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_CUTPLANE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_EXTRUSION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_PATH)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_SUBTRACT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_TRANSITION)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_POINT2D)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_PROFILE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_WORKPLANE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_WORKPLANE_REF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DCM_DIMRADIUS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_DOOR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_GRID_ASSEMBLY)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_ELEM)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_MASS_GROUP)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_OPENINGBASE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_POLYGON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_PROFILEBASED)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_RAILING)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_RAILING_PLAN_COMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOF)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_ROOFSLAB)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SLAB)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_STAIR_PLAN_COMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WALL)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY)
CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_COMMON)
CAST_DWG_OBJECT_TO_OBJECT (AEC_GRID_ASSEMBLY_STYLE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_OBJECT)
CAST_DWG_OBJECT_TO_OBJECT (AEC_PROP_SET_OVERRIDE_CONTAINER)
CAST_DWG_OBJECT_TO_OBJECT (AEC_REF_DOC)
CAST_DWG_OBJECT_TO_OBJECT (AEC_STAIR_WINDER_TYPE)
CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS)
CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS_AECBCOL)
CAST_DWG_OBJECT_TO_OBJECT (AMDTEDGELIBRARY)
CAST_DWG_OBJECT_TO_OBJECT (AMDTFCFLIBRARY)
CAST_DWG_OBJECT_TO_OBJECT (AMDTJOINTLIBRARY)
CAST_DWG_OBJECT_TO_OBJECT (AMDTSURFPROCESS)
CAST_DWG_OBJECT_TO_OBJECT (AMDTSURFTEXTLIBRARY)
CAST_DWG_OBJECT_TO_OBJECT (AMDTWELDINGLIBRARY)
CAST_DWG_OBJECT_TO_OBJECT (AM_ADCIRCTRLINE)
CAST_DWG_OBJECT_TO_OBJECT (AM_ADLINCTRLINE)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCARRAYMODIFYACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCBALLOONACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCBENDIDACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCBENDNODEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCBENDTABLEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCEDGECHAMFERACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCEDGEFILLETACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCFDMLEADERACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCPARTSLISTACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (ASSOCREFTABLEACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (CENTERMARKPATTERNACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (CONTEXTDATAMANAGER)
CAST_DWG_OBJECT_TO_OBJECT (EDGEEXTENSIONACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (MAPIAMMODULE)
CAST_DWG_OBJECT_TO_OBJECT (SMARTCENTERACTIONBODY)
CAST_DWG_OBJECT_TO_OBJECT (SMARTCENTERACTIONBODYBASE)
CAST_DWG_OBJECT_TO_OBJECT (SUNSTUDY)
CAST_DWG_OBJECT_TO_OBJECT (TVDEVICEPROPERTIES)
CAST_DWG_OBJECT_TO_OBJECT (VIEWREP)
// CAST_DWG_OBJECT_TO_OBJECT (ABSHDRAWINGSETTINGS)
// CAST_DWG_OBJECT_TO_OBJECT (ACAECUSTOBJ)
// CAST_DWG_OBJECT_TO_OBJECT (ACAEEEMGROBJ)
// CAST_DWG_OBJECT_TO_OBJECT (ACAMGRCOMPDEFSET)
// CAST_DWG_OBJECT_TO_OBJECT (ACAMMVDBACKUPOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (ACAMWBLOCKTEMPENTS)
// CAST_DWG_OBJECT_TO_OBJECT (ACARRAYJIGENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (ACDBENTITYCACHE)
// CAST_DWG_OBJECT_TO_OBJECT (ACDB_HATCHSCALECONTEXTDATA_CLASS)
// CAST_DWG_OBJECT_TO_OBJECT (ACDB_HATCHVIEWCONTEXTDATA_CLASS)
// CAST_DWG_OBJECT_TO_OBJECT (ACDB_PROXY_ENTITY_DATA)
// CAST_DWG_OBJECT_TO_OBJECT (ACDSRECORD)
// CAST_DWG_OBJECT_TO_OBJECT (ACDSSCHEMA)
// CAST_DWG_OBJECT_TO_OBJECT (ACMAPLEGENDDBOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (ACMAPLEGENDITEMDBOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (ACMAPMAPVIEWPORTDBOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER)
// CAST_DWG_OBJECT_TO_OBJECT (ACMEDRAWINGMAN)
// CAST_DWG_OBJECT_TO_OBJECT (ACMEVIEW)
// CAST_DWG_OBJECT_TO_OBJECT (ACME_DATABASE)
// CAST_DWG_OBJECT_TO_OBJECT (ACME_DOCUMENT)
// CAST_DWG_OBJECT_TO_OBJECT (ACMPICKOBJ)
// CAST_DWG_OBJECT_TO_OBJECT (AC_AM_DIRTY_NODES)
// CAST_DWG_OBJECT_TO_OBJECT (AC_AM_TRANSFORM_GHOST)
// CAST_DWG_OBJECT_TO_OBJECT (ADAPPL)
// CAST_DWG_OBJECT_TO_OBJECT (AECIDBCOLOR)
// CAST_DWG_OBJECT_TO_OBJECT (AECIDBCOLORMAP)
// CAST_DWG_OBJECT_TO_OBJECT (AECIDBEMBEDDEDIMAGEDATA)
// CAST_DWG_OBJECT_TO_OBJECT (AECIDBEMBEDDEDRASTERIMAGE)
// CAST_DWG_OBJECT_TO_OBJECT (AECIDBEMBEDDEDRASTERIMAGEDEF)
// CAST_DWG_OBJECT_TO_OBJECT (AECIDBRASTERIMAGEDEF)
// CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_LOFT)
// CAST_DWG_OBJECT_TO_OBJECT (AEC_DISP_REP_COL_MODIFIER_REVOLVE)
// CAST_DWG_OBJECT_TO_OBJECT (AEC_NOTIFICATION_TRACKER)
// CAST_DWG_OBJECT_TO_OBJECT (AEC_REFEDIT_STATUS_TRACKER)
// CAST_DWG_OBJECT_TO_OBJECT (AEC_VARS_AECBBLDSRV)
// CAST_DWG_OBJECT_TO_OBJECT (ALIGNMENTGRIPENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (AMDTADMENUSTATE)
// CAST_DWG_OBJECT_TO_OBJECT (AMDTAMMENUSTATE)
// CAST_DWG_OBJECT_TO_OBJECT (AMDTBROWSERDBTAB)
// CAST_DWG_OBJECT_TO_OBJECT (AMDTDMMENUSTATE)
// CAST_DWG_OBJECT_TO_OBJECT (AMDTMCOMMENUSTATE)
// CAST_DWG_OBJECT_TO_OBJECT (AMDTMENUSTATEMGR)
// CAST_DWG_OBJECT_TO_OBJECT (BINRECORD)
// CAST_DWG_OBJECT_TO_OBJECT (CAMSCATALOGAPPOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (CATALOGSTATE)
// CAST_DWG_OBJECT_TO_OBJECT (CBROWSERAPPOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (DEPMGR)
// CAST_DWG_OBJECT_TO_OBJECT (DMBASEELEMENT)
// CAST_DWG_OBJECT_TO_OBJECT (DMDEFAULTSTYLE)
// CAST_DWG_OBJECT_TO_OBJECT (DMFASTDISPLAYELEMENT)
// CAST_DWG_OBJECT_TO_OBJECT (DMGROUP)
// CAST_DWG_OBJECT_TO_OBJECT (DMLEGEND)
// CAST_DWG_OBJECT_TO_OBJECT (DMMAP)
// CAST_DWG_OBJECT_TO_OBJECT (DMMAPMANAGER)
// CAST_DWG_OBJECT_TO_OBJECT (DMSTYLECATEGORY)
// CAST_DWG_OBJECT_TO_OBJECT (DMSTYLELIBRARY)
// CAST_DWG_OBJECT_TO_OBJECT (DMSTYLEREFERENCE)
// CAST_DWG_OBJECT_TO_OBJECT (DMSTYLIZEDENTITIESTABLE)
// CAST_DWG_OBJECT_TO_OBJECT (DMSURROGATESTYLESETS)
// CAST_DWG_OBJECT_TO_OBJECT (DM_PLACEHOLDER)
// CAST_DWG_OBJECT_TO_OBJECT (EXACTERMXREFMAP)
// CAST_DWG_OBJECT_TO_OBJECT (EXACXREFPANELOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (EXPO_NOTIFYBLOCK)
// CAST_DWG_OBJECT_TO_OBJECT (EXPO_NOTIFYHALL)
// CAST_DWG_OBJECT_TO_OBJECT (EXPO_NOTIFYPILLAR)
// CAST_DWG_OBJECT_TO_OBJECT (EXPO_NOTIFYSTAND)
// CAST_DWG_OBJECT_TO_OBJECT (EXPO_NOTIFYSTANDNOPOLY)
// CAST_DWG_OBJECT_TO_OBJECT (FLIPACTIONENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (GSMANAGER)
// CAST_DWG_OBJECT_TO_OBJECT (IRD_DSC_DICT)
// CAST_DWG_OBJECT_TO_OBJECT (IRD_DSC_RECORD)
// CAST_DWG_OBJECT_TO_OBJECT (IRD_OBJ_RECORD)
// CAST_DWG_OBJECT_TO_OBJECT (LEGENDENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (MAPFSMRVOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (MAPGWSUNDOOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (MAPMETADATAOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (MAPRESOURCEMANAGEROBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (MOVEACTIONENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (McDbContainer2)
// CAST_DWG_OBJECT_TO_OBJECT (McDbMarker)
// CAST_DWG_OBJECT_TO_OBJECT (NAMEDAPPL)
// CAST_DWG_OBJECT_TO_OBJECT (NPOCOLLECTION)
// CAST_DWG_OBJECT_TO_OBJECT (OBJCLONER)
// CAST_DWG_OBJECT_TO_OBJECT (PARAMMGR)
// CAST_DWG_OBJECT_TO_OBJECT (PARAMSCOPE)
// CAST_DWG_OBJECT_TO_OBJECT (PILLAR)
// CAST_DWG_OBJECT_TO_OBJECT (ROTATEACTIONENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (SCALEACTIONENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (STRETCHACTIONENTITY)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_ARROW)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_AXIS_LABEL)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_BLOCK_INSERT)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_COLUMN)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_DBCONFIG)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_DIMENSION2)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_DRAWINGINDEX)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_HANDRAIL)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_LINESTAIR)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_OPENING)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_RECTSTAIR)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_SLAB)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_SPACE)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_TEXT)
// CAST_DWG_OBJECT_TO_OBJECT (TCH_WALL)
// CAST_DWG_OBJECT_TO_OBJECT (TGrupoPuntos)
// CAST_DWG_OBJECT_TO_OBJECT (VAACIMAGEINVENTORY)
// CAST_DWG_OBJECT_TO_OBJECT (VAACXREFPANELOBJECT)
// CAST_DWG_OBJECT_TO_OBJECT (XREFPANELOBJECT)
#  endif
// clang-format: on
/* End auto-generated content */

/*******************************************************************
 *                FUNCTIONS START HERE ENTITY SPECIFIC               *
 ********************************************************************/

/** To access the common DIMENSION fields (only).
 *  There is no generic call dwg_get_DIMENSION, for this you have to
 *  specify the exact DIMENSION_* type.
 */
dwg_ent_dim *
dwg_object_to_DIMENSION (dwg_object *obj)
{
  dwg_ent_dim *ret_obj = NULL;
  if (obj != NULL
      && (obj->fixedtype == DWG_TYPE_DIMENSION_ORDINATE
          || obj->fixedtype == DWG_TYPE_DIMENSION_LINEAR
          || obj->fixedtype == DWG_TYPE_DIMENSION_ALIGNED
          || obj->fixedtype == DWG_TYPE_DIMENSION_ANG3PT
          || obj->fixedtype == DWG_TYPE_DIMENSION_ANG2LN
          || obj->fixedtype == DWG_TYPE_DIMENSION_RADIUS
          || obj->fixedtype == DWG_TYPE_DIMENSION_DIAMETER
          || obj->fixedtype == DWG_TYPE_ARC_DIMENSION))
    {
      ret_obj = obj->tio.entity->tio.DIMENSION_common;
    }
  else
    {
      unsigned int type = obj ? obj->type : 0;
      LOG_ERROR ("invalid %s type: got %u/0x%x", "DIMENSION", type, type);
    }
  return (dwg_ent_dim *)ret_obj;
}

/********************************************************************
 *                    DYNAPI FUNCTIONS                              *
 ********************************************************************/

EXPORT bool
dwg_get_HEADER (const Dwg_Data *restrict dwg, const char *restrict fieldname,
                void *restrict out)
{
#  ifndef HAVE_NONNULL
  if (dwg && fieldname && out)
#  endif
    return dwg_dynapi_header_value (dwg, fieldname, out, NULL);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_get_HEADER_utf8text (const Dwg_Data *restrict dwg,
                         const char *restrict fieldname, char **restrict textp,
                         int *isnewp)
{
#  ifndef HAVE_NONNULL
  if (dwg && fieldname && textp)
#  endif
    return dwg_dynapi_header_utf8text (dwg, fieldname, textp, isnewp, NULL);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_set_HEADER (Dwg_Data *restrict dwg, const char *restrict fieldname,
                const void *restrict value)
{
#  ifndef HAVE_NONNULL
  if (dwg && fieldname && value)
#  endif
    return dwg_dynapi_header_set_value (dwg, fieldname, value, 0);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_set_HEADER_utf8text (Dwg_Data *restrict dwg,
                         const char *restrict fieldname,
                         const char *restrict utf8)
{
#  ifndef HAVE_NONNULL
  if (dwg && fieldname && utf8)
#  endif
    return dwg_dynapi_header_set_value (dwg, fieldname, (const void *)&utf8,
                                        1);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_get_ENTITY_common (Dwg_Object_Entity *restrict obj,
                       const char *restrict fieldname, void *restrict out)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && out)
#  endif
    return dwg_dynapi_common_value (obj, fieldname, out, NULL);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_set_ENTITY_common (Dwg_Object_Entity *restrict obj,
                       const char *restrict fieldname,
                       const void *restrict value)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && value)
#  endif
    return dwg_dynapi_common_set_value (obj, fieldname, value, 0);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_get_OBJECT_common (Dwg_Object_Object *restrict obj,
                       const char *restrict fieldname, void *restrict out)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && out)
#  endif
    return dwg_dynapi_common_value (obj, fieldname, out, NULL);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_set_OBJECT_common (Dwg_Object_Object *restrict obj,
                       const char *restrict fieldname,
                       const void *restrict value)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && value)
#  endif
    return dwg_dynapi_common_set_value (obj, fieldname, value, 0);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_get_ENTITY_common_utf8text (Dwg_Object_Entity *restrict obj,
                                const char *restrict fieldname,
                                char **restrict textp, int *isnewp)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && textp)
#  endif
    return dwg_dynapi_common_utf8text (obj, fieldname, textp, isnewp, NULL);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_set_ENTITY_common_utf8text (Dwg_Object_Entity *restrict obj,
                                const char *restrict fieldname,
                                const char *restrict utf8)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && utf8)
#  endif
    return dwg_dynapi_common_set_value (obj, fieldname, (const void *)&utf8,
                                        1);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_get_OBJECT_common_utf8text (Dwg_Object_Object *restrict obj,
                                const char *restrict fieldname,
                                char **restrict textp, int *isnewp)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && textp)
#  endif
    return dwg_dynapi_common_utf8text (obj, fieldname, textp, isnewp, NULL);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

EXPORT bool
dwg_set_OBJECT_common_utf8text (Dwg_Object_Object *restrict obj,
                                const char *restrict fieldname,
                                const char *restrict utf8)
{
#  ifndef HAVE_NONNULL
  if (obj && fieldname && utf8)
#  endif
    return dwg_dynapi_common_set_value (obj, fieldname, (const void *)&utf8,
                                        1);
#  ifndef HAVE_NONNULL
  else
    return false;
#  endif
}

/********************************************************************
 *                FUNCTIONS TYPE SPECIFIC                            *
 *********************************************************************/

/* Should we accept dwg and entities? or add dwg_header_get_TYPE */
EXPORT dwg_point_2d *
dwg_ent_get_POINT2D (const void *restrict _obj, const char *restrict fieldname)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return NULL;
#  endif
  {
    dwg_point_2d *point;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return NULL;

    point = (dwg_point_2d *)calloc (1, sizeof (dwg_point_2d));
    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &point,
                                  &field))
      {
        free (point);
        return NULL;
      }
    if (strEQc (field.type, "2RD") || strEQc (field.type, "2BD")
        || strEQc (field.type, "2DPOINT"))
      {
        return point;
      }
    else
      {
        free (point);
        LOG_ERROR (
            "%s.%s has type %s, which is not a POINT2D (2RD,2BD,2DPOINT)",
            obj->name, fieldname, field.type);
        return NULL;
      }
  }
}

EXPORT bool
dwg_ent_set_POINT2D (void *restrict _obj, const char *restrict fieldname,
                     const dwg_point_2d *point)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname || !point)
    return false;
#  endif
  {
    dwg_point_2d dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      {
        return false;
      }
    if (strEQc (field.type, "2RD") || strEQc (field.type, "2BD")
        || strEQc (field.type, "2DPOINT"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            point, 0);
      }
    else
      {
        LOG_ERROR (
            "%s.%s has type %s, which is not a POINT2D (2RD,2BD,2DPOINT)",
            obj->name, fieldname, field.type);
        return false;
      }
  }
}

EXPORT dwg_point_3d *
dwg_ent_get_POINT3D (const void *restrict _obj, const char *restrict fieldname)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return NULL;
#  endif
  {
    dwg_point_3d *point;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return NULL;

    point = (dwg_point_3d *)calloc (1, sizeof (dwg_point_3d));
    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &point,
                                  &field))
      {
        free (point);
        return NULL;
      }
    if (strEQc (field.type, "3RD") || strEQc (field.type, "3BD")
        || strEQc (field.type, "BE") || strEQc (field.type, "3DPOINT"))
      {
        return point;
      }
    else
      {
        free (point);
        LOG_ERROR (
            "%s.%s has type %s, which is not a POINT3D (3RD,3BD,BE,3DPOINT)",
            obj->name, fieldname, field.type);
        return NULL;
      }
  }
}

EXPORT bool
dwg_ent_set_POINT3D (void *restrict _obj, const char *restrict fieldname,
                     const dwg_point_3d *point)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname || !point)
    return false;
#  endif
  {
    dwg_point_3d dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      return false;
    if (strEQc (field.type, "3RD") || strEQc (field.type, "3BD")
        || strEQc (field.type, "BE") || strEQc (field.type, "3DPOINT"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            point, 0);
      }
    else
      {
        LOG_ERROR (
            "%s.%s has type %s, which is not a POINT3D (3RD,3BD,BE,3DPOINT)",
            obj->name, fieldname, field.type);
        return false;
      }
  }
}

EXPORT char *
dwg_ent_get_STRING (const void *restrict _obj, const char *restrict fieldname)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return NULL;
#  endif
  {
    void *str;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return NULL;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &str,
                                  &field))
      return NULL;
    if (field.is_string)
      {
        // as UTF-8. A malloc'ed copy if the string needed a conversion,
        // use dwg_ent_get_UTF8 to detect that.
        return bit_T_to_utf8 ((BITCODE_T)str);
      }
    else if (strEQc (field.type, "TF"))
      {
        return (char *)str;
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a STRING (T,TV,TU,TF)",
                   obj->name, fieldname, field.type);
        return NULL;
      }
  }
}

// convert string to UTF-8
EXPORT char *
dwg_ent_get_UTF8 (const void *restrict _obj, const char *restrict fieldname,
                  int *isnewp)
{
  if (isnewp)
    *isnewp = 0;
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return NULL;
#  endif
  {
    char *str;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return NULL;

    if (!dwg_dynapi_entity_utf8text ((void *)_obj, obj->name, fieldname, &str,
                                     isnewp, &field))
      return NULL;
    if (field.is_string || strEQc (field.type, "TF"))
      {
        return str;
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a STRING (T,TV,TU,TF)",
                   obj->name, fieldname, field.type);
        return NULL;
      }
  }
}

EXPORT bool
dwg_ent_set_STRING (void *restrict _obj, const char *restrict fieldname,
                    const char *restrict str)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname || !str)
    return false;
#  endif
  {
    void *dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      return false;
    if (field.is_string)
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            (const void *)&str, 1);
      }
    else if (strEQc (field.type, "TF"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            (const void *)&str, 0);
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a STRING (T,TV,TU,TF)",
                   obj->name, fieldname, field.type);
        return false;
      }
  }
}

EXPORT bool
dwg_ent_set_UTF8 (void *restrict _obj, const char *restrict fieldname,
                  const char *restrict utf8text)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname || !utf8text)
    return false;
#  endif
  {
    void *dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      return false;
    if (field.is_string)
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            (const void *)&utf8text, 1);
      }
    else if (strEQc (field.type, "TF"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            (const void *)&utf8text, 0);
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a STRING (T,TV,TU,TF)",
                   obj->name, fieldname, field.type);
        return false;
      }
  }
}

EXPORT BITCODE_BD
dwg_ent_get_REAL (const void *restrict _obj, const char *restrict fieldname)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return 0.0;
#  endif
  {
    BITCODE_BD num;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return 0.0;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &num,
                                  &field))
      return 0.0;
    if (strEQc (field.type, "RD") || strEQc (field.type, "BD"))
      {
        return num;
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a REAL (RD,BD)", fieldname,
                   obj->name, field.type);
        return 0.0;
      }
  }
}

EXPORT bool
dwg_ent_set_REAL (void *restrict _obj, const char *restrict fieldname,
                  const BITCODE_BD num)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return false;
#  endif
  {
    BITCODE_BD dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;
    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      return false;
    if (strEQc (field.type, "RD") || strEQc (field.type, "BD"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            &num, 0);
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a REAL (RD,BD)", fieldname,
                   obj->name, field.type);
        return false;
      }
  }
}

EXPORT BITCODE_BS
dwg_ent_get_INT16 (const void *restrict _obj, const char *restrict fieldname)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return 0;
#  endif
  {
    BITCODE_BS num;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return 0;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &num,
                                  &field))
      return 0;
    if (strEQc (field.type, "RS") || strEQc (field.type, "BS"))
      {
        return num;
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a INT16 (RS,BS)",
                   obj->name, fieldname, field.type);
        return 0;
      }
  }
}

EXPORT bool
dwg_ent_set_INT16 (void *restrict _obj, const char *restrict fieldname,
                   const BITCODE_BS num)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return false;
#  endif
  {
    BITCODE_BS dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      return false;
    if (strEQc (field.type, "RS") || strEQc (field.type, "BS"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            &num, 0);
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a INT16 (RS,BS)",
                   obj->name, fieldname, field.type);
        return false;
      }
  }
}

EXPORT BITCODE_BL
dwg_ent_get_INT32 (const void *restrict _obj, const char *restrict fieldname)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return 0;
#  endif
  {
    BITCODE_BL num;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return 0;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &num,
                                  &field))
      return 0;
    if (strEQc (field.type, "RL") || strEQc (field.type, "BL")
        || strEQc (field.type, "MS"))
      {
        return num;
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a INT32 (RL,BL,MS)",
                   obj->name, fieldname, field.type);
        return 0;
      }
  }
}

EXPORT bool
dwg_ent_set_INT32 (void *restrict _obj, const char *restrict fieldname,
                   const BITCODE_BL num)
{
#  ifndef HAVE_NONNULL
  if (!_obj || !fieldname)
    return false;
#  endif
  {
    BITCODE_BL dummy;
    Dwg_DYNAPI_field field = { 0 };
    int error;
    const Dwg_Object *obj
        = (const Dwg_Object *)dwg_obj_generic_to_object (_obj, &error);
    if (!obj || !obj->name)
      return false;

    if (!dwg_dynapi_entity_value ((void *)_obj, obj->name, fieldname, &dummy,
                                  &field))
      return false;
    if (strEQc (field.type, "RL") || strEQc (field.type, "BL")
        || strEQc (field.type, "MS"))
      {
        return dwg_dynapi_entity_set_value ((void *)_obj, obj->name, fieldname,
                                            &num, 0);
      }
    else
      {
        LOG_ERROR ("%s.%s has type %s, which is not a INT32 (RL,BL,MS)",
                   obj->name, fieldname, field.type);
        return false;
      }
  }
}


#endif /* __AFL_COMPILER ************************************************ */

/* R13-R2000: the vertex after vobj of a POLYLINE, by its next_entity link
   as dwg_next_entity: vertices added later, e.g. the fit vertices of a
   spline-fit POLYLINE, are after the SEQEND in the objects but linked in
   their place.  NULL after vlast, or after as many steps as objects,
   which only a broken, cyclic chain takes.  */
static Dwg_Object *
polyline_next_vertex (const Dwg_Object *vobj, const Dwg_Object *vlast,
                      BITCODE_BL *steps)
{
  if (vobj == vlast || ++*steps >= vobj->parent->num_objects)
    return NULL;
  return dwg_next_entity (vobj);
}

/** Returns number of vertices
 */
EXPORT BITCODE_BL
dwg_object_polyline_2d_get_numpoints (const dwg_object *restrict obj,
                                      int *restrict error)
{
  if (obj && obj->fixedtype == DWG_TYPE_POLYLINE_2D)
    {
      BITCODE_BL num_points = 0;
      Dwg_Data *dwg = obj->parent;
      Dwg_Entity_POLYLINE_2D *_obj = obj->tio.entity->tio.POLYLINE_2D;
      Dwg_Entity_VERTEX_2D *vertex;
      *error = 0;

      if (dwg->header.version >= R_2004)
        return obj->tio.entity->tio.POLYLINE_2D->num_owned;
      // iterate over first_vertex - last_vertex
      else if (dwg->header.version >= R_13b1)
        {
          Dwg_Object *vobj = dwg_ref_object (dwg, _obj->first_vertex);
          Dwg_Object *vlast = dwg_ref_object (dwg, _obj->last_vertex);
          BITCODE_BL steps = 0;
          if (!vobj)
            *error = 1;
          else
            {
              do
                {
                  if (vobj->fixedtype == DWG_TYPE_VERTEX_2D)
                    num_points++;
                  else
                    *error = 1; // return not all vertices, but some
                }
              // vlast is the last vertex, not one past it
              while ((vobj = polyline_next_vertex (vobj, vlast, &steps)));
            }
        }
      else // <r13: iterate over vertices until seqend
        {
          Dwg_Object *vobj = (Dwg_Object *)obj;
          while ((vobj = dwg_next_object (vobj))
                 && vobj->fixedtype != DWG_TYPE_SEQEND)
            {
              if (vobj->fixedtype == DWG_TYPE_VERTEX_2D)
                num_points++;
              else
                *error = 1; // return not all vertices, but some
            }
        }
      return num_points;
    }
  else
    {
      LOG_ERROR ("%s: empty or wrong arg", __FUNCTION__);
      *error = 1;
      return 0L;
    }
}

// Add vobj to the POLYLINE_2D vertices, if it is a VERTEX_2D.  Returns 0
// when the array is full.
static int
polyline_2d_add_vertex (Dwg_Entity_VERTEX_2D **restrict verts,
                        BITCODE_BL *restrict i, const BITCODE_BL num_points,
                        Dwg_Object *restrict vobj, int *restrict error)
{
  Dwg_Entity_VERTEX_2D *vertex = vobj->fixedtype == DWG_TYPE_VERTEX_2D
                                     ? dwg_object_to_VERTEX_2D (vobj)
                                     : NULL;
  if (!vertex)
    *error = 1; // return not all vertices, but some
  else if (*i < num_points)
    verts[(*i)++] = vertex;
  else
    {
      *error = 1;
      return 0;
    }
  return 1;
}

// R2004+: the vertex handles; a missing vertex stays NULL at its index
static void
polyline_2d_vertices_r2004 (Dwg_Data *restrict dwg,
                            const Dwg_Entity_POLYLINE_2D *restrict _obj,
                            Dwg_Entity_VERTEX_2D **restrict verts,
                            const BITCODE_BL num_points, int *restrict error)
{
  BITCODE_BL i;
  for (i = 0; i < num_points; i++)
    {
      Dwg_Object *vobj = dwg_ref_object (dwg, _obj->vertex[i]);
      if (vobj && vobj->fixedtype == DWG_TYPE_VERTEX_2D)
        verts[i] = dwg_object_to_VERTEX_2D (vobj);
      if (!verts[i])
        *error = 1; // return not all vertices, but some
    }
}

// R13-R2000: iterate over first_vertex .. last_vertex, both included
static void
polyline_2d_vertices_r13 (Dwg_Data *restrict dwg,
                          const Dwg_Entity_POLYLINE_2D *restrict _obj,
                          Dwg_Entity_VERTEX_2D **restrict verts,
                          const BITCODE_BL num_points, int *restrict error)
{
  BITCODE_BL i = 0;
  Dwg_Object *vobj = dwg_ref_object (dwg, _obj->first_vertex);
  Dwg_Object *vlast = dwg_ref_object (dwg, _obj->last_vertex);
  BITCODE_BL steps = 0;
  if (!vobj)
    *error = 1;
  while (vobj && polyline_2d_add_vertex (verts, &i, num_points, vobj, error))
    vobj = polyline_next_vertex (vobj, vlast, &steps);
}

// <R13: iterate over the vertices until the SEQEND
static void
polyline_2d_vertices_preR13 (const dwg_object *restrict obj,
                             Dwg_Entity_VERTEX_2D **restrict verts,
                             const BITCODE_BL num_points, int *restrict error)
{
  BITCODE_BL i = 0;
  Dwg_Object *vobj = (Dwg_Object *)obj;
  while ((vobj = dwg_next_object (vobj)) && vobj->fixedtype != DWG_TYPE_SEQEND)
    if (!polyline_2d_add_vertex (verts, &i, num_points, vobj, error))
      break;
}

// The VERTEX_2D entities of a POLYLINE_2D in order, as a malloc'ed array
// of *num_p pointers.  Missing vertices are NULL, and set *error.
static Dwg_Entity_VERTEX_2D **
polyline_2d_vertices (const dwg_object *restrict obj,
                      BITCODE_BL *restrict num_p, int *restrict error)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Entity_POLYLINE_2D *_obj = obj->tio.entity->tio.POLYLINE_2D;
  Dwg_Entity_VERTEX_2D **verts;
  const BITCODE_BL num_points
      = dwg_object_polyline_2d_get_numpoints (obj, error);

  *num_p = 0;
  if (!num_points || *error)
    return NULL;
  verts = (Dwg_Entity_VERTEX_2D **)calloc (num_points,
                                           sizeof (Dwg_Entity_VERTEX_2D *));
  if (!verts)
    {
      LOG_ERROR ("%s: Out of memory", __FUNCTION__);
      *error = 1;
      return NULL;
    }
  if (dwg->header.version >= R_2004)
    polyline_2d_vertices_r2004 (dwg, _obj, verts, num_points, error);
  else if (dwg->header.version >= R_13b1)
    polyline_2d_vertices_r13 (dwg, _obj, verts, num_points, error);
  else
    polyline_2d_vertices_preR13 (obj, verts, num_points, error);
  *num_p = num_points;
  return verts;
}

/** Returns a copy of the points
 */
dwg_point_2d *
dwg_object_polyline_2d_get_points (const dwg_object *restrict obj,
                                   int *restrict error)
{
  BITCODE_BL i, num_points;
  Dwg_Entity_VERTEX_2D **verts;
  dwg_point_2d *ptx;

  *error = 0;
  if (!obj || obj->fixedtype != DWG_TYPE_POLYLINE_2D)
    {
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      *error = 1;
      return NULL;
    }
  verts = polyline_2d_vertices (obj, &num_points, error);
  if (!verts)
    return NULL;
  ptx = (dwg_point_2d *)calloc (num_points, sizeof (dwg_point_2d));
  if (!ptx)
    LOG_ERROR ("%s: Out of memory", __FUNCTION__);
  for (i = 0; ptx && i < num_points; i++)
    if (verts[i])
      {
        ptx[i].x = verts[i]->point.x;
        ptx[i].y = verts[i]->point.y;
      }
  if (!ptx)
    *error = 1;
  free (verts);
  return ptx;
}

/** Returns a copy of the bulges, one per vertex, in the order of
    dwg_object_polyline_2d_get_points.  The bulge of vertex i is the tangent
    of a quarter of the included angle of the segment from vertex i to the
    next one; 0 is straight.
 */
double *
dwg_object_polyline_2d_get_bulges (const dwg_object *restrict obj,
                                   int *restrict error)
{
  BITCODE_BL i, num_points;
  Dwg_Entity_VERTEX_2D **verts;
  double *bulges;

  *error = 0;
  if (!obj || obj->fixedtype != DWG_TYPE_POLYLINE_2D)
    {
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      *error = 1;
      return NULL;
    }
  verts = polyline_2d_vertices (obj, &num_points, error);
  if (!verts)
    return NULL;
  bulges = (double *)calloc (num_points, sizeof (double));
  if (!bulges)
    LOG_ERROR ("%s: Out of memory", __FUNCTION__);
  for (i = 0; bulges && i < num_points; i++)
    if (verts[i])
      bulges[i] = verts[i]->bulge;
  if (!bulges)
    *error = 1;
  free (verts);
  return bulges;
}

/** Returns a copy of the start and end widths of the vertices, one pair per
    vertex, in the order of dwg_object_polyline_2d_get_points.  The width
    of the segment from a vertex to the next one goes from its start to its
    end width.
 */
Dwg_LWPOLYLINE_width *
dwg_object_polyline_2d_get_widths (const dwg_object *restrict obj,
                                   int *restrict error)
{
  BITCODE_BL i, num_points;
  Dwg_Entity_VERTEX_2D **verts;
  Dwg_LWPOLYLINE_width *widths;

  *error = 0;
  if (!obj || obj->fixedtype != DWG_TYPE_POLYLINE_2D)
    {
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      *error = 1;
      return NULL;
    }
  verts = polyline_2d_vertices (obj, &num_points, error);
  if (!verts)
    return NULL;
  widths = (Dwg_LWPOLYLINE_width *)calloc (num_points, sizeof (*widths));
  if (!widths)
    LOG_ERROR ("%s: Out of memory", __FUNCTION__);
  for (i = 0; widths && i < num_points; i++)
    if (verts[i])
      {
        widths[i].start = verts[i]->start_width;
        widths[i].end = verts[i]->end_width;
      }
  if (!widths)
    *error = 1;
  free (verts);
  return widths;
}

/** Returns a copy of the vertex flags, one per vertex, in the order of
    dwg_object_polyline_2d_get_points.  E.g. a spline-fit POLYLINE_2D has
    the frame vertices with flag 16 and the fit vertices with flag 8.
 */
BITCODE_RC *
dwg_object_polyline_2d_get_flags (const dwg_object *restrict obj,
                                  int *restrict error)
{
  BITCODE_BL i, num_points;
  Dwg_Entity_VERTEX_2D **verts;
  BITCODE_RC *flags;

  *error = 0;
  if (!obj || obj->fixedtype != DWG_TYPE_POLYLINE_2D)
    {
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      *error = 1;
      return NULL;
    }
  verts = polyline_2d_vertices (obj, &num_points, error);
  if (!verts)
    return NULL;
  flags = (BITCODE_RC *)calloc (num_points, sizeof (BITCODE_RC));
  if (!flags)
    LOG_ERROR ("%s: Out of memory", __FUNCTION__);
  for (i = 0; flags && i < num_points; i++)
    if (verts[i])
      flags[i] = verts[i]->flag;
  if (!flags)
    *error = 1;
  free (verts);
  return flags;
}

// The points of the vertices with (flag & mask) == value, z = 0.
static BITCODE_BL
polyline_2d_vertex_points (BITCODE_3DPOINT *out,
                           Dwg_Entity_VERTEX_2D *const *verts,
                           const BITCODE_BL num_points, const int mask,
                           const int value)
{
  BITCODE_BL i, n = 0;
  for (i = 0; i < num_points; i++)
    if ((verts[i]->flag & mask) == value)
      {
        out[n].x = verts[i]->point.x;
        out[n].y = verts[i]->point.y;
        out[n].z = 0.0;
        n++;
      }
  return n;
}

// Without a usable frame, the fit vertices as straight curves of degree 1,
// closed by the first one.  Returns their number, 0 if under 2 vertices.
static int
polyline_2d_fit_chain (BITCODE_3DPOINT *vpts,
                       Dwg_Entity_VERTEX_2D *const *verts,
                       const BITCODE_BL num_points, const int closed)
{
  BITCODE_BL n = polyline_2d_vertex_points (vpts, verts, num_points, 16, 0);
  if (n < 2)
    return 0;
  if (closed)
    vpts[n++] = vpts[0];
  return (int)(n - 1);
}

/** The curve of a spline-fit POLYLINE_2D (flag 4) in its OCS: Bezier curves
    of *degree 2 or 3 from its frame vertices (flag 16), by
    polyline_spline_to_bezier.  Without a usable frame its fit vertices,
    as curves of degree 1.  Returns the number k of curves and sets *pts to
    a malloc'ed array of k * *degree + 1 points, the last one the first if
    closed; 0 if it is not spline-fit or has nothing usable.
 */
int
dwg_object_polyline_2d_get_spline (const dwg_object *restrict obj,
                                   BITCODE_3DPOINT **restrict pts,
                                   int *restrict degree, int *restrict error)
{
  Dwg_Entity_POLYLINE_2D *_obj;
  Dwg_Entity_VERTEX_2D **verts;
  BITCODE_3DPOINT *vpts = NULL;
  BITCODE_BL num_points;
  int num_curves = 0;

  *pts = NULL;
  *degree = 0;
  *error = 0;
  if (!obj || obj->fixedtype != DWG_TYPE_POLYLINE_2D)
    {
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      *error = 1;
      return 0;
    }
  _obj = obj->tio.entity->tio.POLYLINE_2D;
  if (!(_obj->flag & 4))
    return 0;
  verts = polyline_2d_vertices (obj, &num_points, error);
  if (verts && !*error)
    vpts = (BITCODE_3DPOINT *)malloc ((num_points + 1)
                                      * sizeof (BITCODE_3DPOINT));
  if (vpts)
    {
      const int closed = _obj->flag & 1;
      const BITCODE_BL n
          = polyline_2d_vertex_points (vpts, verts, num_points, 16, 16);
      *degree = _obj->curve_type == 5 ? 2 : _obj->curve_type == 6 ? 3 : 0;
      if (*degree)
        num_curves = polyline_spline_to_bezier (vpts, n, *degree, closed, pts);
      if (!num_curves)
        {
          num_curves = polyline_2d_fit_chain (vpts, verts, num_points, closed);
          *degree = num_curves ? 1 : 0;
          if (num_curves)
            {
              *pts = vpts;
              vpts = NULL;
            }
        }
    }
  free (vpts);
  free (verts);
  return num_curves;
}

/** Returns the number of _dwg_object:: POLYLINE_3D vertices,
    the list of associated _dwg_object_VERTEX_3D:: points.
*/
EXPORT BITCODE_BL
dwg_object_polyline_3d_get_numpoints (const dwg_object *restrict obj,
                                      int *restrict error)
{
  if (obj && obj->fixedtype == DWG_TYPE_POLYLINE_3D)
    {
      BITCODE_BL num_points = 0;
      Dwg_Data *dwg = obj->parent;
      Dwg_Entity_POLYLINE_3D *_obj = obj->tio.entity->tio.POLYLINE_3D;
      Dwg_Entity_VERTEX_3D *vertex;
      *error = 0;

      if (dwg->header.version >= R_2004)
        return obj->tio.entity->tio.POLYLINE_3D->num_owned;
      // iterate over first_vertex - last_vertex
      else if (dwg->header.version >= R_13b1)
        {
          Dwg_Object *vobj = dwg_ref_object (dwg, _obj->first_vertex);
          Dwg_Object *vlast = dwg_ref_object (dwg, _obj->last_vertex);
          BITCODE_BL steps = 0;
          if (!vobj)
            *error = 1;
          else
            {
              do
                {
                  if (vobj->fixedtype == DWG_TYPE_VERTEX_3D
                      && (vertex = dwg_object_to_VERTEX_3D (vobj)))
                    {
                      num_points++;
                    }
                  else
                    {
                      *error = 1; // return not all vertices, but some
                    }
                }
              // vlast is the last vertex, not one past it
              while ((vobj = polyline_next_vertex (vobj, vlast, &steps)));
            }
        }
      else // <r13: iterate over vertices until seqend
        {
          Dwg_Object *vobj = (Dwg_Object *)obj;
          while ((vobj = dwg_next_object (vobj))
                 && vobj->fixedtype != DWG_TYPE_SEQEND)
            {
              if (vobj->fixedtype == DWG_TYPE_VERTEX_3D
                  && (vertex = dwg_object_to_VERTEX_3D (vobj)))
                num_points++;
              else
                *error = 1; // return not all vertices, but some
            }
        }
      return num_points;
    }
  else
    {
      LOG_ERROR ("%s: empty or wrong arg", __FUNCTION__);
      *error = 1;
      return 0L;
    }
}

/** Returns the _dwg_object:: POLYLINE_3D vertices,
    the list of associated _dwg_object_VERTEX_3D:: points.
*/
EXPORT dwg_point_3d *
dwg_object_polyline_3d_get_points (const dwg_object *restrict obj,
                                   int *restrict error)
{
  *error = 0;
  if (obj && obj->fixedtype == DWG_TYPE_POLYLINE_3D)
    {
      BITCODE_BL i;
      Dwg_Data *dwg = obj->parent;
      Dwg_Entity_POLYLINE_3D *_obj = obj->tio.entity->tio.POLYLINE_3D;
      const BITCODE_BL num_points
          = dwg_object_polyline_3d_get_numpoints (obj, error);
      Dwg_Entity_VERTEX_3D *vertex = NULL;
      dwg_point_3d *ptx;

      if (!num_points || *error)
        return NULL;
      ptx = (dwg_point_3d *)calloc (num_points, sizeof (dwg_point_3d));
      if (!ptx)
        {
          LOG_ERROR ("%s: Out of memory", __FUNCTION__);
          *error = 1;
          return NULL;
        }
      vertex = NULL;
      if (dwg->header.version >= R_2004)
        for (i = 0; i < num_points; i++)
          {
            Dwg_Object *vobj = dwg_ref_object (dwg, _obj->vertex[i]);
            if (vobj && vobj->fixedtype == DWG_TYPE_VERTEX_3D
                && (vertex = dwg_object_to_VERTEX_3D (vobj)))
              {
                ptx[i].x = vertex->point.x;
                ptx[i].y = vertex->point.y;
                ptx[i].z = vertex->point.z;
              }
            else
              {
                *error = 1; // return not all vertices, but some
              }
          }
      // iterate over first_vertex - last_vertex
      else if (dwg->header.version >= R_13b1)
        {
          Dwg_Object *vobj = dwg_ref_object (dwg, _obj->first_vertex);
          Dwg_Object *vlast = dwg_ref_object (dwg, _obj->last_vertex);
          BITCODE_BL steps = 0;
          if (!vobj)
            *error = 1;
          else
            {
              i = 0;
              do
                {
                  if (vobj->fixedtype == DWG_TYPE_VERTEX_3D
                      && (vertex = dwg_object_to_VERTEX_3D (vobj)))
                    {
                      if (i >= num_points)
                        {
                          *error = 1;
                          break;
                        }
                      ptx[i].x = vertex->point.x;
                      ptx[i].y = vertex->point.y;
                      ptx[i].z = vertex->point.z;
                      i++;
                    }
                  else
                    {
                      *error = 1; // return not all vertices, but some
                    }
                }
              // vlast is the last vertex, not one past it
              while ((vobj = polyline_next_vertex (vobj, vlast, &steps)));
            }
        }
      else // <r13: iterate over vertices until seqend
        {
          Dwg_Object *vobj = (Dwg_Object *)obj;
          i = 0;
          while ((vobj = dwg_next_object (vobj))
                 && vobj->fixedtype != DWG_TYPE_SEQEND)
            {
              if (vobj->fixedtype == DWG_TYPE_VERTEX_3D
                  && (vertex = dwg_object_to_VERTEX_3D (vobj)))
                {
                  if (i >= num_points)
                    {
                      *error = 1;
                      break;
                    }
                  ptx[i].x = vertex->point.x;
                  ptx[i].y = vertex->point.y;
                  ptx[i].z = vertex->point.z;
                  i++;
                }
              else
                {
                  *error = 1; // return not all vertices, but some
                }
            }
        }
      return ptx;
    }
  else
    {
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      *error = 1;
      return NULL;
    }
}

/** Returns lwpline bulges
 */
EXPORT double *
dwg_ent_lwpline_get_bulges (const dwg_ent_lwpline *restrict lwpline,
                            int *restrict error)
{
  BITCODE_BD *ptx
      = (BITCODE_BD *)malloc (sizeof (BITCODE_BD) * lwpline->num_bulges);
  if (ptx)
    {
      BITCODE_BL i;
      *error = 0;
      for (i = 0; i < lwpline->num_bulges; i++)
        {
          ptx[i] = lwpline->bulges[i];
        }
      return ptx;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Out of memory", __FUNCTION__);
      return NULL;
    }
}

/** Returns lwpline point count
 */
EXPORT BITCODE_BL
dwg_ent_lwpline_get_numpoints (const dwg_ent_lwpline *restrict lwpline,
                               int *restrict error)
{
  if (lwpline)
    {
      *error = 0;
      return lwpline->num_points;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      return 0L;
    }
}

/** Returns lwpline points
 */
EXPORT dwg_point_2d *
dwg_ent_lwpline_get_points (const dwg_ent_lwpline *restrict lwpline,
                            int *restrict error)
{
  dwg_point_2d *ptx
      = (dwg_point_2d *)malloc (sizeof (dwg_point_2d) * lwpline->num_points);
  if (ptx)
    {
      BITCODE_BL i;
      *error = 0;
      for (i = 0; i < lwpline->num_points; i++)
        {
          ptx[i].x = lwpline->points[i].x;
          ptx[i].y = lwpline->points[i].y;
        }
      return ptx;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Out of memory", __FUNCTION__);
      return NULL;
    }
}

EXPORT int
dwg_ent_lwpline_set_points (dwg_ent_lwpline *restrict lwpline,
                            const BITCODE_BL num_pts2d,
                            const dwg_point_2d *restrict pts2d)
{
  lwpline->points = (BITCODE_2RD *)malloc (sizeof (dwg_point_2d) * num_pts2d);
  if (lwpline->points)
    {
      lwpline->num_points = num_pts2d;
      for (BITCODE_BL i = 0; i < num_pts2d; i++)
        {
          const dwg_point_2d pt = pts2d[i];
          if (bit_isnan (pt.x) || bit_isnan (pt.y))
            goto isnan;
          lwpline->points[i].x = pt.x;
          lwpline->points[i].y = pt.y;
        }
      return 0;
    }
  else
    {
      LOG_ERROR ("%s: Out of memory", __FUNCTION__);
      return 1;
    }
isnan:
  LOG_ERROR ("%s: Invalid vertex nan", __FUNCTION__);
  return 2;
}

/** Returns lwpline widths
 */
EXPORT dwg_lwpline_widths *
dwg_ent_lwpline_get_widths (const dwg_ent_lwpline *restrict lwpline,
                            int *restrict error)
{
  dwg_lwpline_widths *ptx = (dwg_lwpline_widths *)malloc (
      sizeof (dwg_lwpline_widths) * lwpline->num_widths);
  if (ptx)
    {
      BITCODE_BL i;
      *error = 0;
      for (i = 0; i < lwpline->num_widths; i++)
        {
          ptx[i].start = lwpline->widths[i].start;
          ptx[i].end = lwpline->widths[i].end;
        }
      return ptx;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Out of memory", __FUNCTION__);
      return NULL;
    }
}

/*******************************************************************
 *                    FUNCTIONS FOR TABLES                          *
 *        First the special tables: BLOCKS and LAYER                *
 ********************************************************************/

/*******************************************************************
 *               FUNCTIONS FOR BLOCK_CONTROL OBJECT                  *
 ********************************************************************/

/** Returns the block control object from the block header
  \code
    Usage: dwg_obj_block_control *blk = dwg_block_header_get_block_control(hdr,
  &error); \endcode \param[in] block_header \param[out] error  set to 0 for ok,
  >0 if not found.
*/
dwg_obj_block_control *
dwg_block_header_get_block_control (const dwg_obj_block_header *block_header,
                                    int *restrict error)
{
  if (block_header->parent && block_header->parent->ownerhandle
      && block_header->parent->ownerhandle->obj
      && block_header->parent->ownerhandle->obj->fixedtype
             == DWG_TYPE_BLOCK_CONTROL
      && block_header->parent->ownerhandle->obj->tio.object)
    {
      *error = 0;
      return block_header->parent->ownerhandle->obj->tio.object->tio
          .BLOCK_CONTROL;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid arg", __FUNCTION__);
      return NULL;
    }
}

/** Extracts and returns all block headers as references
  \param[in]  ctrl
  \param[out] error  set to 0 for ok, >0 if not found.
*/
dwg_object_ref **
dwg_obj_block_control_get_block_headers (
    const dwg_obj_block_control *restrict ctrl, int *restrict error)
{
  dwg_object_ref **ptx;

  if (ctrl->num_entries && !ctrl->entries)
    {
      *error = 1;
      LOG_ERROR ("%s: null block_headers", __FUNCTION__);
      return NULL;
    }

  ptx = (dwg_object_ref **)malloc (ctrl->num_entries
                                   * sizeof (Dwg_Object_Ref *));
  if (ptx)
    {
      BITCODE_BS i;
      *error = 0;
      for (i = 0; i < ctrl->num_entries; i++)
        {
          ptx[i] = ctrl->entries[i];
        }
      return ptx;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Out of memory", __FUNCTION__);
      return NULL;
    }
}

/** Returns number of blocks
  \param[in]  ctrl
  \param[out] error  set to 0 for ok, >0 if not found.
*/
EXPORT BITCODE_BL
dwg_obj_block_control_get_num_entries (
    const dwg_obj_block_control *restrict ctrl, int *restrict error)
{
  if (ctrl)
    {
      *error = 0;
      return ctrl->num_entries;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      return 0L;
    }
}

/** Returns reference to model space block
  \param[in]  ctrl
  \param[out] error  set to 0 for ok, >0 if not found.
*/
dwg_object_ref *
dwg_obj_block_control_get_model_space (
    const dwg_obj_block_control *restrict ctrl, int *restrict error)
{
  if (ctrl)
    {
      *error = 0;
      return ctrl->model_space;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      return NULL;
    }
}

/** Returns reference to paper space block
  \param[in]  ctrl
  \param[out] error  set to 0 for ok, >0 if not found.
*/
dwg_object_ref *
dwg_obj_block_control_get_paper_space (
    const dwg_obj_block_control *restrict ctrl, int *restrict error)
{
  if (ctrl)
    {
      *error = 0;
      return ctrl->paper_space;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty arg", __FUNCTION__);
      return NULL;
    }
}

/*******************************************************************
 *                FUNCTIONS FOR BLOCK_HEADER OBJECT                  *
 ********************************************************************/

/** Get name of the block header (utf-8 encoded)
  \code Usage: char* block_name = dwg_obj_block_header_get_name(hdr, &error);
  \endcode
  \param[in]  hdr
  \param[out] error  set to 0 for ok, >0 if not found.
*/
char *
dwg_obj_block_header_get_name (const dwg_obj_block_header *restrict hdr,
                               int *restrict error)
{
  *error = 0;
  return bit_T_to_utf8 (hdr->name);
}

/** Returns 1st block header present in the dwg file.
    Usually the model space block.
  \code Usage: dwg_obj_block_header = dwg_get_block_header(dwg, &error);
  \endcode
  \param[in]  dwg
  \param[out] error  set to 0 for ok, >0 if not found.
*/
dwg_obj_block_header *
dwg_get_block_header (dwg_data *restrict dwg, int *restrict error)
{
  Dwg_Object *obj;
  Dwg_Object_BLOCK_HEADER *blk;

  *error = 0;
  if (dwg->num_classes > 1000 || dwg->num_objects > 0xfffffff)
    {
      *error = 1;
      return NULL;
    }

  obj = &dwg->object[0];
  while (obj && obj->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      if (obj->size > 0xffff)
        {
          *error = 2;
          return NULL;
        }
      obj = dwg_next_object (obj);
    }
  if (obj && DWG_TYPE_BLOCK_HEADER == obj->fixedtype)
    {
      if (obj->size > 0xffff)
        {
          *error = 2;
          return NULL;
        }
      blk = obj->tio.object->tio.BLOCK_HEADER;
      if (bit_eq_T (blk->name, "*Paper_Space"))
        dwg->pspace_block = obj;
      else if (bit_eq_T (blk->name, "*Model_Space"))
        dwg->mspace_block = obj;
      return blk;
    }
  else
    {
      *error = 3;
      LOG_ERROR ("%s: BLOCK_HEADER not found", __FUNCTION__);
      return NULL;
    }
}

/*******************************************************************
 *                    FUNCTIONS FOR LAYER OBJECT                     *
 ********************************************************************/

/** Get name of the layer (utf-8 encoded)
  \code Usage: char* layer_name = dwg_obj_layer_get_name(layer, &error);
  \endcode
  \param[in]  layer
  \param[out] error  set to 0 for ok, >0 if not found.
*/
char *
dwg_obj_layer_get_name (const dwg_obj_layer *restrict layer,
                        int *restrict error)
{
  const Dwg_Object *obj = dwg_obj_generic_to_object (layer, error);
  if (*error || obj->fixedtype != DWG_TYPE_LAYER)
    {
      *error = 1;
      LOG_ERROR ("%s: arg not a LAYER", __FUNCTION__);
      return NULL;
    }
  *error = 0;
  return bit_T_to_utf8 (layer->name);
}

/** Change name of the layer (utf-8 encoded).
    The result is freshly allocated from the input, so it can be safely
    free'd/deleted.
  \code Usage: error = dwg_obj_layer_set_name(layer, name);
  \endcode
  \param[in]  layer
  \param[in]  name   (utf-8 encoded)
  \param[out] error  set to 0 for ok, >0 if not found.
*/
EXPORT void
dwg_obj_layer_set_name (dwg_obj_layer *restrict layer,
                        const char *restrict name, int *restrict error)
{
  const Dwg_Object *obj = dwg_obj_generic_to_object (layer, error);
  if (*error || obj->fixedtype != DWG_TYPE_LAYER)
    {
      LOG_ERROR ("%s: arg not a LAYER", __FUNCTION__);
      *error = 1;
      return;
    }
  *error = 0;
  layer->name = bit_utf8_to_T (name);
  return;
}

/*******************************************************************
 *           GENERIC FUNCTIONS FOR OTHER TABLE OBJECTS              *
 ********************************************************************/

/** Get number of table entries from the generic table control object.
  \code Usage: char* name = dwg_object_tablectrl_get_num_entries(obj, &error);
  \endcode
  \param[in]  obj    a TABLE_CONTROL dwg_object*
  \param[out] error  set to 0 for ok, >0 if not found.
*/
EXPORT BITCODE_BL
dwg_object_tablectrl_get_num_entries (const dwg_object *restrict obj,
                                      int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT && dwg_obj_is_control (obj))
    {
      // HACK: we can guarantee that num_entries is always the first field.
      Dwg_Object_STYLE_CONTROL *ctrl = obj->tio.object->tio.STYLE_CONTROL;
      *error = 0;
      return ctrl->num_entries;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table control arg %p, type: 0x%x",
                 __FUNCTION__, obj, obj->type);
      return 0;
    }
}

/** Get all table entries from the generic table control object.
  \code Usage: dwg_object_ref **refs = dwg_object_tablectrl_get_entries(obj,
&error); \endcode \param[in]  obj    a TABLE_CONTROL dwg_object* \param[out]
error  set to 0 for ok, >0 if not found.
*/
EXPORT dwg_object_ref **
dwg_object_tablectrl_get_entries (const dwg_object *restrict obj,
                                  int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT && dwg_obj_is_control (obj))
    {
      // HACK: we can guarantee a common layout of the common fields
      Dwg_Object_STYLE_CONTROL *ctrl = obj->tio.object->tio.STYLE_CONTROL;
      return ctrl->entries;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table control arg %p, type: 0x%x",
                 __FUNCTION__, obj, obj->type);
      return NULL;
    }
}

/** Get the nth table entry from the generic table control object.
  \code Usage: dwg_object_ref *ref = dwg_object_tablectrl_get_entry(obj, 0,
&error); \endcode \param[in]  obj    a TABLE_CONTROL dwg_object* \param[in] idx
BITCODE_BS \param[out] error  set to 0 for ok, >0 if not found.
*/
EXPORT dwg_object_ref *
dwg_object_tablectrl_get_entry (const dwg_object *restrict obj,
                                const BITCODE_BS idx, int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT && dwg_obj_is_control (obj))
    {
      // HACK: we can guarantee a common layout of the common fields
      Dwg_Object_STYLE_CONTROL *ctrl = obj->tio.object->tio.STYLE_CONTROL;
      const BITCODE_BS count = ctrl->num_entries;
      if (ctrl->entries && idx < count)
        {
          *error = 0;
          return ctrl->entries[idx];
        }
      else
        {
          *error = 2;
          LOG_ERROR ("%s: idx %d out of bounds %d", __FUNCTION__, idx, count);
          return NULL;
        }
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table control arg %p, type: 0x%x",
                 __FUNCTION__, obj, obj->type);
      return NULL;
    }
}

/** Get the null_handle from the generic table control object.
  \code Usage: dwg_object_ref *ref = dwg_object_tablectrl_get_null_handle(obj,
&error); \endcode \param[in]  obj    a TABLE_CONTROL dwg_object* \param[out]
error  set to 0 for ok, >0 if not found.
*/
EXPORT dwg_object_ref *
dwg_object_tablectrl_get_ownerhandle (const dwg_object *restrict obj,
                                      int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT && dwg_obj_is_control (obj))
    {
      return obj->tio.object->ownerhandle;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table control arg %p, type: 0x%x",
                 __FUNCTION__, obj, obj->type);
      return NULL;
    }
}

/** Get the xdicobjhandle from the generic table control object.
  \code Usage: dwg_object_ref *ref =
dwg_object_tablectrl_get_xdicobjhandle(obj, &error); \endcode \param[in]  obj
a TABLE_CONTROL dwg_object* \param[out] error  set to 0 for ok, >0 if not
found.
*/
EXPORT dwg_object_ref *
dwg_object_tablectrl_get_xdicobjhandle (const dwg_object *restrict obj,
                                        int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT && dwg_obj_is_control (obj))
    {
      return obj->tio.object->xdicobjhandle;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table control arg %p, type: 0x%x",
                 __FUNCTION__, obj, obj->type);
      return NULL;
    }
}

/** Get the objid from the generic table control object.
  \code Usage: objid = dwg_object_tablectrl_get_objid(obj, &error);
  \endcode
  \param[in]  obj    a TABLE_CONTROL dwg_object*
  \param[out] error  set to 0 for ok, >0 if not found.
*/
EXPORT BITCODE_BL
dwg_object_tablectrl_get_objid (const dwg_object *restrict obj,
                                int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT && dwg_obj_is_control (obj))
    {
      return obj->tio.object->objid;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table control arg %p, type: 0x%x",
                 __FUNCTION__, obj, obj->type);
      return 0;
    }
}

/** Returns name of the referenced table entry (as UTF-8). Defaults to ByLayer
    Returns a malloc'd copy if the name had to be converted to UTF-8 (r2007+
    DWG or non-ASCII), else the direct reference to the dwg field or the
    constant "ByLayer".
  \code Usage: char* name = dwg_ref_get_table_name(ref, &error);
  \endcode
  \param[in]  ref     dwg_obj_ref*   A handle
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT char *
dwg_ref_get_table_name (const dwg_object_ref *restrict ref,
                        int *restrict error)
{
  char *name = NULL;
  if (ref->obj)
    name = dwg_obj_table_get_name (ref->obj, error);
  if (!name)
    name = (char *)"ByLayer";
  return name;
}

// TODO: the same for the dwg_tbl_generic obj

/** Get name of the table object entry (utf-8 encoded)
    Returns a malloc'd copy if the name had to be converted to UTF-8 (r2007+
    DWG or non-ASCII), else the direct reference to the dwg field.
    Should not be used for a BLOCK, rather use dwg_handle_name() then.
  \code Usage: char* name = dwg_obj_table_get_name(obj, &error);
  \endcode
  \param[in]  obj    a TABLE dwg_object*
  \param[out] error  set to 0 for ok, >0 if not found.
*/
EXPORT char *
dwg_obj_table_get_name (const dwg_object *restrict obj, int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT
      && (dwg_obj_is_table (
          obj) /* || obj->fixedtype == DWG_TYPE_DICTIONARY */))
    {
      // HACK: we can guarantee that the table name is always the first field,
      // by using COMMON_TABLE_FLAGS.
      // TODO: Dictionary also?
      Dwg_Object_STYLE *table = obj->tio.object->tio.STYLE;
      *error = 0;
      return bit_T_to_utf8 (table->name); // a copy if converted
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid table arg %p, type: 0x%x", __FUNCTION__,
                 obj, obj->type);
      return NULL;
    }
}

/*******************************************************************
 *                    FUNCTIONS FOR GENERIC ENTITY                  *
 ********************************************************************/

/** Returns the entity layer name (as UTF-8), or "0"
    Returns a malloc'd copy if the name had to be converted to UTF-8 (r2007+
    DWG or non-ASCII), else the direct reference to the dwg field or the
    constant "0".
  \code Usage: char* layer = dwg_ent_get_layer_name(ent, &error);
  \endcode
  \param[in]  ent     dwg_obj_ent*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT char *
dwg_ent_get_layer_name (const dwg_obj_ent *restrict ent, int *restrict error)
{
  char *name = NULL;
  Dwg_Object *layer = ent->layer ? ent->layer->obj : NULL;

  *error = 0;
  if (layer)
    name = dwg_obj_table_get_name (layer, error);
  if (!name)
    name = (char *)"0";
  return name;
}

/** Returns the entity linetype name (as UTF-8), or "ByLayer"
    Returns a malloc'd copy if the name had to be converted to UTF-8 (r2007+
    DWG or non-ASCII), else the direct reference to the dwg field or the
    constant "ByLayer".
  \code Usage: char* ltype = dwg_ent_get_ltype_name(ent, &error);
  \endcode
  \param[in]  ent     dwg_obj_ent*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT char *
dwg_ent_get_ltype_name (const dwg_obj_ent *restrict ent, int *restrict error)
{
  char *name = NULL;
  Dwg_Object *ltype = ent->ltype ? ent->ltype->obj : NULL;

  *error = 0;
  if (ltype)
    name = dwg_obj_table_get_name (ltype, error);
  if (!name)
    name = (char *)"ByLayer";
  return name;
}

#ifndef __AFL_COMPILER

/** Returns the entity bitsize
  \code Usage: bitsize = dwg_ent_get_bitsize(ent, &error);
  \endcode
  \param[in]  ent     dwg_obj_ent*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT BITCODE_RL
dwg_ent_get_bitsize (const dwg_obj_ent *restrict ent, int *restrict error)
{
  Dwg_Object *obj = dwg_ent_to_object (ent, error);
  if (!*error)
    {
      return obj->bitsize;
    }
  else
    {
      return 0;
    }
}

/** Returns the number of entity EED structures
See dwg_object_to_entity how to get the ent.
  \code Usage: int num_eed = dwg_ent_get_num_eed(ent,&error);
  \endcode
  \param[in]  ent     dwg_obj_ent*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT BITCODE_BL
dwg_ent_get_num_eed (const dwg_obj_ent *restrict ent, int *restrict error)
{
  if (!ent)
    {
      *error = 1;
      return 0;
    }
  *error = 0;
  return ent->num_eed;
}
/** Returns the nth EED structure.
  \code Usage: dwg_entity_eed *eed = dwg_ent_get_eed(ent,0,&error);
  \endcode
  \param[in]  ent    dwg_obj_ent*
  \param[in]  idx  [0 - num_eed-1]
  \param[out] error  set to 0 for ok, 1 if ent == NULL or 2 if idx out of
  bounds.
*/
EXPORT dwg_entity_eed *
dwg_ent_get_eed (const dwg_obj_ent *restrict ent, const BITCODE_BL idx,
                 int *restrict error)
{
  if (!ent)
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid ent", __FUNCTION__);
      return NULL;
    }
  else if (idx >= ent->num_eed)
    {
      *error = 2;
      return NULL;
    }
  else
    {
      *error = 0;
      return &ent->eed[idx];
    }
}

/** Returns the data union of the nth EED structure.
  \code Usage: dwg_entity_eed_data *eed = dwg_ent_get_eed_data(ent,0,&error);
  \endcode
  \param[in]  ent    dwg_obj_ent*
  \param[in]  idx  [0 - num_eed-1]
  \param[out] error  set to 0 for ok, 1 if ent == NULL or 2 if idx out of
  bounds.
*/
dwg_entity_eed_data *
dwg_ent_get_eed_data (const dwg_obj_ent *restrict ent, const BITCODE_BL idx,
                      int *restrict error)
{
  if (!ent)
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid ent", __FUNCTION__);
      return NULL;
    }
  else if (idx >= ent->num_eed)
    {
      *error = 2;
      return NULL;
    }
  else
    {
      *error = 0;
      return ent->eed[idx].data;
    }
}

#endif /* __AFL_COMPILER */

#define _BODY_FIELD(ent, field)                                               \
  *error = 0;                                                                 \
  return ent->field

#ifndef __AFL_COMPILER

EXPORT const Dwg_Color *
dwg_ent_get_color (const dwg_obj_ent *restrict ent, int *restrict error)
{
  if (!ent)
    {
      *error = 1;
      return NULL;
    }
  *error = 0;
  return &(ent->color);
}

EXPORT BITCODE_B
dwg_ent_get_picture_exists (const dwg_obj_ent *restrict ent,
                            int *restrict error)
{
  _BODY_FIELD (ent, preview_exists);
}

EXPORT BITCODE_BLL
dwg_ent_get_picture_size (const dwg_obj_ent *restrict ent,
                          int *restrict error) // before r2007 only RL
{
  _BODY_FIELD (ent, preview_size);
}

EXPORT BITCODE_TF
dwg_ent_get_picture (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, preview);
}

EXPORT BITCODE_BB
dwg_ent_get_entmode (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, entmode);
}

EXPORT BITCODE_BL
dwg_ent_get_num_reactors (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, num_reactors);
}

EXPORT BITCODE_B
dwg_ent_get_is_xdic_missing (const dwg_obj_ent *restrict ent,
                             int *restrict error) // r2004+
{
  _BODY_FIELD (ent, is_xdic_missing);
}

EXPORT BITCODE_B
dwg_ent_get_isbylayerlt (const dwg_obj_ent *restrict ent,
                         int *restrict error) // r13-r14 only
{
  _BODY_FIELD (ent, isbylayerlt);
}

EXPORT BITCODE_B
dwg_ent_get_nolinks (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, nolinks);
}

EXPORT double
dwg_ent_get_linetype_scale (const dwg_obj_ent *restrict ent,
                            int *restrict error)
{
  _BODY_FIELD (ent, ltype_scale);
}

EXPORT BITCODE_BB
dwg_ent_get_linetype_flags (const dwg_obj_ent *restrict ent,
                            int *restrict error) // r2000+
{
  _BODY_FIELD (ent, ltype_flags);
}

EXPORT BITCODE_BB
dwg_ent_get_plotstyle_flags (const dwg_obj_ent *restrict ent,
                             int *restrict error) // r2000+
{
  _BODY_FIELD (ent, plotstyle_flags);
}

EXPORT BITCODE_BB
dwg_ent_get_material_flags (const dwg_obj_ent *restrict ent,
                            int *restrict error) // r2007+
{
  _BODY_FIELD (ent, material_flags);
}

EXPORT BITCODE_RC
dwg_ent_get_shadow_flags (const dwg_obj_ent *restrict ent,
                          int *restrict error) // r2007+
{
  _BODY_FIELD (ent, shadow_flags);
}

EXPORT BITCODE_B
dwg_ent_has_full_visualstyle (dwg_obj_ent *restrict ent,
                              int *restrict error) // r2010+
{
  _BODY_FIELD (ent, has_full_visualstyle);
}

EXPORT BITCODE_B
dwg_ent_has_face_visualstyle (dwg_obj_ent *restrict ent,
                              int *restrict error) // r2010+
{
  _BODY_FIELD (ent, has_face_visualstyle);
}

EXPORT BITCODE_B
dwg_ent_has_edge_visualstyle (dwg_obj_ent *restrict ent,
                              int *restrict error) // r2010+
{
  _BODY_FIELD (ent, has_edge_visualstyle);
}

EXPORT BITCODE_BS
dwg_ent_get_invisible (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, invisible);
}

EXPORT BITCODE_RC
dwg_ent_get_linewt (const dwg_obj_ent *restrict ent,
                    int *restrict error) // r2000+
{
  _BODY_FIELD (ent, linewt);
}

// TODO: dwg_object_ref* or dwg_handle*, not handle
EXPORT dwg_object_ref *
dwg_ent_get_ownerhandle (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, ownerhandle);
}

EXPORT dwg_object_ref **
dwg_ent_get_reactors (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, reactors);
}

EXPORT dwg_object_ref *
dwg_ent_get_xdicobjhandle (const dwg_obj_ent *restrict ent,
                           int *restrict error)
{
  _BODY_FIELD (ent, xdicobjhandle);
}

EXPORT dwg_object_ref *
dwg_ent_get_prev_entity (const dwg_obj_ent *restrict ent,
                         int *restrict error) // r13-r2000
{
  _BODY_FIELD (ent, prev_entity);
}

EXPORT dwg_object_ref *
dwg_ent_get_next_entity (const dwg_obj_ent *restrict ent,
                         int *restrict error) // r13-r2000
{
  _BODY_FIELD (ent, next_entity);
}

EXPORT dwg_object_ref *
dwg_ent_get_layer (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, layer);
}

EXPORT dwg_object_ref *
dwg_ent_get_ltype (const dwg_obj_ent *restrict ent, int *restrict error)
{
  _BODY_FIELD (ent, ltype);
}

EXPORT dwg_object_ref *
dwg_ent_get_material (const dwg_obj_ent *restrict ent,
                      int *restrict error) // r2007+
{
  _BODY_FIELD (ent, material);
}

EXPORT dwg_object_ref *
dwg_ent_get_plotstyle (const dwg_obj_ent *restrict ent,
                       int *restrict error) // r2000+
{
  _BODY_FIELD (ent, plotstyle);
}

EXPORT dwg_object_ref *
dwg_ent_get_full_visualstyle (const dwg_obj_ent *restrict ent,
                              int *restrict error) // r2010+
{
  _BODY_FIELD (ent, full_visualstyle);
}

EXPORT dwg_object_ref *
dwg_ent_get_face_visualstyle (const dwg_obj_ent *restrict ent,
                              int *restrict error) // r2010+
{
  _BODY_FIELD (ent, face_visualstyle);
}

EXPORT dwg_object_ref *
dwg_ent_get_edge_visualstyle (const dwg_obj_ent *restrict ent,
                              int *restrict error) // r2010+
{
  _BODY_FIELD (ent, edge_visualstyle);
}

// accepts utf-8 string
EXPORT int
dwg_ent_set_ltype (dwg_obj_ent *restrict ent, const char *restrict name)
{
  int error = 0;
  // check given handle (to the ltype tablerecord)
  Dwg_Data *dwg = ent->dwg;
  BITCODE_H lt_ref = dwg_find_tablehandle (dwg, name, "LTYPE");
  if (!lt_ref)
    {
      if (!dwg_is_valid_name_u8 (dwg, name))
        {
          LOG_WARN ("Invalid symbol table record name \"%s\"\n", name);
          return 2; // invalid name
        }
      return 1; // not found
    }
  if (!ent->ltype || lt_ref->absolute_ref != ent->ltype->absolute_ref)
    {
      // TODO preR13
      if (!strcasecmp (name, "BYLAYER"))
        {
          ent->isbylayerlt = 1;
          ent->ltype_flags = 0;
        }
      else if (!strcasecmp (name, "BYBLOCK"))
        {
          ent->isbylayerlt = 0;
          ent->ltype_flags = 1;
        }
      else if (!strcasecmp (name, "CONTINUOUS"))
        {
          ent->isbylayerlt = 0;
          ent->ltype_flags = 2;
        }
      else
        {
          ent->isbylayerlt = 0;
          ent->ltype_flags = 3;
          // set ltype tablerecord if not one the 3 builtins
          ent->ltype = dwg_add_handleref (dwg, 5, lt_ref->absolute_ref, NULL);
        }
    }
  return error;
}

#endif /* __AFL_COMPILER */

/** Returns dwg_object* from dwg_obj_ent*
  \code Usage: dwg_object* obj = dwg_obj_ent_to_object(ent, &error);
  \endcode
  \param[in]  obj     dwg_obj_ent*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
dwg_object *
dwg_ent_to_object (const dwg_obj_ent *restrict obj, int *restrict error)
{
  dwg_data *dwg;
  dwg_object *retval;
  dwg = obj->dwg;
  if (obj->objid >= dwg->num_objects)
    {
      *error = 1;
      return NULL;
    }
  retval = &dwg->object[obj->objid];
  if (retval->supertype == DWG_SUPERTYPE_ENTITY)
    {
      *error = 0;
      return retval;
    }
  else
    {
      *error = 1;
      return NULL;
    }
}

/** Returns dwg_object* from any dwg_ent_*, the parent of the parent.
  \code Usage: dwg_object* obj = dwg_ent_generic_to_object(_obj, &error);
  \endcode
  \param[in]  _obj     dwg_ent_generic* (line, circle, ...)
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
dwg_object *
dwg_ent_generic_to_object (const void *restrict _obj, int *restrict error)
{
  return dwg_obj_generic_to_object (_obj, error);
}

Dwg_Data *
dwg_obj_generic_dwg (const void *restrict _obj, int *restrict error)
{
  dwg_obj_generic *o = (dwg_obj_generic *)_obj;
  return (o && o->parent && o->parent->dwg) ? o->parent->dwg : NULL;
}

/** Returns dwg_obj_ent* from any dwg_ent_* entity
  \code Usage: dwg_obj_ent* ent = dwg_ent_generic_parent(_ent, &error);
  \endcode
  \param[in]  ent     dwg_ent_generic* (line, circle, ...)
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
dwg_obj_ent *
dwg_ent_generic_parent (const void *restrict ent, int *restrict error)
{
  const dwg_ent_generic *xent = (const dwg_ent_generic *)ent;
  if (xent && xent->parent)
    {
      dwg_obj_ent *retval = xent->parent;
      *error = 0;
      return retval;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Empty or invalid obj", __FUNCTION__);
      return NULL;
    }
}

/** Returns dwg_obj_ent* from dwg object
  \code Usage : dwg_obj_ent* ent = dwg_object_to_entity(obj, &error);
  \endcode
  \param obj   dwg_object*
  \param error
*/
dwg_obj_ent *
dwg_object_to_entity (dwg_object *restrict obj, int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_ENTITY)
    {
      *error = 0;
      return obj->tio.entity;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Empty or invalid obj", __FUNCTION__);
      return NULL;
    }
}

/*******************************************************************
 *                    FUNCTIONS FOR DWG                             *
 ********************************************************************/

/** Returns the number of classes or 0
  \code Usage: unsigned num_classes = dwg_get_num_classes(dwg);
  \endcode
  \param[in]  dwg   dwg_data*
*/
unsigned int
dwg_get_num_classes (const dwg_data *dwg)
{
  if (!dwg)
    return 0;
  return dwg->num_classes;
}

/** Returns the nth class or NULL
  \code Usage: dwg_object* obj = dwg_get_object(dwg, 0);
  \endcode
  \param[in]  dwg   dwg_data*
  \param[in]  idx
*/
dwg_class *
dwg_get_class (const dwg_data *dwg, unsigned int idx)
{
  if (!dwg)
    return NULL;
  return (idx < dwg->num_classes) ? &dwg->dwg_class[idx] : NULL;
}

/** Returns the nth object or NULL
  \code Usage: dwg_object* obj = dwg_get_object(dwg, 0);
  \endcode
  \param[in]  dwg   dwg_data*
  \param[in]  idx
*/
dwg_object *
dwg_get_object (dwg_data *dwg, const BITCODE_BL idx)
{
  if (!dwg)
    return NULL;
  return (idx < dwg->num_objects) ? &dwg->object[idx] : NULL;
}

/** Returns object from absolute reference or NULL
  \code Usage: dwg_object* obj = dwg_absref_get_object(dwg, absref);
  \endcode
  \param[in]  dwg
  \param[in]  absref
*/
dwg_object *
dwg_absref_get_object (const dwg_data *dwg, const BITCODE_BL absref)
{
  if (absref)
    return dwg_resolve_handle (dwg, absref);
  else
    return NULL;
}

/*******************************************************************
 *                    FUNCTIONS FOR DWG OBJECT                       *
 ********************************************************************/

/** Returns the object bitsize or 0
  \code Usage: bitsize = dwg_object_get_bitsize(obj);
  \endcode
  \param[in]  obj   dwg_object*
*/
EXPORT BITCODE_RL
dwg_object_get_bitsize (const dwg_object *obj)
{
  return obj ? obj->bitsize : 0;
}

/** Returns the global idx/objid in the list of all objects.
    This is the same as a dwg_handle absolute_ref value.
    \sa dwg_obj_get_objid

  \code Usage: int idx = dwg_object_get_index(obj, &error);
  \endcode
  \param[in]  obj     dwg_object*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT BITCODE_BL
dwg_object_get_index (const dwg_object *restrict obj, int *restrict error)
{
  *error = 0;
  return obj->index;
}

/** Returns dwg_handle* from dwg_object*
  \code Usage: dwg_handle* handle = dwg_object_get_handle(obj, &error);
  \endcode
  \param[in]  obj     dwg_object*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
dwg_handle *
dwg_object_get_handle (dwg_object *restrict obj, int *restrict error)
{
  *error = 0;
  return &(obj->handle);
}

/** Returns the dwg object type, see \ref DWG_OBJECT_TYPE "enum
DWG_OBJECT_TYPE". With types > 500 you need to check the dxfname instead, or
check fixedtype. \sa dwg_object_get_dxfname \sa dwg_get_fixedtype \code Usage:
  int type = dwg_object_get_type(obj);
  if (type > 500) dxfname = dwg_object_get_dxfname(obj);
  \endcode
  \param[in]  obj   dwg_object*
*/
EXPORT int
dwg_object_get_type (const dwg_object *obj)
{
  if (obj)
    {
      return obj->type;
    }
  else
    {
      LOG_ERROR ("%s: empty ref", __FUNCTION__);
      return -1;
    }
}

/** Returns the fixed dwg object type, see \ref DWG_OBJECT_TYPE "enum
DWG_OBJECT_TYPE". \sa dwg_object_get_type \code Usage: int type =
dwg_object_get_type(obj); if (type > 500) dxfname =
dwg_object_get_fixedtype(obj); \endcode \param[in]  obj   dwg_object*
*/
EXPORT int
dwg_object_get_fixedtype (const dwg_object *obj)
{
  if (obj)
    {
      return obj->fixedtype;
    }
  else
    {
      LOG_ERROR ("%s: empty ref", __FUNCTION__);
      return -1;
    }
}

/** Returns the object dxfname as ASCII string. Since r2007 utf8 encoded, but
    we haven't seen unicode names for the dxfname yet.
  \code Usage: const char* name = dwg_object_get_dxfname(obj);
  \endcode
  \param obj dwg_object*
*/
char *
dwg_object_get_dxfname (const dwg_object *obj)
{
  if (obj)
    {
      return obj->dxfname;
    }
  else
    {
      LOG_ERROR ("%s: empty ref", __FUNCTION__);
      return NULL;
    }
}

/*******************************************************************
 *                    FUNCTIONS FOR DWG OBJECT SUBCLASSES           *
 ********************************************************************/

/** This is the same as \sa dwg_object_get_index */
EXPORT BITCODE_BL
dwg_obj_get_objid (const dwg_obj_obj *restrict obj, int *restrict error)
{
  _BODY_FIELD (obj, objid);
}

/** Returns the number of object EED structures.
  \code Usage: int num_eed = dwg_obj_get_num_eed(ent, &error);
  \endcode
  \param[in]  obj     dwg_obj_obj*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT BITCODE_BL
dwg_obj_get_num_eed (const dwg_obj_obj *restrict obj, int *restrict error)
{
  return obj->num_eed;
}
/** Returns the nth EED structure.
  \code Usage: dwg_entity_eed *eed = dwg_obj_get_eed(obj,0,&error);
  \endcode
  \param[in]  obj    dwg_obj_obj*
  \param[in]  idx  [0 - num_eed-1]
  \param[out] error  set to 0 for ok, 1 if obj == NULL or 2 if index out of
bounds.
*/
dwg_entity_eed *
dwg_obj_get_eed (const dwg_obj_obj *restrict obj, const BITCODE_BL idx,
                 int *restrict error)
{
  if (idx >= obj->num_eed)
    {
      *error = 2;
      return NULL;
    }
  else
    {
      *error = 0;
      return &obj->eed[idx];
    }
}

/** Returns the data union of the nth EED structure.
  \code Usage: dwg_entity_eed_data *eed = dwg_obj_get_eed_data(obj,0,&error);
  \endcode
  \param[in]  obj    dwg_obj_obj*
  \param[in]  idx  [0 - num_eed-1]
  \param[out] error  set to 0 for ok, 1 if obj == NULL or 2 if index out of
bounds.
*/
dwg_entity_eed_data *
dwg_obj_get_eed_data (const dwg_obj_obj *restrict obj, const BITCODE_BL idx,
                      int *restrict error)
{
  if (!obj)
    {
      *error = 1;
      LOG_ERROR ("%s: empty or invalid obj", __FUNCTION__);
      return NULL;
    }
  else if (idx >= obj->num_eed)
    {
      *error = 2;
      return NULL;
    }
  else
    {
      *error = 0;
      return obj->eed[idx].data;
    }
}

EXPORT BITCODE_H
dwg_obj_get_ownerhandle (const dwg_obj_obj *restrict obj, int *restrict error)
{
  _BODY_FIELD (obj, ownerhandle);
}
EXPORT BITCODE_BL
dwg_obj_get_num_reactors (const dwg_obj_obj *restrict obj, int *restrict error)
{
  _BODY_FIELD (obj, num_reactors);
}
EXPORT BITCODE_H *
dwg_obj_get_reactors (const dwg_obj_obj *restrict obj, int *restrict error)
{
  _BODY_FIELD (obj, reactors);
}
EXPORT BITCODE_H
dwg_obj_get_xdicobjhandle (const dwg_obj_obj *restrict obj,
                           int *restrict error)
{
  _BODY_FIELD (obj, xdicobjhandle);
}
/* r2004+ */
EXPORT BITCODE_B
dwg_obj_get_is_xdic_missing (const dwg_obj_obj *restrict obj,
                             int *restrict error)
{
  _BODY_FIELD (obj, is_xdic_missing);
}
/* r2013+ */
EXPORT BITCODE_B
dwg_obj_get_has_ds_binary_data (const dwg_obj_obj *restrict obj,
                                int *restrict error)
{
  _BODY_FIELD (obj, has_ds_data);
}
EXPORT Dwg_Handle *
dwg_obj_get_handleref (const dwg_obj_obj *restrict obj, int *restrict error)
{
  _BODY_FIELD (obj, handleref);
}

/** Returns dwg_obj_obj* from dwg_object*
  \code Usage: dwg_obj_obj ent = dwg_object_to_object(obj, &error);
  \endcode
  \param[in]  obj   dwg_object*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT dwg_obj_obj *
dwg_object_to_object (dwg_object *restrict obj, int *restrict error)
{
  if (obj->supertype == DWG_SUPERTYPE_OBJECT)
    {
      *error = 0;
      return obj->tio.object;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Empty or invalid obj", __FUNCTION__);
      return NULL;
    }
}

/** Returns dwg_object* from dwg_obj_obj*
  \code Usage: dwg_object* obj = dwg_obj_obj_to_object(_obj, &error);
  \endcode
  \param[in]  obj     dwg_obj_obj*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT dwg_object *
dwg_obj_obj_to_object (const dwg_obj_obj *restrict obj, int *restrict error)
{
  dwg_data *dwg;
  dwg_object *retval;

  dwg = obj->dwg;
  if (!dwg)
    {
      *error = 1;
      return NULL;
    }
  if (obj->objid >= dwg->num_objects)
    {
      *error = 1;
      return NULL;
    }
  retval = &dwg->object[obj->objid];
  if (retval->supertype == DWG_SUPERTYPE_OBJECT)
    {
      *error = 0;
      return retval;
    }
  else
    {
      *error = 1;
      return NULL;
    }
}

/** Returns dwg_object* from any dwg_obj_*
  \code Usage: dwg_object* obj = dwg_obj_generic_to_object(_obj, &error);
  \endcode
  \param[in]  _vobj   dwg_obj_generic* (layer, block_header, xrecord, ...)
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT dwg_object *
dwg_obj_generic_to_object (const void *restrict _vobj, int *restrict error)
{
  const dwg_obj_generic *_obj = (const dwg_obj_generic *)_vobj;
  if (_obj && _obj->parent)
    {
      dwg_data *dwg = _obj->parent->dwg;
      dwg_object *retval = dwg ? &dwg->object[_obj->parent->objid] : NULL;
      if (!dwg || _obj->parent->objid >= dwg->num_objects
          || dwg->header.version > R_AFTER)
        {
          *error = 1;
          LOG_ERROR ("%s: Invalid obj", __FUNCTION__);
          return NULL;
        }
      *error = 0;
      loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
      return retval;
    }
  else
    {
      *error = 1;
      // LOG_ERROR("%s: Empty or invalid obj", __FUNCTION__);
      return NULL;
    }
}

/** Returns the handle value for any dwg_obj_*
  \code Usage: handle = dwg_obj_generic_handlevalue(_obj);
  \endcode
  \return The handle value or 0;
  \param[in]  _obj   dwg_obj_generic* (layer, block_header, xrecord, ...) as
void
* to avoid casts.
*/
EXPORT BITCODE_RLL
dwg_obj_generic_handlevalue (void *_obj)
{
  int error;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  if (!error)
    return obj->handle.value;
  else
    return 0UL;
}

/** Returns dwg_obj_obj* from any dwg_obj_*
  \code Usage: dwg_obj_obj* obj = dwg_obj_generic_parent(_obj, &error);
  \endcode
  \param[in]  _vobj   dwg_obj_generic* (layer, block_header, xrecord, ...)
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT dwg_obj_obj *
dwg_obj_generic_parent (const void *restrict _vobj, int *restrict error)
{
  const dwg_obj_generic *_obj = (const dwg_obj_generic *)_vobj;
  if (_obj && _obj->parent)
    {
      dwg_obj_obj *retval = _obj->parent;
      *error = 0;
      return retval;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: Empty or invalid obj", __FUNCTION__);
      return NULL;
    }
}

/*******************************************************************
 *                    FUNCTIONS FOR DWG OBJECT REF                  *
 ********************************************************************/

/** Returns object from reference or NULL
  \code Usage: dwg_object obj = dwg_ref_get_object(ref, &error);
  \endcode
  \param[in]  ref     dwg_object_ref*
  \param[out] error   int*, is set to 0 for ok, 1 or 2 on error
*/
EXPORT dwg_object *
dwg_ref_get_object (const dwg_object_ref *restrict ref, int *restrict error)
{
  if (ref)
    {
      if (!ref->obj)
        {
          /* It is not possible to get the dwg from the ref only, only from an
             obj. The caller has to call the code below: */
          /* Dwg_Data *dwg = ;
          ref->obj = dwg_resolve_handle (dwg, ref->absolute_ref);
          if (!ref->obj) {
          */
          *error = 2;
          // LOG_ERROR ("%s: empty ref", __FUNCTION__);
          // }
        }
      *error = 0;
      return ref->obj;
    }
  else
    {
      *error = 1;
      LOG_ERROR ("%s: empty ref", __FUNCTION__);
      return NULL;
    }
}

/* Returns the absolute handle reference, to be looked up
   in dwg->object_refs[]
  \code Usage: BITCODE_BL ref = dwg_ref_get_absref(obj, &error);
  \endcode
  \param[in]  ref   dwg_object_ref*
  \param[out] error   int*, is set to 0 for ok, 1 on error
*/
EXPORT BITCODE_BL
dwg_ref_get_absref (const dwg_object_ref *restrict ref, int *restrict error)
{
  return ref->absolute_ref;
}

/* This was previously in encode and out_dxf, but since out_dxf needs it for
   r2013+ 3DSOLIDs and --disable-write is still an option, we need to move it
   here. A global acis_data_idx is needed, since encr_acis_data is split into
   blocks, but acis_data is a single stream, so we need to keep track of the
   current position.
 */
EXPORT char *
dwg_encrypt_SAT1 (BITCODE_BL blocksize, BITCODE_RC *restrict acis_data,
                  int *restrict acis_data_idx)
{
  BITCODE_RC *encr_sat_data = (BITCODE_RC *)calloc (blocksize + 1, 1);
  int i;
  if (!encr_sat_data)
    return NULL;
  // acis_data is a NUL-terminated SAT text: never read past its end
  for (i = 0; i < (int)blocksize && acis_data[i]; i++)
    {
      if (acis_data[i] <= 32)
        encr_sat_data[i] = acis_data[i];
      else
        encr_sat_data[i] = 159 - acis_data[i];
    }
  *acis_data_idx = i;
  return (char *)encr_sat_data;
}

/* check for valid symbol table record name.
   names can be up to 255 characters long and can contain letters,
   digits, and the following special characters:
   dollar sign ($), hyphen (-), and underscore (_).
   utf-8 string.
   check if in codepage
*/
EXPORT bool
dwg_is_valid_name_u8 (Dwg_Data *restrict dwg, const char *restrict name)
{
  Dwg_Version_Type version = dwg->header.version;
  const Dwg_Codepage cp = (const Dwg_Codepage)dwg->header.codepage;
  BITCODE_TU wstr;
  size_t wlen;
#ifndef HAVE_NONNULL
  if (!name)
    return false;
#endif
  if (!*name || strlen (name) > 255)
    return false;
  // decode utf-8, check wide-chars
  wstr = bit_utf8_to_TU ((char *)name, 0);
  wlen = bit_wcs2nlen (wstr, 255);
  if (wlen > 255 || !wlen)
    goto fail;
  for (size_t i = 0; i < wlen; i++)
    {
      uint16_t c = wstr[i];
      if (i == 0 && c == '*')
        continue;
      if (version < R_13 &&
#ifdef HAVE_WCTYPE_H
          iswlower (c)
#else
          c < 128 && islower (c)
#endif
      )
        goto fail;
      if (c < 128)
        {
          if (!(c == '$' || c == '_' || c == '-' || isalnum (c)))
            goto fail;
          else
            continue;
        }
      else if (dwg_codepage_isasian (cp))
        {
          // reverse lookup in the cp for the cp index, and then check this
          // for alnum
          uint16_t idx = dwg_codepage_wc (cp, c);
          if (!dwg_codepage_isalnum (cp, idx))
            goto fail;
        }
      else
        {
          uint8_t idx = dwg_codepage_c (cp, c);
          if (!dwg_codepage_isalnum (cp, idx))
            goto fail;
        }
    }
  free (wstr);
  return true;
fail:
  free (wstr);
  return false;
}

/* check for valid symbol table record name.
   names can be up to 255 characters long and can contain letters,
   digits, and the following special characters:
   dollar sign ($), hyphen (-), and underscore (_).
   native TV or TU string.
   check if each char in codepage.
*/
EXPORT bool
dwg_is_valid_name (Dwg_Data *restrict dwg, const char *restrict name)
{
  Dwg_Version_Type version = dwg->header.version;
  const Dwg_Codepage cp = (const Dwg_Codepage)dwg->header.codepage;
#ifndef HAVE_NONNULL
  if (!name)
    return false;
#endif
  if (dwg->header.from_version < R_2007)
    {
      bool isasian = dwg_codepage_isasian (cp);
      if (!*name || strlen (name) > 255)
        return false;
      if (*name == '*') // valid at the beginning
        name++;

      while (*name)
        {
          uint16_t c = (unsigned char)*name;
          name++;
          if (version < R_13 && c < 128 && islower (c))
            return false;
          if (c > 127 && isasian)
            {
              c = (c << 8) + (unsigned char)*name++;
            }
          if (!(c == '$' || c == '_' || c == '-'
                || dwg_codepage_isalnum (cp, c)))
            return false;
        }
      return true;
    }
  else // TU string
    {
      BITCODE_TU wstr = (BITCODE_TU)name;
      size_t wlen = bit_wcs2nlen (wstr, 255);
      if (wlen > 255 || !wlen)
        return false;
      for (size_t i = 0; i < wlen; i++)
        {
          uint16_t c = wstr[i];
          if (i == 0 && c == '*')
            continue;
          if (version < R_13 &&
#ifdef HAVE_WCTYPE_H
              iswlower (c)
#else
              c < 128 && islower (c)
#endif
          )
            return false;
          // check if char in target codepage
          if (!(c == '$' || c == '_' || c == '-'
                || dwg_codepage_isalnum (cp, c)))
            return false;
        }
    }
  return true;
}

/* utf-8? string without lowercase letters, space or ! */
EXPORT bool
dwg_is_valid_tag (const char *tag)
{
#ifndef HAVE_NONNULL
  if (!tag)
    return false;
#endif
  if (strchr (tag, ' ') || strchr (tag, '!') || strlen (tag) > 256)
    return false;
#ifdef HAVE_WCTYPE_H
  {
    // decode utf-8, check wide-chars (but only in current locale!)
    BITCODE_TU wstr = bit_utf8_to_TU ((char *)tag, 0);
    size_t len = bit_wcs2nlen (wstr, 256);
    if (len > 256 || !len)
      goto fail1;
    for (size_t i = 0; i < len; i++)
      {
        uint16_t c = wstr[i];
        // any character but space and !, as AutoCAD
        if (c == ' ' || c == '!')
          goto fail1;
      }
    free (wstr);
    return true;
  fail1:
    free (wstr);
    return false;
  }
#else
  // only ascii support, no wctype nor maxlen checks
  // any character but space and !, as AutoCAD. Reject the empty tag.
  {
    uint8_t c;
    if (!*tag)
      return false;
    while ((c = *tag++))
      {
        if (c == ' ' || c == '!')
          return false;
      }
  }
  return true;
#endif
}

/********************************************************************
 *                    FUNCTIONS FOR ADDING OBJECTS                  *
 ********************************************************************/

// #ifdef USE_WRITE
#define NEW_OBJECT(dwg, obj)                                                  \
  {                                                                           \
    BITCODE_BL idx = dwg->num_objects;                                        \
    if (dwg_add_object (dwg) < 0)                                             \
      dwg_resolve_objectrefs_silent (dwg);                                    \
    /* its new refs have no ref->obj yet: resolve them before writing.        \
       Not 1, a lookup would resolve all refs then (GH #1700) */              \
    if (!dwg->dirty_refs)                                                     \
      dwg->dirty_refs = 2;                                                    \
    obj = &dwg->object[idx];                                                  \
    dwg->cur_index++;                                                         \
    obj->supertype = DWG_SUPERTYPE_OBJECT;                                    \
    obj->tio.object                                                           \
        = (Dwg_Object_Object *)calloc (1, sizeof (Dwg_Object_Object));        \
    obj->tio.object->objid = obj->index;                                      \
    obj->tio.object->dwg = dwg;                                               \
  }

// returns BLOCK_HEADER owner for generic entity from ent->ownerhandle.
EXPORT Dwg_Object_BLOCK_HEADER *
dwg_entity_owner (const void *_ent)
{
  int error;
  Dwg_Object *ent = dwg_ent_generic_to_object (_ent, &error);
  Dwg_Object_Ref *owner;
  Dwg_Object *hdr;
  Dwg_Data *dwg = ent->parent;
  int iter = 0;

  if (error || !ent || ent->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  dwg = ent->parent;
  owner = ent->tio.entity->ownerhandle;
  hdr = dwg_ref_object (dwg, owner);
hdr_again:
  if (!hdr || hdr->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      if (iter)
        return NULL;
      if (ent->tio.entity->entmode == 2)
        {
          iter++;
          hdr = dwg_ref_object (dwg, dwg->header_vars.BLOCK_RECORD_MSPACE);
          goto hdr_again;
        }
      else if (ent->tio.entity->entmode == 1)
        {
          iter++;
          hdr = dwg_ref_object (dwg, dwg->header_vars.BLOCK_RECORD_PSPACE);
          goto hdr_again;
        }
      return NULL;
    }
  else
    return hdr->tio.object->tio.BLOCK_HEADER;
}

static void
add_ent_reactor (Dwg_Object_Entity *obj, BITCODE_RLL absolute_ref)
{
  if (obj->num_reactors)
    {
      obj->num_reactors++;
      obj->reactors = (BITCODE_H *)realloc (
          obj->reactors, obj->num_reactors * sizeof (BITCODE_H));
    }
  else
    {
      obj->num_reactors = 1;
      obj->reactors = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
    }
  obj->reactors[obj->num_reactors - 1]
      = dwg_add_handleref (obj->dwg, 4, absolute_ref, NULL);
}

static void
add_obj_reactor (Dwg_Object_Object *obj, BITCODE_RLL absolute_ref)
{
  if (obj->num_reactors)
    {
      obj->num_reactors++;
      obj->reactors = (BITCODE_H *)realloc (
          obj->reactors, obj->num_reactors * sizeof (BITCODE_H));
    }
  else
    {
      obj->num_reactors = 1;
      obj->reactors = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
    }
  obj->reactors[obj->num_reactors - 1]
      = dwg_add_handleref (obj->dwg, 4, absolute_ref, NULL);
}

/* GH #1137: an add failed. Logs the error, and keeps it as the last error
   of the dwg, if known, for dwg_last_error() and dwg_last_errmsg(). */
static void ATTRIBUTE_FORMAT (3, 4)
    api_add_error (Dwg_Data *restrict dwg, const int error,
                   const char *restrict fmt, ...)
{
  char buf[512];
  va_list args;
  va_start (args, fmt);
  vsnprintf (buf, sizeof (buf), fmt, args);
  va_end (args);
  if (dwg)
    {
      free (dwg->last_errmsg);
      dwg->last_error = error;
      dwg->last_errmsg = strdup (buf);
    }
  LOG_ERROR ("%s", buf);
}

/* The dwg of the owner block, or NULL. */
static Dwg_Data *
api_blkhdr_dwg (const Dwg_Object_BLOCK_HEADER *restrict blkhdr)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
  return hdr && !err ? hdr->parent : NULL;
}

// check if radian or degree, need to normalize.
// max observed angle: 10.307697 in some ELLIPSE.end_angle
#define ADD_CHECK_ANGLE(angle)                                                \
  if (isnan (angle))                                                          \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid %s: NaN",        \
                     #angle);                                                 \
      return NULL;                                                            \
    }                                                                         \
  if (fabs (angle) > 12.0)                                                    \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,                           \
                     "Invalid %s: %f needs to "                               \
                     "be radian (%f)",                                        \
                     #angle, angle, deg2rad (angle));                         \
      return NULL;                                                            \
    }                                                                         \
  if (fabs (angle) > M_PI)                                                    \
    {                                                                         \
      const double old = angle;                                               \
      while (angle > M_PI)                                                    \
        angle -= (M_PI * 2.0);                                                \
      while (angle < -M_PI)                                                   \
        angle += (M_PI * 2.0);                                                \
      LOG_WARN ("Bad angle %s: %f normalized "                                \
                "to %f",                                                      \
                #angle, old, angle);                                          \
    }

#define ADD_CHECK_3DPOINT(pt)                                                 \
  if (isnan (pt->x) || isnan (pt->y) || isnan (pt->z))                        \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid %s: NaN", #pt);  \
      return NULL;                                                            \
    }
#define ADD_CHECK_2DPOINT(pt)                                                 \
  if (isnan (pt->x) || isnan (pt->y))                                         \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid %s: NaN", #pt);  \
      return NULL;                                                            \
    }
#define ADD_CHECK_DOUBLE(dbl)                                                 \
  if (isnan (dbl))                                                            \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid %s: NaN", #dbl); \
      return NULL;                                                            \
    }

/* Convert UTF-8 strings to BITCODE_T fields. Stored unconverted as UTF-8,
   the writers convert it to the target encoding. */
EXPORT __nonnull_all BITCODE_T
dwg_add_u8_input (Dwg_Data *restrict dwg, const char *restrict u8str)
{
  (void)dwg;
  return bit_utf8_to_T (u8str);
}

/* The UTF-8 text of a string. *isnew is set to 1 if it had to be converted,
   and the result must be freed by the caller. */
EXPORT char *
dwg_string_utf8 (const BITCODE_T str, int *isnew)
{
  char *u8 = bit_T_to_utf8 (str);
  if (isnew)
    *isnew = (u8 && u8 != str->str) ? 1 : 0;
  return u8;
}

/* Creates a new string from UTF-8 text. Free it with free() */
EXPORT BITCODE_T
dwg_string_new (const char *restrict u8str)
{
  return bit_utf8_to_T (u8str);
}

// preR13 --disable-write support
#ifdef USE_WRITE
#  define IN_POSTPROCESS_HANDLES(obj) in_postprocess_handles (obj)
#  define IN_POSTPROCESS_SEQEND(obj, b, c) in_postprocess_SEQEND (obj, b, c)
#  define ENCODE_GET_CLASS(dwg, obj) (void)dwg_encode_get_class (dwg, obj)
/* Now implemented in dxfclasses.c as gperf lookup */
#  define REQUIRE_CLASS(cname)                                                \
    dwg_require_class (dwg, cname, sizeof (cname) - 1)
#else
#  define IN_POSTPROCESS_HANDLES(obj)
#  define IN_POSTPROCESS_SEQEND(obj, b, c)
#  define ENCODE_GET_CLASS(dwg, obj)                                          \
    while (0)                                                                 \
      {                                                                       \
      }
#  define REQUIRE_CLASS(cname)                                                \
    while (0)                                                                 \
      {                                                                       \
      }
#endif

/* The Document API should be similar to the public VBA interface */

#define CMC_DEFAULTS 0, 0, 0, 0, NULL, NULL, NULL, 0, 0, 0

/* The header variable defaults of a new document */
static void
add_Document_header_vars (Dwg_Data *restrict dwg, const int imperial)
{
  const Dwg_Version_Type version = dwg->header.version;

  dwg->header_vars.unit1_ratio = 412148564080.0; // m to ??
  if (version >= R_13 && version < R_2000)
    {
      dwg->header_vars.unit2_ratio = 6.162483e-14;
      dwg->header_vars.unit3_ratio = 1.62263e+13;
      dwg->header_vars.unit4_ratio = 2.63294e+26;
      if (dwg->header_vars.unit1_name)
        free (dwg->header_vars.unit1_name);
      dwg->header_vars.unit1_name = dwg_add_u8_input (dwg, "meter");
      dwg->header_vars.unit2_name = dwg_add_u8_input (dwg, "inch");
      dwg->header_vars.unit3_name = dwg_add_u8_input (dwg, "inch");
      dwg->header_vars.unit4_name = dwg_add_u8_input (dwg, "sq inch");
    }
  else
    {
      dwg->header_vars.unit2_ratio = 1.0;
      dwg->header_vars.unit3_ratio = 1.0;
      dwg->header_vars.unit4_ratio = 1.0;
      if (version >= R_10) // also meter sometimes. unit1_text
        {
          if (dwg->header_vars.unit1_name)
            free (dwg->header_vars.unit1_name);
          dwg->header_vars.unit1_name = dwg_add_u8_input (dwg, "m");
        }
    }
  dwg->header_vars.SNAPUNIT = (BITCODE_2RD){ 1.0, 1.0 };
  dwg->header_vars.DIMASO = 1;
  dwg->header_vars.DIMSHO = 0; // Obsolete
  dwg->header_vars.REGENMODE = 1;
  dwg->header_vars.FILLMODE = 1;
  dwg->header_vars.PSLTSCALE = 1;
  dwg->header_vars.BLIPMODE = 1;
  dwg->header_vars.USRTIMER = 1;
  // dwg->header_vars.SKPOLY = 0;
  dwg->header_vars.TILEMODE = 1;
  dwg->header_vars.VISRETAIN = 1;
  dwg->header_vars.ATTREQ = 1;
  dwg->header_vars.MIRRTEXT = 1;
  dwg->header_vars.WORLDVIEW = 1; // since r11
  dwg->header_vars.TILEMODE = 1;
  dwg->header_vars.DELOBJ = 1;
  dwg->header_vars.PROXYGRAPHICS = 1;
  dwg->header_vars.DRAGMODE = 2;
  dwg->header_vars.TREEDEPTH = 3020;
  dwg->header_vars.LUNITS = 2;
  dwg->header_vars.LUPREC = 4;
  dwg->header_vars.ATTMODE = 1;
  dwg->header_vars.COORDS = version >= R_14 ? 1 : 0;
  dwg->header_vars.HANDLING = version > R_10 ? 1 : 0;
  dwg->header_vars.PICKSTYLE = 1;
  dwg->header_vars.SPLINESEGS = 8;
  dwg->header_vars.SURFU = 6;
  dwg->header_vars.SURFV = 6;
  dwg->header_vars.SURFTYPE = 6;
  dwg->header_vars.SURFTAB1 = 6;
  dwg->header_vars.SURFTAB2 = 6;
  dwg->header_vars.SPLINETYPE = 6;
  dwg->header_vars.SHADEDGE = 3;
  dwg->header_vars.SHADEDIF = 70;
  if (version <= R_11)
    dwg->header_vars.MAXACTVP = 16;
  else
    dwg->header_vars.MAXACTVP = 48;
  dwg->header_vars.ISOLINES = 4;
  dwg->header_vars.TEXTQLTY = 50;
  dwg->header_vars.LTSCALE = 1.0;
  dwg->header_vars.TEXTSIZE = 0.2;
  dwg->header_vars.TRACEWID = 0.05;
  dwg->header_vars.SKETCHINC = 0.1;
  dwg->header_vars.FACETRES = 0.5;
  dwg->header_vars.CMLSCALE = imperial ? 1.0 : 20.0;
  dwg->header_vars.CELTSCALE = 1.0;
  dwg->header_vars.INSUNITS = imperial ? 1 : 4;
  if (!dwg->header_vars.MENU)
    dwg->header_vars.MENU = dwg_add_u8_input (dwg, "acad");

  dwg->header_vars.FLAGS = 0x2a1d; // or 0x281d
  dwg->header_vars.CELWEIGHT = -1; // => FLAGS & 0x1f + lweight lookup
  {
    time_t now = time (NULL);
    BITCODE_RLL days = now / 86400L;
    BITCODE_RLL ms = 1000 * (now % 86400L);
    long dzoff = 1000 * tm_offset ();
    ms += dzoff;
    // julian days until the 1970 epoch: 2440587.5
    // (https://planetcalc.com/503/?date=1970-01-01%2000%3A00%3A00)
    days += 2440588L;
    dwg->header_vars.TDUCREATE
        = (BITCODE_TIMEBLL){ (BITCODE_BL)days, (BITCODE_BL)ms,
                             days + (ms / 86400000.0) };
  }
  dwg->header_vars.TDUUPDATE = dwg->header_vars.TDUCREATE;
  // CECOLOR.index: 256 [CMC.BS 62]
  dwg->header_vars.CECOLOR = (BITCODE_CMC){ 256, CMC_DEFAULTS }; // ByLayer
  if (version > R_10)
    {
      dwg->header_vars.PEXTMIN
          = (BITCODE_3BD){ 100000000000000000000.0, 100000000000000000000.0,
                           100000000000000000000.0 };
      dwg->header_vars.PEXTMAX
          = (BITCODE_3BD){ -100000000000000000000.0, -100000000000000000000.0,
                           -100000000000000000000.0 };
      // dwg->header_vars.PUCSORG = { 0.0, 0.0, 0.0 };
      dwg->header_vars.PUCSXDIR = (BITCODE_3BD){ 1.0, 0.0, 0.0 };
      dwg->header_vars.PUCSYDIR = (BITCODE_3BD){ 0.0, 1.0, 0.0 };
      // PUCSNAME: (5.0.0) abs:0 [H 2]
    }
  if (version > R_1_40 && version < R_13b1)
    dwg->header_vars.oldCECOLOR_lo = 15;
  if (version < R_10)
    {
      dwg->header_vars.FASTZOOM = 1;
      dwg->header_vars.VPOINTX = (BITCODE_3RD){ 1.0, 0.0, 0.0 };
      dwg->header_vars.VPOINTY = (BITCODE_3RD){ 0.0, 1.0, 0.0 };
      dwg->header_vars.VPOINTZ = (BITCODE_3RD){ 0.0, 0.0, 1.0 };
      dwg->header_vars.VPOINTXALT = (BITCODE_3RD){ 1.0, 0.0, 0.0 };
      dwg->header_vars.VPOINTYALT = (BITCODE_3RD){ 0.0, 1.0, 0.0 };
      dwg->header_vars.VPOINTZALT = (BITCODE_3RD){ 0.0, 0.0, 1.0 };
    }
  dwg->header_vars.VIEWDIR = (BITCODE_3BD){ 0.0, 0.0, 1.0 };
  dwg->header_vars.EXTMIN
      = (BITCODE_3BD){ 100000000000000000000.0, 100000000000000000000.0,
                       100000000000000000000.0 };
  dwg->header_vars.EXTMAX
      = (BITCODE_3BD){ -100000000000000000000.0, -100000000000000000000.0,
                       -100000000000000000000.0 };
  if (imperial)
    {
      dwg->header_vars.PLIMMAX = (BITCODE_2DPOINT){ 12.0, 9.0 };
      dwg->header_vars.LIMMAX = (BITCODE_2DPOINT){ 12.0, 9.0 };
      dwg->header_vars.VIEWCTR = (BITCODE_3RD){ 7.21903, 5.22844, 0 };
      dwg->header_vars.VIEWSIZE = 10.4569;
    }
  else
    {
      dwg->header_vars.PLIMMAX = (BITCODE_2DPOINT){ 420.0, 297.0 };
      dwg->header_vars.LIMMAX = (BITCODE_2DPOINT){ 420.0, 297.0 };
      dwg->header_vars.VIEWCTR = (BITCODE_3RD){ 210.0, 148.5, 0 };
      dwg->header_vars.VIEWSIZE = 228.422194;
    }
  // UCSORG: (0.0, 0.0, 0.0) [3BD 10]
  dwg->header_vars.UCSXDIR = (BITCODE_3BD){ 1.0, 0.0, 0.0 };
  dwg->header_vars.UCSYDIR = (BITCODE_3BD){ 0.0, 1.0, 0.0 };
  // UCSNAME: (5.0.0) abs:0 [H 2]
  dwg->header_vars.DIMTIH = 1;
  dwg->header_vars.DIMTOH = 1;
  dwg->header_vars.DIMALTD = 2;
  dwg->header_vars.DIMTOLJ = 1;
  dwg->header_vars.DIMFIT = 3;
  dwg->header_vars.DIMUNIT = 2;
  dwg->header_vars.DIMDEC = 4;
  dwg->header_vars.DIMTDEC = 4;
  dwg->header_vars.DIMALTU = 2;
  dwg->header_vars.DIMALTTD = 2;
  dwg->header_vars.DIMSCALE = 1.0;
  dwg->header_vars.DIMASZ = 0.18;
  dwg->header_vars.DIMEXO = 0.0625;
  dwg->header_vars.DIMDLI = 0.38;
  dwg->header_vars.DIMEXE = 0.18;
  dwg->header_vars.DIMTXT = 0.18;
  dwg->header_vars.DIMCEN = 0.09;
  dwg->header_vars.DIMALTF = 25.4;
  dwg->header_vars.DIMLFAC = 1.0;
  dwg->header_vars.DIMTFAC = 1.0;
  dwg->header_vars.DIMGAP = 0.09;
  // dwg->header_vars.DIMPOST = dwg_add_u8_input (dwg, "");
  // dwg->header_vars.DIMAPOST = dwg_add_u8_input (dwg, "");
  // dwg->header_vars.DIMBLK_T = dwg_add_u8_input (dwg, "");
  // dwg->header_vars.DIMBLK1_T = dwg_add_u8_input (dwg, "");
  // dwg->header_vars.DIMBLK2_T = dwg_add_u8_input (dwg, "");
  if (version > R_2_21 && version < R_13b1)
    dwg->header_vars.circle_zoom = 100;

  dwg->header_vars.DIMCLRD = (BITCODE_CMC){ 0, CMC_DEFAULTS };
  dwg->header_vars.DIMCLRE = (BITCODE_CMC){ 0, CMC_DEFAULTS };
  dwg->header_vars.DIMCLRT = (BITCODE_CMC){ 0, CMC_DEFAULTS };

  dwg->header_vars.MEASUREMENT = imperial ? 0 : 1;
}

/* The internal driver, which takes an existing dwg */
EXPORT int
dwg_add_Document (Dwg_Data *restrict dwg, const int imperial)
{
  int error;
  Dwg_Object_BLOCK_CONTROL *block_control;
  Dwg_Object_BLOCK_HEADER *mspace, *pspace = NULL;
  Dwg_Object_STYLE *style;
  Dwg_Object_LAYER *layer;
  Dwg_Object_LTYPE *ltype;
  Dwg_Object_LTYPE_CONTROL *ltype_ctrl;
  Dwg_Object_DICTIONARY *nod, *dict, *layoutdict;
  Dwg_Object_MLINESTYLE *mlstyle;
  Dwg_Object_LAYOUT *layout;
  Dwg_Object_VPORT *vport_active;
  Dwg_Entity_VIEWPORT *pviewport;
  dwg_point_3d pt0 = { 0.0, 1.0, 0.0 };
  Dwg_Object *obj, *ctrl, *mspaceobj;
  const char *canonical_media_name;
  struct dwg_versions *dwg_ver_struct;
  Dwg_Version_Type version = dwg->header.version;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  // Set the import flag. Only INDXF, not INJSON: obj->name stays static.
  // The add API stores all strings unconverted as UTF-8 (dwg_add_u8_input),
  // the writers convert them.
  if (version >= R_13b1)
    dwg->opts |= DWG_OPTS_INDXF;
  dwg->dirty_refs = 0;

  if (!dwg->object_map)
    dwg->object_map = hash_new (200);

  if (version)
    dwg->header.from_version = version;
  else
    version = dwg->header.version = dwg->header.from_version;

  // dwg->header.maint_rel_version = 0xf;
  if (version > R_2_5)
    dwg->header.zero_one_or_three = 1;
  // dwg->header.dwg_version = 0x17; // prefer encode if dwg_version is 0
  dwg_ver_struct = (struct dwg_versions *)dwg_version_struct (version);
  if (!dwg->header.codepage)
    dwg->header.codepage = 30; // FIXME: local OS codepage

  // with decode_r11 we already have proper numheader_vars, else
  // dwg_sections_init sets the default of the version
  if (!dwg->header.numheader_vars
      || dwg->header.version != dwg->header.from_version)
    {
      dwg->header.dwg_version = dwg_ver_struct->dwg_version;
      // dwg->header.maint_version = 29;
    }
  error = dwg_sections_init (dwg);
  if (error) // DWG_ERR_OUTOFMEM or DWG_ERR_INVALIDDWG
    return error;

  add_Document_header_vars (dwg, imperial);
  if (version > R_9)
    {
      // HANDSEED: 0.1.49 [H 0] // FIXME needs to be updated on encode
      dwg->header_vars.HANDSEED
          = dwg_add_handleref (dwg, 0, UINT64_C (0x2c), NULL);
    }
  canonical_media_name = imperial ? "ANSI_A_(8.50_x_11.00_Inches)"
                                  : "ISO_A1_(841.00_x_594.00_MM)";

  // BLOCK_CONTROL_OBJECT: (3.1.1) abs:1 [H 0]
  dwg_set_next_hdl (dwg, UINT64_C (0x1));
  block_control
      = dwg_add_BLOCK_CONTROL (dwg,
                               0x1F,                          // model space
                               version >= R_11 ? 0x20 : 0); // paper space
  // LAYER_CONTROL_OBJECT: (3.1.2) abs:2 [H 0]
  dwg_set_next_hdl (dwg, UINT64_C (0x2));
  dwg_add_LAYER (dwg, NULL);
  // STYLE_CONTROL_OBJECT: (3.1.3) abs:3 [H 0]
  dwg_set_next_hdl (dwg, UINT64_C (0x3));
  dwg_add_STYLE (dwg, NULL);
  // hole at 4
  dwg_set_next_hdl (dwg, UINT64_C (0x5));
  // LTYPE_CONTROL_OBJECT: (3.1.5) abs:5 [H 0]
  dwg_add_LTYPE (dwg, NULL);
  // VIEW_CONTROL_OBJECT: (3.1.6) abs:6 [H 0]
  dwg_set_next_hdl (dwg, UINT64_C (0x6));
  dwg_add_VIEW (dwg, NULL);
  // dwg->view_control = *dwg->object[4].tio.object->tio.VIEW_CONTROL;
  if (version >= R_10)
    {
      // UCS_CONTROL_OBJECT: (3.1.7) abs:7 [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0x7));
      dwg_add_UCS (dwg, &pt0, NULL, NULL, NULL);
      // dwg->ucs_control = *dwg->object[5].tio.object->tio.UCS_CONTROL;
      // VPORT_CONTROL_OBJECT: (3.1.8) abs:8 [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0x8));
      dwg_add_VPORT (dwg, NULL);
      // dwg->vport_control = *dwg->object[6].tio.object->tio.VPORT_CONTROL;
      // APPID_CONTROL_OBJECT: (3.1.9) abs:9 [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0x9));
      dwg_add_APPID (dwg, NULL);
    }
  if (version >= R_11)
    {
      // DIMSTYLE_CONTROL_OBJECT: (3.1.A) abs:A [H 0]
      // We don't create the DIMSTYLE Standard 3.1.1D upfront, only on demand.
      dwg_set_next_hdl (dwg, UINT64_C (0xA));
      dwg_add_DIMSTYLE (dwg, NULL);
    }
  if (version >= R_11 && version <= R_2000)
    {
      // VX_CONTROL_OBJECT: (3.1.B) abs:B [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0xB));
      dwg_add_VX (dwg, NULL);
    }
  if (version > R_11)
    {
      // DICTIONARY_NAMED_OBJECT: (3.1.C) abs:C [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0xC));
      nod = dwg_add_DICTIONARY (dwg, NULL, "NAMED_OBJECT", 0UL);
      dwg->header_vars.DICTIONARY_NAMED_OBJECT
          = dwg_add_handleref (dwg, 3, UINT64_C (0xC), NULL);
      // DICTIONARY_ACAD_GROUP: (5.1.D) abs:D [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0xD));
      dwg_add_DICTIONARY (dwg, "ACAD_GROUP", NULL, UINT64_C (0));
      dwg->header_vars.DICTIONARY_ACAD_GROUP
          = dwg_add_handleref (dwg, 5, UINT64_C (0xD), NULL);
      dwg_add_DICTIONARY_item (nod, "ACAD_GROUP", UINT64_C (0xD));
    }
  if (version >= R_2000)
    {
      Dwg_Object_PLACEHOLDER *plh;
      // DICTIONARY (5.1.E) //FIXME
      dwg_set_next_hdl (dwg, UINT64_C (0xE));
      dwg_add_DICTIONARYWDFLT (dwg, "ACAD_PLOTSTYLENAME", "Normal",
                               UINT64_C (0xF));
      dwg->header_vars.DICTIONARY_PLOTSTYLENAME
          = dwg_add_handleref (dwg, 5, UINT64_C (0xE), NULL);
      // PLOTSTYLE (2.1.F)
      dwg_set_next_hdl (dwg, UINT64_C (0xF));
      plh = dwg_add_PLACEHOLDER (dwg); // PLOTSTYLE
      obj = dwg_obj_generic_to_object (plh, &error);
      obj->tio.object->ownerhandle
          = dwg_add_handleref (dwg, 4, UINT64_C (0xE), obj);
      add_obj_reactor (obj->tio.object, UINT64_C (0xE));
    }
  // else
  //   {
  //     dwg_set_next_hdl (dwg, UINT64_C (0x10));
  //   }
  if (version >= R_9)
    {
      const char *standard
          = dwg->header.version < R_13 ? "STANDARD" : "Standard";
      // LAYER: (0.1.10)
      dwg_set_next_hdl (dwg, UINT64_C (0x10));
      layer = dwg_add_LAYER (dwg, "0");
      if (layer)
        {
          layer->color = (BITCODE_CMC){ 7, CMC_DEFAULTS };
          layer->ltype = dwg_add_handleref (dwg, 5, UINT64_C (0x16),
                                            NULL); // Continuous
          if (version >= R_2000)
            layer->plotstyle
                = dwg_add_handleref (dwg, 5, UINT64_C (0xF), NULL);
          // CLAYER: (5.1.F) abs:F [H 8]
          dwg->header_vars.CLAYER
              = dwg_add_handleref (dwg, 5, UINT64_C (0x10), NULL);
        }
      // ctrl = dwg_get_first_object (dwg, DWG_TYPE_LAYER_CONTROL);
      // if (ctrl)
      //   dwg->layer_control = ctrl->tio.object->tio.LAYER_CONTROL;
      // STYLE: (0.1.11)
      dwg_set_next_hdl (dwg, UINT64_C (0x11));
      style = dwg_add_STYLE (dwg, standard);
      if (style)
        {
          style->font_file = dwg_add_u8_input (dwg, "txt");
          style->last_height = 0.2;
          style->width_factor = 1.0;
        }
      // TEXTSTYLE: (5.1.11) [H 7]
      dwg->header_vars.TEXTSTYLE
          = dwg_add_handleref (dwg, 5, UINT64_C (0x11), NULL);
      dwg->header_vars.DIMTXSTY
          = dwg_add_handleref (dwg, 5, UINT64_C (0x11), NULL);
      // ctrl = dwg_get_first_object (dwg, DWG_TYPE_STYLE_CONTROL);
      // if (ctrl)
      //   dwg->style_control = ctrl->tio.object->tio.STYLE_CONTROL;
      // APPID "ACAD": (0.1.12)
      dwg_set_next_hdl (dwg, UINT64_C (0x12));
      dwg_add_APPID (dwg, "ACAD");
      // hole at 13. already in r13
      dwg_set_next_hdl (dwg, UINT64_C (0x14));
      ctrl = dwg_get_first_object (dwg, DWG_TYPE_LTYPE_CONTROL);
      ltype_ctrl = ctrl->tio.object->tio.LTYPE_CONTROL;
      // LTYPE->byblock: (3.1.14)
      ltype = dwg_add_LTYPE (dwg, "BYBLOCK");
      if (ltype)
        ltype->flag &= ~64; // not loaded
      ltype_ctrl->num_entries--;
      ltype_ctrl->byblock = dwg_add_handleref (dwg, 3, UINT64_C (0x14), NULL);
      dwg->header_vars.LTYPE_BYBLOCK
          = dwg_add_handleref (dwg, 5, UINT64_C (0x14), NULL);
      // LTYPE->bylayer: (3.1.15)
      dwg_set_next_hdl (dwg, UINT64_C (0x15));
      ltype = dwg_add_LTYPE (dwg, "BYLAYER");
      if (ltype)
        ltype->flag &= ~64; // not loaded
      ltype_ctrl->num_entries--;
      ltype_ctrl->bylayer = dwg_add_handleref (dwg, 3, UINT64_C (0x15), NULL);
      dwg->header_vars.LTYPE_BYLAYER
          = dwg_add_handleref (dwg, 5, UINT64_C (0x15), NULL);
      // CELTYPE: (5.1.14) abs:14 [H 6]
      dwg->header_vars.CELTYPE
          = dwg_add_handleref (dwg, 5, UINT64_C (0x15), NULL);
      // LTYPE_CONTINUOUS: (5.1.16)
      dwg_set_next_hdl (dwg, UINT64_C (0x16));
      ltype = dwg_add_LTYPE (dwg, "CONTINUOUS");
      if (ltype)
        ltype->description = dwg_add_u8_input (dwg, "Solid line");
      dwg->header_vars.LTYPE_CONTINUOUS
          = dwg_add_handleref (dwg, 5, UINT64_C (0x16), NULL);
    }

  if (version >= R_13b1)
    {
      // DICTIONARY ACAD_MLINESTYLE: (5.1.17) abs:E [H 0]
      dwg_set_next_hdl (dwg, UINT64_C (0x17));
      dwg_add_DICTIONARY (dwg, "ACAD_MLINESTYLE", "Standard", UINT64_C (0x18));
      dwg->header_vars.DICTIONARY_ACAD_MLINESTYLE
          = dwg_add_handleref (dwg, 5, UINT64_C (0x17), NULL);
      // MLINESTYLE: (0.1.18)
      dwg_set_next_hdl (dwg, UINT64_C (0x18));
      mlstyle = dwg_add_MLINESTYLE (dwg, "Standard");
      if (mlstyle)
        {
          obj = dwg_obj_generic_to_object (mlstyle, &error);
          if (!error)
            dwg->header_vars.CMLSTYLE
                = dwg_add_handleref (dwg, 5, obj->handle.value, NULL);
        }

      // DICTIONARY ACAD_PLOTSETTINGS: (5.1.19)
      dwg_set_next_hdl (dwg, UINT64_C (0x19));
      dwg_add_DICTIONARY (dwg, "ACAD_PLOTSETTINGS", NULL, 0);
      dwg->header_vars.DICTIONARY_PLOTSETTINGS
          = dwg_add_handleref (dwg, 5, UINT64_C (0x19), NULL);
    }
  if (version >= R_2000)
    {
      // DICTIONARY_LAYOUT: (5.1.1A)
      dwg_set_next_hdl (dwg, UINT64_C (0x1A));
      layoutdict = dwg_add_DICTIONARY (dwg, "ACAD_LAYOUT", NULL, 0);
      if (layoutdict)
        {
          obj = dwg_obj_generic_to_object (layoutdict, &error);
          dwg->header_vars.DICTIONARY_LAYOUT
              = dwg_add_handleref (dwg, 5, obj->handle.value, NULL);
        }
    }
  // DIMSTYLE: STANDARD (5.1.1D) abs:1D [H 2] (only if used)

  // hole until 1F
  // BLOCK_RECORD_MSPACE: (5.1.1F)
  dwg_set_next_hdl (dwg, UINT64_C (0x1F));
  mspace = dwg_add_BLOCK_HEADER (dwg, "*MODEL_SPACE");
  mspaceobj = dwg_obj_generic_to_object (mspace, &error);
  if (!mspaceobj)
    return 1;
  block_control->num_entries--;
  dwg->header_vars.BLOCK_RECORD_MSPACE
      = dwg_add_handleref (dwg, 5, mspaceobj->handle.value, NULL);
  dwg->header_vars.BLOCK_RECORD_MSPACE->obj = mspaceobj;
  block_control->model_space
      = dwg_add_handleref (dwg, 3, mspaceobj->handle.value, NULL);
  if (version >= R_11)
    {
      // BLOCK_RECORD_PSPACE: (5.1.20)
      dwg_set_next_hdl (dwg, UINT64_C (0x20));
      pspace = dwg_add_BLOCK_HEADER (dwg, "*PAPER_SPACE");
      obj = dwg_obj_generic_to_object (pspace, &error);
      block_control->num_entries--;
      if (!block_control->num_entries)
        {
          free (block_control->entries);
          block_control->entries = NULL;
        }
      dwg->header_vars.BLOCK_RECORD_PSPACE
          = dwg_add_handleref (dwg, 5, obj->handle.value, NULL);
      dwg->header_vars.BLOCK_RECORD_PSPACE->obj = obj;
      block_control->paper_space
          = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
      dwg->block_control = *block_control;
      // BLOCK: (5.1.21)
      dwg_set_next_hdl (dwg, UINT64_C (0x21));
      {
        Dwg_Entity_BLOCK *block = dwg_add_BLOCK (pspace, "*PAPER_SPACE");
        if (dwg->header.version <= R_12) // fixup the type
          {
            obj = dwg_obj_generic_to_object (block, &error);
            obj->type = DWG_TYPE_UNUSED_r11; // don't encode it
          }
      }
      // ENDBLK: (5.1.22)
      dwg_set_next_hdl (dwg, UINT64_C (0x22));
      {
        Dwg_Entity_ENDBLK *endblk = dwg_add_ENDBLK (pspace);
        if (dwg->header.version <= R_12) // fixup the type
          {
            obj = dwg_obj_generic_to_object (endblk, &error);
            obj->type = DWG_TYPE_UNUSED_r11; // don't encode it
          }
      }
    }
  // LAYOUT (0.1.23)
  // dwg_set_next_hdl (dwg, UINT64_C (0x23));
  // layout = dwg_add_LAYOUT (layoutdict);
  // pspace->layout = dwg_add_handleref (dwg, 5, UINT64_C (0x23), NULL);

  dwg_set_next_hdl (dwg, UINT64_C (0x24));
  {
    // BLOCK: (5.1.24)
    Dwg_Entity_BLOCK *block = dwg_add_BLOCK (mspace, "*MODEL_SPACE");
    if (dwg->header.version <= R_12) // fixup the type
      {
        obj = dwg_obj_generic_to_object (block, &error);
        obj->type = DWG_TYPE_UNUSED_r11; // don't encode it
      }
  }
  dwg_set_next_hdl (dwg, UINT64_C (0x25));
  {
    // ENDBLK: (5.1.25)
    Dwg_Entity_ENDBLK *endblk = dwg_add_ENDBLK (mspace);
    if (dwg->header.version <= R_12) // fixup the type
      {
        obj = dwg_obj_generic_to_object (endblk, &error);
        obj->type = DWG_TYPE_UNUSED_r11; // don't encode it
      }
  }
  if (dwg->header.version >= R_10)
    {
      // VPORT (0.1.26)
      dwg_set_next_hdl (dwg, UINT64_C (0x26));
      vport_active = dwg_add_VPORT (
          dwg, dwg->header.version >= R_13b1 ? "*Active" : "*ACTIVE");
    }
  if (dwg->header.version >= R_2000)
    {
      dwg_set_next_hdl (dwg, UINT64_C (0x27));
#ifdef NEED_VPORT_FOR_MODEL_LAYOUT
      // LAYOUT (0.1.27)
      obj = dwg_obj_generic_to_object (vport_active, &error);
      layout = dwg_add_LAYOUT (obj, "Model", canonical_media_name);
#else
      layout = dwg_add_LAYOUT (mspaceobj, "Model", canonical_media_name);
#endif
      obj = dwg_obj_generic_to_object (layout, &error);
      mspace->layout = dwg_add_handleref (dwg, 5, obj->handle.value, NULL);

#ifdef NEED_VPORT_FOR_MODEL_LAYOUT
      // VIEWPORT (0.1.28)
      dwg_set_next_hdl (dwg, UINT64_C (0x28));
      pviewport = dwg_add_VIEWPORT (pspace, "");
      obj = dwg_obj_generic_to_object (pviewport, &error);
#else
      obj = dwg_obj_generic_to_object (pspace, &error);
#endif
      // LAYOUT (0.1.29)
      dwg_set_next_hdl (dwg, UINT64_C (0x29));
      layout = dwg_add_LAYOUT (obj, "Layout1", canonical_media_name);
      obj = dwg_obj_generic_to_object (layout, &error);
      pspace->layout = dwg_add_handleref (dwg, 5, obj->handle.value, NULL);
    }

  // a non-invasive variant of resolve_objectref_vector()
  for (unsigned i = 0; i < dwg->num_object_refs; i++)
    {
      Dwg_Object_Ref *ref = dwg->object_ref[i];
      // possibly update the obj if realloced
      // skip code 0 refs (e.g. HANDSEED), they are handle values, not obj refs
      if (ref->handleref.code == 0)
        continue;
      if ((obj = dwg_resolve_handle (dwg, ref->absolute_ref)))
        ref->obj = obj;
    }
  // dwg->dirty_refs = 0;
  return 0;
}

/* The BLOCK_HEADER of the model or paper space, by its reference or name */
static Dwg_Object *
complete_find_block (Dwg_Data *restrict dwg, const BITCODE_H blkref,
                     const char *restrict name)
{
  BITCODE_H ref = blkref;
  Dwg_Object *obj = ref && ref->absolute_ref
                        ? dwg_resolve_handle_silent (dwg, ref->absolute_ref)
                        : NULL;
  if (!obj || obj->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      ref = dwg_find_tablehandle_silent (dwg, name, "BLOCK");
      obj = ref && ref->absolute_ref
                ? dwg_resolve_handle_silent (dwg, ref->absolute_ref)
                : NULL;
    }
  return obj && obj->fixedtype == DWG_TYPE_BLOCK_HEADER ? obj : NULL;
}

/* Every table record is owned by its control. The records of a pre-r13
   drawing have no owner. */
static void
complete_table_owners (Dwg_Data *restrict dwg)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object *ctrl;
      Dwg_Object_Type type;
      BITCODE_H owner;
      if (!dwg_obj_is_table (obj))
        continue;
      owner = obj->tio.object->ownerhandle;
      if (owner && owner->absolute_ref)
        continue;
      switch (obj->fixedtype)
        {
        case DWG_TYPE_BLOCK_HEADER:
          type = DWG_TYPE_BLOCK_CONTROL;
          break;
        case DWG_TYPE_LAYER:
          type = DWG_TYPE_LAYER_CONTROL;
          break;
        case DWG_TYPE_STYLE:
          type = DWG_TYPE_STYLE_CONTROL;
          break;
        case DWG_TYPE_LTYPE:
          type = DWG_TYPE_LTYPE_CONTROL;
          break;
        case DWG_TYPE_VIEW:
          type = DWG_TYPE_VIEW_CONTROL;
          break;
        case DWG_TYPE_UCS:
          type = DWG_TYPE_UCS_CONTROL;
          break;
        case DWG_TYPE_VPORT:
          type = DWG_TYPE_VPORT_CONTROL;
          break;
        case DWG_TYPE_APPID:
          type = DWG_TYPE_APPID_CONTROL;
          break;
        case DWG_TYPE_DIMSTYLE:
          type = DWG_TYPE_DIMSTYLE_CONTROL;
          break;
        default:
          type = DWG_TYPE_VX_CONTROL;
          break;
        }
      ctrl = dwg_get_first_object (dwg, type);
      if (!ctrl)
        continue;
      // a decoded, not shared ref belongs to the object
      if (owner && !owner->handleref.is_global)
        free (owner);
      obj->tio.object->ownerhandle
          = dwg_add_handleref (dwg, 4, ctrl->handle.value, NULL);
      LOG_TRACE ("%s.ownerhandle = " FORMAT_REF " [H 330]\n", obj->name,
                 ARGS_REF (obj->tio.object->ownerhandle));
    }
}

EXPORT int dwg_complete_Document (Dwg_Data *restrict dwg, const int header_vars);

/* Not public. Add what a document of r13 and later needs, and what an import
   of a DXF without HEADER, TABLES or OBJECTS section, or of a pre-r13 DXF did
   not bring: the table controls, the layer 0, the standard linetypes, text
   style and viewport, the dictionaries, the BLOCK and ENDBLK of the model
   and paper space and its layouts. Nothing which exists already is touched,
   and the new objects get the next free handles.
   With header_vars also set the header variables to its defaults.
   The target version must be set already. Returns 0 on success. */
EXPORT int
dwg_complete_Document (Dwg_Data *restrict dwg, const int header_vars)
{
  const Dwg_Version_Type version = dwg->header.version;
  Dwg_Header_Variables *vars = &dwg->header_vars;
  const char *media = "ISO_A1_(841.00_x_594.00_MM)";
  dwg_point_3d pt0 = { 0.0, 1.0, 0.0 };
  Dwg_Object *obj;
  Dwg_Object_BLOCK_CONTROL *block_control;
  Dwg_Object_BLOCK_HEADER *mspace, *pspace;
  Dwg_Object_LTYPE_CONTROL *ltype_ctrl;
  Dwg_Object_LTYPE *ltype;
  BITCODE_H ref;
  BITCODE_RLL seed, ctrl_hdl, mspace_hdl, pspace_hdl, plotstyle = 0;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (version < R_13b1 || !dwg->num_objects)
    return 1;
  LOG_TRACE ("Complete the document\n");
  if (header_vars)
    add_Document_header_vars (dwg, 0);
  // the new handles start after the highest one, also of the references
  seed = dwg_next_handle (dwg);
  if (!vars->HANDSEED)
    vars->HANDSEED = dwg_add_handleref (dwg, 0, seed, NULL);
  else if (vars->HANDSEED->absolute_ref < seed)
    {
      vars->HANDSEED->absolute_ref = seed;
      vars->HANDSEED->handleref.value = seed;
    }

  // the import starts with the model space
  obj = complete_find_block (dwg, vars->BLOCK_RECORD_MSPACE, "*Model_Space");
  if (!obj && dwg->object[0].fixedtype == DWG_TYPE_BLOCK_HEADER)
    obj = &dwg->object[0];
  if (!obj)
    {
      LOG_ERROR ("Missing BLOCK_HEADER *Model_Space");
      return 1;
    }
  mspace = obj->tio.object->tio.BLOCK_HEADER;
  mspace_hdl = obj->handle.value;

  if (!dwg_get_first_object (dwg, DWG_TYPE_BLOCK_CONTROL))
    {
      dwg_set_next_hdl (dwg, UINT64_C (0x1)); // if still free
      dwg_add_BLOCK_CONTROL (dwg, 0, 0);
      vars->BLOCK_CONTROL_OBJECT = NULL;
    }
  obj = dwg_get_first_object (dwg, DWG_TYPE_BLOCK_CONTROL);
  block_control = obj->tio.object->tio.BLOCK_CONTROL;
  ctrl_hdl = obj->handle.value;
  if (!vars->BLOCK_CONTROL_OBJECT)
    vars->BLOCK_CONTROL_OBJECT = dwg_add_handleref (dwg, 3, ctrl_hdl, NULL);
  // A reference to some other object, e.g. of a damaged import, is replaced.
  // Our new references do not point to their object yet: set it, else
  // dwg_model_space_ref fails and dwg_insert_entity has no model space.
  obj = dwg_resolve_handle_silent (dwg, mspace_hdl);
  if (!block_control->model_space
      || block_control->model_space->absolute_ref != mspace_hdl)
    block_control->model_space = dwg_add_handleref (dwg, 3, mspace_hdl, NULL);
  if (!vars->BLOCK_RECORD_MSPACE
      || vars->BLOCK_RECORD_MSPACE->absolute_ref != mspace_hdl)
    vars->BLOCK_RECORD_MSPACE = dwg_add_handleref (dwg, 5, mspace_hdl, NULL);
  block_control->model_space->obj = obj;
  vars->BLOCK_RECORD_MSPACE->obj = obj;
  if (obj
      && (!obj->tio.object->ownerhandle
          || obj->tio.object->ownerhandle->absolute_ref != ctrl_hdl))
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, ctrl_hdl, NULL);

#define COMPLETE_CONTROL(TABLE, add)                                          \
  if (!dwg_get_first_object (dwg, DWG_TYPE_##TABLE##_CONTROL))                \
    add;                                                                      \
  if (!vars->TABLE##_CONTROL_OBJECT                                           \
      && (obj = dwg_get_first_object (dwg, DWG_TYPE_##TABLE##_CONTROL)))      \
    vars->TABLE##_CONTROL_OBJECT                                              \
        = dwg_add_handleref (dwg, 3, obj->handle.value, NULL)

  COMPLETE_CONTROL (LAYER, dwg_add_LAYER (dwg, NULL));
  COMPLETE_CONTROL (STYLE, dwg_add_STYLE (dwg, NULL));
  COMPLETE_CONTROL (LTYPE, dwg_add_LTYPE (dwg, NULL));
  COMPLETE_CONTROL (VIEW, dwg_add_VIEW (dwg, NULL));
  COMPLETE_CONTROL (UCS, dwg_add_UCS (dwg, &pt0, NULL, NULL, NULL));
  COMPLETE_CONTROL (VPORT, dwg_add_VPORT (dwg, NULL));
  COMPLETE_CONTROL (APPID, dwg_add_APPID (dwg, NULL));
  COMPLETE_CONTROL (DIMSTYLE, dwg_add_DIMSTYLE (dwg, NULL));
  if (version <= R_2000)
    {
      COMPLETE_CONTROL (VX, dwg_add_VX (dwg, NULL));
    }
#undef COMPLETE_CONTROL

  // the dictionaries. the NOD must be the first
  if (!dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY))
    dwg_add_DICTIONARY (dwg, NULL, "NAMED_OBJECT", UINT64_C (0));
  obj = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
  if (obj && !vars->DICTIONARY_NAMED_OBJECT)
    vars->DICTIONARY_NAMED_OBJECT
        = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);

#define COMPLETE_DICT(var, name, add)                                         \
  ref = dwg_find_dictionary (dwg, name);                                      \
  if (!ref)                                                                   \
    {                                                                         \
      add;                                                                    \
      ref = dwg_find_dictionary (dwg, name);                                  \
    }                                                                         \
  if (ref && (!vars->var || !vars->var->absolute_ref))                        \
    vars->var = ref

  COMPLETE_DICT (DICTIONARY_ACAD_GROUP, "ACAD_GROUP",
                 dwg_add_DICTIONARY (dwg, "ACAD_GROUP", NULL, UINT64_C (0)));
  if (version >= R_2000)
    {
      Dwg_Object_PLACEHOLDER *plh = NULL;
      COMPLETE_DICT (DICTIONARY_PLOTSTYLENAME, "ACAD_PLOTSTYLENAME", {
        plh = dwg_add_PLACEHOLDER (dwg);
        if (plh)
          {
            plotstyle = dwg_obj_generic_handlevalue (plh);
            dwg_add_DICTIONARYWDFLT (dwg, "ACAD_PLOTSTYLENAME", "Normal",
                                     plotstyle);
          }
      });
      if (plh && ref)
        {
          // owned by its dictionary
          plh->parent->ownerhandle
              = dwg_add_handleref (dwg, 4, ref->absolute_ref, NULL);
          add_obj_reactor (plh->parent, ref->absolute_ref);
        }
      else if (ref
               && (obj = dwg_resolve_handle_silent (dwg, ref->absolute_ref))
               && obj->fixedtype == DWG_TYPE_DICTIONARYWDFLT
               && obj->tio.object->tio.DICTIONARYWDFLT->defaultid)
        plotstyle
            = obj->tio.object->tio.DICTIONARYWDFLT->defaultid->absolute_ref;
    }
  COMPLETE_DICT (DICTIONARY_ACAD_MLINESTYLE, "ACAD_MLINESTYLE", {
    Dwg_Object_MLINESTYLE *mlstyle = dwg_add_MLINESTYLE (dwg, "Standard");
    if (mlstyle && !vars->CMLSTYLE)
      vars->CMLSTYLE = dwg_add_handleref (
          dwg, 5, dwg_obj_generic_handlevalue (mlstyle), NULL);
  });
  COMPLETE_DICT (
      DICTIONARY_PLOTSETTINGS, "ACAD_PLOTSETTINGS",
      dwg_add_DICTIONARY (dwg, "ACAD_PLOTSETTINGS", NULL, UINT64_C (0)));
  if (version >= R_2000)
    {
      COMPLETE_DICT (
          DICTIONARY_LAYOUT, "ACAD_LAYOUT",
          dwg_add_DICTIONARY (dwg, "ACAD_LAYOUT", NULL, UINT64_C (0)));
    }
#undef COMPLETE_DICT

  // the linetypes ByBlock and ByLayer are no entries of its control
  obj = dwg_get_first_object (dwg, DWG_TYPE_LTYPE_CONTROL);
  ltype_ctrl = obj ? obj->tio.object->tio.LTYPE_CONTROL : NULL;
  if (ltype_ctrl && !ltype_ctrl->byblock)
    {
      ltype = dwg_add_LTYPE (dwg, "ByBlock");
      if (ltype)
        {
          ltype->flag &= ~64; // not loaded
          ltype_ctrl->num_entries--;
          ltype_ctrl->byblock = dwg_add_handleref (
              dwg, 3, dwg_obj_generic_handlevalue (ltype), NULL);
        }
    }
  if (ltype_ctrl && !ltype_ctrl->bylayer)
    {
      ltype = dwg_add_LTYPE (dwg, "ByLayer");
      if (ltype)
        {
          ltype->flag &= ~64; // not loaded
          ltype_ctrl->num_entries--;
          ltype_ctrl->bylayer = dwg_add_handleref (
              dwg, 3, dwg_obj_generic_handlevalue (ltype), NULL);
        }
    }
  if (ltype_ctrl && ltype_ctrl->byblock && !vars->LTYPE_BYBLOCK)
    vars->LTYPE_BYBLOCK
        = dwg_add_handleref (dwg, 5, ltype_ctrl->byblock->absolute_ref, NULL);
  if (ltype_ctrl && ltype_ctrl->bylayer && !vars->LTYPE_BYLAYER)
    vars->LTYPE_BYLAYER
        = dwg_add_handleref (dwg, 5, ltype_ctrl->bylayer->absolute_ref, NULL);
  if (vars->LTYPE_BYLAYER && !vars->CELTYPE)
    vars->CELTYPE
        = dwg_add_handleref (dwg, 5, vars->LTYPE_BYLAYER->absolute_ref, NULL);
  if (!vars->LTYPE_CONTINUOUS)
    {
      ref = dwg_find_tablehandle_silent (dwg, "Continuous", "LTYPE");
      if (ref)
        vars->LTYPE_CONTINUOUS
            = dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);
      else if ((ltype = dwg_add_LTYPE (dwg, "Continuous")))
        {
          ltype->description = dwg_add_u8_input (dwg, "Solid line");
          vars->LTYPE_CONTINUOUS = dwg_add_handleref (
              dwg, 5, dwg_obj_generic_handlevalue (ltype), NULL);
        }
    }

  ref = dwg_find_tablehandle_silent (dwg, "0", "LAYER");
  if (!ref)
    {
      Dwg_Object_LAYER *layer = dwg_add_LAYER (dwg, "0");
      if (layer)
        {
          layer->color = (BITCODE_CMC){ 7, CMC_DEFAULTS };
          // the add API has the fixed PLACEHOLDER handle of a new document
          layer->plotstyle = NULL;
          ref = dwg_add_handleref (dwg, 5, dwg_obj_generic_handlevalue (layer),
                                   NULL);
        }
    }
  // also the layers added by the import
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object_LAYER *layer;
      if (dwg->object[i].fixedtype != DWG_TYPE_LAYER)
        continue;
      layer = dwg->object[i].tio.object->tio.LAYER;
      if (!layer->ltype && vars->LTYPE_CONTINUOUS)
        layer->ltype = dwg_add_handleref (
            dwg, 5, vars->LTYPE_CONTINUOUS->absolute_ref, NULL);
      if (!layer->plotstyle && plotstyle)
        layer->plotstyle = dwg_add_handleref (dwg, 5, plotstyle, NULL);
    }
  if (ref && !vars->CLAYER)
    vars->CLAYER = dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);

  if (!vars->TEXTSTYLE)
    {
      ref = dwg_find_tablehandle_silent (dwg, "Standard", "STYLE");
      if (ref)
        vars->TEXTSTYLE = dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);
      else
        {
          Dwg_Object_STYLE *style = dwg_add_STYLE (dwg, "Standard");
          if (style)
            {
              style->font_file = dwg_add_u8_input (dwg, "txt");
              style->last_height = 0.2;
              style->width_factor = 1.0;
              vars->TEXTSTYLE = dwg_add_handleref (
                  dwg, 5, dwg_obj_generic_handlevalue (style), NULL);
            }
        }
    }
  if (vars->TEXTSTYLE && !vars->DIMTXSTY)
    vars->DIMTXSTY
        = dwg_add_handleref (dwg, 5, vars->TEXTSTYLE->absolute_ref, NULL);
  if (!dwg_find_tablehandle_silent (dwg, "ACAD", "APPID"))
    dwg_add_APPID (dwg, "ACAD");
  if (!dwg_find_tablehandle_silent (dwg, "*Active", "VPORT"))
    dwg_add_VPORT (dwg, "*Active");

  // the paper space, and the BLOCK and ENDBLK of both
  obj = complete_find_block (dwg, vars->BLOCK_RECORD_PSPACE, "*Paper_Space");
  if (obj)
    pspace = obj->tio.object->tio.BLOCK_HEADER;
  else
    {
      pspace = dwg_add_BLOCK_HEADER (dwg, "*Paper_Space");
      if (!pspace)
        return 1;
      block_control->num_entries--;
      if (!block_control->num_entries)
        {
          free (block_control->entries);
          block_control->entries = NULL;
        }
    }
  pspace_hdl = dwg_obj_generic_handlevalue (pspace);
  if (!block_control->paper_space)
    block_control->paper_space = dwg_add_handleref (dwg, 3, pspace_hdl, NULL);
  if (!vars->BLOCK_RECORD_PSPACE)
    vars->BLOCK_RECORD_PSPACE = dwg_add_handleref (dwg, 5, pspace_hdl, NULL);
  dwg->block_control = *block_control;
  if (!pspace->block_entity)
    dwg_add_BLOCK (pspace, "*Paper_Space");
  if (!pspace->endblk_entity)
    dwg_add_ENDBLK (pspace);
  if (!mspace->block_entity)
    dwg_add_BLOCK (mspace, "*Model_Space");
  if (!mspace->endblk_entity)
    dwg_add_ENDBLK (mspace);

  if (version >= R_2000)
    {
      if ((!mspace->layout || !mspace->layout->absolute_ref)
          && (obj = dwg_resolve_handle_silent (dwg, mspace_hdl)))
        dwg_add_LAYOUT (obj, "Model", media);
      if ((!pspace->layout || !pspace->layout->absolute_ref)
          && (obj = dwg_resolve_handle_silent (dwg, pspace_hdl)))
        dwg_add_LAYOUT (obj, "Layout1", media);
    }
  complete_table_owners (dwg);
  return 0;
}

/* A pre-r13 drawing, decoded from a DWG, imported from its JSON or created
   via the add API, has its entities in the order of the sections, with the
   table indices and the flags of the old format. For r13 and later convert
   it to handles, owners and lists of owned entities. */

typedef struct
{
  BITCODE_RLL from; // a handle
  BITCODE_RLL to;   // its new handle, or a sort key
} Upconv_Pair;

static int
upconv_pair_cmp (const void *a, const void *b)
{
  const Upconv_Pair *pa = (const Upconv_Pair *)a;
  const Upconv_Pair *pb = (const Upconv_Pair *)b;
  if (pa->from != pb->from)
    return pa->from < pb->from ? -1 : 1;
  return pa->to < pb->to ? -1 : pa->to > pb->to;
}

static int
upconv_from_cmp (const void *key, const void *elem)
{
  const BITCODE_RLL from = ((const Upconv_Pair *)key)->from;
  const Upconv_Pair *pe = (const Upconv_Pair *)elem;
  return from < pe->from ? -1 : from > pe->from;
}

#define UPCONV_IS_LIVE(obj)                                                   \
  ((obj)->fixedtype != DWG_TYPE_FREED && (obj)->tio.object)
#define UPCONV_IS_ENTITY(obj)                                                 \
  (UPCONV_IS_LIVE (obj) && (obj)->supertype == DWG_SUPERTYPE_ENTITY)

/* An object which r13 does not have: it is not written, and nothing may
   refer to it. */
static void
upconv_drop (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
  LOG_TRACE ("Drop %s [%u] " FORMAT_HV "\n", obj->name ? obj->name : "",
             (unsigned)obj->index, obj->handle.value);
  dwg_free_object (obj);
  obj->parent = dwg;
  obj->supertype = DWG_SUPERTYPE_OBJECT;
  obj->fixedtype = DWG_TYPE_FREED;
  obj->type = DWG_TYPE_FREED;
  obj->handle.value = 0;
}

/* The object_map by the current handles */
static void
upconv_object_map (Dwg_Data *restrict dwg)
{
  if (dwg->object_map)
    hash_free (dwg->object_map);
  dwg->object_map = hash_new (dwg->num_objects + 100);
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      const Dwg_Object *obj = &dwg->object[i];
      if (UPCONV_IS_LIVE (obj) && obj->handle.value)
        hash_set (dwg->object_map, obj->handle.value, (uint64_t)i);
    }
}

/* All references to the handles map[].from point to map[].to. When objects
   got another handle the offsets of the relative references are wrong: all
   references are made absolute then. */
static void
upconv_remap_refs (Dwg_Data *restrict dwg, Upconv_Pair *restrict map,
                   const BITCODE_BL num, const bool rehandled)
{
  if (!num && !rehandled)
    return;
  if (num)
    qsort (map, num, sizeof (Upconv_Pair), upconv_pair_cmp);
  for (BITCODE_BL i = 0; i < dwg->num_object_refs; i++)
    {
      Dwg_Object_Ref *ref = dwg->object_ref[i];
      const Upconv_Pair *m = NULL;
      // code 0: a handle value like the HANDSEED, or a table index
      if (!ref || !ref->handleref.code || !ref->absolute_ref)
        continue;
      if (num)
        {
          Upconv_Pair key;
          key.from = ref->absolute_ref;
          key.to = 0;
          m = (const Upconv_Pair *)bsearch (
              &key, map, num, sizeof (Upconv_Pair), upconv_from_cmp);
        }
      if (!m && !(rehandled && ref->handleref.code > 5))
        continue;
      if (m)
        ref->absolute_ref = m->to;
      dwg_add_handle (&ref->handleref,
                      ref->handleref.code > 5 ? 4 : ref->handleref.code,
                      ref->absolute_ref, NULL);
      ref->obj = NULL;
    }
  ordered_ref_sort (dwg);
  dwg->dirty_refs = 1;
}

/* Every object needs a handle of its own. The entities of a JSON have none
   without HANDLING. With HANDLING the entities have theirs from the DWG, and
   the tables and the added objects got ones which an entity may have too:
   these get a new handle, above all others. */
static int
upconv_handles (Dwg_Data *restrict dwg)
{
  BITCODE_RLL next = dwg_next_handle (dwg);
  Upconv_Pair *hdls, *map = NULL;
  BITCODE_BL num = 0, num_map = 0;
  bool rehandled = false;

  if (dwg->header_vars.HANDSEED
      && dwg->header_vars.HANDSEED->absolute_ref > next)
    next = dwg->header_vars.HANDSEED->absolute_ref;
  hdls = (Upconv_Pair *)calloc (dwg->num_objects, sizeof (Upconv_Pair));
  if (!hdls)
    return DWG_ERR_OUTOFMEM;
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (!UPCONV_IS_LIVE (obj))
        continue;
      if (!obj->handle.value)
        {
          dwg_add_handle (&obj->handle, 0, next++, NULL);
          LOG_TRACE ("%s [%u].handle = " FORMAT_H "\n", obj->name, (unsigned)i,
                     ARGS_H (obj->handle));
          continue;
        }
      hdls[num].from = obj->handle.value;
      // the entities with a handle from the DWG first
      hdls[num].to = i;
      if (obj->supertype != DWG_SUPERTYPE_ENTITY
          || !(obj->tio.entity->flag_r11 & FLAG_R11_HAS_HANDLING))
        hdls[num].to |= UINT64_C (1) << 32;
      num++;
    }
  qsort (hdls, num, sizeof (Upconv_Pair), upconv_pair_cmp);
  for (BITCODE_BL i = 1; i < num; i++)
    {
      Dwg_Object *obj;
      if (hdls[i].from != hdls[i - 1].from)
        continue;
      // the first of them keeps it. If that is an entity of the DWG, the
      // references are to the next one, which had no such handle in the DWG
      if (!map)
        map = (Upconv_Pair *)calloc (num, sizeof (Upconv_Pair));
      if (!map)
        {
          free (hdls);
          return DWG_ERR_OUTOFMEM;
        }
      obj = &dwg->object[hdls[i].to & 0xFFFFFFFF];
      if (!(hdls[i - 1].to >> 32) && (hdls[i].to >> 32)
          && (i < 2 || hdls[i - 2].from != hdls[i].from))
        {
          map[num_map].from = obj->handle.value;
          map[num_map].to = next;
          num_map++;
        }
      LOG_TRACE ("%s [%u].handle " FORMAT_HV " => " FORMAT_HV "\n", obj->name,
                 (unsigned)obj->index, obj->handle.value, next);
      dwg_add_handle (&obj->handle, 0, next++, NULL);
      rehandled = true;
    }
  upconv_remap_refs (dwg, map, num_map, rehandled);
  free (map);
  free (hdls);
  return 0;
}

/* The name of a table record as UTF-8, to be freed. */
static char *
upconv_record_name (const Dwg_Object *restrict obj)
{
  const Dwg_Object_APPID *_obj = obj->tio.object->tio.APPID;
  char *u8 = bit_T_to_utf8 (_obj->name);
  char *name = u8 ? strdup (u8) : NULL;
  bit_free_T_utf8 (u8, _obj->name);
  return name;
}

static const char *
upconv_table (const Dwg_Object_Type type)
{
  switch (type)
    {
    case DWG_TYPE_BLOCK_HEADER:
      return "BLOCK";
    case DWG_TYPE_LAYER:
      return "LAYER";
    case DWG_TYPE_STYLE:
      return "STYLE";
    case DWG_TYPE_LTYPE:
      return "LTYPE";
    case DWG_TYPE_VIEW:
      return "VIEW";
    case DWG_TYPE_UCS:
      return "UCS";
    case DWG_TYPE_VPORT:
      return "VPORT";
    case DWG_TYPE_APPID:
      return "APPID";
    case DWG_TYPE_DIMSTYLE:
      return "DIMSTYLE";
    case DWG_TYPE_VX_TABLE_RECORD:
      return "VX";
    default:
      return NULL;
    }
}

/* The entry of a table with this name, or NULL */
static BITCODE_H
upconv_find_entry (Dwg_Data *restrict dwg, const Dwg_Object *restrict ctrl,
                   const char *restrict name)
{
  const Dwg_Object_APPID_CONTROL *_ctrl = ctrl->tio.object->tio.APPID_CONTROL;
  for (BITCODE_BL j = 0; _ctrl->entries && j < _ctrl->num_entries; j++)
    {
      const BITCODE_H ref = _ctrl->entries[j];
      const Dwg_Object *o
          = ref && ref->absolute_ref
                ? dwg_resolve_handle_silent (dwg, ref->absolute_ref)
                : NULL;
      BITCODE_T tname;
      char *u8;
      bool found;
      if (!o || !UPCONV_IS_LIVE (o) || !dwg_obj_is_table (o))
        continue;
      tname = o->tio.object->tio.APPID->name;
      u8 = bit_T_to_utf8 (tname);
      found = u8 && !strcasecmp (u8, name);
      bit_free_T_utf8 (u8, tname);
      if (found)
        return ref;
    }
  return NULL;
}

/* The control of a table record */
static Dwg_Object *
upconv_control (Dwg_Data *restrict dwg, const Dwg_Object_Type type)
{
  const char *table = upconv_table (type);
  BITCODE_H ref = table ? dwg_ctrl_table (dwg, table) : NULL;
  Dwg_Object *ctrl = ref && ref->absolute_ref
                         ? dwg_resolve_handle_silent (dwg, ref->absolute_ref)
                         : NULL;
  return ctrl && dwg_obj_is_control (ctrl) && ctrl->tio.object ? ctrl : NULL;
}

/* The tables of the DWG come with their own layer 0, text style STANDARD,
   linetype CONTINUOUS, viewport *ACTIVE and application ACAD. The ones which
   dwg_add_Document added before are no entries of their table then: two
   records with one name. Drop them, with their references to the records of
   the DWG. The same for the records which the DWG marks as deleted. */
static int
upconv_tables (Dwg_Data *restrict dwg)
{
  unsigned char *seen;
  Upconv_Pair *map = NULL;
  BITCODE_BL num_map = 0;

  seen = (unsigned char *)calloc (dwg->num_objects, 1);
  if (!seen)
    return DWG_ERR_OUTOFMEM;
#define UPCONV_SEEN(ref)                                                      \
  if ((ref) && (ref)->absolute_ref                                            \
      && (o = dwg_resolve_handle_silent (dwg, (ref)->absolute_ref)))          \
    seen[o->index] = 1
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object *o;
      Dwg_Object_APPID_CONTROL *_ctrl;
      if (!UPCONV_IS_LIVE (obj) || !dwg_obj_is_control (obj))
        continue;
      _ctrl = obj->tio.object->tio.APPID_CONTROL;
      for (BITCODE_BL j = 0; _ctrl->entries && j < _ctrl->num_entries; j++)
        {
          BITCODE_H ref = _ctrl->entries[j];
          if (!ref || !ref->absolute_ref
              || !(o = dwg_resolve_handle_silent (dwg, ref->absolute_ref)))
            continue;
          // deleted
          if (dwg_obj_is_table (o) && UPCONV_IS_LIVE (o)
              && (o->tio.object->tio.APPID->flag & 0x80))
            {
              upconv_drop (o);
              // keeps the indices of the others
              _ctrl->entries[j] = dwg_add_handleref (dwg, 2, 0, NULL);
            }
          else
            seen[o->index] = 1;
        }
      if (obj->fixedtype == DWG_TYPE_BLOCK_CONTROL)
        {
          UPCONV_SEEN (obj->tio.object->tio.BLOCK_CONTROL->model_space);
          UPCONV_SEEN (obj->tio.object->tio.BLOCK_CONTROL->paper_space);
        }
      else if (obj->fixedtype == DWG_TYPE_LTYPE_CONTROL)
        {
          UPCONV_SEEN (obj->tio.object->tio.LTYPE_CONTROL->bylayer);
          UPCONV_SEEN (obj->tio.object->tio.LTYPE_CONTROL->byblock);
        }
    }
#undef UPCONV_SEEN

  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object *ctrl;
      Dwg_Object_APPID_CONTROL *_ctrl;
      BITCODE_H *special = NULL, ref;
      char *name;
      if (seen[i] || !UPCONV_IS_LIVE (obj) || !dwg_obj_is_table (obj))
        continue;
      ctrl = upconv_control (dwg, obj->fixedtype);
      if (!ctrl)
        continue;
      _ctrl = ctrl->tio.object->tio.APPID_CONTROL;
      name = upconv_record_name (obj);
      if (!name)
        continue;
      // these are no entries
      if (ctrl->fixedtype == DWG_TYPE_BLOCK_CONTROL)
        {
          if (!strcasecmp (name, "*MODEL_SPACE"))
            special = &ctrl->tio.object->tio.BLOCK_CONTROL->model_space;
          else if (!strcasecmp (name, "*PAPER_SPACE"))
            special = &ctrl->tio.object->tio.BLOCK_CONTROL->paper_space;
        }
      else if (ctrl->fixedtype == DWG_TYPE_LTYPE_CONTROL)
        {
          if (!strcasecmp (name, "BYLAYER"))
            special = &ctrl->tio.object->tio.LTYPE_CONTROL->bylayer;
          else if (!strcasecmp (name, "BYBLOCK"))
            special = &ctrl->tio.object->tio.LTYPE_CONTROL->byblock;
        }
      if (special && (!*special || !(*special)->absolute_ref))
        {
          *special = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
          LOG_TRACE ("%s.%s = " FORMAT_REF "\n", ctrl->name, name,
                     ARGS_REF (*special));
          free (name);
          continue;
        }
      ref = special ? *special : upconv_find_entry (dwg, ctrl, name);
      if (ref && ref->absolute_ref && ref->absolute_ref != obj->handle.value)
        {
          if (!map)
            map = (Upconv_Pair *)calloc (dwg->num_objects,
                                         sizeof (Upconv_Pair));
          if (!map)
            {
              free (name);
              free (seen);
              return DWG_ERR_OUTOFMEM;
            }
          LOG_TRACE ("%s \"%s\" " FORMAT_HV " is " FORMAT_HV " of the %s\n",
                     obj->name, name, obj->handle.value, ref->absolute_ref,
                     ctrl->name);
          map[num_map].from = obj->handle.value;
          map[num_map].to = ref->absolute_ref;
          num_map++;
          upconv_drop (obj);
        }
      else
        {
          // the table has no such record
          ref = dwg_add_handleref (dwg, 2, obj->handle.value, NULL);
          PUSH_HV (_ctrl, num_entries, entries, ref);
        }
      free (name);
    }
  free (seen);
  upconv_remap_refs (dwg, map, num_map, false);
  free (map);
  return 0;
}

/* The BLOCK_HEADER of an owner reference, or NULL */
static Dwg_Object *
upconv_owner_block (Dwg_Data *restrict dwg, const BITCODE_H restrict ref)
{
  Dwg_Object *hdr = ref && ref->absolute_ref
                        ? dwg_resolve_handle_silent (dwg, ref->absolute_ref)
                        : NULL;
  return hdr && UPCONV_IS_LIVE (hdr) && hdr->fixedtype == DWG_TYPE_BLOCK_HEADER
             ? hdr
             : NULL;
}

/* The BLOCK_HEADER of a BLOCK entity without owner, as in a JSON. With the
   name of the BLOCK. Before r11 it has none: then the nth BLOCK of the
   blocks section is the one of the BLOCK_HEADER with the nth offset into
   it. Or NULL */
static Dwg_Object *
upconv_named_block (Dwg_Data *restrict dwg, const Dwg_Object *restrict obj,
                    const BITCODE_BL nth)
{
  const Dwg_Object *ctrl = upconv_control (dwg, DWG_TYPE_BLOCK_HEADER);
  const Dwg_Object_BLOCK_CONTROL *_ctrl
      = ctrl ? ctrl->tio.object->tio.BLOCK_CONTROL : NULL;
  const BITCODE_T tname = obj->tio.entity->tio.BLOCK->name;
  char *name = bit_T_to_utf8 (tname);
  const bool has_name = name && *name;
  BITCODE_H ref
      = ctrl && has_name ? upconv_find_entry (dwg, ctrl, name) : NULL;
  Dwg_Object *hdr = upconv_owner_block (dwg, ref);
  Upconv_Pair *offsets;
  BITCODE_BL num = 0;

  bit_free_T_utf8 (name, tname);
  if (hdr || has_name || !_ctrl || !_ctrl->entries
      || nth >= _ctrl->num_entries)
    return hdr;
  offsets = (Upconv_Pair *)calloc (_ctrl->num_entries, sizeof (Upconv_Pair));
  if (!offsets)
    return NULL;
  for (BITCODE_BL j = 0; j < _ctrl->num_entries; j++)
    {
      const Dwg_Object *o = upconv_owner_block (dwg, _ctrl->entries[j]);
      if (!o)
        continue;
      offsets[num].from = o->tio.object->tio.BLOCK_HEADER->block_offset_r11;
      offsets[num].to = o->index;
      num++;
    }
  qsort (offsets, num, sizeof (Upconv_Pair), upconv_pair_cmp);
  hdr = nth < num ? &dwg->object[offsets[nth].to] : NULL;
  free (offsets);
  return hdr;
}

static bool
upconv_is_vertex (const Dwg_Object_Type type)
{
  return type == DWG_TYPE_VERTEX_2D || type == DWG_TYPE_VERTEX_3D
         || type == DWG_TYPE_VERTEX_MESH || type == DWG_TYPE_VERTEX_PFACE
         || type == DWG_TYPE_VERTEX_PFACE_FACE;
}

static bool
upconv_is_polyline (const Dwg_Object_Type type)
{
  return type == DWG_TYPE_POLYLINE_2D || type == DWG_TYPE_POLYLINE_3D
         || type == DWG_TYPE_POLYLINE_MESH || type == DWG_TYPE_POLYLINE_PFACE;
}

/* The entity types whose sub-entity fields upconv_owners links. */
static bool
upconv_is_seq_owner (const Dwg_Object_Type type)
{
  return upconv_is_polyline (type) || type == DWG_TYPE_INSERT
         || type == DWG_TYPE_MINSERT;
}

/* A POLYLINE, or an INSERT with attributes: the next entities until the
   SEQEND are theirs. */
static bool
upconv_has_sequence (const Dwg_Object *restrict obj)
{
  const Dwg_Object_Entity *ent = obj->tio.entity;
  if (upconv_is_polyline (obj->fixedtype))
    return true;
  if (obj->fixedtype == DWG_TYPE_INSERT)
    return (ent->flag_r11 & FLAG_R11_HAS_ATTRIBS)
           || ent->tio.INSERT->has_attribs;
  if (obj->fixedtype == DWG_TYPE_MINSERT)
    return (ent->flag_r11 & FLAG_R11_HAS_ATTRIBS)
           || ent->tio.MINSERT->has_attribs;
  return false;
}

/* The entity is owned by this object. Linked to the previous entity of the
   owner, if any. */
static void
upconv_set_owner (Dwg_Object *restrict obj, const Dwg_Object *restrict owner,
                  const BITCODE_BB entmode, const Dwg_Object *restrict prev)
{
  Dwg_Data *dwg = obj->parent;
  Dwg_Object_Entity *ent = obj->tio.entity;

  ent->entmode = entmode;
  ent->ownerhandle = dwg_add_handleref (dwg, 4, owner->handle.value, obj);
  ent->nolinks = 0;
  ent->prev_entity
      = dwg_add_handleref (dwg, 4, prev ? prev->handle.value : 0, obj);
  ent->next_entity = dwg_add_handleref (dwg, 4, 0, obj);
  if (prev)
    prev->tio.entity->next_entity
        = dwg_add_handleref (dwg, 4, obj->handle.value, prev);
}

/* r13 has no sections of entities, and no ranges of them in a block. Each
   block owns its entities, each POLYLINE its vertices and each INSERT its
   attributes: with a list of them, and they with the handle of their owner.
   Until r2000 the entities of an owner are linked instead. The owner is
   taken from the owner handle if it is a block, else from the order: the
   entities from a BLOCK to its ENDBLK, and the others by their space.
   The order is the one of the sections, but a JUMP continues with an entity
   elsewhere: a changed entity in the extras section, which jumps back. */
static int
upconv_owners (Dwg_Data *restrict dwg)
{
  const BITCODE_BL num_objects = dwg->num_objects;
  const Dwg_Object *mspace = dwg_model_space_object (dwg);
  const Dwg_Object *pspace = dwg_paper_space_object (dwg);
  // per object: the index of its owner + 1, of its previous entity + 1,
  // the number of its entities. And the objects in their order.
  BITCODE_BL *owner, *last, *num, *order;
  BITCODE_BL cur_blk = 0, cur_seq = 0, num_order = 0, num_blk = 0;

  if (!mspace || mspace->fixedtype != DWG_TYPE_BLOCK_HEADER)
    return 0;
  if (pspace == mspace)
    pspace = NULL;
  owner = (BITCODE_BL *)calloc (num_objects, sizeof (BITCODE_BL));
  last = (BITCODE_BL *)calloc (num_objects, sizeof (BITCODE_BL));
  num = (BITCODE_BL *)calloc (num_objects, sizeof (BITCODE_BL));
  order = (BITCODE_BL *)calloc (num_objects, sizeof (BITCODE_BL));
  if (!owner || !last || !num || !order)
    {
      free (owner);
      free (last);
      free (num);
      free (order);
      return DWG_ERR_OUTOFMEM;
    }
  for (BITCODE_BL i = 0; i < num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (!UPCONV_IS_LIVE (obj))
        continue;
      if (obj->fixedtype == DWG_TYPE_BLOCK_HEADER)
        {
          // all found anew
          Dwg_Object_BLOCK_HEADER *_hdr = obj->tio.object->tio.BLOCK_HEADER;
          _hdr->block_entity = NULL;
          _hdr->endblk_entity = NULL;
          _hdr->first_entity = dwg_add_handleref (dwg, 4, 0, NULL);
          _hdr->last_entity = _hdr->first_entity;
          free (_hdr->entities);
          _hdr->entities = NULL;
          _hdr->num_owned = 0;
        }
    }
  // the order, with last as seen
  for (BITCODE_BL start = 0; start < num_objects; start++)
    {
      BITCODE_BL i = start;
      while (i < num_objects && !last[i])
        {
          Dwg_Object *obj = &dwg->object[i];
          last[i] = 1;
          if (UPCONV_IS_ENTITY (obj) && obj->fixedtype == DWG_TYPE_JUMP)
            {
              const Dwg_Object *next = dwg_resolve_jump (obj);
              upconv_drop (obj);
              if (!next)
                break;
              i = next->index;
            }
          else
            order[num_order++] = i++;
        }
    }
  memset (last, 0, num_objects * sizeof (BITCODE_BL));
  // the owners
  for (BITCODE_BL k = 0; k < num_order; k++)
    {
      const BITCODE_BL i = order[k];
      Dwg_Object *obj = &dwg->object[i];
      const Dwg_Object *hdr;
      Dwg_Object_Entity *ent;
      Dwg_Object_Type type;
      if (!UPCONV_IS_ENTITY (obj))
        continue;
      ent = obj->tio.entity;
      type = obj->fixedtype;
      if (upconv_is_vertex (type) || type == DWG_TYPE_ATTRIB
          || type == DWG_TYPE_SEQEND)
        {
          // of the entity which the add API gave it, or of the last one
          const Dwg_Object *o
              = ent->ownerhandle && ent->ownerhandle->absolute_ref
                    ? dwg_resolve_handle_silent (
                          dwg, ent->ownerhandle->absolute_ref)
                    : NULL;
          const BITCODE_BL seq
              = o && UPCONV_IS_ENTITY (o)
                        && upconv_is_seq_owner (o->fixedtype)
                    ? o->index + 1
                    : cur_seq;
          if (!seq)
            {
              upconv_drop (obj); // of no entity
              continue;
            }
          owner[i] = seq;
          if (type != DWG_TYPE_SEQEND)
            num[seq - 1]++;
          else if (seq == cur_seq)
            cur_seq = 0;
          continue;
        }
      cur_seq = 0;
      hdr = upconv_owner_block (dwg, ent->ownerhandle);
      if (type == DWG_TYPE_BLOCK)
        {
          if (ent->entmode == 3)
            {
              if (!hdr)
                hdr = upconv_named_block (dwg, obj, num_blk);
              num_blk++;
            }
          else if (!hdr)
            hdr = ent->entmode == 1 ? pspace : mspace;
          cur_blk = hdr ? hdr->index + 1 : 0;
        }
      else if (!hdr)
        {
          if (cur_blk)
            hdr = &dwg->object[cur_blk - 1];
          else if (ent->entmode != 3)
            hdr = ent->entmode == 1 ? pspace : mspace;
        }
      if (type == DWG_TYPE_ENDBLK)
        cur_blk = 0;
      if (!hdr
          || (type == DWG_TYPE_BLOCK
              && hdr->tio.object->tio.BLOCK_HEADER->block_entity)
          || (type == DWG_TYPE_ENDBLK
              && hdr->tio.object->tio.BLOCK_HEADER->endblk_entity))
        {
          upconv_drop (obj); // in no block, or a second one
          continue;
        }
      owner[i] = hdr->index + 1;
      if (type == DWG_TYPE_BLOCK)
        hdr->tio.object->tio.BLOCK_HEADER->block_entity
            = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
      else if (type == DWG_TYPE_ENDBLK)
        hdr->tio.object->tio.BLOCK_HEADER->endblk_entity
            = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
      else
        {
          num[hdr->index]++;
          if (upconv_has_sequence (obj))
            cur_seq = i + 1;
        }
    }
  // their lists and links
  for (BITCODE_BL k = 0; k < num_order; k++)
    {
      const BITCODE_BL i = order[k];
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object *own, *prev;
      Dwg_Object_Type type;
      BITCODE_H **hvp, *firstp, *lastp, ref;
      BITCODE_BL *nump;
      // announced, but without any
      if (!num[i] && UPCONV_IS_ENTITY (obj))
        {
          if (obj->fixedtype == DWG_TYPE_INSERT)
            obj->tio.entity->tio.INSERT->has_attribs = 0;
          else if (obj->fixedtype == DWG_TYPE_MINSERT)
            obj->tio.entity->tio.MINSERT->has_attribs = 0;
        }
      if (!owner[i])
        continue;
      own = &dwg->object[owner[i] - 1];
      if (!UPCONV_IS_LIVE (own))
        {
          upconv_drop (obj); // its owner was dropped
          continue;
        }
      prev = last[own->index] ? &dwg->object[last[own->index] - 1] : NULL;
      type = obj->fixedtype;
      if (own->fixedtype == DWG_TYPE_BLOCK_HEADER)
        {
          Dwg_Object_BLOCK_HEADER *_hdr = own->tio.object->tio.BLOCK_HEADER;
          const BITCODE_BB entmode = own == mspace ? 2 : own == pspace ? 1 : 0;
          if (type == DWG_TYPE_BLOCK || type == DWG_TYPE_ENDBLK)
            {
              upconv_set_owner (obj, own, entmode, NULL);
              continue;
            }
          upconv_set_owner (obj, own, entmode, prev);
          hvp = &_hdr->entities;
          nump = &_hdr->num_owned;
          firstp = &_hdr->first_entity;
          lastp = &_hdr->last_entity;
        }
      else
        {
          // the first fields of all 4 kinds of polylines are the same
          Dwg_Entity_POLYLINE_2D *_pl = own->tio.entity->tio.POLYLINE_2D;
          Dwg_Entity_INSERT *_ins = own->tio.entity->tio.INSERT;
          Dwg_Entity_MINSERT *_mins = own->tio.entity->tio.MINSERT;
          const bool is_pl = upconv_is_polyline (own->fixedtype);
          const bool is_ins = own->fixedtype == DWG_TYPE_INSERT;
          if (type == DWG_TYPE_SEQEND)
            {
              if (!is_pl && !num[own->index])
                {
                  upconv_drop (obj); // without attributes
                  continue;
                }
              upconv_set_owner (obj, own, 0, NULL);
              ref = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
              if (is_pl)
                _pl->seqend = ref;
              else if (is_ins)
                _ins->seqend = ref;
              else
                _mins->seqend = ref;
              continue;
            }
          upconv_set_owner (obj, own, 0, prev);
          if (is_pl)
            {
              _pl->has_vertex = 1;
              hvp = &_pl->vertex;
              nump = &_pl->num_owned;
              firstp = &_pl->first_vertex;
              lastp = &_pl->last_vertex;
            }
          else if (is_ins)
            {
              _ins->has_attribs = 1;
              hvp = &_ins->attribs;
              nump = &_ins->num_owned;
              firstp = &_ins->first_attrib;
              lastp = &_ins->last_attrib;
            }
          else
            {
              _mins->has_attribs = 1;
              hvp = &_mins->attribs;
              nump = &_mins->num_owned;
              firstp = &_mins->first_attrib;
              lastp = &_mins->last_attrib;
            }
        }
      if (!prev) // the first
        {
          free (*hvp);
          *hvp = (BITCODE_H *)calloc (num[own->index], sizeof (BITCODE_H));
          *nump = 0;
          if (!*hvp)
            {
              free (owner);
              free (last);
              free (num);
              free (order);
              return DWG_ERR_OUTOFMEM;
            }
          *firstp = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
        }
      if (*nump >= num[own->index]) // not counted
        continue;
      (*hvp)[*nump] = dwg_add_handleref (
          dwg,
          own->fixedtype == DWG_TYPE_BLOCK_HEADER
                  || own->fixedtype == DWG_TYPE_POLYLINE_2D
                  || own->fixedtype == DWG_TYPE_POLYLINE_3D
              ? 3
              : 4,
          obj->handle.value, NULL);
      (*nump)++;
      if (*nump == num[own->index]) // the last
        *lastp = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
      last[own->index] = i + 1;
    }
  free (owner);
  free (last);
  free (num);
  free (order);
  dwg->dirty_refs = 1;
  return 0;
}

/* The handle of the table record with the index of a pre-r13 reference.
   Sets *refp, to NULL if there is no such record. */
static void
upconv_index_ref (Dwg_Data *restrict dwg, BITCODE_H *restrict refp,
                  const char *restrict table)
{
  const BITCODE_H ref = *refp;
  BITCODE_H hdl;
  if (!ref || ref->absolute_ref)
    return;
  hdl = ref->r11_idx >= 0
            ? dwg_find_tablehandle_index (dwg, ref->r11_idx, table)
            : NULL;
  if (hdl && hdl->absolute_ref)
    {
      *refp = dwg_add_handleref (dwg, 5, hdl->absolute_ref, NULL);
      (*refp)->r11_idx = ref->r11_idx; // still the index for pre-r13
      LOG_HANDLE ("%s[%d] => " FORMAT_REF "\n", table, (int)ref->r11_idx,
                  ARGS_REF (*refp));
    }
  else
    *refp = NULL;
}

/* The same for a linetype, which may be ByLayer or ByBlock without such a
   record. Returns the r2000 ltype_flags. */
static BITCODE_BB
upconv_ltype_ref (Dwg_Data *restrict dwg, BITCODE_H *restrict refp)
{
  const BITCODE_H ref = *refp;
  if (!ref)
    return 0;
  if (!ref->absolute_ref)
    {
      // as short or char
      const int idx = ref->r11_idx;
      if (idx == 32767 || (ref->handleref.size == 1 && idx == -1))
        {
          *refp = NULL;
          return 0;
        }
      if (idx == 32766 || (ref->handleref.size == 1 && idx == -2))
        {
          *refp = NULL;
          return 1;
        }
      upconv_index_ref (dwg, refp, "LTYPE");
    }
  return *refp ? 3 : 0;
}

/* The elevation and thickness of a pre-r13 entity are common fields, with a
   flag. In r13 each entity has its own, or the elevation as z. */
static void
upconv_common (Dwg_Object *restrict obj)
{
  Dwg_Object_Entity *ent = obj->tio.entity;
  const double z
      = ent->flag_r11 & FLAG_R11_HAS_ELEVATION ? ent->elevation_r11 : 0.0;
  const double thickness
      = ent->flag_r11 & FLAG_R11_HAS_THICKNESS ? ent->thickness_r11 : 0.0;

#define UPCONV_Z(token, field)                                                  if (z != 0.0 && ent->tio.token->field == 0.0)                                   ent->tio.token->field = z
#define UPCONV_THICKNESS(token)                                                 if (thickness != 0.0 && ent->tio.token->thickness == 0.0)                       ent->tio.token->thickness = thickness
#define UPCONV_WIDTH_FACTOR(token)                                              if (ent->tio.token->width_factor == 0.0)                                        ent->tio.token->width_factor = 1.0
  switch (obj->fixedtype)
    {
    case DWG_TYPE_TEXT:
      UPCONV_Z (TEXT, elevation);
      UPCONV_THICKNESS (TEXT);
      UPCONV_WIDTH_FACTOR (TEXT);
      break;
    case DWG_TYPE_ATTRIB:
      UPCONV_Z (ATTRIB, elevation);
      UPCONV_THICKNESS (ATTRIB);
      UPCONV_WIDTH_FACTOR (ATTRIB);
      break;
    case DWG_TYPE_ATTDEF:
      UPCONV_Z (ATTDEF, elevation);
      UPCONV_THICKNESS (ATTDEF);
      UPCONV_WIDTH_FACTOR (ATTDEF);
      break;
    case DWG_TYPE_SHAPE:
      UPCONV_Z (SHAPE, ins_pt.z);
      UPCONV_THICKNESS (SHAPE);
      UPCONV_WIDTH_FACTOR (SHAPE);
      break;
    case DWG_TYPE_INSERT:
      UPCONV_Z (INSERT, ins_pt.z);
      break;
    case DWG_TYPE_MINSERT:
      UPCONV_Z (MINSERT, ins_pt.z);
      break;
    case DWG_TYPE_ARC:
      UPCONV_Z (ARC, center.z);
      UPCONV_THICKNESS (ARC);
      break;
    case DWG_TYPE_CIRCLE:
      UPCONV_Z (CIRCLE, center.z);
      UPCONV_THICKNESS (CIRCLE);
      break;
    case DWG_TYPE_LINE:
      // 2D with the flag
      if (z != 0.0 && ent->tio.LINE->start.z == 0.0
          && ent->tio.LINE->end.z == 0.0)
        ent->tio.LINE->start.z = ent->tio.LINE->end.z = z;
      UPCONV_THICKNESS (LINE);
      break;
    case DWG_TYPE_POINT:
      UPCONV_Z (POINT, z);
      UPCONV_THICKNESS (POINT);
      break;
    case DWG_TYPE_SOLID:
      UPCONV_Z (SOLID, elevation);
      UPCONV_THICKNESS (SOLID);
      break;
    case DWG_TYPE_TRACE:
      UPCONV_Z (TRACE, elevation);
      UPCONV_THICKNESS (TRACE);
      break;
    case DWG_TYPE_POLYLINE_2D:
      UPCONV_Z (POLYLINE_2D, elevation);
      UPCONV_THICKNESS (POLYLINE_2D);
      break;
    default:
      break;
    }
#undef UPCONV_Z
#undef UPCONV_THICKNESS
#undef UPCONV_WIDTH_FACTOR
}

/* The xdata of a pre-r13 object is a single group. The application of the
   next items is an item too, with its table index. In r13 each application
   has its own group, with the handle of the APPID. A layer is an index as
   well. */
static void
upconv_eed (Dwg_Data *restrict dwg, Dwg_Object *restrict obj)
{
  // the same for entities
  Dwg_Object_Object *_obj = obj->tio.object;
  Dwg_Eed *eed = _obj->eed;
  Dwg_Handle hdl;
  BITCODE_BL num = 0;
  bool is_start = false, has_appid = false, is_old = false;

  for (BITCODE_BL i = 0; eed && i < _obj->num_eed; i++)
    if (eed[i].data && eed[i].data->code == 1)
      is_old = true;
  if (!is_old)
    return;
  memset (&hdl, 0, sizeof (hdl));
  for (BITCODE_BL i = 0; i < _obj->num_eed; i++)
    {
      Dwg_Eed_Data *data = eed[i].data;
      // the old group, not encoded as such anymore
      free (eed[i].raw);
      eed[i].raw = NULL;
      if (data && data->code == 1)
        {
          BITCODE_H ref = dwg_find_tablehandle_index (
              dwg, data->u.eed_1.appid_index, "APPID");
          has_appid = ref && ref->absolute_ref;
          if (has_appid)
            dwg_add_handle (&hdl, 5, ref->absolute_ref, NULL);
          is_start = true;
        }
      if (!data || data->code == 1 || !has_appid)
        {
          free (data);
          eed[i].data = NULL;
          continue;
        }
      if (data->code == 3)
        {
          BITCODE_H ref = dwg_find_tablehandle_index (
              dwg, (int)data->u.eed_3.layer, "LAYER");
          data->u.eed_3.layer = ref ? ref->absolute_ref : 0;
        }
      eed[num] = eed[i];
      // the encoder computes the size of a group, it only needs one
      eed[num].size = is_start ? 1 : 0;
      memset (&eed[num].handle, 0, sizeof (Dwg_Handle));
      if (is_start)
        eed[num].handle = hdl;
      is_start = false;
      num++;
    }
  LOG_TRACE ("%s " FORMAT_HV ".num_eed %u => %u\n", obj->name,
             obj->handle.value, (unsigned)_obj->num_eed, (unsigned)num);
  _obj->num_eed = num;
  if (!num)
    {
      free (_obj->eed);
      _obj->eed = NULL;
    }
}

/* The table indices of a pre-r13 drawing as handles, and the properties
   which r13 keeps elsewhere. */
static void
upconv_refs (Dwg_Data *restrict dwg)
{
  Dwg_Header_Variables *vars = &dwg->header_vars;
  BITCODE_H ref, style0, layer0;

  ref = dwg_find_tablehandle_index (dwg, 0, "STYLE");
  style0 = ref && ref->absolute_ref
               ? dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL)
               : NULL;
  ref = dwg_find_tablehandle_index (dwg, 0, "LAYER");
  layer0 = ref && ref->absolute_ref
               ? dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL)
               : NULL;
  upconv_index_ref (dwg, &vars->CLAYER, "LAYER");
  upconv_index_ref (dwg, &vars->TEXTSTYLE, "STYLE");
  upconv_index_ref (dwg, &vars->UCSNAME, "UCS");
  upconv_index_ref (dwg, &vars->PUCSNAME, "UCS");
  if (vars->CELTYPE && !vars->CELTYPE->absolute_ref)
    {
      const BITCODE_BB flags = upconv_ltype_ref (dwg, &vars->CELTYPE);
      ref = flags == 1 ? vars->LTYPE_BYBLOCK : NULL; // else ByLayer
      if (!vars->CELTYPE && ref && ref->absolute_ref)
        vars->CELTYPE = dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);
    }
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      Dwg_Object_Entity *ent;
      if (!UPCONV_IS_LIVE (obj))
        continue;
      upconv_eed (dwg, obj);
      if (dwg_obj_is_table (obj) && obj->tio.object->tio.APPID)
        obj->tio.object->tio.APPID->is_xref_ref = 1; // always
      if (obj->fixedtype == DWG_TYPE_LAYER)
        {
          Dwg_Object_LAYER *layer = obj->tio.object->tio.LAYER;
          upconv_index_ref (dwg, &layer->ltype, "LTYPE");
          // off is a flag, not the negative color. Plotted, with the
          // default lineweight
          if (layer->color.index < 0)
            {
              layer->color.index = -layer->color.index;
              layer->off = 1;
            }
          layer->frozen = layer->flag & 1;
          layer->frozen_in_new = (layer->flag & 2) ? 1 : 0;
          layer->locked = (layer->flag & 4) ? 1 : 0;
          layer->plotflag = 1;
          if (!layer->linewt)
            layer->linewt = 0x1f;
          layer->flag0
              = (BITCODE_BS)((layer->frozen ? 1 : 0) | (layer->off ? 2 : 0)
                             | (layer->frozen_in_new ? 4 : 0)
                             | (layer->locked ? 8 : 0) | 16
                             | ((layer->linewt & 0x1F) << 5));
        }
      else if (obj->fixedtype == DWG_TYPE_VPORT)
        {
          // the UCS of a viewport came with r2000
          Dwg_Object_VPORT *vport = obj->tio.object->tio.VPORT;
          if (vport->ucsxdir.x == 0.0 && vport->ucsxdir.y == 0.0
              && vport->ucsxdir.z == 0.0 && vport->ucsydir.x == 0.0
              && vport->ucsydir.y == 0.0 && vport->ucsydir.z == 0.0)
            {
              vport->ucsxdir.x = 1.0;
              vport->ucsydir.y = 1.0;
            }
        }
      else if (obj->fixedtype == DWG_TYPE_LTYPE)
        {
          // only lengths
          Dwg_Object_LTYPE *ltype = obj->tio.object->tio.LTYPE;
          if (ltype->numdashes > 12)
            ltype->numdashes = 12;
          if (ltype->numdashes && !ltype->dashes)
            {
              ltype->dashes = (Dwg_LTYPE_dash *)calloc (
                  ltype->numdashes, sizeof (Dwg_LTYPE_dash));
              if (!ltype->dashes)
                ltype->numdashes = 0;
              for (BITCODE_BL j = 0; j < ltype->numdashes; j++)
                {
                  ltype->dashes[j].parent = ltype;
                  ltype->dashes[j].length = ltype->dashes_r11[j];
                }
            }
        }
      if (obj->supertype != DWG_SUPERTYPE_ENTITY)
        continue;
      ent = obj->tio.entity;
      upconv_index_ref (dwg, &ent->layer, "LAYER");
      if (!ent->layer) // needs one
        ent->layer = layer0;
      upconv_common (obj);
      if (ent->ltype && !ent->ltype->absolute_ref)
        ent->ltype_flags = upconv_ltype_ref (dwg, &ent->ltype);
      if (!ent->ltype)
        ent->isbylayerlt = ent->ltype_flags == 0;
      // ByLayer without HAS_COLOR
      if (ent->flag_r11 & FLAG_R11_HAS_COLOR)
        ent->color.index = (BITCODE_BSd)ent->color_r11;
      else if (!ent->color.index)
        ent->color.index = 256;
      if (ent->ltype_scale == 0.0)
        ent->ltype_scale = 1.0;
      switch (obj->fixedtype)
        {
        // without style it is the first one, STANDARD
        case DWG_TYPE_TEXT:
          if (!ent->tio.TEXT->style)
            ent->tio.TEXT->style = style0;
          upconv_index_ref (dwg, &ent->tio.TEXT->style, "STYLE");
          break;
        case DWG_TYPE_ATTRIB:
          if (!ent->tio.ATTRIB->style)
            ent->tio.ATTRIB->style = style0;
          upconv_index_ref (dwg, &ent->tio.ATTRIB->style, "STYLE");
          break;
        case DWG_TYPE_ATTDEF:
          if (!ent->tio.ATTDEF->style)
            ent->tio.ATTDEF->style = style0;
          upconv_index_ref (dwg, &ent->tio.ATTDEF->style, "STYLE");
          break;
        case DWG_TYPE_SHAPE:
          upconv_index_ref (dwg, &ent->tio.SHAPE->style, "STYLE");
          break;
        case DWG_TYPE_INSERT:
          upconv_index_ref (dwg, &ent->tio.INSERT->block_header, "BLOCK");
          break;
        case DWG_TYPE_MINSERT:
          upconv_index_ref (dwg, &ent->tio.MINSERT->block_header, "BLOCK");
          break;
        case DWG_TYPE_DIMENSION_ORDINATE:
        case DWG_TYPE_DIMENSION_LINEAR:
        case DWG_TYPE_DIMENSION_ALIGNED:
        case DWG_TYPE_DIMENSION_ANG3PT:
        case DWG_TYPE_DIMENSION_ANG2LN:
        case DWG_TYPE_DIMENSION_RADIUS:
        case DWG_TYPE_DIMENSION_DIAMETER:
          {
            Dwg_DIMENSION_common *dim
                = (Dwg_DIMENSION_common *)ent->tio.DIMENSION_ANG2LN;
            upconv_index_ref (dwg, &dim->block, "BLOCK");
            upconv_index_ref (dwg, &dim->dimstyle, "DIMSTYLE");
          }
          break;
        case DWG_TYPE_VIEWPORT:
          // the entity has the index of its VX record
          ref = ent->viewport && !ent->viewport->absolute_ref
                        && ent->viewport->r11_idx >= 0
                    ? dwg_find_tablehandle_index (dwg, ent->viewport->r11_idx,
                                                  "VX")
                    : NULL;
          if (ref && ref->absolute_ref)
            {
              Dwg_Object *vx
                  = dwg_resolve_handle_silent (dwg, ref->absolute_ref);
              if (vx && vx->fixedtype == DWG_TYPE_VX_TABLE_RECORD
                  && vx->tio.object)
                {
                  vx->tio.object->tio.VX_TABLE_RECORD->viewport
                      = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
                  ent->tio.VIEWPORT->vport_entity_header
                      = dwg_add_handleref (dwg, 5, ref->absolute_ref, NULL);
                }
            }
          break;
        default:
          break;
        }
    }
}

EXPORT int dwg_upconvert_preR13 (Dwg_Data *restrict dwg);

/* Not public. Converts the structures of a pre-r13 drawing to the ones of
   r13: see above. Not for a DXF import, which has them already.
   The target version must be set already. Returns 0 or an error. */
EXPORT int
dwg_upconvert_preR13 (Dwg_Data *restrict dwg)
{
  int error;

  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  if (dwg->header.version < R_13b1 || dwg->header.from_version >= R_13b1
      || (dwg->opts & DWG_OPTS_INDXF) || !dwg->num_objects)
    return 0;
  LOG_TRACE ("Upconvert the pre-r13 entities and tables\n");
  if (!dwg->object_map)
    dwg->object_map = hash_new (dwg->num_objects + 100);
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      if (!UPCONV_IS_ENTITY (obj))
        continue;
      // deleted, or without counterpart. The entities from a REPEAT to
      // its ENDREP are kept once.
      if ((obj->type > 127 && obj->type != (BITCODE_BS)obj->fixedtype)
          || obj->fixedtype == DWG_TYPE_REPEAT
          || obj->fixedtype == DWG_TYPE_ENDREP
          || obj->fixedtype == DWG_TYPE_LOAD
          || obj->fixedtype == DWG_TYPE_UNKNOWN_ENT)
        upconv_drop (obj);
    }
  error = upconv_handles (dwg);
  if (error)
    return error;
  upconv_object_map (dwg);
  error = upconv_tables (dwg);
  if (error)
    return error;
  upconv_object_map (dwg);
  error = upconv_owners (dwg);
  if (error)
    return error;
  upconv_refs (dwg);
  upconv_object_map (dwg);
  dwg_resolve_objectrefs_silent (dwg);
  return 0;
}
/* Initialize a new dwg. Which template, imperial or metric.
   Free it with dwg_delete(). NULL when out of memory. */
EXPORT Dwg_Data *
dwg_new_Document (const Dwg_Version_Type version, const int imperial,
                  const int log_level)
{
  Dwg_Data *dwg = dwg_new ();
  if (!dwg)
    return NULL;
  dwg->header.version = version;
  dwg->opts = log_level;

  (void)dwg_add_Document (dwg, imperial); // ignores errors
  return dwg;
}

/* Returns <0 on error, the new 50x klass id on success..
   -1 out of memory.
   Takes UTF-8 names only */
EXPORT int
dwg_add_class (Dwg_Data *restrict dwg, const char *const restrict dxfname,
               const char *const restrict cppname,
               const char *const restrict appname, const bool is_entity)
{
  /* calc. new number, no proxy, no is_zombie */
  BITCODE_BS i = dwg->num_classes;
  Dwg_Class *klass;
  /* Also with i == 0: the importers may have allocated the first (not yet
     counted) one. */
  Dwg_Class *classes
      = (Dwg_Class *)realloc (dwg->dwg_class, (i + 1) * sizeof (Dwg_Class));
  if (!classes)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
      return -1;
    }
  dwg->dwg_class = classes;
  klass = &dwg->dwg_class[i];
  memset (klass, 0, sizeof (Dwg_Class));
  klass->number = i + 500;
  klass->dxfname = strdup (dxfname);
  if (dwg->header.version >= R_2007)
    klass->dxfname_u = bit_utf8_to_TU ((char *restrict)dxfname, 0);
  klass->appname = dwg_add_u8_input (dwg, appname);
  klass->cppname = dwg_add_u8_input (dwg, cppname);
  klass->item_class_id = is_entity ? 0x1f2 : 0x1f3;
  dwg->num_classes++;
  return klass->number;
}

#define NEW_ENTITY(dwg, obj)                                                  \
  {                                                                           \
    BITCODE_BL idx = dwg->num_objects;                                        \
    if (dwg_add_object (dwg) < 0)                                             \
      {                                                                       \
        dwg_resolve_objectrefs_silent (dwg);                                  \
        blkobj = dwg_obj_generic_to_object (blkhdr, &error);                  \
      }                                                                       \
    /* its new refs have no ref->obj yet, as in NEW_OBJECT */                 \
    if (!dwg->dirty_refs)                                                     \
      dwg->dirty_refs = 2;                                                    \
    obj = &dwg->object[idx];                                                  \
    dwg->cur_index++;                                                         \
    obj->supertype = DWG_SUPERTYPE_ENTITY;                                    \
    obj->tio.entity                                                           \
        = (Dwg_Object_Entity *)calloc (1, sizeof (Dwg_Object_Entity));        \
    obj->tio.entity->objid = obj->index;                                      \
    obj->tio.entity->dwg = dwg;                                               \
  }

/* globals: dwg, obj, _obj, dxfname */
#define ADD_ENTITY(token)                                                     \
  obj->fixedtype = DWG_TYPE_##token;                                          \
  if (dwg->header.version > R_11)                                             \
    obj->type = DWG_TYPE_##token;                                             \
  obj->dxfname = (char *)dwg_type_dxfname (DWG_TYPE_##token);                 \
  if (memBEGINc (#token, "_3D"))                                              \
    obj->name = (char *)&#token[1];                                           \
  else                                                                        \
    obj->name = (char *)#token;                                               \
  if (!obj->dxfname)                                                          \
    {                                                                         \
      LOG_TRACE ("Unknown dxfname for %s\n", obj->name);                      \
      obj->dxfname = obj->name;                                               \
    }                                                                         \
  if (dwg->opts & DWG_OPTS_IN)                                                \
    obj->dxfname = strdup (obj->dxfname);                                     \
  if (dwg->opts & DWG_OPTS_INJSON)                                            \
    obj->name = strdup (obj->name);                                           \
  if (obj->type >= DWG_TYPE_GROUP)                                            \
    ENCODE_GET_CLASS (obj->parent, obj);                                      \
  LOG_TRACE ("  ADD_ENTITY %s [%d]\n", obj->name, obj->index);                \
  _obj = (Dwg_Entity_##token *)calloc (1, sizeof (Dwg_Entity_##token));       \
  obj->tio.entity->tio.token = (Dwg_Entity_##token *)_obj;                    \
  obj->tio.entity->tio.token->parent = obj->tio.entity;                       \
  obj->tio.entity->objid = obj->index;                                        \
  dwg_add_entity_defaults (dwg, obj->tio.entity);                             \
  if (strEQc (#token, "SEQEND") || memBEGINc (#token, "VERTEX"))              \
    obj->tio.entity->linewt = 0x1c

/* globals: dxfname, blkhdr=owner */
#define API_ADD_ENTITY(token)                                                 \
  int error;                                                                  \
  Dwg_Object *obj;                                                            \
  Dwg_Entity_##token *_obj;                                                   \
  Dwg_Object *blkobj = dwg_obj_generic_to_object (blkhdr, &error);            \
  Dwg_Data *dwg = blkobj && !error ? blkobj->parent : NULL;                   \
  if (!dwg || !blkobj                                                         \
      || !(blkobj->fixedtype == DWG_TYPE_BLOCK_HEADER                         \
           || dwg_obj_has_subentity (blkobj)))                                \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,                                \
                     "Entity %s can not be added to %s", #token,              \
                     blkobj ? dwg_type_name (blkobj->fixedtype) : "NULL");    \
      return NULL;                                                            \
    }                                                                         \
  NEW_ENTITY (dwg, obj);                                                      \
  ADD_ENTITY (token);                                                         \
  obj->tio.entity->ownerhandle                                                \
      = dwg_add_handleref (dwg, 5, blkobj->handle.value, obj);                \
  dwg_set_next_objhandle (obj);                                               \
  LOG_TRACE ("  handle " FORMAT_H "\n", ARGS_H (obj->handle));                \
  IN_POSTPROCESS_HANDLES (obj);                                               \
  if (dwg->header.version < R_10)                                             \
    dwg->header_vars.numentities++;                                           \
  dwg_insert_entity ((Dwg_Object_BLOCK_HEADER *)blkhdr, obj)

/* split into 2 to add controls before */
#define API_ADD_PREP(token)                                                   \
  int error;                                                                  \
  Dwg_Object *obj;                                                            \
  Dwg_Entity_##token *_obj;                                                   \
  Dwg_Object *blkobj = dwg_obj_generic_to_object (blkhdr, &error);            \
  Dwg_Data *dwg = blkobj && !error ? blkobj->parent : NULL;                   \
  if (!dwg || !blkobj                                                         \
      || !(blkobj->fixedtype == DWG_TYPE_BLOCK_HEADER                         \
           || dwg_obj_has_subentity (blkobj)))                                \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,                                \
                     "Entity %s can not be added to %s", #token,              \
                     blkobj ? dwg_type_name (blkobj->fixedtype) : "NULL");    \
      return NULL;                                                            \
    }

/* An add between API_ADD_PREP and here (dwg_add_VX, dwg_add_DIMSTYLE, ...)
   may have realloced dwg->object[], so blkobj is stale. Resolve it again.
   GHSA-4cc5-r3qr-m9w3 */
#define API_ADD_ENTITY2(token)                                                \
  blkobj = dwg_obj_generic_to_object (blkhdr, &error);                        \
  if (!blkobj || error)                                                       \
    {                                                                         \
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE, "Entity %s: lost the block", \
                     #token);                                                 \
      return NULL;                                                            \
    }                                                                         \
  NEW_ENTITY (dwg, obj);                                                      \
  ADD_ENTITY (token);                                                         \
  obj->tio.entity->ownerhandle                                                \
      = dwg_add_handleref (dwg, 5, blkobj->handle.value, obj);                \
  dwg_set_next_objhandle (obj);                                               \
  LOG_TRACE ("  handle " FORMAT_H "\n", ARGS_H (obj->handle));                \
  IN_POSTPROCESS_HANDLES (obj);                                               \
  if (dwg->header.version < R_10)                                             \
    dwg->header_vars.numentities++;                                           \
  dwg_insert_entity ((Dwg_Object_BLOCK_HEADER *)blkhdr, obj)

#define API_UNADD_ENTITY                                                      \
  if (dwg->header.version < R_13b1)                                           \
    obj->type = -(long)(obj->type);                                           \
  else                                                                        \
    obj->type = DWG_TYPE_UNUSED

#define ADD_OBJECT(token)                                                     \
  obj->type = obj->fixedtype = DWG_TYPE_##token;                              \
  obj->name = (char *)#token;                                                 \
  obj->dxfname = (char *)dwg_type_dxfname (DWG_TYPE_##token);                 \
  if (!obj->dxfname)                                                          \
    {                                                                         \
      LOG_TRACE ("Unknown dxfname for %s\n", obj->name);                      \
      obj->dxfname = obj->name;                                               \
    }                                                                         \
  if (dwg->opts & DWG_OPTS_IN)                                                \
    obj->dxfname = strdup (obj->dxfname);                                     \
  if (dwg->opts & DWG_OPTS_INJSON)                                            \
    obj->name = strdup (obj->name);                                           \
  if (obj->type >= DWG_TYPE_GROUP)                                            \
    ENCODE_GET_CLASS (obj->parent, obj);                                      \
  LOG_TRACE ("  ADD_OBJECT %s [%d]\n", obj->name, obj->index);                \
  _obj = (Dwg_Object_##token *)calloc (1, sizeof (Dwg_Object_##token));       \
  obj->tio.object->tio.token = (Dwg_Object_##token *)_obj;                    \
  obj->tio.object->tio.token->parent = obj->tio.object;                       \
  obj->tio.object->objid = obj->index

/* globals: dwg */
#define API_ADD_OBJECT(token)                                                 \
  int error;                                                                  \
  Dwg_Object *obj;                                                            \
  Dwg_Object_##token *_obj;                                                   \
  NEW_OBJECT (dwg, obj);                                                      \
  ADD_OBJECT (token);                                                         \
  dwg_set_next_objhandle (obj);                                               \
  LOG_TRACE ("  handle " FORMAT_H "\n", ARGS_H (obj->handle));                \
  IN_POSTPROCESS_HANDLES (obj)

EXPORT int
dwg_add_entity_defaults (Dwg_Data *restrict dwg,
                         Dwg_Object_Entity *restrict ent)
{
  int error;
  Dwg_Object *obj = dwg_ent_to_object (ent, &error);
  // const Dwg_Version_Type version = dwg->header.version;
  ent->is_xdic_missing = 1;
  ent->color.index = 256; /* ByLayer */
  // ltype either Bylayer or Continuous. if it has an ltype field, assume Cont
  if (!error && !dwg_dynapi_entity_field (obj->name, "ltype"))
    ent->isbylayerlt = 1;
  ent->ltype_scale = 1.0;
  // ltype_flags = 0; ByLayer
  // plotstyle_flags  = 0; ByLayer
  if (!error
      & (strEQc (obj->name, "SEQEND") || memBEGINc (obj->name, "VERTEX")))
    ent->linewt = 0x1c;
  else
    ent->linewt = 0x1d;
  if (dwg->header_vars.CLAYER)
    ent->layer = dwg_add_handleref (
        dwg, 5, dwg->header_vars.CLAYER->absolute_ref, NULL);
  // we cannot yet write >r2000, so no material, visualstyle, yet ...

  if (dwg->header_vars.THICKNESS != 0.0 && !error
      && dwg_dynapi_entity_field (obj->name, "thickness"))
    {
      BITCODE_BD thickness = dwg->header_vars.THICKNESS;
      dwg_dynapi_entity_set_value (obj, obj->name, "thickness", &thickness, 0);
    }
  if (!error && dwg_dynapi_entity_field (obj->name, "extrusion"))
    {
      BITCODE_BE extrusion = (BITCODE_BE){ 0.0, 0.0, 1.0 };
      dwg_dynapi_entity_set_value (ent->tio.POINT, obj->name, "extrusion",
                                   &extrusion, 0);
    }
  return 0;
}

/* Insert new entity into the block.
   We have two entity chains, one in the BLOCK_HEADER (not relative, obj always
   NULL) and the 2nd in the entities itself, these are always relative, so
   different ref. _owner may be BLOCK_HEADER or POLYLINE_*
 */
EXPORT int
dwg_insert_entity (Dwg_Object_BLOCK_HEADER *restrict _owner,
                   Dwg_Object *restrict obj)
{
  int error;
  Dwg_Data *dwg = obj->parent;
  const Dwg_Version_Type version = dwg->header.version;
  Dwg_Object *owner = dwg_obj_generic_to_object (_owner, &error);
  const Dwg_Object_Ref *mspace = dwg_model_space_ref (dwg);
  const Dwg_Object_Ref *pspace = dwg_paper_space_ref (dwg);
  Dwg_Object_Entity *ent = obj->tio.entity;

  if (!mspace)
    {
      LOG_ERROR ("dwg_insert_entity: no model space");
      return DWG_ERR_INVALIDDWG;
    }
  /* A crafted BLOCK_HEADER may claim owned entities without its entities
     vector, e.g. when its handle stream was unreadable. PUSH_HV would
     crash on entities[num_owned - 1]. GHSA-3rj8-gr5j-9r4v */
  if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER && _owner->num_owned
      && !_owner->entities)
    {
      LOG_ERROR ("dwg_insert_entity: %s num_owned %u with NULL entities",
                 owner->name, (unsigned)_owner->num_owned);
      _owner->num_owned = 0;
    }
  // set entmode and ownerhandle
  if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER
      && owner->handle.value == mspace->absolute_ref)
    ent->entmode = 2;
  else if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER && pspace
           && owner->handle.value == pspace->absolute_ref)
    ent->entmode = 1;
  else
    obj->tio.entity->ownerhandle
        = dwg_add_handleref (dwg, 4, owner->handle.value, obj);
  if (!obj->tio.entity->ownerhandle
      && (obj->fixedtype == DWG_TYPE_BLOCK || obj->fixedtype == DWG_TYPE_ENDBLK
          || obj->fixedtype == DWG_TYPE_SEQEND))
    // BLOCK,ENDBLK,SEQEND always have the ownerhandle set.
    ent->ownerhandle = dwg_add_handleref (dwg, 4, owner->handle.value, obj);

  // TODO 2004+
  if (1)
    {
      if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER
          && obj->fixedtype == DWG_TYPE_BLOCK)
        {
          _owner->block_entity
              = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
          LOG_TRACE ("%s.block_entity = " FORMAT_REF "\n", owner->name,
                     ARGS_REF (_owner->block_entity));
        }
      else if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER
               && obj->fixedtype == DWG_TYPE_ENDBLK)
        {
          _owner->endblk_entity
              = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
          LOG_TRACE ("%s.endblk_entity = " FORMAT_REF "\n", owner->name,
                     ARGS_REF (_owner->endblk_entity));
        }
      else if (obj->fixedtype == DWG_TYPE_SEQEND)
        {
          ent->prev_entity = ent->next_entity
              = dwg_add_handleref (dwg, 4, 0, NULL);
        }
      else if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER
               && (!_owner->first_entity
                   || !_owner->first_entity->absolute_ref)
               && !_owner->num_owned && !dwg_obj_is_subentity (obj))
        {
          BITCODE_H ref;
          /* decoded, not shared refs belong to the block */
          if (_owner->last_entity && _owner->last_entity != _owner->first_entity
              && !_owner->last_entity->handleref.is_global)
            free (_owner->last_entity);
          if (_owner->first_entity
              && !_owner->first_entity->handleref.is_global)
            free (_owner->first_entity);
          _owner->first_entity = _owner->last_entity
              = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
          LOG_TRACE ("%s.{first,last}_entity = " FORMAT_REF "\n", owner->name,
                     ARGS_REF (_owner->first_entity));
          ref = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
          LOG_TRACE ("%s.entities[%d] = " FORMAT_REF "\n", owner->name,
                     _owner->num_owned, ARGS_REF (ref));
          PUSH_HV (_owner, num_owned, entities, ref)
          ent->prev_entity = dwg_add_handleref (dwg, 4, 0, NULL);
          ent->next_entity = dwg_add_handleref (dwg, 4, 0, NULL);
          ent->nolinks = 0;
          LOG_TRACE ("%s.num_owned = %u\n", owner->name, _owner->num_owned);
        }
      else
        {
          Dwg_Object *prev = NULL;
          if (dwg_obj_is_subentity (obj) && obj->index)
            {
              prev = &dwg->object[obj->index - 1];
              if (!dwg_obj_is_subentity (prev))
                prev = NULL;
            }
          else if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER)
            {
              BITCODE_H ref = _owner->last_entity;
              prev = ref ? dwg_ref_object (dwg, ref) : NULL; // may fail!
              if (ref && ref != _owner->first_entity
                  && !ref->handleref.is_global)
                free (ref);
              _owner->last_entity
                  = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
              LOG_TRACE ("%s.last_entity = " FORMAT_REF "\n", owner->name,
                         ARGS_REF (_owner->last_entity));
              ref = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
              LOG_TRACE ("%s.entities[%d] = " FORMAT_REF "\n", owner->name,
                         _owner->num_owned, ARGS_REF (ref));
              PUSH_HV (_owner, num_owned, entities, ref)
              LOG_TRACE ("%s.num_owned = %u\n", owner->name,
                         _owner->num_owned);
            }
          // link prev. last to curr last
          if (prev && prev->supertype == DWG_SUPERTYPE_ENTITY)
            {
              /* With nolinks the readers take handle - 1 and handle + 1 as
                 prev and next entity. The new last entity has no next one,
                 so it gets explicit links, and the previous one only
                 implicit links when both its neighbours are adjacent. */
              if (prev->handle.value + 1 == obj->handle.value
                  && prev->tio.entity->prev_entity
                  && prev->tio.entity->prev_entity->absolute_ref
                  && prev->tio.entity->prev_entity->absolute_ref + 1
                         == prev->handle.value)
                {
                  prev->tio.entity->nolinks = 1;
                }
              else
                {
                  /* a decoded, not shared ref (the NULL handle) belongs to
                     the entity */
                  if (prev->tio.entity->next_entity
                      && !prev->tio.entity->next_entity->handleref.is_global)
                    free (prev->tio.entity->next_entity);
                  prev->tio.entity->next_entity
                      = dwg_add_handleref (dwg, 4, obj->handle.value, prev);
                  LOG_TRACE ("prev.next_entity = " FORMAT_REF "\n",
                             ARGS_REF (prev->tio.entity->next_entity));
                  prev->tio.entity->nolinks = 0;
                }
              if (ent->prev_entity && !ent->prev_entity->handleref.is_global)
                free (ent->prev_entity);
              ent->prev_entity
                  = dwg_add_handleref (dwg, 4, prev->handle.value, obj);
              LOG_TRACE ("%s.prev_entity = " FORMAT_REF "\n", obj->name,
                         ARGS_REF (ent->prev_entity));
              ent->nolinks = 0;
            }
          else
            {
              // first entity added to a loaded (previously empty) block
              if (owner->fixedtype == DWG_TYPE_BLOCK_HEADER
                  && (!_owner->first_entity
                      || !_owner->first_entity->absolute_ref))
                {
                  if (_owner->first_entity
                      && !_owner->first_entity->handleref.is_global)
                    free (_owner->first_entity);
                  _owner->first_entity
                      = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
                  LOG_TRACE ("%s.first_entity = " FORMAT_REF "\n", owner->name,
                             ARGS_REF (_owner->first_entity));
                }
              ent->prev_entity = dwg_add_handleref (dwg, 4, 0, NULL);
            }
          ent->next_entity = dwg_add_handleref (dwg, 4, 0, NULL);
        }
    }
  IN_POSTPROCESS_HANDLES (obj);
  dwg->prev_entity_index = obj->index;
  return 0;
}

/* -- For now only the entities needed for SolveSpace -- */

EXPORT Dwg_Entity_TEXT *
dwg_add_TEXT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
              const char *restrict text_value,
              const dwg_point_3d *restrict ins_pt, const double height)
{
  API_ADD_ENTITY (TEXT);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (height);
  _obj->text_value = dwg_add_u8_input (dwg, text_value);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->elevation = ins_pt->z;
  _obj->height = height;
  if (dwg->header_vars.TEXTSTYLE)
    _obj->style = dwg_add_handleref (
        dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_TEXT_r11;
      if (_obj->elevation == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  return _obj;
}

static Dwg_Entity_INSERT *
add_attrib_links (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                  Dwg_Entity_INSERT *restrict insert,
                  Dwg_Object *restrict insobj, Dwg_Object *restrict attobj)
{
  Dwg_Object *seqend = dwg_ref_object (insobj->parent, insert->seqend);
  // prev attrib
  Dwg_Object *lastobj = dwg_ref_object (insobj->parent, insert->last_attrib);
  if (!insert->has_attribs || !seqend || !lastobj) // no ATTRIB and SEQEND yet
    {
      // adding the SEQEND might realloc dwg->object[]: GHSA-4cc5-r3qr-m9w3
      const BITCODE_BL ins_idx = insobj->index, att_idx = attobj->index;
      API_ADD_ENTITY (SEQEND);
      insobj = &dwg->object[ins_idx];
      attobj = &dwg->object[att_idx];
      if (dwg->header.version <= R_12)
        obj->type = DWG_TYPE_SEQEND_r11;
      insert->has_attribs = 1;
      insert->num_owned = 1;
      obj->tio.entity->entmode = 0;
      obj->tio.entity->nolinks = 0;
      obj->tio.entity->ownerhandle
          = dwg_add_handleref (dwg, 4, insobj->handle.value, insobj);
      insert->first_attrib
          = dwg_add_handleref (dwg, 4, attobj->handle.value, insobj);
      insert->last_attrib = insert->first_attrib;
      insert->seqend = dwg_add_handleref (dwg, 3, obj->handle.value, insobj);
      insert->attribs = (BITCODE_H *)malloc (sizeof (BITCODE_H));
      insert->attribs[0] = insert->last_attrib;
      IN_POSTPROCESS_SEQEND (obj, insert->num_owned, insert->attribs);
    }
  else
    {
      Dwg_Data *dwg = insobj->parent;
      insert->last_attrib
          = dwg_add_handleref (dwg, 4, attobj->handle.value, insobj);
      attobj->tio.entity->prev_entity = insert->last_attrib;
      insert->num_owned++;
      insert->attribs = (BITCODE_H *)realloc (
          insert->attribs, insert->num_owned * sizeof (BITCODE_H));
      lastobj->tio.entity->next_entity
          = dwg_add_handleref (dwg, 3, attobj->handle.value, insobj);
      insert->attribs[insert->num_owned - 1] = insert->last_attrib;
      seqend = dwg_ref_object (dwg, insert->seqend);
      IN_POSTPROCESS_SEQEND (seqend, insert->num_owned, insert->attribs);
    }
  return insert;
}

/* This adds the ATTRIB and SEQEND to the insert,
   and the ATTDEF and ENDBLK to the block. */
EXPORT Dwg_Entity_ATTRIB *
dwg_add_Attribute (Dwg_Entity_INSERT *restrict insert, const double height,
                   const int flags, const char *restrict prompt,
                   const dwg_point_3d *restrict ins_pt,
                   const char *restrict tag, const char *restrict text_value)
{
  Dwg_Object *hdr, *attobj, *insobj;
  Dwg_Object_BLOCK_HEADER *restrict blkhdr;
  Dwg_Entity_ENDBLK *endblk;
  Dwg_Entity_ATTDEF *attdef;
  Dwg_Entity_ATTRIB *attrib;
  Dwg_Data *dwg;
  int err;

#ifndef HAVE_NONNULL
  if (!insert)
    {
      api_add_error (NULL, DWG_ERR_INVALIDHANDLE,
                     "add_Attribute: Missing insert");
      return NULL;
    }
#endif
  dwg = insert->parent ? insert->parent->dwg : NULL;
  if (!dwg_is_valid_tag (tag))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "add_Attribute: Invalid tag %s", tag);
      return NULL;
    }
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (height);
  insobj = dwg_obj_generic_to_object (insert, &err);
  if (!insobj || err)
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE,
                     "add_Attribute: No INSERT found");
      return NULL;
    }
  hdr = dwg_ref_object (insobj->parent, insert->block_header);
  if (!hdr)
    {
      api_add_error (insobj->parent, DWG_ERR_INVALIDHANDLE,
                     "add_Attribute: No INSERT.block_header found");
      return NULL;
    }
  blkhdr = hdr->tio.object->tio.BLOCK_HEADER;

  // TODO check if this ATTDEF already exists.
  attdef = dwg_add_ATTDEF (blkhdr, height, flags, prompt, ins_pt, tag,
                           text_value);
  if (!attdef)
    LOG_WARN ("No ATTDEF %s added", tag);
  // ENDBLK must exist already though
  attrib = dwg_add_ATTRIB (insert, height, flags, ins_pt, tag, text_value);
  attobj = dwg_obj_generic_to_object (attrib, &err);
  if (!attobj || err)
    {
      LOG_ERROR ("No ATTRIB %s added", tag);
      return NULL;
    }
  // the adds might have realloced dwg->object[]: GHSA-4cc5-r3qr-m9w3
  insobj = dwg_obj_generic_to_object (insert, &err);
  if (!insobj || err)
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE, "add_Attribute: INSERT lost");
      return NULL;
    }
  // dwg->header_vars.AFLAGS = flags; FIXME
  add_attrib_links (blkhdr, insert, insobj, attobj);
  return attrib;
}

EXPORT Dwg_Entity_ATTRIB *
dwg_add_ATTRIB (Dwg_Entity_INSERT *restrict insert, const double height,
                const int flags, const dwg_point_3d *restrict ins_pt,
                const char *restrict tag, const char *restrict text_value)
{
  int err;
  Dwg_Object_BLOCK_HEADER *restrict blkhdr = dwg_entity_owner (insert);
  Dwg_Object *restrict insobj;
  API_ADD_ENTITY (ATTRIB);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (height);
  // after the add, which might have realloced dwg->object[]
  insobj = dwg_obj_generic_to_object (insert, &err);
  if (!insobj || err)
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE,
                     "add_ATTRIB: No INSERT found");
      API_UNADD_ENTITY;
      return NULL;
    }
  // Only an INSERT has this layout. A MINSERT has num_cols, num_rows and
  // the spacings before its block_header and attrib links.
  // GHSA-wxfm-pjf3-hgcf
  if (insobj->fixedtype != DWG_TYPE_INSERT)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                     "add_ATTRIB: %s is not an INSERT", insobj->name);
      API_UNADD_ENTITY;
      return NULL;
    }
  if (!dwg_is_valid_tag (tag))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "add_ATTRIB: Invalid tag %s", tag);
      API_UNADD_ENTITY;
      return NULL;
    }
  _obj->tag = dwg_add_u8_input (dwg, tag);
  _obj->text_value = dwg_add_u8_input (dwg, text_value);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->elevation = ins_pt->z;
  _obj->height = height;
  // block handles
  if (dwg->header_vars.TEXTSTYLE)
    _obj->style = dwg_add_handleref (
        dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
  insert->has_attribs = 1;
  // TODO: if !blkhdr->hasattrs: error no ATTDEF
  insert->block_header
      = dwg_add_handleref (dwg, 3, blkobj->handle.value, insobj);
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_ATTRIB_r11;
      if (_obj->elevation == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  // integrate into INSERT.attribs[]
  add_attrib_links (blkhdr, insert, insobj, obj);
  return _obj;
}

/* internally used only by dwg_add_Attribute only */
EXPORT Dwg_Entity_ATTDEF *
dwg_add_ATTDEF (Dwg_Object_BLOCK_HEADER *restrict blkhdr, const double height,
                const int flags, const char *restrict prompt,
                const dwg_point_3d *restrict ins_pt, const char *restrict tag,
                const char *restrict default_value)
{
  API_ADD_ENTITY (ATTDEF);
  if (dwg->header.version < R_2_20b)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.0b",
                     "ATTDEF");
      API_UNADD_ENTITY;
      return NULL;
    }
  if (!dwg_is_valid_tag (tag))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "add_ATTRIB: Invalid tag %s", tag);
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (height);
  _obj->prompt = dwg_add_u8_input (dwg, prompt);
  _obj->tag = dwg_add_u8_input (dwg, tag);
  _obj->default_value = dwg_add_u8_input (dwg, default_value);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->elevation = ins_pt->z;
  _obj->height = height;
  // block handles
  if (dwg->header_vars.TEXTSTYLE)
    _obj->style = dwg_add_handleref (
        dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
  blkhdr->hasattrs = 1;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_ATTDEF_r11;
      if (_obj->elevation == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  return _obj;
}

EXPORT Dwg_Entity_BLOCK *
dwg_add_BLOCK (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const char *restrict name)
{
  API_ADD_ENTITY (BLOCK);
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_BLOCK_r11;
  _obj->name = dwg_add_u8_input (dwg, name);
  return _obj;
}

EXPORT Dwg_Entity_ENDBLK *
dwg_add_ENDBLK (Dwg_Object_BLOCK_HEADER *restrict blkhdr)
{
  API_ADD_ENTITY (ENDBLK);
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_ENDBLK_r11;
  dwg_fixup_BLOCKS_entities (dwg);
  return _obj;
}

EXPORT Dwg_Entity_REPEAT *
dwg_add_REPEAT (Dwg_Object_BLOCK_HEADER *restrict blkhdr)
{
  API_ADD_PREP (REPEAT);
  if (dwg->header.version > R_2_10)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s >r2.10",
                     "REPEAT");
      return NULL;
    }
  API_ADD_ENTITY2 (REPEAT);
  obj->type = DWG_TYPE_REPEAT_r11;
  return _obj;
}

EXPORT Dwg_Entity_ENDREP *
dwg_add_ENDREP (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const BITCODE_RS numcols, const BITCODE_RS numrows,
                const BITCODE_RD colspacing, const BITCODE_RD rowspacing)
{
  API_ADD_PREP (ENDREP);
  if (dwg->header.version > R_2_10)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s >r2.10",
                     "ENDREP");
      return NULL;
    }
  API_ADD_ENTITY2 (ENDREP);
  ADD_CHECK_DOUBLE (colspacing);
  ADD_CHECK_DOUBLE (rowspacing);
  _obj->numcols = numcols;
  _obj->numrows = numrows;
  _obj->colspacing = colspacing;
  _obj->rowspacing = rowspacing;
  obj->type = DWG_TYPE_ENDREP_r11;
  return _obj;
}

// owned by POLYLINE or INSERT
EXPORT Dwg_Entity_SEQEND *
dwg_add_SEQEND (dwg_ent_generic *restrict owner)
{
  dwg_ent_generic *restrict blkhdr = owner;
  API_ADD_ENTITY (SEQEND);
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_SEQEND_r11;
  return _obj;
}

/* VBA: AttachExternalReference (PathName, Name, InsertionPoint, XScale,
                                 YScale, ZScale, Rotation, bOverlay,
                                 [Password])
   Named XREF, as there is no XREF DWG type: it creates the external
   reference BLOCK_HEADER (with BLOCK/ENDBLK) and returns its INSERT. */
EXPORT Dwg_Entity_INSERT *
dwg_add_XREF (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
              const char *restrict pathname, const char *restrict name,
              const dwg_point_3d *restrict ins_pt, const double xscale,
              const double yscale, const double zscale, const double rotation,
              const int overlay, const char *restrict password)
{
  int err;
  Dwg_Object *blkobj = dwg_obj_generic_to_object (blkhdr, &err);
  Dwg_Data *dwg = blkobj && !err ? blkobj->parent : NULL;
  Dwg_Object_BLOCK_HEADER *xref;
  // Password-protected xref drawings are not supported, it's ignored.
  (void)password;
  if (!dwg)
    return NULL;
  if (dwg->header.version < R_13b1)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Unsupported XREF <r13");
      return NULL;
    }
  if (dwg_find_tablehandle (dwg, name, "BLOCK"))
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE, "block %s already exists",
                     name);
      return NULL;
    }
  xref = dwg_add_BLOCK_HEADER (dwg, name);
  if (!xref)
    return NULL;
  xref->blkisxref = 1;
  xref->xrefoverlaid = overlay ? 1 : 0;
  xref->flag = overlay ? 4 | 8 : 4;
  xref->xref_pname = dwg_add_u8_input (dwg, pathname);
  if (!dwg_add_BLOCK (xref, name) || !dwg_add_ENDBLK (xref))
    return NULL;
  return dwg_add_INSERT (blkhdr, ins_pt, name, xscale, yscale, zscale,
                         rotation);
}

EXPORT Dwg_Entity_INSERT *
dwg_add_INSERT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const dwg_point_3d *restrict ins_pt, const char *restrict name,
                const double xscale, const double yscale, const double zscale,
                const double rotation)
{
  BITCODE_H hdrref;
  API_ADD_ENTITY (INSERT);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (xscale);
  ADD_CHECK_DOUBLE (yscale);
  ADD_CHECK_DOUBLE (zscale);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  _obj->scale.x = xscale;
  _obj->scale.y = yscale;
  _obj->scale.z = zscale;
  // TODO scale_flag
  _obj->rotation = rotation;
  ADD_CHECK_ANGLE (_obj->rotation);
  if (!dwg_is_valid_name_u8 (dwg, name))
    {
      LOG_WARN ("Invalid blockname %s", name);
      // API_UNADD_ENTITY;
      // return NULL;
    }
  hdrref = dwg_find_tablehandle (dwg, name, "BLOCK");
  if (hdrref)
    {
      Dwg_Object *hdr = dwg_ref_object (dwg, hdrref);
      if (!hdr)
        return _obj;
      _obj->block_header = dwg_add_handleref (dwg, 5, hdr->handle.value, NULL);
      blkhdr = hdr->tio.object->tio.BLOCK_HEADER;
      blkhdr->used = 1;
      blkhdr->is_xref_ref = 1;
      blkhdr->num_inserts++;
      if (!blkhdr->inserts)
        blkhdr->inserts = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
      else
        blkhdr->inserts = (BITCODE_H *)realloc (
            blkhdr->inserts, blkhdr->num_inserts * sizeof (BITCODE_H));
      blkhdr->inserts[blkhdr->num_inserts - 1]
          = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
    }
  else
    {
      API_UNADD_ENTITY;
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE, "block %s not found", name);
      return NULL;
    }
  if (dwg->header.version < R_2_20b)
    _obj->block_name = dwg_add_u8_input (dwg, name);
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_INSERT_r11;
      if (_obj->ins_pt.z == 0.0)
        {
          obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
          obj->tio.entity->opts_r11 = 1;
        }
    }
  return _obj;
}

EXPORT Dwg_Entity_MINSERT *
dwg_add_MINSERT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const dwg_point_3d *restrict ins_pt,
                 const char *restrict name, const double xscale,
                 const double yscale, const double zscale,
                 const double rotation, const int num_rows, const int num_cols,
                 const double row_spacing, const double col_spacing)
{
  BITCODE_H hdrref;
  API_ADD_ENTITY (MINSERT);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (xscale);
  ADD_CHECK_DOUBLE (yscale);
  ADD_CHECK_DOUBLE (zscale);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  _obj->scale.x = xscale;
  _obj->scale.y = yscale;
  _obj->scale.z = zscale;
  // TODO scale_flag
  _obj->rotation = rotation;
  ADD_CHECK_ANGLE (_obj->rotation);
  _obj->num_rows = (BITCODE_BS)num_rows;
  _obj->num_cols = (BITCODE_BS)num_cols;
  _obj->row_spacing = row_spacing;
  _obj->col_spacing = col_spacing;
  hdrref = dwg_find_tablehandle (dwg, name, "BLOCK");
  if (hdrref)
    {
      Dwg_Object *hdr = dwg_ref_object (dwg, hdrref);
      if (!hdr)
        return _obj;
      _obj->block_header = dwg_add_handleref (dwg, 5, hdr->handle.value, NULL);
      blkhdr = hdr->tio.object->tio.BLOCK_HEADER;
      blkhdr->used = 1;
      blkhdr->is_xref_ref = 1;
      blkhdr->num_inserts++;
      if (!blkhdr->inserts)
        blkhdr->inserts = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
      else
        blkhdr->inserts = (BITCODE_H *)realloc (
            blkhdr->inserts, blkhdr->num_inserts * sizeof (BITCODE_H));
      blkhdr->inserts[blkhdr->num_inserts - 1]
          = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
    }
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_INSERT_r11;
      if (_obj->ins_pt.z == 0.0)
        {
          obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
          obj->tio.entity->opts_r11 = 1;
        }
    }
  return _obj;
}

// TODO blkhdr => pline owner
Dwg_Entity_VERTEX_2D *
dwg_add_VERTEX_2D (Dwg_Entity_POLYLINE_2D *restrict pline,
                   const dwg_point_2d *restrict point)
{
  Dwg_Object_BLOCK_HEADER *restrict blkhdr = dwg_entity_owner (pline);
  API_ADD_ENTITY (VERTEX_2D);
  obj->tio.entity->entmode = 0;
  obj->tio.entity->ownerhandle
      = dwg_add_handleref (dwg, 4, dwg_obj_generic_handlevalue (pline), obj);
  ADD_CHECK_2DPOINT (point);
  _obj->point.x = point->x;
  _obj->point.y = point->y;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_VERTEX_r11;
    }
  return _obj;
}

Dwg_Entity_VERTEX_3D *
dwg_add_VERTEX_3D (Dwg_Entity_POLYLINE_3D *restrict pline,
                   const dwg_point_3d *restrict point)
{
  Dwg_Object_BLOCK_HEADER *restrict blkhdr = dwg_entity_owner (pline);
  API_ADD_ENTITY (VERTEX_3D);
  obj->tio.entity->entmode = 0;
  obj->tio.entity->ownerhandle
      = dwg_add_handleref (dwg, 4, dwg_obj_generic_handlevalue (pline), obj);
  ADD_CHECK_3DPOINT (point);
  _obj->point.x = point->x;
  _obj->point.y = point->y;
  _obj->point.z = point->z;
  _obj->flag = FLAG_VERTEX_3D;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_VERTEX_r11;
      obj->tio.entity->opts_r11 = OPTS_R11_VERTEX_HAS_FLAG;
      if (_obj->point.z != 0.0)
        {
          obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
          obj->tio.entity->elevation_r11 = point->z;
        }
    }
  return _obj;
}

/* dwg_add_VERTEX_* and dwg_add_SEQEND may realloc dwg->object[], which
   invalidates every held Dwg_Object*. Re-resolve the polyline by index.
   GHSA-vj62-wp5x-vw7v, GHSA-c5qq-r34g-qgpc */
#define REFRESH_PL() pl = obj = &dwg->object[pl_idx]

EXPORT Dwg_Entity_POLYLINE_2D *
dwg_add_POLYLINE_2D (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const int num_pts, const dwg_point_2d *restrict pts)
{
  Dwg_Object *pl, *seq, *vtx = NULL;
  BITCODE_BL pl_idx;
  Dwg_Entity_POLYLINE_2D *_pl;
  Dwg_Entity_VERTEX_2D *_vtx;
  Dwg_Entity_SEQEND *_seq;

  API_ADD_ENTITY (POLYLINE_2D);
  pl = obj;
  pl_idx = obj->index;
  _pl = _obj;
  _pl->vertex = (BITCODE_H *)malloc (num_pts * sizeof (BITCODE_H));
  if (!_pl->vertex)
    return NULL;
  if (num_pts)
    {
      _pl->has_vertex = 1;
      obj->tio.entity->flag_r11 = FLAG_R11_HAS_ATTRIBS;
    }
  for (int i = 0; i < num_pts; i++)
    {
      _vtx = dwg_add_VERTEX_2D (_pl, &pts[i]);
      if (!_vtx)
        {
        vtx_2d_err:
          LOG_ERROR ("No VERTEX_2D[%d] added", i);
          return NULL;
        }
      REFRESH_PL ();
      vtx = dwg_obj_generic_to_object (_vtx, &error);
      if (!vtx || !vtx->tio.entity || vtx->supertype != DWG_SUPERTYPE_ENTITY)
        goto vtx_2d_err;
      vtx->tio.entity->next_entity = NULL;
      _pl->vertex[i] = dwg_add_handleref (dwg, 3, vtx->handle.value, pl);
      if (i == 0)
        _pl->first_vertex
            = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
      if (i == num_pts - 1)
        {
          vtx->tio.entity->prev_entity
              = dwg_add_handleref (dwg, 4, vtx->handle.value - 1, vtx);
          _pl->last_vertex
              = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
          // set flag 1 if closed
          if (pts[i].x == pts[0].x && pts[i].y == pts[0].y)
            {
              obj->tio.entity->opts_r11 = OPTS_R11_POLYLINE_HAS_FLAG;
              _obj->flag |= FLAG_POLYLINE_CLOSED;
            }
        }
    }
  _seq = dwg_add_SEQEND ((dwg_ent_generic *)_pl);
  if (!_seq)
    {
      LOG_ERROR ("No SEQEND added");
      return NULL;
    }
  REFRESH_PL ();
  seq = dwg_obj_generic_to_object (_seq, &error);
  _pl->seqend
      = dwg_add_handleref (dwg, 3, dwg_obj_generic_handlevalue (_seq), pl);
  pl->tio.entity->next_entity = NULL;
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_POLYLINE_r11;

  _pl->num_owned = num_pts;
  IN_POSTPROCESS_SEQEND (seq, _pl->num_owned, _pl->vertex);
  return _pl;
}

EXPORT Dwg_Entity_POLYLINE_3D *
dwg_add_POLYLINE_3D (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const int num_pts, const dwg_point_3d *restrict pts)
{
  Dwg_Object *pl, *seq, *vtx = NULL;
  BITCODE_BL pl_idx;
  Dwg_Entity_POLYLINE_3D *_pl;
  Dwg_Entity_VERTEX_3D *_vtx;
  Dwg_Entity_SEQEND *_seq;

  API_ADD_ENTITY (POLYLINE_3D);
  pl = obj;
  pl_idx = obj->index;
  _pl = _obj;
  _pl->vertex = (BITCODE_H *)malloc (num_pts * sizeof (BITCODE_H));
  if (!_pl->vertex)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
      return NULL;
    }
  obj->tio.entity->opts_r11 = OPTS_R11_POLYLINE_HAS_FLAG;
  _obj->flag = FLAG_POLYLINE_3D;
  if (num_pts)
    {
      _pl->has_vertex = 1;
      obj->tio.entity->flag_r11 = FLAG_R11_HAS_ATTRIBS;
    }
  for (int i = 0; i < num_pts; i++)
    {
      _vtx = dwg_add_VERTEX_3D (_pl, &pts[i]);
      if (!_vtx)
        {
        vtx_3d_err:
          LOG_ERROR ("No VERTEX_3D[%d] added", i);
          return NULL;
        }
      REFRESH_PL ();
      vtx = dwg_obj_generic_to_object (_vtx, &error);
      if (!vtx || !vtx->tio.entity || vtx->supertype != DWG_SUPERTYPE_ENTITY)
        goto vtx_3d_err;
      vtx->tio.entity->next_entity = NULL;
      _pl->vertex[i] = dwg_add_handleref (dwg, 3, vtx->handle.value, pl);
      if (i == 0)
        _pl->first_vertex
            = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
      if (i == num_pts - 1)
        {
          vtx->tio.entity->prev_entity
              = dwg_add_handleref (dwg, 4, vtx->handle.value - 1, vtx);
          _pl->last_vertex
              = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
          // set flag 1 if closed
          if (pts[i].x == pts[0].x && pts[i].y == pts[0].y
              && pts[i].z == pts[0].z)
            _obj->flag |= FLAG_POLYLINE_CLOSED;
        }
    }
  _seq = dwg_add_SEQEND ((dwg_ent_generic *)_pl);
  if (!_seq)
    {
      LOG_ERROR ("No SEQEND added");
      return NULL;
    }
  REFRESH_PL ();
  seq = dwg_obj_generic_to_object (_seq, &error);
  _pl->seqend
      = dwg_add_handleref (dwg, 3, dwg_obj_generic_handlevalue (_seq), pl);
  pl->tio.entity->next_entity = NULL;
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_POLYLINE_r11;

  _pl->num_owned = num_pts;
  IN_POSTPROCESS_SEQEND (seq, _pl->num_owned, _pl->vertex);
  return _pl;
}

Dwg_Entity_VERTEX_PFACE *
dwg_add_VERTEX_PFACE (Dwg_Entity_POLYLINE_PFACE *restrict pline,
                      const dwg_point_3d *restrict point)
{
  Dwg_Object_BLOCK_HEADER *restrict blkhdr = dwg_entity_owner (pline);
  API_ADD_ENTITY (VERTEX_PFACE);
  obj->tio.entity->entmode = 0;
  obj->tio.entity->ownerhandle
      = dwg_add_handleref (dwg, 4, dwg_obj_generic_handlevalue (pline), obj);
  ADD_CHECK_3DPOINT (point);
  _obj->point.x = point->x;
  _obj->point.y = point->y;
  _obj->point.z = point->z;
  obj->tio.entity->opts_r11 = OPTS_R11_VERTEX_HAS_FLAG;
  _obj->flag = FLAG_VERTEX_PFACE_MESH + FLAG_VERTEX_MESH;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_VERTEX_r11;
      if (_obj->point.z != 0.0)
        {
          obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
          obj->tio.entity->elevation_r11 = point->z;
        }
    }
  //_obj->flag = 0xc0;
  return _obj;
}

// invisible face edge if negative
// no 4th edge (ie a triangle) if the last face has index 0 (starts with 1)
Dwg_Entity_VERTEX_PFACE_FACE *
dwg_add_VERTEX_PFACE_FACE (Dwg_Entity_POLYLINE_PFACE *restrict pline,
                           const dwg_face vertind)
{
  Dwg_Object_BLOCK_HEADER *restrict blkhdr = dwg_entity_owner (pline);
  API_ADD_ENTITY (VERTEX_PFACE_FACE);
  obj->tio.entity->entmode = 0;
  obj->tio.entity->ownerhandle
      = dwg_add_handleref (dwg, 4, dwg_obj_generic_handlevalue (pline), obj);
  obj->tio.entity->opts_r11
      = OPTS_R11_VERTEX_HAS_FLAG | OPTS_R11_VERTEX_HAS_INDEX1
        | OPTS_R11_VERTEX_HAS_INDEX2 | OPTS_R11_VERTEX_HAS_INDEX3 | 0x100
        | OPTS_R11_VERTEX_HAS_NOT_X_Y;
  _obj->flag = FLAG_VERTEX_PFACE_MESH;
  _obj->vertind[0] = vertind[0];
  _obj->vertind[1] = vertind[1];
  _obj->vertind[2] = vertind[2];
  _obj->vertind[3] = vertind[3];
  if (vertind[3] != 0)
    obj->tio.entity->opts_r11 |= OPTS_R11_VERTEX_HAS_INDEX4;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_VERTEX_r11;
    }
  return _obj;
}

// Polyface individual Mesh
EXPORT Dwg_Entity_POLYLINE_PFACE *
dwg_add_POLYLINE_PFACE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                        const unsigned numverts, const unsigned numfaces,
                        const dwg_point_3d *restrict verts,
                        const dwg_face *restrict faces)
{
  Dwg_Object *pl, *seq, *vtx;
  BITCODE_BL pl_idx;
  Dwg_Entity_POLYLINE_PFACE *_pl;
  Dwg_Entity_VERTEX_PFACE *_vtx;
  Dwg_Entity_VERTEX_PFACE_FACE *_vtxf;
  Dwg_Entity_SEQEND *_seq;

  API_ADD_ENTITY (POLYLINE_PFACE);
  // Check the points before any vertex is added. A rejected vertex
  // would leave num_owned unset handles. GHSA-63w7-wh62-hg9c
  for (unsigned k = 0; k < numverts; k++)
    if (isnan (verts[k].x) || isnan (verts[k].y) || isnan (verts[k].z))
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid POLYLINE_PFACE vertex %u: NaN", k);
        API_UNADD_ENTITY;
        return NULL;
      }
  pl = obj;
  pl_idx = obj->index;
  _pl = _obj;
  _pl->vertex = (BITCODE_H *)calloc ((unsigned long)numverts + numfaces,
                                     sizeof (BITCODE_H));
  if (!_pl->vertex)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
      return NULL;
    }
  _pl->has_vertex = 1;
  obj->tio.entity->opts_r11 = OPTS_R11_POLYLINE_HAS_FLAG
                              | OPTS_R11_POLYLINE_HAS_M_VERTS
                              | OPTS_R11_POLYLINE_HAS_N_VERTS;
  // obj->tio.entity->flag_r11 = FLAG_R11_HAS_ATTRIBS; // not
  _obj->flag = FLAG_POLYLINE_PFACE_MESH;
  _pl->numverts = numverts;
  _pl->numfaces = numfaces;
  _pl->num_owned = numverts + numfaces;
  for (unsigned i = 0; i < numverts; i++)
    {
      _vtx = dwg_add_VERTEX_PFACE (_pl, &verts[i]);
      if (!_vtx)
        {
        vtx_pface_err:
          LOG_ERROR ("No VERTEX_PFACE[%d] added", i);
          _pl->num_owned = i; // only the handles set so far
          return NULL;
        }
      REFRESH_PL ();
      vtx = dwg_obj_generic_to_object (_vtx, &error);
      if (!vtx || !vtx->tio.entity || vtx->supertype != DWG_SUPERTYPE_ENTITY)
        goto vtx_pface_err;
      _pl->vertex[i] = dwg_add_handleref (dwg, 3, vtx->handle.value, pl);
      if (i == 0)
        _pl->first_vertex
            = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
    }
  for (unsigned j = 0; j < numfaces; j++)
    {
      _vtxf = dwg_add_VERTEX_PFACE_FACE (_pl, faces[j]);
      if (!_vtxf)
        {
        vtx_pface_face_err:
          LOG_ERROR ("No VERTEX_PFACE_FACE[%d] added", j);
          _pl->num_owned = numverts + j; // only the handles set so far
          return NULL;
        }
      REFRESH_PL ();
      vtx = dwg_obj_generic_to_object (_vtxf, &error);
      if (!vtx || !vtx->tio.entity || vtx->supertype != DWG_SUPERTYPE_ENTITY)
        goto vtx_pface_face_err;
      vtx->tio.entity->next_entity = NULL;
      _pl->vertex[numverts + j]
          = dwg_add_handleref (dwg, 3, vtx->handle.value, pl);
      if (j == numfaces - 1)
        {
          // FIXME
          vtx->tio.entity->prev_entity
              = dwg_add_handleref (dwg, 4, vtx->handle.value - 1, vtx);
          _pl->last_vertex
              = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
        }
    }
  _seq = dwg_add_SEQEND ((dwg_ent_generic *)_pl);
  if (!_seq)
    {
      LOG_ERROR ("No SEQEND added");
      return NULL;
    }
  REFRESH_PL ();
  seq = dwg_obj_generic_to_object (_seq, &error);
  _pl->seqend
      = dwg_add_handleref (dwg, 3, dwg_obj_generic_handlevalue (_seq), pl);
  IN_POSTPROCESS_SEQEND (seq, _pl->num_owned, _pl->vertex);
  pl->tio.entity->next_entity = NULL; // fixup
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_POLYLINE_r11;
  return _pl;
}

Dwg_Entity_VERTEX_MESH *
dwg_add_VERTEX_MESH (Dwg_Entity_POLYLINE_MESH *restrict pline,
                     const dwg_point_3d *restrict point)
{
  Dwg_Object_BLOCK_HEADER *restrict blkhdr = dwg_entity_owner (pline);
  API_ADD_ENTITY (VERTEX_MESH);
  obj->tio.entity->entmode = 0;
  obj->tio.entity->ownerhandle
      = dwg_add_handleref (dwg, 4, dwg_obj_generic_handlevalue (pline), obj);
  ADD_CHECK_3DPOINT (point);
  _obj->point.x = point->x;
  _obj->point.y = point->y;
  _obj->point.z = point->z;
  _obj->flag = FLAG_VERTEX_MESH;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_VERTEX_r11;
      // obj->tio.entity->flag_r11 = 0;
      obj->tio.entity->opts_r11 = OPTS_R11_VERTEX_HAS_FLAG;
      if (_obj->point.z != 0.0)
        {
          obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
          obj->tio.entity->elevation_r11 = point->z;
        }
    }
  return _obj;
}

EXPORT Dwg_Entity_POLYLINE_MESH *
dwg_add_POLYLINE_MESH (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                       const unsigned num_m_verts, const unsigned num_n_verts,
                       const dwg_point_3d *restrict verts)
{
  Dwg_Object *pl, *seq, *vtx;
  BITCODE_BL pl_idx;
  Dwg_Entity_POLYLINE_MESH *_pl;
  Dwg_Entity_VERTEX_MESH *_vtx;
  Dwg_Entity_SEQEND *_seq;

  API_ADD_ENTITY (POLYLINE_MESH);
  // Check the points before any vertex is added. A rejected vertex
  // would leave num_owned unset handles. GHSA-63w7-wh62-hg9c
  for (unsigned long k = 0; k < (unsigned long)num_m_verts * num_n_verts; k++)
    if (isnan (verts[k].x) || isnan (verts[k].y) || isnan (verts[k].z))
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid POLYLINE_MESH vertex %lu: NaN", k);
        API_UNADD_ENTITY;
        return NULL;
      }
  pl = obj;
  pl_idx = obj->index;
  _pl = _obj;
  _pl->vertex = (BITCODE_H *)calloc ((unsigned long)num_m_verts * num_n_verts,
                                     sizeof (BITCODE_H));
  if (!_pl->vertex)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
      return NULL;
    }
  _pl->flag = FLAG_POLYLINE_MESH;
  _pl->num_m_verts = num_m_verts;
  _pl->num_n_verts = num_n_verts;
  _pl->num_owned = num_m_verts * num_n_verts;
  if (_pl->num_owned)
    _pl->has_vertex = 1;
  for (unsigned i = 0; i < _pl->num_owned; i++)
    {
      _vtx = dwg_add_VERTEX_MESH (_pl, &verts[i]);
      if (!_vtx)
        {
        vtx_mesh_err:
          LOG_ERROR ("No VERTEX_MESH[%d] added", i);
          _pl->num_owned = i; // only the handles set so far
          return NULL;
        }
      REFRESH_PL ();
      vtx = dwg_obj_generic_to_object (_vtx, &error);
      if (!vtx || !vtx->tio.entity || vtx->supertype != DWG_SUPERTYPE_ENTITY)
        goto vtx_mesh_err;
      vtx->tio.entity->next_entity = NULL;
      _pl->vertex[i] = dwg_add_handleref (dwg, 3, vtx->handle.value, pl);
      if (i == 0)
        _pl->first_vertex
            = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
      if (i == _pl->num_owned - 1)
        {
          vtx->tio.entity->prev_entity
              = dwg_add_handleref (dwg, 4, vtx->handle.value - 1, vtx);
          _pl->last_vertex
              = dwg_add_handleref (dwg, 4, vtx->handle.value, NULL);
        }
    }
  _seq = dwg_add_SEQEND ((dwg_ent_generic *)_pl);
  if (!_seq)
    {
      LOG_ERROR ("No SEQEND added");
      return NULL;
    }
  REFRESH_PL ();
  seq = dwg_obj_generic_to_object (_seq, &error);
  _pl->seqend
      = dwg_add_handleref (dwg, 3, dwg_obj_generic_handlevalue (_seq), pl);
  pl->tio.entity->next_entity = NULL;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_POLYLINE_r11;
      obj->tio.entity->opts_r11 = OPTS_R11_POLYLINE_HAS_FLAG;
      if (_pl->num_owned)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ATTRIBS;
      if (num_m_verts)
        obj->tio.entity->opts_r11 |= OPTS_R11_POLYLINE_HAS_M_VERTS;
      if (num_n_verts)
        obj->tio.entity->opts_r11 |= OPTS_R11_POLYLINE_HAS_N_VERTS;
    }
  IN_POSTPROCESS_SEQEND (seq, _pl->num_owned, _pl->vertex);
  return _pl;
}

EXPORT Dwg_Entity_ARC *
dwg_add_ARC (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
             const dwg_point_3d *restrict center, const double radius,
             const double start_angle, const double end_angle)
{
  API_ADD_PREP (ARC)
  if (dwg->header.version < R_10 && center->z != 0.0)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "No 3D center point support");
      return NULL;
    }
  API_ADD_ENTITY2 (ARC);
  ADD_CHECK_3DPOINT (center);
  _obj->center.x = center->x;
  _obj->center.y = center->y;
  _obj->center.z = center->z;
  _obj->radius = radius;
  _obj->start_angle = start_angle;
  _obj->end_angle = end_angle;
  ADD_CHECK_ANGLE (_obj->start_angle);
  ADD_CHECK_ANGLE (_obj->end_angle);
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_ARC_r11;
      if (_obj->center.z != 0.0) {
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
        obj->tio.entity->elevation_r11 = center->z;
      }
    }
  return _obj;
}

EXPORT Dwg_Entity_CIRCLE *
dwg_add_CIRCLE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const dwg_point_3d *restrict center, const double radius)
{
  API_ADD_ENTITY (CIRCLE);
  ADD_CHECK_3DPOINT (center);
  _obj->center.x = center->x;
  _obj->center.y = center->y;
  _obj->center.z = center->z;
  _obj->radius = radius;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_CIRCLE_r11;
      // UNTESTED
      if (_obj->center.z == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  return _obj;
}

EXPORT Dwg_Entity_LINE *
dwg_add_LINE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
              const dwg_point_3d *restrict start_pt,
              const dwg_point_3d *restrict end_pt)
{
  API_ADD_ENTITY (LINE);
  ADD_CHECK_3DPOINT (start_pt);
  ADD_CHECK_3DPOINT (end_pt);
  _obj->start.x = start_pt->x;
  _obj->start.y = start_pt->y;
  _obj->start.z = start_pt->z;
  _obj->end.x = end_pt->x;
  _obj->end.y = end_pt->y;
  _obj->end.z = end_pt->z;

  if (dwg->header.version <= R_11)
    obj->type = DWG_TYPE_LINE_r11;
  // Re-type to 3DLINE for pre-R10 versions when z != 0
  if (dwg->header.version >= R_2_4 && dwg->header.version < R_10)
    {
      if (_obj->start.z != 0.0)
        {
          obj->type = DWG_TYPE_3DLINE_r11;
          obj->fixedtype = DWG_TYPE__3DLINE;
          obj->tio.entity->opts_r11 |= 1;
        }
      if (_obj->end.z != 0.0)
        {
          obj->type = DWG_TYPE_3DLINE_r11;
          obj->fixedtype = DWG_TYPE__3DLINE;
          obj->tio.entity->opts_r11 |= 2;
        }
    }
  // R_10 has 3DLINE entity but it's duplicative with LINE
  if ((dwg->header.version == R_10 || dwg->header.version == R_11)
      && _obj->start.z == 0.0 && _obj->end.z == 0.0)
    obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
  return _obj;
}

EXPORT Dwg_Entity__3DLINE *
dwg_add_3DLINE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const dwg_point_3d *restrict start_pt,
                const dwg_point_3d *restrict end_pt)
{
  API_ADD_ENTITY (_3DLINE);
  if (dwg->header.version < R_2_4 || dwg->header.version > R_10)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                     "Invalid entity %s for this DWG version", "3DLINE");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (start_pt);
  ADD_CHECK_3DPOINT (end_pt);
  _obj->start.x = start_pt->x;
  _obj->start.y = start_pt->y;
  _obj->start.z = start_pt->z;
  _obj->end.x = end_pt->x;
  _obj->end.y = end_pt->y;
  _obj->end.z = end_pt->z;
  obj->type = DWG_TYPE_3DLINE_r11;
  if (dwg->header.version < R_10)
    {
      if (_obj->start.z != 0.0)
        obj->tio.entity->opts_r11 |= 1;
      if (_obj->end.z != 0.0)
        obj->tio.entity->opts_r11 |= 2;
    }
  else
    {
      if (_obj->start.z == 0.0 && _obj->end.z == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  return _obj;
}

static void
dwg_require_DIMSTYLE_Standard (Dwg_Data *restrict dwg)
{
  const char *standard = dwg->header.version < R_13 ? "STANDARD" : "Standard";
  if (!(dwg_find_tablehandle_silent (dwg, standard, "DIMSTYLE")))
    {
      Dwg_Object_DIMSTYLE *std = dwg_add_DIMSTYLE (dwg, standard);
      if (std)
        dwg->header_vars.DIMSTYLE = dwg_add_handleref (
            dwg, 5, dwg_obj_generic_handlevalue (std), NULL);
    }
}

#define DIMENSION_DEFAULTS                                                    \
  _obj->extrusion.z = 1.0;                                                    \
  if (dwg->header_vars.DIMSTYLE)                                              \
  _obj->dimstyle = dwg_add_handleref (                                        \
      dwg, 5, dwg->header_vars.DIMSTYLE->absolute_ref, NULL)

EXPORT Dwg_Entity_DIMENSION_ALIGNED *
dwg_add_DIMENSION_ALIGNED (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                           const dwg_point_3d *restrict xline1_pt,
                           const dwg_point_3d *restrict xline2_pt,
                           const dwg_point_3d *restrict text_midpt)
{
  API_ADD_PREP (DIMENSION_ALIGNED);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_ALIGNED");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_ALIGNED);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (xline1_pt);
  ADD_CHECK_3DPOINT (xline2_pt);
  ADD_CHECK_3DPOINT (text_midpt);
  _obj->text_midpt.x = text_midpt->x;
  _obj->text_midpt.y = text_midpt->y;
  //_obj->text_midpt.z= text_midpt->z;
  _obj->xline1_pt.x = xline1_pt->x;
  _obj->xline1_pt.y = xline1_pt->y;
  _obj->xline1_pt.z = xline1_pt->z;
  _obj->xline2_pt.x = xline2_pt->x;
  _obj->xline2_pt.y = xline2_pt->y;
  _obj->xline2_pt.z = xline2_pt->z;
  // TODO calc oblique_angle
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_ALIGNED;
    }
  return _obj;
}

EXPORT Dwg_Entity_DIMENSION_ANG2LN * /* DimAngular */
dwg_add_DIMENSION_ANG2LN (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                          const dwg_point_3d *restrict center_pt,
                          const dwg_point_3d *restrict xline1end_pt,
                          const dwg_point_3d *restrict xline2end_pt,
                          const dwg_point_3d *restrict text_midpt)
{
  API_ADD_PREP (DIMENSION_ANG2LN);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_ANG2LN");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_ANG2LN);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (center_pt);
  ADD_CHECK_3DPOINT (xline1end_pt);
  ADD_CHECK_3DPOINT (xline2end_pt);
  ADD_CHECK_3DPOINT (text_midpt);
  _obj->def_pt.x = center_pt->x;
  _obj->def_pt.y = center_pt->y;
  _obj->def_pt.z = center_pt->z;
  _obj->text_midpt.x = text_midpt->x;
  _obj->text_midpt.y = text_midpt->y;
  //_obj->text_midpt.z= text_midpt->z;
  // TODO calc xline1start_pt, xline2start_pt
  _obj->xline1end_pt.x = xline1end_pt->x;
  _obj->xline1end_pt.y = xline1end_pt->y;
  _obj->xline1end_pt.z = xline1end_pt->z;
  _obj->xline2end_pt.x = xline2end_pt->x;
  _obj->xline2end_pt.y = xline2end_pt->y;
  _obj->xline2end_pt.z = xline2end_pt->z;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_ANG2LN;
    }
  return _obj;
}

EXPORT Dwg_Entity_DIMENSION_ANG3PT *
dwg_add_DIMENSION_ANG3PT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                          const dwg_point_3d *restrict center_pt,
                          const dwg_point_3d *restrict xline1_pt,
                          const dwg_point_3d *restrict xline2_pt,
                          const dwg_point_3d *restrict text_midpt)
{
  API_ADD_PREP (DIMENSION_ANG3PT);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_ANG3PT");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_ANG3PT);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (center_pt);
  ADD_CHECK_3DPOINT (xline1_pt);
  ADD_CHECK_3DPOINT (xline2_pt);
  ADD_CHECK_3DPOINT (text_midpt);
  _obj->center_pt.x = center_pt->x;
  _obj->center_pt.y = center_pt->y;
  _obj->center_pt.z = center_pt->z;
  _obj->text_midpt.x = text_midpt->x;
  _obj->text_midpt.y = text_midpt->y;
  //_obj->text_midpt.z = text_midpt->z;
  _obj->xline1_pt.x = xline1_pt->x;
  _obj->xline1_pt.y = xline1_pt->y;
  _obj->xline1_pt.z = xline1_pt->z;
  _obj->xline2_pt.x = xline2_pt->x;
  _obj->xline2_pt.y = xline2_pt->y;
  _obj->xline2_pt.z = xline2_pt->z;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_ANG3PT;
    }
  return _obj;
}

EXPORT Dwg_Entity_DIMENSION_DIAMETER *
dwg_add_DIMENSION_DIAMETER (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                            const dwg_point_3d *restrict chord_pt,
                            const dwg_point_3d *restrict far_chord_pt,
                            const double leader_len)
{
  API_ADD_PREP (DIMENSION_DIAMETER);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_DIAMETER");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_DIAMETER);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (chord_pt);
  ADD_CHECK_3DPOINT (far_chord_pt);
  ADD_CHECK_DOUBLE (leader_len);
  _obj->def_pt.x = far_chord_pt->x;
  _obj->def_pt.y = far_chord_pt->y;
  _obj->def_pt.z = far_chord_pt->z;
  _obj->first_arc_pt.x = chord_pt->x;
  _obj->first_arc_pt.y = chord_pt->y;
  _obj->first_arc_pt.z = chord_pt->z;
  _obj->leader_len = leader_len;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_DIAMETER;
    }
  return _obj;
}

EXPORT Dwg_Entity_DIMENSION_ORDINATE *
dwg_add_DIMENSION_ORDINATE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                            const dwg_point_3d *restrict feature_location_pt,
                            const dwg_point_3d *restrict leader_endpt,
                            const bool use_x_axis)
{
  API_ADD_PREP (DIMENSION_ORDINATE);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_ORDINATE");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_ORDINATE);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (feature_location_pt);
  ADD_CHECK_3DPOINT (leader_endpt);
  _obj->feature_location_pt.x = feature_location_pt->x;
  _obj->feature_location_pt.y = feature_location_pt->y;
  _obj->feature_location_pt.z = feature_location_pt->z;
  _obj->leader_endpt.x = leader_endpt->x;
  _obj->leader_endpt.y = leader_endpt->y;
  _obj->leader_endpt.z = leader_endpt->z;
  _obj->flag2 = (BITCODE_RC)use_x_axis;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_ORDINATE;
    }
  return _obj;
}

EXPORT Dwg_Entity_DIMENSION_RADIUS *
dwg_add_DIMENSION_RADIUS (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                          const dwg_point_3d *restrict center_pt,
                          const dwg_point_3d *restrict chord_pt,
                          const double leader_len)
{
  API_ADD_PREP (DIMENSION_RADIUS);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_RADIUS");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_RADIUS);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (center_pt);
  ADD_CHECK_3DPOINT (chord_pt);
  ADD_CHECK_DOUBLE (leader_len);
  _obj->def_pt.x = center_pt->x;
  _obj->def_pt.y = center_pt->y;
  _obj->def_pt.z = center_pt->z;
  _obj->first_arc_pt.x = chord_pt->x;
  _obj->first_arc_pt.y = chord_pt->y;
  _obj->first_arc_pt.z = chord_pt->z;
  _obj->leader_len = leader_len;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_RADIUS;
    }
  return _obj;
}

EXPORT Dwg_Entity_DIMENSION_LINEAR * /* Rotated */
dwg_add_DIMENSION_LINEAR (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                          const dwg_point_3d *restrict xline1_pt,
                          const dwg_point_3d *restrict xline2_pt,
                          const dwg_point_3d *restrict def_pt,
                          const double rotation_angle)
{
  API_ADD_PREP (DIMENSION_LINEAR);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "DIMENSION_LINEAR");
      return NULL;
    }
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (DIMENSION_LINEAR);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (xline1_pt);
  ADD_CHECK_3DPOINT (xline2_pt);
  ADD_CHECK_3DPOINT (def_pt);
  _obj->def_pt.x = def_pt->x; // dimline_pt
  _obj->def_pt.y = def_pt->y;
  _obj->def_pt.z = def_pt->z;
  _obj->xline1_pt.x = xline1_pt->x;
  _obj->xline1_pt.y = xline1_pt->y;
  _obj->xline1_pt.z = xline1_pt->z;
  _obj->xline2_pt.x = xline2_pt->x;
  _obj->xline2_pt.y = xline2_pt->y;
  _obj->xline2_pt.z = xline2_pt->z;
  _obj->dim_rotation = rotation_angle;
  ADD_CHECK_ANGLE (_obj->dim_rotation);
  // TODO calc oblique_angle
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_DIMENSION_r11;
      obj->tio.entity->flag_r11 = 64 + FLAG_R11_DIMENSION_LINEAR;
    }
  return _obj;
}

EXPORT Dwg_Entity_POINT *
dwg_add_POINT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict pt)
{
  API_ADD_ENTITY (POINT);
  if (dwg->header.version < R_2_4 && pt->z != 0.0)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "No 3D point support");
      return NULL;
    }
  ADD_CHECK_3DPOINT (pt);
  _obj->x = pt->x;
  _obj->y = pt->y;
  _obj->z = pt->z;
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_POINT_r11;
  if (dwg->header.version == R_11 || dwg->header.version == R_10)
    {
      if (_obj->z == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  if (dwg->header.version >= R_2_4 && dwg->header.version <= R_9 && _obj->z != 0.0)
    {
       obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
       obj->tio.entity->elevation_r11 = pt->z;
    }
  return _obj;
}

EXPORT Dwg_Entity__3DFACE *
dwg_add_3DFACE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const dwg_point_3d *restrict pt1,
                const dwg_point_3d *restrict pt2,
                const dwg_point_3d *restrict pt3,
                const dwg_point_3d *restrict pt4 /* may be NULL */)
{
  API_ADD_ENTITY (_3DFACE);
  if (dwg->header.version <= R_2_22)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2.22",
                     "3DFACE");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (pt1);
  ADD_CHECK_3DPOINT (pt2);
  ADD_CHECK_3DPOINT (pt3);
  _obj->corner1.x = pt1->x;
  _obj->corner1.y = pt1->y;
  _obj->corner1.z = pt1->z;
  if (dwg->header.version < R_10 && pt1->z != 0.0)
    obj->tio.entity->opts_r11 |= 1;
  _obj->corner2.x = pt2->x;
  _obj->corner2.y = pt2->y;
  _obj->corner2.z = pt2->z;
  if (dwg->header.version < R_10 && pt2->z != 0.0)
    obj->tio.entity->opts_r11 |= 2;
  _obj->corner3.x = pt3->x;
  _obj->corner3.y = pt3->y;
  _obj->corner3.z = pt3->z;
  if (dwg->header.version < R_10 && pt3->z != 0.0)
    obj->tio.entity->opts_r11 |= 3;
  if (pt4)
    {
      ADD_CHECK_3DPOINT (pt4);
      _obj->corner4.x = pt4->x;
      _obj->corner4.y = pt4->y;
      _obj->corner4.z = pt4->z;
      if (dwg->header.version < R_10 && pt4->z != 0.0)
        obj->tio.entity->opts_r11 |= 4;
    }
  else
    {
      _obj->corner4.x = pt3->x;
      _obj->corner4.y = pt3->y;
      _obj->corner4.z = pt3->z;
      if (dwg->header.version < R_10 && pt3->z != 0.0)
        obj->tio.entity->opts_r11 |= 4;
    }
  if (pt1->z == 0.0 && pt2->z == 0.0 && pt3->z == 0.0
      && (!pt4 || pt4->z == 0.0))
    {
      _obj->z_is_zero = 1;
      if (dwg->header.version == R_10 || dwg->header.version == R_11)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_3DFACE_r11;

  _obj->has_no_flags = 1; // set invis_flags extra
  return _obj;
}

EXPORT Dwg_Entity_SOLID *
dwg_add_SOLID (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict pt1,
               const dwg_point_2d *restrict pt2,
               const dwg_point_2d *restrict pt3,
               const dwg_point_2d *restrict pt4)
{
  API_ADD_ENTITY (SOLID);
  ADD_CHECK_3DPOINT (pt1);
  ADD_CHECK_2DPOINT (pt2);
  ADD_CHECK_2DPOINT (pt3);
  ADD_CHECK_2DPOINT (pt4);
  _obj->corner1.x = pt1->x;
  _obj->corner1.y = pt1->y;
  _obj->elevation = pt1->z;
  _obj->corner2.x = pt2->x;
  _obj->corner2.y = pt2->y;
  _obj->corner3.x = pt3->x;
  _obj->corner3.y = pt3->y;
  _obj->corner4.x = pt4->x;
  _obj->corner4.y = pt4->y;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_SOLID_r11;
      if (_obj->elevation != 0.0)
        obj->tio.entity->opts_r11 |= 2;
    }
  return _obj;
}

EXPORT Dwg_Entity_TRACE *
dwg_add_TRACE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict pt1,
               const dwg_point_2d *restrict pt2,
               const dwg_point_2d *restrict pt3,
               const dwg_point_2d *restrict pt4)
{
  API_ADD_ENTITY (TRACE);
  ADD_CHECK_3DPOINT (pt1);
  ADD_CHECK_2DPOINT (pt2);
  ADD_CHECK_2DPOINT (pt3);
  ADD_CHECK_2DPOINT (pt4);
  _obj->corner1.x = pt1->x;
  _obj->corner1.y = pt1->y;
  _obj->elevation = pt1->z;
  _obj->corner2.x = pt2->x;
  _obj->corner2.y = pt2->y;
  _obj->corner3.x = pt3->x;
  _obj->corner3.y = pt3->y;
  _obj->corner4.x = pt4->x;
  _obj->corner4.y = pt4->y;
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_TRACE_r11;
      if (_obj->elevation == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  return _obj;
}

EXPORT Dwg_Entity_SHAPE *
dwg_add_SHAPE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const char *restrict name, const dwg_point_3d *restrict ins_pt,
               const double scale, const double oblique_angle)
{
  API_ADD_ENTITY (SHAPE);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (scale);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  _obj->scale = scale;
  _obj->oblique_angle = oblique_angle;
  ADD_CHECK_ANGLE (_obj->oblique_angle);
  _obj->width_factor = 1.0;
  if (dwg->header_vars.TEXTSTYLE && dwg->header_vars.TEXTSTYLE->absolute_ref)
    {
      _obj->style = dwg_add_handleref (
          dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
      _obj->style_id = 1; // TODO STYLE_CONTROL index + 1
    }
  else
    _obj->style_id = 1; // Standard
  if (dwg->header.version <= R_12)
    {
      obj->type = DWG_TYPE_SHAPE_r11;
      if (_obj->ins_pt.z == 0.0)
        obj->tio.entity->flag_r11 |= FLAG_R11_HAS_ELEVATION;
    }
  return _obj;
}

EXPORT Dwg_Entity_VIEWPORT *
dwg_add_VIEWPORT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                  const char *restrict name)
{
  Dwg_Object_VX_TABLE_RECORD *vx = NULL;
  API_ADD_PREP (VIEWPORT);
  if (dwg->header.version < R_11)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r11",
                     "VIEWPORT");
      return NULL;
    }
  if (dwg->header.version < R_2004)
    {
      vx = dwg_add_VX (dwg, name);
    }
  API_ADD_ENTITY2 (VIEWPORT);
  if (dwg->header.version < R_2004 && vx)
    {
      Dwg_Object *vxobj = dwg_obj_generic_to_object (vx, &error);
      vx->is_on = 1;
      // FIXME vxobj->tio.object->ownerhandle
      vx->viewport = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
      _obj->vport_entity_header
          = dwg_add_handleref (dwg, 5, vxobj ? vxobj->handle.value : 0, NULL);
    }
  // TODO get defaults from name
  _obj->LENSLENGTH = 50.0;
  _obj->VIEWDIR.z = 1.0;
  _obj->center.x = _obj->VIEWCTR.x = 133.349991;
  _obj->center.y = _obj->VIEWCTR.y = 101.599997;
  _obj->width = 428.291613;
  _obj->height = _obj->VIEWSIZE = 228.422194;
  _obj->circle_zoom = 1000;
  _obj->status_flag = 32800;
  _obj->GRIDUNIT.x = 10.0;
  _obj->GRIDUNIT.y = 10.0;
  _obj->SNAPUNIT.x = 10.0;
  _obj->SNAPUNIT.y = 10.0;
  _obj->UCSVP = 1;
  _obj->ucsxdir.x = 1.0;
  _obj->ucsydir.y = 1.0;
  if (dwg->header.version <= R_12)
    obj->type = DWG_TYPE_VIEWPORT_r11;
  return _obj;
}

EXPORT Dwg_Entity_ELLIPSE *
dwg_add_ELLIPSE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const dwg_point_3d *restrict center, const double major_axis,
                 const double axis_ratio)
{
  API_ADD_ENTITY (ELLIPSE);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "3DSOLID");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (center);
  ADD_CHECK_DOUBLE (major_axis);
  ADD_CHECK_DOUBLE (axis_ratio); // Only (0 - 1], ie. RadiusRatio
  _obj->center.x = center->x;
  _obj->center.y = center->y;
  _obj->center.z = center->z;
  _obj->sm_axis.x = major_axis;
  _obj->sm_axis.y = major_axis;
  _obj->sm_axis.z
      = center->z; // Error 150 (eGeneralModelingFailure) when not co-planar
  _obj->axis_ratio = axis_ratio;
  if (axis_ratio > 1.0 || axis_ratio <= 0.0)
    {
      LOG_ERROR ("Illegal ELLIPSE.axis_ratio %f. Set to 1.0", axis_ratio);
      _obj->axis_ratio = 1.0;
    }
  if (major_axis == 0.0)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "Illegal ELLIPSE.major_axis 0.0, needs to be != 0");
      return NULL;
    }
  _obj->end_angle = M_PI * 2.0;
  return _obj;
}

EXPORT Dwg_Entity_SPLINE *
dwg_add_SPLINE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const int num_fit_pts, const dwg_point_3d *restrict fit_pts,
                const dwg_point_3d *restrict beg_tan_vec,
                const dwg_point_3d *restrict end_tan_vec)
{
  API_ADD_ENTITY (SPLINE);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "SPLINE");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (beg_tan_vec);
  ADD_CHECK_3DPOINT (end_tan_vec);
  _obj->beg_tan_vec.x = beg_tan_vec->x;
  _obj->beg_tan_vec.y = beg_tan_vec->y;
  _obj->beg_tan_vec.z = beg_tan_vec->z;
  _obj->end_tan_vec.x = end_tan_vec->x;
  _obj->end_tan_vec.y = end_tan_vec->y;
  _obj->end_tan_vec.z = end_tan_vec->z;
  _obj->num_fit_pts = (BITCODE_BL)num_fit_pts;
  assert (sizeof (BITCODE_3BD) == sizeof (dwg_point_3d));
  _obj->fit_pts = (BITCODE_3BD *)malloc (num_fit_pts * sizeof (BITCODE_3BD));
  if (!_obj->fit_pts)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
    }
  else
    {
      memcpy (_obj->fit_pts, fit_pts, num_fit_pts * sizeof (BITCODE_3BD));
    }
  return _obj;
}

EXPORT Dwg_Entity_REGION *
dwg_add_REGION (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const char *acis_data)
{
  const size_t len = strlen (acis_data);
  unsigned j;
  int acis_data_idx = 0;
  API_ADD_ENTITY (REGION);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "REGION");
      API_UNADD_ENTITY;
      return NULL;
    }
  _obj->num_blocks = (BITCODE_BL)((len / 4096) & 0xFFFFFFFF);
  if (len % 4096)
    _obj->num_blocks++;
  j = _obj->num_blocks;
  _obj->acis_data = (BITCODE_RC *)strdup (acis_data);
  _obj->block_size = (BITCODE_BL *)calloc (j + 1, sizeof (BITCODE_BL));
  _obj->encr_sat_data = (char **)calloc (j + 1, sizeof (char *));
  _obj->version = 1;
  _obj->unknown = 1;
  for (unsigned i = 0; i < _obj->num_blocks; i++)
    {
      int consumed = 0;
      // the last block has the rest, maybe a full one
      if (i == j - 1)
        _obj->block_size[i] = (BITCODE_BL)(len - (size_t)i * 4096);
      else
        _obj->block_size[i] = 4096;
      // continue the acis_data after the previous block
      _obj->encr_sat_data[i]
          = dwg_encrypt_SAT1 (_obj->block_size[i],
                              &_obj->acis_data[acis_data_idx], &consumed);
      acis_data_idx += consumed;
    }
  dwg_acis_wireframe (obj);
  return _obj;
}

EXPORT Dwg_Entity__3DSOLID *
dwg_add_3DSOLID (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const char *acis_data)
{
  const size_t len = strlen (acis_data);
  unsigned j;
  int acis_data_idx = 0;
  API_ADD_ENTITY (_3DSOLID);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "_3DSOLID");
      API_UNADD_ENTITY;
      return NULL;
    }
  _obj->num_blocks = (BITCODE_BL)((len / 4096) & 0xFFFFFFFF);
  if (len % 4096)
    _obj->num_blocks++;
  j = _obj->num_blocks;
  _obj->acis_data = (BITCODE_RC *)strdup (acis_data);
  _obj->block_size = (BITCODE_BL *)calloc (j + 1, sizeof (BITCODE_BL));
  _obj->encr_sat_data = (char **)calloc (j + 1, sizeof (char *));
  _obj->version = 1;
  _obj->unknown = 1;
  for (unsigned i = 0; i < j; i++)
    {
      int consumed = 0;
      // the last block has the rest, maybe a full one
      if (i == j - 1)
        _obj->block_size[i] = (BITCODE_BL)(len - (size_t)i * 4096);
      else
        _obj->block_size[i] = 4096;
      // continue the acis_data after the previous block
      _obj->encr_sat_data[i]
          = dwg_encrypt_SAT1 (_obj->block_size[i],
                              &_obj->acis_data[acis_data_idx], &consumed);
      acis_data_idx += consumed;
    }
  //_obj->encr_sat_data[j] = NULL;
  //_obj->block_size[j] = 0;
  dwg_acis_wireframe (obj);
  return _obj;
}

EXPORT Dwg_Entity_BODY *
dwg_add_BODY (Dwg_Object_BLOCK_HEADER *restrict blkhdr, const char *acis_data)
{
  const size_t len = strlen (acis_data);
  unsigned j;
  int acis_data_idx = 0;
  API_ADD_ENTITY (BODY);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "BODY");
      API_UNADD_ENTITY;
      return NULL;
    }
  _obj->num_blocks = (BITCODE_BL)((len / 4096) & 0xFFFFFFFF);
  if (len % 4096)
    _obj->num_blocks++;
  j = _obj->num_blocks;
  _obj->acis_data = (BITCODE_RC *)strdup (acis_data);
  _obj->block_size = (BITCODE_BL *)calloc (j + 1, sizeof (BITCODE_BL));
  _obj->encr_sat_data = (char **)calloc (j + 1, sizeof (char *));
  _obj->version = 1;
  _obj->unknown = 1;
  for (unsigned i = 0; i < _obj->num_blocks; i++)
    {
      int consumed = 0;
      // the last block has the rest, maybe a full one
      if (i == j - 1)
        _obj->block_size[i] = (BITCODE_BL)(len - (size_t)i * 4096);
      else
        _obj->block_size[i] = 4096;
      // continue the acis_data after the previous block
      _obj->encr_sat_data[i]
          = dwg_encrypt_SAT1 (_obj->block_size[i],
                              &_obj->acis_data[acis_data_idx], &consumed);
      acis_data_idx += consumed;
    }
  dwg_acis_wireframe (obj);
  return _obj;
}

EXPORT Dwg_Entity_RAY *
dwg_add_RAY (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
             const dwg_point_3d *restrict point,
             const dwg_point_3d *restrict vector) /* different to VBA */
{
  API_ADD_ENTITY (RAY);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "RAY");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (point);
  ADD_CHECK_3DPOINT (vector);
  _obj->point.x = point->x;
  _obj->point.y = point->y;
  _obj->point.z = point->z;
  dwg_geom_normalize ((dwg_point_3d *)&_obj->vector, *vector);
  return _obj;
}

EXPORT Dwg_Entity_XLINE *
dwg_add_XLINE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict point,
               const dwg_point_3d *restrict vector) /* different to VBA */
{
  API_ADD_ENTITY (XLINE);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "XLINE");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (point);
  ADD_CHECK_3DPOINT (vector);
  _obj->point.x = point->x;
  _obj->point.y = point->y;
  _obj->point.z = point->z;
  dwg_geom_normalize ((dwg_point_3d *)&_obj->vector, *vector);
  return _obj;
}

/* The name is the NOD entry. On NULL this is the NOD 0.1.C ("Named Object
 * Dictionary") */
EXPORT Dwg_Object_DICTIONARY *
dwg_add_DICTIONARY (Dwg_Data *restrict dwg,
                    const char *restrict name, /* the NOD entry */
                    const char *restrict key,  /* maybe NULL */
                    const BITCODE_RLL absolute_ref)
{
  Dwg_Object *nod;
  API_ADD_OBJECT (DICTIONARY);
  if (key && strNEc (key, "NAMED_OBJECT")) // the initial NOD is empty
    {
      _obj->numitems = 1;
      _obj->texts = (BITCODE_T *)calloc (1, sizeof (BITCODE_T));
      _obj->itemhandles = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
      _obj->texts[0] = dwg_add_u8_input (dwg, key);
      _obj->itemhandles[0] = dwg_add_handleref (dwg, 2, absolute_ref, NULL);
    }
  if (name)
    {
      nod = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
      if (nod)
        {
          dwg_add_DICTIONARY_item (nod->tio.object->tio.DICTIONARY, name,
                                   obj->handle.value);
          /* owner is relative, reactor absolute */
          obj->tio.object->ownerhandle
              = dwg_add_handleref (dwg, 4, nod->handle.value, obj);
          if (!obj->tio.object->num_reactors)
            add_obj_reactor (obj->tio.object, nod->handle.value);
          _obj->cloning = 1;
        }
    }
  else /* not a direct NOD item */
    {
      obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, 0, NULL);
      _obj->cloning = 1;
    }
  return _obj;
}

EXPORT Dwg_Object_DICTIONARY *
dwg_add_DICTIONARY_item (Dwg_Object_DICTIONARY *_obj, const char *restrict key,
                         const BITCODE_RLL absolute_ref)
{
  int error;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  Dwg_Data *dwg = (obj && !error) ? obj->parent : NULL;
  if (!dwg)
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE,
                     "dwg_add_DICTIONARY_item: no obj from DICTIONARY");
      return NULL;
    }
  // The dictionary may come from a handle, e.g. a NOD entry of an imported
  // file, which resolves to another object: its struct is smaller than a
  // DICTIONARY. DICTIONARYWDFLT has the same fields first.
  if (obj->fixedtype != DWG_TYPE_DICTIONARY
      && obj->fixedtype != DWG_TYPE_DICTIONARYWDFLT)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                     "dwg_add_DICTIONARY_item: %s is no DICTIONARY",
                     obj->name ? obj->name : "object");
      return NULL;
    }
  if (!_obj->numitems)
    {
      _obj->texts = (BITCODE_T *)calloc (1, sizeof (BITCODE_T));
      _obj->itemhandles = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
    }
  else
    {
      // check if text already exists, and if so just replace handle.
      for (unsigned i = 0; i < _obj->numitems; i++)
        {
          BITCODE_T *texts = _obj->texts;
          BITCODE_H *hdlv = _obj->itemhandles;
          if (!hdlv || !texts || !texts[i])
            continue;
          if (bit_eq_T (texts[i], key))
            {
              _obj->itemhandles[i]
                  = dwg_add_handleref (dwg, 2, absolute_ref, NULL);
              LOG_TRACE ("replace DICTIONARY_item %s => " FORMAT_REF "\n", key,
                         ARGS_REF (_obj->itemhandles[i]));
              return _obj;
            }
        }
      // not found:
      _obj->texts = (BITCODE_T *)realloc (
          _obj->texts, (_obj->numitems + 1) * sizeof (BITCODE_T));
      _obj->itemhandles = (BITCODE_H *)realloc (
          _obj->itemhandles, (_obj->numitems + 1) * sizeof (BITCODE_H));
    }

  _obj->texts[_obj->numitems] = dwg_add_u8_input (dwg, key);
  _obj->itemhandles[_obj->numitems]
      = dwg_add_handleref (dwg, 2, absolute_ref, NULL);
  LOG_TRACE ("add DICTIONARY_item %s => " FORMAT_REF "\n", key,
             ARGS_REF (_obj->itemhandles[_obj->numitems]));
  _obj->numitems++;
  return _obj;
}

/* Sets the NOD AcDbVariableDictionary entry key (e.g. CTABLESTYLE,
   CMLEADERSTYLE) to a DICTIONARYVAR with the string value, as AutoCAD does.
   Creates the dictionary if missing. Keeps an already existing entry, and
   returns NULL then. */
static Dwg_Object_DICTIONARYVAR *
dwg_add_dictvar (Dwg_Data *restrict dwg, const char *restrict key,
                 const char *restrict value)
{
  Dwg_Object_DICTIONARY *dict = NULL;
  BITCODE_H dictref;
  BITCODE_RLL dicthdl;
  {
    REQUIRE_CLASS ("DICTIONARYVAR");
  }
  dictref = dwg_find_dictionary (dwg, "AcDbVariableDictionary");
  if (dictref)
    {
      Dwg_Object *dictobj = dwg_ref_object (dwg, dictref);
      if (!dictobj || dictobj->fixedtype != DWG_TYPE_DICTIONARY)
        return NULL;
      if (dwg_find_dicthandle (dwg, dictref, key))
        return NULL;
      dict = dictobj->tio.object->tio.DICTIONARY;
    }
  else
    dict = dwg_add_DICTIONARY (dwg, "AcDbVariableDictionary", NULL, 0);
  if (!dict)
    return NULL;
  dicthdl = dwg_obj_generic_handlevalue (dict);
  {
    API_ADD_OBJECT (DICTIONARYVAR);
    dwg_add_DICTIONARY_item (dict, key, obj->handle.value);
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, dicthdl, obj);
    add_obj_reactor (obj->tio.object, dicthdl);
    _obj->schema = 0;
    _obj->strvalue = dwg_add_u8_input (dwg, value);
    return _obj;
  }
}

// dwg_add_DICTIONARYWDFLT (dwg, "Normal", handle (0xF));
EXPORT Dwg_Object_DICTIONARYWDFLT *
dwg_add_DICTIONARYWDFLT (Dwg_Data *restrict dwg,
                         const char *restrict name, /* the NOD entry */
                         const char *restrict key,  /* maybe NULL */
                         const BITCODE_RLL absolute_ref)
{
  Dwg_Object *nod;
  {
    REQUIRE_CLASS ("ACDBDICTIONARYWDFLT");
  }
  {
    API_ADD_OBJECT (DICTIONARYWDFLT);
    if (key)
      {
        _obj->numitems = 1;
        _obj->texts = (BITCODE_T *)calloc (1, sizeof (BITCODE_T));
        _obj->itemhandles = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
        _obj->texts[0] = dwg_add_u8_input (dwg, key);
        _obj->itemhandles[0] = dwg_add_handleref (dwg, 2, absolute_ref, NULL);
      }
    if (absolute_ref)
      {
        _obj->cloning = 1;
        _obj->defaultid = dwg_add_handleref (dwg, 5, absolute_ref, obj);
      }

    if (name)
      {
        nod = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
        if (nod)
          {
            dwg_add_DICTIONARY_item (nod->tio.object->tio.DICTIONARY, name,
                                     obj->handle.value);
            /* owner is relative, reactor absolute */
            obj->tio.object->ownerhandle
                = dwg_add_handleref (dwg, 4, nod->handle.value, obj);
            if (!obj->tio.object->num_reactors)
              add_obj_reactor (obj->tio.object, nod->handle.value);
          }
      }
    else /* not a direct NOD item */
      {
        obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, 0, NULL);
        _obj->cloning = 1;
      }

    return _obj;
  }
}

/* A color book entry: a DBCOLOR in the ACAD_COLOR dictionary with the
 * key "BOOK$NAME" or "NAME". The rgb and the names are copied from the
 * color. The entity color references it by handle (flag 0x40). */
EXPORT Dwg_Object_DBCOLOR *
dwg_add_DBCOLOR (Dwg_Data *restrict dwg, const Dwg_Color *restrict color)
{
  BITCODE_H dictref;
  Dwg_Object *dict;
  BITCODE_RLL dict_hdl;
  char *book;
  char *name;
  char key[512];
  if (dwg->header.version < R_2004
      || (bit_empty_T (color->name) && bit_empty_T (color->book_name)))
    return NULL;
  {
    REQUIRE_CLASS ("DBCOLOR");
  }
  dictref = dwg_find_dictionary (dwg, "ACAD_COLOR");
  if (!dictref)
    {
      dwg_add_DICTIONARY (dwg, "ACAD_COLOR", NULL, UINT64_C (0));
      dictref = dwg_find_dictionary (dwg, "ACAD_COLOR");
    }
  dict = dictref ? dwg_resolve_handle (dwg, dictref->absolute_ref) : NULL;
  if (!dict || dict->fixedtype != DWG_TYPE_DICTIONARY)
    return NULL;
  dict_hdl = dict->handle.value;
  book = color->book_name ? bit_T_to_utf8 (color->book_name) : NULL;
  name = color->name ? bit_T_to_utf8 (color->name) : NULL;
  snprintf (key, sizeof (key), "%s%s%s", book && *book ? book : "",
            book && *book ? "$" : "", name ? name : "");
  if (book)
    bit_free_T_utf8 (book, color->book_name);
  if (name)
    bit_free_T_utf8 (name, color->name);
  {
    API_ADD_OBJECT (DBCOLOR);
    dict = dwg_resolve_handle (dwg, dict_hdl); // the objects may have moved
    // the same as the one decoded from a color book: no index, the rgb
    _obj->color.index = 256;
    _obj->color.method = 0xc2;
    _obj->color.rgb = 0xc2000000 | (color->rgb & 0x00ffffff);
    _obj->color.name = bit_dup_T (color->name);
    _obj->color.book_name = bit_dup_T (color->book_name);
    if (_obj->color.name && !bit_empty_T (_obj->color.name))
      _obj->color.flag |= 1;
    if (_obj->color.book_name && !bit_empty_T (_obj->color.book_name))
      _obj->color.flag |= 2;
    obj->tio.object->is_xdic_missing = 1;
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, dict_hdl, obj);
    add_obj_reactor (obj->tio.object, dict_hdl);
    if (dict && dict->fixedtype == DWG_TYPE_DICTIONARY)
      dwg_add_DICTIONARY_item (dict->tio.object->tio.DICTIONARY, key,
                               obj->handle.value);
    return _obj;
  }
}

EXPORT Dwg_Entity_OLE2FRAME *
dwg_add_OLE2FRAME (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                   const dwg_point_3d *restrict pt1,
                   const dwg_point_3d *restrict pt2)
{
  // const Dwg_Object_Ref *pspace =  dwg_paper_space_ref (dwg);
  API_ADD_ENTITY (OLE2FRAME);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "OLE2FRAME");
      API_UNADD_ENTITY;
      return NULL;
    }
  _obj->pt1.x = pt1->x;
  _obj->pt1.y = pt1->y;
  _obj->pt1.z = pt1->z;
  _obj->pt2.x = pt2->x;
  _obj->pt2.y = pt2->y;
  _obj->pt2.z = pt2->z;
  _obj->pt_ur.x = pt2->x;
  _obj->pt_ur.y = pt1->y;
  _obj->pt_ur.z = pt1->z;
  _obj->oleversion = 2;
  if (bit_eq_T (blkhdr->name, "*PAPER_SPACE"))
    _obj->mode = 1;
  return _obj;
}

EXPORT Dwg_Entity_MTEXT *
dwg_add_MTEXT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict ins_pt, const double rect_width,
               const char *restrict text)
{
  API_ADD_ENTITY (MTEXT);
  _obj->text = dwg_add_u8_input (dwg, text);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (rect_width);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  _obj->rect_width = rect_width;
  // defaults:
  _obj->x_axis_dir.x = 1.0;
  _obj->linespace_style = 1;
  _obj->linespace_factor = 1.0;
  _obj->text_height = dwg->header_vars.TEXTSIZE;
  _obj->extents_height = dwg->header_vars.TEXTSIZE;
  _obj->extents_width = _obj->rect_width;
  _obj->attachment = 1;
  _obj->flow_dir = 1;
  if (dwg->header_vars.TEXTSTYLE)
    _obj->style = dwg_add_handleref (
        dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
  return _obj;
}

EXPORT Dwg_Entity_LEADER *
dwg_add_LEADER (
    Dwg_Object_BLOCK_HEADER *restrict blkhdr, const unsigned num_points,
    const dwg_point_3d *restrict points,
    const Dwg_Entity_MTEXT *restrict associated_annotation, /* maybe NULL */
    const unsigned type)
{
  BITCODE_H annotative = NULL;
  Dwg_Object_DIMSTYLE *annot_style = NULL;
  Dwg_Object *annot_o = NULL;
  BITCODE_BL annot_idx = 0;
  API_ADD_PREP (LEADER);
  if (!num_points)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "no num_points");
      return NULL;
    }
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "LEADER");
      return NULL;
    }
  // dimstyles need to be created before the entity
  if (associated_annotation)
    {
      annot_o = dwg_obj_generic_to_object (associated_annotation, &error);
      if (error || !annot_o || annot_o->fixedtype != DWG_TYPE_MTEXT)
        {
          api_add_error (dwg, DWG_ERR_INVALIDHANDLE,
                         "Invalid associated_annotation object");
          return NULL;
        }
      annot_idx = annot_o->index; // dwg->object[] might move
      // use DIMSTYLE "Annotative"
      annotative = dwg_find_tablehandle (dwg, "Annotative", "DIMSTYLE");
      if (!annotative)
        { // create it
          annot_style = dwg_add_DIMSTYLE (dwg, "Annotative");
        }
    }

  API_ADD_ENTITY2 (LEADER);
  _obj->points = (BITCODE_3BD *)calloc (num_points, sizeof (BITCODE_3BD));
  _obj->num_points = num_points;
  for (unsigned i = 0; i < num_points; i++)
    {
      ADD_CHECK_DOUBLE (points[i].x);
      ADD_CHECK_DOUBLE (points[i].y);
      ADD_CHECK_DOUBLE (points[i].z);
      _obj->points[i].x = points[i].x;
      _obj->points[i].y = points[i].y;
      _obj->points[i].z = points[i].z;
    }
  _obj->origin.x = points[0].x;
  _obj->origin.y = points[0].y;
  _obj->origin.z = points[0].z;
  // TODO type => path_type + annot_type + arrowhead_on
  // TODO check more valid types
  // defaults:
  _obj->x_direction.x = 1.0;
  if (!_obj->dimstyle && dwg->header_vars.DIMSTYLE)
    _obj->dimstyle = dwg_add_handleref (
        dwg, 5, dwg->header_vars.DIMSTYLE->absolute_ref, NULL);
  _obj->dimgap = dwg->header_vars.DIMGAP;
  _obj->box_height = dwg->header_vars.DIMTXT;
  _obj->endptproj.y = -(_obj->box_height / 2.0);
  // TODO more calcs ...
  _obj->box_width = 0.82;
  _obj->arrowhead_type = 8;
  if (associated_annotation)
    {
      annot_o = &dwg->object[annot_idx];
      _obj->annot_type = 1;
      _obj->associated_annotation = dwg_add_handleref (
          dwg, 5, dwg_obj_generic_handlevalue ((void *)associated_annotation),
          obj);
      add_obj_reactor (annot_o->tio.object, obj->handle.value);
      // use DIMSTYLE "Annotative"
      if (annotative)
        _obj->dimstyle
            = dwg_add_handleref (dwg, 5, annotative->absolute_ref, NULL);
      else if (annot_style) // created above
        _obj->dimstyle = dwg_add_handleref (
            dwg, 5, dwg_obj_generic_handlevalue (annot_style), NULL);
    }
  return _obj;
}

EXPORT Dwg_Entity_TOLERANCE *
dwg_add_TOLERANCE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                   const char *restrict text_value,
                   const dwg_point_3d *restrict ins_pt,
                   const dwg_point_3d *restrict x_direction /* maybe NULL */)
{
  API_ADD_ENTITY (TOLERANCE);
  _obj->text_value = dwg_add_u8_input (dwg, text_value);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "TOLERANCE");
      API_UNADD_ENTITY;
      return NULL;
    }
  ADD_CHECK_3DPOINT (ins_pt);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  if (x_direction)
    {
      ADD_CHECK_3DPOINT (x_direction);
      dwg_geom_normalize ((dwg_point_3d *)&_obj->x_direction, *x_direction);
    }
  else
    _obj->x_direction.x = 1.0;
  // defaults:
  if (dwg->header_vars.DIMSTYLE)
    _obj->dimstyle = dwg_add_handleref (
        dwg, 5, dwg->header_vars.DIMSTYLE->absolute_ref, NULL);
  _obj->dimgap = dwg->header_vars.DIMGAP;
  return _obj;
}

EXPORT Dwg_Entity_MLINE *
dwg_add_MLINE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const unsigned num_verts, const dwg_point_3d *restrict verts)
{
  BITCODE_H mlstyref;
  Dwg_Object_MLINESTYLE *mlstyle = NULL;
  API_ADD_ENTITY (MLINE);
  if (dwg->header.version <= R_12)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "MLINE");
      API_UNADD_ENTITY;
      return NULL;
    }
  if (!num_verts)
    return NULL;
  _obj->verts
      = (Dwg_MLINE_vertex *)calloc (num_verts, sizeof (Dwg_MLINE_vertex));
  _obj->num_verts = num_verts;
  _obj->base_point.x = verts[0].x;
  _obj->base_point.y = verts[0].y;
  _obj->base_point.z = verts[0].z;
  // defaults:
  _obj->scale = dwg->header_vars.CMLSCALE;
  _obj->extrusion.z = 1.0;
  // flags?
  // set current mlinestyle
  mlstyref = dwg->header_vars.CMLSTYLE;
  _obj->mlinestyle = dwg_add_handleref (dwg, 5, mlstyref->absolute_ref, NULL);
  obj = dwg_ref_object (dwg, mlstyref);
  if (obj)
    {
      mlstyle = obj->tio.object->tio.MLINESTYLE;
      _obj->num_lines = mlstyle->num_lines;
    }
  for (unsigned i = 0; i < num_verts; i++)
    {
      // dwg_point_3d pt, ext;
      BITCODE_3BD dir;
      unsigned next = i + 1;
      unsigned prev = i ? i - 1 : num_verts - 1;
      if (next == num_verts)
        next = 0;
      _obj->verts[i].parent = _obj;
      _obj->verts[i].vertex.x = verts[i].x;
      _obj->verts[i].vertex.y = verts[i].y;
      _obj->verts[i].vertex.z = verts[i].z;
      // calc vertex_direction
      dwg_geom_normalize ((dwg_point_3d *)&dir,
                          (dwg_point_3d){ verts[next].x - verts[i].x,
                                          verts[next].y - verts[i].y,
                                          verts[next].z - verts[i].z });
      _obj->verts[i].vertex_direction = dir;
      // FIXME miter_direction = seems to be the extrusion (=normal) of the
      // vertex_direction to calculate the rotation matrix, starting with the
      // start_angle.
      if (i == 0)
        {
#if defined(HAVE_SINCOS) && !defined(__clang__)
          double cosa, sina;
          sincos (mlstyle->start_angle, &sina, &cosa);
#else
          const double cosa = cos (mlstyle->start_angle);
          const double sina = sin (mlstyle->start_angle);
#endif
          dir = _obj->verts[i].vertex_direction;
          // rotate by the mlstyle->start_angle
          dir.x = (dir.x * cosa) - (dir.y * sina);
          dir.y = (dir.x * sina) + (dir.y * cosa);
          // dwg_geom_normalize ((dwg_point_3d
          // *)&_obj->verts[i].miter_direction, dir);
          _obj->verts[i].miter_direction = dir; // already normalized
        }
      else
        {
          // TODO v[prev]->vert_dir, v[i]->vert_dir, extrusion, v[0]->miter_dir
          dwg_point_3d ax, ay, az;
          memcpy (&az, &dir, sizeof (dwg_point_3d));
          if ((fabs (az.x) < 1 / 64.0) && (fabs (az.y) < 1 / 64.0))
            {
              dwg_point_3d tmp = { 0.0, 1.0, 0.0 };
              dwg_geom_cross (&tmp, tmp, az);
              dwg_geom_normalize (&ax, tmp);
            }
          else
            {
              dwg_point_3d tmp = { 0.0, 0.0, 1.0 };
              dwg_geom_cross (&tmp, tmp, az);
              dwg_geom_normalize (&ax, tmp);
            }
          dwg_geom_cross (&ay, az, ax);
          dwg_geom_normalize (&ay, ay);
          memcpy (&dir, &ay, sizeof (dwg_point_3d));
          _obj->verts[i].miter_direction = dir;
        }
      _obj->verts[i].lines = (Dwg_MLINE_line *)calloc (
          _obj->num_lines, sizeof (Dwg_MLINE_line));
      for (unsigned j = 0; j < _obj->num_lines; j++)
        {
          _obj->verts[i].lines[j].parent = _obj->verts;
          _obj->verts[i].lines[j].num_segparms = 2;
          _obj->verts[i].lines[j].segparms
              = (BITCODE_BD *)calloc (_obj->verts[i].lines[j].num_segparms, 8);
          for (unsigned k = 0; k < _obj->verts[i].lines[j].num_segparms; k++)
            { // TODO
              _obj->verts[i].lines[j].segparms[k] = 0.0;
            }
        }
    }
  return _obj;
}

// Tables:

/* This is a singleton and must be at 1. Must only be called from
 * dwg_add_Document() */
EXPORT Dwg_Object_BLOCK_CONTROL *
dwg_add_BLOCK_CONTROL (Dwg_Data *restrict dwg, const unsigned ms,
                       const unsigned ps)
{
  API_ADD_OBJECT (BLOCK_CONTROL);
  // obj->handle.value = 1;
  // obj->handle.size = 1;
  // dwg->block_control = _obj; // but will be realloc'ed soon
  dwg->header_vars.BLOCK_CONTROL_OBJECT
      = dwg_add_handleref (dwg, 3, UINT64_C (1), obj);
  dwg->header_vars.BLOCK_CONTROL_OBJECT->obj = obj;
  if (ms)
    {
      // Usually this does not exist yet.
      _obj->model_space = dwg_add_handleref (dwg, 3, (BITCODE_RLL)ms, obj);
      dwg->header_vars.BLOCK_RECORD_MSPACE = _obj->model_space;
      LOG_TRACE ("blkctrl.model_space = " FORMAT_REF "\n",
                 ARGS_REF (_obj->model_space));
    }
  if (ps)
    {
      // This neither
      _obj->paper_space = dwg_add_handleref (dwg, 3, (BITCODE_RLL)ps, obj);
      dwg->header_vars.BLOCK_RECORD_PSPACE = _obj->paper_space;
      LOG_TRACE ("blkctrl.paper_space = " FORMAT_REF "\n",
                 ARGS_REF (_obj->paper_space));
    }
  dwg->block_control = *_obj;
  return _obj;
}

#define API_ADD_TABLE(record, control, ...)                                   \
  Dwg_Object_##record *_record = NULL; /* first check TABLE_CONTROL */        \
  Dwg_Object *ctrl = dwg_get_first_object (dwg, DWG_TYPE_##control);          \
  Dwg_Object_##control *_ctrl;                                                \
  BITCODE_RLL ctrlhdl, ctrlidx;                                               \
  if (name && !dwg_is_valid_name_u8 (dwg, name))                              \
    {                                                                         \
      LOG_WARN ("Invalid symbol table record name \"%s\"\n", name); /*return NULL;*/                                                        \
    }                                                                         \
  if (!ctrl || !ctrl->tio.object || !ctrl->tio.object->tio.control)           \
    {                                                                         \
      API_ADD_OBJECT (control);                                               \
      dwg->header_vars.control##_OBJECT                                       \
          = dwg_add_handleref (dwg, 3, obj->handle.value, obj);               \
      LOG_TRACE (#control "_OBJECT = " FORMAT_REF "\n",                       \
                 ARGS_REF (dwg->header_vars.control##_OBJECT));               \
      dwg->header_vars.control##_OBJECT->obj = obj;                           \
      ctrl = obj;                                                             \
      _ctrl = _obj;                                                           \
    }                                                                         \
  else                                                                        \
    {                                                                         \
      _ctrl = ctrl->tio.object->tio.control;                                  \
    }                                                                         \
  ctrlhdl = ctrl->handle.value;                                               \
  ctrlidx = ctrl->index;                                                      \
  if (name)                                                                   \
    {                                                                         \
      API_ADD_OBJECT (record);                                                \
      _record = _obj;                                                         \
      _obj->used = -1;                                                        \
      _obj->name = dwg_add_u8_input (dwg, name);                              \
      LOG_TRACE (#record ".name = %s\n", name);                               \
      ctrl = &dwg->object[ctrlidx];                                           \
      ctrl->size = 0;                                                         \
      ctrl->bitsize = 0;                                                      \
      __VA_ARGS__                                                             \
      if (_ctrl->entries)                                                     \
        _ctrl->entries = (BITCODE_H *)realloc (                               \
            _ctrl->entries, (_ctrl->num_entries + 1) * sizeof (BITCODE_H));   \
      else                                                                    \
        _ctrl->entries = (BITCODE_H *)calloc (_ctrl->num_entries + 1,         \
                                              sizeof (BITCODE_H));            \
      _ctrl->entries[_ctrl->num_entries]                                      \
          = dwg_add_handleref (dwg, 2, obj->handle.value, NULL);              \
      LOG_TRACE (#control ".entries[%d] = " FORMAT_REF "\n",                  \
                 _ctrl->num_entries,                                          \
                 ARGS_REF (_ctrl->entries[_ctrl->num_entries]));              \
      _ctrl->num_entries++;                                                   \
      obj->tio.object->ownerhandle                                            \
          = dwg_add_handleref (dwg, 4, ctrlhdl, obj);                         \
      LOG_TRACE (#record ".ownerhandle = " FORMAT_REF "\n",                  \
                 ARGS_REF (obj->tio.object->ownerhandle));                    \
      _obj->is_xref_ref = 1;                                                  \
      return _obj;                                                            \
    }                                                                         \
  else                                                                        \
    return NULL

EXPORT Dwg_Object_BLOCK_HEADER *
dwg_add_BLOCK_HEADER (Dwg_Data *restrict dwg, const char *restrict name)
{
  API_ADD_TABLE (BLOCK_HEADER, BLOCK_CONTROL);
  dwg->block_control = *_ctrl;
  return _record;
}

EXPORT Dwg_Object_LAYER *
dwg_add_LAYER (Dwg_Data *restrict dwg, const char *restrict name)
{
  if (dwg->header.version >= R_2000)
    {
      // PLOTSTYLE placeholder
      API_ADD_TABLE (LAYER, LAYER_CONTROL, {
        _obj->plotstyle = dwg_add_handleref (dwg, 5, UINT64_C (0xF), NULL);
        _obj->plotflag = 1;
        _obj->linewt = 0x1f;
      });
    }
  else
    {
      API_ADD_TABLE (LAYER, LAYER_CONTROL);
    }
}

EXPORT Dwg_Object_STYLE *
dwg_add_STYLE (Dwg_Data *restrict dwg, const char *restrict name)
{
  API_ADD_TABLE (STYLE, STYLE_CONTROL, { _obj->width_factor = 1.0; });
}

EXPORT Dwg_Object_LTYPE *
dwg_add_LTYPE (Dwg_Data *restrict dwg, const char *restrict name)
{
  API_ADD_TABLE (LTYPE, LTYPE_CONTROL, {
    _obj->flag = 64;
    _obj->alignment = 0x41;
  });
}

EXPORT Dwg_Object_VIEW *
dwg_add_VIEW (Dwg_Data *restrict dwg, const char *restrict name)
{
  API_ADD_TABLE (VIEW, VIEW_CONTROL, {
    _obj->LENSLENGTH = 50.0;
    _obj->VIEWDIR.z = 1.0;
    _obj->VIEWMODE = 1;
    _obj->VIEWSIZE = 13314.951254;
    _obj->view_width = 19003.498504;
    _obj->VIEWCTR.x = 5771.997570;
    _obj->VIEWCTR.y = 789.325613;
    _obj->ucsxdir.x = 1.0;
    _obj->ucsydir.y = 1.0;
  });
}

EXPORT Dwg_Object_VPORT *
dwg_add_VPORT (Dwg_Data *restrict dwg, const char *restrict name)
{
  API_ADD_TABLE (VPORT, VPORT_CONTROL, {
    _obj->LENSLENGTH = 50.0;
    _obj->VIEWDIR.z = 1.0;
    _obj->VIEWMODE = 1;
    _obj->VIEWSIZE = 13314.951254;
    _obj->view_width = 19003.498504;
    _obj->VIEWCTR.x = 5771.997570;
    _obj->VIEWCTR.y = 789.325613;
    _obj->upper_right.x = 1.0;
    _obj->upper_right.y = 1.0;
    _obj->circle_zoom = 1000;
    _obj->FASTZOOM = 1;
    _obj->UCSICON = 3;
    _obj->GRIDUNIT.x = 10.0;
    _obj->GRIDUNIT.y = 10.0;
    _obj->SNAPUNIT.x = 10.0;
    _obj->SNAPUNIT.y = 10.0;
    _obj->UCSVP = 1;
    _obj->ucsxdir.x = 1.0;
    _obj->ucsydir.y = 1.0;
  });
}

// This is normally called automatically, not needed to set by the user.
EXPORT Dwg_Object_APPID *
dwg_add_APPID (Dwg_Data *restrict dwg, const char *restrict name)
{
  API_ADD_TABLE (APPID, APPID_CONTROL);
}

EXPORT Dwg_Object_DIMSTYLE *
dwg_add_DIMSTYLE (Dwg_Data *restrict dwg, const char *restrict name)
{
  if (name
      && strNE (name, dwg->header.version < R_13 ? "STANDARD" : "Standard"))
    dwg_require_DIMSTYLE_Standard (dwg);
  {
    API_ADD_TABLE (DIMSTYLE, DIMSTYLE_CONTROL, {
      _obj->DIMTIH = 1;
      _obj->DIMTOH = 1;
      _obj->DIMALTD = 2;
      _obj->DIMTOLJ = 1;
      _obj->DIMFIT = 3;
      _obj->DIMUNIT = 2;
      _obj->DIMDEC = 4;
      _obj->DIMTDEC = 4;
      _obj->DIMALTU = 2;
      _obj->DIMALTTD = 2;
      _obj->DIMLUNIT = 2;
      _obj->DIMATFIT = 3;
      _obj->DIMLWD = -2;
      _obj->DIMLWE = -2;
      _obj->DIMSCALE = strEQc (name, "Annotative") ? 0.0 : 1.0;
      _obj->DIMASZ = 0.18;
      _obj->DIMEXO = 0.0625;
      _obj->DIMDLI = 0.38;
      _obj->DIMEXE = 0.18;
      _obj->DIMFXL = 1.0;
      _obj->DIMJOGANG = M_PI / 4.0;
      _obj->DIMTXT = 0.18;
      _obj->DIMCEN = 0.09;
      _obj->DIMALTF = 25.4;
      _obj->DIMLFAC = 1.0;
      _obj->DIMTFAC = 1.0;
      _obj->DIMGAP = 0.09;
      _obj->DIMCLRD = (BITCODE_CMC){ 0, CMC_DEFAULTS };
      _obj->DIMCLRE = (BITCODE_CMC){ 0, CMC_DEFAULTS };
      _obj->DIMCLRT = (BITCODE_CMC){ 0, CMC_DEFAULTS };
      if (dwg->header_vars.TEXTSTYLE)
        _obj->DIMTXSTY = dwg_add_handleref (
            dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
    });
  }
}

EXPORT Dwg_Object_UCS *
dwg_add_UCS (Dwg_Data *restrict dwg, const dwg_point_3d *restrict origin,
             const dwg_point_3d *restrict x_axis,
             const dwg_point_3d *restrict y_axis, const char *restrict name)
{
  API_ADD_TABLE (UCS, UCS_CONTROL, {
    if (origin)
      {
        _obj->ucsorg.x = origin->x;
        _obj->ucsorg.y = origin->y;
        _obj->ucsorg.z = origin->z;
      }
    if (x_axis)
      {
        _obj->ucsxdir.x = x_axis->x;
        _obj->ucsxdir.y = x_axis->y;
        _obj->ucsxdir.z = x_axis->z;
      }
    if (y_axis)
      {
        _obj->ucsydir.x = y_axis->x;
        _obj->ucsydir.y = y_axis->y;
        _obj->ucsydir.z = y_axis->z;
      }
  });
}

// VX_CONTROL
// VX_TABLE_RECORD
// only r11-r2000
EXPORT Dwg_Object_VX_TABLE_RECORD *
dwg_add_VX (Dwg_Data *restrict dwg, const char *restrict name /* maybe NULL */)
{
  API_ADD_TABLE (VX_TABLE_RECORD, VX_CONTROL);
}

EXPORT Dwg_Object_GROUP *
dwg_add_GROUP (Dwg_Data *restrict dwg,
               const char *restrict name /* maybe NULL */)
{
  Dwg_Object_DICTIONARY *dict = NULL;
  Dwg_Object *dictobj;
  Dwg_Object_Ref *groupdict;
  Dwg_Object *nod = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
  if (name && !dwg_is_valid_name_u8 (dwg, name))
    LOG_WARN ("Invalid name \"%s\"\n", name);
  // return NULL;
  {
    API_ADD_OBJECT (GROUP);
    if (dwg->header.version <= R_12)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                       "GROUP");
        API_UNADD_ENTITY;
        return NULL;
      }
    // find nod dict
    groupdict = dwg_ctrl_table (dwg, "GROUP");
    if (!groupdict)
      {
        dict = dwg_add_DICTIONARY (dwg, "ACAD_GROUP", name, obj->handle.value);
      }
    else
      {
        Dwg_Object *group = dwg_ref_object (dwg, groupdict);
        if (group)
          dict = dwg_add_DICTIONARY_item (obj->tio.object->tio.DICTIONARY,
                                          "ACAD_GROUP", group->handle.value);
      }
    if (dict)
      {
        dictobj = dwg_obj_generic_to_object (dict, &error);
        obj->tio.object->ownerhandle
            = dwg_add_handleref (dwg, 4, dictobj->handle.value, NULL);
        obj->tio.object->ownerhandle->obj = NULL;
        add_obj_reactor (obj->tio.object, dictobj->handle.value);
      }

    _obj->selectable = 1;
    if (name)
      _obj->name = dwg_add_u8_input (dwg, name);
    else
      _obj->unnamed = 1;
    return _obj;
  }
}

EXPORT Dwg_Object_MLINESTYLE *
dwg_add_MLINESTYLE (Dwg_Data *restrict dwg, const char *restrict name)
{
  Dwg_Object_DICTIONARY *dict;
  Dwg_Object_Ref *dictref;
  if (!dwg_is_valid_name_u8 (dwg, name))
    LOG_WARN ("Invalid name \"%s\"\n", name);
  // return NULL;
  {
    API_ADD_OBJECT (MLINESTYLE);
    // find nod dict
    dictref = dwg_find_dictionary (dwg, "ACAD_MLINESTYLE");
    if (!dictref)
      {
        // dwg_add_DICTIONARY -> API_ADD_OBJECT(DICTIONARY) may grow and
        // realloc dwg->object[], invalidating obj. Re-fetch by index before
        // dereferencing it again (GHSA-q4c2-xfww-pp93).
        BITCODE_BL obj_idx = obj->index;
        dict = dwg_add_DICTIONARY (dwg, "ACAD_MLINESTYLE", name,
                                   obj->handle.value);
        obj = &dwg->object[obj_idx];
        if (dict)
          {
            obj->tio.object->ownerhandle = dwg_add_handleref (
                dwg, 4, dwg_obj_generic_handlevalue (dict), obj);
            if (!obj->tio.object->num_reactors)
              add_obj_reactor (obj->tio.object,
                               dwg_obj_generic_handlevalue (dict));
          }
      }
    else
      {
        Dwg_Object *dictobj = dwg_ref_object (dwg, dictref);
        if (dictobj)
          {
            dwg_add_DICTIONARY_item (dictobj->tio.object->tio.DICTIONARY, name,
                                     obj->handle.value);
            obj->tio.object->ownerhandle
                = dwg_add_handleref (dwg, 4, dictobj->handle.value, obj);
            if (!obj->tio.object->num_reactors)
              add_obj_reactor (obj->tio.object, dictobj->handle.value);
          }
      }

    _obj->name = strEQc (name, "Standard") ? dwg_add_u8_input (dwg, "Standard")
                                           : dwg_add_u8_input (dwg, name);
    _obj->fill_color = (BITCODE_CMC){ 256, CMC_DEFAULTS };
    if (strEQc (name, "Standard") || strEQc (name, "STANDARD"))
      {
        _obj->start_angle = _obj->end_angle = deg2rad (90.0);
        _obj->num_lines = 2;
        _obj->lines
            = (Dwg_MLINESTYLE_line *)calloc (2, sizeof (Dwg_MLINESTYLE_line));
        _obj->lines[0].parent = _obj;
        _obj->lines[0].offset = 0.5;
        _obj->lines[0].color = (BITCODE_CMC){ 256, CMC_DEFAULTS };
        _obj->lines[0].parent = _obj;
        _obj->lines[1].offset = -0.5;
        _obj->lines[1].color = (BITCODE_CMC){ 256, CMC_DEFAULTS };
        if (dwg->header.version >= R_2018)
          {
            _obj->lines[0].lt_ltype = NULL; // FIXME
            _obj->lines[1].lt_ltype = NULL;
          }
        else
          {
            _obj->lines[0].lt_index = 32767;
            _obj->lines[1].lt_index = 32767;
          }
      }
    return _obj;
  }
}

// OLE2FRAME
// DUMMY
// LONG_TRANSACTION

EXPORT Dwg_Entity_LWPOLYLINE *
dwg_add_LWPOLYLINE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                    const int num_pts2d, const dwg_point_2d *restrict pts2d)
{
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr ? hdr->parent : NULL;
    if (dwg && dwg->header.version < R_2000)
      REQUIRE_CLASS ("LWPOLYLINE");
    if (dwg && dwg->header.version <= R_12)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                       "LWPOLYLINE");
        return NULL;
      }
  }
  {
    API_ADD_ENTITY (LWPOLYLINE);
    error = dwg_ent_lwpline_set_points (_obj, num_pts2d, pts2d);
    return _obj;
  }
}

// GCC33_DIAG_IGNORE (-Wswitch-enum)
EXPORT Dwg_Entity_HATCH *
dwg_add_HATCH (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const int pattern_type, const char *restrict name,
               const bool is_associative, const unsigned num_paths,
               // Line, Polyline, Circle, Arc, Ellipse, Spline or Region
               const Dwg_Object **pathobjs)
{
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr ? hdr->parent : NULL;
    if (dwg && dwg->header.version < R_2000)
      REQUIRE_CLASS ("HATCH");
    if (dwg && dwg->header.version <= R_12)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                       "HATCH");
        return NULL;
      }
  }
  {
    API_ADD_ENTITY (HATCH);
    if (strEQc (name, "SPHERICAL") || strEQc (name, "HEMISPHERICAL")
        || strEQc (name, "CURVED") || strEQc (name, "LINEAR")
        || strEQc (name, "CYLINDER"))
      {
        _obj->is_gradient_fill = 1;
        _obj->gradient_name = dwg_add_u8_input (dwg, name);
      }
    else
      {
        _obj->name = dwg_add_u8_input (dwg, name);
        // predefined (acad.pat), user-defined (ltype), custom (some.pat file)
        _obj->pattern_type = pattern_type;
      }
    if (bit_eq_T (_obj->name, "SOLID"))
      _obj->is_solid_fill = 1;
    _obj->is_associative = is_associative;
    _obj->scale_spacing = 1.0;
    //_obj->x_dir.z = 1.0;
    _obj->num_paths = num_paths;
    //_obj->num_boundary_handles = num_paths;
    //_obj->boundary_handles = calloc (1, sizeof (BITCODE_H));
    _obj->paths
        = (Dwg_HATCH_Path *)calloc (num_paths, sizeof (Dwg_HATCH_Path));
    for (unsigned i = 0; i < num_paths; i++)
      {
        Dwg_Object_Type type = pathobjs[i]->fixedtype;
        if (type != DWG_TYPE_LINE && type != DWG_TYPE_ARC
            && type != DWG_TYPE_CIRCLE && type != DWG_TYPE_ELLIPSE
            && type != DWG_TYPE_POLYLINE_2D && type != DWG_TYPE_LWPOLYLINE
            && type != DWG_TYPE_SPLINE && type != DWG_TYPE_REGION)
          {
            api_add_error (
                dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                "Invalid HATCH.path[%d] object type %s. Only accept "
                "Line, Polyline, Circle, Arc, Ellipse, Spline or Region",
                i, dwg_type_name (type));
            return NULL;
          }
        _obj->paths[i].parent = _obj;
        // one path per object only here
        _obj->paths[i].num_boundary_handles = 1;
        _obj->paths[i].boundary_handles
            = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
        _obj->paths[i].boundary_handles[0]
            = dwg_add_handleref (dwg, 4, pathobjs[i]->handle.value, NULL);
        if (is_associative)
          add_ent_reactor (pathobjs[i]->tio.entity, obj->handle.value);
        // Split geometry into paths per pathobject
        switch (type)
          {
          case DWG_TYPE_LINE:
            {
              Dwg_Entity_LINE *line = pathobjs[i]->tio.entity->tio.LINE;
              _obj->paths[i].flag = 1 + (is_associative ? 0x200 : 0);
              _obj->paths[i].num_segs_or_paths = 1;
              _obj->paths[i].segs = (Dwg_HATCH_PathSeg *)calloc (
                  1, sizeof (Dwg_HATCH_PathSeg));
              _obj->paths[i].segs[0].parent = &_obj->paths[i];
              _obj->paths[i].segs[0].curve_type = 1;
              _obj->paths[i].segs[0].first_endpoint.x = line->start.x;
              _obj->paths[i].segs[0].first_endpoint.y = line->start.y;
              _obj->paths[i].segs[0].second_endpoint.x = line->end.x;
              _obj->paths[i].segs[0].second_endpoint.y = line->end.y;
              break;
            }
          case DWG_TYPE_ARC:
            {
              Dwg_Entity_ARC *arc = pathobjs[i]->tio.entity->tio.ARC;
              _obj->paths[i].flag
                  = 0x21 + (is_associative ? 0x200 : 0); // is_open
              _obj->paths[i].num_segs_or_paths = 1;
              _obj->paths[i].segs = (Dwg_HATCH_PathSeg *)calloc (
                  1, sizeof (Dwg_HATCH_PathSeg));
              _obj->paths[i].segs[0].parent = &_obj->paths[i];
              _obj->paths[i].segs[0].curve_type = 2;
              _obj->paths[i].segs[0].center.x = arc->center.x;
              _obj->paths[i].segs[0].center.y = arc->center.y;
              _obj->paths[i].segs[0].radius = arc->radius;
              _obj->paths[i].segs[0].start_angle = arc->start_angle;
              _obj->paths[i].segs[0].end_angle = arc->end_angle;
              _obj->paths[i].segs[0].is_ccw = 1;
              break;
            }
          case DWG_TYPE_CIRCLE:
            {
              Dwg_Entity_CIRCLE *arc = pathobjs[i]->tio.entity->tio.CIRCLE;
              _obj->paths[i].flag = 1 + (is_associative ? 0x200 : 0);
              _obj->paths[i].num_segs_or_paths = 1;
              _obj->paths[i].segs = (Dwg_HATCH_PathSeg *)calloc (
                  1, sizeof (Dwg_HATCH_PathSeg));
              _obj->paths[i].segs[0].parent = &_obj->paths[i];
              _obj->paths[i].segs[0].curve_type = 2;
              _obj->paths[i].segs[0].center.x = arc->center.x;
              _obj->paths[i].segs[0].center.y = arc->center.y;
              _obj->paths[i].segs[0].radius = arc->radius;
              _obj->paths[i].segs[0].start_angle = 0;
              _obj->paths[i].segs[0].end_angle = M_PI * 2;
              _obj->paths[i].segs[0].is_ccw = 1; //?
              break;
            }
          case DWG_TYPE_ELLIPSE:
            {
              Dwg_Entity_ELLIPSE *ell = pathobjs[i]->tio.entity->tio.ELLIPSE;
              _obj->paths[i].flag = 1 + (is_associative ? 0x200 : 0);
              _obj->paths[i].num_segs_or_paths = 1;
              _obj->paths[i].segs = (Dwg_HATCH_PathSeg *)calloc (
                  1, sizeof (Dwg_HATCH_PathSeg));
              _obj->paths[i].segs[0].parent = &_obj->paths[i];
              _obj->paths[i].segs[0].curve_type = 3;
              _obj->paths[i].segs[0].center.x = ell->center.x;
              _obj->paths[i].segs[0].center.y = ell->center.y;
              _obj->paths[i].segs[0].endpoint.x = ell->sm_axis.x;
              _obj->paths[i].segs[0].endpoint.y = ell->sm_axis.y;
              _obj->paths[i].segs[0].minor_major_ratio = ell->axis_ratio;
              _obj->paths[i].segs[0].start_angle = ell->start_angle;
              _obj->paths[i].segs[0].end_angle = ell->end_angle;
              _obj->paths[i].segs[0].is_ccw = 1; //?
              break;
            }
          case DWG_TYPE_SPLINE:
          case DWG_TYPE_REGION:
            LOG_WARN ("Path segment extraction for HATCH from %s not yet "
                      "implemented",
                      dwg_type_name (type));
            break;
          case DWG_TYPE_LWPOLYLINE:
            {
              bool has_bulges = false;
              Dwg_Entity_LWPOLYLINE *pline
                  = pathobjs[i]->tio.entity->tio.LWPOLYLINE;
              // If no bulges just use flag 1 as with LINE?? (but flag 2 would
              // be much more compact) I have seen LWPOLYLINE's without bulges
              // being HATCHed to segments.
              if (pline->num_bulges && pline->flag & 16)
                {
                  for (unsigned j = 0; j < pline->num_bulges; j++)
                    {
                      if (pline->bulges[j] != 0.0)
                        {
                          has_bulges = true;
                          break;
                        }
                    }
                }
              if (!has_bulges) // use the segment path
                {
                  unsigned num;
                  _obj->paths[i].flag = 1 + (is_associative ? 0x200 : 0);
                  if (pline->flag & 512) // closed
                    num = pline->num_points;
                  else
                    {
                      _obj->paths[i].flag += 0x20;
                      num = pline->num_points - 1;
                    }
                  _obj->paths[i].num_segs_or_paths = num;
                  _obj->paths[i].segs = (Dwg_HATCH_PathSeg *)calloc (
                      num, sizeof (Dwg_HATCH_PathSeg));
                  for (unsigned j = 0; j < num; j++)
                    {
                      unsigned k = j + 1;
                      if (k == pline->num_points)
                        k = 0;
                      _obj->paths[i].segs[j].parent = &_obj->paths[i];
                      _obj->paths[i].segs[j].curve_type = 1;
                      _obj->paths[i].segs[j].first_endpoint.x
                          = pline->points[j].x;
                      _obj->paths[i].segs[j].first_endpoint.y
                          = pline->points[j].y;
                      _obj->paths[i].segs[j].second_endpoint.x
                          = pline->points[k].x;
                      _obj->paths[i].segs[j].second_endpoint.y
                          = pline->points[k].y;
                    }
                }
              else
                {
                  _obj->paths[i].flag = 2 + (is_associative ? 0x200 : 0);
                  _obj->paths[i].bulges_present = 1;
                  _obj->paths[i].closed = pline->flag & 512 ? 1 : 0;
                  _obj->paths[i].num_segs_or_paths = pline->num_points;
                  _obj->paths[i].polyline_paths
                      = (Dwg_HATCH_PolylinePath *)calloc (
                          pline->num_points, sizeof (Dwg_HATCH_PolylinePath));
                  for (unsigned j = 0; j < pline->num_points; j++)
                    {
                      _obj->paths[i].polyline_paths[j].parent
                          = &_obj->paths[i];
                      _obj->paths[i].polyline_paths[j].point.x
                          = pline->points[j].x;
                      _obj->paths[i].polyline_paths[j].point.y
                          = pline->points[j].y;
                      if (_obj->paths[i].bulges_present)
                        _obj->paths[i].polyline_paths[j].bulge
                            = pline->bulges[j];
                    }
                }
            }
            break;
          case DWG_TYPE_POLYLINE_2D:
            {
              Dwg_Entity_POLYLINE_2D *pline
                  = pathobjs[i]->tio.entity->tio.POLYLINE_2D;
              dwg_point_2d *pts;
              _obj->paths[i].flag = 2 + (is_associative ? 0x200 : 0);
              _obj->paths[i].closed = pline->flag & 1 ? 1 : 0;
              _obj->paths[i].num_segs_or_paths = pline->num_owned;
              _obj->paths[i].polyline_paths
                  = (Dwg_HATCH_PolylinePath *)calloc (
                      pline->num_owned, sizeof (Dwg_HATCH_PolylinePath));
              pts = dwg_object_polyline_2d_get_points (pathobjs[i], &error);
              if (error)
                return NULL;
              for (unsigned j = 0; j < pline->num_owned; j++)
                {
                  _obj->paths[i].polyline_paths[j].parent = &_obj->paths[i];
                  _obj->paths[i].polyline_paths[j].point.x = pts[j].x;
                  _obj->paths[i].polyline_paths[j].point.y = pts[j].y;
                }
              // TODO bulges, curve_type
              free (pts);
            }
            break;
          default:
            api_add_error (
                dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                "Invalid HATCH.path[%d] object type %s. Only accept "
                "Line, Polyline, Circle, Arc, Ellipse, Spline or Region",
                i, dwg_type_name (type));
            return NULL;
          }
      }
    return _obj;
  }
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD (Dwg_Object_DICTIONARY *restrict dict,
                 const char *restrict key)
{
  int err;
  Dwg_Object *dictobj = dwg_obj_generic_to_object (dict, &err);
  Dwg_Data *dwg = dictobj->parent;
  if (dictobj->fixedtype
      != DWG_TYPE_DICTIONARY) // allow WDFLT? not seen in the wild
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                     "Object XRECORD must be added to a DICTIONARY, not %s",
                     dwg_type_name (dictobj->fixedtype));
      return NULL;
    }
  {
    if (dwg->header.version < R_2000)
      REQUIRE_CLASS ("XRECORD");
  }
  {
    API_ADD_OBJECT (XRECORD);
    _obj->cloning = dict->cloning;
    // find the key in the dict, and set the handle. or add it
    dwg_add_DICTIONARY_item (dict, key, obj->handle.value);
    return _obj;
  }
}

#define CHECK_XRECORD                                                         \
  int error;                                                                  \
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);                 \
  if (!obj || obj->fixedtype != DWG_TYPE_XRECORD)                             \
    {                                                                         \
      LOG_ERROR ("Not a XRECORD, but %s",                                     \
                 obj ? dwg_type_name (obj->fixedtype) : "NULL");              \
      return NULL;                                                            \
    }

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_bool (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                      const BITCODE_B value)
{
  Dwg_Resbuf *rbuf;
  CHECK_XRECORD;
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.i8 = value;
  _obj->xdata_size += 3;
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_int8 (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                      const BITCODE_RC value)
{
  int error;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.i8 = value;
  _obj->xdata_size += 3; // 2 + 1
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_int16 (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                       const BITCODE_BS value)
{
  int error;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.i16 = value;
  _obj->xdata_size += 4; // 2 + 2
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_int32 (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                       const BITCODE_BL value)
{
  int error;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  if (!obj || obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj ? obj->parent : NULL, DWG_ERR_INVALIDTYPE,
                     "Not a XRECORD, but %s",
                     obj ? dwg_type_name (obj->fixedtype) : "NULL");
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.i32 = value;
  _obj->xdata_size += 6; // 2 + 4
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_int64 (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                       const BITCODE_BLL value)
{
  int err;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &err);
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.i64 = value;
  _obj->xdata_size += 10; // 2 + 8
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_real (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                      const BITCODE_BD value)
{
  int err;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &err);
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.dbl = value;
  _obj->xdata_size += 10; // 2 + 8
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_pointd3d (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                          const BITCODE_3DPOINT *pt)
{
  int err;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &err);
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.pt[0] = pt->x;
  rbuf->value.pt[1] = pt->y;
  rbuf->value.pt[2] = pt->z;
  _obj->xdata_size += 26; // 2 + 3*8
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_binary (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                        const int size, const BITCODE_RC *data)
{
  int error;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  Dwg_Data *dwg = obj ? obj->parent : NULL;
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.str.is_tu = 0;
  rbuf->value.str.u.data = (char *)malloc (size);
  if (!rbuf->value.str.u.data)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
      rbuf->value.str.size = 0;
      _obj->xdata_size += 3; // 2 + 1
    }
  else
    {
      rbuf->value.str.size = size;
      memcpy (rbuf->value.str.u.data, data, size);
      _obj->xdata_size += 3 + size; // 2 + 1 + len
    }
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_string (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                        const BITCODE_BS len,
                        const char *str) // utf8
{
  int error;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  Dwg_Data *dwg = obj ? obj->parent : NULL;
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.str.codepage
      = (dwg && dwg->header.version < R_2007) ? dwg->header.codepage : 30;
  rbuf->value.str.is_tu = 0;
  rbuf->value.str.u.data = (char *)malloc ((size_t)len + 1);
  if (!rbuf->value.str.u.data)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory", __FUNCTION__);
      rbuf->value.str.size = 0;
      _obj->xdata_size += 4;
      return _obj;
    }
  rbuf->value.str.size = len;
  memcpy (rbuf->value.str.u.data, str, len); // utf-8 or single-byte
  rbuf->value.str.u.data[len] = '\0';
  _obj->xdata_size += 4 + len;
  return _obj;
}

EXPORT Dwg_Object_XRECORD *
dwg_add_XRECORD_handle (Dwg_Object_XRECORD *restrict _obj, const short dxf,
                        const Dwg_Handle hdl)
{
  int error;
  Dwg_Resbuf *rbuf;
  Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  Dwg_Data *dwg = obj ? obj->parent : NULL;
  if (obj->fixedtype != DWG_TYPE_XRECORD)
    {
      api_add_error (obj->parent, DWG_ERR_INVALIDTYPE, "Not a XRECORD, but %s",
                     dwg_type_name (obj->fixedtype));
      return NULL;
    }
  rbuf = dwg_xdata_append (_obj);
  if (!rbuf)
    return NULL;
  rbuf->type = dxf;
  rbuf->value.absref = hdl.value;
  _obj->xdata_size += 10; // 2 + 8
  return _obj;
}

EXPORT Dwg_Object_PLACEHOLDER *
dwg_add_PLACEHOLDER (Dwg_Data *restrict dwg)
{
  {
    REQUIRE_CLASS ("ACDBPLACEHOLDER");
  }
  {
    API_ADD_OBJECT (PLACEHOLDER);
    return _obj;
  }
}

EXPORT Dwg_Object_VBA_PROJECT *
dwg_add_VBA_PROJECT (Dwg_Data *restrict dwg, const BITCODE_BL size,
                     const BITCODE_RC *data)
{
  if (dwg->header.version < R_2000)
    return NULL;
  {
    REQUIRE_CLASS ("VBA_PROJECT");
  }
  {
    API_ADD_OBJECT (VBA_PROJECT);
    _obj->data_size = size;
    // add the data to dwg->vbaproject, the SECTION_VBAPROJECT
    dwg->vbaproject.size = size;
    dwg->vbaproject.unknown_bits = (BITCODE_TF)malloc (size);
    if (!dwg->vbaproject.unknown_bits)
      {
        api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory",
                       __FUNCTION__);
        dwg->vbaproject.size = 0;
        _obj->data_size = 0;
      }
    else
      {
        // memcpy (_obj->data, data, size);
        memcpy (dwg->vbaproject.unknown_bits, data, size);
      }
    // header.vbaproj_address is set in encode
    return _obj;
  }
}

/* either added to a p/mspace BLOCK_HEADER, to a VIEWPORT entity in pspace,
   or a VPORT object in mspace. */
EXPORT Dwg_Object_LAYOUT *
dwg_add_LAYOUT (Dwg_Object *restrict vp, const char *restrict name,
                const char *restrict canonical_media_name)
{
  int err;
  Dwg_Data *dwg = vp->parent;
#ifdef NEED_VPORT_FOR_MODEL_LAYOUT
  if (vp->fixedtype != DWG_TYPE_VPORT && vp->fixedtype != DWG_TYPE_VIEWPORT
      && vp->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                     "LAYOUT can only be added to VPORT (in mspace) or "
                     "the *Paper_Space BLOCK_HEADER or VIEWPORT (in pspace)");
      return NULL;
    }
#endif
  {
    // TODL skip if <r2000
    REQUIRE_CLASS ("LAYOUT");
  }
  {
    Dwg_Object_DICTIONARY *dict = NULL;
    Dwg_Object *dictobj;
    Dwg_Object_Ref *dictref;
    Dwg_Object *nod;
    unsigned long ownerhandle = 0UL;

    // dwg_add_object might realloc dwg->object, invalidating vp
    const BITCODE_BL vp_index = vp->index;
    API_ADD_OBJECT (LAYOUT);
    vp = &dwg->object[vp_index];

    _obj->layout_name = dwg_add_u8_input (dwg, name);
    _obj->layout_flags = 1;
    _obj->plotsettings.canonical_media_name
        = dwg_add_u8_input (dwg, canonical_media_name);
    _obj->UCSXDIR.x = 1.0;
    _obj->UCSYDIR.y = 1.0;
    if (vp->fixedtype == DWG_TYPE_VIEWPORT)
      {
        _obj->LIMMAX = dwg->header_vars.PLIMMAX;
        _obj->EXTMIN = dwg->header_vars.PEXTMIN;
        _obj->EXTMAX = dwg->header_vars.PEXTMAX;
        _obj->UCSXDIR = dwg->header_vars.PUCSXDIR;
        _obj->UCSYDIR = dwg->header_vars.PUCSYDIR;
      }
    else
      {
        _obj->LIMMAX = dwg->header_vars.LIMMAX;
        _obj->EXTMIN = dwg->header_vars.EXTMIN;
        _obj->EXTMAX = dwg->header_vars.EXTMAX;
        _obj->UCSXDIR = dwg->header_vars.UCSXDIR;
        _obj->UCSYDIR = dwg->header_vars.UCSYDIR;
      }

    // either VIEWPORT or VPORT or to a pspace or mspace BLOCK_HEADER
    if (vp->fixedtype == DWG_TYPE_BLOCK_HEADER)
      {
        ownerhandle = vp->handle.value;
        _obj->active_viewport = dwg_add_handleref (dwg, 4, 0, NULL);
      }
    else if (vp->fixedtype == DWG_TYPE_VPORT)
      {
        ownerhandle = dwg->header_vars.BLOCK_RECORD_MSPACE->absolute_ref;
        _obj->active_viewport
            = dwg_add_handleref (dwg, 4, vp->handle.value, NULL);
      }
    else if (vp->fixedtype == DWG_TYPE_VIEWPORT)
      {
        // in pspace
        ownerhandle = vp->tio.entity->ownerhandle->absolute_ref;
        _obj->active_viewport
            = dwg_add_handleref (dwg, 4, vp->handle.value, NULL);
      }

    if (ownerhandle)
      _obj->block_header = dwg_add_handleref (dwg, 4, ownerhandle, NULL);
    // TODO copy the plotsettings and viewport settings as default

    dictref = dwg_find_dictionary (dwg, "ACAD_LAYOUT");
    if (dictref)
      {
        dictobj = dwg_ref_object (dwg, dictref);
        if (dictobj)
          dict = dwg_add_DICTIONARY_item (dictobj->tio.object->tio.DICTIONARY,
                                          name, obj->handle.value);
      }
    if (dict)
      {
        dictobj = dwg_obj_generic_to_object (dict, &error);
        obj->tio.object->ownerhandle
            = dwg_add_handleref (dwg, 4, dictobj->handle.value, obj);
        add_obj_reactor (obj->tio.object, dictobj->handle.value);
        if (!dwg->header_vars.DICTIONARY_LAYOUT
            || !dwg->header_vars.DICTIONARY_LAYOUT->absolute_ref)
          dwg->header_vars.DICTIONARY_LAYOUT
              = dwg_add_handleref (dwg, 5, dictobj->handle.value, NULL);
      }
    {
      // Attach to block_header also if empty. Only to *Paper_Space or
      // *Model_Space.
      Dwg_Object_Ref *blkref = _obj->block_header;
      Dwg_Object *blk = dwg_ref_object (dwg, blkref);
      if (!blk)
        return _obj;
      if (!blk->tio.object->tio.BLOCK_HEADER->layout
          || !blk->tio.object->tio.BLOCK_HEADER->layout->absolute_ref)
        blk->tio.object->tio.BLOCK_HEADER->layout
            = dwg_add_handleref (dwg, 5, obj->handle.value, NULL);
    }
    return _obj;
  }
}

EXPORT Dwg_Entity_PROXY_ENTITY *
dwg_add_PROXY_ENTITY (Dwg_Object_BLOCK_HEADER *restrict blkhdr /* ... */)
{
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr ? hdr->parent : NULL;
    if (dwg && dwg->header.version < R_2000)
      REQUIRE_CLASS ("ACAD_PROXY_ENTITY_WRAPPER");
  }
  {
    API_ADD_ENTITY (PROXY_ENTITY);
    return _obj;
  }
}

// owned by a DICT: name: nod key, e.g. HOST_DOC_SETTINGS, key: e.g.
// NCDOCPARAMETERS
EXPORT Dwg_Object_PROXY_OBJECT *
dwg_add_PROXY_OBJECT (Dwg_Data *restrict dwg, char *name, char *key
                      /*, size, data */)
{
  Dwg_Object_DICTIONARY *dict;
  Dwg_Object *nod, *dictobj;
  {
    int error;
    REQUIRE_CLASS ("ACAD_PROXY_OBJECT_WRAPPER");

    // add name to NOD
    dict = dwg_add_DICTIONARY (dwg, name, key, 0);
    nod = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
    dictobj = dwg_obj_generic_to_object (dict, &error);
  }

  {
    API_ADD_OBJECT (PROXY_OBJECT);
    dwg_add_DICTIONARY_item (nod->tio.object->tio.DICTIONARY, key,
                             obj->handle.value);
    obj->tio.object->ownerhandle
        = dwg_add_handleref (dwg, 4, dictobj->handle.value, NULL);
    add_obj_reactor (obj->tio.object, dictobj->handle.value);
    _obj->class_id = 499;
    return _obj;
  }
}

// ACDSRECORD
// ACDSSCHEMA
// ACMECOMMANDHISTORY
// ACMESCOPE
// ACMESTATEMGR

// ACSH_BOOLEAN_CLASS
// Performs a Boolean operation (0 union, 1 intersect, or 2 subtract) between
// the object and another 3DSolid or Region object

EXPORT Dwg_Object_EVALUATION_GRAPH *
dwg_add_EVALUATION_GRAPH (Dwg_Data *restrict dwg, const int has_graph,
                          const int e_nodeid, const unsigned num_nodes,
                          const BITCODE_H *restrict evalexpr)
{
  API_ADD_OBJECT (EVALUATION_GRAPH);
  obj->tio.object->ownerhandle
      = dwg_add_handleref (dwg, 4, obj->handle.value + 1, obj);
  _obj->major = 27;
  _obj->minor = 52;
  _obj->has_graph = has_graph;
  _obj->first_nodeid = e_nodeid;
  _obj->first_nodeid_copy = e_nodeid;
  _obj->num_nodes = num_nodes;
  _obj->nodes
      = (Dwg_EVAL_Node *)calloc (_obj->num_nodes, sizeof (Dwg_EVAL_Node));
  for (unsigned i = 0; i < num_nodes; i++)
    {
      _obj->nodes[i].parent = _obj;
      _obj->nodes[i].id = i;
      _obj->nodes[i].edge_flags = 32;
      _obj->nodes[i].nextid = i + 1;
      _obj->nodes[i].evalexpr = evalexpr[i];
      _obj->nodes[i].node[0] = -1;
      _obj->nodes[i].node[1] = -1;
      _obj->nodes[i].node[2] = -1;
      _obj->nodes[i].node[3] = -1;
    }
  _obj->edges
      = (Dwg_EVAL_Edge *)calloc (_obj->num_edges, sizeof (Dwg_EVAL_Edge));
  for (unsigned i = 0; i < _obj->num_edges; i++)
    {
      _obj->edges[i].parent = _obj;
      _obj->edges[i].id = i;
      _obj->edges[i].nextid = -1;
      _obj->edges[i].incoming_edge = -1; // incoming edges
      _obj->edges[i].source_node = -1;
      _obj->edges[i].destination_node = -1;
      _obj->edges[i].out_edge[0] = -1;
      _obj->edges[i].out_edge[1] = -1;
      _obj->edges[i].out_edge[2] = -1;
      _obj->edges[i].out_edge[3] = -1;
      _obj->edges[i].out_edge[4] = -1;
    }
  return _obj;
}

EXPORT Dwg_Object_ACSH_HISTORY_CLASS *
dwg_add_ACSH_HISTORY_CLASS (Dwg_Entity_3DSOLID *restrict region,
                            const int h_nodeid)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (region, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_HISTORY_CLASS);
    obj->tio.object->ownerhandle = dwg_add_handleref (
        dwg, 4, dwg_obj_generic_handlevalue (region), obj);
    _obj->major = 27;
    _obj->minor = 52;
    _obj->h_nodeid = h_nodeid;
    _obj->record_history = 1;
    return _obj;
  }
}

/* Some geometric helpers */
EXPORT double
dwg_geom_angle_normalize (double angle)
{
  if (!isfinite (angle))
    return 0.0;
  if (fabs (angle) > M_PI)
    {
      while (angle > M_PI)
        angle -= (M_PI * 2.0);
      while (angle < -M_PI)
        angle += (M_PI * 2.0);
    }
  return angle;
}

EXPORT dwg_point_3d *
dwg_geom_normalize (dwg_point_3d *out, const dwg_point_3d pt)
{
  double l = sqrt ((pt.x * pt.x) + (pt.y * pt.y) + (pt.z * pt.z));
  *out = pt;
  if (l != 1.0 && l != 0.0)
    {
      out->x = pt.x / l;
      out->y = pt.y / l;
      out->z = pt.z / l;
    }
  return out;
}

EXPORT dwg_point_3d *
dwg_geom_cross (dwg_point_3d *out, const dwg_point_3d pt1,
                const dwg_point_3d pt2)
{
  out->x = pt1.y * pt2.z - pt1.z * pt2.y;
  out->y = pt1.z * pt2.x - pt1.x * pt2.z;
  out->z = pt1.x * pt2.y - pt1.y * pt2.x;
  return out;
}

// Transform a 3D point via its OCS (extrusion or normal)
EXPORT dwg_point_3d *
dwg_geom_transform_OCS (dwg_point_3d *out, const dwg_point_3d pt,
                        const dwg_point_3d ext)
{
  if (ext.x == 0.0 && ext.y == 0.0 && ext.z == 1.0)
    {
      *out = pt;
    }
  else if (ext.x == 0.0 && ext.y == 0.0 && ext.z == -1.0)
    {
      *out = pt;
      out->x = -out->x;
    }
  else
    {
      /* This is called the "Arbitrary Axis Algorithm" to calculate
         the OCS x-axis from the extrusion z-vector */
      dwg_point_3d ax, ay, az, be;
      be = ext;
      dwg_geom_normalize (&az, be);
      if ((fabs (az.x) < 1 / 64.0) && (fabs (az.y) < 1 / 64.0))
        {
          dwg_point_3d tmp = { 0.0, 1.0, 0.0 };
          dwg_geom_cross (&tmp, tmp, az);
          dwg_geom_normalize (&ax, tmp);
        }
      else
        {
          dwg_point_3d tmp = { 0.0, 0.0, 1.0 };
          dwg_geom_cross (&tmp, tmp, az);
          dwg_geom_normalize (&ax, tmp);
        }
      dwg_geom_cross (&ay, az, ax);
      dwg_geom_normalize (&ay, ay);
      out->x = pt.x * ax.x + pt.y * ax.y + pt.z * ax.z;
      out->y = pt.x * ay.x + pt.y * ay.y + pt.z * ay.z;
      out->z = pt.x * az.x + pt.y * az.y + pt.z * az.z;
    }
  return out;
}

// A limited rotation matrix, defining the 3 3d-axis rotations.
// Geometry uses a double[16] transformation matrix with the
// origin/offset on the right side columns.
// and the scale vector as last row.
typedef double dwg_matrix9[9];

// Via the arbitrary axis algorithm we can define the 3 rotations (dwg_matrix9)
// as a single normal. This helper function creates the rotation matrix from
// the normal vector.
static void
dwg_geom_normal_to_matrix9 (const dwg_point_3d *restrict normal,
                            dwg_matrix9 *matrix)
{
  // TODO for now we keep the unrotated defaults
#if 0
  if (normal.x == 0.0 && normal.y == 0.0 && normal.z == 1.0)
    {
      dwg_matrix9 def_matrix = {
        1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 1.0 };
      memcpy (&matrix, &def_matrix, sizeof (dwg_point_3d));
      return;
    }
  else
    {
      dwg_point_3d ax, ay, az;
      memcpy (&az, &normal, sizeof (dwg_point_3d));
      if ((fabs (az.x) < 1 / 64.0) && (fabs (az.y) < 1 / 64.0))
        {
          dwg_point_3d tmp = { 0.0, 1.0, 0.0 };
          dwg_geom_cross (&tmp, tmp, az);
          dwg_geom_normalize (&ax, tmp);
        }
      else
        {
          dwg_point_3d tmp = { 0.0, 0.0, 1.0 };
          dwg_geom_cross (&tmp, tmp, az);
          dwg_geom_normalize (&ax, tmp);
        }
      dwg_geom_cross (&ay, az, ax);
      dwg_geom_normalize (&ay, ay);
      //??
      memcpy (&matrix, &ay, sizeof (dwg_point_3d));
    }
#endif
  ;
}

static void
dwg_init_ACSH_CLASS (Dwg_Data *restrict dwg, Dwg_Object *restrict obj,
                     void *restrict acsh,
                     Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                     const dwg_point_3d *restrict origin_pt,
                     const dwg_point_3d *restrict normal)
{
  Dwg_Object_ACSH_BOX_CLASS *_obj = (Dwg_Object_ACSH_BOX_CLASS *)acsh;
  dwg_matrix9 matrix = { 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0 };

  obj->tio.object->ownerhandle = dwg_add_handleref (
      dwg, 5, dwg_obj_generic_handlevalue (evalgraph), obj);
  _obj->evalexpr.parentid = -1;
  _obj->evalexpr.major = 27;
  _obj->evalexpr.minor = 52;
  _obj->evalexpr.value_code = -9999;
  _obj->evalexpr.nodeid = nodeid;
  _obj->history_node.major = 27;
  _obj->history_node.minor = 52;
  _obj->history_node.color.index = 256;
  _obj->history_node.color.rgb = 0xc3000001;
  _obj->history_node.color.method = 0xc3;
  _obj->history_node.color.flag = 0x0;
  _obj->history_node.step_id = 97;    //?
  _obj->history_node.material = NULL; // => MATERIAL of LAYER "0"
  dwg_geom_normal_to_matrix9 (normal, &matrix);
  _obj->history_node.trans = (BITCODE_BD *)calloc (16, 8);
  _obj->history_node.trans[0] = matrix[0];
  _obj->history_node.trans[1] = matrix[1];
  _obj->history_node.trans[2] = matrix[2];
  _obj->history_node.trans[3] = origin_pt->x;
  _obj->history_node.trans[4] = matrix[3];
  _obj->history_node.trans[5] = matrix[4];
  _obj->history_node.trans[6] = matrix[5];
  _obj->history_node.trans[7] = origin_pt->y;
  _obj->history_node.trans[8] = matrix[6];
  _obj->history_node.trans[9] = matrix[7];
  _obj->history_node.trans[10] = matrix[8];
  _obj->history_node.trans[11] = origin_pt->z;
  // no scale, keep it at 0.0 from calloc
  _obj->history_node.trans[15] = 1.0;
  _obj->major = 27;
  _obj->minor = 52;
}

EXPORT Dwg_Object_ACSH_BOX_CLASS *
dwg_add_ACSH_BOX_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                        const dwg_point_3d *restrict origin_pt,
                        const dwg_point_3d *restrict normal,
                        const double length, const double width,
                        const double height)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_BOX_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->length = length;
    _obj->width = width;
    _obj->height = height;
    return _obj;
  }
}

static void
ACSH_init_evalgraph (Dwg_Data *restrict dwg, void *restrict _acsh,
                     Dwg_Entity_3DSOLID *restrict solid)
{
  int error;
  Dwg_Object_ACSH_HISTORY_CLASS *hist;
  Dwg_Object_EVALUATION_GRAPH *eval;
  Dwg_Object *solidobj, *histobj, *evalobj, *acsh;
  BITCODE_H *evalexpr = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));

  acsh = dwg_obj_generic_to_object (_acsh, &error);

  evalexpr[0] = dwg_add_handleref (dwg, 3, acsh->handle.value, NULL);
  eval = dwg_add_EVALUATION_GRAPH (dwg, 0, nodeid++, 1, evalexpr);
  free (evalexpr);
  if (!eval)
    return;
  // Each add may realloc dwg->object[]: look the objects up again after
  // it, never keep a Dwg_Object pointer across an add. GHSA-6454-rf6m-8gch
  acsh = dwg_obj_generic_to_object (_acsh, &error);
  evalobj = dwg_obj_generic_to_object (eval, &error);
  acsh->tio.object->ownerhandle
      = dwg_add_handleref (dwg, 4, evalobj->handle.value, acsh);

  hist = dwg_add_ACSH_HISTORY_CLASS (solid, 1);
  if (!hist)
    return;
  evalobj = dwg_obj_generic_to_object (eval, &error);
  solidobj = dwg_obj_generic_to_object (solid, &error);
  hist->owner = dwg_add_handleref (dwg, 3, evalobj->handle.value, NULL);
  histobj = dwg_obj_generic_to_object (hist, &error);
  solid->history_id
      = dwg_add_handleref (dwg, 5, histobj->handle.value, solidobj);
  evalobj->tio.object->ownerhandle
      = dwg_add_handleref (dwg, 4, histobj->handle.value, evalobj);
}

static char *acis_frustum_sat (dwg_point_3d *bot, dwg_point_3d *top,
                               const dwg_point_3d apex, const unsigned n);
static Dwg_Entity_3DSOLID *
acis_add_solid (Dwg_Object_BLOCK_HEADER *restrict blkhdr, char *sat);

EXPORT Dwg_Entity_3DSOLID *
dwg_add_BOX (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
             const dwg_point_3d *restrict origin_pt,
             const dwg_point_3d *restrict normal, const double length,
             const double width, const double height)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
        REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
        REQUIRE_CLASS ("ACSH_BOX_CLASS");
      }
    else
      return NULL;
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_BOX_CLASS *_obj;
    const dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    // the corners around the center
    const double sx[4] = { -1.0, 1.0, 1.0, -1.0 };
    const double sy[4] = { -1.0, -1.0, 1.0, 1.0 };
    dwg_point_3d bot[4], top[4];
    int i;
    ADD_CHECK_3DPOINT (origin_pt);
    if (!(length > 0.0) || !(width > 0.0) || !(height > 0.0))
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "%s: Invalid dimensions",
                       __FUNCTION__);
        return NULL;
      }
    for (i = 0; i < 4; i++)
      {
        bot[i].x = origin_pt->x + sx[i] * length / 2.0;
        bot[i].y = origin_pt->y + sy[i] * width / 2.0;
        bot[i].z = origin_pt->z - height / 2.0;
        top[i] = bot[i];
        top[i].z += height;
      }
    solid = acis_add_solid (blkhdr,
                            acis_frustum_sat (bot, top, *origin_pt, 4));
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_BOX_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
        normal ? normal : &defnormal, length, width, height);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

// ACSH_BREP_CLASS

EXPORT Dwg_Object_ACSH_CHAMFER_CLASS *
dwg_add_ACSH_CHAMFER_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                            const dwg_point_3d *restrict origin_pt,
                            const dwg_point_3d *restrict normal,
                            const int method, const double base_dist,
                            const double other_dist, const int num_edges,
                            const int32_t *edges, const int32_t base_face)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_CHAMFER_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->method = method;
    _obj->base_dist = base_dist;
    _obj->other_dist = other_dist;
    _obj->num_edges = num_edges;
    if (num_edges)
      {
        _obj->edges = (BITCODE_BL *)calloc (num_edges, 4);
        memcpy (_obj->edges, edges, num_edges * 4);
      }
    _obj->base_face = base_face;
    return _obj;
  }
}

#if 0
EXPORT Dwg_Entity_3DSOLID*
dwg_add_CHAMFER (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const dwg_point_3d *restrict origin_pt, const dwg_point_3d *restrict normal,
                 const int method, const double base_dist,
                 const double other_dist, const int num_edges,
                 const int32_t* edges, const int base_face)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
        REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
        REQUIRE_CLASS ("ACSH_CHAMFER_CLASS");
      }
    else
      return NULL;
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_CHAMFER_CLASS *_obj;
    Dwg_Object_ACSH_HISTORY_CLASS *hist;
    Dwg_Object_EVALUATION_GRAPH *eval;
    Dwg_Object *solidobj, *histobj, *evalobj, *acsh;
    dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    dwg_matrix9 matrix = {
      1.0, 0.0, 0.0,
      0.0, 1.0, 0.0,
      0.0, 0.0, 1.0 };
    char acis_data[1048];
    char date[48];
    size_t date_size = dwg_acis_date (date, 48);
    // acis version 106 (r14) would be nicer
    const char base_acis_format[] = /* len = 890 => 957 */
      // version num_records num_entities has_history
      "400 6 1 0 \n"
      // product acis_version date
      "8 LibreDWG 19 ASM 223.0.1.1930 NT %" PRIuSIZE " %s \n"
      // num_mm_units resabs resnor
      "25.39999999999999858 9.999999999999999547e-07 1.000000000000000036e-10\n"
      "body $-1 -1 $-1 $1 $-1 $2 #\n"
      "lump $-1 -1 $-1 $-1 $3 $0 #\n"
      "transform $-1 -1 " "%g %g %g " "%g %g %g " "%g %g %g " "%g %g %g " "1 no_rotate no_reflect no_shear #\n"
      "shell $-1 -1 $-1 $-1 $-1 $4 $-1 $1 #\n"
      "face $5 -1 $-1 $-1 $-1 $3 $-1 $6 forward single #\n"
      "color-adesk-attrib $-1 -1 $-1 $-1 $4 256 #\n"
      "End-of-ACIS-data\n";
    //FIXME
    dwg_geom_normal_to_matrix9 (normal, &matrix);
    snprintf (acis_data, 1048, base_acis_format,
              date_size, date,
              matrix[0], matrix[1], matrix[2],
              matrix[3], matrix[4], matrix[5],
              matrix[6], matrix[7], matrix[8],
              origin_pt->x, origin_pt->y, origin_pt->z);
    solid = dwg_add_3DSOLID (blkhdr, acis_data);
    solidobj = dwg_obj_generic_to_object (solid, &err);
    // the base face has no geometry for the wireframe
    solid->point.x = origin_pt->x;
    solid->point.y = origin_pt->y;
    solid->point.z = origin_pt->z;
    solid->acis_empty_bit = 1;

    _obj = dwg_add_ACSH_CHAMFER_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
        normal ? normal : &defnormal, method,
        base_dist, other_dist, num_edges, edges, base_face);
    ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}
#endif

/* The ACIS SAT 400 text of the generated solids, as AutoCAD r2000 writes it
   into the DWG: no history ids and no End-of-ACIS-data marker. ODA rejects
   the newer record layouts with a 400 header. */

typedef struct _acis_sat
{
  char **rec;
  unsigned num;
  unsigned size;
  int error;
} Acis_Sat;

#define ACIS_F "%.15g"
#define ACIS_P ACIS_F " " ACIS_F " " ACIS_F
#define ACIS_XYZ(p) acis_num ((p).x), acis_num ((p).y), acis_num ((p).z)

static double
acis_num (const double x)
{
  return fabs (x) < 1e-13 ? 0.0 : x;
}

static int
acis_reserve (Acis_Sat *s)
{
  if (s->error)
    return -1;
  if (s->num >= s->size)
    {
      const unsigned size = s->size ? s->size * 2 : 64;
      char **rec = (char **)realloc (s->rec, size * sizeof (char *));
      if (!rec)
        {
          s->error = 1;
          return -1;
        }
      memset (&rec[s->size], 0, (size - s->size) * sizeof (char *));
      s->rec = rec;
      s->size = size;
    }
  return (int)s->num++;
}

static void ATTRIBUTE_FORMAT (3, 0)
acis_vset (Acis_Sat *s, const int idx, const char *fmt, va_list ap)
{
  char buf[1024];
  int len;
  if (idx < 0 || s->error)
    {
      s->error = 1;
      return;
    }
  len = vsnprintf (buf, sizeof (buf), fmt, ap);
  if (len < 0 || len >= (int)sizeof (buf))
    {
      s->error = 1;
      return;
    }
  free (s->rec[idx]);
  s->rec[idx] = strdup (buf);
  if (!s->rec[idx])
    s->error = 1;
}

static void ATTRIBUTE_FORMAT (3, 4)
acis_set (Acis_Sat *s, const int idx, const char *fmt, ...)
{
  va_list ap;
  va_start (ap, fmt);
  acis_vset (s, idx, fmt, ap);
  va_end (ap);
}

static int ATTRIBUTE_FORMAT (2, 3)
acis_add (Acis_Sat *s, const char *fmt, ...)
{
  va_list ap;
  const int idx = acis_reserve (s);
  va_start (ap, fmt);
  acis_vset (s, idx, fmt, ap);
  va_end (ap);
  return idx;
}

static void
acis_sat_free (Acis_Sat *s)
{
  unsigned i;
  for (i = 0; i < s->num; i++)
    free (s->rec[i]);
  free (s->rec);
  memset (s, 0, sizeof (*s));
}

/* The SAT text, or NULL on errors. Frees the records. */
static char *
acis_join (Acis_Sat *s)
{
  char date[48];
  char head[256];
  size_t len, hlen, date_size;
  unsigned i;
  char *sat, *p;
  int n;

  if (!s->error)
    for (i = 0; i < s->num; i++)
      if (!s->rec[i])
        {
          s->error = 1;
          break;
        }
  if (s->error || !s->num)
    {
      LOG_ERROR ("Invalid generated ACIS data");
      acis_sat_free (s);
      return NULL;
    }
  date_size = dwg_acis_date (date, 48);
  n = snprintf (head, sizeof (head),
                // version num_records num_entities has_history
                "400 %u 1 0 \n"
                // product acis_version date
                "8 LibreDWG 19 ASM 223.0.1.1930 NT %" PRIuSIZE " %s \n"
                // num_mm_units resabs resnor
                "25.39999999999999858 9.999999999999999547e-07 "
                "1.000000000000000036e-10\n",
                s->num, date_size, date);
  if (n < 0 || n >= (int)sizeof (head))
    {
      acis_sat_free (s);
      return NULL;
    }
  hlen = (size_t)n;
  len = hlen;
  for (i = 0; i < s->num; i++)
    len += strlen (s->rec[i]) + 1;
  sat = (char *)malloc (len + 1);
  if (!sat)
    {
      acis_sat_free (s);
      return NULL;
    }
  memcpy (sat, head, hlen);
  p = &sat[hlen];
  for (i = 0; i < s->num; i++)
    {
      const size_t l = strlen (s->rec[i]);
      memcpy (p, s->rec[i], l);
      p += l;
      *p++ = '\n';
    }
  *p = '\0';
  acis_sat_free (s);
  return sat;
}

/* The OCS axes of a normal, by the arbitrary axis algorithm */
static void
acis_ocs_axes (const dwg_point_3d normal, dwg_point_3d *ax, dwg_point_3d *ay,
               dwg_point_3d *az)
{
  *az = acis_unit_v (normal);
  if (fabs (az->x) < 1 / 64.0 && fabs (az->y) < 1 / 64.0)
    *ax = acis_unit_v (acis_cross_v (acis_v (0.0, 1.0, 0.0), *az));
  else
    *ax = acis_unit_v (acis_cross_v (acis_v (0.0, 0.0, 1.0), *az));
  *ay = acis_unit_v (acis_cross_v (*az, *ax));
}
/* Rotate p around the axis through a with the unit direction ax */
static dwg_point_3d
acis_rotate_v (const dwg_point_3d p, const dwg_point_3d a,
               const dwg_point_3d ax, const double angle, const int is_point)
{
  const dwg_point_3d v = is_point ? acis_sub_v (p, a) : p;
  const double c = cos (angle), s = sin (angle);
  dwg_point_3d r = acis_add_v (
      acis_add_v (acis_mul_v (v, c), acis_mul_v (acis_cross_v (ax, v), s)),
      acis_mul_v (ax, acis_dot_v (ax, v) * (1.0 - c)));
  return is_point ? acis_add_v (a, r) : r;
}

/* geometry records */
static int
acis_point (Acis_Sat *s, const dwg_point_3d p)
{
  return acis_add (s, "point $-1 " ACIS_P " #", ACIS_XYZ (p));
}
static int
acis_straight (Acis_Sat *s, const dwg_point_3d root, const dwg_point_3d dir)
{
  return acis_add (s, "straight-curve $-1 " ACIS_P " " ACIS_P " I I #",
                   ACIS_XYZ (root), ACIS_XYZ (dir));
}
static int
acis_ellipse (Acis_Sat *s, const dwg_point_3d center, const dwg_point_3d normal,
              const dwg_point_3d major, const double ratio)
{
  return acis_add (s,
                   "ellipse-curve $-1 " ACIS_P " " ACIS_P " " ACIS_P
                   " " ACIS_F " I I #",
                   ACIS_XYZ (center), ACIS_XYZ (normal), ACIS_XYZ (major),
                   acis_num (ratio));
}
static int
acis_plane (Acis_Sat *s, const dwg_point_3d root, const dwg_point_3d normal)
{
  dwg_point_3d ax, ay, az;
  acis_ocs_axes (normal, &ax, &ay, &az);
  return acis_add (s,
                   "plane-surface $-1 " ACIS_P " " ACIS_P " " ACIS_P
                   " forward_v I I I I #",
                   ACIS_XYZ (root), ACIS_XYZ (az), ACIS_XYZ (ax));
}
/* A cone or cylinder with the base ellipse center, normal (the axis), major
   axis and ratio, and the sine and cosine of its half angle: negative when
   its radius decreases along the normal. */
static int
acis_cone (Acis_Sat *s, const dwg_point_3d center, const dwg_point_3d normal,
           const dwg_point_3d major, const double ratio, const double sin_a,
           const double cos_a)
{
  return acis_add (s,
                   "cone-surface $-1 " ACIS_P " " ACIS_P " " ACIS_P " " ACIS_F
                   " I I " ACIS_F " " ACIS_F " " ACIS_F " forward I I I I #",
                   ACIS_XYZ (center), ACIS_XYZ (normal), ACIS_XYZ (major),
                   acis_num (ratio), acis_num (sin_a), acis_num (cos_a),
                   acis_len_v (major));
}
static int
acis_torus (Acis_Sat *s, const dwg_point_3d center, const dwg_point_3d normal,
            const double major_radius, const double minor_radius,
            const dwg_point_3d uref)
{
  return acis_add (s,
                   "torus-surface $-1 " ACIS_P " " ACIS_P " " ACIS_F " " ACIS_F
                   " " ACIS_P " forward_v I I I I #",
                   ACIS_XYZ (center), ACIS_XYZ (normal), major_radius,
                   minor_radius, ACIS_XYZ (uref));
}

/* A small B-rep builder: add vertices, edges, then each face with its loops
   and coedges. The coedge links and partners are derived at the end. */
typedef struct
{
  int idx, point, edge;
} Acis_BVertex;
typedef struct
{
  int idx, v1, v2, curve, fwd, c0, c1;
} Acis_BEdge;
typedef struct
{
  int idx, edge, fwd, loop;
} Acis_BCoedge;
typedef struct
{
  int idx, face, first, num;
} Acis_BLoop;
typedef struct
{
  int idx, surface, fwd, first, num;
} Acis_BFace;
typedef struct
{
  Acis_Sat sat;
  Acis_BVertex *v;
  Acis_BEdge *e;
  Acis_BCoedge *c;
  Acis_BLoop *l;
  Acis_BFace *f;
  int nv, ne, nc, nl, nf;
  int av, ae, ac, al, af;
} Acis_Brep;

#define ACIS_GROW(b, arr, n, a)                                               \
  if ((b)->n >= (b)->a)                                                       \
    {                                                                         \
      const int _a = (b)->a ? (b)->a * 2 : 32;                                \
      void *_p = realloc ((b)->arr, _a * sizeof (*(b)->arr));                 \
      if (!_p)                                                                \
        {                                                                     \
          (b)->sat.error = 1;                                                 \
          return -1;                                                          \
        }                                                                     \
      (b)->arr = _p;                                                          \
      (b)->a = _a;                                                            \
    }

static int
acis_bvertex (Acis_Brep *b, const dwg_point_3d p)
{
  Acis_BVertex *v;
  ACIS_GROW (b, v, nv, av);
  v = &b->v[b->nv];
  v->idx = acis_reserve (&b->sat);
  v->point = acis_point (&b->sat, p);
  v->edge = -1;
  return b->nv++;
}

/* curve -1 for a degenerate edge at an apex */
static int
acis_bedge (Acis_Brep *b, const int v1, const int v2, const int curve,
            const int fwd)
{
  Acis_BEdge *e;
  if (v1 < 0 || v2 < 0 || v1 >= b->nv || v2 >= b->nv)
    {
      b->sat.error = 1;
      return -1;
    }
  ACIS_GROW (b, e, ne, ae);
  e = &b->e[b->ne];
  e->idx = acis_reserve (&b->sat);
  e->v1 = v1;
  e->v2 = v2;
  e->curve = curve;
  e->fwd = fwd;
  e->c0 = e->c1 = -1;
  if (b->v[v1].edge < 0)
    b->v[v1].edge = b->ne;
  if (b->v[v2].edge < 0)
    b->v[v2].edge = b->ne;
  return b->ne++;
}

static int
acis_bface (Acis_Brep *b, const int surface, const int fwd)
{
  Acis_BFace *f;
  ACIS_GROW (b, f, nf, af);
  f = &b->f[b->nf];
  f->idx = acis_reserve (&b->sat);
  f->surface = surface;
  f->fwd = fwd;
  f->first = b->nl;
  f->num = 0;
  return b->nf++;
}

static int
acis_bloop (Acis_Brep *b)
{
  Acis_BLoop *l;
  if (!b->nf)
    {
      b->sat.error = 1;
      return -1;
    }
  ACIS_GROW (b, l, nl, al);
  l = &b->l[b->nl];
  l->idx = acis_reserve (&b->sat);
  l->face = b->nf - 1;
  l->first = b->nc;
  l->num = 0;
  b->f[b->nf - 1].num++;
  return b->nl++;
}

static int
acis_bcoedge (Acis_Brep *b, const int edge, const int fwd)
{
  Acis_BCoedge *c;
  Acis_BEdge *e;
  if (!b->nl || edge < 0 || edge >= b->ne)
    {
      b->sat.error = 1;
      return -1;
    }
  ACIS_GROW (b, c, nc, ac);
  c = &b->c[b->nc];
  c->idx = acis_reserve (&b->sat);
  c->edge = edge;
  c->fwd = fwd;
  c->loop = b->nl - 1;
  b->l[b->nl - 1].num++;
  e = &b->e[edge];
  if (e->c0 < 0)
    e->c0 = b->nc;
  else if (e->c1 < 0)
    e->c1 = b->nc;
  else
    {
      LOG_ERROR ("Non-manifold ACIS edge");
      b->sat.error = 1;
    }
  return b->nc++;
}

#define ACIS_IDX(arr, i) ((i) >= 0 ? (arr)[i].idx : -1)

/* Write the topology records and return the SAT text, or NULL. The body,
   lump and shell records are reserved by the caller, transform maybe -1. */
static char *
acis_brep_finish (Acis_Brep *b, const int body, const int lump,
                  const int shell, const int transform)
{
  int i;
  Acis_Sat *s = &b->sat;
  acis_set (s, body, "body $-1 $%d $-1 $%d #", lump, transform);
  acis_set (s, lump, "lump $-1 $-1 $%d $%d #", shell, body);
  acis_set (s, shell, "shell $-1 $-1 $-1 $%d $-1 $%d #",
            b->nf ? b->f[0].idx : -1, lump);
  for (i = 0; i < b->nf && !s->error; i++)
    {
      const Acis_BFace *f = &b->f[i];
      acis_set (s, f->idx, "face $-1 $%d $%d $%d $-1 $%d %s single #",
                i + 1 < b->nf ? b->f[i + 1].idx : -1,
                f->num ? b->l[f->first].idx : -1, shell, f->surface,
                f->fwd ? "forward" : "reversed");
    }
  for (i = 0; i < b->nl && !s->error; i++)
    {
      const Acis_BLoop *l = &b->l[i];
      const Acis_BFace *f = &b->f[l->face];
      if (!l->num)
        {
          s->error = 1;
          break;
        }
      acis_set (s, l->idx, "loop $-1 $%d $%d $%d #",
                i + 1 < f->first + f->num ? b->l[i + 1].idx : -1,
                b->c[l->first].idx, f->idx);
    }
  for (i = 0; i < b->nc && !s->error; i++)
    {
      const Acis_BCoedge *c = &b->c[i];
      const Acis_BLoop *l = &b->l[c->loop];
      const Acis_BEdge *e = &b->e[c->edge];
      const int k = i - l->first;
      const int partner = e->c0 == i ? e->c1 : e->c0;
      acis_set (s, c->idx, "coedge $-1 $%d $%d $%d $%d %s $%d $-1 #",
                b->c[l->first + (k + 1) % l->num].idx,
                b->c[l->first + (k + l->num - 1) % l->num].idx,
                ACIS_IDX (b->c, partner), e->idx,
                c->fwd ? "forward" : "reversed", l->idx);
    }
  for (i = 0; i < b->ne && !s->error; i++)
    {
      const Acis_BEdge *e = &b->e[i];
      acis_set (s, e->idx, "edge $-1 $%d $%d $%d $%d %s #", b->v[e->v1].idx,
                b->v[e->v2].idx, ACIS_IDX (b->c, e->c0), e->curve,
                e->fwd ? "forward" : "reversed");
    }
  for (i = 0; i < b->nv && !s->error; i++)
    {
      const Acis_BVertex *v = &b->v[i];
      if (v->edge < 0)
        {
          s->error = 1;
          break;
        }
      acis_set (s, v->idx, "vertex $-1 $%d $%d #", b->e[v->edge].idx,
                v->point);
    }
  free (b->v);
  free (b->e);
  free (b->c);
  free (b->l);
  free (b->f);
  return acis_join (s);
}

/* An elliptical cone, frustum or cylinder with its bounding box center at
   origin, the base major radius along X and the top major radius top_major
   (0 for a cone). The base is at -height/2. */
static char *
acis_cone_sat (Dwg_Data *restrict dwg, const dwg_point_3d *restrict origin,
               const double height, const double major_radius,
               const double minor_radius, const double top_major)
{
  Acis_Brep b;
  int body, lump, xf, shell, vb, eb, vt, et;
  const double h2 = height / 2.0;
  const int swapped = minor_radius > major_radius;
  // the ACIS ellipse ratio is <= 1
  const double a = swapped ? minor_radius : major_radius;
  const double ratio
      = swapped ? major_radius / minor_radius : minor_radius / major_radius;
  const double ta = top_major * a / major_radius;
  const double amid = (a + ta) / 2.0;
  const double l = sqrt ((ta - a) * (ta - a) + height * height);
  const dwg_point_3d dirx
      = swapped ? acis_v (0.0, 1.0, 0.0) : acis_v (1.0, 0.0, 0.0);
  const dwg_point_3d zaxis = acis_v (0.0, 0.0, 1.0);
  const dwg_point_3d bottom = acis_v (0.0, 0.0, -h2);
  const dwg_point_3d top = acis_v (0.0, 0.0, h2);

  if (!(height > 0.0) || !(major_radius > 0.0) || !(minor_radius > 0.0)
      || top_major < 0.0 || !isfinite (l))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "Invalid cone or cylinder dimensions");
      return NULL;
    }
  memset (&b, 0, sizeof (b));
  body = acis_reserve (&b.sat);
  lump = acis_reserve (&b.sat);
  xf = acis_add (&b.sat,
                 "transform $-1 1 0 0 0 1 0 0 0 1 " ACIS_P
                 " 1 no_rotate no_reflect no_shear #",
                 ACIS_XYZ (*origin));
  shell = acis_reserve (&b.sat);
  vb = acis_bvertex (&b, acis_add_v (bottom, acis_mul_v (dirx, a)));
  eb = acis_bedge (&b, vb, vb,
                   acis_ellipse (&b.sat, bottom, acis_v (0.0, 0.0, -1.0),
                                 acis_mul_v (dirx, a), ratio),
                   1);
  if (ta > 0.0)
    {
      vt = acis_bvertex (&b, acis_add_v (top, acis_mul_v (dirx, ta)));
      et = acis_bedge (
          &b, vt, vt,
          acis_ellipse (&b.sat, top, zaxis, acis_mul_v (dirx, ta), ratio), 1);
    }
  else
    {
      // the apex
      vt = acis_bvertex (&b, top);
      et = acis_bedge (&b, vt, vt, -1, 1);
    }
  acis_bface (&b,
              acis_cone (&b.sat, acis_v (0.0, 0.0, 0.0), zaxis,
                         acis_mul_v (dirx, amid), ratio, (ta - a) / l,
                         height / l),
              1);
  acis_bloop (&b);
  acis_bcoedge (&b, eb, 0);
  acis_bloop (&b);
  acis_bcoedge (&b, et, 0);
  acis_bface (&b, acis_plane (&b.sat, bottom, acis_v (0.0, 0.0, -1.0)), 1);
  acis_bloop (&b);
  acis_bcoedge (&b, eb, 1);
  if (ta > 0.0)
    {
      acis_bface (&b, acis_plane (&b.sat, top, zaxis), 1);
      acis_bloop (&b);
      acis_bcoedge (&b, et, 1);
    }
  return acis_brep_finish (&b, body, lump, shell, xf);
}

/* A prism or frustum between the planar polygons bot and top, or a pyramid
   with the apex when top is NULL. The polygons are reoriented
   counter-clockwise around the direction to the top. */
static char *
acis_frustum_sat (dwg_point_3d *bot, dwg_point_3d *top,
                  const dwg_point_3d apex, const unsigned n)
{
  Acis_Brep b;
  int body, lump, shell, va = -1;
  int *vb, *vt, *eb, *et, *es;
  dwg_point_3d cb = acis_v (0.0, 0.0, 0.0), ct = cb, up, nrm = cb;
  unsigned i;
  char *sat = NULL;

  if (n < 3)
    return NULL;
  for (i = 0; i < n; i++)
    {
      cb = acis_add_v (cb, bot[i]);
      ct = acis_add_v (ct, top ? top[i] : apex);
    }
  cb = acis_mul_v (cb, 1.0 / n);
  ct = acis_mul_v (ct, 1.0 / n);
  if (!(acis_len_v (acis_sub_v (ct, cb)) > 0.0))
    return NULL;
  up = acis_unit_v (acis_sub_v (ct, cb));
  for (i = 0; i < n; i++)
    nrm = acis_add_v (nrm, acis_cross_v (acis_sub_v (bot[i], cb),
                                         acis_sub_v (bot[(i + 1) % n], cb)));
  if (acis_dot_v (nrm, up) < 0.0)
    for (i = 0; i < n / 2; i++)
      {
        dwg_point_3d tmp = bot[i];
        bot[i] = bot[n - 1 - i];
        bot[n - 1 - i] = tmp;
        if (top)
          {
            tmp = top[i];
            top[i] = top[n - 1 - i];
            top[n - 1 - i] = tmp;
          }
      }
  vb = (int *)calloc (5 * n, sizeof (int));
  if (!vb)
    return NULL;
  vt = &vb[n];
  eb = &vb[2 * n];
  et = &vb[3 * n];
  es = &vb[4 * n];
  memset (&b, 0, sizeof (b));
  body = acis_reserve (&b.sat);
  lump = acis_reserve (&b.sat);
  shell = acis_reserve (&b.sat);
  for (i = 0; i < n; i++)
    {
      vb[i] = acis_bvertex (&b, bot[i]);
      if (top)
        vt[i] = acis_bvertex (&b, top[i]);
    }
  if (!top)
    va = acis_bvertex (&b, apex);
  for (i = 0; i < n; i++)
    {
      const unsigned j = (i + 1) % n;
      const dwg_point_3d p = top ? top[i] : apex;
      eb[i] = acis_bedge (
          &b, vb[i], vb[j],
          acis_straight (&b.sat, bot[i],
                         acis_unit_v (acis_sub_v (bot[j], bot[i]))),
          1);
      if (top)
        et[i] = acis_bedge (
            &b, vt[i], vt[j],
            acis_straight (&b.sat, top[i],
                           acis_unit_v (acis_sub_v (top[j], top[i]))),
            1);
      es[i] = acis_bedge (
          &b, vb[i], top ? vt[i] : va,
          acis_straight (&b.sat, bot[i], acis_unit_v (acis_sub_v (p, bot[i]))),
          1);
    }
  // the bottom, seen from below
  acis_bface (&b, acis_plane (&b.sat, bot[0], acis_mul_v (up, -1.0)), 1);
  acis_bloop (&b);
  for (i = n; i > 0; i--)
    acis_bcoedge (&b, eb[i - 1], 0);
  // the sides
  for (i = 0; i < n; i++)
    {
      const unsigned j = (i + 1) % n;
      const dwg_point_3d p = top ? top[i] : apex;
      nrm = acis_cross_v (acis_sub_v (bot[j], bot[i]), acis_sub_v (p, bot[i]));
      if (!(acis_len_v (nrm) > 0.0))
        b.sat.error = 1;
      acis_bface (&b, acis_plane (&b.sat, bot[i], acis_unit_v (nrm)), 1);
      acis_bloop (&b);
      acis_bcoedge (&b, eb[i], 1);
      acis_bcoedge (&b, es[j], 1);
      if (top)
        acis_bcoedge (&b, et[i], 0);
      acis_bcoedge (&b, es[i], 0);
    }
  if (top)
    {
      acis_bface (&b, acis_plane (&b.sat, top[0], up), 1);
      acis_bloop (&b);
      for (i = 0; i < n; i++)
        acis_bcoedge (&b, et[i], 1);
    }
  sat = acis_brep_finish (&b, body, lump, shell, -1);
  free (vb);
  return sat;
}

/* A sphere: a single face without edges */
static char *
acis_sphere_sat (Dwg_Data *restrict dwg, const dwg_point_3d center,
                 const double radius)
{
  Acis_Brep b;
  int body, lump, shell;
  if (!(radius > 0.0))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid sphere radius");
      return NULL;
    }
  memset (&b, 0, sizeof (b));
  body = acis_reserve (&b.sat);
  lump = acis_reserve (&b.sat);
  shell = acis_reserve (&b.sat);
  acis_bface (&b,
              acis_add (&b.sat,
                        "sphere-surface $-1 " ACIS_P " " ACIS_F
                        " 1 0 0 0 0 1 forward_v I I I I #",
                        ACIS_XYZ (center), radius),
              1);
  return acis_brep_finish (&b, body, lump, shell, -1);
}

/* A torus around Z. A ring torus has no edges, a spindle torus (the tube
   radius larger than the torus radius) has the two apexes on its axis. */
static char *
acis_torus_sat (Dwg_Data *restrict dwg, const dwg_point_3d center,
                const double major_radius, const double minor_radius)
{
  Acis_Brep b;
  int body, lump, shell;
  if (!(major_radius > 0.0) || !(minor_radius > 0.0)
      || fabs (major_radius - minor_radius) < 1e-9 * minor_radius)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid torus radius");
      return NULL;
    }
  memset (&b, 0, sizeof (b));
  body = acis_reserve (&b.sat);
  lump = acis_reserve (&b.sat);
  shell = acis_reserve (&b.sat);
  acis_bface (&b,
              acis_torus (&b.sat, center, acis_v (0.0, 0.0, 1.0),
                          major_radius, minor_radius,
                          acis_v (1.0, 0.0, 0.0)),
              1);
  if (minor_radius > major_radius)
    {
      const double z = sqrt (minor_radius * minor_radius
                             - major_radius * major_radius);
      int k;
      for (k = 0; k < 2; k++)
        {
          const int v = acis_bvertex (
              &b, acis_add_v (center, acis_v (0.0, 0.0, k ? -z : z)));
          acis_bloop (&b);
          acis_bcoedge (&b, acis_bedge (&b, v, v, -1, 1), 0);
        }
    }
  return acis_brep_finish (&b, body, lump, shell, -1);
}

static void
acis_profile_free (Acis_Profile *prof)
{
  unsigned i;
  for (i = 0; i < prof->num; i++)
    free (prof->loops[i].e);
  free (prof->loops);
  memset (prof, 0, sizeof (*prof));
}

/* Read the face of a planar REGION from its SAT, of any version. */
static int
acis_profile_read (Dwg_Data *restrict dwg, const char *sat, Acis_Profile *prof)
{
  Acis_Rec *recs = NULL;
  Acis_Xform xf;
  int num = 0, version, i;
  int body = -1, lump, shell, face, surf, lp;
  int error = 1;

  memset (prof, 0, sizeof (*prof));
  memset (&xf, 0, sizeof (xf));
  if (acis_parse (sat, &recs, &num, &version))
    {
      LOG_ERROR ("Invalid profile ACIS data");
      return 1;
    }
#define ACIS_REC_IS(i, nm)                                                    \
  ((i) >= 0 && (i) < num && !strcmp (recs[i].name, nm))
#define ACIS_PTR(i, k)                                                        \
  ((k) < recs[i].np && (k) < 12 ? recs[i].p[k] : -1)
#define ACIS_NUM(i, k) recs[i].n[k]
#define ACIS_HAS_NUMS(i, cnt) (recs[i].nn >= (cnt) && (cnt) <= 16)
/* the converted SAB has I for reversed */
#define ACIS_REVERSED(w) (!strcmp (w, "reversed") || !strcmp (w, "I"))
#define ACIS_PT(i, k)                                                         \
  acis_v (ACIS_NUM (i, k), ACIS_NUM (i, (k) + 1), ACIS_NUM (i, (k) + 2))
  for (i = 0; i < num; i++)
    if (!strcmp (recs[i].name, "body"))
      {
        body = i;
        break;
      }
  if (body < 0)
    {
      LOG_ERROR ("No ACIS body in the profile");
      goto done;
    }
  i = ACIS_PTR (body, 2);
  if (ACIS_REC_IS (i, "transform") && ACIS_HAS_NUMS (i, 13))
    {
      int k;
      xf.set = 1;
      for (k = 0; k < 9; k++)
        xf.a[k] = ACIS_NUM (i, k);
      for (k = 0; k < 3; k++)
        xf.t[k] = ACIS_NUM (i, 9 + k);
      xf.scale = ACIS_NUM (i, 12);
    }
  lump = ACIS_PTR (body, 0);
  if (!ACIS_REC_IS (lump, "lump") || ACIS_PTR (lump, 0) >= 0)
    {
      LOG_ERROR ("The profile must have a single ACIS lump");
      goto done;
    }
  shell = ACIS_PTR (lump, 1);
  face = ACIS_REC_IS (shell, "shell") ? ACIS_PTR (shell, 2) : -1;
  if (!ACIS_REC_IS (face, "face") || ACIS_PTR (face, 0) >= 0)
    {
      LOG_ERROR ("The profile must have a single ACIS face");
      goto done;
    }
  surf = ACIS_PTR (face, 4);
  if (!ACIS_REC_IS (surf, "plane-surface") || !ACIS_HAS_NUMS (surf, 6))
    {
      LOG_ERROR ("The profile must be planar");
      goto done;
    }
  prof->root = acis_xform (&xf, ACIS_PT (surf, 0), 1);
  prof->n = acis_unit_v (acis_xform (&xf, ACIS_PT (surf, 3), 0));
  if (ACIS_REVERSED (recs[face].w[0]))
    prof->n = acis_mul_v (prof->n, -1.0);
  for (lp = ACIS_PTR (face, 1); lp >= 0; lp = ACIS_PTR (lp, 0))
    {
      Acis_Ploop *loop;
      int first, c, n = 0;
      if (!ACIS_REC_IS (lp, "loop") || prof->num > (unsigned)num)
        {
          LOG_ERROR ("Invalid ACIS loop in the profile");
          goto done;
        }
      loop = (Acis_Ploop *)realloc (prof->loops,
                                    (prof->num + 1) * sizeof (Acis_Ploop));
      if (!loop)
        goto done;
      prof->loops = loop;
      loop = &prof->loops[prof->num++];
      memset (loop, 0, sizeof (*loop));
      first = ACIS_PTR (lp, 1);
      c = first;
      do
        {
          Acis_Pedge *pe;
          int edge, v1, v2, pt1, pt2, curve, cfwd, efwd;
          if (!ACIS_REC_IS (c, "coedge") || n > num)
            {
              LOG_ERROR ("Invalid ACIS coedge in the profile");
              goto done;
            }
          edge = ACIS_PTR (c, 3);
          if (!ACIS_REC_IS (edge, "edge"))
            {
              LOG_ERROR ("Invalid ACIS edge in the profile");
              goto done;
            }
          cfwd = !ACIS_REVERSED (recs[c].w[0]);
          efwd = !ACIS_REVERSED (recs[edge].w[0]);
          v1 = ACIS_PTR (edge, 0);
          v2 = ACIS_PTR (edge, 1);
          curve = ACIS_PTR (edge, 3);
          if (!ACIS_REC_IS (v1, "vertex") || !ACIS_REC_IS (v2, "vertex"))
            {
              LOG_ERROR ("Invalid ACIS vertex in the profile");
              goto done;
            }
          // the point is the last pointer
          pt1 = recs[v1].np >= 1 && recs[v1].np <= 12
                    ? recs[v1].p[recs[v1].np - 1]
                    : -1;
          pt2 = recs[v2].np >= 1 && recs[v2].np <= 12
                    ? recs[v2].p[recs[v2].np - 1]
                    : -1;
          if (!ACIS_REC_IS (pt1, "point") || !ACIS_REC_IS (pt2, "point")
              || !ACIS_HAS_NUMS (pt1, 3) || !ACIS_HAS_NUMS (pt2, 3))
            {
              LOG_ERROR ("Invalid ACIS point in the profile");
              goto done;
            }
          pe = (Acis_Pedge *)realloc (loop->e,
                                      (loop->num + 1) * sizeof (Acis_Pedge));
          if (!pe)
            goto done;
          loop->e = pe;
          pe = &loop->e[loop->num++];
          memset (pe, 0, sizeof (*pe));
          pe->p0 = acis_xform (&xf, ACIS_PT (cfwd ? pt1 : pt2, 0), 1);
          pe->p1 = acis_xform (&xf, ACIS_PT (cfwd ? pt2 : pt1, 0), 1);
          pe->fwd = cfwd == efwd;
          if (ACIS_REC_IS (curve, "straight-curve"))
            pe->ell = 0;
          else if (ACIS_REC_IS (curve, "ellipse-curve")
                   && ACIS_HAS_NUMS (curve, 10))
            {
              pe->ell = 1;
              pe->c = acis_xform (&xf, ACIS_PT (curve, 0), 1);
              pe->n = acis_unit_v (acis_xform (&xf, ACIS_PT (curve, 3), 0));
              pe->m = acis_xform (&xf, ACIS_PT (curve, 6), 0);
              pe->ratio = ACIS_NUM (curve, 9);
              if (!(pe->ratio > 0.0) || !(acis_len_v (pe->m) > 0.0))
                {
                  LOG_ERROR ("Invalid ACIS ellipse in the profile");
                  goto done;
                }
            }
          else
            {
              api_add_error (
                  dwg, DWG_ERR_NOTYETSUPPORTED, "Unsupported profile curve %s",
                  curve >= 0 && curve < num ? recs[curve].name : "(none)");
              goto done;
            }
          pe->closed = v1 == v2;
          n++;
          c = ACIS_PTR (c, 0);
        }
      while (c != first);
      if (loop->num != 1 && loop->e[0].closed)
        loop->e[0].closed = 0;
      if (loop->num == 1 && (!loop->e[0].ell || !loop->e[0].closed))
        {
          LOG_ERROR ("Invalid single edge ACIS loop in the profile");
          goto done;
        }
    }
  if (!prof->num)
    {
      LOG_ERROR ("Empty profile");
      goto done;
    }
  error = 0;
done:
#undef ACIS_REC_IS
#undef ACIS_PTR
#undef ACIS_NUM
#undef ACIS_HAS_NUMS
#undef ACIS_PT
#undef ACIS_REVERSED
  free (recs);
  if (error)
    acis_profile_free (prof);
  return error;
}

static dwg_point_3d
acis_ell_point (const Acis_Pedge *e, const double u)
{
  return acis_add_v (e->c, acis_add_v (acis_mul_v (e->m, cos (u)),
                                       acis_mul_v (acis_ell_minor (e),
                                                   sin (u))));
}
/* the tangent in the direction of the traversal */
static dwg_point_3d
acis_ell_tangent (const Acis_Pedge *e, const double u)
{
  const dwg_point_3d t
      = acis_add_v (acis_mul_v (e->m, -sin (u)),
                    acis_mul_v (acis_ell_minor (e), cos (u)));
  return e->fwd ? t : acis_mul_v (t, -1.0);
}
static void
acis_ell_range (const Acis_Pedge *e, double *u0, double *u1)
{
  *u0 = acis_ell_param (e, e->p0);
  if (e->closed)
    *u1 = *u0 + (e->fwd ? 2.0 * M_PI : -2.0 * M_PI);
  else
    {
      *u1 = acis_ell_param (e, e->p1);
      if (e->fwd)
        while (*u1 <= *u0 + 1e-12)
          *u1 += 2.0 * M_PI;
      else
        while (*u1 >= *u0 - 1e-12)
          *u1 -= 2.0 * M_PI;
    }
}

/* The area of a loop, positive when counter-clockwise around up */
static double
acis_loop_area (const Acis_Ploop *loop, const dwg_point_3d up)
{
  const dwg_point_3d o = loop->e[0].p0;
  dwg_point_3d prev = o;
  double sum = 0.0;
  unsigned i;
#define ACIS_AREA_TO(q)                                                       \
  sum += acis_dot_v (acis_cross_v (acis_sub_v (prev, o), acis_sub_v (q, o)),  \
                     up);                                                     \
  prev = q
  for (i = 0; i < loop->num; i++)
    {
      const Acis_Pedge *e = &loop->e[i];
      if (e->ell)
        {
          double u0, u1;
          int k;
          acis_ell_range (e, &u0, &u1);
          for (k = 1; k < 32; k++)
            {
              const dwg_point_3d q
                  = acis_ell_point (e, u0 + (u1 - u0) * k / 32.0);
              ACIS_AREA_TO (q);
            }
        }
      ACIS_AREA_TO (e->p1);
    }
#undef ACIS_AREA_TO
  return sum / 2.0;
}

static void
acis_loop_reverse (Acis_Ploop *loop)
{
  unsigned i;
  for (i = 0; i < loop->num / 2; i++)
    {
      const Acis_Pedge tmp = loop->e[i];
      loop->e[i] = loop->e[loop->num - 1 - i];
      loop->e[loop->num - 1 - i] = tmp;
    }
  for (i = 0; i < loop->num; i++)
    {
      const dwg_point_3d tmp = loop->e[i].p0;
      loop->e[i].p0 = loop->e[i].p1;
      loop->e[i].p1 = tmp;
      loop->e[i].fwd = !loop->e[i].fwd;
    }
}

/* Orient the outer loop counter-clockwise around up, the holes clockwise,
   so that the profile is left of each edge. Returns the outer loop index. */
static int
acis_profile_orient (Dwg_Data *restrict dwg, Acis_Profile *prof,
                     const dwg_point_3d up)
{
  unsigned i;
  int outer = -1;
  double max = 0.0;
  double *area = (double *)calloc (prof->num, sizeof (double));
  if (!area)
    return -1;
  for (i = 0; i < prof->num; i++)
    {
      area[i] = acis_loop_area (&prof->loops[i], up);
      if (fabs (area[i]) > max)
        {
          max = fabs (area[i]);
          outer = (int)i;
        }
    }
  if (outer < 0 || !(max > 0.0))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Empty profile area");
      free (area);
      return -1;
    }
  for (i = 0; i < prof->num; i++)
    if (((int)i == outer) != (area[i] > 0.0))
      acis_loop_reverse (&prof->loops[i]);
  free (area);
  return outer;
}

/* The top layer of a tapered extrusion: offset each edge by dist to its left
   (inwards for the outer loop), moved by d. Only straight edges and circles.
 */
static int
acis_taper_layer (const Acis_Profile *prof, Acis_Pedge *top,
                  const dwg_point_3d up, const dwg_point_3d d,
                  const double dist)
{
  unsigned l, i, g = 0;
  for (l = 0; l < prof->num; l++)
    {
      const Acis_Ploop *loop = &prof->loops[l];
      const unsigned n = loop->num;
      if (n == 1)
        {
          const Acis_Pedge *e = &loop->e[0];
          const int ccw = e->fwd == (acis_dot_v (e->n, up) > 0.0);
          const double r = acis_len_v (e->m) + (ccw ? -dist : dist);
          Acis_Pedge *t = &top[g];
          if (fabs (e->ratio - 1.0) > 1e-9)
            {
              LOG_ERROR ("A tapered extrusion of an ellipse is not supported");
              return 1;
            }
          if (!(r > 1e-9 * acis_len_v (e->m)))
            {
              LOG_ERROR ("The taper angle is too large");
              return 1;
            }
          *t = *e;
          t->c = acis_add_v (e->c, d);
          t->m = acis_mul_v (acis_unit_v (e->m), r);
          t->p0 = t->p1 = acis_add_v (
              t->c, acis_mul_v (acis_unit_v (acis_sub_v (e->p0, e->c)), r));
          g++;
          continue;
        }
      for (i = 0; i < n; i++)
        {
          const Acis_Pedge *ei = &loop->e[i];
          const Acis_Pedge *ej = &loop->e[(i + n - 1) % n];
          const dwg_point_3d ti = acis_unit_v (acis_sub_v (ei->p1, ei->p0));
          const dwg_point_3d tj = acis_unit_v (acis_sub_v (ej->p1, ej->p0));
          const dwg_point_3d a = acis_add_v (
              ej->p0, acis_mul_v (acis_cross_v (up, tj), dist));
          const dwg_point_3d b = acis_add_v (
              ei->p0, acis_mul_v (acis_cross_v (up, ti), dist));
          const double denom = acis_dot_v (acis_cross_v (ti, tj), up);
          dwg_point_3d v = b;
          if (ei->ell)
            {
              LOG_ERROR ("A tapered extrusion of arcs is not supported");
              return 1;
            }
          if (fabs (denom) > 1e-12)
            v = acis_add_v (
                b, acis_mul_v (ti, acis_dot_v (acis_cross_v (
                                                   acis_sub_v (a, b), tj),
                                               up)
                                       / denom));
          top[g + i] = *ei;
          top[g + i].p0 = acis_add_v (v, d);
        }
      for (i = 0; i < n; i++)
        {
          const Acis_Pedge *ei = &loop->e[i];
          Acis_Pedge *t = &top[g + i];
          t->p1 = top[g + (i + 1) % n].p0;
          if (!(acis_dot_v (acis_sub_v (t->p1, t->p0),
                            acis_sub_v (ei->p1, ei->p0))
                > 0.0))
            {
              LOG_ERROR ("The taper angle is too large");
              return 1;
            }
        }
      g += n;
    }
  return 0;
}

/* The lateral cylinder or cone of an ellipse edge swept from e0 to e1. */
static int
acis_sweep_cone (Acis_Sat *s, const Acis_Pedge *e0, const Acis_Pedge *e1,
                 int *fwd)
{
  const dwg_point_3d d = acis_sub_v (e1->c, e0->c);
  const double l = acis_len_v (d);
  const dwg_point_3d dh = acis_unit_v (d);
  const double dr = acis_len_v (e1->m) - acis_len_v (e0->m);
  dwg_point_3d major = e0->m, r, o;
  double ratio = e0->ratio, sin_a = 0.0, cos_a = 1.0, u0;
  if (!(l > 0.0))
    return -1;
  if (fabs (fabs (acis_dot_v (e0->n, dh)) - 1.0) < 1e-9)
    {
      const double h = sqrt (dr * dr + l * l);
      sin_a = dr / h;
      cos_a = l / h;
    }
  else
    {
      // oblique: the perpendicular section of the elliptical cylinder
      const dwg_point_3d mi = acis_ell_minor (e0);
      const dwg_point_3d a
          = acis_sub_v (e0->m, acis_mul_v (dh, acis_dot_v (e0->m, dh)));
      const dwg_point_3d b
          = acis_sub_v (mi, acis_mul_v (dh, acis_dot_v (mi, dh)));
      const double aa = acis_dot_v (a, a), bb = acis_dot_v (b, b);
      const double u = 0.5 * atan2 (2.0 * acis_dot_v (a, b), aa - bb);
      dwg_point_3d m1 = acis_add_v (acis_mul_v (a, cos (u)),
                                    acis_mul_v (b, sin (u)));
      dwg_point_3d m2 = acis_add_v (acis_mul_v (a, -sin (u)),
                                    acis_mul_v (b, cos (u)));
      if (fabs (dr) > 1e-9 * acis_len_v (e0->m))
        return -1;
      if (acis_len_v (m2) > acis_len_v (m1))
        {
          const dwg_point_3d tmp = m1;
          m1 = m2;
          m2 = tmp;
        }
      if (!(acis_len_v (m1) > 0.0))
        return -1;
      major = m1;
      ratio = acis_len_v (m2) / acis_len_v (m1);
    }
  u0 = acis_ell_param (e0, e0->p0);
  r = acis_sub_v (e0->p0, e0->c);
  r = acis_sub_v (r, acis_mul_v (dh, acis_dot_v (r, dh)));
  o = acis_cross_v (acis_ell_tangent (e0, u0), dh);
  *fwd = acis_dot_v (o, r) > 0.0;
  return acis_cone (s, e0->c, dh, major, ratio, sin_a, cos_a);
}

static int
acis_pedge_curve (Acis_Sat *s, const Acis_Pedge *e)
{
  if (e->ell)
    return acis_ellipse (s, e->c, e->n, e->m, e->ratio);
  return acis_straight (s, e->p0, acis_unit_v (acis_sub_v (e->p1, e->p0)));
}

/* Sweep the oriented profile through nlayers layers, by the translations
   offs (offs[0] is 0), the profile left of its edges seen from up. The
   2-layer extrusion may be tapered: its top edges offset by dist. */
static char *
acis_sweep_sat (const Acis_Profile *prof, const dwg_point_3d up,
                const dwg_point_3d *offs, const unsigned nlayers,
                const double dist)
{
  Acis_Brep b;
  Acis_Pedge *lay;
  int *vtx, *edg, *con;
  unsigned ne = 0, l, i, k, g;
  int body, lump, shell, ok = 1;
  char *sat = NULL;

  for (l = 0; l < prof->num; l++)
    ne += prof->loops[l].num;
  if (nlayers < 2 || !ne)
    return NULL;
  lay = (Acis_Pedge *)calloc (nlayers * ne, sizeof (Acis_Pedge));
  vtx = (int *)calloc (nlayers * ne, sizeof (int));
  edg = (int *)calloc (nlayers * ne, sizeof (int));
  con = (int *)calloc (nlayers * ne, sizeof (int));
  if (!lay || !vtx || !edg || !con)
    goto done;
  g = 0;
  for (l = 0; l < prof->num; l++)
    for (i = 0; i < prof->loops[l].num; i++)
      lay[g++] = prof->loops[l].e[i];
  for (k = 1; k < nlayers; k++)
    {
      Acis_Pedge *t = &lay[k * ne];
      if (dist != 0.0 && nlayers == 2)
        {
          if (acis_taper_layer (prof, t, up, offs[1], dist))
            goto done;
          continue;
        }
      for (g = 0; g < ne; g++)
        {
          t[g] = lay[g];
          t[g].p0 = acis_add_v (lay[g].p0, offs[k]);
          t[g].p1 = acis_add_v (lay[g].p1, offs[k]);
          t[g].c = acis_add_v (lay[g].c, offs[k]);
        }
    }

  memset (&b, 0, sizeof (b));
  body = acis_reserve (&b.sat);
  lump = acis_reserve (&b.sat);
  shell = acis_reserve (&b.sat);
#define ACIS_LOOP_FOR                                                         \
  for (l = 0, g = 0; l < prof->num; g += prof->loops[l].num, l++)
#define ACIS_NEXT(i) (g + ((i) + 1) % prof->loops[l].num)
  for (k = 0; k < nlayers; k++)
    for (g = 0; g < ne; g++)
      vtx[k * ne + g] = acis_bvertex (&b, lay[k * ne + g].p0);
  for (k = 0; k < nlayers; k++)
    ACIS_LOOP_FOR
    {
      for (i = 0; i < prof->loops[l].num; i++)
        {
          const Acis_Pedge *e = &lay[k * ne + g + i];
          edg[k * ne + g + i] = acis_bedge (
              &b, vtx[k * ne + g + i], vtx[k * ne + ACIS_NEXT (i)],
              acis_pedge_curve (&b.sat, e), e->ell ? e->fwd : 1);
          if (k + 1 < nlayers && prof->loops[l].num > 1)
            {
              const dwg_point_3d p = e->p0;
              const dwg_point_3d q = lay[(k + 1) * ne + g + i].p0;
              con[k * ne + g + i] = acis_bedge (
                  &b, vtx[k * ne + g + i], vtx[(k + 1) * ne + g + i],
                  acis_straight (&b.sat, p, acis_unit_v (acis_sub_v (q, p))),
                  1);
            }
        }
    }
  // the bottom
  acis_bface (&b, acis_plane (&b.sat, lay[0].p0, acis_mul_v (up, -1.0)), 1);
  ACIS_LOOP_FOR
  {
    acis_bloop (&b);
    for (i = prof->loops[l].num; i > 0; i--)
      acis_bcoedge (&b, edg[g + i - 1], 0);
  }
  // the sides
  for (k = 0; k + 1 < nlayers && ok; k++)
    ACIS_LOOP_FOR
    {
      for (i = 0; i < prof->loops[l].num && ok; i++)
        {
          const Acis_Pedge *e0 = &lay[k * ne + g + i];
          const Acis_Pedge *e1 = &lay[(k + 1) * ne + g + i];
          int surface, fwd = 1;
          if (e0->ell)
            surface = acis_sweep_cone (&b.sat, e0, e1, &fwd);
          else
            {
              const dwg_point_3d n
                  = acis_cross_v (acis_sub_v (e0->p1, e0->p0),
                                  acis_sub_v (e1->p0, e0->p0));
              surface = acis_len_v (n) > 0.0
                            ? acis_plane (&b.sat, e0->p0, acis_unit_v (n))
                            : -1;
            }
          if (surface < 0)
            {
              LOG_ERROR ("Unsupported sweep of the profile edge");
              ok = 0;
              break;
            }
          acis_bface (&b, surface, fwd);
          acis_bloop (&b);
          acis_bcoedge (&b, edg[k * ne + g + i], 1);
          if (prof->loops[l].num == 1)
            acis_bloop (&b);
          else
            acis_bcoedge (&b, con[k * ne + ACIS_NEXT (i)], 1);
          acis_bcoedge (&b, edg[(k + 1) * ne + g + i], 0);
          if (prof->loops[l].num > 1)
            acis_bcoedge (&b, con[k * ne + g + i], 0);
        }
    }
  // the top
  k = nlayers - 1;
  acis_bface (&b, acis_plane (&b.sat, lay[k * ne].p0, up), 1);
  ACIS_LOOP_FOR
  {
    acis_bloop (&b);
    for (i = 0; i < prof->loops[l].num; i++)
      acis_bcoedge (&b, edg[k * ne + g + i], 1);
  }
#undef ACIS_LOOP_FOR
#undef ACIS_NEXT
  if (!ok)
    b.sat.error = 1;
  sat = acis_brep_finish (&b, body, lump, shell, -1);
done:
  free (lay);
  free (vtx);
  free (edg);
  free (con);
  return sat;
}

/* The surface of revolution of a profile edge around the axis a, ax: a
   plane, cone, cylinder or torus. apex0/1 if the start/end point is the apex
   of a cone. */
static int
acis_revolve_surface (Acis_Sat *s, const Acis_Pedge *e, const dwg_point_3d a,
                      const dwg_point_3d ax, const dwg_point_3d up,
                      const double tol, int *fwd, int *apex0, int *apex1)
{
  *apex0 = *apex1 = 0;
  if (e->ell)
    {
      const double zc = acis_dot_v (acis_sub_v (e->c, a), ax);
      const dwg_point_3d f = acis_add_v (a, acis_mul_v (ax, zc));
      const double u0 = acis_ell_param (e, e->p0);
      const dwg_point_3d o = acis_cross_v (acis_ell_tangent (e, u0), up);
      *fwd = acis_dot_v (o, acis_sub_v (e->p0, e->c)) > 0.0;
      return acis_torus (s, f, ax, acis_len_v (acis_sub_v (e->c, f)),
                         acis_len_v (e->m),
                         acis_unit_v (acis_sub_v (e->c, f)));
    }
  else
    {
      const double z0 = acis_dot_v (acis_sub_v (e->p0, a), ax);
      const double z1 = acis_dot_v (acis_sub_v (e->p1, a), ax);
      const dwg_point_3d r0
          = acis_sub_v (acis_sub_v (e->p0, a), acis_mul_v (ax, z0));
      const dwg_point_3d r1
          = acis_sub_v (acis_sub_v (e->p1, a), acis_mul_v (ax, z1));
      const double l0 = acis_len_v (r0), l1 = acis_len_v (r1);
      const dwg_point_3d udir = acis_unit_v (l0 >= l1 ? r0 : r1);
      const dwg_point_3d o = acis_cross_v (
          acis_unit_v (acis_sub_v (e->p1, e->p0)), up);
      const double rb = l0 >= l1 ? l0 : l1, zb = l0 >= l1 ? z0 : z1;
      const double ro = l0 >= l1 ? l1 : l0, zo = l0 >= l1 ? z1 : z0;
      double len;
      if (fabs (z1 - z0) < tol)
        {
          *fwd = 1;
          return acis_plane (s, e->p0, acis_unit_v (o));
        }
      len = sqrt ((ro - rb) * (ro - rb) + (zo - zb) * (zo - zb));
      *fwd = acis_dot_v (o, udir) > 0.0;
      *apex0 = l0 < tol;
      *apex1 = l1 < tol;
      return acis_cone (s, acis_add_v (a, acis_mul_v (ax, zb)),
                        acis_mul_v (ax, zo > zb ? 1.0 : -1.0),
                        acis_mul_v (udir, rb), 1.0, (ro - rb) / len,
                        fabs (zo - zb) / len);
    }
}

/* Revolve the profile around the axis through a with the unit direction ax
   by angle (0 < angle <= 2pi). The profile plane must contain the axis, the
   profile must be on one side of it, with straight edges and circles. */
static char *
acis_revolve_sat (Dwg_Data *restrict dwg, Acis_Profile *prof,
                  const dwg_point_3d a, const dwg_point_3d ax,
                  const double angle)
{
  Acis_Brep b;
  Acis_Pedge *pe = NULL;
  int *v0 = NULL, *v1 = NULL, *e0 = NULL, *e1 = NULL, *arc = NULL;
  char *onax = NULL, *axe = NULL;
  unsigned ne = 0, l, i, g;
  int body, lump, shell, ok = 1, full;
  double scale = 0.0, tol, side = 0.0;
  dwg_point_3d up;
  char *sat = NULL;

#define ACIS_DIST_AXIS(p)                                                     \
  acis_len_v (acis_sub_v (                                                    \
      acis_sub_v (p, a), acis_mul_v (ax, acis_dot_v (acis_sub_v (p, a), ax))))
#define ACIS_SIDE(p) acis_dot_v (acis_cross_v (ax, acis_sub_v (p, a)), prof->n)
  for (l = 0; l < prof->num; l++)
    for (i = 0; i < prof->loops[l].num; i++)
      {
        const Acis_Pedge *e = &prof->loops[l].e[i];
        const double d = acis_len_v (acis_sub_v (e->p0, a));
        const double sd = ACIS_SIDE (e->p0);
        if (d > scale)
          scale = d;
        if (fabs (sd) > fabs (side))
          side = sd;
        ne++;
      }
  tol = 1e-9 * (1.0 + scale);
  if (fabs (acis_dot_v (prof->n, ax)) > 1e-9
      || fabs (acis_dot_v (acis_sub_v (a, prof->root), prof->n)) > tol)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "The revolve axis must be in the profile plane");
      return NULL;
    }
  if (!(fabs (side) > tol))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "The profile is on the revolve axis");
      return NULL;
    }
  for (l = 0; l < prof->num; l++)
    for (i = 0; i < prof->loops[l].num; i++)
      {
        const Acis_Pedge *e = &prof->loops[l].e[i];
        if (ACIS_SIDE (e->p0) * (side > 0.0 ? 1.0 : -1.0) < -tol)
          {
            api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                           "The profile crosses the revolve axis");
            return NULL;
          }
        if (e->ell
            && (fabs (e->ratio - 1.0) > 1e-9
                || fabs (fabs (acis_dot_v (e->n, prof->n)) - 1.0) > 1e-9))
          {
            api_add_error (dwg, DWG_ERR_NOTYETSUPPORTED,
                           "A revolved ellipse is not supported");
            return NULL;
          }
        if (e->ell
            && (ACIS_DIST_AXIS (e->c) - acis_len_v (e->m) < tol
                || ACIS_SIDE (e->c) * side < 0.0))
          {
            api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                           "A revolved circle touches the revolve axis");
            return NULL;
          }
      }
  up = acis_mul_v (prof->n, side > 0.0 ? 1.0 : -1.0);
  if (acis_profile_orient (dwg, prof, up) < 0)
    return NULL;
  full = angle > 2.0 * M_PI - 1e-9;

  pe = (Acis_Pedge *)calloc (ne, sizeof (Acis_Pedge));
  v0 = (int *)calloc (ne, sizeof (int));
  v1 = (int *)calloc (ne, sizeof (int));
  e0 = (int *)calloc (ne, sizeof (int));
  e1 = (int *)calloc (ne, sizeof (int));
  arc = (int *)calloc (ne, sizeof (int));
  onax = (char *)calloc (ne, 1);
  axe = (char *)calloc (ne, 1);
  if (!pe || !v0 || !v1 || !e0 || !e1 || !arc || !onax || !axe)
    goto done;
  g = 0;
  for (l = 0; l < prof->num; l++)
    for (i = 0; i < prof->loops[l].num; i++, g++)
      {
        pe[g] = prof->loops[l].e[i];
        onax[g] = ACIS_DIST_AXIS (pe[g].p0) < tol;
        v0[g] = v1[g] = e0[g] = e1[g] = arc[g] = -1;
      }
#define ACIS_LOOP_FOR                                                         \
  for (l = 0, g = 0; l < prof->num; g += prof->loops[l].num, l++)
#define ACIS_NEXT(i) (g + ((i) + 1) % prof->loops[l].num)
  ACIS_LOOP_FOR
  {
    for (i = 0; i < prof->loops[l].num; i++)
      axe[g + i] = !pe[g + i].ell && onax[g + i] && onax[ACIS_NEXT (i)];
  }

  memset (&b, 0, sizeof (b));
  body = acis_reserve (&b.sat);
  lump = acis_reserve (&b.sat);
  shell = acis_reserve (&b.sat);
  // the vertices, profile edges and arcs
  for (g = 0; g < ne; g++)
    {
      const dwg_point_3d f = acis_add_v (
          a, acis_mul_v (ax, acis_dot_v (acis_sub_v (pe[g].p0, a), ax)));
      if (full && (pe[g].closed || onax[g]))
        continue; // no arc, maybe an apex vertex later
      v0[g] = acis_bvertex (&b, pe[g].p0);
      if (full)
        v1[g] = v0[g];
      else
        v1[g] = onax[g] ? v0[g]
                        : acis_bvertex (&b, acis_rotate_v (pe[g].p0, a, ax,
                                                           angle, 1));
      if (!onax[g])
        arc[g] = acis_bedge (&b, v0[g], v1[g],
                             acis_ellipse (&b.sat, f, ax,
                                           acis_sub_v (pe[g].p0, f), 1.0),
                             1);
    }
  if (!full)
    ACIS_LOOP_FOR
    {
      for (i = 0; i < prof->loops[l].num; i++)
        {
          Acis_Pedge r = pe[g + i];
          e0[g + i] = acis_bedge (&b, v0[g + i], v0[ACIS_NEXT (i)],
                                  acis_pedge_curve (&b.sat, &r),
                                  r.ell ? r.fwd : 1);
          if (axe[g + i])
            {
              e1[g + i] = e0[g + i];
              continue;
            }
          r.p0 = acis_rotate_v (r.p0, a, ax, angle, 1);
          r.p1 = acis_rotate_v (r.p1, a, ax, angle, 1);
          r.c = acis_rotate_v (r.c, a, ax, angle, 1);
          r.n = acis_rotate_v (r.n, a, ax, angle, 0);
          r.m = acis_rotate_v (r.m, a, ax, angle, 0);
          e1[g + i] = acis_bedge (&b, v1[g + i], v1[ACIS_NEXT (i)],
                                  acis_pedge_curve (&b.sat, &r),
                                  r.ell ? r.fwd : 1);
        }
    }
  // the faces of revolution
  ACIS_LOOP_FOR
  {
    for (i = 0; i < prof->loops[l].num && ok; i++)
      {
        const unsigned gi = g + i, gn = ACIS_NEXT (i);
        int fwd, apex0, apex1, surface;
        if (axe[gi])
          continue;
        surface = acis_revolve_surface (&b.sat, &pe[gi], a, ax, up, tol, &fwd,
                                        &apex0, &apex1);
        acis_bface (&b, surface, fwd);
        if (!full)
          {
            acis_bloop (&b);
            acis_bcoedge (&b, e0[gi], 1);
            if (!onax[gn])
              acis_bcoedge (&b, arc[gn], 1);
            acis_bcoedge (&b, e1[gi], 0);
            if (!onax[gi])
              acis_bcoedge (&b, arc[gi], 0);
          }
        else if (!pe[gi].closed)
          {
            if (!onax[gn])
              {
                acis_bloop (&b);
                acis_bcoedge (&b, arc[gn], 1);
              }
            else if (apex1)
              {
                const int v = acis_bvertex (&b, pe[gn].p0);
                acis_bloop (&b);
                acis_bcoedge (&b, acis_bedge (&b, v, v, -1, 1), 0);
              }
            if (!onax[gi])
              {
                acis_bloop (&b);
                acis_bcoedge (&b, arc[gi], 0);
              }
            else if (apex0)
              {
                const int v = acis_bvertex (&b, pe[gi].p0);
                acis_bloop (&b);
                acis_bcoedge (&b, acis_bedge (&b, v, v, -1, 1), 0);
              }
          }
      }
  }
  if (!full)
    {
      // the start and end caps
      acis_bface (&b,
                  acis_plane (&b.sat, pe[0].p0, acis_mul_v (up, -1.0)), 1);
      ACIS_LOOP_FOR
      {
        acis_bloop (&b);
        for (i = prof->loops[l].num; i > 0; i--)
          acis_bcoedge (&b, e0[g + i - 1], 0);
      }
      acis_bface (&b,
                  acis_plane (&b.sat,
                              acis_rotate_v (pe[0].p0, a, ax, angle, 1),
                              acis_rotate_v (up, a, ax, angle, 0)),
                  1);
      ACIS_LOOP_FOR
      {
        acis_bloop (&b);
        for (i = 0; i < prof->loops[l].num; i++)
          acis_bcoedge (&b, e1[g + i], 1);
      }
    }
#undef ACIS_LOOP_FOR
#undef ACIS_NEXT
#undef ACIS_DIST_AXIS
#undef ACIS_SIDE
  if (!ok)
    b.sat.error = 1;
  sat = acis_brep_finish (&b, body, lump, shell, -1);
done:
  free (pe);
  free (v0);
  free (v1);
  free (e0);
  free (e1);
  free (arc);
  free (onax);
  free (axe);
  return sat;
}

/* The SAB of an ACIS entity for the r2013+ AcDs section: its SAB, or its SAT
   v1 converted into the malloced *owned, without changing the entity.
   Returns 1 if there is one. */
EXPORT int
dwg_obj_acds_sab (const Dwg_Object *restrict obj,
                  const unsigned char **restrict data,
                  BITCODE_BL *restrict size, unsigned char **restrict owned)
{
  const Dwg_Entity__3DSOLID *sol;
  *owned = NULL;
  if (dwg_obj_get_sab (obj, data, size))
    return 1;
  if (!obj || obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity
      || !dwg_obj_is_3dsolid (obj))
    return 0;
  sol = obj->tio.entity->tio._3DSOLID;
  if (!sol || sol->acis_empty || sol->version != 1 || !sol->acis_data
      || dwg_convert_SAT_to_SAB ((const char *)sol->acis_data, owned, size))
    return 0;
  *data = *owned;
  return 1;
}

/* The SAT text of a REGION, converted from a SAB. */
static char *
acis_region_sat (Dwg_Data *restrict dwg,
                 const Dwg_Entity_REGION *restrict region)
{
  if (region->acis_empty || !region->acis_data)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Empty profile REGION");
      return NULL;
    }
  if (region->version == 1)
    return strdup ((const char *)region->acis_data);
#ifndef DISABLE_DXF
  if (dwg_sab_magic_len (region->acis_data, region->sab_size, NULL))
    {
      Dwg_Entity_3DSOLID tmp;
      char *sat = NULL;
      memset (&tmp, 0, sizeof (tmp));
      tmp.parent = region->parent;
      tmp.version = 2;
      tmp.acis_data = region->acis_data;
      tmp.sab_size = region->sab_size;
      if (!dwg_convert_SAB_to_SAT1 (&tmp) && tmp.encr_sat_data
          && tmp.block_size)
        {
          size_t len = 0;
          BITCODE_BL i;
          for (i = 0; i < tmp.num_blocks; i++)
            len += tmp.block_size[i];
          sat = (char *)calloc (len + 1, 1);
          len = 0;
          for (i = 0; sat && i < tmp.num_blocks; i++)
            if (tmp.encr_sat_data[i])
              {
                memcpy (&sat[len], tmp.encr_sat_data[i], tmp.block_size[i]);
                len += tmp.block_size[i];
              }
        }
      if (tmp.encr_sat_data)
        {
          BITCODE_BL i;
          for (i = 0; i <= tmp.num_blocks; i++)
            free (tmp.encr_sat_data[i]);
          free (tmp.encr_sat_data);
        }
      free (tmp.block_size);
      if (sat)
        return sat;
    }
#endif
  api_add_error (dwg, DWG_ERR_NOTYETSUPPORTED,
                 "Unsupported profile REGION ACIS data");
  return NULL;
}

static const Dwg_Entity_REGION *
acis_profile_region (Dwg_Data *restrict dwg,
                     const Dwg_Object *restrict profile)
{
  if (!profile || profile->supertype != DWG_SUPERTYPE_ENTITY
      || profile->fixedtype != DWG_TYPE_REGION || !profile->tio.entity
      || !profile->tio.entity->tio.REGION)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "The profile must be a REGION");
      return NULL;
    }
  return profile->tio.entity->tio.REGION;
}

/* The 3DSOLID entity of a generated SAT, with its wireframe */
static Dwg_Entity_3DSOLID *
acis_add_solid (Dwg_Object_BLOCK_HEADER *restrict blkhdr, char *sat)
{
  Dwg_Entity_3DSOLID *solid;
  if (!sat)
    return NULL;
  solid = dwg_add_3DSOLID (blkhdr, sat);
  free (sat);
  if (!solid)
    return NULL;
  solid->acis_empty_bit = 1;
  return solid;
}

/* The 3DSOLID with the ACSH_CONE_CLASS or ACSH_CYLINDER_CLASS history of an
   elliptical cone, frustum or cylinder. */
static Dwg_Entity_3DSOLID *
dwg_add_cone_solid (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                    const dwg_point_3d *restrict origin_pt,
                    const dwg_point_3d *restrict normal, const double height,
                    const double major_radius, const double minor_radius,
                    const double top_major, const double x_radius,
                    const int is_cylinder)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (!dwg)
      return NULL;
    REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
    REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
    if (is_cylinder)
      {
        REQUIRE_CLASS ("ACSH_CYLINDER_CLASS");
      }
    else
      {
        REQUIRE_CLASS ("ACSH_CONE_CLASS");
      }
  }
  {
    const dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    Dwg_Entity_3DSOLID *solid = acis_add_solid (
        blkhdr, acis_cone_sat (dwg, origin_pt, height, major_radius,
                               minor_radius, top_major));
    if (!solid)
      return NULL;
    // solid only needed for the dwg
    if (is_cylinder)
      {
        Dwg_Object_ACSH_CYLINDER_CLASS *_obj = dwg_add_ACSH_CYLINDER_CLASS (
            (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
            normal ? normal : &defnormal, height, major_radius, minor_radius,
            x_radius);
        if (_obj)
          ACSH_init_evalgraph (dwg, _obj, solid);
      }
    else
      {
        Dwg_Object_ACSH_CONE_CLASS *_obj = dwg_add_ACSH_CONE_CLASS (
            (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
            normal ? normal : &defnormal, height, major_radius, minor_radius,
            x_radius);
        if (_obj)
          ACSH_init_evalgraph (dwg, _obj, solid);
      }
    return solid;
  }
}

EXPORT Dwg_Object_ACSH_CONE_CLASS *
dwg_add_ACSH_CONE_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                         const dwg_point_3d *restrict origin_pt,
                         const dwg_point_3d *restrict normal,
                         const double height, const double major_radius,
                         const double minor_radius, const double x_radius)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_CONE_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->height = height;
    _obj->major_radius = major_radius;
    _obj->minor_radius = minor_radius;
    _obj->x_radius = x_radius;
    return _obj;
  }
}

// VBA: AddCone (Center, BaseRadius, Height). x_radius is the top radius.
EXPORT Dwg_Entity_3DSOLID *
dwg_add_CONE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
              const dwg_point_3d *restrict origin_pt,
              const dwg_point_3d *restrict normal, const double height,
              const double major_radius, const double minor_radius,
              const double x_radius)
{
  return dwg_add_cone_solid (blkhdr, origin_pt, normal, height, major_radius,
                             minor_radius, x_radius, x_radius, 0);
}

EXPORT Dwg_Object_ACSH_CYLINDER_CLASS *
dwg_add_ACSH_CYLINDER_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                             const dwg_point_3d *restrict origin_pt,
                             const dwg_point_3d *restrict normal,
                             const double height, const double major_radius,
                             const double minor_radius, const double x_radius)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_CYLINDER_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->height = height;
    _obj->major_radius = major_radius;
    _obj->minor_radius = minor_radius;
    _obj->x_radius = x_radius;
    return _obj;
  }
}

// VBA: AddCylinder (Center, Radius, Height)
EXPORT Dwg_Entity_3DSOLID *
dwg_add_CYLINDER (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                  const dwg_point_3d *restrict origin_pt,
                  const dwg_point_3d *restrict normal, const double height,
                  const double major_radius, const double minor_radius,
                  const double x_radius)
{
  return dwg_add_cone_solid (blkhdr, origin_pt, normal, height, major_radius,
                             minor_radius, major_radius, x_radius, 1);
}

EXPORT Dwg_Object_ACSH_PYRAMID_CLASS *
dwg_add_ACSH_PYRAMID_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                            const dwg_point_3d *restrict origin_pt,
                            const dwg_point_3d *restrict normal,
                            const double height, const int sides,
                            const double radius, const double topradius)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_PYRAMID_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->height = height;
    _obj->sides = sides;
    _obj->radius = radius;
    _obj->topradius = topradius;
    return _obj;
  }
}

/* The radius and topradius of the base and top polygons are inscribed, the
   first edge is centered on the X axis. A topradius 0 has an apex. */
EXPORT Dwg_Entity_3DSOLID *
dwg_add_PYRAMID (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const dwg_point_3d *restrict origin_pt,
                 const dwg_point_3d *restrict normal, const double height,
                 const int sides, const double radius, const double topradius)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
        REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
        REQUIRE_CLASS ("ACSH_PYRAMID_CLASS");
      }
    else
      return NULL;
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_PYRAMID_CLASS *_obj;
    const dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    dwg_point_3d *bot, *top;
    const dwg_point_3d apex
        = acis_v (origin_pt->x, origin_pt->y, origin_pt->z + height / 2.0);
    char *sat;
    int i;
    ADD_CHECK_3DPOINT (origin_pt);
    if (sides < 3 || sides > 32 || !(height > 0.0) || !(radius > 0.0)
        || !(topradius >= 0.0))
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "%s: Invalid dimensions",
                       __FUNCTION__);
        return NULL;
      }
    bot = (dwg_point_3d *)calloc (2 * sides, sizeof (dwg_point_3d));
    if (!bot)
      return NULL;
    top = &bot[sides];
    for (i = 0; i < sides; i++)
      {
        // the circumradius of the inscribed radius
        const double a = M_PI / sides + 2.0 * M_PI * i / sides;
        const double f = 1.0 / cos (M_PI / sides);
        bot[i] = acis_v (origin_pt->x + radius * f * cos (a),
                         origin_pt->y + radius * f * sin (a),
                         origin_pt->z - height / 2.0);
        top[i] = acis_v (origin_pt->x + topradius * f * cos (a),
                         origin_pt->y + topradius * f * sin (a), apex.z);
      }
    sat = acis_frustum_sat (bot, topradius > 0.0 ? top : NULL, apex,
                            (unsigned)sides);
    free (bot);
    solid = acis_add_solid (blkhdr, sat);
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_PYRAMID_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
        normal ? normal : &defnormal, height, sides, radius, topradius);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

EXPORT Dwg_Entity_3DSOLID *
dwg_add_ELLIPTICAL_CONE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                         const dwg_point_3d *restrict origin_pt,
                         const dwg_point_3d *restrict normal, /* maybe NULL */
                         const double major_radius, const double minor_radius,
                         const double height)
{
  return dwg_add_cone_solid (blkhdr, origin_pt, normal, height, major_radius,
                             minor_radius, 0.0, 0.0, 0);
}

EXPORT Dwg_Entity_3DSOLID *
dwg_add_ELLIPTICAL_CYLINDER (
    Dwg_Object_BLOCK_HEADER *restrict blkhdr,
    const dwg_point_3d *restrict origin_pt,
    const dwg_point_3d *restrict normal, /* maybe NULL */
    const double major_radius, const double minor_radius, const double height)
{
  return dwg_add_cone_solid (blkhdr, origin_pt, normal, height, major_radius,
                             minor_radius, major_radius, major_radius, 1);
}

/* The bits of an ACSH sweep path or revolve profile curve, padded to bytes,
   size in bits. Frees the chain. */
static BITCODE_TF
acsh_curve_bits (Bit_Chain *dat, BITCODE_BL *sizep)
{
  const size_t bytes = dat->byte + (dat->bit ? 1 : 0);
  BITCODE_TF data = (BITCODE_TF)calloc (bytes ? bytes : 1, 1);
  if (data && dat->chain && bytes)
    {
      memcpy (data, dat->chain, bytes);
      if (dat->bit)
        data[bytes - 1] &= (unsigned char)(0xff << (8 - dat->bit));
    }
  *sizep = data ? (BITCODE_BL)(bytes * 8) : 0;
  bit_chain_free (dat);
  return data;
}

/* The fields of a LWPOLYLINE as curve of an ACSH sweep or revolve (as in
   DWG r14, with all points as RD). */
static void
acsh_lwpline_bits (Bit_Chain *dat, const BITCODE_BS flag,
                   const double elevation, const dwg_point_3d extrusion,
                   const unsigned num_points, const dwg_point_2d *pts,
                   const double *bulges)
{
  unsigned i;
  bit_write_BS (dat, flag);
  if (flag & 8)
    bit_write_BD (dat, elevation);
  if (flag & 1)
    {
      bit_write_BD (dat, extrusion.x);
      bit_write_BD (dat, extrusion.y);
      bit_write_BD (dat, extrusion.z);
    }
  bit_write_BL (dat, num_points);
  if (flag & 16)
    bit_write_BL (dat, num_points);
  for (i = 0; i < num_points; i++)
    {
      bit_write_RD (dat, pts[i].x);
      bit_write_RD (dat, pts[i].y);
    }
  if (flag & 16)
    for (i = 0; i < num_points; i++)
      bit_write_BD (dat, bulges[i]);
}

/* The outer loop of a profile as LWPOLYLINE curve, of lines and arcs */
static BITCODE_TF
acsh_profile_bits (const Acis_Profile *prof, const int outer,
                   BITCODE_BL *sizep)
{
  const Acis_Ploop *loop = &prof->loops[outer];
  const unsigned n = loop->num == 1 ? 2 : loop->num;
  dwg_point_3d ax, ay, az;
  dwg_point_2d *pts = (dwg_point_2d *)calloc (n, sizeof (dwg_point_2d));
  double *bulges = (double *)calloc (n, sizeof (double));
  Bit_Chain dat = { 0 };
  BITCODE_BS flag = 512; // closed
  double elevation;
  unsigned i;
  BITCODE_TF data = NULL;

  *sizep = 0;
  if (!pts || !bulges)
    goto done;
  acis_ocs_axes (prof->n, &ax, &ay, &az);
  elevation = acis_dot_v (loop->e[0].p0, az);
  for (i = 0; i < loop->num; i++)
    {
      const Acis_Pedge *e = &loop->e[i];
      pts[i].x = acis_dot_v (e->p0, ax);
      pts[i].y = acis_dot_v (e->p0, ay);
      if (e->ell)
        {
          double u0, u1, sweep;
          if (fabs (e->ratio - 1.0) > 1e-9)
            goto done; // no ellipses
          acis_ell_range (e, &u0, &u1);
          sweep = (u1 - u0) * (acis_dot_v (e->n, az) > 0.0 ? 1.0 : -1.0);
          if (e->closed)
            {
              const dwg_point_3d q = acis_ell_point (e, (u0 + u1) / 2.0);
              pts[1].x = acis_dot_v (q, ax);
              pts[1].y = acis_dot_v (q, ay);
              bulges[0] = bulges[1] = tan (sweep / 8.0);
            }
          else
            bulges[i] = tan (sweep / 4.0);
          flag |= 16;
        }
    }
  if (elevation != 0.0)
    flag |= 8;
  if (az.x != 0.0 || az.y != 0.0 || az.z != 1.0)
    flag |= 1;
  bit_chain_alloc (&dat);
  acsh_lwpline_bits (&dat, flag, elevation, az, n, pts, bulges);
  data = acsh_curve_bits (&dat, sizep);
done:
  free (pts);
  free (bulges);
  return data;
}

/* The ACIS of the swept REGION and the default options */
static void
acsh_sweep_init (Dwg_Object_ACSH_SWEEP_CLASS *_obj, const char *sat)
{
  const size_t len = strlen (sat);
  const BITCODE_BL j = (BITCODE_BL)((len + 4095) / 4096);
  BITCODE_BL i;
  int idx = 0;
  _obj->method = DWG_TYPE_REGION;
  _obj->shsw_acis_unknown = 1;
  _obj->shsw_acis_version = 1;
  _obj->shsw_num_blocks = j;
  _obj->shsw_acis_data = (BITCODE_RC *)strdup (sat);
  _obj->shsw_block_size = (BITCODE_BL *)calloc (j + 1, sizeof (BITCODE_BL));
  _obj->shsw_encr_sat_data = (char **)calloc (j + 1, sizeof (char *));
  if (_obj->shsw_acis_data && _obj->shsw_block_size
      && _obj->shsw_encr_sat_data)
    for (i = 0; i < j; i++)
      {
        int consumed = 0;
        _obj->shsw_block_size[i]
            = (BITCODE_BL)(i + 1 < j ? 4096 : len - (size_t)i * 4096);
        _obj->shsw_encr_sat_data[i]
            = dwg_encrypt_SAT1 (_obj->shsw_block_size[i],
                                &_obj->shsw_acis_data[idx], &consumed);
        idx += consumed;
      }
  else
    _obj->shsw_acis_empty = 1;
  _obj->scale_factor = 1.0;
  _obj->sweepentity_transform = (BITCODE_BD *)calloc (16, sizeof (BITCODE_BD));
  _obj->pathentity_transform = (BITCODE_BD *)calloc (16, sizeof (BITCODE_BD));
  for (i = 0; i < 16; i += 5)
    {
      if (_obj->sweepentity_transform)
        _obj->sweepentity_transform[i] = 1.0;
      if (_obj->pathentity_transform)
        _obj->pathentity_transform[i] = 1.0;
    }
  _obj->miter_option = 1;
  _obj->is_solid = 1;
  _obj->align_start = 1;
  _obj->sweep_entity_transform_computed = 1;
}

EXPORT Dwg_Object_ACSH_EXTRUSION_CLASS *
dwg_add_ACSH_EXTRUSION_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                              const dwg_point_3d *restrict origin_pt,
                              const dwg_point_3d *restrict normal,
                              const Dwg_Entity_REGION *restrict profile,
                              const dwg_point_3d *restrict direction,
                              const double taper_angle)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  char *sat;
  if (!dwg)
    return NULL;
  sat = acis_region_sat (dwg, profile);
  if (!sat)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_EXTRUSION_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    acsh_sweep_init ((Dwg_Object_ACSH_SWEEP_CLASS *)_obj, sat);
    free (sat);
    _obj->direction.x = direction->x;
    _obj->direction.y = direction->y;
    _obj->direction.z = direction->z;
    _obj->draft_angle = taper_angle;
    return _obj;
  }
}

/* The path of a sweep: a LINE or a LWPOLYLINE */
EXPORT Dwg_Object_ACSH_SWEEP_CLASS *
dwg_add_ACSH_SWEEP_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                          const dwg_point_3d *restrict origin_pt,
                          const dwg_point_3d *restrict normal,
                          const Dwg_Entity_REGION *restrict profile,
                          const Dwg_Object_Entity *restrict path)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  Dwg_Object *pathobj = dwg_ent_to_object (path, &err);
  Bit_Chain dat = { 0 };
  BITCODE_BL path_type, path_size = 0;
  BITCODE_TF path_data;
  char *sat;
  if (!dwg || !pathobj)
    return NULL;
  bit_chain_alloc (&dat);
  if (pathobj->fixedtype == DWG_TYPE_LINE)
    {
      const Dwg_Entity_LINE *line = path->tio.LINE;
      path_type = DWG_TYPE_LINE;
      bit_write_BD (&dat, line->start.x);
      bit_write_BD (&dat, line->start.y);
      bit_write_BD (&dat, line->start.z);
      bit_write_BD (&dat, line->end.x);
      bit_write_BD (&dat, line->end.y);
      bit_write_BD (&dat, line->end.z);
      bit_write_BD (&dat, line->extrusion.x);
      bit_write_BD (&dat, line->extrusion.y);
      bit_write_BD (&dat, line->extrusion.z);
    }
  else if (pathobj->fixedtype == DWG_TYPE_LWPOLYLINE)
    {
      const Dwg_Entity_LWPOLYLINE *pl = path->tio.LWPOLYLINE;
      const dwg_point_3d ext
          = acis_v (pl->extrusion.x, pl->extrusion.y, pl->extrusion.z);
      BITCODE_BS flag = pl->flag & 512;
      path_type = 77; // the class version
      if (pl->elevation != 0.0)
        flag |= 8;
      if (ext.x != 0.0 || ext.y != 0.0 || ext.z != 1.0)
        flag |= 1;
      acsh_lwpline_bits (&dat, flag, pl->elevation, ext, pl->num_points,
                         (const dwg_point_2d *)pl->points, NULL);
    }
  else
    {
      api_add_error (dwg, DWG_ERR_NOTYETSUPPORTED, "Unsupported sweep path %s",
                     pathobj->name);
      bit_chain_free (&dat);
      return NULL;
    }
  path_data = acsh_curve_bits (&dat, &path_size);
  sat = acis_region_sat (dwg, profile);
  if (!sat || !path_data)
    {
      free (sat);
      free (path_data);
      return NULL;
    }
  {
    API_ADD_OBJECT (ACSH_SWEEP_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    acsh_sweep_init (_obj, sat);
    free (sat);
    _obj->path_entity_type = path_type;
    _obj->path_entity_size = path_size;
    _obj->path_entity = path_data;
    // the path is moved to the profile
    _obj->align_option = 3;
    _obj->path_entity_transform_computed = 1;
    return _obj;
  }
}

EXPORT Dwg_Object_ACSH_REVOLVE_CLASS *
dwg_add_ACSH_REVOLVE_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                            const dwg_point_3d *restrict origin_pt,
                            const dwg_point_3d *restrict normal,
                            const Dwg_Entity_REGION *restrict profile,
                            const dwg_point_3d *restrict axis_pt,
                            const dwg_point_3d *restrict axis_dir,
                            const double angle)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  BITCODE_TF data = NULL;
  BITCODE_BL size = 0;
  char *sat;
  if (!dwg)
    return NULL;
  sat = acis_region_sat (dwg, profile);
  if (!sat)
    return NULL;
  {
    // the outer loop of the REGION as LWPOLYLINE, if it is one
    Acis_Profile prof;
    if (!acis_profile_read (dwg, sat, &prof))
      {
        const int outer = acis_profile_orient (dwg, &prof, prof.n);
        if (outer >= 0)
          data = acsh_profile_bits (&prof, outer, &size);
        acis_profile_free (&prof);
      }
    free (sat);
  }
  {
    API_ADD_OBJECT (ACSH_REVOLVE_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->axis_pt.x = axis_pt->x;
    _obj->axis_pt.y = axis_pt->y;
    _obj->axis_pt.z = axis_pt->z;
    _obj->direction.x = axis_dir->x;
    _obj->direction.y = axis_dir->y;
    _obj->direction.z = axis_dir->z;
    _obj->revolve_angle = angle;
    _obj->solid = 1;
    if (data)
      {
        _obj->method = 77; // LWPOLYLINE
        _obj->bindata_size = size;
        _obj->bindata = data;
      }
    return _obj;
  }
}

/* VBA: AddExtrudedSolid (Profile, Height, TaperAngle) */
EXPORT Dwg_Entity_3DSOLID *
dwg_add_EXTRUDED_SOLID (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                        const Dwg_Object *restrict profile,
                        const double height, const double taper_angle)
{
  int err;
  Dwg_Data *dwg = api_blkhdr_dwg (blkhdr);
  const Dwg_Entity_REGION *region = acis_profile_region (dwg, profile);
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (!dwg || !region)
      return NULL;
    REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
    REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
    REQUIRE_CLASS ("ACSH_EXTRUSION_CLASS");
  }
  if (height == 0.0 || !isfinite (height)
      || !(fabs (taper_angle) < M_PI_2))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "%s: Invalid height or taper angle", __FUNCTION__);
      return NULL;
    }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_EXTRUSION_CLASS *_obj;
    Acis_Profile prof;
    dwg_point_3d up, offs[2], normal;
    const dwg_point_3d origin = { 0.0, 0.0, 0.0 };
    char *sat = acis_region_sat (dwg, region);
    if (!sat || acis_profile_read (dwg, sat, &prof))
      {
        free (sat);
        return NULL;
      }
    free (sat);
    normal = prof.n;
    up = acis_mul_v (prof.n, height > 0.0 ? 1.0 : -1.0);
    if (acis_profile_orient (dwg, &prof, up) < 0)
      {
        acis_profile_free (&prof);
        return NULL;
      }
    offs[0] = origin;
    offs[1] = acis_mul_v (prof.n, height);
    sat = acis_sweep_sat (&prof, up, offs, 2,
                          fabs (height) * tan (taper_angle));
    acis_profile_free (&prof);
    solid = acis_add_solid (blkhdr, sat);
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_EXTRUSION_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, &origin, &normal,
        region, &offs[1], taper_angle);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

/* The WCS points of a sweep path of straight segments */
static dwg_point_3d *
acis_path_points (Dwg_Data *restrict dwg, const Dwg_Object *restrict path,
                  unsigned *nump)
{
  dwg_point_3d *pts = NULL;
  *nump = 0;
  if (path && path->fixedtype == DWG_TYPE_LINE)
    {
      const Dwg_Entity_LINE *line = path->tio.entity->tio.LINE;
      pts = (dwg_point_3d *)calloc (2, sizeof (dwg_point_3d));
      if (!pts)
        return NULL;
      pts[0] = acis_v (line->start.x, line->start.y, line->start.z);
      pts[1] = acis_v (line->end.x, line->end.y, line->end.z);
      *nump = 2;
    }
  else if (path && path->fixedtype == DWG_TYPE_LWPOLYLINE)
    {
      const Dwg_Entity_LWPOLYLINE *pl = path->tio.entity->tio.LWPOLYLINE;
      const int closed = (pl->flag & 512) && pl->num_points > 2;
      const unsigned n = pl->num_points + (closed ? 1 : 0);
      dwg_point_3d ax, ay, az, ext;
      unsigned i;
      for (i = 0; pl->bulges && i < pl->num_bulges; i++)
        if (pl->bulges[i] != 0.0)
          {
            api_add_error (dwg, DWG_ERR_NOTYETSUPPORTED,
                           "Unsupported sweep path with arcs");
            return NULL;
          }
      if (pl->num_points < 2 || !pl->points)
        {
          api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Empty sweep path");
          return NULL;
        }
      ext = acis_v (pl->extrusion.x, pl->extrusion.y, pl->extrusion.z);
      if (!(acis_len_v (ext) > 0.0))
        ext = acis_v (0.0, 0.0, 1.0);
      acis_ocs_axes (ext, &ax, &ay, &az);
      pts = (dwg_point_3d *)calloc (n, sizeof (dwg_point_3d));
      if (!pts)
        return NULL;
      for (i = 0; i < n; i++)
        {
          const BITCODE_2RD *p = &pl->points[i % pl->num_points];
          pts[i] = acis_add_v (
              acis_add_v (acis_mul_v (ax, p->x), acis_mul_v (ay, p->y)),
              acis_mul_v (az, pl->elevation));
        }
      *nump = n;
    }
  else
    api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                   "Unsupported sweep path %s, only LINE and LWPOLYLINE",
                   path ? path->name : "");
  return pts;
}

/* VBA: AddExtrudedSolidAlongPath (Profile, Path)
   The profile is moved along the path, which may not be parallel to the
   profile plane. */
EXPORT Dwg_Entity_3DSOLID *
dwg_add_EXTRUDED_PATH (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                       const Dwg_Object *restrict profile,
                       const Dwg_Object *restrict path)
{
  int err;
  Dwg_Data *dwg = api_blkhdr_dwg (blkhdr);
  const Dwg_Entity_REGION *region = acis_profile_region (dwg, profile);
  const Dwg_Object_Entity *pathent = path->tio.entity;
  unsigned num_pts;
  dwg_point_3d *pts = acis_path_points (dwg, path, &num_pts);
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (!dwg || !region || !pts)
      {
        free (pts);
        return NULL;
      }
    REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
    REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
    REQUIRE_CLASS ("ACSH_SWEEP_CLASS");
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_SWEEP_CLASS *_obj;
    Acis_Profile prof;
    dwg_point_3d up, normal, center;
    dwg_point_3d *offs;
    const dwg_point_3d origin = { 0.0, 0.0, 0.0 };
    double side = 0.0;
    unsigned k;
    char *sat = acis_region_sat (dwg, region);
    if (!sat || acis_profile_read (dwg, sat, &prof))
      {
        free (sat);
        free (pts);
        return NULL;
      }
    free (sat);
    sat = NULL;
    normal = prof.n;
    offs = (dwg_point_3d *)calloc (num_pts, sizeof (dwg_point_3d));
    for (k = 0; offs && k < num_pts; k++)
      {
        offs[k] = acis_sub_v (pts[k], pts[0]);
        if (k)
          {
            const dwg_point_3d d = acis_sub_v (pts[k], pts[k - 1]);
            const double s = acis_dot_v (d, prof.n);
            if (!(fabs (s) > 1e-9 * acis_len_v (d)) || s * side < 0.0)
              {
                api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                               "The sweep path must not be parallel to the "
                               "profile plane, nor turn back");
                side = 0.0;
                break;
              }
            side = s;
          }
      }
    free (pts);
    up = acis_mul_v (prof.n, side > 0.0 ? 1.0 : -1.0);
    if (offs && side != 0.0 && acis_profile_orient (dwg, &prof, up) >= 0)
      sat = acis_sweep_sat (&prof, up, offs, num_pts, 0.0);
    acis_profile_free (&prof);
    free (offs);
    solid = acis_add_solid (blkhdr, sat);
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_SWEEP_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, &origin, &normal,
        region, pathent);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

/* VBA: AddRevolvedSolid (Profile, AxisPoint, AxisDir, Angle)
   The axis must be in the profile plane, the profile on one side of it,
   with straight edges and circles. */
EXPORT Dwg_Entity_3DSOLID *
dwg_add_REVOLVED_SOLID (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                        const Dwg_Object *restrict profile,
                        const dwg_point_3d *restrict axis_pt,
                        const dwg_point_3d *restrict axis_dir,
                        const double angle)
{
  int err;
  Dwg_Data *dwg = api_blkhdr_dwg (blkhdr);
  const Dwg_Entity_REGION *region = acis_profile_region (dwg, profile);
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (!dwg || !region)
      return NULL;
    REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
    REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
    REQUIRE_CLASS ("ACSH_REVOLVE_CLASS");
  }
  if (angle == 0.0 || !(fabs (angle) <= 2.0 * M_PI + 1e-9)
      || !(acis_len_v (*axis_dir) > 0.0))
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "%s: Invalid axis or angle", __FUNCTION__);
      return NULL;
    }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_REVOLVE_CLASS *_obj;
    Acis_Profile prof;
    dwg_point_3d normal;
    const dwg_point_3d origin = { 0.0, 0.0, 0.0 };
    const dwg_point_3d ax
        = acis_mul_v (acis_unit_v (*axis_dir), angle > 0.0 ? 1.0 : -1.0);
    const double ang = fabs (angle) > 2.0 * M_PI ? 2.0 * M_PI : fabs (angle);
    char *sat = acis_region_sat (dwg, region);
    if (!sat || acis_profile_read (dwg, sat, &prof))
      {
        free (sat);
        return NULL;
      }
    free (sat);
    normal = prof.n;
    sat = acis_revolve_sat (dwg, &prof, *axis_pt, ax, ang);
    acis_profile_free (&prof);
    solid = acis_add_solid (blkhdr, sat);
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_REVOLVE_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, &origin, &normal,
        region, axis_pt, axis_dir, angle);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

// ACSH_FILLET_CLASS
// ACSH_LOFT_CLASS

EXPORT Dwg_Object_ACSH_SPHERE_CLASS *
dwg_add_ACSH_SPHERE_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                           const dwg_point_3d *restrict origin_pt,
                           const dwg_point_3d *restrict normal,
                           const double radius)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_SPHERE_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->radius = radius;
    return _obj;
  }
}

EXPORT Dwg_Entity_3DSOLID *
dwg_add_SPHERE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const dwg_point_3d *restrict origin_pt,
                const dwg_point_3d *restrict normal, const double radius)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
        REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
        REQUIRE_CLASS ("ACSH_SPHERE_CLASS");
      }
    else
      return NULL;
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_SPHERE_CLASS *_obj;
    const dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    ADD_CHECK_3DPOINT (origin_pt);
    solid = acis_add_solid (blkhdr, acis_sphere_sat (dwg, *origin_pt, radius));
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_SPHERE_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
        normal ? normal : &defnormal, radius);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

EXPORT Dwg_Object_ACSH_TORUS_CLASS *
dwg_add_ACSH_TORUS_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                          const dwg_point_3d *restrict origin_pt,
                          const dwg_point_3d *restrict normal,
                          const double major_radius, const double minor_radius)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_TORUS_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->major_radius = major_radius;
    _obj->minor_radius = minor_radius;
    return _obj;
  }
}

EXPORT Dwg_Entity_3DSOLID *
dwg_add_TORUS (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict origin_pt,
               const dwg_point_3d *restrict normal, const double major_radius,
               const double minor_radius)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
        REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
        REQUIRE_CLASS ("ACSH_TORUS_CLASS");
      }
    else
      return NULL;
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_TORUS_CLASS *_obj;
    const dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    ADD_CHECK_3DPOINT (origin_pt);
    solid = acis_add_solid (
        blkhdr, acis_torus_sat (dwg, *origin_pt, major_radius, minor_radius));
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_TORUS_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
        normal ? normal : &defnormal, major_radius, minor_radius);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

EXPORT Dwg_Object_ACSH_WEDGE_CLASS *
dwg_add_ACSH_WEDGE_CLASS (Dwg_Object_EVALUATION_GRAPH *restrict evalgraph,
                          const dwg_point_3d *restrict origin_pt,
                          const dwg_point_3d *restrict normal,
                          const double length, const double width,
                          const double height)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (evalgraph, &err);
  Dwg_Data *dwg = hdr ? hdr->parent : NULL;
  if (!dwg)
    return NULL;
  {
    API_ADD_OBJECT (ACSH_WEDGE_CLASS);
    dwg_init_ACSH_CLASS (dwg, obj, _obj, evalgraph, origin_pt, normal);
    _obj->length = length;
    _obj->width = width;
    _obj->height = height;
    return _obj;
  }
}

/* The sloped face rises from the bottom at -X to the top at +X */
EXPORT Dwg_Entity_3DSOLID *
dwg_add_WEDGE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict origin_pt,
               const dwg_point_3d *restrict normal, const double length,
               const double width, const double height)
{
  int err;
  Dwg_Data *dwg;
  {
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("ACAD_EVALUATION_GRAPH");
        REQUIRE_CLASS ("ACSH_HISTORY_CLASS");
        REQUIRE_CLASS ("ACSH_WEDGE_CLASS");
      }
    else
      return NULL;
  }
  {
    Dwg_Entity_3DSOLID *solid;
    Dwg_Object_ACSH_WEDGE_CLASS *_obj;
    const dwg_point_3d defnormal = { 0.0, 0.0, 1.0 };
    // the triangle in XZ around the center, extruded along Y
    const double sx[3] = { -1.0, 1.0, 1.0 };
    const double sz[3] = { -1.0, -1.0, 1.0 };
    dwg_point_3d bot[3], top[3];
    int i;
    ADD_CHECK_3DPOINT (origin_pt);
    if (!(length > 0.0) || !(width > 0.0) || !(height > 0.0))
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "%s: Invalid dimensions",
                       __FUNCTION__);
        return NULL;
      }
    for (i = 0; i < 3; i++)
      {
        bot[i] = acis_v (origin_pt->x + sx[i] * length / 2.0,
                         origin_pt->y - width / 2.0,
                         origin_pt->z + sz[i] * height / 2.0);
        top[i] = bot[i];
        top[i].y += width;
      }
    solid = acis_add_solid (blkhdr,
                            acis_frustum_sat (bot, top, *origin_pt, 3));
    if (!solid)
      return NULL;
    _obj = dwg_add_ACSH_WEDGE_CLASS (
        (Dwg_Object_EVALUATION_GRAPH *)(void *)solid, origin_pt,
        normal ? normal : &defnormal, length, width, height);
    if (_obj)
      ACSH_init_evalgraph (dwg, _obj, solid);
    return solid;
  }
}

// ALDIMOBJECTCONTEXTDATA
// ALIGNMENTPARAMETERENTITY
// ANGDIMOBJECTCONTEXTDATA
// ANNOTSCALEOBJECTCONTEXTDATA
// ARCALIGNEDTEXT
// ASSOC2DCONSTRAINTGROUP
// ASSOC3POINTANGULARDIMACTIONBODY
// ASSOCACTION
// ASSOCACTIONPARAM
// ASSOCALIGNEDDIMACTIONBODY
// ASSOCARRAYACTIONBODY
// ASSOCARRAYMODIFYACTIONBODY
// ASSOCARRAYMODIFYPARAMETERS
// ASSOCARRAYPATHPARAMETERS
// ASSOCARRAYPOLARPARAMETERS
// ASSOCARRAYRECTANGULARPARAMETERS
// ASSOCASMBODYACTIONPARAM
// ASSOCBLENDSURFACEACTIONBODY
// ASSOCCOMPOUNDACTIONPARAM
// ASSOCDEPENDENCY
// ASSOCDIMDEPENDENCYBODY
// ASSOCEDGEACTIONPARAM
// ASSOCEDGECHAMFERACTIONBODY
// ASSOCEDGEFILLETACTIONBODY
// ASSOCEXTENDSURFACEACTIONBODY
// ASSOCEXTRUDEDSURFACEACTIONBODY
// ASSOCFACEACTIONPARAM
// ASSOCFILLETSURFACEACTIONBODY
// ASSOCGEOMDEPENDENCY
// ASSOCLOFTEDSURFACEACTIONBODY
// ASSOCMLEADERACTIONBODY
// ASSOCNETWORK
// ASSOCNETWORKSURFACEACTIONBODY
// ASSOCOBJECTACTIONPARAM
// ASSOCOFFSETSURFACEACTIONBODY
// ASSOCORDINATEDIMACTIONBODY
// ASSOCOSNAPPOINTREFACTIONPARAM
// ASSOCPATCHSURFACEACTIONBODY
// ASSOCPATHACTIONPARAM
// ASSOCPERSSUBENTMANAGER
// ASSOCPLANESURFACEACTIONBODY
// ASSOCPOINTREFACTIONPARAM
// ASSOCRESTOREENTITYSTATEACTIONBODY
// ASSOCREVOLVEDSURFACEACTIONBODY
// ASSOCROTATEDDIMACTIONBODY
// ASSOCSWEPTSURFACEACTIONBODY
// ASSOCTRIMSURFACEACTIONBODY
// ASSOCVALUEDEPENDENCY
// ASSOCVARIABLE
// ASSOCVERTEXACTIONPARAM
// BACKGROUND
// BASEPOINTPARAMETERENTITY
// BLKREFOBJECTCONTEXTDATA
// BLOCKALIGNEDCONSTRAINTPARAMETER
// BLOCKALIGNMENTGRIP
// BLOCKALIGNMENTPARAMETER
// BLOCKANGULARCONSTRAINTPARAMETER
// BLOCKARRAYACTION
// BLOCKBASEPOINTPARAMETER
// BLOCKDIAMETRICCONSTRAINTPARAMETER
// BLOCKFLIPACTION
// BLOCKFLIPGRIP
// BLOCKFLIPPARAMETER
// BLOCKGRIPLOCATIONCOMPONENT
// BLOCKHORIZONTALCONSTRAINTPARAMETER
// BLOCKLINEARCONSTRAINTPARAMETER
// BLOCKLINEARGRIP
// BLOCKLINEARPARAMETER
// BLOCKLOOKUPACTION
// BLOCKLOOKUPGRIP
// BLOCKLOOKUPPARAMETER
// BLOCKMOVEACTION
// BLOCKPARAMDEPENDENCYBODY
// BLOCKPOINTPARAMETER
// BLOCKPOLARGRIP
// BLOCKPOLARPARAMETER
// BLOCKPOLARSTRETCHACTION
// BLOCKPROPERTIESTABLE
// BLOCKPROPERTIESTABLEGRIP
// BLOCKRADIALCONSTRAINTPARAMETER
// BLOCKREPRESENTATION
// BLOCKROTATEACTION
// BLOCKROTATIONGRIP
// BLOCKROTATIONPARAMETER
// BLOCKSCALEACTION
// BLOCKSTRETCHACTION
// BLOCKUSERPARAMETER
// BLOCKVERTICALCONSTRAINTPARAMETER
// BLOCKVISIBILITYGRIP
// BLOCKVISIBILITYPARAMETER
// BLOCKXYGRIP
// BLOCKXYPARAMETER
// CELLSTYLEMAP
// CONTEXTDATAMANAGER
// CSACDOCUMENTOPTIONS
// CURVEPATH
// DATALINK
// DATATABLE
// DBCOLOR
// DETAILVIEWSTYLE
// DICTIONARYVAR
// DIMASSOC
// DMDIMOBJECTCONTEXTDATA
// DYNAMICBLOCKPROXYNODE
// DYNAMICBLOCKPURGEPREVENTER
// EXTRUDEDSURFACE
// FCFOBJECTCONTEXTDATA
// FIELD
// FIELDLIST
// FLIPPARAMETERENTITY
// GEOMAPIMAGE
// GEOPOSITIONMARKER

/* ObjectARX: AcDbHelix::setAxisPoint (axisPoint), setStartPoint (startPoint),
     setBaseRadius (baseRadius), setTopRadius (topRadius), setTurns (turns),
     setTurnHeight (turnHeight), setTwist (bCCW), setConstrain (constrain),
     createHelix ()
   VBA: IAcadHelix Position, BaseRadius, TopRadius, Turns, TurnHeight,
     Twist, Constrain
   The axis is the Z axis through axis_base_pt. The start point is projected
   to its base plane and moved to base_radius from the axis. A base_radius of
   0 keeps its distance from the axis. handedness 1: counter-clockwise, 0:
   clockwise twist. constraint_type 0: turn height, 1: turns, 2: height.
   The embedded spline is a cubic B-spline with double knots, the angle as
   parameter, with 8 segments per turn. */
EXPORT Dwg_Entity_HELIX *
dwg_add_HELIX (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict axis_base_pt,
               const dwg_point_3d *restrict start_pt, const double base_radius,
               const double top_radius, const double turns,
               const double turn_height, const int handedness,
               const int constraint_type)
{
  dwg_point_3d xdir;
  double r0, dist, total, step, dr;
  const double dz = turn_height / (2.0 * M_PI);
  const double twist = handedness ? 1.0 : -1.0;
  BITCODE_BL i, n;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr && !err ? hdr->parent : NULL;
    if (!dwg)
      return NULL;
    if (dwg->header.version < R_13b1)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                       "HELIX");
        return NULL;
      }
    ADD_CHECK_3DPOINT (axis_base_pt);
    ADD_CHECK_3DPOINT (start_pt);
    ADD_CHECK_DOUBLE (base_radius);
    ADD_CHECK_DOUBLE (top_radius);
    ADD_CHECK_DOUBLE (turn_height);
    // AutoCAD allows up to 500 turns
    if (!(turns > 0.0 && turns <= 500.0) || base_radius < 0.0
        || top_radius < 0.0 || constraint_type < 0 || constraint_type > 2)
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid HELIX: turns %f, radius %f, %f, constrain %d",
                       turns, base_radius, top_radius, constraint_type);
        return NULL;
      }
    xdir.x = start_pt->x - axis_base_pt->x;
    xdir.y = start_pt->y - axis_base_pt->y;
    xdir.z = 0.0;
    dist = sqrt ((xdir.x * xdir.x) + (xdir.y * xdir.y));
    r0 = base_radius > 0.0 ? base_radius : dist;
    if (r0 == 0.0 && top_radius == 0.0)
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid HELIX: no radius");
        return NULL;
      }
    if (dist > 0.0)
      {
        xdir.x /= dist;
        xdir.y /= dist;
      }
    else
      xdir.x = 1.0;
    REQUIRE_CLASS ("HELIX");
  }
  total = 2.0 * M_PI * turns;
  n = (BITCODE_BL)ceil (turns * 8.0);
  step = total / n;
  dr = (top_radius - r0) / total;
  {
    API_ADD_ENTITY (HELIX);
    _obj->scenario = 1;
    _obj->knotparam = 15;                    // custom
    _obj->flag = turn_height == 0.0 ? 8 : 0; // planar
    _obj->degree = 3;
    _obj->knot_tol = 1e-9;
    _obj->ctrl_tol = 1e-10;
    _obj->num_knots = (2 * n) + 6;
    _obj->num_ctrl_pts = (2 * n) + 2;
    _obj->knots = (BITCODE_BD *)malloc (_obj->num_knots * sizeof (BITCODE_BD));
    _obj->ctrl_pts = (Dwg_SPLINE_control_point *)calloc (
        _obj->num_ctrl_pts, sizeof (Dwg_SPLINE_control_point));
    if (!_obj->knots || !_obj->ctrl_pts)
      {
        api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory",
                       __FUNCTION__);
        API_UNADD_ENTITY;
        return NULL;
      }
    _obj->knots[0] = _obj->knots[1] = _obj->knots[2] = _obj->knots[3] = 0.0;
    for (i = 1; i < n; i++)
      _obj->knots[(2 * i) + 2] = _obj->knots[(2 * i) + 3] = i * step;
    for (i = (2 * n) + 2; i < _obj->num_knots; i++)
      _obj->knots[i] = total;
    /* The points P on the helix are the joints of the segments, and with the
       tangents T the inner Bezier points P -+ T*step/3 the control points. */
    for (i = 0; i <= n; i++)
      {
        const double t = i == n ? total : i * step;
        const double c = cos (twist * t);
        const double s = sin (twist * t);
        const double r = r0 + (dr * t);
        // radial and tangential direction, Y = Z x X
        const dwg_point_3d rad = { (c * xdir.x) - (s * xdir.y),
                                   (c * xdir.y) + (s * xdir.x), 0.0 };
        const dwg_point_3d tng = { -rad.y * twist, rad.x * twist, 0.0 };
        const dwg_point_3d p
            = { axis_base_pt->x + (r * rad.x), axis_base_pt->y + (r * rad.y),
                axis_base_pt->z + (dz * t) };
        const double f = step / 3.0;
        const dwg_point_3d d = { f * ((dr * rad.x) + (r * tng.x)),
                                 f * ((dr * rad.y) + (r * tng.y)), f * dz };
        Dwg_SPLINE_control_point *cp;
        if (i == 0)
          {
            cp = &_obj->ctrl_pts[0];
            cp->x = p.x;
            cp->y = p.y;
            cp->z = p.z;
          }
        else
          {
            cp = &_obj->ctrl_pts[2 * i];
            cp->x = p.x - d.x;
            cp->y = p.y - d.y;
            cp->z = p.z - d.z;
          }
        if (i == n)
          {
            cp = &_obj->ctrl_pts[(2 * n) + 1];
            cp->x = p.x;
            cp->y = p.y;
            cp->z = p.z;
          }
        else
          {
            cp = &_obj->ctrl_pts[(2 * i) + 1];
            cp->x = p.x + d.x;
            cp->y = p.y + d.y;
            cp->z = p.z + d.z;
          }
      }
    for (i = 0; i < _obj->num_ctrl_pts; i++)
      _obj->ctrl_pts[i].parent = (Dwg_Entity_SPLINE *)_obj;
    _obj->major_version = 31;
    _obj->maint_version = 8;
    _obj->axis_base_pt.x = axis_base_pt->x;
    _obj->axis_base_pt.y = axis_base_pt->y;
    _obj->axis_base_pt.z = axis_base_pt->z;
    _obj->start_pt.x = _obj->ctrl_pts[0].x;
    _obj->start_pt.y = _obj->ctrl_pts[0].y;
    _obj->start_pt.z = _obj->ctrl_pts[0].z;
    _obj->axis_vector.z = 1.0;
    _obj->radius = top_radius;
    _obj->turns = turns;
    _obj->turn_height = turn_height;
    _obj->handedness = handedness ? 1 : 0;
    _obj->constraint_type = (BITCODE_RC)constraint_type;
    return _obj;
  }
}

// IDBUFFER

// Called Raster in VBA
EXPORT Dwg_Entity_IMAGE *
dwg_add_IMAGE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const char *restrict file_path,
               const dwg_point_3d *restrict ins_pt, const double scale_factor,
               const double rotation_angle)
{
  Dwg_Object *img;
  Dwg_Entity_IMAGE *_img;
  // Dwg_Object *imgdef;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr ? hdr->parent : NULL;
    if (dwg)
      {
        REQUIRE_CLASS ("IMAGEDEF");
        REQUIRE_CLASS ("IMAGEDEF_REACTOR");
        REQUIRE_CLASS ("IMAGE");
      }
  }
  {
    API_ADD_ENTITY (IMAGE);
    img = obj;
    if (!img)
      return NULL;
    _img = _obj;
    ADD_CHECK_3DPOINT (ins_pt);
    _obj->origin.x = ins_pt->x;
    _obj->origin.y = ins_pt->y;
    _obj->origin.z = ins_pt->z;
    ADD_CHECK_DOUBLE (scale_factor);
    // TODO rotation cos()
    // ADD_CHECK_ANGLE (_obj->rotation);
    _obj->uvec.x = scale_factor;
    _obj->uvec.y = scale_factor;
    _obj->uvec.z = 1.0;
    _obj->vvec.x = scale_factor;
    _obj->vvec.y = scale_factor;
    _obj->vvec.z = 1.0;
    _obj->brightness = 0x32;
    _obj->contrast = 0x32;
  }
  // TODO normally a DICTIONARY owns an IMAGEDEF
  {
    Dwg_Data *dwg = img->parent;
    API_ADD_OBJECT (IMAGEDEF);
    // imgdef = obj;
    //_obj->class_version = 0;
    _obj->file_path = dwg_add_u8_input (dwg, file_path);
    // TODO: get pixel props from the image. is_loaded, pixel_size, ...
    // needs -lpng -ljpeg ... load dynamically?
    _img->imagedef = dwg_add_handleref (dwg, 4, obj->handle.value, img);
  }
  {
    Dwg_Data *dwg = img->parent;
    API_ADD_OBJECT (IMAGEDEF_REACTOR);
    obj->tio.object->ownerhandle
        = dwg_add_handleref (dwg, 5, img->handle.value, obj);
    _obj->class_version = 2;
    _img->imagedefreactor = dwg_add_handleref (dwg, 3, obj->handle.value, img);
  }
  return _img;
}

/* The {PDF,DGN,DWF}DEFINITION of the NOD ACAD_{PDF,DGN,DWF}DEFINITIONS
   dictionary with this filename and itemname (any itemname if NULL), or a
   new one with the itemname, or else defname. The dictionary key is
   "<basename> - <n>", as AutoCAD does. Returns its object (not moved by a
   realloc of dwg->object[]), or NULL. */
static Dwg_Object_Object *
add_underlay_definition (Dwg_Data *restrict dwg, const Dwg_Object_Type type,
                         const char *restrict filename,
                         const char *restrict itemname)
{
  const char *dictname, *defname;
  Dwg_Object_DICTIONARY *_dict = NULL;
  Dwg_Object_UNDERLAYDEFINITION *_def;
  Dwg_Object *defobj = NULL;
  BITCODE_H dictref;
  BITCODE_RLL dicthdl;
  BITCODE_BL objidx;
  char key[96], base[64];
  char *path, *ext = NULL;
  unsigned i;

  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid object %s <r2000",
                     dwg_type_name (type));
      return NULL;
    }
  switch ((int)type)
    {
    case DWG_TYPE_PDFDEFINITION:
      REQUIRE_CLASS ("PDFDEFINITION");
      dictname = "ACAD_PDFDEFINITIONS";
      defname = "1"; // the page number
      break;
    case DWG_TYPE_DGNDEFINITION:
      REQUIRE_CLASS ("DGNDEFINITION");
      dictname = "ACAD_DGNDEFINITIONS";
      defname = "Default"; // the model name
      break;
    case DWG_TYPE_DWFDEFINITION:
      REQUIRE_CLASS ("DWFDEFINITION");
      dictname = "ACAD_DWFDEFINITIONS";
      defname = "Model"; // the sheet name
      break;
    default:
      api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                     "Invalid underlay definition type %s",
                     dwg_type_name (type));
      return NULL;
    }
  dictref = dwg_find_dictionary (dwg, dictname);
  if (dictref)
    {
      Dwg_Object *dict = dwg_ref_object (dwg, dictref);
      if (dict && dict->fixedtype == DWG_TYPE_DICTIONARY)
        _dict = dict->tio.object->tio.DICTIONARY;
    }
  // re-use a definition of this file
  for (i = 0; _dict && _dict->itemhandles && i < _dict->numitems; i++)
    {
      Dwg_Object *o = dwg_ref_object (dwg, _dict->itemhandles[i]);
      if (o && o->fixedtype == type)
        {
          _def = o->tio.object->tio.PDFDEFINITION;
          if (bit_eq_T (_def->filename, filename)
              && (!itemname || bit_eq_T (_def->name, itemname)))
            return o->tio.object;
        }
    }
  // a new unique key: same basename => i++
  path = split_filepath (filename, &ext);
  snprintf (base, sizeof (base), "%s", path ? path : filename);
  free (path);
  for (i = 1;; i++)
    {
      snprintf (key, sizeof (key), "%s - %u", base, i);
      if (!dictref || !dwg_find_dicthandle (dwg, dictref, key))
        break;
    }
  switch ((int)type)
    {
    case DWG_TYPE_PDFDEFINITION:
      {
        API_ADD_OBJECT (PDFDEFINITION);
        defobj = obj;
      }
      break;
    case DWG_TYPE_DGNDEFINITION:
      {
        API_ADD_OBJECT (DGNDEFINITION);
        defobj = obj;
      }
      break;
    case DWG_TYPE_DWFDEFINITION:
      {
        API_ADD_OBJECT (DWFDEFINITION);
        defobj = obj;
      }
      break;
    default:
      return NULL;
    }
  objidx = defobj->index;
  _def = defobj->tio.object->tio.PDFDEFINITION;
  _def->filename = dwg_add_u8_input (dwg, filename);
  _def->name = dwg_add_u8_input (dwg, itemname ? itemname : defname);
  if (_dict)
    dwg_add_DICTIONARY_item (_dict, key, defobj->handle.value);
  else
    {
      // may realloc dwg->object[]
      _dict = dwg_add_DICTIONARY (dwg, dictname, key, defobj->handle.value);
      defobj = &dwg->object[objidx];
    }
  if (!_dict)
    return NULL;
  dicthdl = dwg_obj_generic_handlevalue (_dict);
  defobj->tio.object->ownerhandle
      = dwg_add_handleref (dwg, 4, dicthdl, defobj);
  add_obj_reactor (defobj->tio.object, dicthdl);
  return defobj->tio.object;
}

/* The common underlay reference fields. The definition gets the underlay as
   reactor. */
static void
underlay_init (Dwg_Data *restrict dwg, Dwg_Object *restrict obj,
               Dwg_Entity_UNDERLAY *restrict _obj,
               Dwg_Object_Object *restrict def,
               const dwg_point_3d *restrict ins_pt, const double scale_factor,
               const double rotation_angle)
{
  const BITCODE_RLL defhdl = dwg->object[def->objid].handle.value;
  _obj->definition_id = dwg_add_handleref (dwg, 5, defhdl, obj);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  _obj->extrusion.z = 1.0;
  _obj->angle = rotation_angle;
  _obj->scale.x = scale_factor;
  _obj->scale.y = scale_factor;
  _obj->scale.z = 1.0;
  _obj->flag = 2; // is_on
  _obj->contrast = 100;
  add_obj_reactor (def, obj->handle.value);
}

/* Checks the underlay arguments, normalizes the angle, and returns the
   definition, or NULL. */
static Dwg_Object_Object *
underlay_prep (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const Dwg_Object_Type deftype, const char *restrict filename,
               const dwg_point_3d *restrict ins_pt, const double scale_factor,
               double *restrict angle)
{
  int err;
  Dwg_Data *dwg;
  Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
  if (!hdr || err)
    return NULL;
  dwg = hdr->parent;
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (scale_factor);
  ADD_CHECK_ANGLE (*angle);
  if (scale_factor == 0.0)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "Invalid underlay scale_factor 0");
      return NULL;
    }
  return add_underlay_definition (dwg, deftype, filename, NULL);
}

/* ObjectARX: AcDbPdfDefinition::setSourceFileName (filename),
     setItemName (page), postPdfDefinitionToDb ().
   Searches the ACAD_PDFDEFINITIONS dictionary for filename and page,
   if not found creates a new one. r2000+ */
EXPORT Dwg_Object_PDFDEFINITION *
dwg_add_PDFDEFINITION (Dwg_Data *restrict dwg, const char *restrict filename,
                       const char *restrict page)
{
  Dwg_Object_Object *def
      = add_underlay_definition (dwg, DWG_TYPE_PDFDEFINITION, filename, page);
  return def ? def->tio.PDFDEFINITION : NULL;
}

/* ObjectARX: AcDbDgnDefinition::setSourceFileName (filename),
     setItemName (model), postDgnDefinitionToDb ().
   Searches the ACAD_DGNDEFINITIONS dictionary for filename and model,
   if not found creates a new one. r2000+ */
EXPORT Dwg_Object_DGNDEFINITION *
dwg_add_DGNDEFINITION (Dwg_Data *restrict dwg, const char *restrict filename,
                       const char *restrict model)
{
  Dwg_Object_Object *def
      = add_underlay_definition (dwg, DWG_TYPE_DGNDEFINITION, filename, model);
  return def ? def->tio.DGNDEFINITION : NULL;
}

/* ObjectARX: AcDbDwfDefinition::setSourceFileName (filename),
     setItemName (sheet), postDwfDefinitionToDb ().
   Searches the ACAD_DWFDEFINITIONS dictionary for filename and sheet,
   if not found creates a new one. r2000+ */
EXPORT Dwg_Object_DWFDEFINITION *
dwg_add_DWFDEFINITION (Dwg_Data *restrict dwg, const char *restrict filename,
                       const char *restrict sheet)
{
  Dwg_Object_Object *def
      = add_underlay_definition (dwg, DWG_TYPE_DWFDEFINITION, filename, sheet);
  return def ? def->tio.DWFDEFINITION : NULL;
}

/* Not in VBA. AttachExternalReference-like, ObjectARX:
     AcDbPdfReference::setDefinitionId, setPosition (ins_pt),
     setScaleFactors (scale_factor), setRotation (rotation_angle).
   Searches all PDFDEFINITION's for filename, if not found creates a new one
   for page 1. r2000+ */
EXPORT Dwg_Entity_PDFUNDERLAY *
dwg_add_PDFUNDERLAY (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const char *restrict filename,
                     const dwg_point_3d *restrict ins_pt,
                     const double scale_factor, const double rotation_angle)
{
  double angle = rotation_angle;
  Dwg_Object_Object *def = underlay_prep (
      blkhdr, DWG_TYPE_PDFDEFINITION, filename, ins_pt, scale_factor, &angle);
  if (!def)
    return NULL;
  {
    Dwg_Data *dwg = def->dwg;
    REQUIRE_CLASS ("PDFUNDERLAY");
  }
  {
    API_ADD_ENTITY (PDFUNDERLAY);
    underlay_init (dwg, obj, _obj, def, ins_pt, scale_factor, angle);
    return _obj;
  }
}

/* Not in VBA. AttachExternalReference-like, ObjectARX:
     AcDbDgnReference::setDefinitionId, setPosition (ins_pt),
     setScaleFactors (scale_factor), setRotation (rotation_angle).
   Searches all DGNDEFINITION's for filename, if not found creates a new one
   for the Default model. r2000+ */
EXPORT Dwg_Entity_DGNUNDERLAY *
dwg_add_DGNUNDERLAY (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const char *restrict filename,
                     const dwg_point_3d *restrict ins_pt,
                     const double scale_factor, const double rotation_angle)
{
  double angle = rotation_angle;
  Dwg_Object_Object *def = underlay_prep (
      blkhdr, DWG_TYPE_DGNDEFINITION, filename, ins_pt, scale_factor, &angle);
  if (!def)
    return NULL;
  {
    Dwg_Data *dwg = def->dwg;
    REQUIRE_CLASS ("DGNUNDERLAY");
  }
  {
    API_ADD_ENTITY (DGNUNDERLAY);
    underlay_init (dwg, obj, _obj, def, ins_pt, scale_factor, angle);
    return _obj;
  }
}

/* Not in VBA. AttachExternalReference-like, ObjectARX:
     AcDbDwfReference::setDefinitionId, setPosition (ins_pt),
     setScaleFactors (scale_factor), setRotation (rotation_angle).
   Searches all DWFDEFINITION's for filename, if not found creates a new one
   for the Model sheet. r2000+ */
EXPORT Dwg_Entity_DWFUNDERLAY *
dwg_add_DWFUNDERLAY (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const char *restrict filename,
                     const dwg_point_3d *restrict ins_pt,
                     const double scale_factor, const double rotation_angle)
{
  double angle = rotation_angle;
  Dwg_Object_Object *def = underlay_prep (
      blkhdr, DWG_TYPE_DWFDEFINITION, filename, ins_pt, scale_factor, &angle);
  if (!def)
    return NULL;
  {
    Dwg_Data *dwg = def->dwg;
    REQUIRE_CLASS ("DWFUNDERLAY");
  }
  {
    API_ADD_ENTITY (DWFUNDERLAY);
    underlay_init (dwg, obj, _obj, def, ins_pt, scale_factor, angle);
    return _obj;
  }
}

/* VBA: Block.GetExtensionDictionary.AddObject ("ACAD_SORTENTS",
     "AcDbSortentsTable")
   ObjectARX: AcDbBlockTableRecord::getSortentsTable (pSortents, kForWrite,
     true)
   Returns the ACAD_SORTENTS draw order table of the block's extension
   dictionary, creating the extension dictionary and the empty table if
   missing. r2000+ */
EXPORT Dwg_Object_SORTENTSTABLE *
dwg_add_SORTENTSTABLE (Dwg_Object_BLOCK_HEADER *restrict blkhdr)
{
  int err;
  Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
  Dwg_Data *dwg;
  Dwg_Object_Object *hdroo;
  Dwg_Object_DICTIONARY *_xdic = NULL;
  BITCODE_RLL hdrhdl, xdichdl;

  if (!hdr || err || hdr->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      api_add_error (hdr ? hdr->parent : NULL, DWG_ERR_INVALIDTYPE,
                     "dwg_add_SORTENTSTABLE: no BLOCK_HEADER");
      return NULL;
    }
  dwg = hdr->parent;
  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid object %s <r2000",
                     "SORTENTSTABLE");
      return NULL;
    }
  hdroo = hdr->tio.object;
  hdrhdl = hdr->handle.value;
  if (hdroo->xdicobjhandle && hdroo->xdicobjhandle->absolute_ref)
    {
      Dwg_Object *xdic = dwg_ref_object (dwg, hdroo->xdicobjhandle);
      if (xdic && xdic->fixedtype == DWG_TYPE_DICTIONARY)
        {
          BITCODE_H ref = dwg_find_dicthandle (dwg, hdroo->xdicobjhandle,
                                               "ACAD_SORTENTS");
          Dwg_Object *o = ref ? dwg_ref_object (dwg, ref) : NULL;
          if (o && o->fixedtype == DWG_TYPE_SORTENTSTABLE)
            return o->tio.object->tio.SORTENTSTABLE;
          _xdic = xdic->tio.object->tio.DICTIONARY;
        }
    }
  REQUIRE_CLASS ("SORTENTSTABLE");
  if (!_xdic)
    {
      Dwg_Object *xdic;
      // may realloc dwg->object[]
      _xdic = dwg_add_DICTIONARY (dwg, NULL, NULL, 0);
      xdic = _xdic ? dwg_obj_generic_to_object (_xdic, &err) : NULL;
      if (!xdic)
        return NULL;
      xdic->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, hdrhdl, xdic);
      _xdic->is_hardowner = 1;
      hdroo->xdicobjhandle
          = dwg_add_handleref (dwg, 3, xdic->handle.value, NULL);
      hdroo->is_xdic_missing = 0;
    }
  xdichdl = dwg_obj_generic_handlevalue (_xdic);
  {
    API_ADD_OBJECT (SORTENTSTABLE);
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, xdichdl, obj);
    add_obj_reactor (obj->tio.object, xdichdl);
    _obj->block_owner = dwg_add_handleref (dwg, 4, hdrhdl, NULL);
    dwg_add_DICTIONARY_item (_xdic, "ACAD_SORTENTS", obj->handle.value);
    return _obj;
  }
}

typedef struct _sortents_item
{
  BITCODE_RLL handle;
  BITCODE_RLL key;
  int moved;
} sortents_item;

static int
sortents_key_cmp (const void *a, const void *b)
{
  const sortents_item *x = (const sortents_item *)a;
  const sortents_item *y = (const sortents_item *)b;
  return x->key < y->key ? -1 : x->key > y->key ? 1 : 0;
}

static int
sortents_handle_cmp (const void *a, const void *b)
{
  const BITCODE_RLL x = *(const BITCODE_RLL *)a;
  const BITCODE_RLL y = *(const BITCODE_RLL *)b;
  return x < y ? -1 : x > y ? 1 : 0;
}

/* The draw order is by the sort handle, which is the entity handle unless
   overridden in the table. Moves the entities to the top (drawn last) or
   to the bottom (drawn first), keeping their relative order, and stores
   the new permutation of the entity handles. */
static int
sortents_move (Dwg_Object_SORTENTSTABLE *restrict table, const BITCODE_BL num,
               const Dwg_Object **entities, const int to_top)
{
  int err;
  Dwg_Object *tbl = dwg_obj_generic_to_object (table, &err);
  Dwg_Data *dwg;
  Dwg_Object *blk, *o;
  sortents_item *items;
  BITCODE_RLL *order, *keys;
  BITCODE_BL n = 0, i, j, k, num_moved = 0, num_ents = 0;

  if (!tbl || err)
    return DWG_ERR_INVALIDTYPE;
  if (!num)
    return 0;
  if (!entities)
    return DWG_ERR_INVALIDHANDLE;
  dwg = tbl->parent;
  blk = table->block_owner ? dwg_ref_object (dwg, table->block_owner) : NULL;
  if (!blk || blk->fixedtype != DWG_TYPE_BLOCK_HEADER)
    {
      LOG_ERROR ("SORTENTSTABLE: no block_owner");
      return DWG_ERR_INVALIDHANDLE;
    }
  for (o = get_first_owned_entity (blk); o; o = get_next_owned_entity (blk, o))
    n++;
  if (!n)
    return DWG_ERR_INVALIDHANDLE;
  items = (sortents_item *)calloc (n, sizeof (sortents_item));
  order = (BITCODE_RLL *)calloc (n, sizeof (BITCODE_RLL));
  keys = (BITCODE_RLL *)calloc (n, sizeof (BITCODE_RLL));
  if (!items || !order || !keys)
    {
      free (items);
      free (order);
      free (keys);
      return DWG_ERR_OUTOFMEM;
    }
  i = 0;
  for (o = get_first_owned_entity (blk); o && i < n;
       o = get_next_owned_entity (blk, o), i++)
    {
      items[i].handle = items[i].key = keys[i] = o->handle.value;
      for (j = 0; j < table->num_ents; j++)
        if (table->ents && table->sort_ents && table->ents[j]
            && table->sort_ents[j]
            && table->ents[j]->absolute_ref == o->handle.value)
          {
            items[i].key = table->sort_ents[j]->absolute_ref;
            break;
          }
      for (k = 0; k < num; k++)
        if (entities[k] && entities[k]->handle.value == o->handle.value)
          {
            items[i].moved = 1;
            num_moved++;
            break;
          }
    }
  n = i;
  if (num_moved != num)
    {
      LOG_ERROR ("SORTENTSTABLE: %u of %u entities not in the block",
                 (unsigned)(num - num_moved), (unsigned)num);
      free (items);
      free (order);
      free (keys);
      return DWG_ERR_INVALIDHANDLE;
    }
  // the current draw order, and the new one
  qsort (items, n, sizeof (sortents_item), sortents_key_cmp);
  qsort (keys, n, sizeof (BITCODE_RLL), sortents_handle_cmp);
  k = 0;
  for (j = 0; j < 2; j++)
    for (i = 0; i < n; i++)
      if (items[i].moved == (to_top ? (int)j : (int)!j))
        order[k++] = items[i].handle;
  // the new table: only the entities not sorted by their own handle
  for (i = 0; i < n; i++)
    if (order[i] != keys[i])
      num_ents++;
  for (j = 0; j < table->num_ents; j++)
    {
      if (table->ents && table->ents[j]
          && !table->ents[j]->handleref.is_global)
        free (table->ents[j]);
      if (table->sort_ents && table->sort_ents[j]
          && !table->sort_ents[j]->handleref.is_global)
        free (table->sort_ents[j]);
    }
  free (table->ents);
  free (table->sort_ents);
  table->ents = table->sort_ents = NULL;
  table->num_ents = 0;
  if (num_ents)
    {
      table->ents = (BITCODE_H *)calloc (num_ents, sizeof (BITCODE_H));
      table->sort_ents = (BITCODE_H *)calloc (num_ents, sizeof (BITCODE_H));
      if (!table->ents || !table->sort_ents)
        {
          free (table->ents);
          free (table->sort_ents);
          table->ents = table->sort_ents = NULL;
          free (items);
          free (order);
          free (keys);
          return DWG_ERR_OUTOFMEM;
        }
      for (i = 0, j = 0; i < n; i++)
        if (order[i] != keys[i])
          {
            table->ents[j] = dwg_add_handleref (dwg, 4, order[i], NULL);
            table->sort_ents[j] = dwg_add_handleref (dwg, 0, keys[i], NULL);
            j++;
          }
      table->num_ents = num_ents;
    }
  free (items);
  free (order);
  free (keys);
  return 0;
}

/* VBA: SortentsTable.MoveToTop (Objects)
   ObjectARX: AcDbSortentsTable::moveToTop (ar)
   Draws the entities of the table's block last, keeping their relative
   order. Returns 0 or an error. */
EXPORT int
dwg_SORTENTSTABLE_moveToTop (Dwg_Object_SORTENTSTABLE *restrict table,
                             const BITCODE_BL num, const Dwg_Object **entities)
{
  return sortents_move (table, num, entities, 1);
}

/* VBA: SortentsTable.MoveToBottom (Objects)
   ObjectARX: AcDbSortentsTable::moveToBottom (ar)
   Draws the entities of the table's block first, keeping their relative
   order. Returns 0 or an error. */
EXPORT int
dwg_SORTENTSTABLE_moveToBottom (Dwg_Object_SORTENTSTABLE *restrict table,
                                const BITCODE_BL num,
                                const Dwg_Object **entities)
{
  return sortents_move (table, num, entities, 0);
}

/* The NOD dictionary, created if missing. Sets *dict and returns its
   handle, or 0. May realloc dwg->object[]. */
static BITCODE_RLL
nod_dictionary (Dwg_Data *restrict dwg, const char *restrict name,
                Dwg_Object_DICTIONARY **restrict dictp)
{
  BITCODE_H dictref = dwg_find_dictionary (dwg, name);
  Dwg_Object *dict;
  if (!dictref)
    {
      dwg_add_DICTIONARY (dwg, name, NULL, UINT64_C (0));
      dictref = dwg_find_dictionary (dwg, name);
    }
  dict = dictref ? dwg_ref_object (dwg, dictref) : NULL;
  if (!dict || dict->fixedtype != DWG_TYPE_DICTIONARY)
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE, "No %s dictionary", name);
      return 0;
    }
  *dictp = dict->tio.object->tio.DICTIONARY;
  return dict->handle.value;
}

/* The existing named item of the dictionary of this type, or NULL. */
static Dwg_Object *
dictionary_named_item (Dwg_Data *restrict dwg,
                       const Dwg_Object_DICTIONARY *restrict _dict,
                       const char *restrict name, const Dwg_Object_Type type)
{
  BITCODE_BL i;
  for (i = 0; _dict->texts && _dict->itemhandles && i < _dict->numitems; i++)
    if (_dict->texts[i] && _dict->itemhandles[i]
        && bit_eq_T (_dict->texts[i], name))
      {
        Dwg_Object *o = dwg_ref_object (dwg, _dict->itemhandles[i]);
        if (o && o->fixedtype == type)
          return o;
      }
  return NULL;
}

/* ObjectARX: AcDbAnnotationScale::setName (name),
     setPaperUnits (paper_units), setDrawingUnits (drawing_units),
     AcDbObjectContextCollection::addContext (scale)
   Adds the annotation scale paper_units:drawing_units to the NOD
   ACAD_SCALELIST dictionary, with the next free "A0".."Z9" key.
   An existing scale of that name is returned. r2000+ */
EXPORT Dwg_Object_SCALE *
dwg_add_SCALE (Dwg_Data *restrict dwg, const char *restrict name,
               const double paper_units, const double drawing_units)
{
  Dwg_Object_DICTIONARY *_dict = NULL;
  Dwg_Object *found;
  BITCODE_RLL dicthdl;
  BITCODE_BL n;
  char key[16];

  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid object %s <r2000",
                     "SCALE");
      return NULL;
    }
  if (isnan (paper_units) || isnan (drawing_units) || paper_units <= 0.0
      || drawing_units <= 0.0)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "Invalid SCALE units %f:%f", paper_units, drawing_units);
      return NULL;
    }
  REQUIRE_CLASS ("SCALE");
  dicthdl = nod_dictionary (dwg, "ACAD_SCALELIST", &_dict);
  if (!dicthdl)
    return NULL;
  // the SCALE name is unique, not the key
  for (n = 0; _dict->itemhandles && n < _dict->numitems; n++)
    {
      Dwg_Object *o = dwg_ref_object (dwg, _dict->itemhandles[n]);
      if (o && o->fixedtype == DWG_TYPE_SCALE
          && bit_eq_T (o->tio.object->tio.SCALE->name, name))
        {
          LOG_TRACE ("SCALE %s already exists\n", name);
          return o->tio.object->tio.SCALE;
        }
    }
  for (n = _dict->numitems;; n++)
    {
      if (n < 260)
        snprintf (key, sizeof (key), "%c%u", 'A' + (int)(n / 10),
                  (unsigned)(n % 10));
      else
        snprintf (key, sizeof (key), "Z%u", (unsigned)n);
      found = dictionary_named_item (dwg, _dict, key, DWG_TYPE_SCALE);
      if (!found)
        break;
    }
  {
    API_ADD_OBJECT (SCALE);
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, dicthdl, obj);
    add_obj_reactor (obj->tio.object, dicthdl);
    _obj->flag = 0;
    _obj->name = dwg_add_u8_input (dwg, name);
    _obj->paper_units = paper_units;
    _obj->drawing_units = drawing_units;
    _obj->is_unit_scale = paper_units == drawing_units ? 1 : 0;
    dwg_add_DICTIONARY_item (_dict, key, obj->handle.value);
    return _obj;
  }
}

/* A CMC color: method 0xc2 RGB, 0xc3 ACI index, 0xc8 None, 0xc0 ByLayer */
static void
visualstyle_color (Dwg_Color *restrict color, const BITCODE_BS index,
                   const BITCODE_RC method, const BITCODE_BL rgb)
{
  color->index = index;
  color->method = (Dwg_Color_Method)method;
  color->rgb = ((BITCODE_BL)method << 24) | (rgb & 0x00ffffff);
}

/* VBA: Dictionaries("ACAD_VISUALSTYLE").AddObject (Name, "AcDbVisualStyle")
   ObjectARX: AcDbVisualStyle::setDescription (name), setType (type)
   Adds it to the NOD ACAD_VISUALSTYLE dictionary, with the properties of
   the AutoCAD Flat style. type: AcGiVisualStyle::Type 0-32, kCustom = 10.
   An existing style of that name is returned. r2000+ */
EXPORT Dwg_Object_VISUALSTYLE *
dwg_add_VISUALSTYLE (Dwg_Data *restrict dwg, const char *restrict name,
                     const int type)
{
  Dwg_Object_DICTIONARY *_dict = NULL;
  Dwg_Object *found;
  BITCODE_RLL dicthdl;
  int pre2010;

  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid object %s <r2000",
                     "VISUALSTYLE");
      return NULL;
    }
  if (type < 0 || type > 32)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "Invalid VISUALSTYLE type %d", type);
      return NULL;
    }
  pre2010 = dwg->header.version < R_2010;
  REQUIRE_CLASS ("VISUALSTYLE");
  dicthdl = nod_dictionary (dwg, "ACAD_VISUALSTYLE", &_dict);
  if (!dicthdl)
    return NULL;
  if (!dwg->header_vars.DICTIONARY_VISUALSTYLE
      || !dwg->header_vars.DICTIONARY_VISUALSTYLE->absolute_ref)
    dwg->header_vars.DICTIONARY_VISUALSTYLE
        = dwg_add_handleref (dwg, 5, dicthdl, NULL);
  found = dictionary_named_item (dwg, _dict, name, DWG_TYPE_VISUALSTYLE);
  if (found)
    {
      LOG_TRACE ("VISUALSTYLE %s already exists\n", name);
      return found->tio.object->tio.VISUALSTYLE;
    }
  {
    API_ADD_OBJECT (VISUALSTYLE);
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, dicthdl, obj);
    add_obj_reactor (obj->tio.object, dicthdl);
    dwg_add_DICTIONARY_item (_dict, name, obj->handle.value);
    _obj->description = dwg_add_u8_input (dwg, name);
    _obj->style_type = (BITCODE_BL)type;
    _obj->ext_lighting_model = 2;
    _obj->internal_only = 0;
    _obj->face_lighting_model = 2;   // Phong
    _obj->face_lighting_quality = 1; // per face
    _obj->face_color_mode = 1;       // object color
    _obj->face_modifier = 2;         // specular
    // before r2010 the disabled modifier values are negative
    _obj->face_opacity = pre2010 ? -0.6 : 0.6;
    _obj->face_specular = 30.0;
    visualstyle_color (&_obj->face_mono_color, 7, 0xc2, 0xffffff);
    _obj->edge_model = 0;
    _obj->edge_style = 0;
    visualstyle_color (&_obj->edge_intersection_color, 7, 0xc3, 7);
    visualstyle_color (&_obj->edge_obscured_color, pre2010 ? 257 : 0, 0xc8, 0);
    _obj->edge_obscured_ltype = 1;
    _obj->edge_intersection_ltype = 1;
    _obj->edge_crease_angle = 1.0;
    _obj->edge_modifier = 8;
    visualstyle_color (&_obj->edge_color, 7, 0xc3, 7);
    _obj->edge_opacity = 1.0;
    _obj->edge_width = 1;
    _obj->edge_overhang = 6;
    _obj->edge_jitter = 2;
    visualstyle_color (&_obj->edge_silhouette_color, 7, 0xc3, 7);
    _obj->edge_silhouette_width = 5;
    _obj->display_settings = 13;
    // r2010+: all properties are set
    _obj->face_lighting_model_int = 1;
    _obj->face_lighting_quality_int = 1;
    _obj->face_color_mode_int = 1;
    _obj->face_modifier_int = 1;
    _obj->face_opacity_int = 1;
    _obj->face_specular_int = 1;
    _obj->face_mono_color_int = 1;
    _obj->edge_model_int = 1;
    _obj->edge_style_int = 1;
    _obj->edge_intersection_color_int = 1;
    _obj->edge_obscured_color_int = 1;
    _obj->edge_obscured_ltype_int = 1;
    _obj->edge_intersection_ltype_int = 1;
    _obj->edge_crease_angle_int = 1;
    _obj->edge_modifier_int = 1;
    _obj->edge_color_int = 1;
    _obj->edge_opacity_int = 1;
    _obj->edge_width_int = 1;
    _obj->edge_overhang_int = 1;
    _obj->edge_jitter_int = 1;
    _obj->edge_silhouette_color_int = 1;
    _obj->edge_silhouette_width_int = 1;
    _obj->edge_halo_gap_int = 1;
    _obj->edge_isolines_int = 1;
    _obj->edge_do_hide_precision_int = 1;
    _obj->display_settings_int = 1;
    _obj->display_brightness_int = 1;
    _obj->display_shadow_type_int = 1;
    // r2013+ properties
    _obj->num_props = 58;
    _obj->b_prop1d = 1;
    _obj->b_prop1e = 1;
    _obj->bl_prop25 = 50;
    _obj->bd_prop27 = 1.0;
    visualstyle_color (&_obj->c_prop29, 0, 0xc2, 0);
    _obj->bl_prop2a = 50;
    _obj->bl_prop2b = 3;
    visualstyle_color (&_obj->c_prop2c, 5, 0xc2, 0xff);
    _obj->bl_prop2e = 50;
    _obj->bl_prop2f = 50;
    _obj->bl_prop30 = 50;
    _obj->bl_prop32 = 50;
    visualstyle_color (&_obj->c_prop33, 0, 0xc0, 0);
    _obj->bd_prop34 = 1.0;
    _obj->edge_wiggle = 2;
    // only r2010+, as in the spec and free
    if (dwg->header.from_version >= R_2010b)
      _obj->strokes = dwg_add_u8_input (dwg, "strokes_ogs.tif");
    _obj->bd_prop38 = 1.0;
    _obj->bd_prop39 = 1.0;
    _obj->b_prop1c_int = _obj->b_prop1d_int = _obj->b_prop1e_int = 1;
    _obj->b_prop1f_int = _obj->b_prop20_int = _obj->b_prop21_int = 1;
    _obj->b_prop22_int = _obj->b_prop23_int = _obj->b_prop24_int = 1;
    _obj->bl_prop25_int = _obj->bd_prop26_int = _obj->bd_prop27_int = 1;
    _obj->bl_prop28_int = _obj->c_prop29_int = _obj->bl_prop2a_int = 1;
    _obj->bl_prop2b_int = _obj->c_prop2c_int = _obj->b_prop2d_int = 1;
    _obj->bl_prop2e_int = _obj->bl_prop2f_int = _obj->bl_prop30_int = 1;
    _obj->b_prop31_int = _obj->bl_prop32_int = _obj->edge_wiggle_int = 1;
    _obj->strokes_int = _obj->b_prop37_int = _obj->bd_prop38_int = 1;
    _obj->bd_prop39_int = 1;
    return _obj;
  }
}

// INDEX

/* VBA: AddDimArc (ArcCenter, FirstEndPoint, SecondEndPoint, ArcPoint) */
EXPORT Dwg_Entity_ARC_DIMENSION *
dwg_add_ARC_DIMENSION (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                       const dwg_point_3d *restrict center_pt,
                       const dwg_point_3d *restrict xline1_pt,
                       const dwg_point_3d *restrict xline2_pt,
                       const dwg_point_3d *restrict arc_pt)
{
  API_ADD_PREP (ARC_DIMENSION);
  if (dwg->header.version < R_13b1)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                     "ARC_DIMENSION");
      return NULL;
    }
  REQUIRE_CLASS ("ARC_DIMENSION");
  dwg_require_DIMSTYLE_Standard (dwg);
  API_ADD_ENTITY2 (ARC_DIMENSION);
  DIMENSION_DEFAULTS;
  ADD_CHECK_3DPOINT (center_pt);
  ADD_CHECK_3DPOINT (xline1_pt);
  ADD_CHECK_3DPOINT (xline2_pt);
  ADD_CHECK_3DPOINT (arc_pt);
  _obj->def_pt.x = arc_pt->x; // the dimension arc location
  _obj->def_pt.y = arc_pt->y;
  _obj->def_pt.z = arc_pt->z;
  _obj->text_midpt.x = arc_pt->x;
  _obj->text_midpt.y = arc_pt->y;
  _obj->center_pt.x = center_pt->x;
  _obj->center_pt.y = center_pt->y;
  _obj->center_pt.z = center_pt->z;
  _obj->xline1_pt.x = xline1_pt->x;
  _obj->xline1_pt.y = xline1_pt->y;
  _obj->xline1_pt.z = xline1_pt->z;
  _obj->xline2_pt.x = xline2_pt->x;
  _obj->xline2_pt.y = xline2_pt->y;
  _obj->xline2_pt.z = xline2_pt->z;
  // the arc angles in the OCS, as AutoCAD writes them
  _obj->arc_start_param
      = atan2 (xline1_pt->y - center_pt->y, xline1_pt->x - center_pt->x);
  if (_obj->arc_start_param < 0.0)
    _obj->arc_start_param += 2 * M_PI;
  _obj->arc_end_param
      = atan2 (xline2_pt->y - center_pt->y, xline2_pt->x - center_pt->x);
  if (_obj->arc_end_param < 0.0)
    _obj->arc_end_param += 2 * M_PI;
  _obj->leader1_pt = _obj->xline1_pt;
  _obj->leader2_pt = _obj->xline2_pt;
  return _obj;
}

EXPORT Dwg_Entity_LARGE_RADIAL_DIMENSION *
dwg_add_LARGE_RADIAL_DIMENSION (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                                const dwg_point_3d *restrict center_pt,
                                const dwg_point_3d *restrict chord_pt,
                                const dwg_point_3d *restrict ovr_center,
                                const dwg_point_3d *restrict jog_pt,
                                const double jog_angle)
{
  API_ADD_ENTITY (LARGE_RADIAL_DIMENSION);
  _obj->def_pt.x = center_pt->x;
  _obj->def_pt.y = center_pt->y;
  _obj->def_pt.z = center_pt->z;
  _obj->chord_pt.x = chord_pt->x;
  _obj->chord_pt.y = chord_pt->y;
  _obj->chord_pt.z = chord_pt->z;
  _obj->ovr_center.x = ovr_center->x;
  _obj->ovr_center.y = ovr_center->y;
  _obj->ovr_center.z = ovr_center->z;
  _obj->jog_pt.x = jog_pt->x;
  _obj->jog_pt.y = jog_pt->y;
  _obj->jog_pt.z = jog_pt->z;
  _obj->jog_angle = jog_angle;
  return _obj;
}

// TODO, no coverage
// LAYER_CONTROL->owner DICTIONARY with ACAD_LAYERFILTERS => DICTIONARY,
// which is xdicobjhandle of LAYER_CONTROL
EXPORT Dwg_Object_LAYER_FILTER *
dwg_add_LAYER_FILTER (Dwg_Data *restrict dwg /* ... */)
{
  API_ADD_OBJECT (LAYER_FILTER);
  return _obj;
}

// no coverage
EXPORT Dwg_Object_LAYER_INDEX *
dwg_add_LAYER_INDEX (Dwg_Data *restrict dwg /* ... */)
{
  {
    REQUIRE_CLASS ("LAYER_INDEX");
  }
  {
    API_ADD_OBJECT (LAYER_INDEX);
    return _obj;
  }
}

// Untested, experimental.
// INSERT.xdicobjhandle ->
//   DICT_item "ACAD_FILTER" ->
//   DICT_item "SPATIAL" -> obj
EXPORT Dwg_Object_SPATIAL_FILTER *
dwg_add_SPATIAL_FILTER (
    Dwg_Entity_INSERT *restrict insert /*, clip_verts... */)
{
  int err;
  Dwg_Object *ins;
  Dwg_Object_DICTIONARY *_filter, *_spatial;
  Dwg_Object *filter, *spatial;
  Dwg_Data *dwg;

  ins = dwg_ent_generic_to_object (insert, &err);
  dwg = ins ? ins->parent : NULL;
  if (!dwg || err)
    return NULL;
  {
    REQUIRE_CLASS ("SPATIAL_FILTER");

    _filter = dwg_add_DICTIONARY (dwg, NULL, "ACAD_FILTER", 0);
    filter = dwg_obj_generic_to_object (_filter, &err);
    filter->tio.object->ownerhandle
        = dwg_add_handleref (dwg, 5, ins->handle.value, filter);
    _filter->is_hardowner = 1;

    ins->tio.entity->xdicobjhandle
        = dwg_add_handleref (dwg, 3, filter->handle.value, ins);

    _spatial = dwg_add_DICTIONARY (dwg, NULL, "SPATIAL", 0);
    _spatial->is_hardowner = 1;
    spatial = dwg_obj_generic_to_object (_spatial, &err);
    _filter->itemhandles[0]
        = dwg_add_handleref (dwg, 2, spatial->handle.value, filter);
    spatial->tio.object->ownerhandle
        = dwg_add_handleref (dwg, 5, filter->handle.value, spatial);
    add_obj_reactor (spatial->tio.object, filter->handle.value);
  }
  {
    API_ADD_OBJECT (SPATIAL_FILTER);
    _spatial->itemhandles[0]
        = dwg_add_handleref (dwg, 2, obj->handle.value, filter);
    obj->tio.object->ownerhandle
        = dwg_add_handleref (dwg, 5, spatial->handle.value, obj);
    add_obj_reactor (obj->tio.object, spatial->handle.value);
    // TODO normal -> matrix
    _obj->transform[0] = 1.0;
    _obj->transform[5] = 1.0;
    _obj->transform[10] = 1.0;
    return _obj;
  }
}

// no coverage
EXPORT Dwg_Object_SPATIAL_INDEX *
dwg_add_SPATIAL_INDEX (Dwg_Data *restrict dwg /* ... */)
{
  {
    REQUIRE_CLASS ("SPATIAL_INDEX");
  }
  {
    API_ADD_OBJECT (SPATIAL_INDEX);
    return _obj;
  }
}

// LEADEROBJECTCONTEXTDATA
// LIGHTLIST
// LINEARPARAMETERENTITY
// LOFTEDSURFACE
// MENTALRAYRENDERSETTINGS

/* ObjectARX: AcDbSubDMesh::setSubDMesh (const AcGePoint3dArray &vertexArray,
                                         const AcArray<Adesk::Int32>
                                           &faceArray,
                                         int subDLevel)
   faces is the face list of num_faces numbers: each face its vertex count,
   followed by its vertex indices. Adds the unique edges, without creases,
   as AutoCAD does. */
EXPORT Dwg_Entity_MESH *
dwg_add_MESH (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
              const unsigned num_vertex, const dwg_point_3d *restrict vertex,
              const unsigned num_faces, const BITCODE_BL *restrict faces,
              const unsigned subdiv_level)
{
  BITCODE_BL i, j, num_edges = 0;
  BITCODE_BL *first, *next;
  Dwg_MESH_edge *edges;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr && !err ? hdr->parent : NULL;
    if (!dwg)
      return NULL;
    if (dwg->header.version < R_13b1)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                       "MESH");
        return NULL;
      }
    if (num_vertex < 3 || num_faces < 4)
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid MESH: %u vertices, face list of %u",
                       num_vertex, num_faces);
        return NULL;
      }
    for (i = 0; i < num_vertex; i++)
      {
        ADD_CHECK_3DPOINT ((&vertex[i]));
      }
    // validate the face list
    for (i = 0; i < num_faces; i += faces[i] + 1)
      {
        if (faces[i] < 3 || faces[i] >= num_faces - i)
          {
            api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                           "Invalid MESH face list at %u", (unsigned)i);
            return NULL;
          }
        for (j = 1; j <= faces[i]; j++)
          if (faces[i + j] >= num_vertex)
            {
              api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                             "Invalid MESH vertex index %u at %u",
                             (unsigned)faces[i + j], (unsigned)(i + j));
              return NULL;
            }
      }
    REQUIRE_CLASS ("MESH");
  }
  /* The unique edges in the order of their first face, lower index first.
     Each vertex links its edges starting with it. At most one per face
     list number. */
  edges = (Dwg_MESH_edge *)calloc (num_faces, sizeof (Dwg_MESH_edge));
  first = (BITCODE_BL *)malloc (num_vertex * sizeof (BITCODE_BL));
  next = (BITCODE_BL *)malloc (num_faces * sizeof (BITCODE_BL));
  if (!edges || !first || !next)
    {
      api_add_error (api_blkhdr_dwg (blkhdr), DWG_ERR_OUTOFMEM,
                     "%s: Out of memory", __FUNCTION__);
      free (edges);
      free (first);
      free (next);
      return NULL;
    }
  memset (first, 0xff, num_vertex * sizeof (BITCODE_BL));
  for (i = 0; i < num_faces; i += faces[i] + 1)
    for (j = 1; j <= faces[i]; j++)
      {
        BITCODE_BL a = faces[i + j];
        BITCODE_BL b = faces[i + (j == faces[i] ? 1 : j + 1)];
        BITCODE_BL e;
        if (a > b)
          {
            BITCODE_BL t = a;
            a = b;
            b = t;
          }
        for (e = first[a]; e != (BITCODE_BL)-1; e = next[e])
          if (edges[e].idxto == b)
            break;
        if (e != (BITCODE_BL)-1 || a == b)
          continue;
        edges[num_edges].idxfrom = a;
        edges[num_edges].idxto = b;
        next[num_edges] = first[a];
        first[a] = num_edges;
        num_edges++;
      }
  free (first);
  free (next);
  {
    API_ADD_ENTITY (MESH);
    _obj->dlevel = 2;
    // DXF 91: the subdivision level
    _obj->num_subdiv_vertex = subdiv_level;
    _obj->num_vertex = num_vertex;
    _obj->vertex
        = (BITCODE_3DPOINT *)malloc (num_vertex * sizeof (BITCODE_3DPOINT));
    _obj->num_faces = num_faces;
    _obj->faces = (BITCODE_BL *)malloc (num_faces * sizeof (BITCODE_BL));
    _obj->crease = (BITCODE_BD *)calloc (num_edges, sizeof (BITCODE_BD));
    if (!_obj->vertex || !_obj->faces || !_obj->crease)
      {
        api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory",
                       __FUNCTION__);
        free (edges);
        API_UNADD_ENTITY;
        return NULL;
      }
    assert (sizeof (BITCODE_3DPOINT) == sizeof (dwg_point_3d));
    memcpy (_obj->vertex, vertex, num_vertex * sizeof (BITCODE_3DPOINT));
    memcpy (_obj->faces, faces, num_faces * sizeof (BITCODE_BL));
    _obj->num_edges = num_edges;
    // allocated for num_faces, at least num_edges
    _obj->edges = edges;
    for (i = 0; i < num_edges; i++)
      _obj->edges[i].parent = _obj;
    _obj->num_crease = num_edges;
    return _obj;
  }
}

// MLEADEROBJECTCONTEXTDATA

/* Before r2010 the MLEADER class_version 2 is stored as EED 1070 of the
   APPID ACAD_MLEADERVER, on MLEADERSTYLE and MULTILEADER.
   This may realloc dwg->object[]. */
static void
add_MLEADERVER_eed (Dwg_Data *restrict dwg, const BITCODE_BL objidx)
{
  Dwg_Object *obj;
  Dwg_Eed *eed;
  Dwg_Eed_Data *data;
  BITCODE_RLL appid;
  BITCODE_H ref;
  if (dwg->header.version >= R_2010)
    return;
  ref = dwg_find_tablehandle_silent (dwg, "ACAD_MLEADERVER", "APPID");
  if (ref)
    appid = ref->absolute_ref;
  else
    {
      Dwg_Object_APPID *_appid = dwg_add_APPID (dwg, "ACAD_MLEADERVER");
      if (!_appid)
        return;
      appid = dwg_obj_generic_handlevalue (_appid);
    }
  data = (Dwg_Eed_Data *)calloc (1, sizeof (Dwg_Eed_Data));
  eed = (Dwg_Eed *)calloc (1, sizeof (Dwg_Eed));
  if (!data || !eed)
    {
      free (data);
      free (eed);
      return;
    }
  data->code = 70;
  data->u.eed_70.rs = 2;
  eed->size = 1; // the encoder computes the size of the group
  dwg_add_handle (&eed->handle, 5, appid, NULL);
  eed->data = data;
  obj = &dwg->object[objidx];
  if (obj->supertype == DWG_SUPERTYPE_ENTITY)
    {
      obj->tio.entity->eed = eed;
      obj->tio.entity->num_eed = 1;
    }
  else
    {
      obj->tio.object->eed = eed;
      obj->tio.object->num_eed = 1;
    }
}

EXPORT Dwg_Object_MLEADERSTYLE *
dwg_add_MLEADERSTYLE (Dwg_Data *restrict dwg, const char *restrict name)
{
  BITCODE_BL objidx;
  BITCODE_H dictref;
  Dwg_Object *dictobj = NULL;
  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid object %s <r2000",
                     "MLEADERSTYLE");
      return NULL;
    }
  if (!dwg_is_valid_name_u8 (dwg, name))
    LOG_WARN ("Invalid name \"%s\"\n", name);
  REQUIRE_CLASS ("MLEADERSTYLE");
  {
    API_ADD_OBJECT (MLEADERSTYLE);
    objidx = obj->index;
    dictref = dwg_find_dictionary (dwg, "ACAD_MLEADERSTYLE");
    if (dictref)
      dictobj = dwg_ref_object (dwg, dictref);
    if (dictobj && dictobj->fixedtype == DWG_TYPE_DICTIONARY)
      dwg_add_DICTIONARY_item (dictobj->tio.object->tio.DICTIONARY, name,
                               obj->handle.value);
    else
      {
        // may realloc dwg->object[]
        Dwg_Object_DICTIONARY *dict = dwg_add_DICTIONARY (
            dwg, "ACAD_MLEADERSTYLE", name, obj->handle.value);
        obj = &dwg->object[objidx];
        dictobj = dict ? dwg_obj_generic_to_object (dict, &error) : NULL;
      }
    if (dictobj)
      {
        obj->tio.object->ownerhandle
            = dwg_add_handleref (dwg, 4, dictobj->handle.value, obj);
        add_obj_reactor (obj->tio.object, dictobj->handle.value);
      }
    // defaults of the Standard style of acad.dwt
    _obj->class_version = 2;
    _obj->content_type = 2; // MText
    _obj->mleader_order = 1;
    _obj->leader_order = 0;
    _obj->max_points = 2;
    _obj->type = 1; // straight
    // line_color: ByBlock
    if (dwg->header_vars.LTYPE_BYBLOCK)
      _obj->line_type = dwg_add_handleref (
          dwg, 5, dwg->header_vars.LTYPE_BYBLOCK->absolute_ref, NULL);
    _obj->linewt = -2; // ByBlock
    _obj->has_landing = 1;
    _obj->landing_gap = 0.09;
    _obj->has_dogleg = 1;
    _obj->landing_dist = 0.36;
    _obj->description = dwg_add_u8_input (dwg, "Standard");
    _obj->arrow_head_size = 0.18;
    _obj->text_default = dwg_add_u8_input (dwg, "");
    if (dwg->header_vars.TEXTSTYLE)
      _obj->text_style = dwg_add_handleref (
          dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
    _obj->attach_left = 1;
    _obj->attach_right = 1;
    _obj->text_angle_type = 1;
    _obj->text_align_type = 0;
    // text_color: ByBlock
    _obj->text_height = 0.18;
    _obj->align_space = 0.18;
    // block_color: ByBlock
    _obj->block_scale = (BITCODE_3BD){ 1.0, 1.0, 1.0 };
    _obj->use_block_scale = 1;
    _obj->use_block_rotation = 1;
    _obj->scale = 1.0;
    _obj->is_annotative = strEQc (name, "Annotative") ? 1 : 0;
    _obj->break_size = 0.125;
    _obj->attach_dir = 0; // horizontal
    _obj->attach_top = 9;
    _obj->attach_bottom = 9;
    // these may realloc dwg->object[]
    add_MLEADERVER_eed (dwg, objidx);
    dwg_add_dictvar (dwg, "CMLEADERSTYLE", name);
    dwg->dirty_refs = 1; // the new refs have no obj yet
    return _obj;
  }
}

/* The current CMLEADERSTYLE, or else Standard of ACAD_MLEADERSTYLE */
static Dwg_Object *
find_current_MLEADERSTYLE (Dwg_Data *restrict dwg)
{
  BITCODE_H dictref = dwg_find_dictionary (dwg, "ACAD_MLEADERSTYLE");
  BITCODE_H varsref, ref = NULL;
  Dwg_Object *o = NULL;
  if (!dictref)
    return NULL;
  varsref = dwg_find_dictionary (dwg, "AcDbVariableDictionary");
  if (varsref)
    {
      BITCODE_H varref = dwg_find_dicthandle (dwg, varsref, "CMLEADERSTYLE");
      o = varref ? dwg_ref_object (dwg, varref) : NULL;
    }
  if (o && o->fixedtype == DWG_TYPE_DICTIONARYVAR
      && o->tio.object->tio.DICTIONARYVAR->strvalue)
    {
      int isnew = 0;
      char *u8 = dwg_string_utf8 (o->tio.object->tio.DICTIONARYVAR->strvalue,
                                  &isnew);
      if (u8)
        ref = dwg_find_dicthandle (dwg, dictref, u8);
      if (isnew)
        free (u8);
    }
  if (!ref)
    ref = dwg_find_dicthandle (dwg, dictref, "Standard");
  o = ref ? dwg_ref_object (dwg, ref) : NULL;
  return o && o->fixedtype == DWG_TYPE_MLEADERSTYLE ? o : NULL;
}

/* Copy a color without its name strings */
static void
copy_CMC_noname (BITCODE_CMC *restrict dst, const BITCODE_CMC *restrict src)
{
  dst->index = src->index;
  dst->rgb = src->rgb;
  dst->method = src->method;
}

EXPORT Dwg_Entity_MULTILEADER *
dwg_add_MULTILEADER (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                     const unsigned num_points,
                     const dwg_point_3d *restrict points,
                     int *restrict leader_line_index /* out, maybe NULL */)
{
  Dwg_Object *styleobj;
  Dwg_Object_MLEADERSTYLE *style;
  BITCODE_RLL stylehdl;
  Dwg_MLEADER_AnnotContext *ctx;
  Dwg_LEADER_Node *node;
  Dwg_LEADER_Line *line;
  const dwg_point_3d *last;
  double dir;
  unsigned i;
  API_ADD_PREP (MULTILEADER);
  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2000",
                     "MULTILEADER");
      return NULL;
    }
  if (num_points < 2)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "MULTILEADER needs at least 2 points");
      return NULL;
    }
  for (i = 0; i < num_points; i++)
    {
      ADD_CHECK_3DPOINT ((&points[i]));
    }
  REQUIRE_CLASS ("MULTILEADER");
  // styles need to be created before the entity
  styleobj = find_current_MLEADERSTYLE (dwg);
  if (styleobj)
    {
      style = styleobj->tio.object->tio.MLEADERSTYLE;
      stylehdl = styleobj->handle.value;
    }
  else
    {
      style = dwg_add_MLEADERSTYLE (dwg, "Standard");
      if (!style)
        return NULL;
      stylehdl = dwg_obj_generic_handlevalue (style);
    }

  API_ADD_ENTITY2 (MULTILEADER);
  last = &points[num_points - 1];
  // the dogleg points to the side of the last segment
  dir = last->x >= points[num_points - 2].x ? 1.0 : -1.0;
  _obj->class_version = 2;
  ctx = &_obj->ctx;
  ctx->num_leaders = 1;
  ctx->leaders = (Dwg_LEADER_Node *)calloc (1, sizeof (Dwg_LEADER_Node));
  if (!ctx->leaders)
    {
      ctx->num_leaders = 0;
      API_UNADD_ENTITY;
      return NULL;
    }
  node = &ctx->leaders[0];
  node->parent = _obj;
  node->has_lastleaderlinepoint = 1;
  node->has_dogleg = style->has_dogleg;
  node->lastleaderlinepoint.x = last->x;
  node->lastleaderlinepoint.y = last->y;
  node->lastleaderlinepoint.z = last->z;
  node->dogleg_vector.x = dir;
  node->branch_index = 0;
  node->dogleg_length = style->landing_dist;
  node->attach_dir = style->attach_dir;
  node->num_lines = 1;
  node->lines = (Dwg_LEADER_Line *)calloc (1, sizeof (Dwg_LEADER_Line));
  if (!node->lines)
    {
      node->num_lines = 0;
      API_UNADD_ENTITY;
      return NULL;
    }
  // the leader line vertices, without the last landing connection point
  line = &node->lines[0];
  line->parent = node;
  line->num_points = num_points - 1;
  line->points
      = (BITCODE_3DPOINT *)calloc (num_points - 1, sizeof (BITCODE_3DPOINT));
  if (!line->points)
    {
      line->num_points = 0;
      API_UNADD_ENTITY;
      return NULL;
    }
  for (i = 0; i < num_points - 1; i++)
    {
      line->points[i].x = points[i].x;
      line->points[i].y = points[i].y;
      line->points[i].z = points[i].z;
    }
  line->line_index = 0;
  line->type = style->type;
  copy_CMC_noname (&line->color, &style->line_color);
  if (style->line_type)
    line->ltype
        = dwg_add_handleref (dwg, 5, style->line_type->absolute_ref, NULL);
  line->linewt = style->linewt;
  line->arrow_size = style->arrow_head_size;
  if (style->arrow_head)
    line->arrow_handle
        = dwg_add_handleref (dwg, 5, style->arrow_head->absolute_ref, NULL);
  if (leader_line_index)
    *leader_line_index = (int)line->line_index;

  ctx->scale_factor = 1.0;
  ctx->content_base.x = last->x;
  ctx->content_base.y = last->y;
  ctx->content_base.z = last->z;
  if (node->has_dogleg)
    ctx->content_base.x += dir * node->dogleg_length;
  ctx->text_height = style->text_height;
  ctx->arrow_size = style->arrow_head_size;
  ctx->landing_gap = style->landing_gap;
  ctx->text_left = style->attach_left;
  ctx->text_right = style->attach_right;
  ctx->text_angletype = style->text_align_type;
  ctx->text_alignment = 0;
  if (style->content_type == 2) // MText, with the empty default text
    {
      Dwg_MLEADER_Content_MText *txt = &ctx->content.txt;
      ctx->has_content_txt = 1;
      txt->type = 2;
      txt->default_text = dwg_add_u8_input (dwg, "");
      txt->normal.z = 1.0;
      if (style->text_style)
        txt->style = dwg_add_handleref (
            dwg, 5, style->text_style->absolute_ref, NULL);
      txt->location.x = ctx->content_base.x + (dir * ctx->landing_gap);
      txt->location.y = ctx->content_base.y + (ctx->text_height / 2.0);
      txt->location.z = ctx->content_base.z;
      txt->direction.x = 1.0;
      txt->line_spacing_factor = 1.0;
      txt->line_spacing_style = 1;
      txt->color.index = 256; // ByLayer
      txt->color.method = 0xc0;
      txt->color.rgb = 0xc0000000;
      txt->alignment = dir > 0.0 ? 1 : 3; // top left or top right
      txt->flow = 5;
      txt->bg_color.index = 256;
      txt->bg_color.method = 0xc0;
      txt->bg_color.rgb = 0xc0000000;
    }
  ctx->base.x = points[0].x;
  ctx->base.y = points[0].y;
  ctx->base.z = points[0].z;
  ctx->base_dir.x = 1.0;
  ctx->base_vert.y = 1.0;
  ctx->text_top = style->attach_top;
  ctx->text_bottom = style->attach_bottom;

  _obj->mleaderstyle = dwg_add_handleref (dwg, 5, stylehdl, NULL);
  _obj->flags = 0x44400; // content type, text alignment, default mtext
  _obj->type = style->type;
  copy_CMC_noname (&_obj->line_color, &style->line_color);
  if (style->line_type)
    _obj->line_ltype
        = dwg_add_handleref (dwg, 5, style->line_type->absolute_ref, NULL);
  _obj->line_linewt = style->linewt;
  _obj->has_landing = style->has_landing;
  _obj->has_dogleg = style->has_dogleg;
  _obj->landing_dist = style->landing_dist;
  if (style->arrow_head)
    _obj->arrow_handle
        = dwg_add_handleref (dwg, 5, style->arrow_head->absolute_ref, NULL);
  _obj->arrow_size = style->arrow_head_size;
  _obj->style_content = style->content_type;
  if (style->text_style)
    _obj->text_style
        = dwg_add_handleref (dwg, 5, style->text_style->absolute_ref, NULL);
  _obj->text_left = style->attach_left;
  _obj->text_right = style->attach_right;
  _obj->text_angletype = style->text_angle_type;
  _obj->text_alignment = style->text_align_type;
  copy_CMC_noname (&_obj->text_color, &style->text_color);
  _obj->has_text_frame = style->has_text_frame;
  if (style->block)
    _obj->block_style
        = dwg_add_handleref (dwg, 5, style->block->absolute_ref, NULL);
  copy_CMC_noname (&_obj->block_color, &style->block_color);
  _obj->block_scale = style->block_scale;
  _obj->block_rotation = style->block_rotation;
  _obj->style_attachment = style->block_connection;
  _obj->is_annotative = style->is_annotative;
  _obj->justification = 1;
  _obj->scale_factor = style->scale;
  _obj->attach_dir = style->attach_dir;
  _obj->attach_top = style->attach_top;
  _obj->attach_bottom = style->attach_bottom;
  _obj->is_text_extended = style->text_extended;
  add_MLEADERVER_eed (dwg, obj->index);
  dwg->dirty_refs = 1; // the new refs have no obj yet
  return _obj;
}

// MOTIONPATH
// MPOLYGON
// MTEXTATTRIBUTEOBJECTCONTEXTDATA
// MTEXTOBJECTCONTEXTDATA
// NAVISWORKSMODEL
// NAVISWORKSMODELDEF
// NPOCOLLECTION
// NURBSURFACE
// OBJECT_PTR
// ORDDIMOBJECTCONTEXTDATA
// PERSUBENTMGR
// PLANESURFACE
// POINTCLOUD
// POINTCLOUDEX
// POINTCLOUDDEF
// POINTCLOUDDEFEX
// POINTCLOUDDEF_REACTOR
// POINTCLOUDDEF_REACTOR_EX
// POINTCLOUDCOLORMAP
// POINTPARAMETERENTITY
// POINTPATH
// RADIMLGOBJECTCONTEXTDATA
// RADIMOBJECTCONTEXTDATA
// RAPIDRTRENDERSETTINGS
// RASTERVARIABLES
// RENDERENTRY
// RENDERENVIRONMENT
// RENDERGLOBAL
// RENDERSETTINGS
// REVOLVEDSURFACE
// ROTATIONPARAMETERENTITY
// RTEXT
// SECTIONVIEWSTYLE
// SUNSTUDY
// SWEPTSURFACE
// TABLECONTENT
// TABLEGEOMETRY

/* The pre-r2010 row style defaults of the AutoCAD Standard table style */
static void
tablestyle_init_rowstyle (Dwg_Data *restrict dwg,
                          Dwg_Object_TABLESTYLE *restrict _obj,
                          Dwg_TABLESTYLE_rowstyle *restrict rs,
                          const double text_height, const BITCODE_BS alignment)
{
  Dwg_TABLESTYLE_border *borders[6];
  unsigned i;
  borders[0] = &rs->top_border;
  borders[1] = &rs->hor_border;
  borders[2] = &rs->bot_border;
  borders[3] = &rs->left_border;
  borders[4] = &rs->vert_border;
  borders[5] = &rs->right_border;
  rs->parent = _obj;
  if (dwg->header_vars.TEXTSTYLE)
    rs->text_style = dwg_add_handleref (
        dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
  rs->text_height = text_height;
  rs->text_alignment = alignment;
  // ByBlock
  rs->text_color.index = 0;
  rs->text_color.method = 0xc1;
  rs->text_color.rgb = 0xc1000000;
  rs->fill_color.index = 7;
  rs->fill_color.method = 0xc3;
  rs->fill_color.rgb = 0xc3000007;
  rs->has_bgcolor = 0;
  for (i = 0; i < 6; i++)
    {
      borders[i]->parent = rs;
      borders[i]->linewt = -2; // ByBlock
      borders[i]->visible = 1;
      borders[i]->color.index = 0;
      borders[i]->color.method = 0xc1;
      borders[i]->color.rgb = 0xc1000000;
    }
}

static void
table_set_color (Dwg_Color *restrict c, const BITCODE_BSd index,
                 const BITCODE_BL rgb)
{
  c->index = index;
  c->method = (Dwg_Color_Method)(rgb >> 24);
  c->rgb = rgb;
}

/* A r2010+ cell style of the table style, from its pre-r2010 row style.
   The borders only for the title, header and data cell styles. */
static void
tablestyle_init_cellstyle (Dwg_Data *restrict dwg, Dwg_CellStyle *restrict c,
                           const Dwg_Object_TABLESTYLE *restrict _obj,
                           const Dwg_TABLESTYLE_rowstyle *restrict rs,
                           const BITCODE_BL merge_flags, const double spacing)
{
  c->type = 5;
  c->data_flags = 1;
  c->merge_flags = merge_flags;
  table_set_color (&c->bg_color, 0, 0xc8000000); // none
  c->content_layout = 1;                          // flow
  c->content_format.value_data_type = 0x200;      // kGeneral
  c->content_format.block_scale = 1.0;
  c->content_format.cell_alignment = rs ? rs->text_alignment : 1;
  table_set_color (&c->content_format.content_color, 0, 0xc1000000);
  if (rs && dwg->header_vars.TEXTSTYLE)
    c->content_format.text_style = dwg_add_handleref (
        dwg, 5, dwg->header_vars.TEXTSTYLE->absolute_ref, NULL);
  else
    c->content_format.text_style = dwg_add_handleref (dwg, 5, 0, NULL);
  c->content_format.text_height = rs ? rs->text_height : 0.18;
  c->margin_override_flags = 1;
  c->vert_margin = c->bottom_margin = _obj->vert_cell_margin;
  c->horiz_margin = c->right_margin = _obj->horiz_cell_margin;
  c->margin_horiz_spacing = c->margin_vert_spacing = spacing;
  if (rs)
    {
      c->borders = (Dwg_GridFormat *)calloc (6, sizeof (Dwg_GridFormat));
      if (c->borders)
        {
          unsigned i;
          c->num_borders = 6;
          for (i = 0; i < 6; i++)
            {
              Dwg_GridFormat *b = &c->borders[i];
              b->parent = c;
              b->index_mask = 1U << i;
              b->border_type = 1; // single
              table_set_color (&b->color, 0, 0xc1000000);
              b->linewt = -2;
              b->ltype = dwg_add_handleref (dwg, 5, 0, NULL);
              b->visible = 0; // inverted: 0 is visible
              b->double_line_spacing = 1.125;
            }
        }
    }
}

/* The r2010+ table style: the table cell style and the title, header and
   data cell styles, as AutoCAD */
static void
tablestyle_init_r2010 (Dwg_Data *restrict dwg,
                       Dwg_Object_TABLESTYLE *restrict _obj)
{
  static const char *const names[3] = { "_TITLE", "_HEADER", "_DATA" };
  const Dwg_TABLESTYLE_rowstyle *rowstyles[3];
  BITCODE_BL i;
  rowstyles[0] = &_obj->title_rowstyle;
  rowstyles[1] = &_obj->header_rowstyle;
  rowstyles[2] = &_obj->data_rowstyle;
  _obj->unknown_bl1 = 8;
  _obj->unknown_bl2 = 101;
  _obj->cellstyle_handle = dwg_add_handleref (dwg, 3, 0, NULL);
  _obj->sty.parent = _obj;
  _obj->sty.id = 4;   // table
  _obj->sty.type = 2; // label
  _obj->sty.name = dwg_add_u8_input (dwg, "Table");
  tablestyle_init_cellstyle (dwg, &_obj->sty.cellstyle, _obj, NULL, 0, 0.18);
  _obj->cellstyles = (Dwg_TABLESTYLE_cellstyle *)calloc (
      3, sizeof (Dwg_TABLESTYLE_cellstyle));
  if (!_obj->cellstyles)
    {
      LOG_ERROR ("Out of memory");
      return;
    }
  _obj->num_cellstyles = 3;
  for (i = 0; i < 3; i++)
    {
      Dwg_TABLESTYLE_cellstyle *cs = &_obj->cellstyles[i];
      cs->parent = _obj;
      cs->id = i + 1;
      cs->type = i < 2 ? 1 : 2; // label, data
      cs->name = dwg_add_u8_input (dwg, names[i]);
      tablestyle_init_cellstyle (dwg, &cs->cellstyle, _obj, rowstyles[i],
                                 i == 0 ? 0x8000 : 0,
                                 _obj->data_rowstyle.text_height);
    }
}

/* VBA: Dictionaries("ACAD_TABLESTYLE").AddObject (Name, "AcDbTableStyle")
   With the defaults of the AutoCAD Standard table style, in the units of
   MEASUREMENT. Sets CTABLESTYLE if unset. */
EXPORT Dwg_Object_TABLESTYLE *
dwg_add_TABLESTYLE (Dwg_Data *restrict dwg, const char *restrict name)
{
  BITCODE_H dictref;
  BITCODE_RLL dicthdl = 0;
  const int metric = dwg->header_vars.MEASUREMENT ? 1 : 0;
  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid object %s <r2000",
                     "TABLESTYLE");
      return NULL;
    }
  if (!dwg_is_valid_name_u8 (dwg, name))
    LOG_WARN ("Invalid name \"%s\"\n", name);
  {
    REQUIRE_CLASS ("TABLESTYLE");
  }
  {
    API_ADD_OBJECT (TABLESTYLE);
    dictref = dwg_find_dictionary (dwg, "ACAD_TABLESTYLE");
    if (dictref)
      {
        Dwg_Object *dictobj = dwg_ref_object (dwg, dictref);
        if (dictobj && dictobj->fixedtype == DWG_TYPE_DICTIONARY)
          {
            dicthdl = dictobj->handle.value;
            dwg_add_DICTIONARY_item (dictobj->tio.object->tio.DICTIONARY,
                                     name, obj->handle.value);
          }
      }
    else
      {
        // may realloc dwg->object[]
        const BITCODE_BL obj_idx = obj->index;
        Dwg_Object_DICTIONARY *dict = dwg_add_DICTIONARY (
            dwg, "ACAD_TABLESTYLE", name, obj->handle.value);
        obj = &dwg->object[obj_idx];
        if (dict)
          dicthdl = dwg_obj_generic_handlevalue (dict);
      }
    if (dicthdl)
      {
        obj->tio.object->ownerhandle
            = dwg_add_handleref (dwg, 4, dicthdl, obj);
        add_obj_reactor (obj->tio.object, dicthdl);
      }
    _obj->name = dwg_add_u8_input (dwg, name);
    _obj->flow_direction = 0; // down
    _obj->horiz_cell_margin = metric ? 1.5 : 0.06;
    _obj->vert_cell_margin = metric ? 1.5 : 0.06;
    // alignment: data TopCenter, title and header MiddleCenter
    tablestyle_init_rowstyle (dwg, _obj, &_obj->data_rowstyle,
                              metric ? 4.5 : 0.18, 2);
    tablestyle_init_rowstyle (dwg, _obj, &_obj->title_rowstyle,
                              metric ? 6.0 : 0.25, 5);
    tablestyle_init_rowstyle (dwg, _obj, &_obj->header_rowstyle,
                              metric ? 4.5 : 0.18, 5);
    if (dwg->header.version >= R_2010b)
      tablestyle_init_r2010 (dwg, _obj);
    dwg_add_dictvar (dwg, "CTABLESTYLE", name);
    return _obj;
  }
}

/* The current table style: CTABLESTYLE, or Standard, which is added
   if missing. */
static Dwg_Object_TABLESTYLE *
dwg_current_TABLESTYLE (Dwg_Data *restrict dwg)
{
  BITCODE_H dictref = dwg_find_dictionary (dwg, "ACAD_TABLESTYLE");
  BITCODE_H ref = NULL;
  Dwg_Object *obj;
  if (dictref)
    {
      BITCODE_H varsref
          = dwg_find_dictionary (dwg, "AcDbVariableDictionary");
      BITCODE_H varref
          = varsref ? dwg_find_dicthandle (dwg, varsref, "CTABLESTYLE")
                    : NULL;
      Dwg_Object *var = varref ? dwg_ref_object (dwg, varref) : NULL;
      if (var && var->fixedtype == DWG_TYPE_DICTIONARYVAR
          && var->tio.object->tio.DICTIONARYVAR->strvalue)
        {
          int isnew = 0;
          char *u8 = dwg_string_utf8 (
              var->tio.object->tio.DICTIONARYVAR->strvalue, &isnew);
          if (u8)
            ref = dwg_find_dicthandle (dwg, dictref, u8);
          if (isnew)
            free (u8);
        }
      if (!ref)
        ref = dwg_find_dicthandle (dwg, dictref, "Standard");
    }
  obj = ref ? dwg_ref_object (dwg, ref) : NULL;
  if (obj && obj->fixedtype == DWG_TYPE_TABLESTYLE)
    return obj->tio.object->tio.TABLESTYLE;
  return dwg_add_TABLESTYLE (dwg, "Standard");
}

/* The next free number n for an anonymous block named <prefix>n */
static int
dwg_next_anonymous_num (Dwg_Data *restrict dwg, const char *restrict prefix)
{
  int num = 0;
  const size_t len = strlen (prefix);
  BITCODE_BL i;
  for (i = 0; i < dwg->num_objects; i++)
    {
      const Dwg_Object *o = &dwg->object[i];
      if (o->fixedtype == DWG_TYPE_BLOCK && o->tio.entity
          && o->tio.entity->tio.BLOCK && o->tio.entity->tio.BLOCK->name)
        {
          int isnew = 0;
          char *u8 = dwg_string_utf8 (o->tio.entity->tio.BLOCK->name, &isnew);
          if (u8 && !strncmp (u8, prefix, len))
            {
              const int n = atoi (&u8[len]);
              if (n > num)
                num = n;
            }
          if (isnew)
            free (u8);
        }
    }
  return num + 1;
}

/********************************************************************
 * TABLE cells, after the ActiveX Table methods. row and col are     *
 * 0-based. The pre-r2010 cells and the r2010+ table content are     *
 * kept in sync, and the setters recompute the anonymous *T block.   *
 ********************************************************************/

/* AcCellProperty override flags of the r2010+ cell formats */
#define TABLE_PROP_ALIGNMENT 0x10
#define TABLE_PROP_CONTENTCOLOR 0x20
#define TABLE_PROP_TEXTSTYLE 0x40
#define TABLE_PROP_TEXTHEIGHT 0x80
#define TABLE_PROP_BGCOLOR 0x200
/* AcGridProperty override flags of the r2010+ grid formats */
#define TABLE_GRID_LINEWEIGHT 0x2
#define TABLE_GRID_COLOR 0x8
#define TABLE_GRID_VISIBILITY 0x10
/* The pre-r2010 cell_flag_override flags. The grid flags are for the top
   edge, shifted by the edge e: 0 top, 1 right, 2 bottom, 3 left. */
#define TABLE_OVR_ALIGNMENT 0x01
#define TABLE_OVR_BGFILLNONE 0x02
#define TABLE_OVR_BGCOLOR 0x04
#define TABLE_OVR_CONTENTCOLOR 0x08
#define TABLE_OVR_TEXTSTYLE 0x10
#define TABLE_OVR_TEXTHEIGHT 0x20
#define TABLE_OVR_GRIDCOLOR 0x40
#define TABLE_OVR_GRIDLINEWT 0x400
#define TABLE_OVR_GRIDVISIBLE 0x4000

/* The format of a cell content */
typedef struct
{
  double height;
  BITCODE_BS alignment;
  BITCODE_RLL text_style; /* the absolute handle */
  Dwg_Color color;
} Table_Format;

/* The grid line of a cell edge */
typedef struct
{
  int visible;
  int overridden; /* the color or lineweight of the cell */
  Dwg_Color color;
  BITCODE_BSd linewt;
} Table_Edge;

typedef struct
{
  double x1, y1, x2, y2;
  Dwg_Color color;
  BITCODE_BSd linewt;
} Table_Line;

typedef struct
{
  dwg_point_3d pt;
  double width;
  double height;
  BITCODE_BS attachment;
  BITCODE_RLL style;
  Dwg_Color color;
  char *text;
} Table_Text;

static Dwg_Data *
table_dwg (const Dwg_Entity_TABLE *restrict t)
{
  return t && t->parent ? t->parent->dwg : NULL;
}

/* With the pre-r2010 cells */
static int
table_has_old (const Dwg_Entity_TABLE *restrict t)
{
  return t->cells && t->row_heights && t->col_widths && t->num_rows
         && t->num_cols
         && t->num_cells == (unsigned long)t->num_rows * t->num_cols;
}

/* With the r2010+ table content */
static int
table_has_new (const Dwg_Entity_TABLE *restrict t)
{
  return t->tdata.rows && t->tdata.cols && t->tdata.num_rows
         && t->tdata.num_cols;
}

static BITCODE_BL
table_nrows (const Dwg_Entity_TABLE *restrict t)
{
  if (table_has_old (t))
    return t->num_rows;
  return table_has_new (t) ? t->tdata.num_rows : 0;
}

static BITCODE_BL
table_ncols (const Dwg_Entity_TABLE *restrict t)
{
  if (table_has_old (t))
    return t->num_cols;
  return table_has_new (t) ? t->tdata.num_cols : 0;
}

static Dwg_TABLE_Cell *
table_old_cell (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL r,
                const BITCODE_BL c)
{
  if (!table_has_old (t) || r >= t->num_rows || c >= t->num_cols)
    return NULL;
  return &t->cells[(unsigned long)r * t->num_cols + c];
}

static Dwg_TableCell *
table_new_cell (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL r,
                const BITCODE_BL c)
{
  Dwg_TableRow *row;
  if (!table_has_new (t) || r >= t->tdata.num_rows)
    return NULL;
  row = &t->tdata.rows[r];
  if (!row->cells || c >= row->num_cells)
    return NULL;
  return &row->cells[c];
}

/* 0 if the table has this cell */
static int
table_check (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL row,
             const BITCODE_BL col)
{
  if (!table_dwg (t))
    {
      LOG_ERROR ("Invalid TABLE");
      return DWG_ERR_INVALIDTYPE;
    }
  if (row >= table_nrows (t) || col >= table_ncols (t))
    {
      LOG_ERROR ("Invalid TABLE cell %u, %u", (unsigned)row, (unsigned)col);
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  return 0;
}

static double
table_row_height (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL r)
{
  return table_has_old (t) ? t->row_heights[r] : t->tdata.rows[r].height;
}

static double
table_col_width (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL c)
{
  return table_has_old (t) ? t->col_widths[c] : t->tdata.cols[c].width;
}

static Dwg_Object_TABLESTYLE *
table_style (const Dwg_Entity_TABLE *restrict t)
{
  Dwg_Data *dwg = table_dwg (t);
  Dwg_Object *o
      = dwg && t->tablestyle ? dwg_ref_object (dwg, t->tablestyle) : NULL;
  if (o && o->fixedtype == DWG_TYPE_TABLESTYLE && o->tio.object)
    return o->tio.object->tio.TABLESTYLE;
  return NULL;
}

/* A decoded, not shared ref */
static void
table_free_ref (BITCODE_H ref)
{
  if (ref && !ref->handleref.is_global)
    free (ref);
}

/* A color without strings */
static void
table_copy_color (Dwg_Color *restrict dst, const Dwg_Color *restrict src)
{
  unsigned method = src->method ? (unsigned)src->method : src->rgb >> 24;
  BITCODE_BSd index = src->index;
  BITCODE_BL rgb = src->rgb & 0xffffff;
  if (method < 0xc0 || method > 0xc8)
    method = index == 256 ? 0xc0 : index == 0 ? 0xc1 : 0xc3;
  if (method == 0xc0)
    index = 256;
  else if (method == 0xc1)
    index = 0;
  else if (method == 0xc3)
    rgb = index & 0xff;
  else if (method != 0xc2)
    rgb = 0;
  memset (dst, 0, sizeof (Dwg_Color));
  dst->index = index;
  dst->method = (Dwg_Color_Method)method;
  dst->rgb = ((BITCODE_BL)method << 24) | rgb;
}

static int
table_color_eq (const Dwg_Color *restrict a, const Dwg_Color *restrict b)
{
  return a->index == b->index && a->rgb == b->rgb;
}

/* The margins, from the overrides or the table style */
static double
table_margin (const Dwg_Entity_TABLE *restrict t,
              const Dwg_Object_TABLESTYLE *restrict sty, const int vert)
{
  const BITCODE_BL flag = vert ? 0x10 : 0x8;
  const Dwg_CellStyle *fcs = &t->fdata.cellstyle;
  if (t->has_table_overrides && (t->table_flag_override & flag))
    return vert ? t->vert_cell_margin : t->horiz_cell_margin;
  if (table_has_new (t) && fcs->data_flags && fcs->margin_override_flags)
    return vert ? fcs->vert_margin : fcs->horiz_margin;
  if (sty)
    {
      const double m = vert ? sty->vert_cell_margin : sty->horiz_cell_margin;
      if (m > 0.0)
        return m;
      if (sty->sty.cellstyle.margin_override_flags)
        return vert ? sty->sty.cellstyle.vert_margin
                    : sty->sty.cellstyle.horiz_margin;
    }
  return 0.06;
}

/* The row style of the row: 1 title, 2 header, 3 data */
static int
table_row_kind (const Dwg_Entity_TABLE *restrict t,
                const Dwg_Object_TABLESTYLE *restrict sty, const BITCODE_BL r)
{
  int title, header;
  if (table_has_new (t) && r < t->tdata.num_rows)
    {
      const BITCODE_BL id = t->tdata.rows[r].style_id;
      if (id >= 1 && id <= 3)
        return (int)id;
    }
  if (t->has_table_overrides && (t->table_flag_override & 1))
    title = t->title_suppressed ? 0 : 1;
  else
    title = sty && sty->is_title_suppressed ? 0 : 1;
  if (t->has_table_overrides && (t->table_flag_override & 2))
    header = t->header_suppressed ? 0 : 1;
  else
    header = sty && sty->is_header_suppressed ? 0 : 1;
  if (title && r == 0)
    return 1;
  if (header && r == (BITCODE_BL)title)
    return 2;
  return 3;
}

static const Dwg_TABLESTYLE_rowstyle *
table_rowstyle (const Dwg_Object_TABLESTYLE *restrict sty, const int kind)
{
  const Dwg_TABLESTYLE_rowstyle *rs = kind == 1   ? &sty->title_rowstyle
                                      : kind == 2 ? &sty->header_rowstyle
                                                  : &sty->data_rowstyle;
  // a decoded r2010+ style has only its cell styles
  return rs->text_height > 0.0 ? rs : NULL;
}

static const Dwg_CellStyle *
table_style_cellstyle (const Dwg_Object_TABLESTYLE *restrict sty,
                       const int kind)
{
  BITCODE_BL i;
  for (i = 0; sty->cellstyles && i < sty->num_cellstyles; i++)
    if (sty->cellstyles[i].id == (BITCODE_BL)kind)
      return &sty->cellstyles[i].cellstyle;
  return NULL;
}

static void
table_apply_format (Table_Format *restrict f,
                    const Dwg_ContentFormat *restrict cf,
                    const BITCODE_BL flags)
{
  if ((flags & TABLE_PROP_ALIGNMENT) && cf->cell_alignment >= 1
      && cf->cell_alignment <= 9)
    f->alignment = (BITCODE_BS)cf->cell_alignment;
  if (flags & TABLE_PROP_CONTENTCOLOR)
    table_copy_color (&f->color, &cf->content_color);
  if ((flags & TABLE_PROP_TEXTSTYLE) && cf->text_style
      && cf->text_style->absolute_ref)
    f->text_style = cf->text_style->absolute_ref;
  if ((flags & TABLE_PROP_TEXTHEIGHT) && cf->text_height > 0.0)
    f->height = cf->text_height;
}

/* The format of the cell content, from the table style and the cell
   overrides */
static void
table_cell_format (const Dwg_Entity_TABLE *restrict t,
                   const Dwg_Object_TABLESTYLE *restrict sty,
                   const BITCODE_BL r, const BITCODE_BL c,
                   Table_Format *restrict f)
{
  const int kind = table_row_kind (t, sty, r);
  const Dwg_TABLE_Cell *oc = table_old_cell (t, r, c);
  const Dwg_TableCell *nc = table_new_cell (t, r, c);
  Dwg_Data *dwg = table_dwg (t);
  f->height = 0.18;
  f->alignment = kind == 3 ? 2 : 5;
  f->text_style = 0;
  table_set_color (&f->color, 0, 0xc1000000);
  if (sty)
    {
      const Dwg_TABLESTYLE_rowstyle *rs = table_rowstyle (sty, kind);
      const Dwg_CellStyle *cs = table_style_cellstyle (sty, kind);
      if (rs)
        {
          f->height = rs->text_height;
          if (rs->text_alignment >= 1 && rs->text_alignment <= 9)
            f->alignment = rs->text_alignment;
          if (rs->text_style)
            f->text_style = rs->text_style->absolute_ref;
          table_copy_color (&f->color, &rs->text_color);
        }
      else if (cs)
        table_apply_format (f, &cs->content_format, 0xffffffff);
    }
  if (oc)
    {
      const BITCODE_BL flags
          = oc->additional_data_flag ? oc->cell_flag_override : 0;
      if ((flags & TABLE_OVR_ALIGNMENT) && oc->cell_alignment >= 1
          && oc->cell_alignment <= 9)
        f->alignment = oc->cell_alignment;
      if (flags & TABLE_OVR_CONTENTCOLOR)
        table_copy_color (&f->color, &oc->content_color);
      if ((flags & TABLE_OVR_TEXTSTYLE) && oc->text_style
          && oc->text_style->absolute_ref)
        f->text_style = oc->text_style->absolute_ref;
      if ((flags & TABLE_OVR_TEXTHEIGHT) && oc->text_height > 0.0)
        f->height = oc->text_height;
    }
  else if (nc)
    {
      if (nc->cellstyle.data_flags)
        table_apply_format (
            f, &nc->cellstyle.content_format,
            nc->cellstyle.property_override_flags
                | nc->cellstyle.content_format.property_override_flags);
      if (nc->cell_contents && nc->num_cell_contents
          && nc->cell_contents[0].has_content_format_overrides)
        table_apply_format (
            f, &nc->cell_contents[0].content_format,
            nc->cell_contents[0].content_format.property_override_flags);
    }
  if (!f->text_style && dwg && dwg->header_vars.TEXTSTYLE)
    f->text_style = dwg->header_vars.TEXTSTYLE->absolute_ref;
}

/* The pre-r2010 grid fields of the edge */
static void
table_old_edge (Dwg_TABLE_Cell *restrict oc, const int e,
                Dwg_Color **colorp, BITCODE_BS **linewtp,
                BITCODE_BS **visiblep)
{
  switch (e)
    {
    case 0:
      *colorp = &oc->top_grid_color;
      *linewtp = &oc->top_grid_linewt;
      *visiblep = &oc->top_visibility;
      break;
    case 1:
      *colorp = &oc->right_grid_color;
      *linewtp = &oc->right_grid_linewt;
      *visiblep = &oc->right_visibility;
      break;
    case 2:
      *colorp = &oc->bottom_grid_color;
      *linewtp = &oc->bottom_grid_linewt;
      *visiblep = &oc->bottom_visibility;
      break;
    default:
      *colorp = &oc->left_grid_color;
      *linewtp = &oc->left_grid_linewt;
      *visiblep = &oc->left_visibility;
      break;
    }
}

/* The pre-r2010 cell sharing the edge e (0 top, 1 right, 2 bottom, 3 left)
   with the cell, or NULL */
static Dwg_TABLE_Cell *
table_old_neighbor (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL r,
                    const BITCODE_BL c, const int e)
{
  switch (e)
    {
    case 0:
      return r ? table_old_cell (t, r - 1, c) : NULL;
    case 1:
      return table_old_cell (t, r, c + 1);
    case 2:
      return table_old_cell (t, r + 1, c);
    default:
      return c ? table_old_cell (t, r, c - 1) : NULL;
    }
}

/* Stores the grid overrides of the shared edge e in the pre-r2010 cell, as
   AutoCAD: both cells flag the edge, the neighbor marks it as virtual, and
   moves its overrides of it to the cell. */
static void
table_old_own_edge (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL r,
                    const BITCODE_BL c, Dwg_TABLE_Cell *restrict oc,
                    const int e)
{
  static const BITCODE_BL props[3]
      = { TABLE_OVR_GRIDCOLOR, TABLE_OVR_GRIDLINEWT, TABLE_OVR_GRIDVISIBLE };
  Dwg_TABLE_Cell *nb = table_old_neighbor (t, r, c, e);
  oc->flags |= 1U << e;
  oc->virtual_edge_flag &= ~(1U << e);
  if (nb)
    {
      const int o = (e + 2) % 4;
      Dwg_Color *ncolor, *ocolor;
      BITCODE_BS *nlinewt, *olinewt, *nvisible, *ovisible;
      int p;
      table_old_edge (nb, o, &ncolor, &nlinewt, &nvisible);
      table_old_edge (oc, e, &ocolor, &olinewt, &ovisible);
      for (p = 0; p < 3; p++)
        if (nb->cell_flag_override & (props[p] << o))
          {
            if (!(oc->cell_flag_override & (props[p] << e)))
              {
                oc->cell_flag_override |= props[p] << e;
                oc->additional_data_flag = 1;
                if (p == 0)
                  table_copy_color (ocolor, ncolor);
                else if (p == 1)
                  *olinewt = *nlinewt;
                else
                  *ovisible = *nvisible;
              }
            nb->cell_flag_override &= ~(props[p] << o);
          }
      nb->flags |= 1U << o;
      nb->virtual_edge_flag |= 1U << o;
      nb->additional_data_flag = 1;
    }
}

/* The edge e (0 top, 1 right, 2 bottom, 3 left) of the cell, from the table
   style and the cell overrides. outer for an edge of the table. */
static void
table_cell_edge (const Dwg_Entity_TABLE *restrict t,
                 const Dwg_Object_TABLESTYLE *restrict sty, const BITCODE_BL r,
                 const BITCODE_BL c, const int e, const int outer,
                 Table_Edge *restrict edge)
{
  const BITCODE_BL mask = 1U << e;
  Dwg_TABLE_Cell *oc = table_old_cell (t, r, c);
  const Dwg_TableCell *nc = table_new_cell (t, r, c);
  BITCODE_BL i;
  edge->visible = 1;
  edge->overridden = 0;
  table_set_color (&edge->color, 0, 0xc1000000);
  edge->linewt = -2;
  if (sty)
    {
      const int kind = table_row_kind (t, sty, r);
      const Dwg_TABLESTYLE_rowstyle *rs = table_rowstyle (sty, kind);
      const Dwg_CellStyle *cs = table_style_cellstyle (sty, kind);
      if (rs)
        {
          const Dwg_TABLESTYLE_border *b;
          if (e == 0)
            b = outer ? &rs->top_border : &rs->hor_border;
          else if (e == 2)
            b = outer ? &rs->bot_border : &rs->hor_border;
          else if (e == 3)
            b = outer ? &rs->left_border : &rs->vert_border;
          else
            b = outer ? &rs->right_border : &rs->vert_border;
          edge->visible = b->visible ? 1 : 0;
          table_copy_color (&edge->color, &b->color);
          edge->linewt = b->linewt;
        }
      else if (cs)
        {
          // the inside borders: 0x10 vertical, 0x20 horizontal
          const BITCODE_BL smask = outer ? mask : (e & 1) ? 0x10 : 0x20;
          for (i = 0; cs->borders && i < cs->num_borders; i++)
            if (cs->borders[i].index_mask == smask)
              {
                edge->visible = cs->borders[i].visible ? 0 : 1;
                table_copy_color (&edge->color, &cs->borders[i].color);
                edge->linewt = (BITCODE_BSd)cs->borders[i].linewt;
              }
        }
    }
  if (oc)
    {
      BITCODE_BL flags
          = oc->additional_data_flag ? oc->cell_flag_override : 0;
      Dwg_Color *color;
      BITCODE_BS *linewt, *visible;
      int oe = e;
      // a virtual edge has the overrides of the neighbor
      if (oc->virtual_edge_flag & mask)
        {
          Dwg_TABLE_Cell *nb = table_old_neighbor (t, r, c, e);
          if (nb)
            {
              oc = nb;
              oe = (e + 2) % 4;
              flags = nb->additional_data_flag ? nb->cell_flag_override : 0;
            }
        }
      table_old_edge (oc, oe, &color, &linewt, &visible);
      if (flags & (TABLE_OVR_GRIDVISIBLE << oe))
        edge->visible = *visible ? 1 : 0;
      if (flags & (TABLE_OVR_GRIDCOLOR << oe))
        table_copy_color (&edge->color, color);
      if (flags & (TABLE_OVR_GRIDLINEWT << oe))
        edge->linewt = (BITCODE_BSd)*linewt;
      if (flags & ((TABLE_OVR_GRIDCOLOR | TABLE_OVR_GRIDLINEWT) << oe))
        edge->overridden = 1;
    }
  else if (nc && nc->cellstyle.data_flags)
    {
      const Dwg_CellStyle *cs = &nc->cellstyle;
      for (i = 0; cs->borders && i < cs->num_borders; i++)
        if (cs->borders[i].index_mask == mask)
          {
            const Dwg_GridFormat *b = &cs->borders[i];
            if (b->border_overrides & TABLE_GRID_VISIBILITY)
              edge->visible = b->visible ? 0 : 1;
            if (b->border_overrides & TABLE_GRID_COLOR)
              table_copy_color (&edge->color, &b->color);
            if (b->border_overrides & TABLE_GRID_LINEWEIGHT)
              edge->linewt = (BITCODE_BSd)b->linewt;
            if (b->border_overrides
                & (TABLE_GRID_COLOR | TABLE_GRID_LINEWEIGHT))
              edge->overridden = 1;
          }
    }
}

/* Converts a T string to a malloced UTF-8 string */
static char *
table_T_u8dup (const BITCODE_T s)
{
  int isnew = 0;
  char *u8;
  if (!s)
    return NULL;
  u8 = dwg_string_utf8 (s, &isnew);
  if (!u8 || isnew)
    return u8;
  return strdup (u8);
}

/* The UTF-8 text of a value, malloced */
static char *
table_value_u8 (const Dwg_TABLE_value *restrict v)
{
  char buf[64];
  if (!bit_empty_T (v->value_string))
    return table_T_u8dup (v->value_string);
  if ((v->data_type == 4 || v->data_type == 512) && v->data_date
      && v->data_size >= 2)
    {
      const unsigned char *b = (const unsigned char *)v->data_date;
      const size_t n = v->data_size / 2;
      size_t i;
      char *u8;
      BITCODE_TU tu = (BITCODE_TU)calloc (n + 1, sizeof (BITCODE_RS));
      if (!tu)
        return NULL;
      for (i = 0; i < n; i++)
        tu[i] = (BITCODE_RS)(b[2 * i] | (b[2 * i + 1] << 8));
      u8 = bit_TU_to_utf8 (tu);
      free (tu);
      return u8;
    }
  if (v->data_type == 4 && v->data_string)
    return table_T_u8dup (v->data_string);
  if (v->data_type == 1)
    {
      snprintf (buf, sizeof (buf), "%d", (int)(int32_t)v->data_long);
      return strdup (buf);
    }
  if (v->data_type == 2)
    {
      snprintf (buf, sizeof (buf), "%g", v->data_double);
      return strdup (buf);
    }
  return NULL;
}

/* The UTF-8 text of the cell, malloced, or NULL */
static char *
table_cell_text (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL r,
                 const BITCODE_BL c)
{
  const Dwg_TABLE_Cell *oc = table_old_cell (t, r, c);
  const Dwg_TableCell *nc;
  if (oc)
    {
      if (oc->type != 1)
        return NULL;
      if (!bit_empty_T (oc->text_value))
        return table_T_u8dup (oc->text_value);
      return table_value_u8 (&oc->value);
    }
  nc = table_new_cell (t, r, c);
  if (nc && nc->cell_contents && nc->num_cell_contents
      && nc->cell_contents[0].type == 1)
    return table_value_u8 (&nc->cell_contents[0].value);
  return NULL;
}

static void
table_free_value (Dwg_TABLE_value *restrict v)
{
  free (v->data_string);
  free (v->data_date);
  free (v->format_string);
  free (v->value_string);
  table_free_ref (v->data_handle);
  memset (v, 0, sizeof (Dwg_TABLE_value));
}

/* The UTF-16LE bytes of the UTF-8 text, with the terminating zero */
static BITCODE_TF
table_utf16le (const char *restrict u8, BITCODE_BL *restrict sizep)
{
  BITCODE_TU tu = bit_utf8_to_TU ((char *)u8, 0);
  size_t n = 0, i;
  unsigned char *b;
  while (tu && tu[n])
    n++;
  b = (unsigned char *)calloc (n * 2 + 2, 1);
  if (b)
    for (i = 0; i < n; i++)
      {
        b[2 * i] = tu[i] & 0xff;
        b[2 * i + 1] = tu[i] >> 8;
      }
  free (tu);
  *sizep = b ? (BITCODE_BL)(n * 2 + 2) : 0;
  return (BITCODE_TF)b;
}

/* Sets the value with its UTF-8 text. The strings only when they are
   written and freed with this version. */
static void
table_set_value (Dwg_TABLE_value *restrict v, const BITCODE_BL data_type,
                 const int32_t lvalue, const double dvalue,
                 const char *restrict text, const int with_strings)
{
  if (with_strings)
    table_free_value (v);
  v->data_type = data_type;
  v->data_long = (BITCODE_BL)lvalue;
  v->data_double = dvalue;
  v->unit_type = 0;
  v->format_flags = data_type == 4 && *text ? 6 : 2;
  v->data_size = 0;
  if (!with_strings)
    return;
  if (data_type == 4)
    v->data_date = table_utf16le (text, &v->data_size);
  v->value_string = bit_utf8_to_T (text);
}

static void
table_free_cellstyle (Dwg_CellStyle *restrict cs)
{
  BITCODE_BL i;
  for (i = 0; cs->borders && i < cs->num_borders; i++)
    table_free_ref (cs->borders[i].ltype);
  free (cs->borders);
  free (cs->content_format.value_format_string);
  table_free_ref (cs->content_format.text_style);
  memset (cs, 0, sizeof (Dwg_CellStyle));
}

static void
table_free_customdata (Dwg_TABLE_CustomDataItem *items, const BITCODE_BL n)
{
  BITCODE_BL i;
  for (i = 0; items && i < n; i++)
    {
      free (items[i].name);
      table_free_value (&items[i].value);
    }
  free (items);
}

static void
table_free_old_cell (Dwg_TABLE_Cell *restrict cell)
{
  BITCODE_BL i;
  free (cell->text_value);
  table_free_value (&cell->value);
  for (i = 0; cell->attr_defs && i < cell->num_attr_defs; i++)
    {
      free (cell->attr_defs[i].text);
      table_free_ref (cell->attr_defs[i].attdef);
    }
  free (cell->attr_defs);
  table_free_ref (cell->text_style);
  table_free_ref (cell->block_handle);
  memset (cell, 0, sizeof (Dwg_TABLE_Cell));
}

static void
table_free_new_content (Dwg_TableCellContent *restrict cc)
{
  BITCODE_BL i;
  table_free_value (&cc->value);
  table_free_ref (cc->handle);
  for (i = 0; cc->attrs && i < cc->num_attrs; i++)
    {
      free (cc->attrs[i].value);
      table_free_ref (cc->attrs[i].attdef);
    }
  free (cc->attrs);
  free (cc->content_format.value_format_string);
  table_free_ref (cc->content_format.text_style);
  memset (cc, 0, sizeof (Dwg_TableCellContent));
}

static void
table_free_new_cell (Dwg_TableCell *restrict cell)
{
  BITCODE_BL i;
  free (cell->tooltip);
  table_free_customdata (cell->customdata_items, cell->num_customdata_items);
  table_free_ref (cell->data_link);
  for (i = 0; cell->cell_contents && i < cell->num_cell_contents; i++)
    table_free_new_content (&cell->cell_contents[i]);
  free (cell->cell_contents);
  table_free_cellstyle (&cell->cellstyle);
  table_free_ref (cell->tablegeometry);
  free (cell->geometry);
  memset (cell, 0, sizeof (Dwg_TableCell));
}

static void
table_free_new_row (Dwg_TableRow *restrict row)
{
  BITCODE_BL i;
  for (i = 0; row->cells && i < row->num_cells; i++)
    table_free_new_cell (&row->cells[i]);
  free (row->cells);
  table_free_customdata (row->customdata_items, row->num_customdata_items);
  table_free_cellstyle (&row->cellstyle);
  memset (row, 0, sizeof (Dwg_TableRow));
}

static void
table_free_new_col (Dwg_TableDataColumn *restrict col)
{
  free (col->name);
  table_free_customdata (col->customdata_items, col->num_customdata_items);
  table_free_cellstyle (&col->cellstyle);
  memset (col, 0, sizeof (Dwg_TableDataColumn));
}

/* After moving the cells, rows or columns */
static void
table_fix_parents (Dwg_Entity_TABLE *restrict t)
{
  BITCODE_BL r, c, i, j;
  unsigned long k;
  for (k = 0; t->cells && k < t->num_cells; k++)
    {
      t->cells[k].parent = t;
      for (i = 0; t->cells[k].attr_defs && i < t->cells[k].num_attr_defs; i++)
        t->cells[k].attr_defs[i].parent = &t->cells[k];
    }
  for (c = 0; t->tdata.cols && c < t->tdata.num_cols; c++)
    {
      Dwg_TableDataColumn *col = &t->tdata.cols[c];
      col->parent = &t->tdata;
      for (i = 0; col->cellstyle.borders && i < col->cellstyle.num_borders;
           i++)
        col->cellstyle.borders[i].parent = &col->cellstyle;
    }
  for (r = 0; t->tdata.rows && r < t->tdata.num_rows; r++)
    {
      Dwg_TableRow *row = &t->tdata.rows[r];
      row->parent = &t->tdata;
      for (i = 0; row->cellstyle.borders && i < row->cellstyle.num_borders;
           i++)
        row->cellstyle.borders[i].parent = &row->cellstyle;
      for (c = 0; row->cells && c < row->num_cells; c++)
        {
          Dwg_TableCell *cell = &row->cells[c];
          cell->row_parent = row;
          for (i = 0;
               cell->cellstyle.borders && i < cell->cellstyle.num_borders; i++)
            cell->cellstyle.borders[i].parent = &cell->cellstyle;
          for (i = 0; cell->customdata_items && i < cell->num_customdata_items;
               i++)
            cell->customdata_items[i].cell_parent = cell;
          for (i = 0; cell->cell_contents && i < cell->num_cell_contents; i++)
            {
              Dwg_TableCellContent *cc = &cell->cell_contents[i];
              cc->parent = cell;
              for (j = 0; cc->attrs && j < cc->num_attrs; j++)
                cc->attrs[j].parent = cc;
            }
        }
    }
  for (i = 0; t->fdata.merged_cells && i < t->fdata.num_merged_cells; i++)
    t->fdata.merged_cells[i].parent = &t->fdata;
}

static void
table_init_old_cell (Dwg_Data *restrict dwg, Dwg_Entity_TABLE *restrict t,
                     Dwg_TABLE_Cell *restrict cell)
{
  memset (cell, 0, sizeof (Dwg_TABLE_Cell));
  cell->parent = t;
  cell->type = 1; // text
  cell->merged_width_flag = 1;
  cell->merged_height_flag = 1;
  cell->text_value = dwg_add_u8_input (dwg, "");
}

/* The merged regions, malloced */
static BITCODE_BL
table_get_merges (const Dwg_Entity_TABLE *restrict t,
                  Dwg_FormattedTableMerged **restrict mp)
{
  BITCODE_BL n = 0, r, c;
  Dwg_FormattedTableMerged *m = NULL;
  *mp = NULL;
  if (table_has_old (t))
    {
      for (r = 0; r < t->num_rows; r++)
        for (c = 0; c < t->num_cols; c++)
          {
            const Dwg_TABLE_Cell *cell
                = &t->cells[(unsigned long)r * t->num_cols + c];
            if (!cell->is_merged_value
                && (cell->merged_width_flag > 1
                    || cell->merged_height_flag > 1))
              {
                Dwg_FormattedTableMerged *mm
                    = (Dwg_FormattedTableMerged *)realloc (
                        m, (n + 1) * sizeof (Dwg_FormattedTableMerged));
                if (!mm)
                  break;
                m = mm;
                memset (&m[n], 0, sizeof (Dwg_FormattedTableMerged));
                m[n].top_row = r;
                m[n].left_col = c;
                m[n].bottom_row = r + (cell->merged_height_flag
                                           ? cell->merged_height_flag - 1
                                           : 0);
                m[n].right_col = c + (cell->merged_width_flag
                                          ? cell->merged_width_flag - 1
                                          : 0);
                if (m[n].bottom_row >= t->num_rows)
                  m[n].bottom_row = t->num_rows - 1;
                if (m[n].right_col >= t->num_cols)
                  m[n].right_col = t->num_cols - 1;
                n++;
              }
          }
    }
  else if (table_has_new (t) && t->fdata.merged_cells
           && t->fdata.num_merged_cells)
    {
      m = (Dwg_FormattedTableMerged *)calloc (
          t->fdata.num_merged_cells, sizeof (Dwg_FormattedTableMerged));
      if (m)
        {
          n = t->fdata.num_merged_cells;
          memcpy (m, t->fdata.merged_cells,
                  n * sizeof (Dwg_FormattedTableMerged));
        }
    }
  *mp = m;
  return n;
}

/* Replaces the merged regions in both representations */
static void
table_put_merges (Dwg_Entity_TABLE *restrict t,
                  const Dwg_FormattedTableMerged *restrict m,
                  const BITCODE_BL n)
{
  const BITCODE_BL nr = table_nrows (t), nc = table_ncols (t);
  BITCODE_BL i, r, c, valid = 0;
  if (table_has_old (t))
    {
      unsigned long k;
      for (k = 0; k < t->num_cells; k++)
        {
          t->cells[k].is_merged_value = 0;
          t->cells[k].merged_width_flag = 1;
          t->cells[k].merged_height_flag = 1;
        }
    }
  if (table_has_new (t))
    {
      free (t->fdata.merged_cells);
      t->fdata.merged_cells = NULL;
      t->fdata.num_merged_cells = 0;
      if (n)
        t->fdata.merged_cells = (Dwg_FormattedTableMerged *)calloc (
            n, sizeof (Dwg_FormattedTableMerged));
    }
  for (i = 0; i < n; i++)
    {
      if (m[i].top_row > m[i].bottom_row || m[i].left_col > m[i].right_col
          || m[i].bottom_row >= nr || m[i].right_col >= nc
          || (m[i].top_row == m[i].bottom_row
              && m[i].left_col == m[i].right_col))
        continue;
      if (table_has_old (t))
        {
          for (r = m[i].top_row; r <= m[i].bottom_row; r++)
            for (c = m[i].left_col; c <= m[i].right_col; c++)
              t->cells[(unsigned long)r * t->num_cols + c].is_merged_value
                  = 1;
          {
            Dwg_TABLE_Cell *tl
                = &t->cells[(unsigned long)m[i].top_row * t->num_cols
                            + m[i].left_col];
            tl->is_merged_value = 0;
            tl->merged_width_flag = m[i].right_col - m[i].left_col + 1;
            tl->merged_height_flag = m[i].bottom_row - m[i].top_row + 1;
          }
        }
      if (t->fdata.merged_cells)
        {
          t->fdata.merged_cells[valid] = m[i];
          t->fdata.merged_cells[valid].parent = &t->fdata;
          t->fdata.num_merged_cells = valid + 1;
        }
      valid++;
    }
}

/* The cell index of the top left cell of the merged region of each cell,
   malloced */
static unsigned long *
table_owners (const Dwg_Entity_TABLE *restrict t, const BITCODE_BL nr,
              const BITCODE_BL nc)
{
  Dwg_FormattedTableMerged *m;
  const BITCODE_BL n = table_get_merges (t, &m);
  unsigned long *own
      = (unsigned long *)malloc ((size_t)nr * nc * sizeof (unsigned long));
  unsigned long k;
  BITCODE_BL i, r, c;
  if (own)
    {
      for (k = 0; k < (unsigned long)nr * nc; k++)
        own[k] = k;
      for (i = 0; i < n; i++)
        if (m[i].top_row <= m[i].bottom_row && m[i].bottom_row < nr
            && m[i].left_col <= m[i].right_col && m[i].right_col < nc)
          for (r = m[i].top_row; r <= m[i].bottom_row; r++)
            for (c = m[i].left_col; c <= m[i].right_col; c++)
              own[(unsigned long)r * nc + c]
                  = (unsigned long)m[i].top_row * nc + m[i].left_col;
    }
  free (m);
  return own;
}

/* Appends the grid line, or extends the last collinear one */
static int
table_push_line (Table_Line **restrict linesp, unsigned *restrict nump,
                 const double x1, const double y1, const double x2,
                 const double y2, const Table_Edge *restrict e)
{
  Table_Line *l;
  if (*nump)
    {
      l = &(*linesp)[*nump - 1];
      if (l->x2 == x1 && l->y2 == y1
          && ((l->y1 == l->y2 && y1 == y2) || (l->x1 == l->x2 && x1 == x2))
          && l->linewt == e->linewt && table_color_eq (&l->color, &e->color))
        {
          l->x2 = x2;
          l->y2 = y2;
          return 0;
        }
    }
  l = (Table_Line *)realloc (*linesp, (*nump + 1) * sizeof (Table_Line));
  if (!l)
    return DWG_ERR_OUTOFMEM;
  *linesp = l;
  l = &l[*nump];
  l->x1 = x1;
  l->y1 = y1;
  l->x2 = x2;
  l->y2 = y2;
  l->color = e->color;
  l->linewt = e->linewt;
  (*nump)++;
  return 0;
}

static int
table_push_index (BITCODE_BL **restrict ap, unsigned *restrict np,
                  const BITCODE_BL index)
{
  BITCODE_BL *a = (BITCODE_BL *)realloc (*ap, (*np + 1) * sizeof (BITCODE_BL));
  if (!a)
    return DWG_ERR_OUTOFMEM;
  a[*np] = index;
  *ap = a;
  (*np)++;
  return 0;
}

/* Removes an entity of the table block. Its handle is not used anymore. */
static void
table_drop_entity (Dwg_Data *restrict dwg, Dwg_Object *restrict o)
{
  LOG_TRACE ("Drop table block entity %s " FORMAT_HV "\n", o->name,
             o->handle.value);
  dwg_free_object (o);
  o->parent = dwg;
  o->supertype = DWG_SUPERTYPE_OBJECT;
  o->fixedtype = DWG_TYPE_FREED;
  o->type = DWG_TYPE_FREED;
  o->handle.value = 0;
}

/* Links the kept entities as the only ones of the block */
static void
table_relink_block (Dwg_Data *restrict dwg,
                    Dwg_Object_BLOCK_HEADER *restrict blk,
                    const BITCODE_BL *restrict keep, const unsigned nkeep)
{
  BITCODE_BL i;
  unsigned k;
  for (i = 0; blk->entities && i < blk->num_owned; i++)
    table_free_ref (blk->entities[i]);
  free (blk->entities);
  blk->entities = NULL;
  blk->num_owned = 0;
  if (blk->last_entity != blk->first_entity)
    table_free_ref (blk->last_entity);
  table_free_ref (blk->first_entity);
  blk->first_entity = blk->last_entity = NULL;
  for (k = 0; k < nkeep; k++)
    {
      Dwg_Object *o = &dwg->object[keep[k]];
      Dwg_Object_Entity *ent = o->tio.entity;
      if (ent->next_entity != ent->prev_entity)
        table_free_ref (ent->next_entity);
      table_free_ref (ent->prev_entity);
      table_free_ref (ent->ownerhandle);
      ent->prev_entity = ent->next_entity = ent->ownerhandle = NULL;
      dwg_insert_entity (blk, o);
    }
}

static void
table_set_line (Dwg_Data *restrict dwg, Dwg_Object *restrict o,
                const Table_Line *restrict l)
{
  Dwg_Entity_LINE *line = o->tio.entity->tio.LINE;
  Dwg_Object_Entity *ent = o->tio.entity;
  (void)dwg;
  line->start.x = l->x1;
  line->start.y = l->y1;
  line->start.z = 0.0;
  line->end.x = l->x2;
  line->end.y = l->y2;
  line->end.z = 0.0;
  table_copy_color (&ent->color, &l->color);
  ent->ltype_flags = 1; // ByBlock
  ent->linewt = (BITCODE_RC)dxf_revcvt_lweight (l->linewt);
}

static void
table_set_mtext (Dwg_Data *restrict dwg, Dwg_Object *restrict o,
                 const Table_Text *restrict tx)
{
  Dwg_Entity_MTEXT *mtext = o->tio.entity->tio.MTEXT;
  Dwg_Object_Entity *ent = o->tio.entity;
  free (mtext->text);
  mtext->text = dwg_add_u8_input (dwg, tx->text);
  mtext->ins_pt.x = tx->pt.x;
  mtext->ins_pt.y = tx->pt.y;
  mtext->ins_pt.z = tx->pt.z;
  mtext->x_axis_dir.x = 1.0;
  mtext->x_axis_dir.y = 0.0;
  mtext->x_axis_dir.z = 0.0;
  mtext->rect_width = tx->width;
  mtext->text_height = tx->height;
  mtext->extents_height = tx->height;
  mtext->extents_width = tx->width;
  mtext->attachment = tx->attachment;
  if (tx->style)
    mtext->style = dwg_add_handleref (dwg, 5, tx->style, NULL);
  table_copy_color (&ent->color, &tx->color);
}

/* The grid line between two cells: hidden if one hides it, with the
   properties of the second cell if only it overrides them */
static void
table_join_edges (Table_Edge *restrict e1, const Table_Edge *restrict e2)
{
  const int visible = e1->visible && e2->visible;
  if (e2->overridden && !e1->overridden)
    *e1 = *e2;
  e1->visible = visible;
}

/* The grid lines and cell texts of the table */
static int
table_layout (const Dwg_Entity_TABLE *restrict t,
              Table_Line **restrict linesp, unsigned *restrict nlinesp,
              Table_Text **restrict textsp, unsigned *restrict ntextsp)
{
  const Dwg_Object_TABLESTYLE *sty = table_style (t);
  const BITCODE_BL nr = table_nrows (t), nc = table_ncols (t);
  const double hm = table_margin (t, sty, 0), vm = table_margin (t, sty, 1);
  double *xs = (double *)calloc (nc + 1, sizeof (double));
  double *ys = (double *)calloc (nr + 1, sizeof (double));
  unsigned long *own = table_owners (t, nr, nc);
  unsigned long o;
  BITCODE_BL r, c, k;
  int error = 0;
  if (!xs || !ys || !own)
    {
      free (xs);
      free (ys);
      free (own);
      return DWG_ERR_OUTOFMEM;
    }
  for (c = 0; c < nc; c++)
    xs[c + 1] = xs[c] + table_col_width (t, c);
  for (r = 0; r < nr; r++)
    ys[r + 1] = ys[r] - table_row_height (t, r);
  // the horizontal lines, at the top of row k
  for (k = 0; k <= nr && !error; k++)
    for (c = 0; c < nc && !error; c++)
      {
        Table_Edge e1, e2;
        memset (&e1, 0, sizeof (e1));
        if (k > 0 && k < nr
            && own[(unsigned long)(k - 1) * nc + c]
                   == own[(unsigned long)k * nc + c])
          continue; // inside a merged region
        if (k < nr)
          {
            o = own[(unsigned long)k * nc + c];
            table_cell_edge (t, sty, (BITCODE_BL)(o / nc),
                             (BITCODE_BL)(o % nc), 0, k == 0, &e1);
          }
        if (k > 0)
          {
            o = own[(unsigned long)(k - 1) * nc + c];
            table_cell_edge (t, sty, (BITCODE_BL)(o / nc),
                             (BITCODE_BL)(o % nc), 2, k == nr, &e2);
            if (k == nr)
              e1 = e2;
            else
              table_join_edges (&e1, &e2);
          }
        if (e1.visible)
          error = table_push_line (linesp, nlinesp, xs[c], ys[k], xs[c + 1],
                                   ys[k], &e1);
      }
  // the vertical lines, at the left of column k
  for (k = 0; k <= nc && !error; k++)
    for (r = 0; r < nr && !error; r++)
      {
        Table_Edge e1, e2;
        memset (&e1, 0, sizeof (e1));
        if (k > 0 && k < nc
            && own[(unsigned long)r * nc + k - 1]
                   == own[(unsigned long)r * nc + k])
          continue;
        if (k < nc)
          {
            o = own[(unsigned long)r * nc + k];
            table_cell_edge (t, sty, (BITCODE_BL)(o / nc),
                             (BITCODE_BL)(o % nc), 3, k == 0, &e1);
          }
        if (k > 0)
          {
            o = own[(unsigned long)r * nc + k - 1];
            table_cell_edge (t, sty, (BITCODE_BL)(o / nc),
                             (BITCODE_BL)(o % nc), 1, k == nc, &e2);
            if (k == nc)
              e1 = e2;
            else
              table_join_edges (&e1, &e2);
          }
        if (e1.visible)
          error = table_push_line (linesp, nlinesp, xs[k], ys[r], xs[k],
                                   ys[r + 1], &e1);
      }
  // the texts of the cells, or of the merged regions
  for (r = 0; r < nr && !error; r++)
    for (c = 0; c < nc && !error; c++)
      {
        const unsigned long i = (unsigned long)r * nc + c;
        BITCODE_BL r1 = r, c1 = c;
        Table_Format f;
        Table_Text *tx;
        double w, h;
        int col, row;
        char *text;
        if (own[i] != i)
          continue;
        text = table_cell_text (t, r, c);
        if (!text || !*text)
          {
            free (text);
            continue;
          }
        while (r1 + 1 < nr && own[(unsigned long)(r1 + 1) * nc + c] == i)
          r1++;
        while (c1 + 1 < nc && own[(unsigned long)r * nc + c1 + 1] == i)
          c1++;
        w = xs[c1 + 1] - xs[c];
        h = ys[r] - ys[r1 + 1];
        table_cell_format (t, sty, r, c, &f);
        tx = (Table_Text *)realloc (*textsp,
                                    (*ntextsp + 1) * sizeof (Table_Text));
        if (!tx)
          {
            free (text);
            error = DWG_ERR_OUTOFMEM;
            break;
          }
        *textsp = tx;
        tx = &tx[*ntextsp];
        (*ntextsp)++;
        memset (tx, 0, sizeof (Table_Text));
        tx->text = text;
        tx->attachment = f.alignment;
        col = (f.alignment - 1) % 3; // left, center, right
        row = (f.alignment - 1) / 3; // top, middle, bottom
        tx->pt.x = xs[c] + (col == 0 ? hm : col == 1 ? w / 2.0 : w - hm);
        tx->pt.y = ys[r] - (row == 0 ? vm : row == 1 ? h / 2.0 : h - vm);
        tx->width = w - 2.0 * hm > 0.0 ? w - 2.0 * hm : w;
        tx->height = f.height;
        tx->style = f.text_style;
        tx->color = f.color;
      }
  free (xs);
  free (ys);
  free (own);
  return error;
}

/* VBA: RecomputeTableBlock (bForceUpdate), GenerateLayout ()
   Regenerates the anonymous *T block of the table: the grid lines and the
   MTEXT of each cell with a text. The existing block entities are reused,
   superfluous ones removed. */
EXPORT int
dwg_ent_table_recompute_block (dwg_ent_table *restrict table)
{
  Dwg_Data *dwg = table_dwg (table);
  Dwg_Object *blkobj, *o;
  Dwg_Object_BLOCK_HEADER *blk;
  Table_Line *lines = NULL;
  Table_Text *texts = NULL;
  BITCODE_BL *lidx = NULL, *tidx = NULL, *keep = NULL, *drop = NULL;
  unsigned nlines = 0, ntexts = 0, nl = 0, nt = 0, nkeep = 0, ndrop = 0, i;
  int error;
  if (!dwg)
    {
      LOG_ERROR ("Invalid TABLE");
      return DWG_ERR_INVALIDTYPE;
    }
  if (!table_nrows (table) || !table_ncols (table))
    {
      LOG_ERROR ("Empty TABLE");
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  if (dwg->dirty_refs)
    dwg_resolve_objectrefs_silent (dwg);
  blkobj = table->block_header ? dwg_ref_object (dwg, table->block_header)
                               : NULL;
  if (!blkobj || blkobj->fixedtype != DWG_TYPE_BLOCK_HEADER
      || !blkobj->tio.object)
    {
      LOG_ERROR ("TABLE without block");
      return DWG_ERR_INVALIDHANDLE;
    }
  blk = blkobj->tio.object->tio.BLOCK_HEADER;
  error = table_layout (table, &lines, &nlines, &texts, &ntexts);
  // the existing entities: reuse the LINEs and MTEXTs, drop the rest
  if (!error && blk->entities && blk->num_owned)
    {
      BITCODE_BL j;
      for (j = 0; j < blk->num_owned && !error; j++)
        {
          o = blk->entities[j] ? dwg_resolve_handle (
                  dwg, blk->entities[j]->absolute_ref)
                               : NULL;
          if (!o || o->supertype != DWG_SUPERTYPE_ENTITY)
            continue;
          if (o->fixedtype == DWG_TYPE_LINE && nl < nlines)
            error = table_push_index (&lidx, &nl, o->index);
          else if (o->fixedtype == DWG_TYPE_MTEXT && nt < ntexts)
            error = table_push_index (&tidx, &nt, o->index);
          else
            {
              error = table_push_index (&drop, &ndrop, o->index);
              continue;
            }
          if (!error)
            error = table_push_index (&keep, &nkeep, o->index);
        }
    }
  else if (!error)
    {
      for (o = get_first_owned_entity (blkobj); o && !error;
           o = get_next_owned_entity (blkobj, o))
        {
          if (o->fixedtype == DWG_TYPE_LINE && nl < nlines)
            error = table_push_index (&lidx, &nl, o->index);
          else if (o->fixedtype == DWG_TYPE_MTEXT && nt < ntexts)
            error = table_push_index (&tidx, &nt, o->index);
          else
            {
              error = table_push_index (&drop, &ndrop, o->index);
              continue;
            }
          if (!error)
            error = table_push_index (&keep, &nkeep, o->index);
        }
    }
  if (!error)
    {
      if (ndrop)
        {
          for (i = 0; i < ndrop; i++)
            table_drop_entity (dwg, &dwg->object[drop[i]]);
          table_relink_block (dwg, blk, keep, nkeep);
        }
      for (i = 0; i < nl; i++)
        table_set_line (dwg, &dwg->object[lidx[i]], &lines[i]);
      for (i = 0; i < nt; i++)
        table_set_mtext (dwg, &dwg->object[tidx[i]], &texts[i]);
      // blk is the struct, not moved when the objects are reallocated
      for (i = nl; i < nlines; i++)
        {
          const dwg_point_3d start = { lines[i].x1, lines[i].y1, 0.0 };
          const dwg_point_3d end = { lines[i].x2, lines[i].y2, 0.0 };
          Dwg_Entity_LINE *line = dwg_add_LINE (blk, &start, &end);
          int err;
          if (!line)
            {
              error = DWG_ERR_OUTOFMEM;
              break;
            }
          o = dwg_obj_generic_to_object (line, &err);
          if (o)
            table_set_line (dwg, o, &lines[i]);
        }
      for (i = nt; i < ntexts && !error; i++)
        {
          Dwg_Entity_MTEXT *mtext
              = dwg_add_MTEXT (blk, &texts[i].pt, texts[i].width, "");
          int err;
          if (!mtext)
            {
              error = DWG_ERR_OUTOFMEM;
              break;
            }
          o = dwg_obj_generic_to_object (mtext, &err);
          if (o)
            table_set_mtext (dwg, o, &texts[i]);
        }
    }
  for (i = 0; i < ntexts; i++)
    free (texts[i].text);
  free (texts);
  free (lines);
  free (lidx);
  free (tidx);
  free (keep);
  free (drop);
  dwg->dirty_refs = 1;
  return error;
}

/* The first content of the r2010+ cell, added if missing */
static Dwg_TableCellContent *
table_new_content (Dwg_TableCell *restrict nc)
{
  if (!nc->cell_contents || !nc->num_cell_contents)
    {
      free (nc->cell_contents);
      nc->cell_contents = (Dwg_TableCellContent *)calloc (
          1, sizeof (Dwg_TableCellContent));
      if (!nc->cell_contents)
        {
          nc->num_cell_contents = 0;
          return NULL;
        }
      nc->num_cell_contents = 1;
      nc->cell_contents[0].parent = nc;
      nc->cell_contents[0].type = 1; // value
    }
  return &nc->cell_contents[0];
}

/* The cell format of the r2010+ cell, with its defaults */
static Dwg_CellStyle *
table_new_cellstyle (Dwg_Data *restrict dwg, Dwg_TableCell *restrict nc)
{
  Dwg_CellStyle *cs = &nc->cellstyle;
  if (!cs->data_flags)
    {
      cs->type = 1; // cell
      cs->data_flags = 1;
      cs->content_layout = 1; // flow
      table_set_color (&cs->bg_color, 0, 0xc8000000);
      cs->content_format.value_data_type = 0x200;
      cs->content_format.block_scale = 1.0;
      cs->content_format.cell_alignment = 1;
      table_set_color (&cs->content_format.content_color, 0, 0xc1000000);
      if (!cs->content_format.text_style)
        cs->content_format.text_style = dwg_add_handleref (dwg, 5, 0, NULL);
    }
  return cs;
}

/* The overridden content format of the r2010+ cell */
static Dwg_ContentFormat *
table_new_format (Dwg_Data *restrict dwg, Dwg_TableCell *restrict nc,
                  const BITCODE_BL prop)
{
  Dwg_CellStyle *cs = table_new_cellstyle (dwg, nc);
  cs->property_override_flags |= prop;
  cs->content_format.property_override_flags |= prop;
  return &cs->content_format;
}

/* The overridden border of the r2010+ cell edge mask */
static Dwg_GridFormat *
table_new_border (Dwg_Data *restrict dwg, Dwg_TableCell *restrict nc,
                  const BITCODE_BL mask)
{
  Dwg_CellStyle *cs = table_new_cellstyle (dwg, nc);
  Dwg_GridFormat *b;
  BITCODE_BL i;
  for (i = 0; cs->borders && i < cs->num_borders; i++)
    if (cs->borders[i].index_mask == mask)
      return &cs->borders[i];
  b = (Dwg_GridFormat *)realloc (cs->borders, (cs->num_borders + 1)
                                                  * sizeof (Dwg_GridFormat));
  if (!b)
    return NULL;
  cs->borders = b;
  for (i = 0; i < cs->num_borders; i++)
    b[i].parent = cs;
  b = &b[cs->num_borders];
  cs->num_borders++;
  memset (b, 0, sizeof (Dwg_GridFormat));
  b->parent = cs;
  b->index_mask = mask;
  b->border_type = 1; // single
  table_set_color (&b->color, 0, 0xc1000000);
  b->linewt = -2;
  b->ltype = dwg_add_handleref (dwg, 5, 0, NULL);
  b->visible = 0; // visible
  b->double_line_spacing = 1.125;
  return b;
}

static Dwg_TABLE_Cell *
table_old_override (Dwg_TABLE_Cell *restrict oc, const BITCODE_BL flag)
{
  oc->cell_flag_override |= flag;
  oc->additional_data_flag = 1;
  return oc;
}

/* Sets the cell value with its text */
static int
table_set_cell_value (dwg_ent_table *restrict t, const BITCODE_BL row,
                      const BITCODE_BL col, const BITCODE_BL data_type,
                      const int32_t lvalue, const double dvalue,
                      const char *restrict text)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  Dwg_Data *dwg;
  char buf[64];
  int error = table_check (t, row, col);
  if (error)
    return error;
  dwg = table_dwg (t);
  if (data_type == 1)
    {
      snprintf (buf, sizeof (buf), "%d", (int)lvalue);
      text = buf;
    }
  else if (data_type == 2)
    {
      if (isnan (dvalue))
        return DWG_ERR_VALUEOUTOFBOUNDS;
      snprintf (buf, sizeof (buf), "%g", dvalue);
      text = buf;
    }
  if ((oc = table_old_cell (t, row, col)))
    {
      if (oc->type != 1)
        {
          oc->type = 1;
          oc->text_value = NULL;
        }
      free (oc->text_value);
      oc->text_value = dwg_add_u8_input (dwg, text);
      // the r2007+ value is written and freed with the version
      table_set_value (&oc->value, data_type, lvalue, dvalue, text,
                       dwg->header.from_version >= R_2007);
    }
  if ((nc = table_new_cell (t, row, col)))
    {
      Dwg_TableCellContent *cc = table_new_content (nc);
      if (!cc)
        return DWG_ERR_OUTOFMEM;
      if (cc->type != 1)
        {
          table_free_ref (cc->handle);
          cc->handle = NULL;
          cc->type = 1;
        }
      table_set_value (&cc->value, data_type, lvalue, dvalue, text, 1);
    }
  return dwg_ent_table_recompute_block (t);
}

/* VBA: SetText (row, col, pStr). A text cell with the UTF-8 text */
EXPORT int
dwg_ent_table_set_text (dwg_ent_table *restrict table, const BITCODE_BL row,
                        const BITCODE_BL col, const char *restrict text)
{
  return table_set_cell_value (table, row, col, 4, 0, 0.0, text);
}

/* VBA: GetText (row, col). The malloced UTF-8 text of the cell, or NULL */
EXPORT int
dwg_ent_table_get_text (const dwg_ent_table *restrict table,
                        const BITCODE_BL row, const BITCODE_BL col,
                        char **restrict textp)
{
  int error = table_check (table, row, col);
  *textp = NULL;
  if (error)
    return error;
  *textp = table_cell_text (table, row, col);
  return 0;
}

/* VBA: SetCellValue (row, col, val) with a String */
EXPORT int
dwg_ent_table_set_cell_value_string (dwg_ent_table *restrict table,
                                     const BITCODE_BL row,
                                     const BITCODE_BL col,
                                     const char *restrict value)
{
  return table_set_cell_value (table, row, col, 4, 0, 0.0, value);
}

/* VBA: SetCellValue (row, col, val) with a Long */
EXPORT int
dwg_ent_table_set_cell_value_long (dwg_ent_table *restrict table,
                                   const BITCODE_BL row, const BITCODE_BL col,
                                   const int32_t value)
{
  return table_set_cell_value (table, row, col, 1, value, 0.0, NULL);
}

/* VBA: SetCellValue (row, col, val) with a Double */
EXPORT int
dwg_ent_table_set_cell_value_double (dwg_ent_table *restrict table,
                                     const BITCODE_BL row,
                                     const BITCODE_BL col, const double value)
{
  return table_set_cell_value (table, row, col, 2, 0, value, NULL);
}

/* VBA: GetCellValue (row, col)
   data_type: 0 empty, 1 long, 2 double, 4 string. value the number, textp
   the malloced UTF-8 text, both optional. Before r2007 the values are not
   stored in the DWG, only the texts. */
EXPORT int
dwg_ent_table_get_cell_value (const dwg_ent_table *restrict table,
                              const BITCODE_BL row, const BITCODE_BL col,
                              BITCODE_BL *restrict data_type,
                              double *restrict value, char **restrict textp)
{
  const Dwg_TABLE_Cell *oc;
  const Dwg_TableCell *nc;
  const Dwg_TABLE_value *v = NULL;
  BITCODE_BL type;
  char *text;
  int error = table_check (table, row, col);
  *data_type = 0;
  if (value)
    *value = 0.0;
  if (textp)
    *textp = NULL;
  if (error)
    return error;
  if ((oc = table_old_cell (table, row, col)))
    v = &oc->value;
  else if ((nc = table_new_cell (table, row, col)) && nc->cell_contents
           && nc->num_cell_contents)
    v = &nc->cell_contents[0].value;
  text = table_cell_text (table, row, col);
  type = v ? v->data_type : 0;
  if (type != 1 && type != 2)
    type = text && *text ? 4 : 0;
  *data_type = type;
  if (value && type == 1)
    *value = (double)(int32_t)v->data_long;
  else if (value && type == 2)
    *value = v->data_double;
  if (textp)
    *textp = text;
  else
    free (text);
  return 0;
}

/* VBA: GetRowHeight (row) */
EXPORT int
dwg_ent_table_get_row_height (const dwg_ent_table *restrict table,
                              const BITCODE_BL row, double *restrict height)
{
  int error = table_check (table, row, 0);
  *height = 0.0;
  if (error)
    return error;
  *height = table_row_height (table, row);
  return 0;
}

static void
table_put_row_height (Dwg_Entity_TABLE *restrict t, const BITCODE_BL r,
                      const double height)
{
  if (table_has_old (t))
    t->row_heights[r] = height;
  if (table_has_new (t) && r < t->tdata.num_rows)
    t->tdata.rows[r].height = height;
}

static void
table_put_col_width (Dwg_Entity_TABLE *restrict t, const BITCODE_BL c,
                     const double width)
{
  if (table_has_old (t))
    t->col_widths[c] = width;
  if (table_has_new (t) && c < t->tdata.num_cols)
    t->tdata.cols[c].width = width;
}

/* VBA: SetRowHeight (row, Height) */
EXPORT int
dwg_ent_table_set_row_height (dwg_ent_table *restrict table,
                              const BITCODE_BL row, const double height)
{
  int error = table_check (table, row, 0);
  if (error)
    return error;
  if (!(height > 0.0))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  table_put_row_height (table, row, height);
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetColumnWidth (col) */
EXPORT int
dwg_ent_table_get_column_width (const dwg_ent_table *restrict table,
                                const BITCODE_BL col, double *restrict width)
{
  int error = table_check (table, 0, col);
  *width = 0.0;
  if (error)
    return error;
  *width = table_col_width (table, col);
  return 0;
}

/* VBA: SetColumnWidth (col, Width) */
EXPORT int
dwg_ent_table_set_column_width (dwg_ent_table *restrict table,
                                const BITCODE_BL col, const double width)
{
  int error = table_check (table, 0, col);
  if (error)
    return error;
  if (!(width > 0.0))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  table_put_col_width (table, col, width);
  return dwg_ent_table_recompute_block (table);
}

/* VBA: RowHeight property. The height of all rows, or
   DWG_ERR_VALUEOUTOFBOUNDS if they differ. */
EXPORT int
dwg_ent_table_get_uniform_row_height (const dwg_ent_table *restrict table,
                                      double *restrict height)
{
  BITCODE_BL r;
  int error = table_check (table, 0, 0);
  *height = 0.0;
  if (error)
    return error;
  *height = table_row_height (table, 0);
  for (r = 1; r < table_nrows (table); r++)
    if (table_row_height (table, r) != *height)
      return DWG_ERR_VALUEOUTOFBOUNDS;
  return 0;
}

/* VBA: RowHeight property. Sets the height of all rows. */
EXPORT int
dwg_ent_table_set_uniform_row_height (dwg_ent_table *restrict table,
                                      const double height)
{
  BITCODE_BL r;
  int error = table_check (table, 0, 0);
  if (error)
    return error;
  if (!(height > 0.0))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  for (r = 0; r < table_nrows (table); r++)
    table_put_row_height (table, r, height);
  return dwg_ent_table_recompute_block (table);
}

/* VBA: ColumnWidth property. The width of all columns, or
   DWG_ERR_VALUEOUTOFBOUNDS if they differ. */
EXPORT int
dwg_ent_table_get_uniform_column_width (const dwg_ent_table *restrict table,
                                        double *restrict width)
{
  BITCODE_BL c;
  int error = table_check (table, 0, 0);
  *width = 0.0;
  if (error)
    return error;
  *width = table_col_width (table, 0);
  for (c = 1; c < table_ncols (table); c++)
    if (table_col_width (table, c) != *width)
      return DWG_ERR_VALUEOUTOFBOUNDS;
  return 0;
}

/* VBA: ColumnWidth property. Sets the width of all columns. */
EXPORT int
dwg_ent_table_set_uniform_column_width (dwg_ent_table *restrict table,
                                        const double width)
{
  BITCODE_BL c;
  int error = table_check (table, 0, 0);
  if (error)
    return error;
  if (!(width > 0.0))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  for (c = 0; c < table_ncols (table); c++)
    table_put_col_width (table, c, width);
  return dwg_ent_table_recompute_block (table);
}

/* VBA: Height property. The sum of the row heights. */
EXPORT int
dwg_ent_table_get_height (const dwg_ent_table *restrict table,
                          double *restrict height)
{
  BITCODE_BL r;
  int error = table_check (table, 0, 0);
  *height = 0.0;
  if (error)
    return error;
  for (r = 0; r < table_nrows (table); r++)
    *height += table_row_height (table, r);
  return 0;
}

/* VBA: Width property. The sum of the column widths. */
EXPORT int
dwg_ent_table_get_width (const dwg_ent_table *restrict table,
                         double *restrict width)
{
  BITCODE_BL c;
  int error = table_check (table, 0, 0);
  *width = 0.0;
  if (error)
    return error;
  for (c = 0; c < table_ncols (table); c++)
    *width += table_col_width (table, c);
  return 0;
}

/* VBA: GetCellTextHeight (row, col) */
EXPORT int
dwg_ent_table_get_cell_text_height (const dwg_ent_table *restrict table,
                                    const BITCODE_BL row, const BITCODE_BL col,
                                    double *restrict height)
{
  Table_Format f;
  int error = table_check (table, row, col);
  *height = 0.0;
  if (error)
    return error;
  table_cell_format (table, table_style (table), row, col, &f);
  *height = f.height;
  return 0;
}

/* VBA: SetCellTextHeight (row, col, TextHeight) */
EXPORT int
dwg_ent_table_set_cell_text_height (dwg_ent_table *restrict table,
                                    const BITCODE_BL row, const BITCODE_BL col,
                                    const double height)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if (!(height > 0.0))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  if ((oc = table_old_cell (table, row, col)))
    table_old_override (oc, TABLE_OVR_TEXTHEIGHT)->text_height = height;
  if ((nc = table_new_cell (table, row, col)))
    table_new_format (table_dwg (table), nc, TABLE_PROP_TEXTHEIGHT)
        ->text_height
        = height;
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetCellAlignment (row, col). AcCellAlignment: 1 TopLeft, 2 TopCenter,
   3 TopRight, 4 MiddleLeft, 5 MiddleCenter, 6 MiddleRight, 7 BottomLeft,
   8 BottomCenter, 9 BottomRight */
EXPORT int
dwg_ent_table_get_cell_alignment (const dwg_ent_table *restrict table,
                                  const BITCODE_BL row, const BITCODE_BL col,
                                  BITCODE_BS *restrict alignment)
{
  Table_Format f;
  int error = table_check (table, row, col);
  *alignment = 0;
  if (error)
    return error;
  table_cell_format (table, table_style (table), row, col, &f);
  *alignment = f.alignment;
  return 0;
}

/* VBA: SetCellAlignment (row, col, cellAlignment) */
EXPORT int
dwg_ent_table_set_cell_alignment (dwg_ent_table *restrict table,
                                  const BITCODE_BL row, const BITCODE_BL col,
                                  const BITCODE_BS alignment)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if (alignment < 1 || alignment > 9)
    return DWG_ERR_VALUEOUTOFBOUNDS;
  if ((oc = table_old_cell (table, row, col)))
    table_old_override (oc, TABLE_OVR_ALIGNMENT)->cell_alignment = alignment;
  if ((nc = table_new_cell (table, row, col)))
    table_new_format (table_dwg (table), nc, TABLE_PROP_ALIGNMENT)
        ->cell_alignment
        = alignment;
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetCellTextStyle (row, col). The malloced UTF-8 name of the STYLE */
EXPORT int
dwg_ent_table_get_cell_text_style (const dwg_ent_table *restrict table,
                                   const BITCODE_BL row, const BITCODE_BL col,
                                   char **restrict namep)
{
  Table_Format f;
  Dwg_Object *o;
  int error = table_check (table, row, col);
  *namep = NULL;
  if (error)
    return error;
  table_cell_format (table, table_style (table), row, col, &f);
  o = f.text_style ? dwg_resolve_handle (table_dwg (table), f.text_style)
                   : NULL;
  if (!o || o->fixedtype != DWG_TYPE_STYLE || !o->tio.object)
    return DWG_ERR_INVALIDHANDLE;
  *namep = table_T_u8dup (o->tio.object->tio.STYLE->name);
  return 0;
}

/* VBA: SetCellTextStyle (row, col, bstrName). By the STYLE name */
EXPORT int
dwg_ent_table_set_cell_text_style (dwg_ent_table *restrict table,
                                   const BITCODE_BL row, const BITCODE_BL col,
                                   const char *restrict name)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  Dwg_Data *dwg;
  BITCODE_H ref;
  BITCODE_RLL abs;
  int error = table_check (table, row, col);
  if (error)
    return error;
  dwg = table_dwg (table);
  ref = dwg_find_tablehandle (dwg, name, "STYLE");
  if (!ref)
    {
      LOG_ERROR ("STYLE %s not found", name);
      return DWG_ERR_INVALIDHANDLE;
    }
  abs = ref->absolute_ref;
  if ((oc = table_old_cell (table, row, col)))
    {
      table_old_override (oc, TABLE_OVR_TEXTSTYLE);
      table_free_ref (oc->text_style);
      oc->text_style = dwg_add_handleref (dwg, 5, abs, NULL);
    }
  if ((nc = table_new_cell (table, row, col)))
    {
      Dwg_ContentFormat *cf
          = table_new_format (dwg, nc, TABLE_PROP_TEXTSTYLE);
      table_free_ref (cf->text_style);
      cf->text_style = dwg_add_handleref (dwg, 5, abs, NULL);
    }
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetCellContentColor (row, col) */
EXPORT int
dwg_ent_table_get_cell_content_color (const dwg_ent_table *restrict table,
                                      const BITCODE_BL row,
                                      const BITCODE_BL col,
                                      Dwg_Color *restrict color)
{
  Table_Format f;
  int error = table_check (table, row, col);
  memset (color, 0, sizeof (Dwg_Color));
  if (error)
    return error;
  table_cell_format (table, table_style (table), row, col, &f);
  *color = f.color;
  return 0;
}

/* VBA: SetCellContentColor (row, col, pColor). Without the color names */
EXPORT int
dwg_ent_table_set_cell_content_color (dwg_ent_table *restrict table,
                                      const BITCODE_BL row,
                                      const BITCODE_BL col,
                                      const Dwg_Color *restrict color)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if ((oc = table_old_cell (table, row, col)))
    table_copy_color (
        &table_old_override (oc, TABLE_OVR_CONTENTCOLOR)->content_color,
        color);
  if ((nc = table_new_cell (table, row, col)))
    table_copy_color (
        &table_new_format (table_dwg (table), nc, TABLE_PROP_CONTENTCOLOR)
             ->content_color,
        color);
  return dwg_ent_table_recompute_block (table);
}

/* The background of the cell: the color and if none */
static void
table_cell_background (const Dwg_Entity_TABLE *restrict t,
                       const BITCODE_BL r, const BITCODE_BL c,
                       Dwg_Color *restrict color, int *restrict none)
{
  const Dwg_Object_TABLESTYLE *sty = table_style (t);
  const Dwg_TABLE_Cell *oc = table_old_cell (t, r, c);
  const Dwg_TableCell *nc = table_new_cell (t, r, c);
  table_set_color (color, 7, 0xc3000007);
  *none = 1;
  if (sty)
    {
      const int kind = table_row_kind (t, sty, r);
      const Dwg_TABLESTYLE_rowstyle *rs = table_rowstyle (sty, kind);
      const Dwg_CellStyle *cs = table_style_cellstyle (sty, kind);
      if (rs)
        {
          table_copy_color (color, &rs->fill_color);
          *none = rs->has_bgcolor ? 0 : 1;
        }
      else if (cs && cs->bg_color.method != 0xc8)
        {
          table_copy_color (color, &cs->bg_color);
          *none = 0;
        }
    }
  if (oc)
    {
      const BITCODE_BL flags
          = oc->additional_data_flag ? oc->cell_flag_override : 0;
      if (flags & TABLE_OVR_BGCOLOR)
        {
          table_copy_color (color, &oc->bg_color);
          *none = 0;
        }
      if (flags & TABLE_OVR_BGFILLNONE)
        *none = oc->bg_fill_none ? 1 : 0;
    }
  else if (nc && nc->cellstyle.data_flags
           && (nc->cellstyle.property_override_flags & TABLE_PROP_BGCOLOR))
    {
      if (nc->cellstyle.bg_color.method == 0xc8)
        *none = 1;
      else
        {
          table_copy_color (color, &nc->cellstyle.bg_color);
          *none = 0;
        }
    }
}

/* VBA: GetCellBackgroundColor (row, col) */
EXPORT int
dwg_ent_table_get_cell_background_color (const dwg_ent_table *restrict table,
                                         const BITCODE_BL row,
                                         const BITCODE_BL col,
                                         Dwg_Color *restrict color)
{
  int none;
  int error = table_check (table, row, col);
  memset (color, 0, sizeof (Dwg_Color));
  if (error)
    return error;
  table_cell_background (table, row, col, color, &none);
  return 0;
}

/* VBA: SetCellBackgroundColor (row, col, pColor). Also enables the
   background fill. */
EXPORT int
dwg_ent_table_set_cell_background_color (dwg_ent_table *restrict table,
                                         const BITCODE_BL row,
                                         const BITCODE_BL col,
                                         const Dwg_Color *restrict color)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if ((oc = table_old_cell (table, row, col)))
    {
      table_old_override (oc, TABLE_OVR_BGCOLOR | TABLE_OVR_BGFILLNONE);
      table_copy_color (&oc->bg_color, color);
      oc->bg_fill_none = 0;
    }
  if ((nc = table_new_cell (table, row, col)))
    {
      Dwg_CellStyle *cs = table_new_cellstyle (table_dwg (table), nc);
      cs->property_override_flags |= TABLE_PROP_BGCOLOR;
      table_copy_color (&cs->bg_color, color);
    }
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetCellBackgroundColorNone (row, col). 1 if without background */
EXPORT int
dwg_ent_table_get_cell_background_color_none (
    const dwg_ent_table *restrict table, const BITCODE_BL row,
    const BITCODE_BL col, int *restrict none)
{
  Dwg_Color color;
  int error = table_check (table, row, col);
  *none = 1;
  if (error)
    return error;
  table_cell_background (table, row, col, &color, none);
  return 0;
}

/* VBA: SetCellBackgroundColorNone (row, col, bValue). 1 for no background */
EXPORT int
dwg_ent_table_set_cell_background_color_none (dwg_ent_table *restrict table,
                                              const BITCODE_BL row,
                                              const BITCODE_BL col,
                                              const int none)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  Dwg_Color color;
  int was_none;
  int error = table_check (table, row, col);
  if (error)
    return error;
  table_cell_background (table, row, col, &color, &was_none);
  if ((oc = table_old_cell (table, row, col)))
    {
      table_old_override (oc, TABLE_OVR_BGFILLNONE);
      oc->bg_fill_none = none ? 1 : 0;
    }
  if ((nc = table_new_cell (table, row, col)))
    {
      Dwg_CellStyle *cs = table_new_cellstyle (table_dwg (table), nc);
      cs->property_override_flags |= TABLE_PROP_BGCOLOR;
      if (none)
        table_set_color (&cs->bg_color, 0, 0xc8000000);
      else
        table_copy_color (&cs->bg_color, &color);
    }
  return dwg_ent_table_recompute_block (table);
}

/* The edge index 0-3 of a single AcCellEdgeMask: 1 top, 2 right,
   4 bottom, 8 left, or -1 */
static int
table_edge_index (const BITCODE_BS edge)
{
  switch (edge)
    {
    case 1:
      return 0;
    case 2:
      return 1;
    case 4:
      return 2;
    case 8:
      return 3;
    default:
      return -1;
    }
}

static int
table_get_edge (const dwg_ent_table *restrict table, const BITCODE_BL row,
                const BITCODE_BL col, const BITCODE_BS edge,
                Table_Edge *restrict e)
{
  const int i = table_edge_index (edge);
  int error = table_check (table, row, col);
  if (error)
    return error;
  if (i < 0)
    {
      LOG_ERROR ("Invalid TABLE cell edge %u", (unsigned)edge);
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  table_cell_edge (table, table_style (table), row, col, i,
                   i == 0   ? row == 0
                   : i == 2 ? row + 1 == table_nrows (table)
                   : i == 3 ? col == 0
                            : col + 1 == table_ncols (table),
                   e);
  return 0;
}

/* Sets the grid property of the edges: what 0 visibility, 1 color,
   2 lineweight */
static int
table_set_edges (dwg_ent_table *restrict table, const BITCODE_BL row,
                 const BITCODE_BL col, const BITCODE_BS edges, const int what,
                 const int visible, const Dwg_Color *restrict color,
                 const BITCODE_BSd linewt)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  Dwg_Data *dwg;
  int e;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if (!edges || (edges & ~0xf))
    {
      LOG_ERROR ("Invalid TABLE cell edges 0x%x", (unsigned)edges);
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  dwg = table_dwg (table);
  oc = table_old_cell (table, row, col);
  nc = table_new_cell (table, row, col);
  for (e = 0; e < 4; e++)
    {
      if (!(edges & (1 << e)))
        continue;
      if (oc)
        {
          Dwg_Color *ocolor;
          BITCODE_BS *olinewt, *ovisible;
          table_old_own_edge (table, row, col, oc, e);
          table_old_edge (oc, e, &ocolor, &olinewt, &ovisible);
          if (what == 0)
            {
              table_old_override (oc, TABLE_OVR_GRIDVISIBLE << e);
              *ovisible = visible ? 1 : 0;
            }
          else if (what == 1)
            {
              table_old_override (oc, TABLE_OVR_GRIDCOLOR << e);
              table_copy_color (ocolor, color);
            }
          else
            {
              table_old_override (oc, TABLE_OVR_GRIDLINEWT << e);
              *olinewt = (BITCODE_BS)linewt;
            }
        }
      if (nc)
        {
          Dwg_GridFormat *b = table_new_border (dwg, nc, 1U << e);
          if (!b)
            return DWG_ERR_OUTOFMEM;
          if (what == 0)
            {
              b->border_overrides |= TABLE_GRID_VISIBILITY;
              b->visible = visible ? 0 : 1; // inverted
            }
          else if (what == 1)
            {
              b->border_overrides |= TABLE_GRID_COLOR;
              table_copy_color (&b->color, color);
            }
          else
            {
              b->border_overrides |= TABLE_GRID_LINEWEIGHT;
              b->linewt = linewt;
            }
        }
    }
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetCellGridVisibility (row, col, edge). edge: AcCellEdgeMask 1 top,
   2 right, 4 bottom, 8 left */
EXPORT int
dwg_ent_table_get_cell_grid_visibility (const dwg_ent_table *restrict table,
                                        const BITCODE_BL row,
                                        const BITCODE_BL col,
                                        const BITCODE_BS edge,
                                        int *restrict visible)
{
  Table_Edge e;
  int error = table_get_edge (table, row, col, edge, &e);
  *visible = error ? 0 : e.visible;
  return error;
}

/* VBA: SetCellGridVisibility (row, col, edges, bValue). edges: a
   combination of AcCellEdgeMask */
EXPORT int
dwg_ent_table_set_cell_grid_visibility (dwg_ent_table *restrict table,
                                        const BITCODE_BL row,
                                        const BITCODE_BL col,
                                        const BITCODE_BS edges,
                                        const int visible)
{
  return table_set_edges (table, row, col, edges, 0, visible, NULL, 0);
}

/* VBA: GetCellGridColor (row, col, edge) */
EXPORT int
dwg_ent_table_get_cell_grid_color (const dwg_ent_table *restrict table,
                                   const BITCODE_BL row, const BITCODE_BL col,
                                   const BITCODE_BS edge,
                                   Dwg_Color *restrict color)
{
  Table_Edge e;
  int error = table_get_edge (table, row, col, edge, &e);
  memset (color, 0, sizeof (Dwg_Color));
  if (!error)
    *color = e.color;
  return error;
}

/* VBA: SetCellGridColor (row, col, edges, pColor) */
EXPORT int
dwg_ent_table_set_cell_grid_color (dwg_ent_table *restrict table,
                                   const BITCODE_BL row, const BITCODE_BL col,
                                   const BITCODE_BS edges,
                                   const Dwg_Color *restrict color)
{
  return table_set_edges (table, row, col, edges, 1, 0, color, 0);
}

/* VBA: GetCellGridLineWeight (row, col, edge). The ACAD_LWEIGHT in 1/100 mm,
   -1 ByLayer, -2 ByBlock, -3 Default */
EXPORT int
dwg_ent_table_get_cell_grid_lineweight (const dwg_ent_table *restrict table,
                                        const BITCODE_BL row,
                                        const BITCODE_BL col,
                                        const BITCODE_BS edge,
                                        BITCODE_BSd *restrict linewt)
{
  Table_Edge e;
  int error = table_get_edge (table, row, col, edge, &e);
  *linewt = error ? 0 : e.linewt;
  return error;
}

/* VBA: SetCellGridLineWeight (row, col, edges, Lineweight) */
EXPORT int
dwg_ent_table_set_cell_grid_lineweight (dwg_ent_table *restrict table,
                                        const BITCODE_BL row,
                                        const BITCODE_BL col,
                                        const BITCODE_BS edges,
                                        const BITCODE_BSd linewt)
{
  if (linewt < -3 || linewt > 211)
    return DWG_ERR_VALUEOUTOFBOUNDS;
  return table_set_edges (table, row, col, edges, 2, 0, NULL, linewt);
}

/* VBA: GetCellType (row, col). AcCellType: 1 text, 2 block */
EXPORT int
dwg_ent_table_get_cell_type (const dwg_ent_table *restrict table,
                             const BITCODE_BL row, const BITCODE_BL col,
                             BITCODE_BS *restrict type)
{
  const Dwg_TABLE_Cell *oc;
  const Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  *type = 0;
  if (error)
    return error;
  if ((oc = table_old_cell (table, row, col)))
    *type = oc->type;
  else if ((nc = table_new_cell (table, row, col)))
    *type = nc->cell_contents && nc->num_cell_contents
                    && nc->cell_contents[0].type == 4
                ? 2
                : 1;
  return 0;
}

/* VBA: SetCellType (row, col, CellType). A text cell keeps no text, a block
   cell has no block yet. */
EXPORT int
dwg_ent_table_set_cell_type (dwg_ent_table *restrict table,
                             const BITCODE_BL row, const BITCODE_BL col,
                             const BITCODE_BS type)
{
  Dwg_TABLE_Cell *oc;
  Dwg_TableCell *nc;
  Dwg_Data *dwg;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if (type != 1 && type != 2)
    return DWG_ERR_VALUEOUTOFBOUNDS;
  dwg = table_dwg (table);
  if ((oc = table_old_cell (table, row, col)) && oc->type != type)
    {
      // the text_value is only freed for text cells
      free (oc->text_value);
      oc->text_value = type == 1 ? dwg_add_u8_input (dwg, "") : NULL;
      if (type == 2)
        {
          if (!oc->block_handle)
            oc->block_handle = dwg_add_handleref (dwg, 5, 0, NULL);
          oc->block_scale = 1.0;
        }
      oc->type = type;
    }
  if ((nc = table_new_cell (table, row, col)))
    {
      Dwg_TableCellContent *cc = table_new_content (nc);
      if (!cc)
        return DWG_ERR_OUTOFMEM;
      if (type == 2 && cc->type != 4)
        {
          table_free_value (&cc->value);
          cc->type = 4; // block
          if (!cc->handle)
            cc->handle = dwg_add_handleref (dwg, 3, 0, NULL);
        }
      else if (type == 1 && cc->type != 1)
        {
          table_free_ref (cc->handle);
          cc->handle = NULL;
          cc->type = 1;
          table_set_value (&cc->value, 4, 0, 0.0, "", 1);
        }
    }
  return dwg_ent_table_recompute_block (table);
}

/* VBA: GetCellState (row, col). AcCellState: 0 none, 1 content locked,
   2 content read-only, 4 format locked, 8 format read-only, 0x10 linked,
   0x20 content modified, 0x40 format modified. Only r2010+ tables have it.
 */
EXPORT int
dwg_ent_table_get_cell_state (const dwg_ent_table *restrict table,
                              const BITCODE_BL row, const BITCODE_BL col,
                              BITCODE_BL *restrict state)
{
  const Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  *state = 0;
  if (error)
    return error;
  if ((nc = table_new_cell (table, row, col)))
    *state = nc->flag;
  return 0;
}

/* VBA: SetCellState (nRow, nCol, nLock) */
EXPORT int
dwg_ent_table_set_cell_state (dwg_ent_table *restrict table,
                              const BITCODE_BL row, const BITCODE_BL col,
                              const BITCODE_BL state)
{
  Dwg_TableCell *nc;
  int error = table_check (table, row, col);
  if (error)
    return error;
  if (state > 0x7f)
    return DWG_ERR_VALUEOUTOFBOUNDS;
  if (!(nc = table_new_cell (table, row, col)))
    {
      LOG_ERROR ("No cell state before r2010");
      return DWG_ERR_NOTYETSUPPORTED;
    }
  nc->flag = state;
  return 0;
}

static int
table_check_range (const Dwg_Entity_TABLE *restrict t,
                   const BITCODE_BL min_row, const BITCODE_BL max_row,
                   const BITCODE_BL min_col, const BITCODE_BL max_col)
{
  int error = table_check (t, max_row, max_col);
  if (error)
    return error;
  if (min_row > max_row || min_col > max_col)
    {
      LOG_ERROR ("Invalid TABLE cell range");
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  return 0;
}

static int
table_overlaps (const Dwg_FormattedTableMerged *restrict m,
                const BITCODE_BL min_row, const BITCODE_BL max_row,
                const BITCODE_BL min_col, const BITCODE_BL max_col)
{
  return m->top_row <= max_row && m->bottom_row >= min_row
         && m->left_col <= max_col && m->right_col >= min_col;
}

/* Merges or unmerges the range */
static int
table_merge (dwg_ent_table *restrict table, const BITCODE_BL min_row,
             const BITCODE_BL max_row, const BITCODE_BL min_col,
             const BITCODE_BL max_col, const int merge)
{
  Dwg_FormattedTableMerged *m, *mm;
  BITCODE_BL n, i, j = 0;
  int error = table_check_range (table, min_row, max_row, min_col, max_col);
  if (error)
    return error;
  n = table_get_merges (table, &m);
  // remove the overlapping regions
  for (i = 0; i < n; i++)
    if (!table_overlaps (&m[i], min_row, max_row, min_col, max_col))
      m[j++] = m[i];
  n = j;
  if (merge && (min_row != max_row || min_col != max_col))
    {
      mm = (Dwg_FormattedTableMerged *)realloc (
          m, (n + 1) * sizeof (Dwg_FormattedTableMerged));
      if (!mm)
        {
          free (m);
          return DWG_ERR_OUTOFMEM;
        }
      m = mm;
      memset (&m[n], 0, sizeof (Dwg_FormattedTableMerged));
      m[n].top_row = min_row;
      m[n].bottom_row = max_row;
      m[n].left_col = min_col;
      m[n].right_col = max_col;
      n++;
    }
  table_put_merges (table, m, n);
  free (m);
  return dwg_ent_table_recompute_block (table);
}

/* VBA: MergeCells (minRow, maxRow, minCol, maxCol). Merged regions
   overlapping the range are unmerged before. */
EXPORT int
dwg_ent_table_merge_cells (dwg_ent_table *restrict table,
                           const BITCODE_BL min_row, const BITCODE_BL max_row,
                           const BITCODE_BL min_col, const BITCODE_BL max_col)
{
  return table_merge (table, min_row, max_row, min_col, max_col, 1);
}

/* VBA: UnmergeCells (minRow, maxRow, minCol, maxCol). Unmerges all merged
   regions overlapping the range. */
EXPORT int
dwg_ent_table_unmerge_cells (dwg_ent_table *restrict table,
                             const BITCODE_BL min_row,
                             const BITCODE_BL max_row,
                             const BITCODE_BL min_col,
                             const BITCODE_BL max_col)
{
  return table_merge (table, min_row, max_row, min_col, max_col, 0);
}

/* VBA: IsMergedCell (row, col, minRow, maxRow, minCol, maxCol)
   merged is set to 1 if the cell is merged with others, with the range of
   its merged region. */
EXPORT int
dwg_ent_table_is_merged_cell (const dwg_ent_table *restrict table,
                              const BITCODE_BL row, const BITCODE_BL col,
                              BITCODE_BL *restrict min_row,
                              BITCODE_BL *restrict max_row,
                              BITCODE_BL *restrict min_col,
                              BITCODE_BL *restrict max_col,
                              int *restrict merged)
{
  Dwg_FormattedTableMerged *m;
  BITCODE_BL n, i;
  int error = table_check (table, row, col);
  *merged = 0;
  *min_row = *max_row = row;
  *min_col = *max_col = col;
  if (error)
    return error;
  n = table_get_merges (table, &m);
  for (i = 0; i < n; i++)
    if (table_overlaps (&m[i], row, row, col, col))
      {
        *merged = 1;
        *min_row = m[i].top_row;
        *max_row = m[i].bottom_row;
        *min_col = m[i].left_col;
        *max_col = m[i].right_col;
        break;
      }
  free (m);
  return 0;
}

/* Inserts count rows (insert) or columns at index, or deletes them */
static int
table_resize (dwg_ent_table *restrict t, const int columns, const int insert,
              const BITCODE_BL index, const BITCODE_BL count,
              const double size)
{
  Dwg_Data *dwg = table_dwg (t);
  const BITCODE_BL nr = table_nrows (t), nc = table_ncols (t);
  const BITCODE_BL n = columns ? nc : nr;
  const BITCODE_BL nr1
      = columns ? nr : insert ? nr + count : nr - count;
  const BITCODE_BL nc1
      = columns ? (insert ? nc + count : nc - count) : nc;
  Dwg_FormattedTableMerged *m;
  BITCODE_BL nm, i, j = 0, r, c;
  int error = table_check (t, 0, 0);
  if (error)
    return error;
  if (!count || (insert ? index > n : (index >= n || count > n - index))
      || (!insert && count >= n) || (insert && !(size > 0.0))
      || (insert && (count > 5000 || n + count > 5000))
      || (unsigned long)nr1 * nc1 > 0x10000)
    {
      LOG_ERROR ("Invalid TABLE %s %u, %u", columns ? "columns" : "rows",
                 (unsigned)index, (unsigned)count);
      return DWG_ERR_VALUEOUTOFBOUNDS;
    }
  // the merged regions follow
  nm = table_get_merges (t, &m);
  for (i = 0; i < nm; i++)
    {
      BITCODE_BL *lo = columns ? &m[i].left_col : &m[i].top_row;
      BITCODE_BL *hi = columns ? &m[i].right_col : &m[i].bottom_row;
      if (insert)
        {
          // inserted inside a region extend it
          if (*lo >= index)
            {
              *lo += count;
              *hi += count;
            }
          else if (*hi >= index)
            *hi += count;
        }
      else
        {
          const BITCODE_BL end = index + count; // the first kept one
          if (*lo >= index && *hi < end)
            continue; // deleted
          if (*lo >= end)
            *lo -= count;
          else if (*lo >= index)
            *lo = index;
          if (*hi >= end)
            *hi -= count;
          else if (*hi >= index)
            *hi = index - 1; // *lo < index here
        }
      m[j++] = m[i];
    }
  nm = j;
  if (table_has_old (t))
    {
      Dwg_TABLE_Cell *cells = (Dwg_TABLE_Cell *)calloc (
          (size_t)nr1 * nc1, sizeof (Dwg_TABLE_Cell));
      BITCODE_BD *sizes = (BITCODE_BD *)calloc (columns ? nc1 : nr1,
                                                sizeof (BITCODE_BD));
      BITCODE_BD *old = columns ? t->col_widths : t->row_heights;
      if (!cells || !sizes)
        {
          free (cells);
          free (sizes);
          free (m);
          return DWG_ERR_OUTOFMEM;
        }
      for (r = 0; r < nr; r++)
        for (c = 0; c < nc; c++)
          {
            Dwg_TABLE_Cell *oc = &t->cells[(unsigned long)r * nc + c];
            const BITCODE_BL k = columns ? c : r;
            BITCODE_BL r1 = r, c1 = c;
            if (insert && k >= index)
              {
                if (columns)
                  c1 += count;
                else
                  r1 += count;
              }
            else if (!insert && k >= index && k < index + count)
              {
                table_free_old_cell (oc);
                continue;
              }
            else if (!insert && k >= index + count)
              {
                if (columns)
                  c1 -= count;
                else
                  r1 -= count;
              }
            cells[(unsigned long)r1 * nc1 + c1] = *oc;
          }
      if (insert)
        for (r = 0; r < nr1; r++)
          for (c = 0; c < nc1; c++)
            {
              const BITCODE_BL k = columns ? c : r;
              if (k >= index && k < index + count)
                table_init_old_cell (dwg, t,
                                     &cells[(unsigned long)r * nc1 + c]);
            }
      for (i = 0, j = 0; i < n; i++)
        {
          if (insert && i == index)
            for (r = 0; r < count; r++)
              sizes[j++] = size;
          if (!insert && i >= index && i < index + count)
            continue;
          sizes[j++] = old[i];
        }
      if (insert && index == n)
        for (r = 0; r < count; r++)
          sizes[j++] = size;
      free (t->cells);
      free (old);
      t->cells = cells;
      if (columns)
        t->col_widths = sizes;
      else
        t->row_heights = sizes;
      t->num_rows = nr1;
      t->num_cols = nc1;
      t->num_cells = (unsigned long)nr1 * nc1;
    }
  if (table_has_new (t))
    {
      Dwg_LinkedTableData *tdata = &t->tdata;
      if (!columns)
        {
          Dwg_TableRow *rows;
          if (!insert)
            for (r = index; r < index + count; r++)
              table_free_new_row (&tdata->rows[r]);
          rows = (Dwg_TableRow *)calloc (nr1, sizeof (Dwg_TableRow));
          if (!rows)
            {
              free (m);
              return DWG_ERR_OUTOFMEM;
            }
          for (r = 0, j = 0; r < nr; r++)
            {
              if (insert && r == index)
                j += count;
              if (!insert && r >= index && r < index + count)
                continue;
              rows[j++] = tdata->rows[r];
            }
          if (insert)
            for (r = index; r < index + count; r++)
              {
                Dwg_TableRow *row = &rows[r];
                row->cellstyle.type = 2; // row
                row->style_id = 3;       // data
                row->height = size;
                row->cells = (Dwg_TableCell *)calloc (tdata->num_cols,
                                                      sizeof (Dwg_TableCell));
                if (row->cells)
                  {
                    row->num_cells = tdata->num_cols;
                    for (c = 0; c < row->num_cells; c++)
                      row->cells[c].cellstyle.type = 1;
                  }
              }
          free (tdata->rows);
          tdata->rows = rows;
          tdata->num_rows = nr1;
        }
      else
        {
          Dwg_TableDataColumn *cols
              = (Dwg_TableDataColumn *)calloc (nc1,
                                               sizeof (Dwg_TableDataColumn));
          if (!cols)
            {
              free (m);
              return DWG_ERR_OUTOFMEM;
            }
          for (c = 0, j = 0; c < nc; c++)
            {
              if (insert && c == index)
                j += count;
              if (!insert && c >= index && c < index + count)
                {
                  table_free_new_col (&tdata->cols[c]);
                  continue;
                }
              cols[j++] = tdata->cols[c];
            }
          if (insert)
            for (c = index; c < index + count; c++)
              {
                cols[c].cellstyle.type = 3; // column
                cols[c].width = size;
              }
          free (tdata->cols);
          tdata->cols = cols;
          tdata->num_cols = nc1;
          for (r = 0; r < tdata->num_rows; r++)
            {
              Dwg_TableRow *row = &tdata->rows[r];
              Dwg_TableCell *cells = (Dwg_TableCell *)calloc (
                  nc1, sizeof (Dwg_TableCell));
              if (!cells)
                {
                  free (m);
                  return DWG_ERR_OUTOFMEM;
                }
              for (c = 0, j = 0; row->cells && c < row->num_cells; c++)
                {
                  if (insert && c == index)
                    j += count;
                  if (!insert && c >= index && c < index + count)
                    {
                      table_free_new_cell (&row->cells[c]);
                      continue;
                    }
                  if (j < nc1)
                    cells[j++] = row->cells[c];
                }
              for (c = 0; c < nc1; c++)
                if (!cells[c].cellstyle.type)
                  cells[c].cellstyle.type = 1;
              free (row->cells);
              row->cells = cells;
              row->num_cells = nc1;
            }
        }
      if (t->break_rows && t->num_break_rows)
        t->break_rows[0].end = tdata->num_rows - 1;
    }
  table_fix_parents (t);
  table_put_merges (t, m, nm);
  free (m);
  return dwg_ent_table_recompute_block (t);
}

/* VBA: InsertRows (row, Height, Rows). Inserts before row, or appends with
   row = the number of rows. */
EXPORT int
dwg_ent_table_insert_rows (dwg_ent_table *restrict table,
                           const BITCODE_BL row, const double height,
                           const BITCODE_BL rows)
{
  return table_resize (table, 0, 1, row, rows, height);
}

/* VBA: DeleteRows (row, Rows) */
EXPORT int
dwg_ent_table_delete_rows (dwg_ent_table *restrict table,
                           const BITCODE_BL row, const BITCODE_BL rows)
{
  return table_resize (table, 0, 0, row, rows, 0.0);
}

/* VBA: InsertColumns (col, Width, cols). Inserts before col, or appends with
   col = the number of columns. */
EXPORT int
dwg_ent_table_insert_columns (dwg_ent_table *restrict table,
                              const BITCODE_BL col, const double width,
                              const BITCODE_BL cols)
{
  return table_resize (table, 1, 1, col, cols, width);
}

/* VBA: DeleteColumns (col, cols) */
EXPORT int
dwg_ent_table_delete_columns (dwg_ent_table *restrict table,
                              const BITCODE_BL col, const BITCODE_BL cols)
{
  return table_resize (table, 1, 0, col, cols, 0.0);
}

/* VBA: StyleName property. The malloced UTF-8 name of its TABLESTYLE */
EXPORT int
dwg_ent_table_get_style_name (const dwg_ent_table *restrict table,
                              char **restrict namep)
{
  const Dwg_Object_TABLESTYLE *sty;
  *namep = NULL;
  if (!table_dwg (table))
    return DWG_ERR_INVALIDTYPE;
  sty = table_style (table);
  if (!sty)
    return DWG_ERR_INVALIDHANDLE;
  *namep = table_T_u8dup (sty->name);
  return 0;
}

/* VBA: StyleName property. Sets the TABLESTYLE by its name in the
   ACAD_TABLESTYLE dictionary. */
EXPORT int
dwg_ent_table_set_style_name (dwg_ent_table *restrict table,
                              const char *restrict name)
{
  Dwg_Data *dwg = table_dwg (table);
  BITCODE_H dictref, ref;
  Dwg_Object *o, *old, *tobj;
  int err;
  if (!dwg)
    return DWG_ERR_INVALIDTYPE;
  dictref = dwg_find_dictionary (dwg, "ACAD_TABLESTYLE");
  ref = dictref ? dwg_find_dicthandle (dwg, dictref, name) : NULL;
  o = ref ? dwg_resolve_handle (dwg, ref->absolute_ref) : NULL;
  if (!o || o->fixedtype != DWG_TYPE_TABLESTYLE)
    {
      LOG_ERROR ("TABLESTYLE %s not found", name);
      return DWG_ERR_INVALIDHANDLE;
    }
  tobj = dwg_obj_generic_to_object (table, &err);
  old = table->tablestyle ? dwg_ref_object (dwg, table->tablestyle) : NULL;
  if (old == o)
    return 0;
  // move the reactor from the old to the new style
  if (tobj && old && old->tio.object && old->tio.object->reactors)
    {
      Dwg_Object_Object *oo = old->tio.object;
      BITCODE_BL i, j = 0;
      for (i = 0; i < oo->num_reactors; i++)
        if (!oo->reactors[i]
            || oo->reactors[i]->absolute_ref != tobj->handle.value)
          oo->reactors[j++] = oo->reactors[i];
        else
          table_free_ref (oo->reactors[i]);
      oo->num_reactors = j;
    }
  if (tobj)
    add_obj_reactor (o->tio.object, tobj->handle.value);
  table_free_ref (table->tablestyle);
  table->tablestyle = dwg_add_handleref (dwg, 5, o->handle.value, NULL);
  return dwg_ent_table_recompute_block (table);
}

/* Sets a cell margin, vert or horizontal, in both representations */
static int
table_set_margin (dwg_ent_table *restrict t, const int vert,
                  const double margin)
{
  const Dwg_Object_TABLESTYLE *sty = table_style (t);
  int error = table_check (t, 0, 0);
  if (error)
    return error;
  if (!(margin >= 0.0))
    return DWG_ERR_VALUEOUTOFBOUNDS;
  if (table_has_new (t))
    {
      // the r2010+ table format overrides the margins
      Dwg_CellStyle *cs = &t->fdata.cellstyle;
      if (!cs->data_flags || !cs->margin_override_flags)
        {
          const double hm = table_margin (t, sty, 0);
          const double vm = table_margin (t, sty, 1);
          if (!cs->data_flags)
            {
              cs->type = 4; // format data
              cs->data_flags = 1;
              cs->content_layout = 1;
              table_set_color (&cs->bg_color, 0, 0xc8000000);
              cs->content_format.value_data_type = 0x200;
              cs->content_format.block_scale = 1.0;
              cs->content_format.cell_alignment = 1;
              table_set_color (&cs->content_format.content_color, 0,
                               0xc1000000);
              if (!cs->content_format.text_style)
                cs->content_format.text_style
                    = dwg_add_handleref (table_dwg (t), 5, 0, NULL);
            }
          cs->margin_override_flags = 1;
          cs->vert_margin = cs->bottom_margin = vm;
          cs->horiz_margin = cs->right_margin = hm;
        }
      if (vert)
        cs->vert_margin = cs->bottom_margin = margin;
      else
        cs->horiz_margin = cs->right_margin = margin;
    }
  t->table_flag_override |= vert ? 0x10 : 0x8;
  t->has_table_overrides = 1;
  if (vert)
    t->vert_cell_margin = margin;
  else
    t->horiz_cell_margin = margin;
  return dwg_ent_table_recompute_block (t);
}

/* VBA: HorzCellMargin property */
EXPORT int
dwg_ent_table_get_horzcellmargin (const dwg_ent_table *restrict table,
                                  double *restrict margin)
{
  int error = table_check (table, 0, 0);
  *margin = error ? 0.0 : table_margin (table, table_style (table), 0);
  return error;
}

EXPORT int
dwg_ent_table_set_horzcellmargin (dwg_ent_table *restrict table,
                                  const double margin)
{
  return table_set_margin (table, 0, margin);
}

/* VBA: VertCellMargin property */
EXPORT int
dwg_ent_table_get_vertcellmargin (const dwg_ent_table *restrict table,
                                  double *restrict margin)
{
  int error = table_check (table, 0, 0);
  *margin = error ? 0.0 : table_margin (table, table_style (table), 1);
  return error;
}

EXPORT int
dwg_ent_table_set_vertcellmargin (dwg_ent_table *restrict table,
                                  const double margin)
{
  return table_set_margin (table, 1, margin);
}

/* VBA: TitleSuppressed property */
EXPORT int
dwg_ent_table_get_titlesuppressed (const dwg_ent_table *restrict table,
                                   int *restrict suppressed)
{
  int error = table_check (table, 0, 0);
  *suppressed
      = error ? 0 : table_row_kind (table, table_style (table), 0) != 1;
  return error;
}

EXPORT int
dwg_ent_table_set_titlesuppressed (dwg_ent_table *restrict table,
                                   const int suppressed)
{
  const Dwg_Object_TABLESTYLE *sty = table_style (table);
  int error = table_check (table, 0, 0);
  if (error)
    return error;
  table->table_flag_override |= 1;
  table->has_table_overrides = 1;
  table->title_suppressed = suppressed ? 1 : 0;
  if (table_has_new (table))
    {
      // the first row has the title or the header cell style
      Dwg_TableRow *row = &table->tdata.rows[0];
      if (!suppressed)
        row->style_id = 1;
      else if (row->style_id == 1)
        row->style_id = sty && sty->is_header_suppressed ? 3 : 2;
    }
  return dwg_ent_table_recompute_block (table);
}

/* VBA: HeaderSuppressed property */
EXPORT int
dwg_ent_table_get_headersuppressed (const dwg_ent_table *restrict table,
                                    int *restrict suppressed)
{
  const Dwg_Object_TABLESTYLE *sty;
  BITCODE_BL hr;
  int error = table_check (table, 0, 0);
  *suppressed = 0;
  if (error)
    return error;
  sty = table_style (table);
  hr = table_row_kind (table, sty, 0) == 1 ? 1 : 0;
  *suppressed = hr >= table_nrows (table)
                || table_row_kind (table, sty, hr) != 2;
  return 0;
}

EXPORT int
dwg_ent_table_set_headersuppressed (dwg_ent_table *restrict table,
                                    const int suppressed)
{
  const Dwg_Object_TABLESTYLE *sty = table_style (table);
  BITCODE_BL hr;
  int error = table_check (table, 0, 0);
  if (error)
    return error;
  hr = table_row_kind (table, sty, 0) == 1 ? 1 : 0;
  // The flag 0x2 has no data in the DWG: set means suppressed
  if (suppressed)
    {
      table->table_flag_override |= 2;
      table->has_table_overrides = 1;
    }
  else
    table->table_flag_override &= ~2;
  table->header_suppressed = suppressed ? 1 : 0;
  if (table_has_new (table) && hr < table->tdata.num_rows)
    table->tdata.rows[hr].style_id = suppressed ? 3 : 2;
  return dwg_ent_table_recompute_block (table);
}

/* The r2010+ table content of a new table with empty cells, from its
   pre-r2010 fields */
static void
table_init_r2010 (Dwg_Entity_TABLE *restrict _obj, const int has_title,
                  const int header_row)
{
  Dwg_LinkedTableData *tdata = &_obj->tdata;
  Dwg_FormattedTableData *fdata = &_obj->fdata;
  BITCODE_BL r, c;
  _obj->unknown_b = 1;
  _obj->unknown_bs = _obj->flag_for_table_value;
  _obj->hor_dir = _obj->horiz_direction;
  tdata->cols = (Dwg_TableDataColumn *)calloc (_obj->num_cols,
                                               sizeof (Dwg_TableDataColumn));
  tdata->rows
      = (Dwg_TableRow *)calloc (_obj->num_rows, sizeof (Dwg_TableRow));
  _obj->break_rows
      = (Dwg_TABLE_BreakRow *)calloc (1, sizeof (Dwg_TABLE_BreakRow));
  if (!tdata->cols || !tdata->rows || !_obj->break_rows)
    {
      LOG_ERROR ("Out of memory");
      return;
    }
  tdata->num_cols = _obj->num_cols;
  for (c = 0; c < _obj->num_cols; c++)
    {
      tdata->cols[c].parent = tdata;
      tdata->cols[c].cellstyle.type = 3; // column
      tdata->cols[c].width = _obj->col_widths[c];
    }
  for (r = 0; r < _obj->num_rows; r++)
    {
      Dwg_TableRow *row = &tdata->rows[r];
      row->parent = tdata;
      row->cellstyle.type = 2; // row
      // the cell style: 1 title, 2 header, 3 data
      row->style_id = (has_title && r == 0)      ? 1
                      : (int)r == header_row ? 2
                                                 : 3;
      row->height = _obj->row_heights[r];
      row->cells
          = (Dwg_TableCell *)calloc (_obj->num_cols, sizeof (Dwg_TableCell));
      if (!row->cells)
        {
          LOG_ERROR ("Out of memory");
          return;
        }
      row->num_cells = _obj->num_cols;
      tdata->num_rows = r + 1;
      for (c = 0; c < _obj->num_cols; c++)
        {
          row->cells[c].row_parent = row;
          row->cells[c].cellstyle.type = 1; // cell
        }
    }
  fdata->cellstyle.type = 4; // format data
  if (has_title && _obj->num_cols > 1)
    {
      fdata->merged_cells = (Dwg_FormattedTableMerged *)calloc (
          1, sizeof (Dwg_FormattedTableMerged));
      if (fdata->merged_cells)
        {
          fdata->num_merged_cells = 1;
          fdata->merged_cells[0].parent = fdata;
          fdata->merged_cells[0].right_col = _obj->num_cols - 1;
        }
    }
  _obj->num_break_rows = 1;
  _obj->break_rows[0].parent = _obj;
  _obj->break_rows[0].end = _obj->num_rows - 1;
}

/* VBA: AddTable (InsertionPoint, NumRows, NumColumns, RowHeight, ColWidth)
   With the current table style. The first row is the merged title row, if
   not suppressed by the style. As AutoCAD the row heights are at least the
   text height of its row style * 4/3 plus both cell margins.
   The cells are empty, the anonymous *T block has the grid lines. */
EXPORT Dwg_Entity_TABLE *
dwg_add_TABLE (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const dwg_point_3d *restrict ins_pt, const int num_rows,
               const int num_cols, const double row_height,
               const double col_width)
{
  Dwg_Object_TABLESTYLE *style;
  Dwg_Object_BLOCK_HEADER *tblk;
  BITCODE_RLL stylehdl, tblkhdl;
  BITCODE_BD *row_heights, *col_widths;
  Dwg_TABLE_Cell *cells;
  char blkname[32];
  int has_title, header_row, r, c;
  unsigned long i;
  API_ADD_PREP (TABLE);
  ADD_CHECK_3DPOINT (ins_pt);
  ADD_CHECK_DOUBLE (row_height);
  ADD_CHECK_DOUBLE (col_width);
  if (dwg->header.version < R_2000)
    {
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r2000",
                     "TABLE");
      return NULL;
    }
  if (num_rows < 1 || num_cols < 1 || num_rows > 5000 || num_cols > 5000
      || (long)num_rows * num_cols > 0x10000 || row_height <= 0.0
      || col_width <= 0.0)
    {
      api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                     "Invalid TABLE %d rows, %d columns, %g height, %g width",
                     num_rows, num_cols, row_height, col_width);
      return NULL;
    }
  REQUIRE_CLASS ("ACAD_TABLE");
  style = dwg_current_TABLESTYLE (dwg);
  if (!style)
    return NULL;
  stylehdl = dwg_obj_generic_handlevalue (style);
  has_title = style->is_title_suppressed ? 0 : 1;
  header_row = style->is_header_suppressed ? -1 : has_title;

  row_heights = (BITCODE_BD *)calloc (num_rows, sizeof (BITCODE_BD));
  col_widths = (BITCODE_BD *)calloc (num_cols, sizeof (BITCODE_BD));
  cells = (Dwg_TABLE_Cell *)calloc ((size_t)num_rows * num_cols,
                                    sizeof (Dwg_TABLE_Cell));
  if (!row_heights || !col_widths || !cells)
    {
      api_add_error (dwg, DWG_ERR_OUTOFMEM, "Out of memory");
      free (row_heights);
      free (col_widths);
      free (cells);
      return NULL;
    }
  for (r = 0; r < num_rows; r++)
    {
      const Dwg_TABLESTYLE_rowstyle *rs
          = (has_title && r == 0) ? &style->title_rowstyle
            : r == header_row     ? &style->header_rowstyle
                                  : &style->data_rowstyle;
      const double min_height
          = rs->text_height * 4.0 / 3.0 + 2.0 * style->vert_cell_margin;
      row_heights[r] = row_height < min_height ? min_height : row_height;
    }
  for (c = 0; c < num_cols; c++)
    col_widths[c] = col_width;

  // the anonymous block with the grid lines and texts, as AutoCAD
  snprintf (blkname, sizeof (blkname), "*T%d",
            dwg_next_anonymous_num (dwg, "*T"));
  tblk = dwg_add_BLOCK_HEADER (dwg, "*T");
  if (!tblk)
    {
      free (row_heights);
      free (col_widths);
      free (cells);
      return NULL;
    }
  tblk->anonymous = 1;
  tblk->flag |= 1;
  dwg_add_BLOCK (tblk, blkname);
  dwg_add_ENDBLK (tblk);
  tblkhdl = dwg_obj_generic_handlevalue (tblk);

  API_ADD_ENTITY2 (TABLE);
  _obj->ins_pt.x = ins_pt->x;
  _obj->ins_pt.y = ins_pt->y;
  _obj->ins_pt.z = ins_pt->z;
  _obj->scale_flag = 3;
  _obj->scale.x = 1.0;
  _obj->scale.y = 1.0;
  _obj->scale.z = 1.0;
  _obj->block_header = dwg_add_handleref (dwg, 5, tblkhdl, NULL);
  _obj->tablestyle = dwg_add_handleref (dwg, 5, stylehdl, NULL);
  // 0x02 | 0x04: has block, 0x10: flows down
  _obj->flag_for_table_value = style->flow_direction ? 0x06 : 0x16;
  _obj->horiz_direction.x = 1.0;
  _obj->num_rows = (BITCODE_BL)num_rows;
  _obj->num_cols = (BITCODE_BL)num_cols;
  _obj->num_cells = (unsigned long)num_rows * num_cols;
  _obj->row_heights = row_heights;
  _obj->col_widths = col_widths;
  _obj->cells = cells;
  for (i = 0; i < _obj->num_cells; i++)
    {
      cells[i].parent = _obj;
      cells[i].type = 1; // text
      cells[i].merged_width_flag = 1;
      cells[i].merged_height_flag = 1;
      cells[i].text_value = dwg_add_u8_input (dwg, "");
    }
  if (has_title)
    {
      cells[0].merged_width_flag = (BITCODE_BL)num_cols;
      for (c = 1; c < num_cols; c++)
        cells[c].is_merged_value = 1;
    }
  // the block is referenced by the table
  tblk->used = 1;
  tblk->num_inserts++;
  if (tblk->inserts)
    tblk->inserts = (BITCODE_H *)realloc (
        tblk->inserts, tblk->num_inserts * sizeof (BITCODE_H));
  else
    tblk->inserts = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
  if (tblk->inserts)
    tblk->inserts[tblk->num_inserts - 1]
        = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
  else
    tblk->num_inserts = 0;
  if (dwg->header.version >= R_2010b)
    {
      _obj->unknown_h = dwg_add_handleref (dwg, 4, 0, NULL);
      table_init_r2010 (_obj, has_title, header_row);
    }
  // the table is a reactor of its style
  add_obj_reactor (style->parent, obj->handle.value);
  // the grid lines
  dwg_ent_table_recompute_block (_obj);
  return _obj;
}

// TEXTOBJECTCONTEXTDATA
// TVDEVICEPROPERTIES
// VISIBILITYGRIPENTITY
// VISIBILITYPARAMETERENTITY
// VISUALSTYLE
// WIPEOUT

/* ObjectARX: AcDbWipeoutVariables, the NOD ACAD_WIPEOUT_VARS.
   Returns the existing one, or creates it with the frames shown, as the
   WIPEOUT command does. */
EXPORT Dwg_Object_WIPEOUTVARIABLES *
dwg_add_WIPEOUTVARIABLES (Dwg_Data *dwg)
{
  Dwg_Object_Ref *ref = dwg_find_dictionary (dwg, "ACAD_WIPEOUT_VARS");
  Dwg_Object *vars = ref ? dwg_ref_object (dwg, ref) : NULL;
  if (vars && vars->fixedtype == DWG_TYPE_WIPEOUTVARIABLES)
    return vars->tio.object->tio.WIPEOUTVARIABLES;
  {
    REQUIRE_CLASS ("WIPEOUTVARIABLES");
  }
  {
    Dwg_Object *nod;
    API_ADD_OBJECT (WIPEOUTVARIABLES);
    _obj->display_frame = 1;
    nod = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
    if (nod)
      {
        dwg_add_DICTIONARY_item (nod->tio.object->tio.DICTIONARY,
                                 "ACAD_WIPEOUT_VARS", obj->handle.value);
        obj->tio.object->ownerhandle
            = dwg_add_handleref (dwg, 4, nod->handle.value, obj);
        add_obj_reactor (obj->tio.object, nod->handle.value);
      }
    return _obj;
  }
}

/* ObjectARX: AcDbWipeout::setFrom (const AcGePoint2dArray &points,
                                    const AcGeVector3d &normal)
   As the WIPEOUT command: a polygonal boundary of num_pts WCS points in the
   XY plane, always closed. A last point equal to the first is dropped. Its
   unit image covers the square of the bounding box size at the lower left
   corner.
   Also creates the NOD ACAD_WIPEOUT_VARS, if missing. */
EXPORT Dwg_Entity_WIPEOUT *
dwg_add_WIPEOUT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const unsigned num_pts, const dwg_point_2d *restrict pts)
{
  Dwg_Data *_dwg;
  double minx, miny, maxx, maxy, size;
  unsigned i, num;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = _dwg = hdr && !err ? hdr->parent : NULL;
    if (!dwg)
      return NULL;
    if (dwg->header.version < R_13b1)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "Invalid entity %s <r13",
                       "WIPEOUT");
        return NULL;
      }
    // the closing point is implicit
    num = num_pts;
    if (num > 1 && pts[0].x == pts[num - 1].x && pts[0].y == pts[num - 1].y)
      num--;
    if (num < 3)
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid WIPEOUT: needs at least 3 boundary points");
        return NULL;
      }
    minx = maxx = pts[0].x;
    miny = maxy = pts[0].y;
    for (i = 0; i < num; i++)
      {
        ADD_CHECK_2DPOINT ((&pts[i]));
        if (pts[i].x < minx)
          minx = pts[i].x;
        if (pts[i].x > maxx)
          maxx = pts[i].x;
        if (pts[i].y < miny)
          miny = pts[i].y;
        if (pts[i].y > maxy)
          maxy = pts[i].y;
      }
    size = maxx - minx > maxy - miny ? maxx - minx : maxy - miny;
    if (size <= 0.0)
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS,
                       "Invalid WIPEOUT: empty boundary");
        return NULL;
      }
    REQUIRE_CLASS ("WIPEOUT");
  }
  // the object first: r2000 entities without links have the next entity at
  // the next handle.
  dwg_add_WIPEOUTVARIABLES (_dwg);
  {
    API_ADD_ENTITY (WIPEOUT);
    _obj->clip_verts = (BITCODE_2RD *)malloc (num * sizeof (BITCODE_2RD));
    if (!_obj->clip_verts)
      {
        api_add_error (dwg, DWG_ERR_OUTOFMEM, "%s: Out of memory",
                       __FUNCTION__);
        API_UNADD_ENTITY;
        return NULL;
      }
    _obj->origin.x = minx;
    _obj->origin.y = miny;
    _obj->uvec.x = size;
    _obj->vvec.y = size;
    _obj->image_size.x = 1.0;
    _obj->image_size.y = 1.0;
    // show, show unaligned, clip
    _obj->display_props = 7;
    _obj->clipping = 1;
    _obj->brightness = 50;
    _obj->contrast = 50;
    _obj->clip_boundary_type = 2; // polygon
    /* In pixel coords of the 1x1 image: the rows go down from the top.
       The DWG keeps the polygon open, the DXF of AutoCAD closes it. */
    _obj->num_clip_verts = num;
    for (i = 0; i < num; i++)
      {
        _obj->clip_verts[i].x = (pts[i].x - minx) / size - 0.5;
        _obj->clip_verts[i].y = 0.5 - (pts[i].y - miny) / size;
      }
    _obj->imagedef = dwg_add_handleref (dwg, 5, 0, NULL);
    _obj->imagedefreactor = dwg_add_handleref (dwg, 3, 0, NULL);
    return _obj;
  }
}

/* Find or create the NOD ACAD_SECTION_MANAGER */
static Dwg_Object_SECTION_MANAGER *
dwg_section_manager (Dwg_Data *restrict dwg)
{
  Dwg_Object_Ref *ref = dwg_find_dictionary (dwg, "ACAD_SECTION_MANAGER");
  Dwg_Object *mgr = ref ? dwg_ref_object (dwg, ref) : NULL;
  if (mgr && mgr->fixedtype == DWG_TYPE_SECTION_MANAGER)
    return mgr->tio.object->tio.SECTION_MANAGER;
  {
    Dwg_Object *nod;
    API_ADD_OBJECT (SECTION_MANAGER);
    nod = dwg_get_first_object (dwg, DWG_TYPE_DICTIONARY);
    if (nod)
      {
        dwg_add_DICTIONARY_item (nod->tio.object->tio.DICTIONARY,
                                 "ACAD_SECTION_MANAGER", obj->handle.value);
        obj->tio.object->ownerhandle
            = dwg_add_handleref (dwg, 4, nod->handle.value, obj);
        add_obj_reactor (obj->tio.object, nod->handle.value);
      }
    return _obj;
  }
}

/* VBA: AddSection (FromPoint, ToPoint, planeVector)
   A section plane through from_pt and to_pt, with plane_vector as its
   vertical direction. Also adds its SECTION_SETTINGS and registers it in the
   NOD ACAD_SECTION_MANAGER. */
EXPORT Dwg_Entity_SECTIONOBJECT *
dwg_add_SECTIONOBJECT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                       const dwg_point_3d *restrict from_pt,
                       const dwg_point_3d *restrict to_pt,
                       const dwg_point_3d *restrict plane_vector)
{
  Dwg_Data *_dwg;
  Dwg_Object_SECTION_MANAGER *_mgr;
  Dwg_Object_SECTION_SETTINGS *_settings;
  BITCODE_RLL settings_hdl;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = _dwg = hdr && !err ? hdr->parent : NULL;
    if (!dwg)
      return NULL;
    REQUIRE_CLASS ("SECTIONOBJECT");
    REQUIRE_CLASS ("SECTION_SETTINGS");
    REQUIRE_CLASS ("SECTION_MANAGER");
  }
  /* The objects first: r2000 entities without links have the next entity
     at the next handle. */
  _mgr = dwg_section_manager (_dwg);
  {
    Dwg_Data *dwg = _dwg;
    API_ADD_OBJECT (SECTION_SETTINGS);
    _obj->curr_type = 2;
    _settings = _obj;
    settings_hdl = obj->handle.value;
  }
  {
    BITCODE_BL i, num = 1;
    char name[40];
    API_ADD_ENTITY (SECTIONOBJECT);
    for (i = 0; i < dwg->num_objects; i++)
      if (dwg->object[i].fixedtype == DWG_TYPE_SECTIONOBJECT
          && i != obj->index)
        num++;
    snprintf (name, sizeof (name), "Section Plane (%u)", (unsigned)num);
    _obj->name = dwg_add_u8_input (dwg, name);
    _obj->state = 1; // Plane
    _obj->flags = 4;
    if (plane_vector->x == 0.0 && plane_vector->y == 0.0
        && plane_vector->z == 0.0)
      _obj->vert_dir.z = 1.0;
    else
      dwg_geom_normalize ((dwg_point_3d *)&_obj->vert_dir, *plane_vector);
    _obj->top_height = 5.0;
    _obj->bottom_height = 15.0;
    _obj->indicator_alpha = 70;
    _obj->indicator_color.index = 9;
    _obj->indicator_color.rgb = 0xc3000009;
    _obj->indicator_color.method = 0xc3;
    _obj->num_verts = 2;
    _obj->verts = (BITCODE_3BD *)calloc (2, sizeof (BITCODE_3BD));
    if (!_obj->verts)
      {
        API_UNADD_ENTITY;
        return NULL;
      }
    _obj->verts[0].x = from_pt->x;
    _obj->verts[0].y = from_pt->y;
    _obj->verts[0].z = from_pt->z;
    _obj->verts[1].x = to_pt->x;
    _obj->verts[1].y = to_pt->y;
    _obj->verts[1].z = to_pt->z;
    _obj->section_settings = dwg_add_handleref (dwg, 3, settings_hdl, NULL);
    _settings->parent->ownerhandle
        = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
    if (_mgr)
      {
        BITCODE_H *sections = (BITCODE_H *)realloc (
            _mgr->sections, (_mgr->num_sections + 1) * sizeof (BITCODE_H));
        if (sections)
          {
            _mgr->sections = sections;
            _mgr->sections[_mgr->num_sections]
                = dwg_add_handleref (dwg, 4, obj->handle.value, NULL);
            _mgr->num_sections++;
          }
      }
    // the new refs have no ref->obj yet: resolve them before writing
    dwg->dirty_refs = 1;
    return _obj;
  }
}

/* ObjectARX: AcDbLight::AcDbLight (); setName (name);
     setLightType (light_type); setPosition (position);
     setTargetLocation (target); setIntensity (intensity);
     setHotspotAndFalloff (hotspot_angle, falloff_angle);
     setLightColor (7); setOn (true)
   light_type: 1 distant, 2 point, 3 spot, 10 web (AcGiDrawable::kWebLight).
   The angles are in radians. With the photometric LIGHTINGUNITS 2 it also
   gets the default photometric data. */
EXPORT Dwg_Entity_LIGHT *
dwg_add_LIGHT (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
               const char *restrict name, const BITCODE_BL light_type,
               const dwg_point_3d *restrict position,
               const dwg_point_3d *restrict target, const double intensity,
               const double hotspot_angle, const double falloff_angle)
{
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr && !err ? hdr->parent : NULL;
    if (!dwg)
      return NULL;
    if (light_type < LIGHT_TYPE_DISTANT
        || (light_type > LIGHT_TYPE_SPOT && light_type != 10))
      {
        api_add_error (dwg, DWG_ERR_VALUEOUTOFBOUNDS, "Invalid LIGHT type %u",
                       (unsigned)light_type);
        return NULL;
      }
    REQUIRE_CLASS ("LIGHT");
  }
  {
    BITCODE_T lightingunits;
    API_ADD_ENTITY (LIGHT);
    _obj->class_version = 1;
    _obj->name = dwg_add_u8_input (dwg, name);
    _obj->type = light_type;
    _obj->status = 1;
    _obj->light_color.index = 7;
    _obj->light_color.rgb = 0xc2ffffff;
    _obj->light_color.method = DWG_COLOR_METHOD_ACI;
    _obj->intensity = intensity;
    _obj->position.x = position->x;
    _obj->position.y = position->y;
    _obj->position.z = position->z;
    _obj->target.x = target->x;
    _obj->target.y = target->y;
    _obj->target.z = target->z;
    _obj->attenuation_start_limit = 1.0;
    _obj->attenuation_end_limit = 10.0;
    _obj->hotspot_angle = hotspot_angle;
    _obj->falloff_angle = falloff_angle;
    _obj->cast_shadows = 1;
    _obj->shadow_map_size = 256;
    _obj->shadow_map_softness = 1;
    // The decoder takes is_photometric from the dictvar LIGHTINGUNITS
    lightingunits = dwg_variable_dict (dwg, "LIGHTINGUNITS");
    if (bit_eq_T (lightingunits, "2"))
      {
        _obj->is_photometric = 1;
        _obj->has_photometric_data = 1;
        _obj->webfile = dwg_add_u8_input (dwg, "");
        _obj->physical_intensity = 1500.0;
        _obj->illuminance_dist = 1.0;
        _obj->lamp_color_temp = 3600.0;
        _obj->lamp_color_rgb = 0xffffff;
        _obj->extlight_length = 1.0;
        _obj->extlight_width = 1.0;
        _obj->extlight_radius = 1.0;
      }
    return _obj;
  }
}

/* ObjectARX: AcDbSun::AcDbSun (); setOn (is_on);
     setDateTime (julian_day, msecs); setIntensity (intensity);
     setShadowOn (true); then the setSun (sun_id, sun) of the owner:
     AcDbViewportTableRecord, AcDbViewTableRecord or AcDbViewport.
   vp is a VPORT, VIEW or VIEWPORT, or NULL for the *Active VPORT. The owner
   references its SUN since r2007. The date is the julian day, the time the
   msecs since midnight. An existing SUN of vp is updated, not replaced. */
EXPORT Dwg_Object_SUN *
dwg_add_SUN (Dwg_Data *restrict dwg, Dwg_Object *restrict vp, const int is_on,
             const BITCODE_BL julian_day, const BITCODE_BL msecs,
             const double intensity)
{
  BITCODE_H *sunp;
  BITCODE_RLL vphdl;
  Dwg_Object_SUN *_sun = NULL;
  if (!vp)
    {
      BITCODE_H ref = dwg_find_tablehandle_silent (dwg, "*Active", "VPORT");
      vp = ref ? dwg_ref_object (dwg, ref) : NULL;
      if (!vp)
        {
          api_add_error (dwg, DWG_ERR_INVALIDHANDLE, "SUN: no *Active VPORT");
          return NULL;
        }
    }
  switch (vp->fixedtype)
    {
    case DWG_TYPE_VPORT:
      sunp = &vp->tio.object->tio.VPORT->sun;
      break;
    case DWG_TYPE_VIEW:
      sunp = &vp->tio.object->tio.VIEW->sun;
      break;
    case DWG_TYPE_VIEWPORT:
      sunp = &vp->tio.entity->tio.VIEWPORT->sun;
      break;
    default:
      api_add_error (dwg, DWG_ERR_INVALIDTYPE, "SUN can not be added to %s",
                     dwg_type_name (vp->fixedtype));
      return NULL;
    }
  vphdl = vp->handle.value;
  if (*sunp)
    {
      Dwg_Object *sunobj = dwg_ref_object (dwg, *sunp);
      if (sunobj && sunobj->fixedtype == DWG_TYPE_SUN)
        _sun = sunobj->tio.object->tio.SUN;
    }
  if (!_sun)
    {
      REQUIRE_CLASS ("SUN");
      {
        // the owner struct does not move, only dwg->object[]
        API_ADD_OBJECT (SUN);
        obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, vphdl, obj);
        *sunp = dwg_add_handleref (dwg, 3, obj->handle.value, NULL);
        _obj->class_version = 1;
        _obj->color.index = 7;
        _obj->color.rgb = 0xc2ffffff;
        _obj->color.method = DWG_COLOR_METHOD_ACI;
        _obj->has_shadow = 1;
        _obj->shadow_type = 2;
        _obj->shadow_mapsize = 256;
        _obj->shadow_softness = 1;
        // the new refs have no ref->obj yet: resolve them before writing
        dwg->dirty_refs = 1;
        _sun = _obj;
      }
    }
  _sun->is_on = is_on ? 1 : 0;
  _sun->julian_day = julian_day;
  _sun->msecs = msecs;
  _sun->intensity = intensity;
  return _sun;
}

/* ObjectARX: AcDbCamera::AcDbCamera (); setView (view_id)
   The camera glyph of the named VIEW, shown with CAMERADISPLAY. */
EXPORT Dwg_Entity_CAMERA *
dwg_add_CAMERA (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                const Dwg_Object_VIEW *restrict view)
{
  BITCODE_RLL viewhdl;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = hdr && !err ? hdr->parent : NULL;
    Dwg_Object *viewobj = dwg ? dwg_obj_generic_to_object (view, &err) : NULL;
    if (!viewobj || err || viewobj->fixedtype != DWG_TYPE_VIEW)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE, "CAMERA needs a VIEW");
        return NULL;
      }
    viewhdl = viewobj->handle.value;
    REQUIRE_CLASS ("CAMERA");
  }
  {
    API_ADD_ENTITY (CAMERA);
    _obj->view = dwg_add_handleref (dwg, 5, viewhdl, NULL);
    dwg->header_vars.CAMERADISPLAY = 1;
    dwg->dirty_refs = 1;
    return _obj;
  }
}

/* ObjectARX: AcDbGeoData::AcDbGeoData ();
     setBlockTableRecordId (blkhdr); setCoordinateType (coord_type);
     setCoordinateSystem (coord_system_def); setDesignPoint (design_pt);
     setReferencePoint (ref_pt); setHorizontalUnitScale (unit_scale_horiz);
     setHorizontalUnits (units_value_horiz); postToDb (&id)
   postToDb adds it to the extension dictionary of blkhdr (normally the
   model space) as ACAD_GEOGRAPHICDATA, and fails if there is one already.
   coord_type: 1 local grid, 2 projected grid, 3 geographic (lat/long).
   coord_system_def: the coordinate system id or XML, maybe NULL.
   units_value_horiz: the AcDb::UnitsValue, e.g. 6 meters. */
EXPORT Dwg_Object_GEODATA *
dwg_add_GEODATA (Dwg_Object_BLOCK_HEADER *restrict blkhdr,
                 const BITCODE_BS coord_type,
                 const char *restrict coord_system_def,
                 const dwg_point_3d *restrict design_pt,
                 const dwg_point_3d *restrict ref_pt,
                 const double unit_scale_horiz,
                 const BITCODE_BL units_value_horiz)
{
  Dwg_Data *_dwg;
  Dwg_Object_DICTIONARY *_xdict = NULL;
  BITCODE_RLL hosthdl, xdicthdl = 0;
  {
    int err;
    Dwg_Object *hdr = dwg_obj_generic_to_object (blkhdr, &err);
    Dwg_Data *dwg = _dwg = hdr && !err ? hdr->parent : NULL;
    Dwg_Object *xdict;
    if (!dwg || hdr->fixedtype != DWG_TYPE_BLOCK_HEADER)
      {
        api_add_error (dwg, DWG_ERR_INVALIDTYPE,
                       "GEODATA needs a BLOCK_HEADER");
        return NULL;
      }
    REQUIRE_CLASS ("GEODATA");
    hosthdl = hdr->handle.value;
    xdict = hdr->tio.object->xdicobjhandle
                ? dwg_ref_object (dwg, hdr->tio.object->xdicobjhandle)
                : NULL;
    if (xdict && xdict->fixedtype == DWG_TYPE_DICTIONARY)
      {
        if (dwg_find_dicthandle (dwg, hdr->tio.object->xdicobjhandle,
                                 "ACAD_GEOGRAPHICDATA"))
          {
            api_add_error (dwg, DWG_ERR_INVALIDHANDLE,
                           "GEODATA: ACAD_GEOGRAPHICDATA exists already");
            return NULL;
          }
        _xdict = xdict->tio.object->tio.DICTIONARY;
        xdicthdl = xdict->handle.value;
      }
  }
  if (!_xdict)
    {
      Dwg_Data *dwg = _dwg;
      Dwg_Object *hdr;
      _xdict = dwg_add_DICTIONARY (dwg, NULL, NULL, 0);
      if (!_xdict)
        return NULL;
      _xdict->is_hardowner = 1;
      xdicthdl = dwg_obj_generic_handlevalue (_xdict);
      _xdict->parent->ownerhandle = dwg_add_handleref (dwg, 4, hosthdl, NULL);
      // dwg->object[] may have moved
      hdr = dwg_resolve_handle (dwg, hosthdl);
      if (!hdr)
        return NULL;
      hdr->tio.object->xdicobjhandle
          = dwg_add_handleref (dwg, 3, xdicthdl, NULL);
      hdr->tio.object->is_xdic_missing = 0;
    }
  {
    Dwg_Data *dwg = _dwg;
    char tag[96];
    API_ADD_OBJECT (GEODATA);
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, xdicthdl, obj);
    add_obj_reactor (obj->tio.object, xdicthdl);
    dwg_add_DICTIONARY_item (_xdict, "ACAD_GEOGRAPHICDATA", obj->handle.value);
    _obj->class_version = 2;
    _obj->host_block = dwg_add_handleref (dwg, 4, hosthdl, NULL);
    _obj->coord_type = coord_type;
    _obj->design_pt.x = design_pt->x;
    _obj->design_pt.y = design_pt->y;
    _obj->design_pt.z = design_pt->z;
    _obj->ref_pt.x = ref_pt->x;
    _obj->ref_pt.y = ref_pt->y;
    _obj->ref_pt.z = ref_pt->z;
    _obj->unit_scale_horiz = unit_scale_horiz;
    _obj->units_value_horiz = units_value_horiz;
    _obj->unit_scale_vert = unit_scale_horiz;
    _obj->units_value_vert = units_value_horiz;
    _obj->up_dir.z = 1.0;
    _obj->north_dir.y = 1.0;
    _obj->scale_vec.x = _obj->scale_vec.y = _obj->scale_vec.z = 1.0;
    _obj->scale_est = 1;
    _obj->user_scale_factor = 1.0;
    _obj->coord_system_def
        = dwg_add_u8_input (dwg, coord_system_def ? coord_system_def : "");
    // latitude longitude
    snprintf (tag, sizeof (tag), "<georss:point>%.4f %.4f</georss:point>",
              ref_pt->y, ref_pt->x);
    _obj->geo_rss_tag = dwg_add_u8_input (dwg, tag);
    // obsolete, only in r2007 and older, as in the spec and free
    if (dwg->header.from_version <= R_2007)
      {
        _obj->coord_system_datum = dwg_add_u8_input (dwg, "");
        _obj->coord_system_wkt = dwg_add_u8_input (dwg, "");
      }
    _obj->observation_from_tag = dwg_add_u8_input (dwg, "");
    _obj->observation_to_tag = dwg_add_u8_input (dwg, "");
    _obj->observation_coverage_tag = dwg_add_u8_input (dwg, "");
    dwg->dirty_refs = 1;
    return _obj;
  }
}

static void
dwg_material_mapper_init (Dwg_MATERIAL_mapper *restrict map)
{
  map->blendfactor = 1.0;
  map->projection = 2;
  map->tiling = 1;
  map->autotransform = 1;
  map->transmatrix = (BITCODE_BD *)calloc (16, sizeof (BITCODE_BD));
  if (map->transmatrix)
    map->transmatrix[0] = map->transmatrix[5] = map->transmatrix[10]
        = map->transmatrix[15] = 1.0;
}

static Dwg_Object_MATERIAL *
dwg_add_MATERIAL_item (Dwg_Data *restrict dwg, const char *restrict name,
                       Dwg_Object_DICTIONARY *restrict _dict,
                       const BITCODE_RLL dict_hdl)
{
  API_ADD_OBJECT (MATERIAL);
  _obj->name = dwg_add_u8_input (dwg, name);
  _obj->description = dwg_add_u8_input (dwg, "");
  _obj->ambient_color.factor = 1.0;
  _obj->diffuse_color.factor = 1.0;
  _obj->specular_color.factor = 1.0;
  dwg_material_mapper_init (&_obj->diffusemap);
  dwg_material_mapper_init (&_obj->specularmap);
  dwg_material_mapper_init (&_obj->reflectionmap);
  dwg_material_mapper_init (&_obj->opacitymap);
  dwg_material_mapper_init (&_obj->bumpmap);
  dwg_material_mapper_init (&_obj->refractionmap);
  _obj->specular_gloss_factor = 0.5;
  _obj->opacity_percent = 1.0;
  _obj->refraction_index = 1.0;
  _obj->channel_flags = 127;
  obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, dict_hdl, obj);
  add_obj_reactor (obj->tio.object, dict_hdl);
  dwg_add_DICTIONARY_item (_dict, name, obj->handle.value);
  return _obj;
}

/* VBA: Materials.Add (Name)
   Creates the NOD ACAD_MATERIAL with the ByBlock, ByLayer and Global
   materials if missing. An existing material of that name is returned. */
EXPORT Dwg_Object_MATERIAL *
dwg_add_MATERIAL (Dwg_Data *restrict dwg, const char *restrict name)
{
  Dwg_Object_Ref *dictref;
  Dwg_Object *dict;
  Dwg_Object_DICTIONARY *_dict;
  BITCODE_RLL dict_hdl;
  BITCODE_BL i;
  int created = 0;

  REQUIRE_CLASS ("MATERIAL");
  dictref = dwg_find_dictionary (dwg, "ACAD_MATERIAL");
  if (!dictref)
    {
      dwg_add_DICTIONARY (dwg, "ACAD_MATERIAL", NULL, UINT64_C (0));
      dictref = dwg_find_dictionary (dwg, "ACAD_MATERIAL");
      created = 1;
    }
  dict = dictref ? dwg_ref_object (dwg, dictref) : NULL;
  if (!dict || dict->fixedtype != DWG_TYPE_DICTIONARY)
    {
      api_add_error (dwg, DWG_ERR_INVALIDHANDLE,
                     "dwg_add_MATERIAL: no ACAD_MATERIAL dictionary");
      return NULL;
    }
  _dict = dict->tio.object->tio.DICTIONARY;
  dict_hdl = dict->handle.value;
  if (!dwg->header_vars.DICTIONARY_MATERIAL
      || !dwg->header_vars.DICTIONARY_MATERIAL->absolute_ref)
    dwg->header_vars.DICTIONARY_MATERIAL
        = dwg_add_handleref (dwg, 5, dict_hdl, NULL);
  if (created)
    {
      dwg_add_MATERIAL_item (dwg, "ByBlock", _dict, dict_hdl);
      dwg_add_MATERIAL_item (dwg, "ByLayer", _dict, dict_hdl);
      dwg_add_MATERIAL_item (dwg, "Global", _dict, dict_hdl);
    }
  for (i = 0; i < _dict->numitems; i++)
    {
      if (_dict->texts && _dict->texts[i] && _dict->itemhandles
          && bit_eq_T (_dict->texts[i], name))
        {
          Dwg_Object *mat = dwg_ref_object (dwg, _dict->itemhandles[i]);
          if (mat && mat->fixedtype == DWG_TYPE_MATERIAL)
            {
              LOG_TRACE ("MATERIAL %s already exists\n", name);
              return mat->tio.object->tio.MATERIAL;
            }
        }
    }
  return dwg_add_MATERIAL_item (dwg, name, _dict, dict_hdl);
}

/* VBA: PlotConfigurations.Add (Name, ModelType)
   model_type: 1 for Model space, 0 for Paper space (layout) plots. */
EXPORT Dwg_Object_PLOTSETTINGS *
dwg_add_PLOTSETTINGS (Dwg_Data *restrict dwg, const char *restrict name,
                      const int model_type)
{
  Dwg_Object_Ref *dictref;
  Dwg_Object *dict;
  Dwg_Object_DICTIONARY *_dict;
  BITCODE_RLL dict_hdl;
  {
    REQUIRE_CLASS ("PLOTSETTINGS");
    dictref = dwg_find_dictionary (dwg, "ACAD_PLOTSETTINGS");
    if (!dictref)
      {
        dwg_add_DICTIONARY (dwg, "ACAD_PLOTSETTINGS", NULL, UINT64_C (0));
        dictref = dwg_find_dictionary (dwg, "ACAD_PLOTSETTINGS");
      }
    dict = dictref ? dwg_ref_object (dwg, dictref) : NULL;
    if (!dict || dict->fixedtype != DWG_TYPE_DICTIONARY)
      {
        api_add_error (
            dwg, DWG_ERR_INVALIDHANDLE,
            "dwg_add_PLOTSETTINGS: no ACAD_PLOTSETTINGS dictionary");
        return NULL;
      }
    _dict = dict->tio.object->tio.DICTIONARY;
    dict_hdl = dict->handle.value;
    if (!dwg->header_vars.DICTIONARY_PLOTSETTINGS
        || !dwg->header_vars.DICTIONARY_PLOTSETTINGS->absolute_ref)
      dwg->header_vars.DICTIONARY_PLOTSETTINGS
          = dwg_add_handleref (dwg, 5, dict_hdl, NULL);
  }
  {
    API_ADD_OBJECT (PLOTSETTINGS);
    // DXF 1: the page setup name
    _obj->printer_cfg_file = dwg_add_u8_input (dwg, name);
    _obj->paper_size = dwg_add_u8_input (dwg, "none_device");
    _obj->canonical_media_name
        = dwg_add_u8_input (dwg, "Letter_(8.50_x_11.00_Inches)");
    // UseStandardScale, PlotPlotStyles, PrintLineweights,
    // DrawViewportsFirst
    _obj->plot_flags = 688;
    if (model_type)
      _obj->plot_flags |= 1024; // ModelType
    _obj->left_margin = 6.35;
    _obj->bottom_margin = 6.35;
    _obj->right_margin = 6.35;
    _obj->top_margin = 6.35;
    _obj->paper_width = 215.9;
    _obj->paper_height = 279.4;
    _obj->plot_paper_unit = 1; // mm
    _obj->plot_rotation_mode = 1;
    _obj->plot_type = model_type ? 0 : 5; // display or layout
    _obj->paper_units = 1.0;
    _obj->drawing_units = 1.0;
    _obj->std_scale_type = model_type ? 0 : 16; // scaled to fit or 1:1
    _obj->std_scale_factor = 1.0;
    _obj->shadeplot_reslevel = 2; // normal
    _obj->shadeplot_customdpi = 300;
    obj->tio.object->ownerhandle = dwg_add_handleref (dwg, 4, dict_hdl, obj);
    add_obj_reactor (obj->tio.object, dict_hdl);
    dwg_add_DICTIONARY_item (_dict, name, obj->handle.value);
    return _obj;
  }
}

// XREFPANELOBJECT
// XYPARAMETERENTITY

// #endif /* USE_WRITE */
