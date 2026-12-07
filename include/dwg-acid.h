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
 * dwg-acid.h: the structs of the ACID classes, Inventor drawings.
 * A part of dwg.h, which includes it.
 * written by Reini Urban
 */

#ifndef DWG_H
#  include "dwg.h"
#elif !defined DWG_ACID_H
#  define DWG_ACID_H

/* Start of the ACID classes */
/* ACID: the objects of an Inventor drawing (IDW), exported as DWG.
   The named object dictionary has them as IDW_VERSION, IDW_INTERNAL_VERSION,
   IDW_NOTIFIER, IDW_MAPPINGS and the IDW_DICT_ROOT dictionary with the
   streams.
   AcIdVersion, AcIdObjectToNotify and AcIdComplexEntity are from the
   Inventor drawing enabler AcIdViewObj.dbx, AcIdStream from an
   AcModelDocObj.tx module. AcIdInternalVersion and AcIdMappings have no
   enabler: their layout is from the DWGs of Inventor 2018 only.
   The AcIdBlockReference is the ACIDBLOCKREFERENCE entity in dwg.h. */

/* AcIdVersion (AcIdViewObj.dbx) */
typedef struct _dwg_object_ACIDVERSION
{
  struct _dwg_object_object *parent;
  BITCODE_BL version; /*!< 1 */
} Dwg_Object_ACIDVERSION;

/* AcIdInternalVersion */
typedef struct _dwg_object_ACIDINTERNALVERSION
{
  struct _dwg_object_object *parent;
  BITCODE_BL version; /*!< 3 */
} Dwg_Object_ACIDINTERNALVERSION;

/* AcIdStream (AcModelDocObj.tx): a stream of the storage of the drawing */
typedef struct _dwg_object_ACIDSTREAM
{
  struct _dwg_object_object *parent;
  BITCODE_BL class_version; /*!< DXF 90, 1 */
  BITCODE_BL data_size;     /*!< DXF 90 */
  BITCODE_TF data;          /*!< DXF 310 */
} Dwg_Object_ACIDSTREAM;

typedef struct _dwg_ACIDOBJECTTONOTIFY_object
{
  struct _dwg_object_ACIDOBJECTTONOTIFY *parent;
  BITCODE_H object;
  BITCODE_BL status; /*!< the modified status of the object */
} Dwg_ACIDOBJECTTONOTIFY_object;

/* AcIdObjectToNotify (AcIdViewObj.dbx) */
typedef struct _dwg_object_ACIDOBJECTTONOTIFY
{
  struct _dwg_object_object *parent;
  BITCODE_BL num_objects;
  Dwg_ACIDOBJECTTONOTIFY_object *objects;
} Dwg_Object_ACIDOBJECTTONOTIFY;

/* An object of the drawing by its Inventor id, a hex number */
typedef struct _dwg_ACIDMAPPINGS_entry
{
  struct _dwg_object_ACIDMAPPINGS *parent;
  BITCODE_T key;
  BITCODE_H ref; /*!< not with the map 3 */
} Dwg_ACIDMAPPINGS_entry;

/* The 9 maps of the drawing: 0 the layers, 2 the text styles, 4 the layouts,
   6 the dimstyles. Of a sheet: 0 the block references, 3 only keys. */
typedef struct _dwg_ACIDMAPPINGS_map
{
  struct _dwg_object_ACIDMAPPINGS *parent;
  BITCODE_BL num_entries;
  Dwg_ACIDMAPPINGS_entry *entries;
} Dwg_ACIDMAPPINGS_map;

typedef struct _dwg_ACIDMAPPINGS_view
{
  struct _dwg_object_ACIDMAPPINGS *parent;
  BITCODE_T key;
  BITCODE_H insert;   /*!< INSERT */
  BITCODE_H blockref; /*!< ACIDBLOCKREFERENCE or NULL */
  BITCODE_B flag1;    /*!< 0 */
  BITCODE_B has_blockref;
  BITCODE_B flag3; /*!< 1 */
} Dwg_ACIDMAPPINGS_view;

typedef struct _dwg_ACIDMAPPINGS_subview
{
  struct _dwg_object_ACIDMAPPINGS *parent;
  BITCODE_T key;
  BITCODE_H blockref; /*!< ACIDBLOCKREFERENCE */
  BITCODE_B flag;     /*!< 0 */
} Dwg_ACIDMAPPINGS_subview;

typedef struct _dwg_ACIDMAPPINGS_sheet
{
  struct _dwg_object_ACIDMAPPINGS *parent;
  BITCODE_BL flags; /*!< 1 */
  BITCODE_T name;
  BITCODE_T name2;
  BITCODE_BL num_maps; /*!< always 9, not in the DWG */
  Dwg_ACIDMAPPINGS_map *maps;
  BITCODE_BL num_views;
  Dwg_ACIDMAPPINGS_view *views;
  BITCODE_BL num_subviews;
  Dwg_ACIDMAPPINGS_subview *subviews;
  BITCODE_BL num_unknown; /*!< 0 */
  BITCODE_T layer_key;
  BITCODE_H layer; /*!< LAYER *IDW_BlockReferenceLayer */
} Dwg_ACIDMAPPINGS_sheet;

/* AcIdMappings */
typedef struct _dwg_object_ACIDMAPPINGS
{
  struct _dwg_object_object *parent;
  BITCODE_BL num_maps; /*!< always 9, not in the DWG */
  Dwg_ACIDMAPPINGS_map *maps;
  BITCODE_BL num_sheets;
  Dwg_ACIDMAPPINGS_sheet *sheets;
} Dwg_Object_ACIDMAPPINGS;

/* AcIdLineData (AcIdViewObj.dbx) */
typedef struct _dwg_ACIDCOMPLEXENTITY_line
{
  struct _dwg_entity_ACIDCOMPLEXENTITY *parent;
  BITCODE_3BD start;
  BITCODE_3BD end;
  BITCODE_H ref;
} Dwg_ACIDCOMPLEXENTITY_line;

typedef struct _dwg_ACIDCOMPLEXENTITY_circle
{
  struct _dwg_entity_ACIDCOMPLEXENTITY *parent;
  BITCODE_3BD center;
  BITCODE_3BD normal;
  BITCODE_BD radius;
} Dwg_ACIDCOMPLEXENTITY_circle;

typedef struct _dwg_ACIDCOMPLEXENTITY_arc
{
  struct _dwg_entity_ACIDCOMPLEXENTITY *parent;
  BITCODE_3BD center;
  BITCODE_3BD normal;
  BITCODE_BD radius;
  BITCODE_3BD ref_vector; /*!< to the start point */
  BITCODE_BD angle;       /*!< the included angle */
} Dwg_ACIDCOMPLEXENTITY_arc;

/* AcIdComplexEntity (AcIdViewObj.dbx): the logical curves of e.g. a center
   line, and the graphical curves, the segments which are drawn of them. */
typedef struct _dwg_entity_ACIDCOMPLEXENTITY
{
  struct _dwg_object_entity *parent;
  BITCODE_BL num_logical_lines;
  Dwg_ACIDCOMPLEXENTITY_line *logical_lines;
  BITCODE_BL num_logical_circles;
  Dwg_ACIDCOMPLEXENTITY_circle *logical_circles;
  BITCODE_BL num_logical_arcs;
  Dwg_ACIDCOMPLEXENTITY_arc *logical_arcs;
  BITCODE_BL num_graphical_lines;
  Dwg_ACIDCOMPLEXENTITY_line *graphical_lines;
  BITCODE_BL num_graphical_circles;
  Dwg_ACIDCOMPLEXENTITY_circle *graphical_circles;
  BITCODE_BL num_graphical_arcs;
  Dwg_ACIDCOMPLEXENTITY_arc *graphical_arcs;
} Dwg_Entity_ACIDCOMPLEXENTITY;
/* The view entities AcIdViewArc, AcIdViewCircle, AcIdViewEllipse,
   AcIdViewLine and AcIdViewSpline (AcIdViewObj.dbx): curves of a drawing
   view. They only store the viewport of their view, not their geometry. */
typedef struct _dwg_entity_ACIDVIEWARC
{
  struct _dwg_object_entity *parent;
  BITCODE_H viewport; /*!< DXF 0. no accessor name */
} Dwg_Entity_ACIDVIEWARC;

typedef struct _dwg_entity_ACIDVIEWCIRCLE
{
  struct _dwg_object_entity *parent;
  BITCODE_H viewport; /*!< DXF 0. no accessor name */
} Dwg_Entity_ACIDVIEWCIRCLE;

typedef struct _dwg_entity_ACIDVIEWELLIPSE
{
  struct _dwg_object_entity *parent;
  BITCODE_H viewport; /*!< DXF 0. no accessor name */
} Dwg_Entity_ACIDVIEWELLIPSE;

typedef struct _dwg_entity_ACIDVIEWLINE
{
  struct _dwg_object_entity *parent;
  BITCODE_H viewport; /*!< DXF 0. no accessor name */
} Dwg_Entity_ACIDVIEWLINE;

typedef struct _dwg_entity_ACIDVIEWSPLINE
{
  struct _dwg_object_entity *parent;
  BITCODE_H viewport; /*!< DXF 0. no accessor name */
} Dwg_Entity_ACIDVIEWSPLINE;

/* End of the ACID classes */

#endif /* DWG_ACID_H */
