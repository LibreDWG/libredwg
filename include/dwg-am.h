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
 * dwg-am.h: the structs of the AM classes, Mechanical.
 * A part of dwg.h, which includes it.
 * written by Reini Urban
 */

#ifndef DWG_H
#  include "dwg.h"
#elif !defined DWG_AM_H
#  define DWG_AM_H

/* Start of the AM classes */
/* AM: Mechanical, with the ODA Mechanical names.
   A database object reads its implementation class (...Impl), which reads its
   base implementation class first.
   Generated from the TM_AcMeOE.tx module. */

/* DbRef (TM_AcMeOE.tx) */
typedef struct _dwg_DbRef
{
  BITCODE_RCd type;
  BITCODE_H id;
  BITCODE_H vdb_id;
  BITCODE_T handle;
  BITCODE_T handle_2;
  BITCODE_T handle_3;
  BITCODE_T handle_3b;
} Dwg_DbRef;

/* AcMeObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMeObjectImpl
{
  Dwg_DbRef ref;
  BITCODE_RC flags;
} Dwg_AcMeObjectImpl;

/* AcDmViewAnnotationImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewAnnotationImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRef unknown_38;
  BITCODE_B unknown_58;
  BITCODE_B unknown_59;
} Dwg_AcDmViewAnnotationImpl;

typedef struct _dwg_DbRefAcMeValArray_refs
{
  Dwg_DbRef ref;
} Dwg_DbRefAcMeValArray_refs;

/* DbRefAcMeValArray (TM_AcMeOE.tx) */
typedef struct _dwg_DbRefAcMeValArray
{
  BITCODE_BL count;
  BITCODE_BL phys_length;
  BITCODE_BL grow_length;
  Dwg_DbRefAcMeValArray_refs *refs;
} Dwg_DbRefAcMeValArray;

/* AcDmCtrlineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmCtrlineImpl
{
  Dwg_AcDmViewAnnotationImpl base;
  Dwg_DbRefAcMeValArray unknown_60;
  BITCODE_RC unknown_70;
  BITCODE_BD unknown_78;
  BITCODE_BD unknown_80;
  BITCODE_B unknown_88;
} Dwg_AcDmCtrlineImpl;

/* AcAdCtrlineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAdCtrlineImpl
{
  Dwg_AcDmCtrlineImpl base;
} Dwg_AcAdCtrlineImpl;

/* AcAdBullsEyeClImpl_ObjectIdAndInt8 (AecBase.tx) */
typedef struct _dwg_AcAdBullsEyeClImpl_ObjectIdAndInt8
{
  BITCODE_RCd type;
  BITCODE_H id;
  BITCODE_H vdb_id;
  BITCODE_T handle;
} Dwg_AcAdBullsEyeClImpl_ObjectIdAndInt8;

/* AcRfGeomImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfGeomImpl
{
  BITCODE_BS rf_version;
  Dwg_DbRef ent_res;
  BITCODE_BS status;
  BITCODE_BS unknown_2a;
} Dwg_AcRfGeomImpl;

/* AcRfInfPointImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfInfPointImpl
{
  Dwg_AcRfGeomImpl base;
  BITCODE_3BD point;
} Dwg_AcRfInfPointImpl;

/* AcRfPointArcImpl_Nested2 (AecBase.tx) */
typedef struct _dwg_AcRfPointArcImpl_Nested2
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointArcImpl_Nested2;

/* AcRfPointEllipseImpl_Nested2 (AecBase.tx) */
typedef struct _dwg_AcRfPointEllipseImpl_Nested2
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointEllipseImpl_Nested2;

/* AcRfPointLineImpl_Nested2 (AecBase.tx) */
typedef struct _dwg_AcRfPointLineImpl_Nested2
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointLineImpl_Nested2;

/* AcRfPointLnLnImpl_Nested2 (AecBase.tx) */
typedef struct _dwg_AcRfPointLnLnImpl_Nested2
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_lines;
} Dwg_AcRfPointLnLnImpl_Nested2;

/* AcRfPointPolylineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfPointPolylineImpl
{
  Dwg_AcRfInfPointImpl base;
  Dwg_AcRfGeomImpl polyline;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointPolylineImpl;

/* AmdtRfGeomPartImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtRfGeomPartImpl
{
  Dwg_AcRfGeomImpl base;
  BITCODE_BS part_version;
  Dwg_DbRefAcMeValArray path;
} Dwg_AmdtRfGeomPartImpl;

/* AcRfGeom_Nested2 (AecBase.tx) */
typedef struct _dwg_AcRfGeom_Nested2
{
  BITCODE_T class_name;
  BITCODE_B class_name_is_AcRfGeom; /* class_name is "AcRfGeom" */
  Dwg_AcRfGeomImpl geom;
  BITCODE_B class_name_is_AcRfCurve; /* class_name is "AcRfCurve" */
  BITCODE_B class_name_is_AcRfCircArc; /* class_name is "AcRfCircArc" */
  BITCODE_B class_name_is_AcRfEllipse; /* class_name is "AcRfEllipse" */
  BITCODE_B class_name_is_AcRfLine; /* class_name is "AcRfLine" */
  BITCODE_B class_name_is_AcRfPolyline; /* class_name is "AcRfPolyline" */
  BITCODE_B class_name_is_AcRfSplineCrv; /* class_name is "AcRfSplineCrv" */
  BITCODE_B class_name_is_AcRfPoint; /* class_name is "AcRfPoint" */
  BITCODE_B class_name_is_AcRfSurface; /* class_name is "AcRfSurface" */
  BITCODE_B class_name_is_AcRfCylinder; /* class_name is "AcRfCylinder" */
  BITCODE_B class_name_is_AcRfPlane; /* class_name is "AcRfPlane" */
  BITCODE_B class_name_is_AcRfInfPoint; /* class_name is "AcRfInfPoint" */
  Dwg_AcRfInfPointImpl inf_point;
  BITCODE_B class_name_is_AcRfPointArc; /* class_name is "AcRfPointArc" */
  Dwg_AcRfPointArcImpl_Nested2 point_arc;
  BITCODE_B class_name_is_AcRfPointEllipse; /* class_name is "AcRfPointEllipse" */
  Dwg_AcRfPointEllipseImpl_Nested2 point_ellipse;
  BITCODE_B class_name_is_AcRfPointLine; /* class_name is "AcRfPointLine" */
  Dwg_AcRfPointLineImpl_Nested2 point_line;
  BITCODE_B class_name_is_AcRfPointLnLn; /* class_name is "AcRfPointLnLn" */
  Dwg_AcRfPointLnLnImpl_Nested2 point_lnln;
  BITCODE_B class_name_is_AcRfPointPolyline; /* class_name is "AcRfPointPolyline" */
  Dwg_AcRfPointPolylineImpl point_polyline;
  BITCODE_B class_name_is_AmdtRfGeomPart; /* class_name is "AmdtRfGeomPart" */
  Dwg_AmdtRfGeomPartImpl geom_part;
} Dwg_AcRfGeom_Nested2;

/* AcRfPointArcImpl_Nested (AecBase.tx) */
typedef struct _dwg_AcRfPointArcImpl_Nested
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  Dwg_AcRfGeom_Nested2 curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointArcImpl_Nested;

/* AcRfPointEllipseImpl_Nested (AecBase.tx) */
typedef struct _dwg_AcRfPointEllipseImpl_Nested
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  Dwg_AcRfGeom_Nested2 curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointEllipseImpl_Nested;

/* AcRfPointLineImpl_Nested (AecBase.tx) */
typedef struct _dwg_AcRfPointLineImpl_Nested
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  Dwg_AcRfGeom_Nested2 curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointLineImpl_Nested;

/* AcRfPointLnLnImpl_Nested (AecBase.tx) */
typedef struct _dwg_AcRfPointLnLnImpl_Nested
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_lines;
  Dwg_AcRfGeom_Nested2 line1;
  Dwg_AcRfGeom_Nested2 line2;
} Dwg_AcRfPointLnLnImpl_Nested;

/* AcRfGeom_Nested (AecBase.tx) */
typedef struct _dwg_AcRfGeom_Nested
{
  BITCODE_T class_name;
  BITCODE_B class_name_is_AcRfGeom; /* class_name is "AcRfGeom" */
  Dwg_AcRfGeomImpl geom;
  BITCODE_B class_name_is_AcRfCurve; /* class_name is "AcRfCurve" */
  BITCODE_B class_name_is_AcRfCircArc; /* class_name is "AcRfCircArc" */
  BITCODE_B class_name_is_AcRfEllipse; /* class_name is "AcRfEllipse" */
  BITCODE_B class_name_is_AcRfLine; /* class_name is "AcRfLine" */
  BITCODE_B class_name_is_AcRfPolyline; /* class_name is "AcRfPolyline" */
  BITCODE_B class_name_is_AcRfSplineCrv; /* class_name is "AcRfSplineCrv" */
  BITCODE_B class_name_is_AcRfPoint; /* class_name is "AcRfPoint" */
  BITCODE_B class_name_is_AcRfSurface; /* class_name is "AcRfSurface" */
  BITCODE_B class_name_is_AcRfCylinder; /* class_name is "AcRfCylinder" */
  BITCODE_B class_name_is_AcRfPlane; /* class_name is "AcRfPlane" */
  BITCODE_B class_name_is_AcRfInfPoint; /* class_name is "AcRfInfPoint" */
  Dwg_AcRfInfPointImpl inf_point;
  BITCODE_B class_name_is_AcRfPointArc; /* class_name is "AcRfPointArc" */
  Dwg_AcRfPointArcImpl_Nested point_arc;
  BITCODE_B class_name_is_AcRfPointEllipse; /* class_name is "AcRfPointEllipse" */
  Dwg_AcRfPointEllipseImpl_Nested point_ellipse;
  BITCODE_B class_name_is_AcRfPointLine; /* class_name is "AcRfPointLine" */
  Dwg_AcRfPointLineImpl_Nested point_line;
  BITCODE_B class_name_is_AcRfPointLnLn; /* class_name is "AcRfPointLnLn" */
  Dwg_AcRfPointLnLnImpl_Nested point_lnln;
  BITCODE_B class_name_is_AcRfPointPolyline; /* class_name is "AcRfPointPolyline" */
  Dwg_AcRfPointPolylineImpl point_polyline;
  BITCODE_B class_name_is_AmdtRfGeomPart; /* class_name is "AmdtRfGeomPart" */
  Dwg_AmdtRfGeomPartImpl geom_part;
} Dwg_AcRfGeom_Nested;

/* AcRfPointArcImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfPointArcImpl
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  Dwg_AcRfGeom_Nested curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointArcImpl;

/* AcRfPointEllipseImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfPointEllipseImpl
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  Dwg_AcRfGeom_Nested curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointEllipseImpl;

/* AcRfPointLineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfPointLineImpl
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_curve;
  Dwg_AcRfGeom_Nested curve;
  BITCODE_BL unknown_78;
} Dwg_AcRfPointLineImpl;

/* AcRfPointLnLnImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfPointLnLnImpl
{
  Dwg_AcRfInfPointImpl base;
  BITCODE_B has_lines;
  Dwg_AcRfGeom_Nested line1;
  Dwg_AcRfGeom_Nested line2;
} Dwg_AcRfPointLnLnImpl;

/* AcRfGeom (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfGeom
{
  BITCODE_T class_name;
  BITCODE_B class_name_is_AcRfGeom; /* class_name is "AcRfGeom" */
  Dwg_AcRfGeomImpl geom;
  BITCODE_B class_name_is_AcRfCurve; /* class_name is "AcRfCurve" */
  BITCODE_B class_name_is_AcRfCircArc; /* class_name is "AcRfCircArc" */
  BITCODE_B class_name_is_AcRfEllipse; /* class_name is "AcRfEllipse" */
  BITCODE_B class_name_is_AcRfLine; /* class_name is "AcRfLine" */
  BITCODE_B class_name_is_AcRfPolyline; /* class_name is "AcRfPolyline" */
  BITCODE_B class_name_is_AcRfSplineCrv; /* class_name is "AcRfSplineCrv" */
  BITCODE_B class_name_is_AcRfPoint; /* class_name is "AcRfPoint" */
  BITCODE_B class_name_is_AcRfSurface; /* class_name is "AcRfSurface" */
  BITCODE_B class_name_is_AcRfCylinder; /* class_name is "AcRfCylinder" */
  BITCODE_B class_name_is_AcRfPlane; /* class_name is "AcRfPlane" */
  BITCODE_B class_name_is_AcRfInfPoint; /* class_name is "AcRfInfPoint" */
  Dwg_AcRfInfPointImpl inf_point;
  BITCODE_B class_name_is_AcRfPointArc; /* class_name is "AcRfPointArc" */
  Dwg_AcRfPointArcImpl point_arc;
  BITCODE_B class_name_is_AcRfPointEllipse; /* class_name is "AcRfPointEllipse" */
  Dwg_AcRfPointEllipseImpl point_ellipse;
  BITCODE_B class_name_is_AcRfPointLine; /* class_name is "AcRfPointLine" */
  Dwg_AcRfPointLineImpl point_line;
  BITCODE_B class_name_is_AcRfPointLnLn; /* class_name is "AcRfPointLnLn" */
  Dwg_AcRfPointLnLnImpl point_lnln;
  BITCODE_B class_name_is_AcRfPointPolyline; /* class_name is "AcRfPointPolyline" */
  Dwg_AcRfPointPolylineImpl point_polyline;
  BITCODE_B class_name_is_AmdtRfGeomPart; /* class_name is "AmdtRfGeomPart" */
  Dwg_AmdtRfGeomPartImpl geom_part;
} Dwg_AcRfGeom;

typedef struct _dwg_AcAdBullsEyeClImpl_ids
{
  Dwg_AcAdBullsEyeClImpl_ObjectIdAndInt8 id;
} Dwg_AcAdBullsEyeClImpl_ids;

/* AcAdBullsEyeClImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAdBullsEyeClImpl
{
  Dwg_AcAdCtrlineImpl base;
  Dwg_AcAdBullsEyeClImpl_ObjectIdAndInt8 unknown_90;
  BITCODE_B unknown_a8;
  BITCODE_B unknown_a9;
  BITCODE_BL num_ids;
  BITCODE_BL ids_phys_length;
  BITCODE_BL ids_grow_length;
  Dwg_AcAdBullsEyeClImpl_ids *ids;
  BITCODE_RC unknown_c0;
  BITCODE_BD unknown_c8;
  BITCODE_BD unknown_d0;
  BITCODE_B unknown_d8;
  BITCODE_BL unknown_dc;
  Dwg_AcAdBullsEyeClImpl_ObjectIdAndInt8 unknown_e0;
  BITCODE_BL unknown_f8;
  BITCODE_BL unknown_fc;
  BITCODE_BL unknown_100;
  BITCODE_BL unknown_104;
  BITCODE_B unknown_108;
  BITCODE_B unknown_109;
  Dwg_AcAdBullsEyeClImpl_ObjectIdAndInt8 unknown_110;
  BITCODE_B unknown_128;
  Dwg_AcRfGeom geom;
  BITCODE_3BD unknown_138;
  BITCODE_3BD unknown_150;
  BITCODE_BD unknown_168;
  BITCODE_B unknown_170;
  BITCODE_BD unknown_178;
} Dwg_AcAdBullsEyeClImpl;

/* AcAdLineClImpl_ObjectIdAndInt8 (AecBase.tx) */
typedef struct _dwg_AcAdLineClImpl_ObjectIdAndInt8
{
  BITCODE_RCd type;
  BITCODE_H id;
  BITCODE_H vdb_id;
  BITCODE_T handle;
} Dwg_AcAdLineClImpl_ObjectIdAndInt8;

typedef struct _dwg_AcAdLineClImpl_ids
{
  Dwg_AcAdLineClImpl_ObjectIdAndInt8 id;
} Dwg_AcAdLineClImpl_ids;

/* AcAdLineClImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAdLineClImpl
{
  Dwg_AcAdCtrlineImpl base;
  Dwg_AcAdLineClImpl_ObjectIdAndInt8 unknown_90;
  BITCODE_B unknown_a8;
  BITCODE_B unknown_a9;
  BITCODE_BL num_ids;
  BITCODE_BL ids_phys_length;
  BITCODE_BL ids_grow_length;
  Dwg_AcAdLineClImpl_ids *ids;
  BITCODE_RC unknown_c0;
  BITCODE_BD unknown_c8;
  BITCODE_BD unknown_d0;
  BITCODE_B unknown_d8;
  BITCODE_BL unknown_dc;
  Dwg_AcAdLineClImpl_ObjectIdAndInt8 unknown_e0;
  BITCODE_BL unknown_f8;
  BITCODE_BL unknown_fc;
  BITCODE_BL unknown_100;
  BITCODE_BL unknown_104;
  BITCODE_B unknown_108;
  BITCODE_B unknown_109;
  Dwg_AcAdLineClImpl_ObjectIdAndInt8 unknown_110;
  BITCODE_B unknown_128;
  Dwg_AcRfGeom geom;
  BITCODE_3BD unknown_138;
  BITCODE_3BD unknown_150;
} Dwg_AcAdLineClImpl;

/* AcMeDGrNodeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMeDGrNodeImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValArray predecessors;
  Dwg_DbRefAcMeValArray successors;
  BITCODE_BS unknown_58;
  BITCODE_BS unknown_5a;
  BITCODE_BL node_flags;
} Dwg_AcMeDGrNodeImpl;

/* AcAm2dStructureNodeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAm2dStructureNodeImpl
{
  Dwg_AcMeDGrNodeImpl base;
  BITCODE_RC has_name;
  BITCODE_T name;
  BITCODE_B name_is_MVD; /* name is "MVD" */
} Dwg_AcAm2dStructureNodeImpl;

typedef struct _dwg_DbRefAcMeValList_refs
{
  Dwg_DbRef ref;
} Dwg_DbRefAcMeValList_refs;

/* DbRefAcMeValList (TM_AcMeOE.tx) */
typedef struct _dwg_DbRefAcMeValList
{
  BITCODE_BL num_refs;
  Dwg_DbRefAcMeValList_refs *refs;
} Dwg_DbRefAcMeValList;

/* AcAmGeomPath (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmGeomPath
{
  Dwg_DbRefAcMeValList path;
  Dwg_DbRef ref;
} Dwg_AcAmGeomPath;

/* AcAmGeomMapper (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmGeomMapper
{
  Dwg_AcAmGeomPath path;
  Dwg_DbRefAcMeValArray refs_28;
  Dwg_DbRefAcMeValArray refs_38;
  BITCODE_BL flags;
  BITCODE_BL overridden_props;
  Dwg_DbRefAcMeValArray refs_50;
} Dwg_AcAmGeomMapper;

typedef struct _dwg_AcAmIdMapping_ref_pairs
{
  Dwg_DbRef key_ref;
  Dwg_DbRef value_ref;
} Dwg_AcAmIdMapping_ref_pairs;

typedef struct _dwg_AcAmIdMapping_pairs
{
  BITCODE_H key;
  BITCODE_H value;
} Dwg_AcAmIdMapping_pairs;

/* AcAmIdMapping (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmIdMapping
{
  BITCODE_B is_dbref;
  BITCODE_BL num_pairs;
  Dwg_AcAmIdMapping_ref_pairs *ref_pairs;
  Dwg_AcAmIdMapping_pairs *pairs;
} Dwg_AcAmIdMapping;

typedef struct _dwg_AcAmBasicViewDefImpl_mappers
{
  Dwg_AcAmGeomMapper mapper;
} Dwg_AcAmBasicViewDefImpl_mappers;

/* AcAmBasicViewDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmBasicViewDefImpl
{
  Dwg_AcAm2dStructureNodeImpl base;
  BITCODE_H unknown_88;
  BITCODE_BL num_mappers;
  Dwg_AcAmBasicViewDefImpl_mappers *mappers;
  BITCODE_H unknown_90;
  BITCODE_H unknown_98_soft;
  BITCODE_H unknown_98;
  BITCODE_BL unknown_80;
  BITCODE_BL unknown_84;
  Dwg_AcAmIdMapping id_mapping;
  Dwg_DbRefAcMeValArray refs_d0;
  BITCODE_BL view_type;
  BITCODE_B view_type_b;
  BITCODE_B has_guid;
  BITCODE_TF guid;
  Dwg_DbRef ref_f0;
  Dwg_DbRef ref_110;
  BITCODE_TF guid_130;
  BITCODE_BL unknown_old_id;
  Dwg_DbRefAcMeValArray refs_138;
  BITCODE_H annot_view_std_id;
} Dwg_AcAmBasicViewDefImpl;

/* AcAmBasicViewImpl_AcAmLabelData (AecBase.tx) */
typedef struct _dwg_AcAmBasicViewImpl_AcAmLabelData
{
  Dwg_DbRef ref;
  BITCODE_B unknown_20;
  BITCODE_3BD unknown_28;
  BITCODE_3BD unknown_40;
  BITCODE_BL unknown_58;
} Dwg_AcAmBasicViewImpl_AcAmLabelData;

/* AcMeDBString (TM_AcMeOE.tx) */
typedef struct _dwg_AcMeDBString
{
  BITCODE_RC is_set;
  BITCODE_T text;
} Dwg_AcMeDBString;

typedef struct _dwg_AcAmBasicViewImpl_matrix
{
  BITCODE_BD entry;
} Dwg_AcAmBasicViewImpl_matrix;

/* AcAmBasicViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmBasicViewImpl
{
  Dwg_AcAm2dStructureNodeImpl base;
  Dwg_AcAmBasicViewImpl_matrix *matrix;
  Dwg_DbRef ref_100;
  Dwg_AcAmIdMapping id_mapping;
  Dwg_DbRefAcMeValArray refs_148;
  Dwg_DbRefAcMeValList refs_158;
  Dwg_DbRef ref_160;
  BITCODE_B has_guid;
  BITCODE_TF guid;
  BITCODE_3BD unknown_190;
  BITCODE_TF guid_1a8;
  BITCODE_BL unknown_old_id;
  BITCODE_BL view_type;
  BITCODE_H owning_def;
  Dwg_AcAmBasicViewImpl_AcAmLabelData label_data;
  Dwg_AcMeDBString scale_string;
} Dwg_AcAmBasicViewImpl;

/* DbRefAcMeValSet (TM_AcMeOE.tx) */
typedef struct _dwg_DbRefAcMeValSet
{
  BITCODE_BL unknown_0;
  Dwg_DbRefAcMeValArray array;
} Dwg_DbRefAcMeValSet;

/* AcAmCompDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompDefImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcMeDBString name;
  BITCODE_BL properties;
  BITCODE_B is_solution_up_to_date;
  Dwg_DbRef ref_58;
  Dwg_DbRefAcMeValSet refs_78;
  Dwg_DbRefAcMeValList refs_90;
  Dwg_DbRef ref_98;
  Dwg_DbRefAcMeValSet refs_b8;
  Dwg_DbRefAcMeValList refs_d0;
  BITCODE_B has_guid;
  BITCODE_TF guid;
  BITCODE_RC phantom_state;
} Dwg_AcAmCompDefImpl;

/* AcAmCompDefMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompDefMgrImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRef ref_38;
  Dwg_DbRefAcMeValSet refs_58;
  Dwg_DbRefAcMeValSet refs_70;
  Dwg_DbRefAcMeValSet refs_88;
  BITCODE_BL unknown_a0;
  BITCODE_TF guid;
} Dwg_AcAmCompDefMgrImpl;

/* AcAmCompEntImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompEntImpl
{
  Dwg_DbRef comp;
  Dwg_DbRefAcMeValSet refs_28;
} Dwg_AcAmCompEntImpl;

/* AcAmCompEntCloneImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompEntCloneImpl
{
  Dwg_AcAmCompEntImpl base;
} Dwg_AcAmCompEntCloneImpl;

/* AcAmCompImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcMeDBString name;
  BITCODE_BL flags;
  BITCODE_B unknown_54;
  BITCODE_B unknown_55;
  Dwg_DbRef ref_58;
  Dwg_DbRef ref_78;
  Dwg_DbRef ref_98;
  Dwg_DbRef ref_b8;
  Dwg_DbRef ref_d8;
  Dwg_DbRef ref_f8;
  Dwg_DbRefAcMeValSet refs_118;
} Dwg_AcAmCompImpl;

/* AcAmCompViewDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompViewDefImpl
{
  Dwg_AcAmBasicViewDefImpl base;
  Dwg_DbRef comp_def;
} Dwg_AcAmCompViewDefImpl;

/* AcAmCompViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmCompViewImpl
{
  Dwg_AcAmBasicViewImpl base;
  Dwg_DbRef comp;
} Dwg_AcAmCompViewImpl;

typedef struct _dwg_AcAmHideSituationImpl_ResBufChain_resbufs
{
  BITCODE_BS restype;
  BITCODE_B is_end; /* restype == 5000 */
  BITCODE_T string;
} Dwg_AcAmHideSituationImpl_ResBufChain_resbufs;

/* AcAmHideSituationImpl_ResBufChain (AecBase.tx) */
typedef struct _dwg_AcAmHideSituationImpl_ResBufChain
{
  BITCODE_BL num_resbufs;
  Dwg_AcAmHideSituationImpl_ResBufChain_resbufs *resbufs;
} Dwg_AcAmHideSituationImpl_ResBufChain;

typedef struct _dwg_AcAmComplexHideSituationImpl_ids
{
  BITCODE_RCd id_type;
  BITCODE_H id;
} Dwg_AcAmComplexHideSituationImpl_ids;

/* AcAmComplexHideSituationImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmComplexHideSituationImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_RCd unknown_38_type;
  BITCODE_H unknown_38;
  BITCODE_RC has_unknown_48;
  BITCODE_T unknown_48;
  BITCODE_RC has_unknown_58;
  BITCODE_T unknown_58;
  BITCODE_BS unknown_60;
  Dwg_AcAmHideSituationImpl_ResBufChain resbufs;
  BITCODE_BL unknown_70;
  BITCODE_RC unknown_74;
  BITCODE_RC unknown_75;
  BITCODE_BL unknown_78;
  BITCODE_BL num_ids;
  BITCODE_BL unknown_7c;
  BITCODE_BL unknown_80;
  Dwg_AcAmComplexHideSituationImpl_ids *ids;
  BITCODE_BL unknown_90;
} Dwg_AcAmComplexHideSituationImpl;

/* AcAmContextImpl_AcAmContextData (AecBase.tx) */
typedef struct _dwg_AcAmContextImpl_AcAmContextData
{
  BITCODE_3BD unknown_0;
  BITCODE_3BD unknown_18;
  BITCODE_3BD unknown_30;
  BITCODE_3BD unknown_48;
  BITCODE_3BD unknown_60;
  BITCODE_3BD unknown_78;
  BITCODE_3BD unknown_90;
  BITCODE_BD unknown_a8;
  BITCODE_BD unknown_b0;
  BITCODE_BD unknown_b8;
  BITCODE_BD unknown_c0;
  BITCODE_BD unknown_c8;
  BITCODE_BS unknown_d0;
  BITCODE_3BD unknown_d8;
  BITCODE_3BD unknown_f0;
  BITCODE_3BD unknown_108;
  BITCODE_RC has_unknown_128;
  BITCODE_T unknown_128;
} Dwg_AcAmContextImpl_AcAmContextData;

/* AcAmContextImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmContextImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRef ref_38;
  Dwg_DbRef ref_58;
  BITCODE_BL has_data;
  Dwg_AcAmContextImpl_AcAmContextData data;
} Dwg_AcAmContextImpl;

/* AcAmContextMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmContextMgrImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValSet refs_38;
  Dwg_DbRef ref_50;
  Dwg_DbRef ref_70;
  Dwg_DbRef ref_90;
  Dwg_DbRef ref_b0;
  Dwg_DbRef ref_d0;
  Dwg_DbRefAcMeValSet refs_f0;
  Dwg_DbRefAcMeValArray refs_108;
  Dwg_DbRefAcMeValArray refs_118;
} Dwg_AcAmContextMgrImpl;

/* AcAmContextModelerImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmContextModelerImpl
{
  Dwg_AcAmContextImpl base;
  Dwg_DbRefAcMeValSet refs_1b0;
  Dwg_DbRefAcMeValSet refs_1c8;
  BITCODE_B unknown_1f8;
} Dwg_AcAmContextModelerImpl;

/* AcAmDetailViewDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmDetailViewDefImpl
{
  Dwg_AcAmBasicViewDefImpl base;
  BITCODE_BS unknown_150;
  BITCODE_RCd unknown_158_type;
  BITCODE_H unknown_158;
  BITCODE_RCd unknown_160_type;
  BITCODE_H unknown_160;
  BITCODE_BL unknown_168;
  BITCODE_BL unknown_16c;
  BITCODE_BL unknown_170;
  BITCODE_BL unknown_174;
  BITCODE_BL unknown_178;
  BITCODE_BL unknown_17c;
  BITCODE_BL unknown_180;
  BITCODE_BL unknown_184;
  BITCODE_BL unknown_188;
  BITCODE_BL unknown_18c;
  BITCODE_BL unknown_190;
  BITCODE_BL unknown_194;
} Dwg_AcAmDetailViewDefImpl;

/* AcAmDetailViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmDetailViewImpl
{
  Dwg_AcAmBasicViewImpl base;
  BITCODE_BS unknown_238;
} Dwg_AcAmDetailViewImpl;

/* AcAmFileLink2d (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmFileLink2d
{
  Dwg_DbRef ref_0;
  Dwg_DbRef ref_20;
  Dwg_DbRefAcMeValArray refs_40;
  Dwg_DbRefAcMeValArray refs_50;
  BITCODE_TF guid;
} Dwg_AcAmFileLink2d;

/* AcAmGrCompDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmGrCompDefImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_H block_table_record;
  Dwg_DbRef ref_40;
  Dwg_DbRef ref_60;
} Dwg_AcAmGrCompDefImpl;

typedef struct _dwg_AcAmHideSituationImpl_paths_38
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_38;

typedef struct _dwg_AcAmHideSituationImpl_paths_40
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_40;

typedef struct _dwg_AcAmHideSituationImpl_paths_48
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_48;

typedef struct _dwg_AcAmHideSituationImpl_paths_50
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_50;

typedef struct _dwg_AcAmHideSituationImpl_paths_58
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_58;

typedef struct _dwg_AcAmHideSituationImpl_group_paths
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_group_paths;

typedef struct _dwg_AcAmHideSituationImpl_path_groups
{
  BITCODE_BL key;
  BITCODE_BL num_group_paths;
  Dwg_AcAmHideSituationImpl_group_paths *group_paths;
} Dwg_AcAmHideSituationImpl_path_groups;

typedef struct _dwg_AcAmHideSituationImpl_paths_140
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_140;

typedef struct _dwg_AcAmHideSituationImpl_paths_148
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_148;

typedef struct _dwg_AcAmHideSituationImpl_paths_150
{
  Dwg_AcAmGeomPath path;
} Dwg_AcAmHideSituationImpl_paths_150;

/* AcAmHideSituationImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmHideSituationImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BL num_paths_38;
  Dwg_AcAmHideSituationImpl_paths_38 *paths_38;
  BITCODE_BL num_paths_40;
  Dwg_AcAmHideSituationImpl_paths_40 *paths_40;
  BITCODE_BL num_paths_48;
  Dwg_AcAmHideSituationImpl_paths_48 *paths_48;
  BITCODE_BL num_paths_50;
  Dwg_AcAmHideSituationImpl_paths_50 *paths_50;
  Dwg_DbRef ref_68;
  Dwg_AcMeDBString unknown_88;
  Dwg_AcMeDBString unknown_a0;
  BITCODE_BS chain_version;
  Dwg_AcAmHideSituationImpl_ResBufChain resbufs;
  BITCODE_BL unknown_164;
  Dwg_AcMeDBString unknown_168;
  Dwg_AcMeDBString unknown_180;
  BITCODE_BL unknown_b8;
  Dwg_DbRefAcMeValArray refs_c0;
  Dwg_DbRef ref_d0;
  BITCODE_BL unknown_bc;
  BITCODE_BL num_paths_58;
  Dwg_AcAmHideSituationImpl_paths_58 *paths_58;
  BITCODE_BL num_path_groups;
  Dwg_AcAmHideSituationImpl_path_groups *path_groups;
  Dwg_DbRef ref_f0;
  Dwg_AcMeDBString unknown_110;
  Dwg_AcMeDBString unknown_128;
  BITCODE_BL num_paths_140;
  Dwg_AcAmHideSituationImpl_paths_140 *paths_140;
  BITCODE_BL num_paths_148;
  Dwg_AcAmHideSituationImpl_paths_148 *paths_148;
  BITCODE_BL num_paths_150;
  Dwg_AcAmHideSituationImpl_paths_150 *paths_150;
} Dwg_AcAmHideSituationImpl;

/* AcMeDGraphImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMeDGraphImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValSet nodes;
} Dwg_AcMeDGraphImpl;

/* AcAmMVDdepMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmMVDdepMgrImpl
{
  Dwg_AcMeDGraphImpl base;
} Dwg_AcAmMVDdepMgrImpl;

typedef struct _dwg_AcAmMapperCacheImpl_mappers
{
  Dwg_AcAmGeomMapper mapper;
} Dwg_AcAmMapperCacheImpl_mappers;

/* AcAmMapperCacheImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmMapperCacheImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRef ref_38;
  BITCODE_BL num_mappers;
  Dwg_AcAmMapperCacheImpl_mappers *mappers;
  BITCODE_BL properties;
} Dwg_AcAmMapperCacheImpl;

/* AcAmMasterViewDefImpl_MVDInternalStruct (AecBase.tx) */
typedef struct _dwg_AcAmMasterViewDefImpl_MVDInternalStruct
{
  Dwg_DbRefAcMeValList path;
  Dwg_DbRef ref_8;
  Dwg_DbRef ref_28;
} Dwg_AcAmMasterViewDefImpl_MVDInternalStruct;

typedef struct _dwg_AcAmMasterViewDefImpl_structs
{
  Dwg_AcAmMasterViewDefImpl_MVDInternalStruct struct_;
} Dwg_AcAmMasterViewDefImpl_structs;

typedef struct _dwg_AcAmMasterViewDefImpl_def_spaces
{
  BITCODE_H unknown_0;
  BITCODE_H unknown_8;
  BITCODE_H unknown_10;
  Dwg_AcAmIdMapping id_mapping;
} Dwg_AcAmMasterViewDefImpl_def_spaces;

/* AcAmMasterViewDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmMasterViewDefImpl
{
  Dwg_AcAmBasicViewDefImpl base;
  Dwg_DbRefAcMeValSet refs_150;
  Dwg_DbRef ref_168;
  BITCODE_BL num_structs;
  Dwg_AcAmMasterViewDefImpl_structs *structs;
  BITCODE_BL num_def_spaces;
  Dwg_AcAmMasterViewDefImpl_def_spaces *def_spaces;
} Dwg_AcAmMasterViewDefImpl;

typedef struct _dwg_AcAmOverrideFilterImpl_FilterInternalStruct_pairs
{
  BITCODE_BL second;
  BITCODE_BL first;
} Dwg_AcAmOverrideFilterImpl_FilterInternalStruct_pairs;

/* AcAmOverrideFilterImpl_FilterInternalStruct (AecBase.tx) */
typedef struct _dwg_AcAmOverrideFilterImpl_FilterInternalStruct
{
  BITCODE_BL unknown_0;
  BITCODE_CMC color;
  BITCODE_BS unknown_28;
  BITCODE_H unknown_30;
  BITCODE_H unknown_38;
  Dwg_AcMeDBString unknown_40;
  Dwg_AcMeDBString unknown_58;
  Dwg_DbRef ref_88;
  Dwg_AcMeDBString unknown_70;
  BITCODE_BS num_pairs;
  Dwg_AcAmOverrideFilterImpl_FilterInternalStruct_pairs *pairs;
  BITCODE_BS unknown_b0;
} Dwg_AcAmOverrideFilterImpl_FilterInternalStruct;

/* AcAmOverrideFilterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmOverrideFilterImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcMeDBString unknown_38;
  Dwg_AcMeDBString unknown_50;
  Dwg_AcAmOverrideFilterImpl_FilterInternalStruct filter_68;
  Dwg_AcAmOverrideFilterImpl_FilterInternalStruct filter_120;
  Dwg_DbRef ref_1d8;
  BITCODE_B unknown_1f8;
} Dwg_AcAmOverrideFilterImpl;

/* AcAmProjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmProjectImpl
{
  BITCODE_RC major;
  BITCODE_RC minor;
  BITCODE_RC release;
  BITCODE_BS build;
  Dwg_DbRef ref_18;
  Dwg_DbRef ref_38;
  Dwg_DbRef ref_58;
  Dwg_DbRef ref_78;
  Dwg_DbRef ref_98;
  Dwg_DbRef ref_b8;
  Dwg_DbRef ref_d8;
  Dwg_DbRef ref_f8;
  BITCODE_BL unknown_120;
} Dwg_AcAmProjectImpl;

/* AcAmPropertiesOverrideImpl_ObjectIdAndInt8 (AecBase.tx) */
typedef struct _dwg_AcAmPropertiesOverrideImpl_ObjectIdAndInt8
{
  BITCODE_RCd type;
  BITCODE_H id;
  BITCODE_H vdb_id;
  BITCODE_T handle;
} Dwg_AcAmPropertiesOverrideImpl_ObjectIdAndInt8;

typedef struct _dwg_AcAmPropertiesOverrideImpl_ids_48
{
  Dwg_AcAmPropertiesOverrideImpl_ObjectIdAndInt8 id;
} Dwg_AcAmPropertiesOverrideImpl_ids_48;

typedef struct _dwg_AcAmPropertiesOverrideImpl_ids_60
{
  Dwg_AcAmPropertiesOverrideImpl_ObjectIdAndInt8 id;
} Dwg_AcAmPropertiesOverrideImpl_ids_60;

/* AcAmPropertiesOverrideImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmPropertiesOverrideImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_RC unknown_38;
  BITCODE_BL unknown_3c;
  BITCODE_BL num_ids_48;
  BITCODE_BL unknown_40;
  BITCODE_BL unknown_44;
  Dwg_AcAmPropertiesOverrideImpl_ids_48 *ids_48;
  BITCODE_BL unknown_50;
  BITCODE_BL num_ids_60;
  BITCODE_BL unknown_54;
  BITCODE_BL unknown_58;
  Dwg_AcAmPropertiesOverrideImpl_ids_60 *ids_60;
} Dwg_AcAmPropertiesOverrideImpl;

/* AcAmShaftCompDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmShaftCompDefImpl
{
  Dwg_AcAmCompDefImpl base;
} Dwg_AcAmShaftCompDefImpl;

/* AcAmShaftHideSituationImpl_HideSituationInternal3 (AecBase.tx) */
typedef struct _dwg_AcAmShaftHideSituationImpl_HideSituationInternal3
{
  BITCODE_BS unknown_28;
  Dwg_AcAmGeomPath path;
} Dwg_AcAmShaftHideSituationImpl_HideSituationInternal3;

typedef struct _dwg_AcAmShaftHideSituationImpl_internals
{
  Dwg_AcAmShaftHideSituationImpl_HideSituationInternal3 internal;
} Dwg_AcAmShaftHideSituationImpl_internals;

/* AcAmShaftHideSituationImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmShaftHideSituationImpl
{
  Dwg_AcAmHideSituationImpl base;
  BITCODE_BL unknown_19c;
  BITCODE_BL unknown_1a0;
  BITCODE_BS unknown_1a4;
  Dwg_AcAmHideSituationImpl_ResBufChain resbufs_1a8;
  BITCODE_BL unknown_1b0;
  BITCODE_RC unknown_1b4;
  BITCODE_RC unknown_1b5;
  BITCODE_BL unknown_1b8;
  BITCODE_BS unknown_1bc;
  Dwg_AcAmHideSituationImpl_ResBufChain resbufs_1c0;
  BITCODE_BL unknown_1c8;
  BITCODE_RC unknown_1cc;
  BITCODE_RC unknown_1cd;
  BITCODE_BL num_internals;
  Dwg_AcAmShaftHideSituationImpl_internals *internals;
} Dwg_AcAmShaftHideSituationImpl;

/* AcAmStdpCompDefImpl_InternalStruct3 (AecBase.tx) */
typedef struct _dwg_AcAmStdpCompDefImpl_InternalStruct3
{
  BITCODE_T name;
  BITCODE_BL unknown_10;
  BITCODE_BL type;
  BITCODE_BL int_value;
  BITCODE_BD double_value;
  BITCODE_T string_value;
  BITCODE_3BD point_value;
  BITCODE_3BD vector_value;
  BITCODE_BL num_values;
  struct _dwg_AcAmStdpCompDefImpl_InternalStruct3_values *values;
  BITCODE_TF bytes_value;
} Dwg_AcAmStdpCompDefImpl_InternalStruct3;

typedef struct _dwg_AcAmStdpCompDefImpl_values
{
  Dwg_AcAmStdpCompDefImpl_InternalStruct3 value;
} Dwg_AcAmStdpCompDefImpl_values;

/* AcAmStdpCompDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmStdpCompDefImpl
{
  Dwg_AcAmCompDefImpl base;
  BITCODE_BL unknown_ec;
  BITCODE_BS unknown_f0;
  BITCODE_RC unknown_f2;
  BITCODE_BS unknown_f4;
  BITCODE_T unknown_f8;
  BITCODE_BL num_values;
  Dwg_AcAmStdpCompDefImpl_values *values;
  BITCODE_RC has_unknown_110;
  BITCODE_T unknown_110;
} Dwg_AcAmStdpCompDefImpl;

/* AcAmStdpViewDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmStdpViewDefImpl
{
  Dwg_AcAmCompViewDefImpl base;
  BITCODE_RC has_unknown_178;
  BITCODE_T unknown_178;
  BITCODE_B unknown_180;
  BITCODE_BL unknown_184;
} Dwg_AcAmStdpViewDefImpl;

typedef struct _dwg_AcAmXrefMgr2dImpl_links
{
  Dwg_AcAmFileLink2d link;
} Dwg_AcAmXrefMgr2dImpl_links;

/* AcAmXrefMgr2dImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmXrefMgr2dImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BL num_links;
  Dwg_AcAmXrefMgr2dImpl_links *links;
  BITCODE_H unknown_40;
} Dwg_AcAmXrefMgr2dImpl;

/* AcmSymbolStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSymbolStdImpl
{
  BITCODE_BS class_version;
  BITCODE_BD text_height;
  BITCODE_BD arw_scale;
  BITCODE_CMC text_color;
  BITCODE_CMC leader_color;
  BITCODE_BL arrow_type;
  BITCODE_B text_height_by_standard;
  BITCODE_B text_color_by_standard;
  BITCODE_B arrow_type_by_standard;
  BITCODE_B arw_scale_by_standard;
  BITCODE_B leader_color_by_standard;
  BITCODE_B unknown_d9_1;
  BITCODE_B unknown_d9_2;
  BITCODE_B unknown_d9_3;
  BITCODE_B unknown_d9_4;
  BITCODE_B unknown_d9_5;
  BITCODE_B unknown_d9_6;
} Dwg_AcmSymbolStdImpl;

typedef struct _dwg_AcAmgDimStdImpl_dim_styles
{
  BITCODE_H dim_style;
} Dwg_AcAmgDimStdImpl_dim_styles;

/* AcAmgDimStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgDimStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BS dimstd_version;
  BITCODE_BD distance_snap;
  BITCODE_BD unknown_a8;
  BITCODE_T text_minus;
  BITCODE_T text_plus;
  BITCODE_T fit_grade;
  BITCODE_BS unknown_c8;
  BITCODE_BS unknown_ca;
  Dwg_AcAmgDimStdImpl_dim_styles *dim_styles;
  BITCODE_B unknown_d8;
} Dwg_AcAmgDimStdImpl;

/* AcAmgFilterDatImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgFilterDatImpl
{
  BITCODE_BS class_version;
  BITCODE_T entity_types;
  BITCODE_T unknown_10;
  BITCODE_T unknown_18;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_B unknown_30;
} Dwg_AcAmgFilterDatImpl;

/* ResBufList_Item (AecBase.tx) */
typedef struct _dwg_ResBufList_Item
{
  BITCODE_BS restype;
  BITCODE_B bool_value;
  BITCODE_RCd int8_value;
  BITCODE_BS int16_value;
  BITCODE_BL int32_value;
  BITCODE_BLL int64_value;
  BITCODE_BD double_value;
  BITCODE_3BD point_value;
  BITCODE_H handle_value;
  BITCODE_H soft_pointer_value;
  BITCODE_H hard_pointer_value;
  BITCODE_T string_value;
} Dwg_ResBufList_Item;

typedef struct _dwg_ResBufList_items
{
  Dwg_ResBufList_Item item;
} Dwg_ResBufList_items;

/* ResBufList (TM_AcMeOE.tx) */
typedef struct _dwg_ResBufList
{
  BITCODE_BS num_items;
  Dwg_ResBufList_items *items;
} Dwg_ResBufList;

/* AcMgHc_ColumnData (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHc_ColumnData
{
  BITCODE_RC unknown_8;
  Dwg_AcMeDBString unknown_10;
  Dwg_AcMeDBString unknown_28;
  Dwg_AcMeDBString unknown_40;
  BITCODE_RC unknown_58;
  BITCODE_RC unknown_5c;
  BITCODE_RC data_type;
  BITCODE_RC unknown_64;
  BITCODE_B unknown_65;
  BITCODE_BL unknown_68;
  Dwg_ResBufList unknown_70;
  Dwg_ResBufList unknown_78;
} Dwg_AcMgHc_ColumnData;

/* AcMgHc_QueryItem (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHc_QueryItem
{
  BITCODE_BL unknown_8;
  BITCODE_RC unknown_c;
  BITCODE_RC unknown_d;
  BITCODE_RC unknown_e;
} Dwg_AcMgHc_QueryItem;

typedef struct _dwg_AcMgHc_SortOrder_items
{
  Dwg_AcMgHc_QueryItem item;
} Dwg_AcMgHc_SortOrder_items;

/* AcMgHc_SortOrder (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHc_SortOrder
{
  BITCODE_BL unknown_8;
  Dwg_AcMeDBString unknown_10;
  Dwg_AcMeDBString default_sort_order_value;
  BITCODE_BL num_items;
  Dwg_AcMgHc_SortOrder_items *items;
} Dwg_AcMgHc_SortOrder;

/* AcAmgFilteredHoleChartImpl_FilterStruct (AecBase.tx) */
typedef struct _dwg_AcAmgFilteredHoleChartImpl_FilterStruct
{
  BITCODE_BL type;
  BITCODE_BS unknown_c;
  BITCODE_BL unknown_10;
  BITCODE_BL unknown_14;
  BITCODE_BL unknown_18;
  Dwg_AcMeDBString unknown_20;
  Dwg_DbRefAcMeValSet unknown_38;
} Dwg_AcAmgFilteredHoleChartImpl_FilterStruct;

typedef struct _dwg_AcAmgFilteredHoleChartImpl_column_data
{
  Dwg_AcMgHc_ColumnData column;
} Dwg_AcAmgFilteredHoleChartImpl_column_data;

typedef struct _dwg_AcAmgFilteredHoleChartImpl_query_items_88
{
  Dwg_AcMgHc_QueryItem item;
} Dwg_AcAmgFilteredHoleChartImpl_query_items_88;

typedef struct _dwg_AcAmgFilteredHoleChartImpl_query_items_90
{
  Dwg_AcMgHc_QueryItem item;
} Dwg_AcAmgFilteredHoleChartImpl_query_items_90;

typedef struct _dwg_AcAmgFilteredHoleChartImpl_sort_orders_a8
{
  Dwg_AcMgHc_SortOrder order;
} Dwg_AcAmgFilteredHoleChartImpl_sort_orders_a8;

typedef struct _dwg_AcAmgFilteredHoleChartImpl_sort_orders_b0
{
  Dwg_AcMgHc_SortOrder order;
} Dwg_AcAmgFilteredHoleChartImpl_sort_orders_b0;

typedef struct _dwg_AcAmgFilteredHoleChartImpl_filters
{
  Dwg_AcAmgFilteredHoleChartImpl_FilterStruct filter;
} Dwg_AcAmgFilteredHoleChartImpl_filters;

/* AcAmgFilteredHoleChartImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgFilteredHoleChartImpl
{
  BITCODE_BS chart_version;
  BITCODE_BS unassigned;
  Dwg_DbRefAcMeValSet unknown_10;
  Dwg_DbRefAcMeValSet points;
  Dwg_DbRef complete_table;
  Dwg_DbRef overview_table;
  BITCODE_BL num_column_data;
  Dwg_AcAmgFilteredHoleChartImpl_column_data *column_data;
  BITCODE_BL num_query_items_88;
  Dwg_AcAmgFilteredHoleChartImpl_query_items_88 *query_items_88;
  BITCODE_BL num_query_items_90;
  Dwg_AcAmgFilteredHoleChartImpl_query_items_90 *query_items_90;
  BITCODE_BL unknown_98;
  BITCODE_BL unknown_9c;
  BITCODE_BL unknown_a0;
  BITCODE_BL num_sort_orders_a8;
  Dwg_AcAmgFilteredHoleChartImpl_sort_orders_a8 *sort_orders_a8;
  BITCODE_BL unknown_a4;
  BITCODE_BL num_sort_orders_b0;
  Dwg_AcAmgFilteredHoleChartImpl_sort_orders_b0 *sort_orders_b0;
  Dwg_AcMeDBString unknown_b8;
  BITCODE_BL num_filters;
  Dwg_AcAmgFilteredHoleChartImpl_filters *filters;
} Dwg_AcAmgFilteredHoleChartImpl;

/* AttachData_SurfaceExtension (AecBase.tx) */
typedef struct _dwg_AttachData_SurfaceExtension
{
  BITCODE_BL unknown_8;
  BITCODE_3BD unknown_10;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_BD unknown_38;
} Dwg_AttachData_SurfaceExtension;

/* AttachData (TM_AcMeOE.tx) */
typedef struct _dwg_AttachData
{
  BITCODE_BL type;
  BITCODE_B unknown_8;
  Dwg_AcRfGeom geom;
  BITCODE_H unknown_68;
  BITCODE_3BD unknown_78;
  BITCODE_RCd curve_unknown_68;
  BITCODE_H curve_unknown_28;
  BITCODE_3BD curve_unknown_e8;
  BITCODE_3BD curve_unknown_100;
  BITCODE_3BD curve_unknown_70;
  BITCODE_BD curve_unknown_88;
  BITCODE_B curve_unknown_90;
  BITCODE_B curve_react;
  BITCODE_B curve_unknown_92;
  BITCODE_BD curve_unknown_98;
  BITCODE_BD curve_unknown_a0;
  Dwg_AttachData_SurfaceExtension extension;
  BITCODE_B mpspace_unknown;
  Dwg_AttachData_SurfaceExtension mpspace_extension;
} Dwg_AttachData;

/* AcmCLeaderNode (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCLeaderNode
{
  BITCODE_3BD point;
  BITCODE_BL num_nodes;
  BITCODE_BS is_attached;
  BITCODE_BL attach_index;
  Dwg_AttachData attach;
  struct _dwg_AcmCLeaderNode_nodes *nodes;
} Dwg_AcmCLeaderNode;

/* AcmCLeaderGeneral (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCLeaderGeneral
{
  BITCODE_BL arrow_type;
  BITCODE_H line_type_id;
  BITCODE_CMC color;
  BITCODE_3BD unknown_10;
  BITCODE_BD non_drawing_distance;
  Dwg_AcmCLeaderNode root;
  BITCODE_B snap_geometry;
  BITCODE_BD arrow_scale;
} Dwg_AcmCLeaderGeneral;

/* AcmCLeaderFCF (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCLeaderFCF
{
  Dwg_AcmCLeaderGeneral base;
  BITCODE_BL leader_type;
} Dwg_AcmCLeaderFCF;

/* AcmCLeaderDatumId (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCLeaderDatumId
{
  Dwg_AcmCLeaderGeneral base;
  BITCODE_3BD unknown_98;
  BITCODE_3BD unknown_b0;
} Dwg_AcmCLeaderDatumId;

typedef struct _dwg_AcmSymbolImpl_leaders
{
  Dwg_AcmCLeaderFCF leader_fcf;
  Dwg_AcmCLeaderDatumId leader_datumid;
  Dwg_AcmCLeaderGeneral leader;
} Dwg_AcmSymbolImpl_leaders;

/* AcmSymbolImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSymbolImpl
{
  BITCODE_BS class_version;
  BITCODE_3BD origin;
  BITCODE_3BD x_dir;
  BITCODE_3BD y_dir;
  BITCODE_3BD normal;
  BITCODE_BD scale;
  BITCODE_H standard_id;
  BITCODE_H server_id;
  BITCODE_B unknown_8c;
  BITCODE_BS num_leaders;
  Dwg_AcmSymbolImpl_leaders *leaders;
  BITCODE_BL attach_index;
  BITCODE_BS is_attached;
  Dwg_AttachData attach;
  BITCODE_BS force_lineweight;
} Dwg_AcmSymbolImpl;

/* AcMgHc_ColumnLayout (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHc_ColumnLayout
{
  BITCODE_RC unknown_8;
  BITCODE_BD width;
  BITCODE_B unknown_18;
  BITCODE_BL unknown_1c;
} Dwg_AcMgHc_ColumnLayout;

typedef struct _dwg_AcAmgHoleChartTableImpl_column_layouts
{
  Dwg_AcMgHc_ColumnLayout layout;
} Dwg_AcAmgHoleChartTableImpl_column_layouts;

/* AcAmgHoleChartTableImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartTableImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_BS holechart_version;
  Dwg_DbRef filtered_hc;
  BITCODE_B show_caption;
  BITCODE_B show_title;
  BITCODE_B unknown_fa;
  BITCODE_RC unknown_fc;
  BITCODE_RC line_spacing;
  BITCODE_B unknown_104;
  BITCODE_2RD unknown_108;
  BITCODE_BD heading_text_gap;
  BITCODE_BD heading_text_height;
  BITCODE_CMC color_128;
  BITCODE_BD row_text_gap;
  BITCODE_BD row_text_height;
  BITCODE_CMC color_158;
  BITCODE_H text_style_record_id;
  Dwg_AcMeDBString unknown_180;
  Dwg_AcMeDBString unknown_198;
  Dwg_AcMeDBString unknown_1b0;
  BITCODE_BL num_column_layouts;
  Dwg_AcAmgHoleChartTableImpl_column_layouts *column_layouts;
  Dwg_DbRef unknown_1d0;
} Dwg_AcAmgHoleChartTableImpl;

/* AcAmgHoleChartCompleteTableImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartCompleteTableImpl
{
  Dwg_AcAmgHoleChartTableImpl base;
} Dwg_AcAmgHoleChartCompleteTableImpl;

/* AcAmgHoleChartPointImpl_HCPointDatum (AecBase.tx) */
typedef struct _dwg_AcAmgHoleChartPointImpl_HCPointDatum
{
  BITCODE_RC unknown_8;
  BITCODE_BD unknown_10;
  Dwg_AcMeDBString unknown_18;
  Dwg_AcMeDBString unknown_30;
  Dwg_AcMeDBString unknown_48;
  Dwg_ResBufList unknown_60;
  Dwg_ResBufList unknown_68;
} Dwg_AcAmgHoleChartPointImpl_HCPointDatum;

typedef struct _dwg_AcAmgHoleChartPointImpl_datums
{
  Dwg_AcAmgHoleChartPointImpl_HCPointDatum datum;
} Dwg_AcAmgHoleChartPointImpl_datums;

/* AcAmgHoleChartPointImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartPointImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_BS holechart_version;
  Dwg_DbRef origin_entity;
  BITCODE_B has_geom;
  Dwg_AcRfGeom geom;
  Dwg_DbRef unknown_140;
  BITCODE_B is_using_default_text_position;
  BITCODE_2RD text_position;
  BITCODE_BL unknown_160;
  BITCODE_BL unknown_164;
  BITCODE_BL num_datums;
  Dwg_AcAmgHoleChartPointImpl_datums *datums;
  BITCODE_B unknown_168;
  Dwg_DbRef filtered_hc;
} Dwg_AcAmgHoleChartPointImpl;

/* AcMgHoleChartLayout (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHoleChartLayout
{
  BITCODE_BS flags;
  BITCODE_RC label_attachment;
  BITCODE_RC point_identifier;
  BITCODE_H point_identifier_id;
  BITCODE_RC origin_terminator;
  BITCODE_H origin_terminator_id;
  BITCODE_BD text_height;
  BITCODE_RC color_index;
  BITCODE_CMC color;
} Dwg_AcMgHoleChartLayout;

/* AcMgHCLayoutOrigin (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHCLayoutOrigin
{
  Dwg_AcMgHoleChartLayout base;
  BITCODE_2RD x_arrow_end_pt;
  BITCODE_2RD y_arrow_end_pt;
} Dwg_AcMgHCLayoutOrigin;

/* AcAmgHoleChartOriginImpl_extData (AecBase.tx) */
typedef struct _dwg_AcAmgHoleChartOriginImpl_extData
{
  BITCODE_BS code;
  BITCODE_BD double_value;
  BITCODE_T string_value;
  BITCODE_BS int_value;
} Dwg_AcAmgHoleChartOriginImpl_extData;

/* AcAmgHoleChartOriginImpl_HardOwnedObjects (AecBase.tx) */
typedef struct _dwg_AcAmgHoleChartOriginImpl_HardOwnedObjects
{
  BITCODE_RCd unknown_8;
  BITCODE_H id;
} Dwg_AcAmgHoleChartOriginImpl_HardOwnedObjects;

typedef struct _dwg_AcAmgHoleChartOriginImpl_ext_2b8
{
  Dwg_AcAmgHoleChartOriginImpl_extData ext;
} Dwg_AcAmgHoleChartOriginImpl_ext_2b8;

typedef struct _dwg_AcAmgHoleChartOriginImpl_ext_310
{
  Dwg_AcAmgHoleChartOriginImpl_extData ext;
} Dwg_AcAmgHoleChartOriginImpl_ext_310;

typedef struct _dwg_AcAmgHoleChartOriginImpl_owned_objects
{
  Dwg_AcAmgHoleChartOriginImpl_HardOwnedObjects owned;
} Dwg_AcAmgHoleChartOriginImpl_owned_objects;

/* AcAmgHoleChartOriginImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartOriginImpl
{
  Dwg_AcAmgHoleChartPointImpl base;
  BITCODE_BD horizontal_rotation;
  BITCODE_RC flags_178;
  Dwg_AcMgHCLayoutOrigin unknown_180;
  Dwg_AcMgHCLayoutOrigin unknown_200;
  Dwg_AcMeDBString unknown_280;
  Dwg_AcMeDBString unknown_298;
  BITCODE_BS num_ext_2b8;
  Dwg_AcAmgHoleChartOriginImpl_ext_2b8 *ext_2b8;
  Dwg_AcMeDBString unknown_2c0;
  Dwg_AcMeDBString unknown_2d8;
  Dwg_AcMeDBString unknown_2f0;
  BITCODE_BS num_ext_310;
  Dwg_AcAmgHoleChartOriginImpl_ext_310 *ext_310;
  Dwg_AcMeDBString unknown_318;
  BITCODE_BL last_owned;
  BITCODE_BL unknown_330;
  BITCODE_BL unknown_334;
  Dwg_AcAmgHoleChartOriginImpl_owned_objects *owned_objects;
} Dwg_AcAmgHoleChartOriginImpl;

/* AcAmgHoleChartOverviewTableImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartOverviewTableImpl
{
  Dwg_AcAmgHoleChartTableImpl base;
} Dwg_AcAmgHoleChartOverviewTableImpl;

/* AcMgHCLayoutStandard (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgHCLayoutStandard
{
  Dwg_AcMgHoleChartLayout base;
  BITCODE_B text_height_by_standard;
  BITCODE_B text_color_by_standard;
} Dwg_AcMgHCLayoutStandard;

/* AcAmgHoleChartStdImpl_TableDisplayOptions (AecBase.tx) */
typedef struct _dwg_AcAmgHoleChartStdImpl_TableDisplayOptions
{
  Dwg_AcMeDBString unknown_8;
  Dwg_AcMeDBString unknown_20;
  BITCODE_B unknown_38;
  BITCODE_B unknown_39;
  BITCODE_B unknown_3a;
  BITCODE_RC unknown_3c;
  BITCODE_RC unknown_40;
  BITCODE_B unknown_44;
  BITCODE_2RD unknown_48;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BS color_index_68;
  BITCODE_BD unknown_88_old;
  BITCODE_BD unknown_90_old;
  BITCODE_BS color_index_98;
  Dwg_ResBufList unknown_b8_old;
  BITCODE_H unknown_c0_old;
  BITCODE_CMC color_68;
  BITCODE_BD unknown_88;
  BITCODE_BD unknown_90;
  BITCODE_CMC color_98;
  Dwg_ResBufList unknown_b8;
  BITCODE_H unknown_c0;
  Dwg_AcMeDBString unknown_c8;
  BITCODE_B unknown_e0;
  BITCODE_B unknown_e1;
  BITCODE_B unknown_e2;
  BITCODE_B unknown_e3;
  BITCODE_B unknown_e4;
  BITCODE_B unknown_e5;
} Dwg_AcAmgHoleChartStdImpl_TableDisplayOptions;

typedef struct _dwg_AcAmgHoleChartStdImpl_strings
{
  Dwg_AcMeDBString string;
} Dwg_AcAmgHoleChartStdImpl_strings;

typedef struct _dwg_AcAmgHoleChartStdImpl_column_data
{
  Dwg_AcMgHc_ColumnData column;
} Dwg_AcAmgHoleChartStdImpl_column_data;

typedef struct _dwg_AcAmgHoleChartStdImpl_column_layouts_370
{
  Dwg_AcMgHc_ColumnLayout layout;
} Dwg_AcAmgHoleChartStdImpl_column_layouts_370;

typedef struct _dwg_AcAmgHoleChartStdImpl_column_layouts_378
{
  Dwg_AcMgHc_ColumnLayout layout;
} Dwg_AcAmgHoleChartStdImpl_column_layouts_378;

typedef struct _dwg_AcAmgHoleChartStdImpl_query_items_380
{
  Dwg_AcMgHc_QueryItem item;
} Dwg_AcAmgHoleChartStdImpl_query_items_380;

typedef struct _dwg_AcAmgHoleChartStdImpl_query_items_388
{
  Dwg_AcMgHc_QueryItem item;
} Dwg_AcAmgHoleChartStdImpl_query_items_388;

typedef struct _dwg_AcAmgHoleChartStdImpl_sort_orders_398
{
  Dwg_AcMgHc_SortOrder order;
} Dwg_AcAmgHoleChartStdImpl_sort_orders_398;

typedef struct _dwg_AcAmgHoleChartStdImpl_sort_orders_3a8
{
  Dwg_AcMgHc_SortOrder order;
} Dwg_AcAmgHoleChartStdImpl_sort_orders_3a8;

/* AcAmgHoleChartStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BS holechart_version;
  BITCODE_RC coord_system_type;
  BITCODE_BL num_strings;
  Dwg_AcAmgHoleChartStdImpl_strings *strings;
  Dwg_AcMgHCLayoutStandard unknown_a8;
  Dwg_AcMgHCLayoutStandard unknown_110;
  Dwg_AcAmgHoleChartStdImpl_TableDisplayOptions unknown_178;
  Dwg_AcAmgHoleChartStdImpl_TableDisplayOptions unknown_268;
  BITCODE_BL num_column_keys_358;
  BITCODE_BL *column_keys_358;
  BITCODE_BL num_column_keys_360;
  BITCODE_BL *column_keys_360;
  BITCODE_BL num_column_data;
  Dwg_AcAmgHoleChartStdImpl_column_data *column_data;
  BITCODE_BL num_column_layouts_370;
  Dwg_AcAmgHoleChartStdImpl_column_layouts_370 *column_layouts_370;
  BITCODE_BL num_column_layouts_378;
  Dwg_AcAmgHoleChartStdImpl_column_layouts_378 *column_layouts_378;
  BITCODE_BL num_query_items_380;
  Dwg_AcAmgHoleChartStdImpl_query_items_380 *query_items_380;
  BITCODE_BL num_query_items_388;
  Dwg_AcAmgHoleChartStdImpl_query_items_388 *query_items_388;
  BITCODE_BL unknown_390;
  BITCODE_BL num_sort_orders_398;
  Dwg_AcAmgHoleChartStdImpl_sort_orders_398 *sort_orders_398;
  BITCODE_BL unknown_3a0;
  BITCODE_BL num_sort_orders_3a8;
  Dwg_AcAmgHoleChartStdImpl_sort_orders_3a8 *sort_orders_3a8;
} Dwg_AcAmgHoleChartStdImpl;

/* AcAmgHoleChartStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdANSIImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdANSIImpl;

/* AcAmgHoleChartStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdBSIImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdBSIImpl;

/* AcAmgHoleChartStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdCSNImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdCSNImpl;

/* AcAmgHoleChartStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdDINImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdDINImpl;

/* AcAmgHoleChartStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdGBImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdGBImpl;

/* AcAmgHoleChartStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdGOSTImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdGOSTImpl;

/* AcAmgHoleChartStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdISOImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdISOImpl;

/* AcAmgHoleChartStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgHoleChartStdJISImpl
{
  Dwg_AcAmgHoleChartStdImpl base;
} Dwg_AcAmgHoleChartStdJISImpl;

/* GenLayerCfg (TM_AcMeOE.tx) */
typedef struct _dwg_GenLayerCfg
{
  BITCODE_T key;
  BITCODE_T name;
  BITCODE_CMC true_color;
  BITCODE_H linetype_id;
  BITCODE_BL lineweight;
  BITCODE_BL attr;
  BITCODE_T comment;
} Dwg_GenLayerCfg;

typedef struct _dwg_LayCfgPool_cfgs
{
  Dwg_GenLayerCfg cfg;
} Dwg_LayCfgPool_cfgs;

/* LayCfgPool (TM_AcMeOE.tx) */
typedef struct _dwg_LayCfgPool
{
  BITCODE_BS num_cfgs;
  Dwg_LayCfgPool_cfgs *cfgs;
} Dwg_LayCfgPool;

/* GenLayEskCfg (TM_AcMeOE.tx) */
typedef struct _dwg_GenLayEskCfg
{
  BITCODE_T e_key;
  BITCODE_T l_key;
  BITCODE_CMC true_color;
  BITCODE_H linetype_id;
  BITCODE_BL lineweight;
  BITCODE_BS hide;
} Dwg_GenLayEskCfg;

typedef struct _dwg_EskCfgPool_cfgs
{
  Dwg_GenLayEskCfg cfg;
} Dwg_EskCfgPool_cfgs;

/* EskCfgPool (TM_AcMeOE.tx) */
typedef struct _dwg_EskCfgPool
{
  BITCODE_BS num_cfgs;
  Dwg_EskCfgPool_cfgs *cfgs;
} Dwg_EskCfgPool;

typedef struct _dwg_AcAmgLayStdImpl_lineweights
{
  BITCODE_BS key;
  BITCODE_BL lineweight;
} Dwg_AcAmgLayStdImpl_lineweights;

/* AcAmgLayStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgLayStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BS laystd_version;
  BITCODE_H cfg_obj;
  Dwg_LayCfgPool lay_cfgs;
  Dwg_EskCfgPool esk_cfgs;
  BITCODE_BS num_lineweights;
  Dwg_AcAmgLayStdImpl_lineweights *lineweights;
} Dwg_AcAmgLayStdImpl;

typedef struct _dwg_AcAmgTitleStdImpl_MapStrToStr_entries
{
  BITCODE_T key;
  BITCODE_T value;
} Dwg_AcAmgTitleStdImpl_MapStrToStr_entries;

/* AcAmgTitleStdImpl_MapStrToStr (AecBase.tx) */
typedef struct _dwg_AcAmgTitleStdImpl_MapStrToStr
{
  BITCODE_BS num_entries;
  Dwg_AcAmgTitleStdImpl_MapStrToStr_entries *entries;
} Dwg_AcAmgTitleStdImpl_MapStrToStr;

/* AcAmgTitleStdImpl_Title (AecBase.tx) */
typedef struct _dwg_AcAmgTitleStdImpl_Title
{
  BITCODE_T name;
  Dwg_AcAmgTitleStdImpl_MapStrToStr attribs;
} Dwg_AcAmgTitleStdImpl_Title;

typedef struct _dwg_AcAmgTitleStdImpl_additional
{
  Dwg_AcAmgTitleStdImpl_Title title;
} Dwg_AcAmgTitleStdImpl_additional;

/* AcAmgTitleStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcAmgTitleStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BS titlestd_version;
  BITCODE_T base_std;
  BITCODE_T def_border;
  BITCODE_T def_title;
  BITCODE_T def_rev;
  Dwg_AcAmgTitleStdImpl_MapStrToStr border_map;
  Dwg_AcAmgTitleStdImpl_MapStrToStr title_map;
  Dwg_AcAmgTitleStdImpl_MapStrToStr rev_map;
  BITCODE_BS num_additional;
  Dwg_AcAmgTitleStdImpl_additional *additional;
  BITCODE_B is_insert_invert_part;
  BITCODE_BD invert_part_border_width;
  BITCODE_BD invert_part_border_height;
  BITCODE_BD invert_part_text_height;
} Dwg_AcAmgTitleStdImpl;

/* AcCmContextImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcCmContextImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValList refs;
} Dwg_AcCmContextImpl;

/* AcDbResObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbResObjectImpl
{
  Dwg_AcMeObjectImpl base;
} Dwg_AcDbResObjectImpl;

/* AcRfStateObjImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfStateObjImpl
{
  BITCODE_B changed;
} Dwg_AcRfStateObjImpl;

/* AcRfLineStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfLineStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_3BD start_point;
  BITCODE_3BD end_point;
} Dwg_AcRfLineStateImpl;

/* AcRfCircArcStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfCircArcStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_3BD center;
  BITCODE_3BD normal;
  BITCODE_3BD ref_vec;
  BITCODE_BD radius;
  BITCODE_BD start_angle;
  BITCODE_BD end_angle;
} Dwg_AcRfCircArcStateImpl;

/* AcRfEllipseStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfEllipseStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_3BD center;
  BITCODE_3BD major_axis;
  BITCODE_3BD minor_axis;
  BITCODE_BD major_radius;
  BITCODE_BD minor_radius;
  BITCODE_BD start_angle;
  BITCODE_BD end_angle;
} Dwg_AcRfEllipseStateImpl;

typedef struct _dwg_AcRfPolylineStateImpl_points
{
  BITCODE_3BD point;
} Dwg_AcRfPolylineStateImpl_points;

/* AcRfPolylineStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfPolylineStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_BL num_points;
  BITCODE_BL points_phys_length;
  BITCODE_BL points_grow_length;
  Dwg_AcRfPolylineStateImpl_points *points;
} Dwg_AcRfPolylineStateImpl;

typedef struct _dwg_AcRfNurbCurveStateImpl_knots
{
  BITCODE_BD knot;
} Dwg_AcRfNurbCurveStateImpl_knots;

typedef struct _dwg_AcRfNurbCurveStateImpl_weights
{
  BITCODE_BD weight;
} Dwg_AcRfNurbCurveStateImpl_weights;

typedef struct _dwg_AcRfNurbCurveStateImpl_ctrl_points
{
  BITCODE_3BD ctrl_point;
} Dwg_AcRfNurbCurveStateImpl_ctrl_points;

/* AcRfNurbCurveStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfNurbCurveStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_B eval_mode;
  BITCODE_B unused;
  BITCODE_BL degree;
  BITCODE_BD knot_tolerance;
  BITCODE_BL num_knots;
  BITCODE_BL knots_phys_length;
  BITCODE_BL knots_grow_length;
  Dwg_AcRfNurbCurveStateImpl_knots *knots;
  BITCODE_BL num_weights;
  BITCODE_BL weights_phys_length;
  BITCODE_BL weights_grow_length;
  Dwg_AcRfNurbCurveStateImpl_weights *weights;
  BITCODE_BL num_ctrl_points;
  BITCODE_BL ctrl_points_phys_length;
  BITCODE_BL ctrl_points_grow_length;
  Dwg_AcRfNurbCurveStateImpl_ctrl_points *ctrl_points;
} Dwg_AcRfNurbCurveStateImpl;

/* AcRfCompositeCurveStateImpl_Curve (AecBase.tx) */
typedef struct _dwg_AcRfCompositeCurveStateImpl_Curve
{
  BITCODE_BL type;
  BITCODE_3BD center;
  BITCODE_3BD normal;
  BITCODE_3BD ref_vec;
  BITCODE_BD radius;
  BITCODE_BD start_angle;
  BITCODE_BD end_angle;
  BITCODE_3BD start_point;
  BITCODE_3BD direction;
} Dwg_AcRfCompositeCurveStateImpl_Curve;

typedef struct _dwg_AcRfCompositeCurveStateImpl_curves
{
  Dwg_AcRfCompositeCurveStateImpl_Curve curve;
} Dwg_AcRfCompositeCurveStateImpl_curves;

/* AcRfCompositeCurveStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfCompositeCurveStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_BL num_curves;
  Dwg_AcRfCompositeCurveStateImpl_curves *curves;
} Dwg_AcRfCompositeCurveStateImpl;

/* AcRfSurfStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfSurfStateImpl
{
  Dwg_AcRfStateObjImpl base;
  BITCODE_B unknown_18;
  BITCODE_BL unknown_1c;
} Dwg_AcRfSurfStateImpl;

/* AcRfStateObj (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfStateObj
{
  BITCODE_T class_name;
  BITCODE_B class_name_is_AcRfStateObj; /* class_name is "AcRfStateObj" */
  Dwg_AcRfStateObjImpl state;
  BITCODE_B class_name_is_AcRfPlaneState; /* class_name is "AcRfPlaneState" */
  BITCODE_B class_name_is_AcRfPointState; /* class_name is "AcRfPointState" */
  BITCODE_B class_name_is_AcRfLineState; /* class_name is "AcRfLineState" */
  Dwg_AcRfLineStateImpl line_state;
  BITCODE_B class_name_is_AcRfCircArcState; /* class_name is "AcRfCircArcState" */
  Dwg_AcRfCircArcStateImpl circ_arc_state;
  BITCODE_B class_name_is_AcRfEllipseState; /* class_name is "AcRfEllipseState" */
  Dwg_AcRfEllipseStateImpl ellipse_state;
  BITCODE_B class_name_is_AcRfPolylineState; /* class_name is "AcRfPolylineState" */
  Dwg_AcRfPolylineStateImpl polyline_state;
  BITCODE_B class_name_is_AcRfNurbCurveState; /* class_name is "AcRfNurbCurveState" */
  Dwg_AcRfNurbCurveStateImpl nurb_curve_state;
  BITCODE_B class_name_is_AcRfCompositeCurveState; /* class_name is "AcRfCompositeCurveState" */
  Dwg_AcRfCompositeCurveStateImpl composite_curve_state;
  BITCODE_B class_name_is_AcRfSurfState; /* class_name is "AcRfSurfState" */
  Dwg_AcRfSurfStateImpl surf_state;
} Dwg_AcRfStateObj;

/* AcDbGeomResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbGeomResImpl
{
  Dwg_AcDbResObjectImpl base;
  Dwg_AcRfStateObj state;
  Dwg_DbRef adjuster;
  Dwg_DbRef db_geom_obj;
} Dwg_AcDbGeomResImpl;

/* AcDbCurveResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbCurveResImpl
{
  Dwg_AcDbGeomResImpl base;
} Dwg_AcDbCurveResImpl;

/* AcDbWireCurveResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbWireCurveResImpl
{
  Dwg_AcDbCurveResImpl base;
} Dwg_AcDbWireCurveResImpl;

/* AcDbCircArcResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbCircArcResImpl
{
  Dwg_AcDbWireCurveResImpl base;
} Dwg_AcDbCircArcResImpl;

/* AcDbSurfaceResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSurfaceResImpl
{
  Dwg_AcDbGeomResImpl base;
  BITCODE_BL unknown_88;
  BITCODE_BL unknown_8c;
  BITCODE_BL unknown_90;
} Dwg_AcDbSurfaceResImpl;

/* AcDbSolSurfResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolSurfResImpl
{
  Dwg_AcDbSurfaceResImpl base;
} Dwg_AcDbSolSurfResImpl;

/* AcDbCylinderResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbCylinderResImpl
{
  Dwg_AcDbSolSurfResImpl base;
} Dwg_AcDbCylinderResImpl;

/* AcDbDatTgtResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbDatTgtResImpl
{
  Dwg_AcDbCurveResImpl base;
} Dwg_AcDbDatTgtResImpl;

/* AcDbDimensionResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbDimensionResImpl
{
  Dwg_AcDbCurveResImpl base;
  BITCODE_BS unknown_88;
} Dwg_AcDbDimensionResImpl;

/* AcDbEllipseResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbEllipseResImpl
{
  Dwg_AcDbWireCurveResImpl base;
} Dwg_AcDbEllipseResImpl;

/* AcDbFCFResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbFCFResImpl
{
  Dwg_AcDbCurveResImpl base;
  BITCODE_BS class_version;
  BITCODE_RCd inv_flag;
  BITCODE_BD offset;
} Dwg_AcDbFCFResImpl;

/* AcDbLineResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbLineResImpl
{
  Dwg_AcDbWireCurveResImpl base;
} Dwg_AcDbLineResImpl;

/* AcDbNurbCurveResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbNurbCurveResImpl
{
  Dwg_AcDbWireCurveResImpl base;
} Dwg_AcDbNurbCurveResImpl;

/* AcDbOpPolylineResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbOpPolylineResImpl
{
  Dwg_AcDbWireCurveResImpl base;
} Dwg_AcDbOpPolylineResImpl;

/* AcDbPointResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbPointResImpl
{
  Dwg_AcDbGeomResImpl base;
} Dwg_AcDbPointResImpl;

/* AcDbPolylineResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbPolylineResImpl
{
  Dwg_AcDbWireCurveResImpl base;
} Dwg_AcDbPolylineResImpl;

/* AcDbSolCurveResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolCurveResImpl
{
  Dwg_AcDbCurveResImpl base;
  BITCODE_BL subent_type;
  BITCODE_BL subent_index;
  BITCODE_BL unknown_90;
} Dwg_AcDbSolCurveResImpl;

/* AcDbSolCircArcResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolCircArcResImpl
{
  Dwg_AcDbSolCurveResImpl base;
} Dwg_AcDbSolCircArcResImpl;

/* AcDbSolEllipEdgeResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolEllipEdgeResImpl
{
  Dwg_AcDbSolCurveResImpl base;
} Dwg_AcDbSolEllipEdgeResImpl;

/* AcDbSolLinEdgResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolLinEdgResImpl
{
  Dwg_AcDbSolCurveResImpl base;
} Dwg_AcDbSolLinEdgResImpl;

/* AcDbSolPlaneResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolPlaneResImpl
{
  Dwg_AcDbSolSurfResImpl base;
} Dwg_AcDbSolPlaneResImpl;

/* AcDbSolSplineEdgeResImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbSolSplineEdgeResImpl
{
  Dwg_AcDbSolCurveResImpl base;
} Dwg_AcDbSolSplineEdgeResImpl;

/* AcDbStdPartRes_ArcImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbStdPartRes_ArcImpl
{
  Dwg_AcDbCurveResImpl base;
  BITCODE_BS unknown_8a;
} Dwg_AcDbStdPartRes_ArcImpl;

/* AcDbStdPartRes_LineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDbStdPartRes_LineImpl
{
  Dwg_AcDbCurveResImpl base;
  BITCODE_BS unknown_8a;
} Dwg_AcDbStdPartRes_LineImpl;

/* AcDmAxisDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmAxisDefImpl
{
  BITCODE_B unused;
} Dwg_AcDmAxisDefImpl;

/* AcMeVersionImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMeVersionImpl
{
  BITCODE_RC major;
  BITCODE_RC minor;
  BITCODE_RC release;
  BITCODE_BS build;
} Dwg_AcMeVersionImpl;

typedef struct _dwg_AcDmDwgViewImpl_matrix
{
  BITCODE_BD value;
} Dwg_AcDmDwgViewImpl_matrix;

/* AcDmDwgViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDwgViewImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BD unknown_38;
  Dwg_AcDmDwgViewImpl_matrix *matrix;
  Dwg_AcMeDBString linetype_name;
  BITCODE_RC tangency_type_old;
  BITCODE_RC display_type;
  BITCODE_RC tangency_type;
  BITCODE_RC interference_type;
  Dwg_AcMeDBString unknown_e8;
  BITCODE_B unknown_100;
  BITCODE_B in_limbo;
  BITCODE_B unknown_102;
  BITCODE_B unknown_103_b;
  BITCODE_RC unknown_103;
  BITCODE_B unknown_104;
  BITCODE_BL view_number;
  Dwg_AcMeDBString unused_1;
  Dwg_AcMeDBString unused_2;
  Dwg_AcMeDBString layer_name;
  BITCODE_H layer;
  BITCODE_H unknown_118;
  BITCODE_H unknown_120;
  Dwg_DbRef sheet;
  Dwg_DbRef parent_view;
  Dwg_DbRefAcMeValSet unknown_168;
  Dwg_DbRefAcMeValSet all_annotations;
  Dwg_DbRef view_orientation;
  Dwg_DbRef viewport;
  Dwg_DbRef display;
  Dwg_DbRef section;
  Dwg_DbRef view_filter;
  Dwg_DbRefAcMeValSet unknown_238;
  Dwg_DbRef aligned_owner_view;
  BITCODE_RC unknown_270;
  Dwg_AcRfGeom unknown_2b8;
  Dwg_AcRfGeom unknown_2c0;
  Dwg_DbRef unknown_278;
  Dwg_DbRef unknown_298;
  Dwg_AcMeDBString unknown_2c8;
  Dwg_DbRef ctrline_dflts;
  BITCODE_B unknown_300;
  BITCODE_B unknown_301;
  BITCODE_B unknown_302;
  BITCODE_B automatic_resizing;
  BITCODE_BL num_user_thaw_layers;
  BITCODE_H *user_thaw_layers;
  Dwg_AcMeVersionImpl unknown_310;
  Dwg_AcMeVersionImpl unknown_320;
  BITCODE_H linetype;
  BITCODE_B unknown_330;
  BITCODE_BL num_user_thaw_layers_old;
  BITCODE_H *user_thaw_layers_old;
} Dwg_AcDmDwgViewImpl;

/* AcDmBaseViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmBaseViewImpl
{
  Dwg_AcDmDwgViewImpl base;
  BITCODE_3BD unknown_338;
  BITCODE_3BD unknown_350;
  Dwg_DbRefAcMeValSet model_entities;
} Dwg_AcDmBaseViewImpl;

typedef struct _dwg_AcDmViewOrientationImpl_matrix
{
  BITCODE_BD value;
} Dwg_AcDmViewOrientationImpl_matrix;

/* AcDmViewOrientationImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewOrientationImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRef unknown_38;
  Dwg_AcDmViewOrientationImpl_matrix *matrix;
} Dwg_AcDmViewOrientationImpl;

/* AcDmBaseViewOrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmBaseViewOrImpl
{
  Dwg_AcDmViewOrientationImpl base;
  Dwg_DbRef unknown_d8;
  Dwg_DbRef unknown_f8;
  BITCODE_RC unknown_118;
} Dwg_AcDmBaseViewOrImpl;

/* AcDmBodyInstanceDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmBodyInstanceDataImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_RCd unknown_38_type;
  BITCODE_H unknown_38;
  BITCODE_RCd unknown_40_type;
  BITCODE_H unknown_40;
  BITCODE_BL num_unknown_48;
  BITCODE_H *unknown_48;
  BITCODE_BL unknown_50;
  BITCODE_RCd unknown_58_type;
  BITCODE_H view_display;
  BITCODE_RCd unknown_60_type;
  BITCODE_H unknown_60;
  BITCODE_B unknown_68;
} Dwg_AcDmBodyInstanceDataImpl;

/* AcDmClDfltsImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmClDfltsImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_B unknown_38;
  BITCODE_BL unknown_3c;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BL unknown_50;
  BITCODE_BL unknown_54;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_B unknown_68;
  BITCODE_B unknown_69;
} Dwg_AcDmClDfltsImpl;

/* AcDmDisplayAttribsImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDisplayAttribsImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_H unknown_38;
  BITCODE_CMC unknown_40;
  BITCODE_CMC unknown_60;
  BITCODE_CMC unknown_80;
  BITCODE_RC unknown_a0;
  BITCODE_BD unknown_a8;
  BITCODE_BD unknown_b0;
  BITCODE_BD unknown_b8;
  BITCODE_B unknown_c0;
  BITCODE_B unknown_c1;
  BITCODE_B unknown_c2;
} Dwg_AcDmDisplayAttribsImpl;

/* AcDmDwgDocumentImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDwgDocumentImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValSet sheets;
} Dwg_AcDmDwgDocumentImpl;

/* AcDmDwgMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDwgMgrImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcMeDBString unknown_40;
  Dwg_AcMeDBString unknown_58;
  Dwg_AcMeDBString unknown_70;
  Dwg_AcMeDBString unknown_88;
  BITCODE_BL unknown_a0;
  BITCODE_BL unknown_a4;
  Dwg_DbRef sheet_manager;
  Dwg_DbRef sys_var_mgr;
  BITCODE_T unknown_e8;
  BITCODE_BD unknown_f0;
  BITCODE_BD unknown_f8;
  BITCODE_BD unknown_100;
  BITCODE_BL unknown_108;
} Dwg_AcDmDwgMgrImpl;

/* AcDmDwgMgrNameImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDwgMgrNameImpl
{
  Dwg_DbRef dwg_mgr;
  BITCODE_RC major;
  BITCODE_RC minor;
  BITCODE_RC release;
  BITCODE_BS build;
} Dwg_AcDmDwgMgrNameImpl;

/* AcDmDwgViewDisplayImpl_DisplaySubStructure (AecBase.tx) */
typedef struct _dwg_AcDmDwgViewDisplayImpl_DisplaySubStructure
{
  Dwg_DbRefAcMeValArray refs;
  BITCODE_B unknown_10;
} Dwg_AcDmDwgViewDisplayImpl_DisplaySubStructure;

/* AcDmDwgViewDisplayImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDwgViewDisplayImpl
{
  Dwg_DbRef view;
  Dwg_DbRefAcMeValSet unknown_30;
  Dwg_DbRefAcMeValSet unknown_48;
  Dwg_AcDmDwgViewDisplayImpl_DisplaySubStructure unknown_60;
  BITCODE_B unknown_78;
  BITCODE_B unknown_79;
  Dwg_DbRefAcMeValArray unknown_c0;
  BITCODE_RCd unknown_7a;
} Dwg_AcDmDwgViewDisplayImpl;

/* AcDmDwgViewDisplay, AM_VIEW_DISPLAY (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmDwgViewDisplay
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcDmDwgViewDisplayImpl impl;
} Dwg_AcDmDwgViewDisplay;

/* AcDmGrefAxisDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmGrefAxisDefImpl
{
  Dwg_AcDmAxisDefImpl base;
  BITCODE_RCd unknown_38;
  BITCODE_H unknown_40;
  BITCODE_RC unknown_48;
  BITCODE_3BD unknown_50;
  BITCODE_3BD unknown_68;
  Dwg_AcRfGeom geom;
} Dwg_AcDmGrefAxisDefImpl;

/* AcDmPlaneDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmPlaneDefImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BD plane_a;
  BITCODE_BD plane_b;
  BITCODE_BD plane_c;
  BITCODE_BD plane_d;
} Dwg_AcDmPlaneDefImpl;

/* AcDmGrefPlnDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmGrefPlnDefImpl
{
  Dwg_AcDmPlaneDefImpl base;
  Dwg_AcRfGeom geom;
  BITCODE_B unknown_48;
} Dwg_AcDmGrefPlnDefImpl;

/* AcDmOrthoViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmOrthoViewImpl
{
  Dwg_AcDmDwgViewImpl base;
  BITCODE_RC unknown_331;
  BITCODE_RC side;
  BITCODE_BD unknown_338;
} Dwg_AcDmOrthoViewImpl;

/* AcDmOrthoViewOrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmOrthoViewOrImpl
{
  Dwg_AcDmViewOrientationImpl base;
  BITCODE_RC unknown_d8;
} Dwg_AcDmOrthoViewOrImpl;

/* AcDmPartViewDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmPartViewDataImpl
{
  Dwg_DbRef unknown_8;
  BITCODE_BL unknown_28;
} Dwg_AcDmPartViewDataImpl;

/* AcDmPartViewData, ACDMPARTVIEWDATA (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmPartViewData
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcDmPartViewDataImpl impl;
} Dwg_AcDmPartViewData;

/* AcDmViewEntityFilterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEntityFilterImpl
{
  Dwg_AcMeObjectImpl base;
} Dwg_AcDmViewEntityFilterImpl;

/* AcDmSelectViewEntFilterImpl_ObjectIdAndInt8 (AecBase.tx) */
typedef struct _dwg_AcDmSelectViewEntFilterImpl_ObjectIdAndInt8
{
  BITCODE_RCd type;
  BITCODE_H id;
  BITCODE_H vdb_id;
  BITCODE_T handle;
} Dwg_AcDmSelectViewEntFilterImpl_ObjectIdAndInt8;

typedef struct _dwg_AcDmSelectViewEntFilterImpl_ids
{
  Dwg_AcDmSelectViewEntFilterImpl_ObjectIdAndInt8 id;
} Dwg_AcDmSelectViewEntFilterImpl_ids;

/* AcDmSelectViewEntFilterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmSelectViewEntFilterImpl
{
  Dwg_AcDmViewEntityFilterImpl base;
  BITCODE_B unknown_38;
  Dwg_AcDmSelectViewEntFilterImpl_ObjectIdAndInt8 unknown_40;
  BITCODE_BL unknown_58;
  BITCODE_BL num_ids;
  BITCODE_BL unknown_5c;
  BITCODE_BL unknown_60;
  Dwg_AcDmSelectViewEntFilterImpl_ids *ids;
  Dwg_AcDmSelectViewEntFilterImpl_ObjectIdAndInt8 unknown_70;
} Dwg_AcDmSelectViewEntFilterImpl;

/* AcDmSheetImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmSheetImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValSet unknown_38;
  Dwg_DbRef layout;
  Dwg_DbRef view_dim_par_map;
  Dwg_DbRef graphic_storage;
} Dwg_AcDmSheetImpl;

/* AcDmViewAnnotAdapterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewAnnotAdapterImpl
{
  Dwg_AcDmViewAnnotationImpl base;
  Dwg_DbRef unknown_60;
} Dwg_AcDmViewAnnotAdapterImpl;

/* AcDmViewDimImpl_ObjectIdAndInt8 (AecBase.tx) */
typedef struct _dwg_AcDmViewDimImpl_ObjectIdAndInt8
{
  BITCODE_RCd type;
  BITCODE_H id;
  BITCODE_H vdb_id;
  BITCODE_T handle;
} Dwg_AcDmViewDimImpl_ObjectIdAndInt8;

typedef struct _dwg_AcDmViewDimImpl_matrix
{
  BITCODE_BD value;
} Dwg_AcDmViewDimImpl_matrix;

/* AcDmViewDimImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewDimImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcDmViewDimImpl_ObjectIdAndInt8 unknown_38;
  BITCODE_B unknown_50;
  BITCODE_B unknown_51;
  Dwg_AcDmViewDimImpl_ObjectIdAndInt8 unknown_58;
  BITCODE_B unknown_70;
  Dwg_AcDmViewDimImpl_matrix *matrix;
  Dwg_AcDmViewDimImpl_ObjectIdAndInt8 unknown_f8;
} Dwg_AcDmViewDimImpl;

/* AcDmViewDimDiameterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewDimDiameterImpl
{
  Dwg_AcDmViewDimImpl base;
  Dwg_AcRfGeom geom;
  BITCODE_3BD unknown_118;
  BITCODE_BD unknown_130;
} Dwg_AcDmViewDimDiameterImpl;

/* AcDmViewDimLinearImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewDimLinearImpl
{
  Dwg_AcRfGeom geom_1;
  Dwg_AcRfGeom geom_2;
  BITCODE_3BD unknown_18;
  BITCODE_3BD unknown_30;
} Dwg_AcDmViewDimLinearImpl;

/* AcDmViewDimLinear, AM_VIEWDIMLINEAR (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewDimLinear
{
  Dwg_AcDmViewDimImpl base;
  Dwg_AcDmViewDimLinearImpl impl;
} Dwg_AcDmViewDimLinear;

/* AcDmViewDimParMapImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewDimParMapImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValArray unknown_38;
  Dwg_DbRefAcMeValArray unknown_48;
} Dwg_AcDmViewDimParMapImpl;

/* AcDmViewEntityImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEntityImpl
{
  Dwg_DbRef owning_view;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BS unknown_38;
  BITCODE_BS unknown_3a;
  BITCODE_BL unknown_3c;
  BITCODE_BS unknown_40;
} Dwg_AcDmViewEntityImpl;

/* AcDmViewEdgeArcImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEdgeArcImpl
{
  Dwg_AcDmViewEntityImpl base;
  BITCODE_3BD center;
  BITCODE_3BD normal;
  BITCODE_BD unknown_78;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
} Dwg_AcDmViewEdgeArcImpl;

/* AcDmViewEdgeCircleImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEdgeCircleImpl
{
  Dwg_AcDmViewEntityImpl base;
  BITCODE_3BD center;
  BITCODE_3BD normal;
  BITCODE_BD radius;
} Dwg_AcDmViewEdgeCircleImpl;

/* OdDbEntity_Embedded (AecBase.tx) */
typedef struct _dwg_OdDbEntity_Embedded
{
  BITCODE_B entmode_hi;
  BITCODE_B entmode_lo;
  BITCODE_H ownerhandle;
  BITCODE_BL num_reactors;
  BITCODE_H *reactors;
  BITCODE_B is_xdic_missing;
  BITCODE_H xdicobjhandle;
  BITCODE_H xdicobjhandle_r2000;
  BITCODE_B has_ds_data;
  BITCODE_BL prev_entity_r2000;
  BITCODE_BL next_entity_r2000;
  BITCODE_BS color;
  BITCODE_H color_handle;
  BITCODE_BL color_rgb;
  BITCODE_BL color_alpha;
  BITCODE_BD ltype_scale;
  BITCODE_H layer;
  BITCODE_B ltype_flags_hi;
  BITCODE_B ltype_flags_lo;
  BITCODE_H ltype;
  BITCODE_B material_flags_hi;
  BITCODE_B material_flags_lo;
  BITCODE_H material;
  BITCODE_RC shadow_flags;
  BITCODE_B plotstyle_flags_hi;
  BITCODE_B plotstyle_flags_lo;
  BITCODE_H plotstyle;
  BITCODE_B has_full_visualstyle;
  BITCODE_H full_visualstyle;
  BITCODE_B has_face_visualstyle;
  BITCODE_H face_visualstyle;
  BITCODE_B has_edge_visualstyle;
  BITCODE_H edge_visualstyle;
  BITCODE_BS invisible;
  BITCODE_RC linewt;
} Dwg_OdDbEntity_Embedded;

/* OdDbEllipse_Embedded (AecBase.tx) */
typedef struct _dwg_OdDbEllipse_Embedded
{
  Dwg_OdDbEntity_Embedded entity;
  BITCODE_3BD center;
  BITCODE_3BD sm_axis;
  BITCODE_3BD extrusion;
  BITCODE_BD axis_ratio;
  BITCODE_BD start_angle;
  BITCODE_BD end_angle;
} Dwg_OdDbEllipse_Embedded;

/* AcDmViewEdgeEllipseImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEdgeEllipseImpl
{
  Dwg_AcDmViewEntityImpl base;
  Dwg_OdDbEllipse_Embedded ellipse;
} Dwg_AcDmViewEdgeEllipseImpl;

/* OdDbLine_Embedded (AecBase.tx) */
typedef struct _dwg_OdDbLine_Embedded
{
  Dwg_OdDbEntity_Embedded entity;
  BITCODE_B z_is_zero;
  BITCODE_RD start_x;
  BITCODE_B end_x_dd_hi;
  BITCODE_B end_x_dd_lo;
  BITCODE_RL end_x_dd4;
  BITCODE_RS end_x_dd6_hi;
  BITCODE_RL end_x_dd6_lo;
  BITCODE_RD end_x;
  BITCODE_RD start_y;
  BITCODE_B end_y_dd_hi;
  BITCODE_B end_y_dd_lo;
  BITCODE_RL end_y_dd4;
  BITCODE_RS end_y_dd6_hi;
  BITCODE_RL end_y_dd6_lo;
  BITCODE_RD end_y;
  BITCODE_RD start_z;
  BITCODE_B end_z_dd_hi;
  BITCODE_B end_z_dd_lo;
  BITCODE_RL end_z_dd4;
  BITCODE_RS end_z_dd6_hi;
  BITCODE_RL end_z_dd6_lo;
  BITCODE_RD end_z;
  BITCODE_B thickness_is_0;
  BITCODE_BD thickness;
  BITCODE_B extrusion_is_z;
  BITCODE_3BD extrusion;
} Dwg_OdDbLine_Embedded;

/* AcDmViewEdgeLineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEdgeLineImpl
{
  Dwg_AcDmViewEntityImpl base;
  Dwg_OdDbLine_Embedded line;
} Dwg_AcDmViewEdgeLineImpl;

typedef struct _dwg_OdDbSpline_Embedded_knots
{
  BITCODE_BD knot;
} Dwg_OdDbSpline_Embedded_knots;

typedef struct _dwg_OdDbSpline_Embedded_ctrl_pts
{
  BITCODE_3BD pt;
  BITCODE_BD weight;
} Dwg_OdDbSpline_Embedded_ctrl_pts;

/* OdDbSpline_Embedded (AecBase.tx) */
typedef struct _dwg_OdDbSpline_Embedded
{
  Dwg_OdDbEntity_Embedded entity;
  BITCODE_BL scenario;
  BITCODE_BL splineflags;
  BITCODE_BL knotparam;
  BITCODE_BL degree;
  BITCODE_B rational;
  BITCODE_B closed;
  BITCODE_B periodic;
  BITCODE_BD knot_tol;
  BITCODE_BD ctrl_tol;
  BITCODE_BL num_knots;
  BITCODE_BL num_ctrl_pts;
  BITCODE_B weighted;
  Dwg_OdDbSpline_Embedded_knots *knots;
  Dwg_OdDbSpline_Embedded_ctrl_pts *ctrl_pts;
  BITCODE_BD fit_tol;
  BITCODE_3BD beg_tan_vec;
  BITCODE_3BD end_tan_vec;
  BITCODE_BL num_fit_pts;
  BITCODE_3BD *fit_pts;
} Dwg_OdDbSpline_Embedded;

/* AcDmViewEdgeSplineImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewEdgeSplineImpl
{
  Dwg_AcDmViewEntityImpl base;
  BITCODE_B unknown_42;
  Dwg_OdDbSpline_Embedded spline;
} Dwg_AcDmViewEdgeSplineImpl;

/* AcDmViewGeometryImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewGeometryImpl
{
  BITCODE_B unused;
} Dwg_AcDmViewGeometryImpl;

/* AcDmViewportImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcDmViewportImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRef unknown_38;
  BITCODE_RC unknown_58;
  BITCODE_3BD unknown_60;
  BITCODE_3BD unknown_78;
  BITCODE_3BD unknown_90;
  Dwg_DbRef unknown_a8;
  Dwg_DbRef unknown_c8;
} Dwg_AcDmViewportImpl;

/* AcGrefMasterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcGrefMasterImpl
{
  Dwg_AcMeVersionImpl version;
} Dwg_AcGrefMasterImpl;

/* AcGrefacadMasterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcGrefacadMasterImpl
{
  Dwg_AcMeVersionImpl version;
  BITCODE_RC class_version;
  BITCODE_RC unknown_20;
  BITCODE_RC unknown_21;
  BITCODE_RC unknown_22;
  BITCODE_RC unknown_23;
  BITCODE_RC unknown_24;
  BITCODE_RC unknown_25;
  BITCODE_RC unknown_26;
  BITCODE_RC unknown_27;
  BITCODE_RC unknown_28;
} Dwg_AcGrefacadMasterImpl;

/* AcImStaticVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImStaticVarImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BS unknown_38;
  BITCODE_RC unknown_3a;
  BITCODE_T unknown_40;
} Dwg_AcImStaticVarImpl;

/* AcImDblStaticVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImDblStaticVarImpl
{
  Dwg_AcImStaticVarImpl base;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_BD unknown_58;
} Dwg_AcImDblStaticVarImpl;

/* AcImIntStaticVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImIntStaticVarImpl
{
  Dwg_AcImStaticVarImpl base;
  BITCODE_BL unknown_48;
  BITCODE_BL unknown_4c;
  BITCODE_BL unknown_50;
} Dwg_AcImIntStaticVarImpl;

/* AcImSysVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImSysVarImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AcMeDBString name;
} Dwg_AcImSysVarImpl;

/* AcImIntSysVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImIntSysVarImpl
{
  Dwg_AcImSysVarImpl base;
  BITCODE_BL value;
} Dwg_AcImIntSysVarImpl;

/* AcImRealSysVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImRealSysVarImpl
{
  Dwg_AcImSysVarImpl base;
  BITCODE_BD value;
} Dwg_AcImRealSysVarImpl;

/* AcImStaticVarManagerImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImStaticVarManagerImpl
{
  Dwg_DbRefAcMeValSet vars;
} Dwg_AcImStaticVarManagerImpl;

/* AcImStrStaticVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImStrStaticVarImpl
{
  Dwg_AcImStaticVarImpl base;
  BITCODE_RC unknown_48;
  BITCODE_T unknown_50;
} Dwg_AcImStrStaticVarImpl;

/* AcImStrSysVarImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImStrSysVarImpl
{
  Dwg_AcImSysVarImpl base;
  Dwg_AcMeDBString value;
} Dwg_AcImStrSysVarImpl;

/* AcImSysVarManagerImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcImSysVarManagerImpl
{
  Dwg_DbRefAcMeValSet vars;
} Dwg_AcImSysVarManagerImpl;

/* CamSymUnit (TM_AcMeOE.tx) */
typedef struct _dwg_CamSymUnit
{
  BITCODE_BD value;
  BITCODE_B unknown_10;
  BITCODE_RC unknown_11;
  BITCODE_BS unknown_12;
  BITCODE_BS unknown_14;
  BITCODE_BS unknown_16;
  BITCODE_BS unknown_18;
} Dwg_CamSymUnit;

/* CamSymCustomUnit (TM_AcMeOE.tx) */
typedef struct _dwg_CamSymCustomUnit
{
  Dwg_CamSymUnit base;
  BITCODE_BD unknown_20;
  BITCODE_B unknown_28;
} Dwg_CamSymCustomUnit;

/* AcMgCamSymProfDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymProfDataImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS unknown_a;
  BITCODE_BS unknown_c;
  Dwg_CamSymCustomUnit unknown_10;
  Dwg_CamSymCustomUnit unknown_40;
  Dwg_CamSymCustomUnit unknown_70;
  BITCODE_B unknown_a0;
  BITCODE_B unknown_a1;
  BITCODE_B unknown_a2;
} Dwg_AcMgCamSymProfDataImpl;

typedef struct _dwg_AcMgCamSymNCDataImpl_units
{
  Dwg_CamSymUnit unit;
} Dwg_AcMgCamSymNCDataImpl_units;

/* AcMgCamSymNCDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymNCDataImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS unknown_a;
  BITCODE_BS unknown_c;
  BITCODE_BS unknown_e;
  BITCODE_BS unknown_10;
  BITCODE_BS unknown_12;
  BITCODE_BS unknown_14;
  BITCODE_BS unknown_16;
  BITCODE_BS unknown_18;
  BITCODE_B unknown_1a;
  BITCODE_B unknown_1b;
  BITCODE_B unknown_1c;
  BITCODE_B unknown_1d;
  BITCODE_B unknown_1e;
  BITCODE_B unknown_1f;
  Dwg_AcMgCamSymNCDataImpl_units *units;
  BITCODE_B unknown_28;
  BITCODE_3BD unknown_30;
  BITCODE_T unknown_48;
  BITCODE_T unknown_50;
  Dwg_CamSymUnit unknown_58;
  BITCODE_T unknown_78;
} Dwg_AcMgCamSymNCDataImpl;

/* AcMgCamSymMatDataEImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymMatDataEImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS data_version;
  BITCODE_T unknown_10;
  Dwg_CamSymUnit unknown_18;
} Dwg_AcMgCamSymMatDataEImpl;

/* AcMgCamSymMatDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymMatDataImpl
{
  Dwg_AcMgCamSymMatDataEImpl base;
  BITCODE_BS mat_version;
  Dwg_CamSymUnit unknown_48;
  Dwg_CamSymUnit unknown_68;
  Dwg_CamSymUnit unknown_88;
} Dwg_AcMgCamSymMatDataImpl;

typedef struct _dwg_AcMgCamSymVectorImpl_units
{
  Dwg_CamSymUnit unit;
} Dwg_AcMgCamSymVectorImpl_units;

/* AcMgCamSymVectorImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymVectorImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS data_version;
  BITCODE_B has_units;
  Dwg_AcMgCamSymVectorImpl_units *units;
} Dwg_AcMgCamSymVectorImpl;

/* AcMgCamSymCamDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymCamDataImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS data_version;
  Dwg_AcMgCamSymProfDataImpl profile;
  Dwg_AcMgCamSymNCDataImpl nc;
  Dwg_AcMgCamSymMatDataImpl material;
  BITCODE_B unknown_1e0;
  Dwg_CamSymUnit unknown_1e8;
  BITCODE_B unknown_208;
  Dwg_CamSymCustomUnit unknown_210;
  Dwg_AcMgCamSymVectorImpl unknown_240;
} Dwg_AcMgCamSymCamDataImpl;

/* AcMgCamSymCircCamDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymCircCamDataImpl
{
  Dwg_AcMgCamSymCamDataImpl base;
  BITCODE_BS circ_version;
  BITCODE_BS unknown_25a;
  BITCODE_B unknown_25c;
  Dwg_CamSymUnit unknown_260;
  Dwg_CamSymUnit unknown_280;
  Dwg_CamSymUnit unknown_2a0;
  Dwg_CamSymUnit unknown_2c0;
} Dwg_AcMgCamSymCircCamDataImpl;

/* AcMgCamSymCylinCamDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymCylinCamDataImpl
{
  Dwg_AcMgCamSymCircCamDataImpl base;
  BITCODE_BS cylin_version;
  Dwg_AcMgCamSymVectorImpl unknown_2e8;
  BITCODE_B unknown_2e2;
} Dwg_AcMgCamSymCylinCamDataImpl;

/* AcMgCamSymConeCamDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymConeCamDataImpl
{
  Dwg_AcMgCamSymCylinCamDataImpl base;
  BITCODE_BS cone_version;
  Dwg_CamSymUnit unknown_308;
} Dwg_AcMgCamSymConeCamDataImpl;

typedef struct _dwg_AcMgCamSymCurveSegmentImpl_units
{
  Dwg_CamSymUnit unit;
} Dwg_AcMgCamSymCurveSegmentImpl_units;

/* AcMgCamSymCurveSegmentImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymCurveSegmentImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS unknown_a;
  BITCODE_BS unknown_c;
  BITCODE_BD unknown_10;
  BITCODE_B unknown_18;
  BITCODE_B unknown_19;
  Dwg_AcMgCamSymCurveSegmentImpl_units *units;
  BITCODE_B unknown_28;
} Dwg_AcMgCamSymCurveSegmentImpl;

typedef struct _dwg_AcMgCamSymCurveImpl_units
{
  Dwg_CamSymUnit unit;
} Dwg_AcMgCamSymCurveImpl_units;

typedef struct _dwg_AcMgCamSymCurveImpl_segments
{
  Dwg_AcMgCamSymCurveSegmentImpl segment;
} Dwg_AcMgCamSymCurveImpl_segments;

/* AcMgCamSymCurveImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymCurveImpl
{
  BITCODE_BS data_version;
  BITCODE_B unknown_a;
  BITCODE_BS unknown_c;
  BITCODE_BS unknown_e;
  BITCODE_BS unknown_10;
  Dwg_AcMgCamSymCurveImpl_units *units;
  BITCODE_BL unknown_20;
  Dwg_CamSymUnit unknown_28;
  BITCODE_BD unknown_48;
  BITCODE_BL num_segments;
  Dwg_AcMgCamSymCurveImpl_segments *segments;
} Dwg_AcMgCamSymCurveImpl;

/* AcMgCamSymCylinCamExpShapeDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymCylinCamExpShapeDataImpl
{
  Dwg_AcMgCamSymCylinCamDataImpl base;
  BITCODE_BS shape_version;
  BITCODE_BS unknown_302;
  BITCODE_B unknown_304;
} Dwg_AcMgCamSymCylinCamExpShapeDataImpl;

typedef struct _dwg_AcMgCamSymDiagDataImpl_units
{
  Dwg_CamSymUnit unit;
} Dwg_AcMgCamSymDiagDataImpl_units;

/* AcMgCamSymDiagDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymDiagDataImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS data_version;
  BITCODE_BS unknown_c;
  Dwg_AcMgCamSymDiagDataImpl_units *units;
  BITCODE_B unknown_18;
  BITCODE_B unknown_19;
  BITCODE_B unknown_1a;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_T unknown_30;
  BITCODE_B unknown_38;
  BITCODE_B unknown_39;
} Dwg_AcMgCamSymDiagDataImpl;

/* AcMgCamSymFolDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymFolDataImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS data_version;
  BITCODE_BS unknown_c;
  Dwg_CamSymUnit unknown_10;
  Dwg_CamSymUnit unknown_30;
  BITCODE_B unknown_50;
  Dwg_CamSymUnit unknown_58;
  Dwg_CamSymUnit unknown_78;
  BITCODE_BS unknown_98;
  Dwg_CamSymUnit unknown_a0;
  Dwg_CamSymUnit unknown_c0;
  Dwg_CamSymUnit unknown_e0;
  Dwg_CamSymUnit unknown_100;
  BITCODE_BS unknown_120;
  Dwg_AcMgCamSymMatDataImpl material;
  Dwg_AcMgCamSymMatDataEImpl material_e;
  Dwg_CamSymUnit unknown_208;
  Dwg_CamSymUnit unknown_228;
  Dwg_CamSymUnit unknown_248;
  BITCODE_3BD unknown_268;
  Dwg_CamSymUnit unknown_280;
  Dwg_CamSymUnit unknown_2a0;
  BITCODE_B unknown_2c0;
  Dwg_CamSymCustomUnit unknown_2c8;
  BITCODE_BS unknown_2f8;
} Dwg_AcMgCamSymFolDataImpl;

typedef struct _dwg_AcMgCamSymLineCamDataImpl_units_298
{
  Dwg_CamSymUnit unit;
} Dwg_AcMgCamSymLineCamDataImpl_units_298;

/* AcMgCamSymLineCamDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymLineCamDataImpl
{
  Dwg_AcMgCamSymCamDataImpl base;
  BITCODE_BS line_version;
  Dwg_CamSymUnit unknown_260;
  Dwg_AcMgCamSymVectorImpl unknown_280;
  Dwg_AcMgCamSymLineCamDataImpl_units_298 *units_298;
} Dwg_AcMgCamSymLineCamDataImpl;

/* CamSymUnitWithLabel (TM_AcMeOE.tx) */
typedef struct _dwg_CamSymUnitWithLabel
{
  Dwg_CamSymUnit base;
  BITCODE_T label;
} Dwg_CamSymUnitWithLabel;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_40
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_40;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_50
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_50;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_60
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_60;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_b0
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_b0;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_100
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_100;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_110
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_110;

typedef struct _dwg_AcMgCamSymResultsDataImpl_units_118
{
  Dwg_CamSymUnitWithLabel unit;
} Dwg_AcMgCamSymResultsDataImpl_units_118;

/* AcMgCamSymResultsDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymResultsDataImpl
{
  BITCODE_B unknown_8;
  BITCODE_BS data_version;
  Dwg_CamSymUnitWithLabel unknown_10;
  BITCODE_B unknown_38;
  Dwg_AcMgCamSymResultsDataImpl_units_40 *units_40;
  BITCODE_B unknown_48;
  Dwg_AcMgCamSymResultsDataImpl_units_50 *units_50;
  BITCODE_B unknown_58;
  Dwg_AcMgCamSymResultsDataImpl_units_60 *units_60;
  BITCODE_3BD unknown_68;
  BITCODE_3BD unknown_80;
  BITCODE_3BD unknown_98;
  Dwg_AcMgCamSymResultsDataImpl_units_b0 *units_b0;
  BITCODE_3BD unknown_b8;
  BITCODE_3BD unknown_d0;
  BITCODE_3BD unknown_e8;
  Dwg_AcMgCamSymResultsDataImpl_units_100 *units_100;
  BITCODE_B unknown_108;
  Dwg_AcMgCamSymResultsDataImpl_units_110 *units_110;
  Dwg_AcMgCamSymResultsDataImpl_units_118 *units_118;
} Dwg_AcMgCamSymResultsDataImpl;

/* AcMgCamSymSwingFolDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymSwingFolDataImpl
{
  Dwg_AcMgCamSymFolDataImpl base;
  BITCODE_BS swing_version;
  BITCODE_BS unknown_2fc;
  Dwg_AcMgCamSymVectorImpl unknown_300;
  Dwg_CamSymUnit unknown_318;
} Dwg_AcMgCamSymSwingFolDataImpl;

/* AcMgCamSymTransFolDataImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcMgCamSymTransFolDataImpl
{
  Dwg_AcMgCamSymFolDataImpl base;
  BITCODE_BS trans_version;
  Dwg_CamSymUnit unknown_300;
  Dwg_CamSymUnit unknown_320;
  Dwg_CamSymUnit unknown_340;
  Dwg_CamSymUnit unknown_360;
  BITCODE_B unknown_380;
  Dwg_CamSymUnit unknown_388;
  Dwg_CamSymUnit unknown_3a8;
  BITCODE_BS unknown_3c8;
} Dwg_AcMgCamSymTransFolDataImpl;

/* AcRfAssociativity (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfAssociativity
{
  BITCODE_RC unknown_0;
  BITCODE_RC unknown_1;
  BITCODE_RC unknown_2;
  BITCODE_RC unknown_3;
} Dwg_AcRfAssociativity;

/* AcRfAttGeneralMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfAttGeneralMgrImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValSet geom_group_mgrs;
  Dwg_DbRefAcMeValSet obj_group_mgrs;
} Dwg_AcRfAttGeneralMgrImpl;

/* AttrAttach (TM_AcMeOE.tx) */
typedef struct _dwg_AttrAttach
{
  Dwg_DbRef ref;
  Dwg_AcRfAssociativity associativity;
} Dwg_AttrAttach;

typedef struct _dwg_AttrAttachAcMeValArray_attachs
{
  Dwg_AttrAttach attach;
} Dwg_AttrAttachAcMeValArray_attachs;

/* AttrAttachAcMeValArray (TM_AcMeOE.tx) */
typedef struct _dwg_AttrAttachAcMeValArray
{
  BITCODE_BL num_attachs;
  BITCODE_BL phys_length;
  BITCODE_BL grow_length;
  Dwg_AttrAttachAcMeValArray_attachs *attachs;
} Dwg_AttrAttachAcMeValArray;

/* AcRfAttGrpManagerImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfAttGrpManagerImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_AttrAttachAcMeValArray attachs;
} Dwg_AcRfAttGrpManagerImpl;

/* AmdtReactor (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtReactor
{
  Dwg_DbRef object_ref;
  Dwg_DbRefAcMeValList attached;
} Dwg_AmdtReactor;

/* AcRfReactor (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfReactor
{
  Dwg_AmdtReactor base;
  Dwg_DbRef owner_ref;
  BITCODE_RC has_geom;
  Dwg_AcRfGeom geom;
  BITCODE_B active_notification;
  BITCODE_B changed_state;
  BITCODE_B deleted_state;
} Dwg_AcRfReactor;

/* AcRfFilterReactor (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfFilterReactor
{
  Dwg_AcRfReactor base;
  Dwg_DbRef ref_70;
} Dwg_AcRfFilterReactor;

/* AcRfInsAdjusterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfInsAdjusterImpl
{
  Dwg_AcMeObjectImpl base;
  Dwg_DbRefAcMeValSet inserts;
  Dwg_DbRefAcMeValSet owners;
} Dwg_AcRfInsAdjusterImpl;

/* AcRfInsAdjusterMgr, ACRFINSADJUSTERMGR (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfInsAdjusterMgr
{
  Dwg_AcMeObjectImpl base;
} Dwg_AcRfInsAdjusterMgr;

/* AcRfInsReactor (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfInsReactor
{
  Dwg_AmdtReactor base;
  Dwg_DbRef owner_ref;
  BITCODE_B owner_erased;
  BITCODE_BL num_inserts;
} Dwg_AcRfInsReactor;

typedef struct _dwg_AcRfMCADAPIAttHolderImpl_atts
{
  BITCODE_RCd type;
  BITCODE_H id;
} Dwg_AcRfMCADAPIAttHolderImpl_atts;

/* AcRfMCADAPIAttHolderImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfMCADAPIAttHolderImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BL num_atts;
  Dwg_AcRfMCADAPIAttHolderImpl_atts *atts;
} Dwg_AcRfMCADAPIAttHolderImpl;

/* AcRfObjAttGroupMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfObjAttGroupMgrImpl
{
  Dwg_AcRfAttGrpManagerImpl base;
  Dwg_DbRef object_ref;
  Dwg_DbRefAcMeValSet refs_68;
} Dwg_AcRfObjAttGroupMgrImpl;

/* AcRfVportInsAdjusterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcRfVportInsAdjusterImpl
{
  Dwg_AcRfInsAdjusterImpl base;
  Dwg_DbRef viewport;
} Dwg_AcRfVportInsAdjusterImpl;

/* AcmCString (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCString
{
  BITCODE_T text;
  BITCODE_BS flags;
} Dwg_AcmCString;

/* AcmCColumnDefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCColumnDefImpl
{
  Dwg_AcmCString name;
  Dwg_AcmCString caption;
  BITCODE_BS type;
  BITCODE_BS caption_align;
  BITCODE_BS data_align;
  BITCODE_BS caption_align_2;
  BITCODE_BS data_align_2;
  BITCODE_BS index;
  BITCODE_BS precision;
  BITCODE_BS data_type;
  BITCODE_BD width;
  Dwg_AcmCString unknown_60;
  BITCODE_B is_visible;
  BITCODE_B is_summed;
  Dwg_AcmCString data;
  BITCODE_B is_locked;
  BITCODE_BS leading_zeros;
  Dwg_AcmCString display_prompt;
} Dwg_AcmCColumnDefImpl;

/* AcmCBalloonServiceNoBalloon (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCBalloonServiceNoBalloon
{
  BITCODE_BL num_column_list;
  BITCODE_BL *column_list;
  BITCODE_BD horiz_distance;
  BITCODE_BD vert_distance;
  Dwg_AcmCString pattern;
} Dwg_AcmCBalloonServiceNoBalloon;

/* AcmCBalloonServiceCircular2text (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCBalloonServiceCircular2text
{
  Dwg_AcmCBalloonServiceNoBalloon base;
  Dwg_AcmCString pattern2;
} Dwg_AcmCBalloonServiceCircular2text;

/* AcmCBalloonServiceBlock (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCBalloonServiceBlock
{
  Dwg_AcmCString name;
  BITCODE_RCd attach_type;
  BITCODE_BD horiz_distance;
  BITCODE_BD vert_distance;
} Dwg_AcmCBalloonServiceBlock;

/* AcmCBalloonStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCBalloonStdImpl
{
  BITCODE_BS arrow;
  BITCODE_BS default_balloon_type;
  BITCODE_BD text_height;
  BITCODE_CMC color;
  BITCODE_RCd attach_type;
  Dwg_AcmCBalloonServiceNoBalloon default_service;
  Dwg_AcmCBalloonServiceCircular2text default_service_2text;
  Dwg_AcmCBalloonServiceBlock default_service_block;
  Dwg_AcmCBalloonServiceNoBalloon service_circular;
  Dwg_AcmCBalloonServiceNoBalloon service_open;
  Dwg_AcmCBalloonServiceNoBalloon service_linear;
  Dwg_AcmCBalloonServiceCircular2text service_circular2text;
  Dwg_AcmCBalloonServiceNoBalloon service_polygon;
  Dwg_AcmCBalloonServiceNoBalloon service_zigzag;
  Dwg_AcmCBalloonServiceBlock service_block;
  BITCODE_B aux_using;
  BITCODE_BS aux_arrow;
  BITCODE_BD size_factor;
  BITCODE_CMC balloon_color;
  BITCODE_BD arrow_inset;
  BITCODE_B text_height_by_standard;
  BITCODE_B arrow_by_standard;
  BITCODE_B aux_arrow_by_standard;
  BITCODE_B color_by_standard;
  BITCODE_H unknown_88;
  BITCODE_BS unknown_90;
} Dwg_AcmCBalloonStdImpl;

typedef struct _dwg_AcmCPartListStdImpl_unknown_78s
{
  BITCODE_BD unknown_78;
} Dwg_AcmCPartListStdImpl_unknown_78s;

typedef struct _dwg_AcmCPartListStdImpl_unknown_98s
{
  BITCODE_BD unknown_98;
} Dwg_AcmCPartListStdImpl_unknown_98s;

/* AcmCPartListStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCPartListStdImpl
{
  BITCODE_BS attach_point;
  BITCODE_B is_heading_enabled;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BS multiple_row;
  BITCODE_CMC head_text_color;
  BITCODE_CMC frame_color;
  BITCODE_BD heading_gap;
  BITCODE_BD row_gap;
  Dwg_AcmCPartListStdImpl_unknown_78s *unknown_78s;
  Dwg_AcmCPartListStdImpl_unknown_98s *unknown_98s;
  BITCODE_BD head_text_height;
  BITCODE_B title;
  Dwg_AcmCString unknown_c8;
  BITCODE_BL text_control_head;
  BITCODE_BL text_control_data;
  BITCODE_BL num_unknown_e8;
  BITCODE_BL *unknown_e8;
  BITCODE_T unknown_f0;
  BITCODE_BS unknown_f0_flags;
  BITCODE_B filter_empty;
  BITCODE_B is_dsk;
  BITCODE_B has_unknown_f0; /* unknown_f0 is not empty */
  BITCODE_BL num_blocks_ids;
  BITCODE_H *blocks_ids;
  BITCODE_H unknown_118;
  BITCODE_B is_grip_frame_enabled;
  BITCODE_BD data_text_height;
  BITCODE_H text_style_id_130;
  BITCODE_H text_style_id_138;
  BITCODE_CMC data_text_color;
  BITCODE_CMC unknown_160;
  BITCODE_CMC column_line_color;
  BITCODE_B is_bold_vertical_line;
  BITCODE_B is_column_split_enable;
  BITCODE_BL column_split_wrap;
  BITCODE_BL column_split_style;
  BITCODE_BL column_split_rows;
  BITCODE_BL column_split_sections;
  BITCODE_B text_style_by_standard_1b4;
  BITCODE_B text_style_by_standard_1b5;
  BITCODE_B head_text_height_by_standard;
  BITCODE_B data_text_height_by_standard;
  BITCODE_B head_text_color_by_standard;
  BITCODE_B data_text_color_by_standard;
  BITCODE_B attach_point_by_standard;
  BITCODE_H unknown_1c0;
  BITCODE_BS unknown_1c8;
  BITCODE_H unknown_1d0;
  BITCODE_BS unknown_1d8;
  BITCODE_H unknown_1e0;
  BITCODE_BS unknown_1e8;
  BITCODE_B is_column_split_wrap_around_title;
} Dwg_AcmCPartListStdImpl;

typedef struct _dwg_AcmBOMStdImpl_columns
{
  Dwg_AcmCColumnDefImpl column;
} Dwg_AcmBOMStdImpl_columns;

typedef struct _dwg_AcmBOMStdImpl_unknown_150s
{
  Dwg_AcmCString unknown_150;
} Dwg_AcmBOMStdImpl_unknown_150s;

/* AcmBOMStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BL num_columns;
  Dwg_AcmBOMStdImpl_columns *columns;
  BITCODE_BS unknown_a0;
  Dwg_AcmCBalloonStdImpl balloon_std;
  BITCODE_BL prn_line_1;
  BITCODE_BL prn_line_2;
  BITCODE_BL prn_line_3;
  BITCODE_BL prn_line_4;
  BITCODE_BL prn_line_5;
  BITCODE_BS prn_page_prop_c4;
  BITCODE_BS prn_is_header_used;
  BITCODE_T prn_page_text;
  BITCODE_BS prn_height_1;
  BITCODE_BS prn_height_2;
  BITCODE_BS prn_height_3;
  BITCODE_T prn_title_font;
  BITCODE_BS prn_title_font_size;
  BITCODE_BS prn_title_font_bold;
  BITCODE_BS prn_title_font_italic;
  BITCODE_T prn_heading_font;
  BITCODE_BS prn_heading_font_size;
  BITCODE_BS prn_heading_font_bold;
  BITCODE_BS prn_heading_font_italic;
  BITCODE_T prn_item_font;
  BITCODE_BS prn_item_font_size;
  BITCODE_BS prn_item_font_bold;
  BITCODE_BS prn_item_font_italic;
  BITCODE_BS prn_page_prop_106;
  BITCODE_BS prn_margin_1;
  BITCODE_BS prn_margin_2;
  BITCODE_BS prn_margin_3;
  BITCODE_BS prn_margin_4;
  Dwg_AcmCPartListStdImpl part_list_std;
  Dwg_AcmCString item_number_start;
  BITCODE_BS item_number_step;
  Dwg_AcmCString current_bom_name;
  BITCODE_BL num_unknown_150;
  Dwg_AcmBOMStdImpl_unknown_150s *unknown_150s;
  BITCODE_BS default_bom_view_type;
  Dwg_AcmCString default_bom_view_name;
  BITCODE_B default_bom_view_flag;
  BITCODE_BL num_prop_cols;
  BITCODE_BL *prop_cols;
} Dwg_AcmBOMStdImpl;

/* AcmBOMStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdANSIImpl
{
  Dwg_AcmBOMStdImpl base;
} Dwg_AcmBOMStdANSIImpl;

/* AcmBOMStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdBSIImpl
{
  Dwg_AcmBOMStdImpl base;
} Dwg_AcmBOMStdBSIImpl;

/* AcmBOMStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdISOImpl
{
  Dwg_AcmBOMStdImpl base;
} Dwg_AcmBOMStdISOImpl;

/* AcmBOMStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdCSNImpl
{
  Dwg_AcmBOMStdISOImpl base;
} Dwg_AcmBOMStdCSNImpl;

/* AcmBOMStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdDINImpl
{
  Dwg_AcmBOMStdImpl base;
} Dwg_AcmBOMStdDINImpl;

/* AcmBOMStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdGBImpl
{
  Dwg_AcmBOMStdISOImpl base;
} Dwg_AcmBOMStdGBImpl;

typedef struct _dwg_AcmCPartListStdGOSTImpl_unknown_218s
{
  Dwg_AcmCString unknown_218;
} Dwg_AcmCPartListStdGOSTImpl_unknown_218s;

/* AcmCPartListStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCPartListStdGOSTImpl
{
  Dwg_AcmCPartListStdImpl base;
  BITCODE_B is_auto_sort;
  BITCODE_B is_export_skip_part_enable;
  BITCODE_B unknown_202;
  BITCODE_B unknown_203;
  BITCODE_B unknown_204;
  BITCODE_BL layout_start_from;
  BITCODE_BL layout_increase_by;
  BITCODE_BL layout_skip_category_lines;
  BITCODE_BL export_skip_category_lines;
  Dwg_AcmCPartListStdGOSTImpl_unknown_218s *unknown_218s;
} Dwg_AcmCPartListStdGOSTImpl;

typedef struct _dwg_AcmBOMStdGOSTImpl_columns
{
  Dwg_AcmCColumnDefImpl column;
} Dwg_AcmBOMStdGOSTImpl_columns;

typedef struct _dwg_AcmBOMStdGOSTImpl_unknown_150s
{
  Dwg_AcmCString unknown_150;
} Dwg_AcmBOMStdGOSTImpl_unknown_150s;

/* AcmBOMStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdGOSTImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BL num_columns;
  Dwg_AcmBOMStdGOSTImpl_columns *columns;
  BITCODE_BS unknown_a0;
  Dwg_AcmCBalloonStdImpl balloon_std;
  BITCODE_BL prn_line_1;
  BITCODE_BL prn_line_2;
  BITCODE_BL prn_line_3;
  BITCODE_BL prn_line_4;
  BITCODE_BL prn_line_5;
  BITCODE_BS prn_page_prop_c4;
  BITCODE_BS prn_is_header_used;
  BITCODE_T prn_page_text;
  BITCODE_BS prn_height_1;
  BITCODE_BS prn_height_2;
  BITCODE_BS prn_height_3;
  BITCODE_T prn_title_font;
  BITCODE_BS prn_title_font_size;
  BITCODE_BS prn_title_font_bold;
  BITCODE_BS prn_title_font_italic;
  BITCODE_T prn_heading_font;
  BITCODE_BS prn_heading_font_size;
  BITCODE_BS prn_heading_font_bold;
  BITCODE_BS prn_heading_font_italic;
  BITCODE_T prn_item_font;
  BITCODE_BS prn_item_font_size;
  BITCODE_BS prn_item_font_bold;
  BITCODE_BS prn_item_font_italic;
  BITCODE_BS prn_page_prop_106;
  BITCODE_BS prn_margin_1;
  BITCODE_BS prn_margin_2;
  BITCODE_BS prn_margin_3;
  BITCODE_BS prn_margin_4;
  Dwg_AcmCPartListStdGOSTImpl part_list_std;
  Dwg_AcmCString item_number_start;
  BITCODE_BS item_number_step;
  Dwg_AcmCString current_bom_name;
  BITCODE_BL num_unknown_150;
  Dwg_AcmBOMStdGOSTImpl_unknown_150s *unknown_150s;
  BITCODE_BS default_bom_view_type;
  Dwg_AcmCString default_bom_view_name;
  BITCODE_B default_bom_view_flag;
  BITCODE_BL num_prop_cols;
  BITCODE_BL *prop_cols;
} Dwg_AcmBOMStdGOSTImpl;

/* AcmBOMStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBOMStdJISImpl
{
  Dwg_AcmBOMStdImpl base;
} Dwg_AcmBOMStdJISImpl;

typedef struct _dwg_AcmCBalloonImp_ids
{
  BITCODE_H id;
} Dwg_AcmCBalloonImp_ids;

/* AcmCBalloonImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCBalloonImp
{
  BITCODE_3BD unknown_38;
  BITCODE_BL type;
  BITCODE_BL collection_type;
  BITCODE_BS num_ids;
  Dwg_AcmCBalloonImp_ids *ids;
  BITCODE_H user_type_id;
  BITCODE_RCd attach_type;
  BITCODE_B ignore_horizontal_swap;
  BITCODE_BD arrow_inset;
  BITCODE_3BD unknown_78;
  BITCODE_B is_orphaned;
  Dwg_DbRef comp_view;
} Dwg_AcmCBalloonImp;

/* AcmBalloonImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBalloonImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCBalloonImp balloon;
} Dwg_AcmBalloonImpl;

typedef struct _dwg_OdDbDictionary_items
{
  BITCODE_T text;
  BITCODE_H itemhandle;
} Dwg_OdDbDictionary_items;

/* OdDbDictionary (AecBase.tx) */
typedef struct _dwg_OdDbDictionary
{
  BITCODE_BL numitems;
  BITCODE_BS cloning;
  BITCODE_RC is_hardowner;
  Dwg_OdDbDictionary_items *items;
} Dwg_OdDbDictionary;

typedef struct _dwg_AcmBomImpl_rows
{
  BITCODE_H row;
} Dwg_AcmBomImpl_rows;

typedef struct _dwg_AcmBomImpl_assoc_sheet_ids
{
  BITCODE_H id;
} Dwg_AcmBomImpl_assoc_sheet_ids;

/* AcmBomImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBomImpl
{
  BITCODE_BL class_version;
  Dwg_AcmCString name;
  BITCODE_B calc_num_item;
  BITCODE_BS num_rows;
  Dwg_AcmBomImpl_rows *rows;
  BITCODE_H data_entry_id;
  BITCODE_H block_ref_id;
  BITCODE_BS num_sheet_ids;
  Dwg_AcmBomImpl_assoc_sheet_ids *assoc_sheet_ids;
  BITCODE_B is_expanded_bom;
  Dwg_AcmCString struct_separator;
  BITCODE_B use_assembly_path;
  BITCODE_B visible;
  Dwg_AcmCString item_number_start;
  BITCODE_BS item_number_step;
  BITCODE_B add_to_browser;
  BITCODE_B single_acm_part_bom;
} Dwg_AcmBomImpl;

/* AcmBom, ACMBOM (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBom
{
  Dwg_OdDbDictionary base;
  Dwg_AcmBomImpl impl;
} Dwg_AcmBom;

typedef struct _dwg_AcmBomRowImpl_AcmCBalloonAssocItem_ids
{
  BITCODE_H id;
} Dwg_AcmBomRowImpl_AcmCBalloonAssocItem_ids;

/* AcmBomRowImpl_AcmCBalloonAssocItem (AecBase.tx) */
typedef struct _dwg_AcmBomRowImpl_AcmCBalloonAssocItem
{
  Dwg_DbRef ref;
  BITCODE_BL num_ids;
  Dwg_AcmBomRowImpl_AcmCBalloonAssocItem_ids *ids;
} Dwg_AcmBomRowImpl_AcmCBalloonAssocItem;

typedef struct _dwg_AcmBomRowImpl_AcmCPartAssocItem_ids
{
  BITCODE_H id;
} Dwg_AcmBomRowImpl_AcmCPartAssocItem_ids;

typedef struct _dwg_AcmBomRowImpl_AcmCPartAssocItem_balloons
{
  Dwg_AcmBomRowImpl_AcmCBalloonAssocItem balloon;
} Dwg_AcmBomRowImpl_AcmCPartAssocItem_balloons;

/* AcmBomRowImpl_AcmCPartAssocItem (AecBase.tx) */
typedef struct _dwg_AcmBomRowImpl_AcmCPartAssocItem
{
  BITCODE_B unknown_0;
  Dwg_DbRefAcMeValArray refs;
  BITCODE_BL num_ids;
  Dwg_AcmBomRowImpl_AcmCPartAssocItem_ids *ids;
  BITCODE_BL num_balloons;
  Dwg_AcmBomRowImpl_AcmCPartAssocItem_balloons *balloons;
} Dwg_AcmBomRowImpl_AcmCPartAssocItem;

typedef struct _dwg_AcmBomRowImpl_parts
{
  Dwg_AcmBomRowImpl_AcmCPartAssocItem part;
} Dwg_AcmBomRowImpl_parts;

typedef struct _dwg_AcmBomRowImpl_all_balloons
{
  BITCODE_H id_50;
} Dwg_AcmBomRowImpl_all_balloons;

typedef struct _dwg_AcmBomRowImpl_all_balloons_with_mirrors
{
  BITCODE_H id_58;
} Dwg_AcmBomRowImpl_all_balloons_with_mirrors;

typedef struct _dwg_AcmBomRowImpl_struct_rows
{
  BITCODE_H id_48;
} Dwg_AcmBomRowImpl_struct_rows;

typedef struct _dwg_AcmBomRowImpl_nm_rows
{
  BITCODE_H id_68;
} Dwg_AcmBomRowImpl_nm_rows;

typedef struct _dwg_AcmBomRowImpl_nm_owner_rows
{
  BITCODE_H id_90;
} Dwg_AcmBomRowImpl_nm_owner_rows;

/* AcmBomRowImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBomRowImpl
{
  BITCODE_BL class_version;
  BITCODE_BL rank;
  Dwg_AcmCString name;
  BITCODE_BL no_item;
  BITCODE_H data_entry_id;
  BITCODE_B calc_num_item;
  BITCODE_B is_expanded;
  BITCODE_BL num_parts;
  Dwg_AcmBomRowImpl_parts *parts;
  BITCODE_BS num_balloons;
  Dwg_AcmBomRowImpl_all_balloons *all_balloons;
  BITCODE_BS num_unknown_58;
  Dwg_AcmBomRowImpl_all_balloons_with_mirrors *all_balloons_with_mirrors;
  BITCODE_BS num_struct_rows;
  Dwg_AcmBomRowImpl_struct_rows *struct_rows;
  BITCODE_B is_hidden;
  BITCODE_B is_phantomed;
  BITCODE_BS num_nm_rows;
  Dwg_AcmBomRowImpl_nm_rows *nm_rows;
  Dwg_DbRef unknown_70;
  BITCODE_BS num_nm_owner_rows;
  Dwg_AcmBomRowImpl_nm_owner_rows *nm_owner_rows;
  BITCODE_H predator;
} Dwg_AcmBomRowImpl;

typedef struct _dwg_AcmBomRowStructImpl_unknown_d0
{
  BITCODE_H id_d0;
} Dwg_AcmBomRowStructImpl_unknown_d0;

/* AcmBomRowStructImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmBomRowStructImpl
{
  Dwg_AcmBomRowImpl base;
  Dwg_DbRef unknown_b0;
  BITCODE_BS num_unknown_d0;
  Dwg_AcmBomRowStructImpl_unknown_d0 *unknown_d0;
} Dwg_AcmBomRowStructImpl;

typedef struct _dwg_AcmCBtrPathArray_paths
{
  Dwg_DbRefAcMeValArray path;
} Dwg_AcmCBtrPathArray_paths;

/* AcmCBtrPathArray (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCBtrPathArray
{
  BITCODE_BL num_paths;
  Dwg_AcmCBtrPathArray_paths *paths;
} Dwg_AcmCBtrPathArray;

typedef struct _dwg_AcmCBtrPathArray_Old_ids
{
  BITCODE_H id;
} Dwg_AcmCBtrPathArray_Old_ids;

/* AcmCBtrPathArray_Old (AecBase.tx) */
typedef struct _dwg_AcmCBtrPathArray_Old
{
  BITCODE_BL num_ids;
  Dwg_AcmCBtrPathArray_Old_ids *ids;
} Dwg_AcmCBtrPathArray_Old;

typedef struct _dwg_AcmCFCFImp_segments
{
  BITCODE_3BD segment_start;
  BITCODE_3BD segment_end;
} Dwg_AcmCFCFImp_segments;

/* AcmCFCFImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCFCFImp
{
  BITCODE_3BD unknown_38;
  BITCODE_B all_around;
  BITCODE_BS var_e;
  BITCODE_BS var_f;
  BITCODE_T var_1b;
  BITCODE_T var_1a;
  BITCODE_T var_14;
  BITCODE_T var_15;
  BITCODE_T var_16;
  BITCODE_T var_17;
  BITCODE_T var_18;
  BITCODE_T var_19;
  BITCODE_T var_1c;
  BITCODE_T var_1d;
  BITCODE_BS var_4b;
  BITCODE_T var_4d;
  BITCODE_T var_4e;
  BITCODE_T var_4f;
  BITCODE_T var_4c;
  BITCODE_T var_10;
  BITCODE_T var_11;
  BITCODE_T var_12;
  BITCODE_T var_13;
  BITCODE_BL num_segments;
  Dwg_AcmCFCFImp_segments *segments;
} Dwg_AcmCFCFImp;

/* AcmCIdImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCIdImp
{
  BITCODE_3BD unknown_38;
  BITCODE_BS type_id;
  BITCODE_T var_1e;
  BITCODE_T var_5f;
  BITCODE_T var_60;
} Dwg_AcmCIdImp;

/* AcmCPartListImp_PartListImpStruct (AecBase.tx) */
typedef struct _dwg_AcmCPartListImp_PartListImpStruct
{
  Dwg_AcmCString unknown_8;
  Dwg_AcmCString unknown_20;
  Dwg_AcmCString unknown_38;
} Dwg_AcmCPartListImp_PartListImpStruct;

typedef struct _dwg_AcmPartListGroupObjectImpl_unknown_18
{
  BITCODE_H id_18;
} Dwg_AcmPartListGroupObjectImpl_unknown_18;

typedef struct _dwg_AcmPartListGroupObjectImpl_group_ids
{
  BITCODE_H id_20;
} Dwg_AcmPartListGroupObjectImpl_group_ids;

/* AcmPartListGroupObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmPartListGroupObjectImpl
{
  BITCODE_B is_grouped;
  BITCODE_B grouping_applied;
  BITCODE_BL num_unknown_10;
  BITCODE_BL *unknown_10;
  BITCODE_BL num_unknown_18;
  Dwg_AcmPartListGroupObjectImpl_unknown_18 *unknown_18;
  BITCODE_BL num_group_ids;
  Dwg_AcmPartListGroupObjectImpl_group_ids *group_ids;
} Dwg_AcmPartListGroupObjectImpl;

typedef struct _dwg_AcmCPartListImp_custom_block_ids
{
  BITCODE_H id_c8;
} Dwg_AcmCPartListImp_custom_block_ids;

typedef struct _dwg_AcmCPartListImp_filter_ids
{
  BITCODE_H id_e8;
} Dwg_AcmCPartListImp_filter_ids;

typedef struct _dwg_AcmCPartListImp_unknown_f8
{
  BITCODE_H id_f8;
} Dwg_AcmCPartListImp_unknown_f8;

typedef struct _dwg_AcmCPartListImp_columns
{
  BITCODE_BS column_unknown_0;
  BITCODE_BD column_unknown_8;
} Dwg_AcmCPartListImp_columns;

typedef struct _dwg_AcmCPartListImp_unknown_128
{
  Dwg_AcmCPartListImp_PartListImpStruct struct_128;
} Dwg_AcmCPartListImp_unknown_128;

/* AcmCPartListImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCPartListImp
{
  BITCODE_B is_reactored;
  BITCODE_3BD unknown_38;
  BITCODE_BS attach_point;
  BITCODE_B is_heading_enabled;
  BITCODE_BD width;
  BITCODE_BD height;
  BITCODE_BL title;
  Dwg_AcmCString title_text;
  BITCODE_BL multiple_row;
  BITCODE_BL unknown_94;
  BITCODE_BL unknown_98;
  BITCODE_H bom_id;
  BITCODE_T unknown_a8_text;
  BITCODE_BS unknown_a8_flags;
  BITCODE_B has_unknown_a8_text; /* unknown_a8_text is not empty */
  BITCODE_B filter_empty;
  BITCODE_BL num_custom_block_ids;
  Dwg_AcmCPartListImp_custom_block_ids *custom_block_ids;
  Dwg_AcmCString dsk_name;
  BITCODE_BL num_filter_ids;
  Dwg_AcmCPartListImp_filter_ids *filter_ids;
  BITCODE_BL pos_or_sum;
  BITCODE_BL num_unknown_f8;
  Dwg_AcmCPartListImp_unknown_f8 *unknown_f8;
  BITCODE_B should_redraw;
  BITCODE_BL num_columns;
  Dwg_AcmCPartListImp_columns *columns;
  BITCODE_B include_expanded_items;
  BITCODE_H unknown_118;
  BITCODE_B is_grip_frame_enabled;
  BITCODE_B is_formula_bar_enabled;
  BITCODE_B is_result_bar_enabled;
  BITCODE_BL num_unknown_128;
  Dwg_AcmCPartListImp_unknown_128 *unknown_128;
  BITCODE_B is_grid_lines_enabled;
  Dwg_AcmPartListGroupObjectImpl group;
  Dwg_DbRef comp_view;
  BITCODE_B column_split_enable;
  BITCODE_BL column_split_wrap;
  BITCODE_BL column_split_style;
  BITCODE_BL column_split_rows;
  BITCODE_BL column_split_sections;
  BITCODE_BL version_activated;
  BITCODE_B column_split_wrap_around_title;
  BITCODE_H title_id;
  BITCODE_BD title_height;
} Dwg_AcmCPartListImp;

/* AcmCSubJointImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCSubJointImp
{
  BITCODE_3BD unknown_38;
  BITCODE_BD unknown_50;
  BITCODE_T var_5d;
  BITCODE_T var_5e;
  BITCODE_BS unknown_58;
  BITCODE_BS unknown_5c;
  BITCODE_BS unknown_5e;
  BITCODE_B unknown_60;
} Dwg_AcmCSubJointImp;

/* AcmCWeldImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCWeldImpl
{
  BITCODE_BS type;
  BITCODE_BS var_2c;
  BITCODE_B var_2a;
  BITCODE_T var_28;
  BITCODE_T var_1f;
  BITCODE_T var_29;
  BITCODE_T var_2b;
  BITCODE_T var_21;
  BITCODE_T var_23;
  BITCODE_T var_20;
  BITCODE_T var_24;
  BITCODE_T var_25;
  BITCODE_T var_27;
  BITCODE_T var_26;
  BITCODE_T var_22;
  BITCODE_B iso_symbol;
  BITCODE_BS var_58;
  BITCODE_BS var_59;
  BITCODE_B full;
  BITCODE_T var_52;
  BITCODE_T var_53;
  BITCODE_T var_54;
  BITCODE_T var_56;
  BITCODE_T var_57;
  BITCODE_BS var_61;
  BITCODE_B var_62;
  BITCODE_T var_63;
  BITCODE_T var_64;
  BITCODE_T var_65;
  BITCODE_T var_66;
  BITCODE_T var_67;
  BITCODE_T var_68;
  BITCODE_T var_69;
  BITCODE_T var_6a;
  BITCODE_T var_6f;
  BITCODE_T var_70;
} Dwg_AcmCWeldImpl;

typedef struct _dwg_AcmCSubWeldingImp_welds
{
  BITCODE_B has_weld;
  Dwg_AcmCWeldImpl weld;
} Dwg_AcmCSubWeldingImp_welds;

/* AcmCSubWeldingImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCSubWeldingImp
{
  BITCODE_B new_symbol_rev;
  BITCODE_3BD unknown_38;
  BITCODE_BS area_desc_type;
  BITCODE_B field_weld;
  BITCODE_BS identification_line;
  BITCODE_BS association_type;
  BITCODE_B closed_tail;
  Dwg_AcmCSubWeldingImp_welds *welds;
  BITCODE_T var_2d;
  BITCODE_T var_50;
  BITCODE_T var_51;
  BITCODE_T var_55;
} Dwg_AcmCSubWeldingImp;

typedef struct _dwg_AcmCSurfTextImp_unknown_60
{
  BITCODE_H id_60;
} Dwg_AcmCSurfTextImp_unknown_60;

typedef struct _dwg_AcmCSurfTextImp_symbols
{
  BITCODE_H id_68;
} Dwg_AcmCSurfTextImp_symbols;

/* AcmCSurfTextImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCSurfTextImp
{
  BITCODE_3BD unknown_38;
  BITCODE_RCd sub_type;
  BITCODE_B all_around;
  BITCODE_B is_majority;
  BITCODE_B forced_tail;
  BITCODE_T var_4;
  BITCODE_T var_d;
  BITCODE_T var_7;
  BITCODE_T var_5;
  BITCODE_T var_a;
  BITCODE_T var_9;
  BITCODE_T var_8;
  BITCODE_T var_2;
  BITCODE_T var_3;
  BITCODE_T var_0;
  BITCODE_T var_1;
  BITCODE_T var_b;
  BITCODE_T var_6;
  BITCODE_T var_c;
  BITCODE_BS unknown_5e;
  BITCODE_BS auto_adjustment;
  BITCODE_RCd lay_from_curve;
  BITCODE_BS num_unknown_60;
  Dwg_AcmCSurfTextImp_unknown_60 *unknown_60;
  BITCODE_BS num_symbols;
  Dwg_AcmCSurfTextImp_symbols *symbols;
  BITCODE_T var_45;
  BITCODE_T var_46;
  BITCODE_T var_47;
  BITCODE_T var_4a;
} Dwg_AcmCSurfTextImp;

typedef struct _dwg_AcmCSurfaceExtensionLine_points
{
  BITCODE_3BD point;
} Dwg_AcmCSurfaceExtensionLine_points;

/* AcmCSurfaceExtensionLine (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCSurfaceExtensionLine
{
  BITCODE_BS num_points;
  BITCODE_BD offset;
  BITCODE_BD over_shot;
  Dwg_AcmCSurfaceExtensionLine_points *points;
} Dwg_AcmCSurfaceExtensionLine;

/* AcmCTaperImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTaperImp
{
  BITCODE_3BD unknown_38;
  BITCODE_T var_3e;
  BITCODE_T var_3f;
  BITCODE_B var_40;
  BITCODE_T var_41;
  BITCODE_B sym_above_curve;
  BITCODE_BD sub_sym_angle;
  BITCODE_BD dim_x;
} Dwg_AcmCTaperImp;

/* AcmCTargetImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTargetImp
{
  BITCODE_3BD unknown_38;
} Dwg_AcmCTargetImp;

/* AcmCTargetBalloonImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTargetBalloonImp
{
  Dwg_AcmCTargetImp base;
  BITCODE_T var_2f;
  BITCODE_T var_30;
  BITCODE_BL unknown_60;
  BITCODE_BL orientation;
  BITCODE_RCd unknown_68;
} Dwg_AcmCTargetBalloonImp;

/* AcmCTargetCircularAreaImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTargetCircularAreaImp
{
  Dwg_AcmCTargetImp base;
  BITCODE_BD radius;
} Dwg_AcmCTargetCircularAreaImp;

/* AcmCTargetLineImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTargetLineImp
{
  Dwg_AcmCTargetImp base;
  BITCODE_3BD unknown_60;
  BITCODE_B draw_line;
  BITCODE_BD factor;
} Dwg_AcmCTargetLineImp;

/* AcmCTargetPointImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTargetPointImp
{
  Dwg_AcmCTargetImp base;
  BITCODE_B draw_point;
} Dwg_AcmCTargetPointImp;

/* AcmCTargetRectangularAreaImp (TM_AcMeOE.tx) */
typedef struct _dwg_AcmCTargetRectangularAreaImp
{
  Dwg_AcmCTargetImp base;
  BITCODE_BD angle;
  BITCODE_BD x_size;
  BITCODE_BD y_size;
} Dwg_AcmCTargetRectangularAreaImp;

typedef struct _dwg_AcmDataDictionaryImpl_entries
{
  BITCODE_H entry;
} Dwg_AcmDataDictionaryImpl_entries;

typedef struct _dwg_AcmDataDictionaryImpl_old_paths
{
  Dwg_AcmCBtrPathArray_Old old_path;
} Dwg_AcmDataDictionaryImpl_old_paths;

/* AcmDataDictionaryImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDataDictionaryImpl
{
  BITCODE_BL magic;
  BITCODE_BL class_version;
  BITCODE_BL max_index;
  BITCODE_BL num_entries;
  Dwg_AcmDataDictionaryImpl_entries *entries;
  Dwg_DbRefAcMeValSet entry_set;
  BITCODE_BL num_old_paths;
  Dwg_AcmDataDictionaryImpl_old_paths *old_paths;
  Dwg_AcmCBtrPathArray paths;
} Dwg_AcmDataDictionaryImpl;

/* AcmDataDictionary, ACMDATADICTIONARY (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDataDictionary
{
  Dwg_OdDbDictionary base;
  Dwg_AcmDataDictionaryImpl impl;
} Dwg_AcmDataDictionary;

/* AcmDataEntryImpl_AcmCAttribute (AecBase.tx) */
typedef struct _dwg_AcmDataEntryImpl_AcmCAttribute
{
  Dwg_AcmCString name;
  Dwg_AcmCString value;
  Dwg_AcmCString unknown_30;
} Dwg_AcmDataEntryImpl_AcmCAttribute;

typedef struct _dwg_AcmDataEntryImpl_attributes
{
  Dwg_AcmDataEntryImpl_AcmCAttribute attribute;
} Dwg_AcmDataEntryImpl_attributes;

typedef struct _dwg_AcmDataEntryImpl_assocs
{
  BITCODE_3BD assoc_vector;
  BITCODE_H assoc_id;
} Dwg_AcmDataEntryImpl_assocs;

typedef struct _dwg_AcmDataEntryImpl_row_ids
{
  BITCODE_H id_28;
} Dwg_AcmDataEntryImpl_row_ids;

typedef struct _dwg_AcmDataEntryImpl_part_references
{
  BITCODE_H id_30;
} Dwg_AcmDataEntryImpl_part_references;

typedef struct _dwg_AcmDataEntryImpl_standard_part_attributes
{
  Dwg_AcmDataEntryImpl_AcmCAttribute attribute;
} Dwg_AcmDataEntryImpl_standard_part_attributes;

/* AcmDataEntryImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDataEntryImpl
{
  BITCODE_BL unknown_c;
  BITCODE_BL class_version;
  BITCODE_BL index;
  BITCODE_BL num_attributes;
  Dwg_AcmDataEntryImpl_attributes *attributes;
  BITCODE_BL num_assocs;
  Dwg_AcmDataEntryImpl_assocs *assocs;
  BITCODE_BL num_row_ids;
  Dwg_AcmDataEntryImpl_row_ids *row_ids;
  BITCODE_BL num_part_references;
  Dwg_AcmDataEntryImpl_part_references *part_references;
  BITCODE_BL num_unknown_38;
  BITCODE_BL *unknown_38;
  BITCODE_BL external_index;
  BITCODE_B external_flag;
  BITCODE_B is_dependant;
  BITCODE_H dependant_data_entry;
  BITCODE_B is_hidden;
  BITCODE_B exclude_from_part_list;
  BITCODE_BL num_standard_part_attributes;
  Dwg_AcmDataEntryImpl_standard_part_attributes *standard_part_attributes;
} Dwg_AcmDataEntryImpl;

/* AcmDataEntryBlockImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDataEntryBlockImpl
{
  Dwg_AcmDataEntryImpl base;
  BITCODE_BS block_version;
  BITCODE_BL unknown_68;
  Dwg_DbRef block;
  Dwg_AcmCString name;
  BITCODE_B is_name_locked;
} Dwg_AcmDataEntryBlockImpl;

/* AcmDataEntryPartImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDataEntryPartImpl
{
  Dwg_AcmDataEntryImpl base;
  BITCODE_BS part_version;
  Dwg_DbRef part;
} Dwg_AcmDataEntryPartImpl;

typedef struct _dwg_AcmSymbolImpl_ExtensionLines_lines
{
  Dwg_AcmCSurfaceExtensionLine line;
} Dwg_AcmSymbolImpl_ExtensionLines_lines;

/* AcmSymbolImpl_ExtensionLines (AecBase.tx) */
typedef struct _dwg_AcmSymbolImpl_ExtensionLines
{
  BITCODE_BS num_lines;
  Dwg_AcmSymbolImpl_ExtensionLines_lines *lines;
} Dwg_AcmSymbolImpl_ExtensionLines;

/* AcmIdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCIdImp id;
  Dwg_AcmSymbolImpl_ExtensionLines extension_lines;
  BITCODE_B far_side_status;
  BITCODE_B has_sil_leader;
  Dwg_AcmCLeaderGeneral sil_leader;
} Dwg_AcmIdImpl;

/* AcmDatumIdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumIdImpl
{
  Dwg_AcmIdImpl base;
} Dwg_AcmDatumIdImpl;

/* AcmDatumId, ACMDATUMID (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumId
{
  Dwg_AcmDatumIdImpl impl;
} Dwg_AcmDatumId;

/* AcmDatumStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_B draw_leader_arrow;
  BITCODE_BD hatch_angle;
  BITCODE_BD hatch_dist;
  BITCODE_BD unknown_e0;
  BITCODE_BD unknown_e8;
  BITCODE_BD point_size;
  BITCODE_CMC point_color;
  BITCODE_H border_line_id;
  BITCODE_H hidden_leader_line_id;
  BITCODE_B use_border_ltype_for_line_term;
} Dwg_AcmDatumStdImpl;

/* AcmDatumStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdANSIImpl
{
  Dwg_AcmDatumStdImpl base;
} Dwg_AcmDatumStdANSIImpl;

/* AcmDatumStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdBSIImpl
{
  Dwg_AcmDatumStdImpl base;
} Dwg_AcmDatumStdBSIImpl;

/* AcmDatumStdBSI2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdBSI2013Impl
{
  Dwg_AcmDatumStdBSIImpl base;
} Dwg_AcmDatumStdBSI2013Impl;

/* AcmDatumStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdISOImpl
{
  Dwg_AcmDatumStdImpl base;
} Dwg_AcmDatumStdISOImpl;

/* AcmDatumStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdCSNImpl
{
  Dwg_AcmDatumStdISOImpl base;
} Dwg_AcmDatumStdCSNImpl;

/* AcmDatumStdCSN2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdCSN2013Impl
{
  Dwg_AcmDatumStdCSNImpl base;
} Dwg_AcmDatumStdCSN2013Impl;

/* AcmDatumStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdDINImpl
{
  Dwg_AcmDatumStdISOImpl base;
} Dwg_AcmDatumStdDINImpl;

/* AcmDatumStdDIN2008Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdDIN2008Impl
{
  Dwg_AcmDatumStdDINImpl base;
} Dwg_AcmDatumStdDIN2008Impl;

/* AcmDatumStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdGBImpl
{
  Dwg_AcmDatumStdISOImpl base;
} Dwg_AcmDatumStdGBImpl;

/* AcmDatumStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdGOSTImpl
{
  Dwg_AcmDatumStdISOImpl base;
} Dwg_AcmDatumStdGOSTImpl;

/* AcmDatumStdISO2012Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdISO2012Impl
{
  Dwg_AcmDatumStdISOImpl base;
} Dwg_AcmDatumStdISO2012Impl;

/* AcmDatumStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumStdJISImpl
{
  Dwg_AcmDatumStdISOImpl base;
} Dwg_AcmDatumStdJISImpl;

/* AcmDatumTargetImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDatumTargetImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCTargetBalloonImp balloon;
  BITCODE_BL target_type;
  Dwg_AcmCTargetPointImp target_point;
  Dwg_AcmCTargetLineImp target_line;
  Dwg_AcmCTargetCircularAreaImp target_circular_area;
  Dwg_AcmCTargetRectangularAreaImp target_rectangular_area;
  BITCODE_B is_hidden;
} Dwg_AcmDatumTargetImpl;

/* AcmDimBreakPersReactorImpl_ThreePointStruct (AecBase.tx) */
typedef struct _dwg_AcmDimBreakPersReactorImpl_ThreePointStruct
{
  BITCODE_3BD unknown_0;
  BITCODE_3BD unknown_18;
  BITCODE_3BD unknown_30;
} Dwg_AcmDimBreakPersReactorImpl_ThreePointStruct;

typedef struct _dwg_AcmDimBreakPersReactorImpl_breaks
{
  Dwg_AcmDimBreakPersReactorImpl_ThreePointStruct brk;
} Dwg_AcmDimBreakPersReactorImpl_breaks;

/* AcmDimBreakPersReactorImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmDimBreakPersReactorImpl
{
  BITCODE_BS unknown_0;
  BITCODE_BS unknown_2;
  BITCODE_BL num_breaks;
  Dwg_AcmDimBreakPersReactorImpl_breaks *breaks;
  BITCODE_BL num_points;
  BITCODE_3BD *points;
  BITCODE_3BD unknown_18;
  BITCODE_BL num_ids;
  BITCODE_H *ids;
} Dwg_AcmDimBreakPersReactorImpl;

/* AcmFCFImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_RCd has_fcf;
  Dwg_AcmCFCFImp fcf;
  Dwg_AcmSymbolImpl_ExtensionLines extension_lines;
  BITCODE_B has_sil_leader;
  Dwg_AcmCLeaderGeneral sil_leader;
} Dwg_AcmFCFImpl;

/* AcmFCF, ACMFCFRAME (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCF
{
  Dwg_AcmFCFImpl impl;
} Dwg_AcmFCF;

/* AcmFCFStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_H gdt_style_id;
  BITCODE_BL num_unknown_a0;
  BITCODE_BL *unknown_a0;
  BITCODE_BL num_offered_aux_symbols;
  BITCODE_BL *offered_aux_symbols;
  BITCODE_B separate_projected;
  BITCODE_B separate_datum_id;
  BITCODE_B merge_symbol;
  BITCODE_B merge_tolerance;
  BITCODE_B merge_datum;
  BITCODE_B end_padding;
  BITCODE_BD frame_gap;
  BITCODE_BD surf_ind_leader_arw_scale;
  BITCODE_B surf_ind_leader_arw_scale_by_standard;
  BITCODE_BL surf_ind_leader_arw_type;
  BITCODE_B surf_ind_leader_arw_type_by_standard;
  BITCODE_B leader_pos;
} Dwg_AcmFCFStdImpl;

/* AcmFCFStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdANSIImpl
{
  Dwg_AcmFCFStdImpl base;
} Dwg_AcmFCFStdANSIImpl;

/* AcmFCFStdANSI82Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdANSI82Impl
{
  Dwg_AcmFCFStdANSIImpl base;
} Dwg_AcmFCFStdANSI82Impl;

/* AcmFCFStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdBSIImpl
{
  Dwg_AcmFCFStdImpl base;
} Dwg_AcmFCFStdBSIImpl;

/* AcmFCFStdBSI2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdBSI2013Impl
{
  Dwg_AcmFCFStdBSIImpl base;
} Dwg_AcmFCFStdBSI2013Impl;

/* AcmFCFStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdISOImpl
{
  Dwg_AcmFCFStdImpl base;
} Dwg_AcmFCFStdISOImpl;

/* AcmFCFStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdCSNImpl
{
  Dwg_AcmFCFStdISOImpl base;
} Dwg_AcmFCFStdCSNImpl;

/* AcmFCFStdCSN2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdCSN2013Impl
{
  Dwg_AcmFCFStdCSNImpl base;
} Dwg_AcmFCFStdCSN2013Impl;

/* AcmFCFStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdDINImpl
{
  Dwg_AcmFCFStdImpl base;
} Dwg_AcmFCFStdDINImpl;

/* AcmFCFStdDIN2008Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdDIN2008Impl
{
  Dwg_AcmFCFStdDINImpl base;
} Dwg_AcmFCFStdDIN2008Impl;

/* AcmFCFStdISO2004Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdISO2004Impl
{
  Dwg_AcmFCFStdISOImpl base;
} Dwg_AcmFCFStdISO2004Impl;

/* AcmFCFStdGB2008Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdGB2008Impl
{
  Dwg_AcmFCFStdISO2004Impl base;
} Dwg_AcmFCFStdGB2008Impl;

/* AcmFCFStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdGBImpl
{
  Dwg_AcmFCFStdISOImpl base;
} Dwg_AcmFCFStdGBImpl;

/* AcmFCFStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdGOSTImpl
{
  Dwg_AcmFCFStdImpl base;
} Dwg_AcmFCFStdGOSTImpl;

/* AcmFCFStdISO2012Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdISO2012Impl
{
  Dwg_AcmFCFStdISO2004Impl base;
} Dwg_AcmFCFStdISO2012Impl;

/* AcmFCFStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdJISImpl
{
  Dwg_AcmFCFStdImpl base;
} Dwg_AcmFCFStdJISImpl;

/* AcmFCFStdJIS98Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFCFStdJIS98Impl
{
  Dwg_AcmFCFStdJISImpl base;
} Dwg_AcmFCFStdJIS98Impl;

/* AcmFeatIdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmFeatIdImpl
{
  Dwg_AcmIdImpl base;
} Dwg_AcmFeatIdImpl;

/* AcmIdStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BS surf_ind_leader_arw_type;
  BITCODE_B surf_ind_leader_arw_type_by_standard;
  BITCODE_BD surf_ind_leader_arw_scale;
  BITCODE_B surf_ind_leader_arw_scale_by_standard;
  BITCODE_H far_side_line_type_id;
} Dwg_AcmIdStdImpl;

/* AcmIdStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdANSIImpl
{
  Dwg_AcmIdStdImpl base;
} Dwg_AcmIdStdANSIImpl;

/* AcmIdStdANSI82Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdANSI82Impl
{
  Dwg_AcmIdStdANSIImpl base;
} Dwg_AcmIdStdANSI82Impl;

/* AcmIdStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdBSIImpl
{
  Dwg_AcmIdStdImpl base;
} Dwg_AcmIdStdBSIImpl;

/* AcmIdStdBSI2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdBSI2013Impl
{
  Dwg_AcmIdStdBSIImpl base;
} Dwg_AcmIdStdBSI2013Impl;

/* AcmIdStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdISOImpl
{
  Dwg_AcmIdStdImpl base;
} Dwg_AcmIdStdISOImpl;

/* AcmIdStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdCSNImpl
{
  Dwg_AcmIdStdISOImpl base;
} Dwg_AcmIdStdCSNImpl;

/* AcmIdStdCSN2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdCSN2013Impl
{
  Dwg_AcmIdStdCSNImpl base;
} Dwg_AcmIdStdCSN2013Impl;

/* AcmIdStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdDINImpl
{
  Dwg_AcmIdStdISOImpl base;
} Dwg_AcmIdStdDINImpl;

/* AcmIdStdDIN2008Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdDIN2008Impl
{
  Dwg_AcmIdStdDINImpl base;
} Dwg_AcmIdStdDIN2008Impl;

/* AcmIdStdDIN2012Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdDIN2012Impl
{
  Dwg_AcmIdStdDIN2008Impl base;
} Dwg_AcmIdStdDIN2012Impl;

/* AcmIdStdISO2004Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdISO2004Impl
{
  Dwg_AcmIdStdISOImpl base;
} Dwg_AcmIdStdISO2004Impl;

/* AcmIdStdGB2008Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdGB2008Impl
{
  Dwg_AcmIdStdISO2004Impl base;
} Dwg_AcmIdStdGB2008Impl;

/* AcmIdStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdGBImpl
{
  Dwg_AcmIdStdISOImpl base;
} Dwg_AcmIdStdGBImpl;

/* AcmIdStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdGOSTImpl
{
  Dwg_AcmIdStdImpl base;
} Dwg_AcmIdStdGOSTImpl;

/* AcmIdStdISO2012Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdISO2012Impl
{
  Dwg_AcmIdStdISO2004Impl base;
} Dwg_AcmIdStdISO2012Impl;

/* AcmIdStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdJISImpl
{
  Dwg_AcmIdStdImpl base;
} Dwg_AcmIdStdJISImpl;

/* AcmIdStdJIS1998Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmIdStdJIS1998Impl
{
  Dwg_AcmIdStdJISImpl base;
} Dwg_AcmIdStdJIS1998Impl;

/* AcmJointImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmJointImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCSubJointImp joint;
} Dwg_AcmJointImpl;

/* AcmJointStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmJointStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BL num_unknown_98;
  BITCODE_BL *unknown_98;
} Dwg_AcmJointStdImpl;

/* AcmJointStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmJointStdGOSTImpl
{
  Dwg_AcmJointStdImpl base;
} Dwg_AcmJointStdGOSTImpl;

/* AcmMarkStampStdImpl_Requirement (AecBase.tx) */
typedef struct _dwg_AcmMarkStampStdImpl_Requirement
{
  BITCODE_T unknown_0;
  BITCODE_T unknown_8;
  BITCODE_B unknown_10;
} Dwg_AcmMarkStampStdImpl_Requirement;

typedef struct _dwg_AcmMarkStampStdImpl_unknown_98s
{
  Dwg_AcmMarkStampStdImpl_Requirement unknown_98;
} Dwg_AcmMarkStampStdImpl_unknown_98s;

typedef struct _dwg_AcmMarkStampStdImpl_unknown_a0s
{
  Dwg_AcmMarkStampStdImpl_Requirement unknown_a0;
} Dwg_AcmMarkStampStdImpl_unknown_a0s;

typedef struct _dwg_AcmMarkStampStdImpl_unknown_a8s
{
  Dwg_AcmMarkStampStdImpl_Requirement unknown_a8;
} Dwg_AcmMarkStampStdImpl_unknown_a8s;

typedef struct _dwg_AcmMarkStampStdImpl_unknown_b0s
{
  Dwg_AcmMarkStampStdImpl_Requirement unknown_b0;
} Dwg_AcmMarkStampStdImpl_unknown_b0s;

/* AcmMarkStampStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmMarkStampStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BL num_unknown_98s;
  Dwg_AcmMarkStampStdImpl_unknown_98s *unknown_98s;
  BITCODE_BL num_unknown_a0s;
  Dwg_AcmMarkStampStdImpl_unknown_a0s *unknown_a0s;
  BITCODE_BL num_unknown_a8s;
  Dwg_AcmMarkStampStdImpl_unknown_a8s *unknown_a8s;
  BITCODE_BL num_unknown_b0s;
  Dwg_AcmMarkStampStdImpl_unknown_b0s *unknown_b0s;
} Dwg_AcmMarkStampStdImpl;

/* AcmMarkStampStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmMarkStampStdGOSTImpl
{
  Dwg_AcmMarkStampStdImpl base;
} Dwg_AcmMarkStampStdGOSTImpl;

/* AcmPPTemplateMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmPPTemplateMgrImpl
{
  BITCODE_BL mgr_version;
  BITCODE_BL num_templates;
  BITCODE_H *templates;
} Dwg_AcmPPTemplateMgrImpl;

/* AcmPPViewDataFilerImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmPPViewDataFilerImpl
{
  BITCODE_BS filer_version;
  BITCODE_BS view_version;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_BL view_data;
  BITCODE_BL unknown_14;
  BITCODE_BL unknown_18;
  BITCODE_TF guid;
  BITCODE_BL unknown_2c;
} Dwg_AcmPPViewDataFilerImpl;

typedef struct _dwg_AcmParamPropMgrImpl_properties
{
  BITCODE_H unknown_0;
  BITCODE_T name;
  BITCODE_H unknown_10;
} Dwg_AcmParamPropMgrImpl_properties;

/* AcmParamPropMgrImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmParamPropMgrImpl
{
  BITCODE_BL num_properties;
  Dwg_AcmParamPropMgrImpl_properties *properties;
} Dwg_AcmParamPropMgrImpl;

/* AcmPartListImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmPartListImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCPartListImp part_list;
} Dwg_AcmPartListImpl;

/* AcmPartRefImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmPartRefImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_H data_entry_id;
  BITCODE_B unknown_d0;
  BITCODE_H unknown_e0;
} Dwg_AcmPartRefImpl;

typedef struct _dwg_AcmStandardImpl_AcmStandardElement_ids
{
  BITCODE_H id;
} Dwg_AcmStandardImpl_AcmStandardElement_ids;

/* AcmStandardImpl_AcmStandardElement (AecBase.tx) */
typedef struct _dwg_AcmStandardImpl_AcmStandardElement
{
  Dwg_AcmCString name;
  BITCODE_BS num_ids;
  Dwg_AcmStandardImpl_AcmStandardElement_ids *ids;
} Dwg_AcmStandardImpl_AcmStandardElement;

typedef struct _dwg_AcmStandardImpl_elements
{
  Dwg_AcmStandardImpl_AcmStandardElement element;
} Dwg_AcmStandardImpl_elements;

/* AcmStandardImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardImpl
{
  BITCODE_BS class_version;
  BITCODE_BD arw_scale;
  BITCODE_CMC leader_color;
  Dwg_AcmCString name;
  BITCODE_BD scale;
  Dwg_AcmCString separator;
  BITCODE_CMC symbol_color;
  BITCODE_CMC text_color;
  BITCODE_BD text_height;
  BITCODE_H text_style_id;
  BITCODE_B is_metric;
  BITCODE_BL ref_count;
  BITCODE_BL arrow_type;
  BITCODE_BS num_elements;
  Dwg_AcmStandardImpl_elements *elements;
  BITCODE_BL projection_type;
  BITCODE_BL list_insert_point;
  BITCODE_H dim_style_id;
  BITCODE_BL dim_style_mode;
  BITCODE_H arrow_block;
  BITCODE_H symbol_lt;
  BITCODE_BS symbol_lw;
  BITCODE_H leader_lt;
  BITCODE_BS leader_lw;
} Dwg_AcmStandardImpl;

/* AcmStandardANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardANSIImpl
{
  Dwg_AcmStandardImpl base;
} Dwg_AcmStandardANSIImpl;

/* AcmStandardBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardBSIImpl
{
  Dwg_AcmStandardImpl base;
} Dwg_AcmStandardBSIImpl;

/* AcmStandardISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardISOImpl
{
  Dwg_AcmStandardImpl base;
} Dwg_AcmStandardISOImpl;

/* AcmStandardCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardCSNImpl
{
  Dwg_AcmStandardISOImpl base;
} Dwg_AcmStandardCSNImpl;

/* AcmStandardDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardDINImpl
{
  Dwg_AcmStandardImpl base;
} Dwg_AcmStandardDINImpl;

/* AcmStandardGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardGBImpl
{
  Dwg_AcmStandardISOImpl base;
} Dwg_AcmStandardGBImpl;

/* AcmStandardGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardGOSTImpl
{
  Dwg_AcmStandardImpl base;
} Dwg_AcmStandardGOSTImpl;

/* AcmStandardJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmStandardJISImpl
{
  Dwg_AcmStandardImpl base;
} Dwg_AcmStandardJISImpl;

/* AcmSurfTextStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_B all_around_allowed;
  BITCODE_B force_tail;
  BITCODE_B fit_circle;
  BITCODE_BL num_lay_symbols;
  BITCODE_BL *lay_symbols;
  BITCODE_B majority_allowed;
  BITCODE_B production_multiline;
  BITCODE_B full_list;
  BITCODE_BL num_unknown_b0;
  BITCODE_BL *unknown_b0;
  BITCODE_BL num_unknown_b8;
  BITCODE_T *unknown_b8;
  BITCODE_BL num_unknown_c0;
  BITCODE_T *unknown_c0;
  BITCODE_BL num_unknown_c8;
  BITCODE_T *unknown_c8;
  BITCODE_BL num_unknown_d0;
  BITCODE_T *unknown_d0;
  BITCODE_BL num_unknown_d8;
  BITCODE_T *unknown_d8;
  BITCODE_BL num_unknown_e0;
  BITCODE_T *unknown_e0;
  BITCODE_BL num_unknown_e8;
  BITCODE_T *unknown_e8;
  BITCODE_BL num_unknown_f0;
  BITCODE_T *unknown_f0;
  BITCODE_BL num_unknown_f8;
  BITCODE_T *unknown_f8;
  BITCODE_BL num_unknown_100;
  BITCODE_T *unknown_100;
  BITCODE_BD surf_ind_leader_arw_scale;
  BITCODE_B surf_ind_leader_arw_scale_by_standard;
  BITCODE_BL surf_ind_leader_arw_type;
  BITCODE_B surf_ind_leader_arw_type_by_standard;
} Dwg_AcmSurfTextStdImpl;

/* AcmSurfTextStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdANSIImpl
{
  Dwg_AcmSurfTextStdImpl base;
} Dwg_AcmSurfTextStdANSIImpl;

/* AcmSurfTextStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdBSIImpl
{
  Dwg_AcmSurfTextStdImpl base;
} Dwg_AcmSurfTextStdBSIImpl;

/* AcmSurfTextStdBSI2002Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdBSI2002Impl
{
  Dwg_AcmSurfTextStdBSIImpl base;
} Dwg_AcmSurfTextStdBSI2002Impl;

/* AcmSurfTextStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdISOImpl
{
  Dwg_AcmSurfTextStdImpl base;
} Dwg_AcmSurfTextStdISOImpl;

/* AcmSurfTextStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdCSNImpl
{
  Dwg_AcmSurfTextStdISOImpl base;
} Dwg_AcmSurfTextStdCSNImpl;

/* AcmSurfTextStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdDINImpl
{
  Dwg_AcmSurfTextStdISOImpl base;
} Dwg_AcmSurfTextStdDINImpl;

/* AcmSurfTextStdDIN2002Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdDIN2002Impl
{
  Dwg_AcmSurfTextStdDINImpl base;
} Dwg_AcmSurfTextStdDIN2002Impl;

/* AcmSurfTextStdISO2002Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdISO2002Impl
{
  Dwg_AcmSurfTextStdISOImpl base;
} Dwg_AcmSurfTextStdISO2002Impl;

/* AcmSurfTextStdGB2006Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdGB2006Impl
{
  Dwg_AcmSurfTextStdISO2002Impl base;
} Dwg_AcmSurfTextStdGB2006Impl;

/* AcmSurfTextStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdGBImpl
{
  Dwg_AcmSurfTextStdISOImpl base;
} Dwg_AcmSurfTextStdGBImpl;

/* AcmSurfTextStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdGOSTImpl
{
  Dwg_AcmSurfTextStdImpl base;
} Dwg_AcmSurfTextStdGOSTImpl;

/* AcmSurfTextStdGOST2002Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdGOST2002Impl
{
  Dwg_AcmSurfTextStdGOSTImpl base;
} Dwg_AcmSurfTextStdGOST2002Impl;

/* AcmSurfTextStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdJISImpl
{
  Dwg_AcmSurfTextStdImpl base;
} Dwg_AcmSurfTextStdJISImpl;

/* AcmSurfTextStdJIS2003Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfTextStdJIS2003Impl
{
  Dwg_AcmSurfTextStdJISImpl base;
} Dwg_AcmSurfTextStdJIS2003Impl;

/* AcmSurfaceTextureImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmSurfaceTextureImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCSurfTextImp surface_texture;
  Dwg_AcmSymbolImpl_ExtensionLines extension_lines;
} Dwg_AcmSurfaceTextureImpl;

/* AcmTaperImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AcmCTaperImp taper;
} Dwg_AcmTaperImpl;

/* AcmTaperStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BL num_offered_symbols;
  BITCODE_BL *offered_symbols;
  BITCODE_BS dimension_type;
  BITCODE_BS ratio_format;
  BITCODE_T unknown_a8;
} Dwg_AcmTaperStdImpl;

/* AcmTaperStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdANSIImpl
{
  Dwg_AcmTaperStdImpl base;
} Dwg_AcmTaperStdANSIImpl;

/* AcmTaperStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdISOImpl
{
  Dwg_AcmTaperStdImpl base;
} Dwg_AcmTaperStdISOImpl;

/* AcmTaperStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdBSIImpl
{
  Dwg_AcmTaperStdISOImpl base;
} Dwg_AcmTaperStdBSIImpl;

/* AcmTaperStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdCSNImpl
{
  Dwg_AcmTaperStdISOImpl base;
} Dwg_AcmTaperStdCSNImpl;

/* AcmTaperStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdDINImpl
{
  Dwg_AcmTaperStdImpl base;
} Dwg_AcmTaperStdDINImpl;

/* AcmTaperStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdGBImpl
{
  Dwg_AcmTaperStdISOImpl base;
} Dwg_AcmTaperStdGBImpl;

/* AcmTaperStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdGOSTImpl
{
  Dwg_AcmTaperStdISOImpl base;
} Dwg_AcmTaperStdGOSTImpl;

/* AcmTaperStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmTaperStdJISImpl
{
  Dwg_AcmTaperStdImpl base;
} Dwg_AcmTaperStdJISImpl;

typedef struct _dwg_AcmWeldingImpl_sub_weldings
{
  Dwg_AcmCSubWeldingImp sub_welding;
} Dwg_AcmWeldingImpl_sub_weldings;

/* AcmWeldingImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_RCd orientation;
  BITCODE_RCd text_align;
  BITCODE_RCd num_sub_weldings;
  Dwg_AcmWeldingImpl_sub_weldings *sub_weldings;
} Dwg_AcmWeldingImpl;

/* AcmWeldingStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_B allowed_ident_line;
  BITCODE_BD unknown_a8;
  BITCODE_H ident_ltype_id;
  BITCODE_BD ident_line_gap;
  BITCODE_BD symbol_gap;
  BITCODE_B allowed_closed_tail;
  BITCODE_BL num_unknown_d0;
  BITCODE_BL *unknown_d0;
  BITCODE_B allowed_iso_symbols;
  BITCODE_BD scale_factor;
  BITCODE_BD process_gap;
  BITCODE_H gdt_style_id;
  BITCODE_T dist_palette_pos;
  BITCODE_T secondary_dist_palette_pos;
} Dwg_AcmWeldingStdImpl;

/* AcmWeldingStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdANSIImpl
{
  Dwg_AcmWeldingStdImpl base;
} Dwg_AcmWeldingStdANSIImpl;

/* AcmWeldingStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdISOImpl
{
  Dwg_AcmWeldingStdImpl base;
} Dwg_AcmWeldingStdISOImpl;

/* AcmWeldingStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdBSIImpl
{
  Dwg_AcmWeldingStdISOImpl base;
} Dwg_AcmWeldingStdBSIImpl;

/* AcmWeldingStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdCSNImpl
{
  Dwg_AcmWeldingStdISOImpl base;
} Dwg_AcmWeldingStdCSNImpl;

/* AcmWeldingStdISO2013Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdISO2013Impl
{
  Dwg_AcmWeldingStdISOImpl base;
} Dwg_AcmWeldingStdISO2013Impl;

/* AcmWeldingStdDIN2014Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdDIN2014Impl
{
  Dwg_AcmWeldingStdISO2013Impl base;
} Dwg_AcmWeldingStdDIN2014Impl;

/* AcmWeldingStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdDINImpl
{
  Dwg_AcmWeldingStdISOImpl base;
} Dwg_AcmWeldingStdDINImpl;

/* AcmWeldingStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdGBImpl
{
  Dwg_AcmWeldingStdISOImpl base;
} Dwg_AcmWeldingStdGBImpl;

/* AcmWeldingStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdGOSTImpl
{
  Dwg_AcmWeldingStdImpl base;
} Dwg_AcmWeldingStdGOSTImpl;

/* AcmWeldingStdISO2019Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdISO2019Impl
{
  Dwg_AcmWeldingStdISO2013Impl base;
} Dwg_AcmWeldingStdISO2019Impl;

/* AcmWeldingStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdJISImpl
{
  Dwg_AcmWeldingStdImpl base;
} Dwg_AcmWeldingStdJISImpl;

/* AcmWeldingStdJIS2016Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AcmWeldingStdJIS2016Impl
{
  Dwg_AcmWeldingStdJISImpl base;
} Dwg_AcmWeldingStdJIS2016Impl;

/* AmdtAcmWblockBomEntityImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAcmWblockBomEntityImpl
{
  BITCODE_BL id;
  BITCODE_BL id_high;
} Dwg_AmdtAcmWblockBomEntityImpl;

/* AmdtAnViewStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  Dwg_AcmCString label_pattern;
  BITCODE_BS label_position;
  BITCODE_H text_style_id;
  BITCODE_BD margin;
  BITCODE_B text_style_by_standard;
} Dwg_AmdtAnViewStdImpl;

/* AmdtAnViewStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdANSIImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdANSIImpl;

/* AmdtAnViewStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdBSIImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdBSIImpl;

/* AmdtAnViewStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdCSNImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdCSNImpl;

/* AmdtAnViewStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdDINImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdDINImpl;

/* AmdtAnViewStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdGBImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdGBImpl;

/* AmdtAnViewStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdISOImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdISOImpl;

/* AmdtAnViewStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnViewStdJISImpl
{
  Dwg_AmdtAnViewStdImpl base;
} Dwg_AmdtAnViewStdJISImpl;

/* AmdtCAnnotationLabelImp (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCAnnotationLabelImp
{
  BITCODE_T var_48;
  BITCODE_3BD unknown_70;
  Dwg_DbRef structure_view_2d;
} Dwg_AmdtCAnnotationLabelImp;

/* AmdtAnnotationLabelImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtAnnotationLabelImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AmdtCAnnotationLabelImp label;
} Dwg_AmdtAnnotationLabelImpl;

typedef struct _dwg_AmdtCEdgeImp_unknown_58
{
  BITCODE_H id_58;
} Dwg_AmdtCEdgeImp_unknown_58;

typedef struct _dwg_AmdtCEdgeImp_corr_symbols
{
  BITCODE_H id_60;
} Dwg_AmdtCEdgeImp_corr_symbols;

/* AmdtCEdgeImp (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCEdgeImp
{
  BITCODE_3BD origin;
  BITCODE_T variable_33;
  BITCODE_T variable_34;
  BITCODE_T variable_35;
  BITCODE_B is_majority;
  BITCODE_BS num_unknown_58;
  Dwg_AmdtCEdgeImp_unknown_58 *unknown_58;
  BITCODE_BS num_corr_symbols;
  Dwg_AmdtCEdgeImp_corr_symbols *corr_symbols;
  BITCODE_B is_all_around;
  BITCODE_B new_symbol_rev;
  BITCODE_B is_std_num;
  BITCODE_B is_undefined_size;
  BITCODE_B is_defined_direct;
  BITCODE_T undefined_direction;
} Dwg_AmdtCEdgeImp;

typedef struct _dwg_OdDbMText_Embedded_column_heights
{
  BITCODE_BD column_height;
} Dwg_OdDbMText_Embedded_column_heights;

/* OdDbMText_Embedded (AecBase.tx) */
typedef struct _dwg_OdDbMText_Embedded
{
  Dwg_OdDbEntity_Embedded entity;
  BITCODE_3BD ins_pt;
  BITCODE_3BD extrusion;
  BITCODE_3BD x_axis_dir;
  BITCODE_BD rect_width;
  BITCODE_BD rect_height;
  BITCODE_BD text_height;
  BITCODE_BS attachment;
  BITCODE_BS flow_dir;
  BITCODE_BD extents_height;
  BITCODE_BD extents_width;
  BITCODE_T text;
  BITCODE_H style;
  BITCODE_BS linespace_style;
  BITCODE_BD linespace_factor;
  BITCODE_B unknown_b0;
  BITCODE_BL bg_fill_flag;
  BITCODE_BD bg_fill_scale;
  BITCODE_CMC bg_fill_color;
  BITCODE_BL bg_fill_trans;
  BITCODE_B is_not_annotative;
  BITCODE_BS class_version;
  BITCODE_B default_flag;
  BITCODE_H appid;
  BITCODE_BL ignore_attachment;
  BITCODE_3BD embedded_x_axis_dir;
  BITCODE_3BD embedded_ins_pt;
  BITCODE_BD embedded_rect_width;
  BITCODE_BD embedded_rect_height;
  BITCODE_BD embedded_extents_width;
  BITCODE_BD embedded_extents_height;
  BITCODE_BS column_type;
  BITCODE_BL num_column_heights;
  BITCODE_BD column_width;
  BITCODE_BD gutter;
  BITCODE_B auto_height;
  BITCODE_B flow_reversed;
  Dwg_OdDbMText_Embedded_column_heights *column_heights;
} Dwg_OdDbMText_Embedded;

/* AmdtCNoteImp (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCNoteImp
{
  BITCODE_3BD origin;
  Dwg_OdDbMText_Embedded note_text;
  BITCODE_BL attach_point;
  BITCODE_BL num_template_type;
  BITCODE_BL *template_type;
  BITCODE_BL unknown_78;
  BITCODE_B unknown_7c;
  BITCODE_B is_template_driven;
  BITCODE_H note_template;
  Dwg_DbRef comp_def;
  BITCODE_BL text_align;
  BITCODE_BD unknown_b0;
  Dwg_DbRef structure_view_2d;
} Dwg_AmdtCNoteImp;

/* AmdtCenterLineStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BD center_mark_gap;
  BITCODE_BD center_mark_size;
  BITCODE_BD fixed_factor;
  BITCODE_BS overshoot_type;
  BITCODE_B parametric;
  BITCODE_BD proportional_factor;
  BITCODE_B is_special_center_mark;
  BITCODE_B scale_with_view;
  BITCODE_B overshoot_scale_not;
  BITCODE_B use_fixed_for_small_obj;
} Dwg_AmdtCenterLineStdImpl;

/* AmdtCenterLineStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdANSIImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdANSIImpl;

/* AmdtCenterLineStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdBSIImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdBSIImpl;

/* AmdtCenterLineStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdCSNImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdCSNImpl;

/* AmdtCenterLineStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdDINImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdDINImpl;

/* AmdtCenterLineStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdGBImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdGBImpl;

/* AmdtCenterLineStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdISOImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdISOImpl;

/* AmdtCenterLineStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtCenterLineStdJISImpl
{
  Dwg_AmdtCenterLineStdImpl base;
} Dwg_AmdtCenterLineStdJISImpl;

/* OdDbCircle_Embedded (AecBase.tx) */
typedef struct _dwg_OdDbCircle_Embedded
{
  Dwg_OdDbEntity_Embedded entity;
  BITCODE_3BD center;
  BITCODE_BD radius;
  BITCODE_B thickness_is_0;
  BITCODE_BD thickness;
  BITCODE_B extrusion_is_z;
  BITCODE_3BD extrusion;
} Dwg_OdDbCircle_Embedded;

typedef struct _dwg_AmdtDetailSymCImp_points
{
  BITCODE_3BD point;
} Dwg_AmdtDetailSymCImp_points;

/* AmdtDetailSymCImp (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymCImp
{
  BITCODE_3BD unknown_38;
  BITCODE_BD radius;
  BITCODE_3BD unknown_58;
  BITCODE_BD var_38;
  BITCODE_BD correction_scale_factor;
  BITCODE_BD base_view_scale;
  BITCODE_T var_36;
  BITCODE_T var_37;
  BITCODE_B var_39;
  BITCODE_B var_3a;
  BITCODE_B var_3b;
  BITCODE_H label_ent_id;
  BITCODE_H base_view_id;
  BITCODE_H detail_view_id;
  BITCODE_BS num_points;
  Dwg_AmdtDetailSymCImp_points *points;
  BITCODE_T source_class;
  BITCODE_B has_source_class; /* source_class is not empty */
  BITCODE_B source_class_is_AcDbCircle; /* source_class is "AcDbCircle" */
  Dwg_OdDbCircle_Embedded source_circle;
  BITCODE_B source_class_is_AcDbEllipse; /* source_class is "AcDbEllipse" */
  Dwg_OdDbEllipse_Embedded source_ellipse;
  BITCODE_H copy_label_ent_id;
  BITCODE_B is_spec_by_abs_scale;
  BITCODE_BS detail_space;
  BITCODE_B unknown_b4;
  BITCODE_B unknown_b5;
  BITCODE_H detail_view_style;
} Dwg_AmdtDetailSymCImp;

/* AmdtDetailSymImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AmdtDetailSymCImp detail;
} Dwg_AmdtDetailSymImpl;

/* AmdtDetailSymLabelImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymLabelImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_BS label_version;
  BITCODE_3BD unknown_d0;
  BITCODE_3BD unknown_e8;
  BITCODE_H symbol_ent_id;
  BITCODE_BL label_above;
} Dwg_AmdtDetailSymLabelImpl;

typedef struct _dwg_AmdtDetailSymStdLegacyImp_allowed_scales
{
  BITCODE_BD scale;
} Dwg_AmdtDetailSymStdLegacyImp_allowed_scales;

/* AmdtDetailSymStdLegacyImp (AecBase.tx) */
typedef struct _dwg_AmdtDetailSymStdLegacyImp
{
  BITCODE_B show_border;
  BITCODE_B show_connection_line;
  BITCODE_B show_annot_leader;
  BITCODE_B label_above;
  BITCODE_H boundary_line_id;
  BITCODE_H text_style_id;
  BITCODE_T label_pattern;
  BITCODE_BS num_allowed_scales;
  Dwg_AmdtDetailSymStdLegacyImp_allowed_scales *allowed_scales;
  BITCODE_B text_style_by_standard;
} Dwg_AmdtDetailSymStdLegacyImp;

/* AmdtDetailSymStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  Dwg_AmdtDetailSymStdLegacyImp legacy;
  BITCODE_H detail_view_style_id;
  BITCODE_BL by_standard_flags;
} Dwg_AmdtDetailSymStdImpl;

/* AmdtDetailSymStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdANSIImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdANSIImpl;

/* AmdtDetailSymStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdBSIImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdBSIImpl;

/* AmdtDetailSymStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdCSNImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdCSNImpl;

/* AmdtDetailSymStdCustomImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdCustomImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdCustomImpl;

/* AmdtDetailSymStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdDINImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdDINImpl;

/* AmdtDetailSymStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdGBImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdGBImpl;

/* AmdtDetailSymStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdGOSTImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdGOSTImpl;

/* AmdtDetailSymStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdISOImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdISOImpl;

/* AmdtDetailSymStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtDetailSymStdJISImpl
{
  Dwg_AmdtDetailSymStdImpl base;
} Dwg_AmdtDetailSymStdJISImpl;

/* AmdtEdgeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AmdtCEdgeImp edge;
} Dwg_AmdtEdgeImpl;

/* AmdtSymbolLibObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSymbolLibObjectImpl
{
  BITCODE_BS class_version;
  Dwg_AcmCString std_name;
  Dwg_AcmCString sym_std_class_name;
  Dwg_AcmCString entry_name;
} Dwg_AmdtSymbolLibObjectImpl;

/* AmdtEdgeLibObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeLibObjectImpl
{
  Dwg_AmdtSymbolLibObjectImpl base;
  Dwg_AmdtCEdgeImp symbol;
  BITCODE_B is_default;
} Dwg_AmdtEdgeLibObjectImpl;

/* AmdtSymbolLibraryImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSymbolLibraryImpl
{
  BITCODE_BS class_version;
} Dwg_AmdtSymbolLibraryImpl;

/* AmdtSymbolLibrary (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSymbolLibrary
{
  Dwg_OdDbDictionary base;
  Dwg_AmdtSymbolLibraryImpl impl;
} Dwg_AmdtSymbolLibrary;

/* AmdtEdgeLibrary, AMDTEDGELIBRARY (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeLibrary
{
  Dwg_AmdtSymbolLibrary base;
} Dwg_AmdtEdgeLibrary;

/* AmdtEdgeStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_B majority_allowed;
  BITCODE_B full_list;
  BITCODE_B all_around_allowed;
  BITCODE_B std_num_allowed;
} Dwg_AmdtEdgeStdImpl;

/* AmdtEdgeStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdISOImpl
{
  Dwg_AmdtEdgeStdImpl base;
} Dwg_AmdtEdgeStdISOImpl;

/* AmdtEdgeStdISO13715Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdISO13715Impl
{
  Dwg_AmdtEdgeStdISOImpl base;
} Dwg_AmdtEdgeStdISO13715Impl;

/* AmdtEdgeStdDIN13715Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdDIN13715Impl
{
  Dwg_AmdtEdgeStdISO13715Impl base;
} Dwg_AmdtEdgeStdDIN13715Impl;

/* AmdtEdgeStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdDINImpl
{
  Dwg_AmdtEdgeStdImpl base;
} Dwg_AmdtEdgeStdDINImpl;

/* AmdtEdgeStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdGBImpl
{
  Dwg_AmdtEdgeStdISO13715Impl base;
} Dwg_AmdtEdgeStdGBImpl;

/* AmdtEdgeStdGOST13715Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdGOST13715Impl
{
  Dwg_AmdtEdgeStdISO13715Impl base;
} Dwg_AmdtEdgeStdGOST13715Impl;

/* AmdtEdgeStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdGOSTImpl
{
  Dwg_AmdtEdgeStdImpl base;
} Dwg_AmdtEdgeStdGOSTImpl;

/* AmdtEdgeStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtEdgeStdJISImpl
{
  Dwg_AmdtEdgeStdISO13715Impl base;
} Dwg_AmdtEdgeStdJISImpl;

/* AmdtFCFLibObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtFCFLibObjectImpl
{
  Dwg_AmdtSymbolLibObjectImpl base;
  Dwg_AcmCFCFImp symbol;
  BITCODE_B is_default;
} Dwg_AmdtFCFLibObjectImpl;

/* AmdtFCFLibrary, AMDTFCFLIBRARY (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtFCFLibrary
{
  Dwg_AmdtSymbolLibrary base;
} Dwg_AmdtFCFLibrary;

typedef struct _dwg_AmdtFormulaUpdateDispatcherImpl_Group_ids
{
  BITCODE_H id;
} Dwg_AmdtFormulaUpdateDispatcherImpl_Group_ids;

/* AmdtFormulaUpdateDispatcherImpl_Group (AecBase.tx) */
typedef struct _dwg_AmdtFormulaUpdateDispatcherImpl_Group
{
  BITCODE_BL num_ids;
  Dwg_AmdtFormulaUpdateDispatcherImpl_Group_ids *ids;
} Dwg_AmdtFormulaUpdateDispatcherImpl_Group;

typedef struct _dwg_AmdtFormulaUpdateDispatcherImpl_groups
{
  BITCODE_H separator;
  Dwg_AmdtFormulaUpdateDispatcherImpl_Group group;
} Dwg_AmdtFormulaUpdateDispatcherImpl_groups;

/* AmdtFormulaUpdateDispatcherImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtFormulaUpdateDispatcherImpl
{
  Dwg_AcMeObjectImpl base;
  BITCODE_BS unknown_38;
  BITCODE_BL num_groups;
  BITCODE_H unknown_40;
  Dwg_AmdtFormulaUpdateDispatcherImpl_Group group;
  Dwg_AmdtFormulaUpdateDispatcherImpl_groups *groups;
} Dwg_AmdtFormulaUpdateDispatcherImpl;

/* AmdtInternalReactor, AMDTINTERNALREACTOR (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtInternalReactor
{
  BITCODE_T class_name;
  BITCODE_B class_name_is_AmdtReactor; /* class_name is "AmdtReactor" */
  Dwg_AmdtReactor reactor;
  BITCODE_B class_name_is_AcRfReactor; /* class_name is "AcRfReactor" */
  Dwg_AcRfReactor rf_reactor;
  BITCODE_B class_name_is_AcRfFilterReactor; /* class_name is "AcRfFilterReactor" */
  Dwg_AcRfFilterReactor filter_reactor;
  BITCODE_B class_name_is_AcRfInsReactor; /* class_name is "AcRfInsReactor" */
  Dwg_AcRfInsReactor ins_reactor;
  BITCODE_B class_name_is_AcRfVportReactor; /* class_name is "AcRfVportReactor" */
} Dwg_AmdtInternalReactor;

/* AmdtItemFilterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterImpl
{
  BITCODE_BS class_version;
  BITCODE_B is_on;
} Dwg_AmdtItemFilterImpl;

/* AmdtItemFilterBalloonedOnlyImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterBalloonedOnlyImpl
{
  Dwg_AmdtItemFilterImpl base;
} Dwg_AmdtItemFilterBalloonedOnlyImpl;

/* AmdtItemFilterCustomImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterCustomImpl
{
  Dwg_AmdtItemFilterImpl base;
  Dwg_AcmCString unknown_20;
  BITCODE_BL oper;
  Dwg_AcmCString unknown_40;
  BITCODE_BL unknown_58;
} Dwg_AmdtItemFilterCustomImpl;

/* AmdtItemFilterPartsImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterPartsImpl
{
  Dwg_AmdtItemFilterImpl base;
  BITCODE_BL num_parts;
  BITCODE_H *parts;
} Dwg_AmdtItemFilterPartsImpl;

/* AmdtItemFilterRangeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterRangeImpl
{
  Dwg_AmdtItemFilterImpl base;
} Dwg_AmdtItemFilterRangeImpl;

/* AmdtItemFilterSheetImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterSheetImpl
{
  Dwg_AmdtItemFilterPartsImpl base;
} Dwg_AmdtItemFilterSheetImpl;

/* AmdtItemFilterStdPartsImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterStdPartsImpl
{
  Dwg_AmdtItemFilterCustomImpl base;
} Dwg_AmdtItemFilterStdPartsImpl;

/* AmdtItemFilterViewImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtItemFilterViewImpl
{
  Dwg_AmdtItemFilterPartsImpl base;
} Dwg_AmdtItemFilterViewImpl;

/* AmdtJointLibObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtJointLibObjectImpl
{
  Dwg_AmdtSymbolLibObjectImpl base;
  Dwg_AcmCSubJointImp symbol;
  BITCODE_B is_default;
} Dwg_AmdtJointLibObjectImpl;

/* AmdtJointLibrary, AMDTJOINTLIBRARY (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtJointLibrary
{
  Dwg_AmdtSymbolLibrary base;
} Dwg_AmdtJointLibrary;

/* AmiAttributeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmiAttributeImpl
{
  BITCODE_B unused;
} Dwg_AmiAttributeImpl;

/* AmdtNamedAttributeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNamedAttributeImpl
{
  Dwg_AmiAttributeImpl base;
  Dwg_AcMeDBString name;
} Dwg_AmdtNamedAttributeImpl;

typedef struct _dwg_AmdtNoteImpl_sub_notes
{
  Dwg_AmdtCNoteImp sub_note;
} Dwg_AmdtNoteImpl_sub_notes;

/* AmdtNoteImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_BS num_sub_notes;
  Dwg_AmdtNoteImpl_sub_notes *sub_notes;
  BITCODE_B flip;
} Dwg_AmdtNoteImpl;

/* AmdtNoteTemplateType (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteTemplateType
{
  BITCODE_BL num_feat_types;
  BITCODE_BL *feat_types;
} Dwg_AmdtNoteTemplateType;

/* AmdtNoteStdImpl_NoteGroup (AecBase.tx) */
typedef struct _dwg_AmdtNoteStdImpl_NoteGroup
{
  Dwg_AcmCString name;
  Dwg_AcmCString value;
  BITCODE_B unknown_30;
  BITCODE_BL num_unknown_38;
  BITCODE_H *unknown_38;
  BITCODE_BL num_unknown_40;
  BITCODE_H *unknown_40;
  BITCODE_H unknown_48;
} Dwg_AmdtNoteStdImpl_NoteGroup;

typedef struct _dwg_AmdtNoteStdImpl_NoteCategory_groups
{
  Dwg_AmdtNoteStdImpl_NoteGroup group;
} Dwg_AmdtNoteStdImpl_NoteCategory_groups;

/* AmdtNoteStdImpl_NoteCategory (AecBase.tx) */
typedef struct _dwg_AmdtNoteStdImpl_NoteCategory
{
  Dwg_AmdtNoteTemplateType type;
  BITCODE_BL num_groups;
  Dwg_AmdtNoteStdImpl_NoteCategory_groups *groups;
  BITCODE_BL num_unknown_10;
  BITCODE_H *unknown_10;
} Dwg_AmdtNoteStdImpl_NoteCategory;

typedef struct _dwg_AmdtNoteStdImpl_categories
{
  Dwg_AmdtNoteStdImpl_NoteCategory category;
} Dwg_AmdtNoteStdImpl_categories;

/* AmdtNoteStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BL num_categories;
  Dwg_AmdtNoteStdImpl_categories *categories;
  BITCODE_B unknown_a0;
  BITCODE_BS unknown_b0;
  BITCODE_BS most_recent_attach_point;
  BITCODE_B landing;
  BITCODE_BS leader_attach_point;
} Dwg_AmdtNoteStdImpl;

/* AmdtNoteStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdANSIImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdANSIImpl;

/* AmdtNoteStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdBSIImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdBSIImpl;

/* AmdtNoteStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdCSNImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdCSNImpl;

/* AmdtNoteStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdDINImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdDINImpl;

/* AmdtNoteStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdGBImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdGBImpl;

/* AmdtNoteStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdGOSTImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdGOSTImpl;

/* AmdtNoteStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdISOImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdISOImpl;

/* AmdtNoteStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteStdJISImpl
{
  Dwg_AmdtNoteStdImpl base;
} Dwg_AmdtNoteStdJISImpl;

/* AmdtNoteTemplateDBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtNoteTemplateDBImpl
{
  BITCODE_BS class_version;
  BITCODE_BL num_unknown_8;
  BITCODE_H *unknown_8;
  BITCODE_RCd has_name;
  BITCODE_T name;
  BITCODE_RCd has_value;
  BITCODE_T value;
  BITCODE_B is_default;
} Dwg_AmdtNoteTemplateDBImpl;

/* AmdtPartListGroupItemImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtPartListGroupItemImpl
{
  BITCODE_BS class_version;
  BITCODE_BL num_rows;
  BITCODE_H *rows;
} Dwg_AmdtPartListGroupItemImpl;

typedef struct _dwg_AmdtSectionSymCImp_segment_points
{
  BITCODE_3BD segment_point;
} Dwg_AmdtSectionSymCImp_segment_points;

typedef struct _dwg_AmdtSectionSymCImp_segment_flags
{
  BITCODE_B segment_flag;
} Dwg_AmdtSectionSymCImp_segment_flags;

typedef struct _dwg_AmdtSectionSymCImp_segment_names
{
  BITCODE_T segment_name;
} Dwg_AmdtSectionSymCImp_segment_names;

typedef struct _dwg_AmdtSectionSymCImp_segment_annot_offsets
{
  BITCODE_3BD segment_annot_offset;
} Dwg_AmdtSectionSymCImp_segment_annot_offsets;

typedef struct _dwg_AmdtSectionSymCImp_segments_unknown_40
{
  BITCODE_3BD segment_unknown_40;
} Dwg_AmdtSectionSymCImp_segments_unknown_40;

typedef struct _dwg_AmdtSectionSymCImp_segment_types
{
  BITCODE_RCd segment_type;
} Dwg_AmdtSectionSymCImp_segment_types;

typedef struct _dwg_AmdtSectionSymCImp_segments_unknown_5c
{
  BITCODE_B segment_unknown_5c;
} Dwg_AmdtSectionSymCImp_segments_unknown_5c;

/* AmdtSectionSymCImp (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymCImp
{
  BITCODE_RCd line_visibility;
  BITCODE_3BD origin;
  BITCODE_3BD section_side;
  BITCODE_T variable_3c;
  Dwg_DbRef section_ent;
  BITCODE_H base_view;
  BITCODE_H section_view;
  BITCODE_B show_annot;
  BITCODE_B show_arrows;
  BITCODE_B show_plane_names;
  BITCODE_BS num_segments;
  Dwg_AmdtSectionSymCImp_segment_points *segment_points;
  BITCODE_BS num_segment_flags;
  Dwg_AmdtSectionSymCImp_segment_flags *segment_flags;
  BITCODE_BS num_segment_names;
  Dwg_AmdtSectionSymCImp_segment_names *segment_names;
  BITCODE_BS num_segment_annot_offsets;
  Dwg_AmdtSectionSymCImp_segment_annot_offsets *segment_annot_offsets;
  BITCODE_BS num_segment_unknown_40;
  Dwg_AmdtSectionSymCImp_segments_unknown_40 *segments_unknown_40;
  BITCODE_BS num_segment_types;
  Dwg_AmdtSectionSymCImp_segment_types *segment_types;
  BITCODE_BD arrow_line_length;
  BITCODE_BD arrow_line_offset;
  BITCODE_B is_half;
  BITCODE_BS num_segment_unknown_5c;
  Dwg_AmdtSectionSymCImp_segments_unknown_5c *segments_unknown_5c;
  BITCODE_H section_view_style;
  BITCODE_B arrow_to_line;
} Dwg_AmdtSectionSymCImp;

/* AmdtSectionSymImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymImpl
{
  Dwg_AcmSymbolImpl base;
  Dwg_AmdtSectionSymCImp section;
} Dwg_AmdtSectionSymImpl;

/* AmdtSectionSymLabelImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymLabelImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_BS class_version;
  BITCODE_3BD annot_offset;
  BITCODE_3BD origin;
  Dwg_DbRef section_sym;
} Dwg_AmdtSectionSymLabelImpl;

/* AmdtSectionSymStdLegacyImp (AecBase.tx) */
typedef struct _dwg_AmdtSectionSymStdLegacyImp
{
  BITCODE_RCd unknown_0;
  BITCODE_B show_view_label;
  BITCODE_B show_arrowheads;
  BITCODE_B unknown_6;
  BITCODE_H plane_line_type_id;
  BITCODE_H text_style_id;
  BITCODE_T label_pattern;
  BITCODE_BD end_line_length;
  BITCODE_B show_all_plane_lines;
  BITCODE_BS plane_line_weight;
  BITCODE_CMC bend_line_color;
  BITCODE_B unknown_50;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_B unknown_70;
  BITCODE_BS unknown_72;
} Dwg_AmdtSectionSymStdLegacyImp;

/* AmdtSectionSymStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  Dwg_AmdtSectionSymStdLegacyImp legacy;
  BITCODE_H section_view_style_id;
  BITCODE_BL by_standard_flags;
} Dwg_AmdtSectionSymStdImpl;

/* AmdtSectionSymStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdANSIImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdANSIImpl;

/* AmdtSectionSymStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdISOImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdISOImpl;

/* AmdtSectionSymStdISO2001Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdISO2001Impl
{
  Dwg_AmdtSectionSymStdISOImpl base;
} Dwg_AmdtSectionSymStdISO2001Impl;

/* AmdtSectionSymStdBSI2001Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdBSI2001Impl
{
  Dwg_AmdtSectionSymStdISO2001Impl base;
} Dwg_AmdtSectionSymStdBSI2001Impl;

/* AmdtSectionSymStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdBSIImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdBSIImpl;

/* AmdtSectionSymStdCSN2002Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdCSN2002Impl
{
  Dwg_AmdtSectionSymStdISO2001Impl base;
} Dwg_AmdtSectionSymStdCSN2002Impl;

/* AmdtSectionSymStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdCSNImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdCSNImpl;

/* AmdtSectionSymStdCustomImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdCustomImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdCustomImpl;

/* AmdtSectionSymStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdDINImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdDINImpl;

/* AmdtSectionSymStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdGBImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdGBImpl;

/* AmdtSectionSymStdGB1998Impl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdGB1998Impl
{
  Dwg_AmdtSectionSymStdGBImpl base;
} Dwg_AmdtSectionSymStdGB1998Impl;

/* AmdtSectionSymStdGOSTImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdGOSTImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdGOSTImpl;

/* AmdtSectionSymStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSectionSymStdJISImpl
{
  Dwg_AmdtSectionSymStdImpl base;
} Dwg_AmdtSectionSymStdJISImpl;

/* AmdtSurfProcessImpl_StringAndInt16 (AecBase.tx) */
typedef struct _dwg_AmdtSurfProcessImpl_StringAndInt16
{
  BITCODE_T text;
  BITCODE_BS value;
} Dwg_AmdtSurfProcessImpl_StringAndInt16;

typedef struct _dwg_AmdtSurfProcessImpl_processes
{
  Dwg_AmdtSurfProcessImpl_StringAndInt16 process;
} Dwg_AmdtSurfProcessImpl_processes;

/* AmdtSurfProcessImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSurfProcessImpl
{
  BITCODE_BL class_version;
  BITCODE_BL num_processes;
  Dwg_AmdtSurfProcessImpl_processes *processes;
} Dwg_AmdtSurfProcessImpl;

/* AmdtSurfTextLibObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSurfTextLibObjectImpl
{
  Dwg_AmdtSymbolLibObjectImpl base;
  Dwg_AcmCSurfTextImp symbol;
  BITCODE_B is_default;
} Dwg_AmdtSurfTextLibObjectImpl;

/* AmdtSurfTextLibrary, AMDTSURFTEXTLIBRARY (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSurfTextLibrary
{
  Dwg_AmdtSymbolLibrary base;
} Dwg_AmdtSurfTextLibrary;

typedef struct _dwg_AmdtSystemAttributeImpl_pairs
{
  BITCODE_RC first;
  BITCODE_RC second;
} Dwg_AmdtSystemAttributeImpl_pairs;

typedef struct _dwg_AmdtSystemAttributeImpl_chars
{
  BITCODE_RC low;
  BITCODE_RC high;
} Dwg_AmdtSystemAttributeImpl_chars;

/* AmdtSystemAttributeImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtSystemAttributeImpl
{
  Dwg_AmdtNamedAttributeImpl base;
  BITCODE_BS num_chars;
  BITCODE_RC num_pairs;
  Dwg_AmdtSystemAttributeImpl_pairs *pairs;
  Dwg_AmdtSystemAttributeImpl_chars *chars;
} Dwg_AmdtSystemAttributeImpl;

/* AmdtThreadLineStdImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdImpl
{
  Dwg_AcmSymbolStdImpl base;
  BITCODE_BD thickness;
  BITCODE_B unknown_a0;
  BITCODE_B is_vanish_enabled;
  BITCODE_H line_type_id;
} Dwg_AmdtThreadLineStdImpl;

/* AmdtThreadLineStdANSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdANSIImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdANSIImpl;

/* AmdtThreadLineStdBSIImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdBSIImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdBSIImpl;

/* AmdtThreadLineStdCSNImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdCSNImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdCSNImpl;

/* AmdtThreadLineStdDINImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdDINImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdDINImpl;

/* AmdtThreadLineStdGBImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdGBImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdGBImpl;

/* AmdtThreadLineStdISOImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdISOImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdISOImpl;

/* AmdtThreadLineStdJISImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtThreadLineStdJISImpl
{
  Dwg_AmdtThreadLineStdImpl base;
} Dwg_AmdtThreadLineStdJISImpl;

/* AmdtWeldingLibObjectImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtWeldingLibObjectImpl
{
  Dwg_AmdtSymbolLibObjectImpl base;
  Dwg_AcmCSubWeldingImp symbol;
  BITCODE_B is_default;
} Dwg_AmdtWeldingLibObjectImpl;

/* AmdtWeldingLibrary, AMDTWELDINGLIBRARY (TM_AcMeOE.tx) */
typedef struct _dwg_AmdtWeldingLibrary
{
  Dwg_AmdtSymbolLibrary base;
} Dwg_AmdtWeldingLibrary;

/* AmgBhBgSubEntSeg (TM_AcMeOE.tx) */
typedef struct _dwg_AmgBhBgSubEntSeg
{
  BITCODE_BD end_segment_param;
  BITCODE_T esk;
  BITCODE_BL applied_action;
} Dwg_AmgBhBgSubEntSeg;

typedef struct _dwg_AmgBhBgSubEnt_segments
{
  Dwg_AmgBhBgSubEntSeg segment;
} Dwg_AmgBhBgSubEnt_segments;

/* AmgBhBgSubEnt (TM_AcMeOE.tx) */
typedef struct _dwg_AmgBhBgSubEnt
{
  BITCODE_BL idx;
  BITCODE_BL num_segments;
  Dwg_AmgBhBgSubEnt_segments *segments;
} Dwg_AmgBhBgSubEnt;

typedef struct _dwg_AmgBhBgEntityImpl_subents
{
  Dwg_AmgBhBgSubEnt subent;
} Dwg_AmgBhBgEntityImpl_subents;

/* AmgBhBgEntityImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgBhBgEntityImpl
{
  BITCODE_BS chunk_size;
  BITCODE_TF chunk;
  BITCODE_BL num_subents;
  Dwg_AmgBhBgEntityImpl_subents *subents;
} Dwg_AmgBhBgEntityImpl;

/* AmgBhBgEntity (TM_AcMeOE.tx) */
typedef struct _dwg_AmgBhBgEntity
{
  BITCODE_BL major_version;
  BITCODE_BL minor_version;
  Dwg_AmgBhBgEntityImpl bg_entity;
} Dwg_AmgBhBgEntity;

/* AmgBhHardwareImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgBhHardwareImpl
{
  BITCODE_BL major_version;
  BITCODE_BL minor_version;
  BITCODE_BS chunk_size;
  BITCODE_TF chunk;
  BITCODE_BL hide_inside;
  BITCODE_BL default_hide_contour;
} Dwg_AmgBhHardwareImpl;

/* AmgBhHardware (TM_AcMeOE.tx) */
typedef struct _dwg_AmgBhHardware
{
  Dwg_AmgBhBgEntity base;
  Dwg_AmgBhHardwareImpl hardware;
} Dwg_AmgBhHardware;

/* AmgCalcSymbolImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgCalcSymbolImpl
{
  Dwg_AcmSymbolImpl base;
  BITCODE_BS unknown_d0;
  BITCODE_B unknown_d2;
  BITCODE_T unknown_d8;
  BITCODE_BL unknown_e0;
} Dwg_AmgCalcSymbolImpl;

/* AmgCamSymBaseImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgCamSymBaseImpl
{
  Dwg_AmgCalcSymbolImpl base;
  BITCODE_BS unknown_e4;
  Dwg_AcMgCamSymCurveImpl curve;
} Dwg_AmgCamSymBaseImpl;

/* GeDwgTranslateString (TM_AcMeOE.tx) */
typedef struct _dwg_GeDwgTranslateString
{
  BITCODE_T unknown_8;
  BITCODE_T unknown_10;
} Dwg_GeDwgTranslateString;

typedef struct _dwg_AmgCamSymDiagramImpl_strings
{
  Dwg_GeDwgTranslateString string;
} Dwg_AmgCamSymDiagramImpl_strings;

/* AmgCamSymDiagramImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgCamSymDiagramImpl
{
  Dwg_AmgCamSymBaseImpl base;
  BITCODE_BS unknown_148;
  BITCODE_BS num_strings;
  Dwg_AmgCamSymDiagramImpl_strings *strings;
  Dwg_AcMgCamSymDiagDataImpl diag_data;
  BITCODE_BS cam_type;
  Dwg_AcMgCamSymLineCamDataImpl line_cam_data;
  Dwg_AcMgCamSymCircCamDataImpl circ_cam_data;
  Dwg_AcMgCamSymCylinCamDataImpl cylin_cam_data;
  Dwg_AcMgCamSymConeCamDataImpl cone_cam_data;
  Dwg_AcMgCamSymCylinCamExpShapeDataImpl cylin_exp_shape_cam_data;
} Dwg_AmgCamSymDiagramImpl;

/* AmgCamSymFlatCamImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgCamSymFlatCamImpl
{
  Dwg_AmgCamSymBaseImpl base;
  BITCODE_BS unknown_150;
  BITCODE_BS cam_type;
  Dwg_AcMgCamSymLineCamDataImpl line_cam_data;
  Dwg_AcMgCamSymCircCamDataImpl circ_cam_data;
  Dwg_AcMgCamSymCylinCamDataImpl cylin_cam_data;
  Dwg_AcMgCamSymConeCamDataImpl cone_cam_data;
  Dwg_AcMgCamSymCylinCamExpShapeDataImpl cylin_exp_shape_cam_data;
  BITCODE_BS fol_type;
  Dwg_AcMgCamSymTransFolDataImpl trans_fol_data;
  Dwg_AcMgCamSymSwingFolDataImpl swing_fol_data;
} Dwg_AmgCamSymFlatCamImpl;

/* AmgCamSymFollowerImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgCamSymFollowerImpl
{
  Dwg_AmgCamSymBaseImpl base;
  BITCODE_BS follower_version;
  BITCODE_BS fol_type;
  Dwg_AcMgCamSymTransFolDataImpl trans_fol_data;
  Dwg_AcMgCamSymSwingFolDataImpl swing_fol_data;
} Dwg_AmgCamSymFollowerImpl;

typedef struct _dwg_AmgCamSymTableImpl_strings
{
  Dwg_GeDwgTranslateString string;
} Dwg_AmgCamSymTableImpl_strings;

/* AmgCamSymTableImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgCamSymTableImpl
{
  Dwg_AmgCamSymBaseImpl base;
  BITCODE_BS unknown_148;
  Dwg_AcMgCamSymResultsDataImpl results;
  BITCODE_BS num_strings;
  Dwg_AmgCamSymTableImpl_strings *strings;
} Dwg_AmgCamSymTableImpl;

/* GeVariant (AecBase.tx) */
typedef struct _dwg_GeVariant
{
  BITCODE_BL id;
  BITCODE_BL type;
  BITCODE_BL int_value;
  BITCODE_TF long_value;
  BITCODE_BD double_value;
  BITCODE_T string_value;
  BITCODE_BL pointer_value;
  BITCODE_3BD point_value;
  BITCODE_3BD vector_value;
  BITCODE_BL num_dict;
  struct _dwg_GeVariant_dict *dict;
  BITCODE_BL num_sequence;
  struct _dwg_GeVariant_sequence *sequence;
  BITCODE_TF guid_value;
} Dwg_GeVariant;

/* AmgNewParListFiler, NEWSTDPARTPARLIST (TM_AcMeOE.tx) */
typedef struct _dwg_AmgNewParListFiler
{
  BITCODE_BL class_version;
  Dwg_GeVariant value;
} Dwg_AmgNewParListFiler;

typedef struct _dwg_GenLayCfg_lineweights
{
  BITCODE_BS key;
  BITCODE_BL lineweight;
} Dwg_GenLayCfg_lineweights;

/* GenLayCfg (TM_AcMeOE.tx) */
typedef struct _dwg_GenLayCfg
{
  BITCODE_BS cfg_version;
  BITCODE_BS standard;
  Dwg_LayCfgPool lay_cfgs;
  Dwg_EskCfgPool esk_cfgs;
  BITCODE_BS lg_off;
  BITCODE_BS gray_non_current;
  BITCODE_BS gray_locked;
  BITCODE_BS lock_non_current;
  BITCODE_BS freeze_non_current;
  BITCODE_BS focus_color_index;
  BITCODE_CMC focus_true_color;
  BITCODE_T lg_norm;
  BITCODE_T cur_lg;
  BITCODE_BS num_lineweights;
  Dwg_GenLayCfg_lineweights *lineweights;
  BITCODE_BL unknown_98;
  Dwg_AcMeDBString unknown_a0;
  BITCODE_BL unknown_b8;
  Dwg_AcMeDBString unknown_c0;
} Dwg_GenLayCfg;

/* AmgObjPropCfgImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgObjPropCfgImpl
{
  Dwg_GenLayCfg cfg;
} Dwg_AmgObjPropCfgImpl;

typedef struct _dwg_AmgSettingsObjImpl_params
{
  BITCODE_T param_name;
  BITCODE_B is_end; /* param_name is "{DWGSETTINGSEND}" */
  BITCODE_BL type;
  BITCODE_T string_value;
  BITCODE_BD double_value;
  BITCODE_BS int_value;
  BITCODE_B bool_value;
  BITCODE_H id_value;
} Dwg_AmgSettingsObjImpl_params;

/* AmgSettingsObjImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgSettingsObjImpl
{
  BITCODE_BS settings_version;
  BITCODE_T name;
  BITCODE_B unknown_138;
  BITCODE_BL num_params;
  Dwg_AmgSettingsObjImpl_params *params;
} Dwg_AmgSettingsObjImpl;

/* GeObject (AecBase.tx) */
typedef struct _dwg_GeObject
{
  BITCODE_BL flags;
} Dwg_GeObject;

/* GeHnd (AecBase.tx) */
typedef struct _dwg_GeHnd
{
  BITCODE_BL types;
  BITCODE_BL id;
  BITCODE_T handle;
} Dwg_GeHnd;

typedef struct _dwg_GeDict_items
{
  BITCODE_T key;
  Dwg_GeVariant value;
} Dwg_GeDict_items;

/* GeDict (AecBase.tx) */
typedef struct _dwg_GeDict
{
  BITCODE_BL num_items;
  Dwg_GeDict_items *items;
} Dwg_GeDict;

/* GeDbEntity (AecBase.tx) */
typedef struct _dwg_GeDbEntity
{
  Dwg_GeObject base;
  Dwg_GeHnd handle;
  BITCODE_BL color;
  BITCODE_T esk;
  BITCODE_BL layer_class;
  BITCODE_T layer;
  BITCODE_T linestyle;
  BITCODE_BD linestyle_scale;
  BITCODE_BS line_weight;
  Dwg_GeDict xdata;
} Dwg_GeDbEntity;

/* GeDbPoint (AecBase.tx) */
typedef struct _dwg_GeDbPoint
{
  Dwg_GeDbEntity base;
  BITCODE_BD x;
  BITCODE_BD y;
  BITCODE_BD z;
} Dwg_GeDbPoint;

/* GeDbCurve (AecBase.tx) */
typedef struct _dwg_GeDbCurve
{
  Dwg_GeDbEntity base;
  BITCODE_RCd hide_on_edges;
} Dwg_GeDbCurve;

/* GeDbLine (AecBase.tx) */
typedef struct _dwg_GeDbLine
{
  Dwg_GeDbCurve base;
  BITCODE_3BD start_point;
  BITCODE_3BD end_point;
} Dwg_GeDbLine;

/* GeDbXLine (AecBase.tx) */
typedef struct _dwg_GeDbXLine
{
  Dwg_GeDbCurve base;
  BITCODE_3BD base_point;
  BITCODE_3BD direction;
} Dwg_GeDbXLine;

/* GeDbCircle (AecBase.tx) */
typedef struct _dwg_GeDbCircle
{
  Dwg_GeDbCurve base;
  BITCODE_3BD normal;
  BITCODE_3BD ref_vec;
  BITCODE_3BD center;
  BITCODE_BD radius;
} Dwg_GeDbCircle;

/* GeDbArc (AecBase.tx) */
typedef struct _dwg_GeDbArc
{
  Dwg_GeDbCurve base;
  BITCODE_3BD normal;
  BITCODE_3BD start_vector;
  BITCODE_3BD end_vector;
  BITCODE_3BD center;
  BITCODE_BD radius;
} Dwg_GeDbArc;

/* GeDbEllipse (AecBase.tx) */
typedef struct _dwg_GeDbEllipse
{
  Dwg_GeDbCurve base;
  BITCODE_3BD normal;
  BITCODE_3BD major_axis;
  BITCODE_3BD center;
  BITCODE_BD major_radius;
  BITCODE_BD minor_radius;
} Dwg_GeDbEllipse;

/* GeDbEllArc (AecBase.tx) */
typedef struct _dwg_GeDbEllArc
{
  Dwg_GeDbCurve base;
  BITCODE_3BD normal;
  BITCODE_3BD major_axis;
  BITCODE_3BD center;
  BITCODE_BD major_radius;
  BITCODE_BD minor_radius;
  BITCODE_3BD start_vector;
  BITCODE_3BD end_vector;
} Dwg_GeDbEllArc;

typedef struct _dwg_GeDbPolyline_vertices
{
  BITCODE_3BD point;
  BITCODE_BD bulge;
  BITCODE_BS unknown_40;
  BITCODE_BD start_width;
  BITCODE_BD end_width;
} Dwg_GeDbPolyline_vertices;

/* GeDbPolyline (AecBase.tx) */
typedef struct _dwg_GeDbPolyline
{
  Dwg_GeDbCurve base;
  BITCODE_3BD normal;
  BITCODE_BD constant_width;
  BITCODE_BL num_vertices;
  Dwg_GeDbPolyline_vertices *vertices;
} Dwg_GeDbPolyline;

/* GePlane (AecBase.tx) */
typedef struct _dwg_GePlane
{
  BITCODE_RC type;
  BITCODE_TF coefficients;
} Dwg_GePlane;

/* GeDbSpline (AecBase.tx) */
typedef struct _dwg_GeDbSpline
{
  BITCODE_B unused;
} Dwg_GeDbSpline;

/* GeDbLoop_Curve (AecBase.tx) */
typedef struct _dwg_GeDbLoop_Curve
{
  BITCODE_BS type;
  Dwg_GeDbLine line;
  Dwg_GeDbCircle circle;
  Dwg_GeDbArc arc;
  Dwg_GeDbEllArc ell_arc;
  Dwg_GeDbSpline spline;
} Dwg_GeDbLoop_Curve;

typedef struct _dwg_GeDbLoop_curves
{
  Dwg_GeDbLoop_Curve curve;
} Dwg_GeDbLoop_curves;

/* GeDbLoop (AecBase.tx) */
typedef struct _dwg_GeDbLoop
{
  Dwg_GeDbCurve base;
  Dwg_GePlane plane;
  BITCODE_BL num_curves;
  Dwg_GeDbLoop_curves *curves;
} Dwg_GeDbLoop;

/* GeDbRegion_LoopData (AecBase.tx) */
typedef struct _dwg_GeDbRegion_LoopData
{
  BITCODE_BL unknown_0;
  Dwg_GeDbLoop loop;
  BITCODE_BL num_loops;
  struct _dwg_GeDbRegion_LoopData_loops *loops;
} Dwg_GeDbRegion_LoopData;

typedef struct _dwg_GeDbRegion_loops
{
  Dwg_GeDbRegion_LoopData loop;
} Dwg_GeDbRegion_loops;

/* GeDbRegion (AecBase.tx) */
typedef struct _dwg_GeDbRegion
{
  Dwg_GeDbEntity base;
  Dwg_GePlane plane;
  BITCODE_BL unknown_c0;
  BITCODE_BL num_loops;
  Dwg_GeDbRegion_loops *loops;
} Dwg_GeDbRegion;

/* GeDbCenterline (AecBase.tx) */
typedef struct _dwg_GeDbCenterline
{
  Dwg_GeDbLine base;
  BITCODE_BD overshoot;
} Dwg_GeDbCenterline;

/* GeDbDimension (AecBase.tx) */
typedef struct _dwg_GeDbDimension
{
  Dwg_GeDbEntity base;
  BITCODE_T dimension_text;
  BITCODE_T dimension_style;
  BITCODE_3BD text_position;
  BITCODE_3BD normal;
  BITCODE_BD text_rotation;
  BITCODE_BD unknown_d0;
} Dwg_GeDbDimension;

/* GeDbRotatedDim (AecBase.tx) */
typedef struct _dwg_GeDbRotatedDim
{
  Dwg_GeDbDimension base;
  BITCODE_3BD xline1_point;
  BITCODE_3BD xline2_point;
  BITCODE_3BD dim_line_point;
  BITCODE_3BD rotation;
  BITCODE_BD oblique_ang;
} Dwg_GeDbRotatedDim;

/* GeDbAlignedDim (AecBase.tx) */
typedef struct _dwg_GeDbAlignedDim
{
  Dwg_GeDbDimension base;
  BITCODE_3BD xline1_point;
  BITCODE_3BD xline2_point;
  BITCODE_3BD dim_line_point;
  BITCODE_BD oblique_ang;
} Dwg_GeDbAlignedDim;

/* GeDbEntity_Any (AecBase.tx) */
typedef struct _dwg_GeDbEntity_Any
{
  BITCODE_BS type;
  Dwg_GeDbPoint point;
  Dwg_GeDbLine line;
  Dwg_GeDbXLine xline;
  Dwg_GeDbCircle circle;
  Dwg_GeDbArc arc;
  Dwg_GeDbEllipse ellipse;
  Dwg_GeDbEllArc ell_arc;
  Dwg_GeDbPolyline polyline;
  Dwg_GeDbLoop loop;
  Dwg_GeDbRegion region;
  Dwg_GeDbSpline spline;
  Dwg_GeDbCenterline centerline;
  Dwg_GeDbRotatedDim rotated_dim;
  Dwg_GeDbAlignedDim aligned_dim;
} Dwg_GeDbEntity_Any;

/* GeCoSystem (AecBase.tx) */
typedef struct _dwg_GeCoSystem
{
  BITCODE_3BD origin;
  BITCODE_3BD x_axis;
  BITCODE_3BD y_axis;
} Dwg_GeCoSystem;

typedef struct _dwg_AmgStdPartImpl_entities
{
  Dwg_GeDbEntity_Any entity;
} Dwg_AmgStdPartImpl_entities;

typedef struct _dwg_AmgStdPartImpl_foregrounds
{
  BITCODE_B is_null;
  Dwg_GeDbRegion region;
} Dwg_AmgStdPartImpl_foregrounds;

typedef struct _dwg_AmgStdPartImpl_unknown_2f0
{
  Dwg_GeDbEntity_Any entity;
} Dwg_AmgStdPartImpl_unknown_2f0;

/* AmgStdPartImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmgStdPartImpl
{
  BITCODE_BL archive_version;
  BITCODE_BL num_entities;
  Dwg_AmgStdPartImpl_entities *entities;
  BITCODE_BL num_ent_z_levels;
  BITCODE_BL *ent_z_levels;
  BITCODE_BL num_points;
  BITCODE_3BD *points;
  BITCODE_B has_foreground;
  Dwg_GeDbRegion foreground;
  BITCODE_BL num_foregrounds;
  Dwg_AmgStdPartImpl_foregrounds *foregrounds;
  BITCODE_BD part_scale;
  Dwg_GeCoSystem ics;
  BITCODE_T ics_name;
  BITCODE_BL scaling;
  BITCODE_BL ace_flags;
  BITCODE_BD projection_length;
  BITCODE_BD dwg_scale;
  BITCODE_BL part_type;
  Dwg_GeVariant param_list;
  BITCODE_3BD info_position;
  BITCODE_BL num_soft_pointers;
  BITCODE_H *soft_pointers;
  BITCODE_CMC color;
  BITCODE_BL num_const_prop_over_subents;
  BITCODE_BL *const_prop_over_subents;
  BITCODE_BL flags;
  BITCODE_BL num_unknown_2f0;
  Dwg_AmgStdPartImpl_unknown_2f0 *unknown_2f0;
} Dwg_AmgStdPartImpl;

/* AmgStdPart, STDPART2D (TM_AcMeOE.tx) */
typedef struct _dwg_AmgStdPart
{
  Dwg_AmgBhHardware base;
  Dwg_AmgStdPartImpl part;
} Dwg_AmgStdPart;

/* AmiMasterImpl (TM_AcMeOE.tx) */
typedef struct _dwg_AmiMasterImpl
{
  Dwg_AcMeVersionImpl version;
} Dwg_AmiMasterImpl;

/* MApiAmModuleImpl (TM_AcMeOE.tx) */
typedef struct _dwg_MApiAmModuleImpl
{
  BITCODE_RC unknown_8;
} Dwg_MApiAmModuleImpl;

/* StructBtnStateImpl (TM_AcMeOE.tx) */
typedef struct _dwg_StructBtnStateImpl
{
  BITCODE_B state;
} Dwg_StructBtnStateImpl;

/* an element of AcAmStdpCompDefImpl_InternalStruct3, which has the class again */
typedef struct _dwg_AcAmStdpCompDefImpl_InternalStruct3_values
{
  Dwg_AcAmStdpCompDefImpl_InternalStruct3 value;
} Dwg_AcAmStdpCompDefImpl_InternalStruct3_values;

/* an element of AcmCLeaderNode, which has the class again */
typedef struct _dwg_AcmCLeaderNode_nodes
{
  Dwg_AcmCLeaderNode node;
} Dwg_AcmCLeaderNode_nodes;

/* an element of GeVariant, which has the class again */
typedef struct _dwg_GeVariant_dict
{
  BITCODE_T key;
  Dwg_GeVariant value;
} Dwg_GeVariant_dict;

/* an element of GeVariant, which has the class again */
typedef struct _dwg_GeVariant_sequence
{
  Dwg_GeVariant value;
} Dwg_GeVariant_sequence;

/* an element of GeDbRegion_LoopData, which has the class again */
typedef struct _dwg_GeDbRegion_LoopData_loops
{
  Dwg_GeDbRegion_LoopData loop;
} Dwg_GeDbRegion_LoopData_loops;

/* AcAmComp */
typedef struct _dwg_object_ACAMCOMP
{
  struct _dwg_object_object *parent;
  Dwg_AcAmCompImpl am;
} Dwg_Object_ACAMCOMP;

/* AcAmCompDef */
typedef struct _dwg_object_ACAMCOMPDEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmCompDefImpl am;
} Dwg_Object_ACAMCOMPDEF;

/* AcAmCompDefMgr */
typedef struct _dwg_object_ACAMCOMPDEFMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcAmCompDefMgrImpl am;
} Dwg_Object_ACAMCOMPDEFMGR;

/* AcAmCompEnt */
typedef struct _dwg_entity_ACAMCOMPENT
{
  struct _dwg_object_entity *parent;
  Dwg_AcAmCompEntImpl am;
} Dwg_Entity_ACAMCOMPENT;

/* AcAmCompEntClone */
typedef struct _dwg_entity_ACAMCOMPENTCLONE
{
  struct _dwg_object_entity *parent;
  Dwg_AcAmCompEntCloneImpl am;
} Dwg_Entity_ACAMCOMPENTCLONE;

/* AcAmContext */
typedef struct _dwg_object_ACAMCONTEXT
{
  struct _dwg_object_object *parent;
  Dwg_AcAmContextImpl am;
} Dwg_Object_ACAMCONTEXT;

/* AcAmContextModeler */
typedef struct _dwg_object_ACAMCONTEXTMODELER
{
  struct _dwg_object_object *parent;
  Dwg_AcAmContextModelerImpl am;
} Dwg_Object_ACAMCONTEXTMODELER;

/* AcmBOMStdANSI */
typedef struct _dwg_object_ACAMGBOMSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdANSIImpl am;
} Dwg_Object_ACAMGBOMSTANDARDANSI;

/* AcmBOMStdBSI */
typedef struct _dwg_object_ACAMGBOMSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdBSIImpl am;
} Dwg_Object_ACAMGBOMSTANDARDBSI;

/* AcmBOMStdCSN */
typedef struct _dwg_object_ACAMGBOMSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdCSNImpl am;
} Dwg_Object_ACAMGBOMSTANDARDCSN;

/* AcmBOMStdDIN */
typedef struct _dwg_object_ACAMGBOMSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdDINImpl am;
} Dwg_Object_ACAMGBOMSTANDARDDIN;

/* AcmBOMStdGB */
typedef struct _dwg_object_ACAMGBOMSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdGBImpl am;
} Dwg_Object_ACAMGBOMSTANDARDGB;

/* AcmBOMStdGOST */
typedef struct _dwg_object_ACAMGBOMSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdGOSTImpl am;
} Dwg_Object_ACAMGBOMSTANDARDGOST;

/* AcmBOMStdISO */
typedef struct _dwg_object_ACAMGBOMSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdISOImpl am;
} Dwg_Object_ACAMGBOMSTANDARDISO;

/* AcmBOMStdJIS */
typedef struct _dwg_object_ACAMGBOMSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmBOMStdJISImpl am;
} Dwg_Object_ACAMGBOMSTANDARDJIS;

/* AcAmgDimStd */
typedef struct _dwg_object_ACAMGDIMSTD
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgDimStdImpl am;
} Dwg_Object_ACAMGDIMSTD;

/* AcAmgFilterDat */
typedef struct _dwg_object_ACAMGFILTERDAT
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgFilterDatImpl am;
} Dwg_Object_ACAMGFILTERDAT;

/* AcAmgFilteredHoleChart */
typedef struct _dwg_object_ACAMGFILTEREDHOLECHART
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgFilteredHoleChartImpl am;
} Dwg_Object_ACAMGFILTEREDHOLECHART;

/* AcAmgHoleChartCompleteTable */
typedef struct _dwg_entity_ACAMGHOLECHARTCOMPLETETABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AcAmgHoleChartCompleteTableImpl am;
} Dwg_Entity_ACAMGHOLECHARTCOMPLETETABLE;

/* AcAmgHoleChartOrigin */
typedef struct _dwg_entity_ACAMGHOLECHARTORIGIN
{
  struct _dwg_object_entity *parent;
  Dwg_AcAmgHoleChartOriginImpl am;
} Dwg_Entity_ACAMGHOLECHARTORIGIN;

/* AcAmgHoleChartOverviewTable */
typedef struct _dwg_entity_ACAMGHOLECHARTOVERVIEWTABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AcAmgHoleChartOverviewTableImpl am;
} Dwg_Entity_ACAMGHOLECHARTOVERVIEWTABLE;

/* AcAmgHoleChartPoint */
typedef struct _dwg_entity_ACAMGHOLECHARTPOINT
{
  struct _dwg_object_entity *parent;
  Dwg_AcAmgHoleChartPointImpl am;
} Dwg_Entity_ACAMGHOLECHARTPOINT;

/* AcAmgHoleChartStdANSI */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdANSIImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDANSI;

/* AcAmgHoleChartStdBSI */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdBSIImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDBSI;

/* AcAmgHoleChartStdCSN */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdCSNImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDCSN;

/* AcAmgHoleChartStdDIN */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdDINImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDDIN;

/* AcAmgHoleChartStdGB */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdGBImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDGB;

/* AcAmgHoleChartStdGOST */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdGOSTImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDGOST;

/* AcAmgHoleChartStdISO */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdISOImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDISO;

/* AcAmgHoleChartStdJIS */
typedef struct _dwg_object_ACAMGHOLECHARTSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgHoleChartStdJISImpl am;
} Dwg_Object_ACAMGHOLECHARTSTANDARDJIS;

/* AcAmgLayStd */
typedef struct _dwg_object_ACAMGLAYSTD
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgLayStdImpl am;
} Dwg_Object_ACAMGLAYSTD;

/* AcAmGrCompDef */
typedef struct _dwg_object_ACAMGRCOMPDEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmGrCompDefImpl am;
} Dwg_Object_ACAMGRCOMPDEF;

/* AcAmgTitleStd */
typedef struct _dwg_object_ACAMGTITLESTD
{
  struct _dwg_object_object *parent;
  Dwg_AcAmgTitleStdImpl am;
} Dwg_Object_ACAMGTITLESTD;

/* AcAmProject */
typedef struct _dwg_object_ACAMPROJECT
{
  struct _dwg_object_object *parent;
  Dwg_AcAmProjectImpl am;
} Dwg_Object_ACAMPROJECT;

/* AcAmShaftCompDef */
typedef struct _dwg_object_ACAMSHAFTCOMPDEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmShaftCompDefImpl am;
} Dwg_Object_ACAMSHAFTCOMPDEF;

/* AcAmStdpCompDef */
typedef struct _dwg_object_ACAMSTDPCOMPDEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmStdpCompDefImpl am;
} Dwg_Object_ACAMSTDPCOMPDEF;

/* AcCmContext */
typedef struct _dwg_object_ACCMCONTEXT
{
  struct _dwg_object_object *parent;
  Dwg_AcCmContextImpl am;
} Dwg_Object_ACCMCONTEXT;

/* AcDbCircArcRes */
typedef struct _dwg_object_ACDBCIRCARCRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbCircArcResImpl am;
} Dwg_Object_ACDBCIRCARCRES;

/* AcDbCylinderRes */
typedef struct _dwg_object_ACDBCYLINDERRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbCylinderResImpl am;
} Dwg_Object_ACDBCYLINDERRES;

/* AcDbDatTgtRes */
typedef struct _dwg_object_ACDBDATTGTRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbDatTgtResImpl am;
} Dwg_Object_ACDBDATTGTRES;

/* AcDbDimensionRes */
typedef struct _dwg_object_ACDBDIMENSIONRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbDimensionResImpl am;
} Dwg_Object_ACDBDIMENSIONRES;

/* AcDbEllipseRes */
typedef struct _dwg_object_ACDBELLIPSERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbEllipseResImpl am;
} Dwg_Object_ACDBELLIPSERES;

/* AcDbFCFRes */
typedef struct _dwg_object_ACDBFCFRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbFCFResImpl am;
} Dwg_Object_ACDBFCFRES;

/* AcDbLineRes */
typedef struct _dwg_object_ACDBLINERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbLineResImpl am;
} Dwg_Object_ACDBLINERES;

/* AcDbNurbCurveRes */
typedef struct _dwg_object_ACDBNURBCURVERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbNurbCurveResImpl am;
} Dwg_Object_ACDBNURBCURVERES;

/* AcDbOpPolylineRes */
typedef struct _dwg_object_ACDBOPPOLYLINERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbOpPolylineResImpl am;
} Dwg_Object_ACDBOPPOLYLINERES;

/* AcDbPointRes */
typedef struct _dwg_object_ACDBPOINTRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbPointResImpl am;
} Dwg_Object_ACDBPOINTRES;

/* AcDbPolylineRes */
typedef struct _dwg_object_ACDBPOLYLINERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbPolylineResImpl am;
} Dwg_Object_ACDBPOLYLINERES;

/* AcDbResObject */
typedef struct _dwg_object_ACDBRESOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AcDbResObjectImpl am;
} Dwg_Object_ACDBRESOBJECT;

/* AcDbSolCircArcRes */
typedef struct _dwg_object_ACDBSOLCIRCARCRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbSolCircArcResImpl am;
} Dwg_Object_ACDBSOLCIRCARCRES;

/* AcDbSolEllipEdgeRes */
typedef struct _dwg_object_ACDBSOLELLIPEDGERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbSolEllipEdgeResImpl am;
} Dwg_Object_ACDBSOLELLIPEDGERES;

/* AcDbSolLinEdgRes */
typedef struct _dwg_object_ACDBSOLLINEDGRES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbSolLinEdgResImpl am;
} Dwg_Object_ACDBSOLLINEDGRES;

/* AcDbSolPlaneRes */
typedef struct _dwg_object_ACDBSOLPLANERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbSolPlaneResImpl am;
} Dwg_Object_ACDBSOLPLANERES;

/* AcDbSolSplineEdgeRes */
typedef struct _dwg_object_ACDBSOLSPLINEEDGERES
{
  struct _dwg_object_object *parent;
  Dwg_AcDbSolSplineEdgeResImpl am;
} Dwg_Object_ACDBSOLSPLINEEDGERES;

/* AcDbStdPartRes_Arc */
typedef struct _dwg_object_ACDBSTDPARTRES_ARC
{
  struct _dwg_object_object *parent;
  Dwg_AcDbStdPartRes_ArcImpl am;
} Dwg_Object_ACDBSTDPARTRES_ARC;

/* AcDbStdPartRes_Line */
typedef struct _dwg_object_ACDBSTDPARTRES_LINE
{
  struct _dwg_object_object *parent;
  Dwg_AcDbStdPartRes_LineImpl am;
} Dwg_Object_ACDBSTDPARTRES_LINE;

/* AcDmBodyInstanceData */
typedef struct _dwg_object_ACDMBODYINSTANCEDATA
{
  struct _dwg_object_object *parent;
  Dwg_AcDmBodyInstanceDataImpl am;
} Dwg_Object_ACDMBODYINSTANCEDATA;

/* AcDmDisplayAttribs */
typedef struct _dwg_object_ACDMDISPLAYATTRIBS
{
  struct _dwg_object_object *parent;
  Dwg_AcDmDisplayAttribsImpl am;
} Dwg_Object_ACDMDISPLAYATTRIBS;

/* AcDmPartViewData */
typedef struct _dwg_object_ACDMPARTVIEWDATA
{
  struct _dwg_object_object *parent;
  Dwg_AcDmPartViewData am;
} Dwg_Object_ACDMPARTVIEWDATA;

/* AcDmViewGeometry */
typedef struct _dwg_entity_ACDMVIEWGEOM
{
  struct _dwg_object_entity *parent;
  Dwg_AcDmViewGeometryImpl am;
} Dwg_Entity_ACDMVIEWGEOM;

/* AcDmViewEdgeArc */
typedef struct _dwg_entity_ACDMVWEDARC
{
  struct _dwg_object_entity *parent;
  Dwg_AcDmViewEdgeArcImpl am;
} Dwg_Entity_ACDMVWEDARC;

/* AcDmViewEdgeCircle */
typedef struct _dwg_entity_ACDMVWEDCIRC
{
  struct _dwg_object_entity *parent;
  Dwg_AcDmViewEdgeCircleImpl am;
} Dwg_Entity_ACDMVWEDCIRC;

/* AcDmViewEdgeEllipse */
typedef struct _dwg_entity_ACDMVWEDELLIPSE
{
  struct _dwg_object_entity *parent;
  Dwg_AcDmViewEdgeEllipseImpl am;
} Dwg_Entity_ACDMVWEDELLIPSE;

/* AcDmViewEdgeLine */
typedef struct _dwg_entity_ACDMVWEDLINE
{
  struct _dwg_object_entity *parent;
  Dwg_AcDmViewEdgeLineImpl am;
} Dwg_Entity_ACDMVWEDLINE;

/* AcDmViewEdgeSpline */
typedef struct _dwg_entity_ACDMVWEDSPLINE
{
  struct _dwg_object_entity *parent;
  Dwg_AcDmViewEdgeSplineImpl am;
} Dwg_Entity_ACDMVWEDSPLINE;

/* AcGrefacadMaster */
typedef struct _dwg_object_ACGREFACADMASTER
{
  struct _dwg_object_object *parent;
  Dwg_AcGrefacadMasterImpl am;
} Dwg_Object_ACGREFACADMASTER;

/* AcGrefMaster */
typedef struct _dwg_object_ACGREFMASTER
{
  struct _dwg_object_object *parent;
  Dwg_AcGrefMasterImpl am;
} Dwg_Object_ACGREFMASTER;

/* AcImDblStaticVar */
typedef struct _dwg_object_ACIMDBLSTATICVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImDblStaticVarImpl am;
} Dwg_Object_ACIMDBLSTATICVAR;

/* AcImIntStaticVar */
typedef struct _dwg_object_ACIMINTSTATICVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImIntStaticVarImpl am;
} Dwg_Object_ACIMINTSTATICVAR;

/* AcImIntSysVar */
typedef struct _dwg_object_ACIMINTSYSVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImIntSysVarImpl am;
} Dwg_Object_ACIMINTSYSVAR;

/* AcImRealSysVar */
typedef struct _dwg_object_ACIMREALSYSVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImRealSysVarImpl am;
} Dwg_Object_ACIMREALSYSVAR;

/* AcImStaticVar */
typedef struct _dwg_object_ACIMSTATICVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImStaticVarImpl am;
} Dwg_Object_ACIMSTATICVAR;

/* AcImStrStaticVar */
typedef struct _dwg_object_ACIMSTRSTATICVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImStrStaticVarImpl am;
} Dwg_Object_ACIMSTRSTATICVAR;

/* AcImStrSysVar */
typedef struct _dwg_object_ACIMSTRSYSVAR
{
  struct _dwg_object_object *parent;
  Dwg_AcImStrSysVarImpl am;
} Dwg_Object_ACIMSTRSYSVAR;

/* AcImSysVarManager */
typedef struct _dwg_object_ACIMSYSVARMAN
{
  struct _dwg_object_object *parent;
  Dwg_AcImSysVarManagerImpl am;
} Dwg_Object_ACIMSYSVARMAN;

/* AmdtAnViewStdANSI */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdANSIImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDANSI;

/* AmdtAnViewStdBSI */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdBSIImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDBSI;

/* AmdtAnViewStdCSN */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdCSNImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDCSN;

/* AmdtAnViewStdDIN */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdDINImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDDIN;

/* AmdtAnViewStdGB */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdGBImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDGB;

/* AmdtAnViewStdISO */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdISOImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDISO;

/* AmdtAnViewStdJIS */
typedef struct _dwg_object_ACMANOOTATIONVIEWSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtAnViewStdJISImpl am;
} Dwg_Object_ACMANOOTATIONVIEWSTANDARDJIS;

/* AcmBalloon */
typedef struct _dwg_entity_ACMBALLOON
{
  struct _dwg_object_entity *parent;
  Dwg_AcmBalloonImpl am;
} Dwg_Entity_ACMBALLOON;

/* AcmBom */
typedef struct _dwg_object_ACMBOM
{
  struct _dwg_object_object *parent;
  Dwg_AcmBom am;
} Dwg_Object_ACMBOM;

/* AcmBomRow */
typedef struct _dwg_object_ACMBOMROW
{
  struct _dwg_object_object *parent;
  Dwg_AcmBomRowImpl am;
} Dwg_Object_ACMBOMROW;

/* AcmBomRowStruct */
typedef struct _dwg_object_ACMBOMROWSTRUCT
{
  struct _dwg_object_object *parent;
  Dwg_AcmBomRowStructImpl am;
} Dwg_Object_ACMBOMROWSTRUCT;

/* AmdtCenterLineStdANSI */
typedef struct _dwg_object_ACMCENTERLINESTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdANSIImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDANSI;

/* AmdtCenterLineStdBSI */
typedef struct _dwg_object_ACMCENTERLINESTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdBSIImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDBSI;

/* AmdtCenterLineStdCSN */
typedef struct _dwg_object_ACMCENTERLINESTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdCSNImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDCSN;

/* AmdtCenterLineStdDIN */
typedef struct _dwg_object_ACMCENTERLINESTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdDINImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDDIN;

/* AmdtCenterLineStdGB */
typedef struct _dwg_object_ACMCENTERLINESTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdGBImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDGB;

/* AmdtCenterLineStdISO */
typedef struct _dwg_object_ACMCENTERLINESTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdISOImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDISO;

/* AmdtCenterLineStdJIS */
typedef struct _dwg_object_ACMCENTERLINESTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtCenterLineStdJISImpl am;
} Dwg_Object_ACMCENTERLINESTANDARDJIS;

/* AcmDataDictionary */
typedef struct _dwg_object_ACMDATADICTIONARY
{
  struct _dwg_object_object *parent;
  Dwg_AcmDataDictionary am;
} Dwg_Object_ACMDATADICTIONARY;

/* AcmDataEntry */
typedef struct _dwg_object_ACMDATAENTRY
{
  struct _dwg_object_object *parent;
  Dwg_AcmDataEntryImpl am;
} Dwg_Object_ACMDATAENTRY;

/* AcmDataEntryBlock */
typedef struct _dwg_object_ACMDATAENTRYBLOCK
{
  struct _dwg_object_object *parent;
  Dwg_AcmDataEntryBlockImpl am;
} Dwg_Object_ACMDATAENTRYBLOCK;

/* AcmDataEntryPart */
typedef struct _dwg_object_ACMDATAENTRYPART
{
  struct _dwg_object_object *parent;
  Dwg_AcmDataEntryPartImpl am;
} Dwg_Object_ACMDATAENTRYPART;

/* AcmDatumId */
typedef struct _dwg_entity_ACMDATUMID
{
  struct _dwg_object_entity *parent;
  Dwg_AcmDatumId am;
} Dwg_Entity_ACMDATUMID;

/* AcmDatumStdANSI */
typedef struct _dwg_object_ACMDATUMSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdANSIImpl am;
} Dwg_Object_ACMDATUMSTANDARDANSI;

/* AcmDatumStdBSI */
typedef struct _dwg_object_ACMDATUMSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdBSIImpl am;
} Dwg_Object_ACMDATUMSTANDARDBSI;

/* AcmDatumStdBSI2013 */
typedef struct _dwg_object_ACMDATUMSTANDARDBSI2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdBSI2013Impl am;
} Dwg_Object_ACMDATUMSTANDARDBSI2013;

/* AcmDatumStdCSN */
typedef struct _dwg_object_ACMDATUMSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdCSNImpl am;
} Dwg_Object_ACMDATUMSTANDARDCSN;

/* AcmDatumStdCSN2013 */
typedef struct _dwg_object_ACMDATUMSTANDARDCSN2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdCSN2013Impl am;
} Dwg_Object_ACMDATUMSTANDARDCSN2013;

/* AcmDatumStdDIN */
typedef struct _dwg_object_ACMDATUMSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdDINImpl am;
} Dwg_Object_ACMDATUMSTANDARDDIN;

/* AcmDatumStdDIN2008 */
typedef struct _dwg_object_ACMDATUMSTANDARDDIN2008
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdDIN2008Impl am;
} Dwg_Object_ACMDATUMSTANDARDDIN2008;

/* AcmDatumStdGB */
typedef struct _dwg_object_ACMDATUMSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdGBImpl am;
} Dwg_Object_ACMDATUMSTANDARDGB;

/* AcmDatumStdGOST */
typedef struct _dwg_object_ACMDATUMSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdGOSTImpl am;
} Dwg_Object_ACMDATUMSTANDARDGOST;

/* AcmDatumStdISO */
typedef struct _dwg_object_ACMDATUMSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdISOImpl am;
} Dwg_Object_ACMDATUMSTANDARDISO;

/* AcmDatumStdISO2012 */
typedef struct _dwg_object_ACMDATUMSTANDARDISO2012
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdISO2012Impl am;
} Dwg_Object_ACMDATUMSTANDARDISO2012;

/* AcmDatumStdJIS */
typedef struct _dwg_object_ACMDATUMSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmDatumStdJISImpl am;
} Dwg_Object_ACMDATUMSTANDARDJIS;

/* AcmDatumTarget */
typedef struct _dwg_entity_ACMDATUMTARGET
{
  struct _dwg_object_entity *parent;
  Dwg_AcmDatumTargetImpl am;
} Dwg_Entity_ACMDATUMTARGET;

/* AmdtDetailSymStdANSI */
typedef struct _dwg_object_ACMDETAILSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdANSIImpl am;
} Dwg_Object_ACMDETAILSTANDARDANSI;

/* AmdtDetailSymStdBSI */
typedef struct _dwg_object_ACMDETAILSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdBSIImpl am;
} Dwg_Object_ACMDETAILSTANDARDBSI;

/* AmdtDetailSymStdCSN */
typedef struct _dwg_object_ACMDETAILSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdCSNImpl am;
} Dwg_Object_ACMDETAILSTANDARDCSN;

/* AmdtDetailSymStdCustom */
typedef struct _dwg_object_ACMDETAILSTANDARDCUSTOM
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdCustomImpl am;
} Dwg_Object_ACMDETAILSTANDARDCUSTOM;

/* AmdtDetailSymStdDIN */
typedef struct _dwg_object_ACMDETAILSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdDINImpl am;
} Dwg_Object_ACMDETAILSTANDARDDIN;

/* AmdtDetailSymStdGB */
typedef struct _dwg_object_ACMDETAILSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdGBImpl am;
} Dwg_Object_ACMDETAILSTANDARDGB;

/* AmdtDetailSymStdGOST */
typedef struct _dwg_object_ACMDETAILSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdGOSTImpl am;
} Dwg_Object_ACMDETAILSTANDARDGOST;

/* AmdtDetailSymStdISO */
typedef struct _dwg_object_ACMDETAILSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdISOImpl am;
} Dwg_Object_ACMDETAILSTANDARDISO;

/* AmdtDetailSymStdJIS */
typedef struct _dwg_object_ACMDETAILSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtDetailSymStdJISImpl am;
} Dwg_Object_ACMDETAILSTANDARDJIS;

/* AcmDimBreakPersReactor */
typedef struct _dwg_object_ACMDIMBREAKPERSREACTOR
{
  struct _dwg_object_object *parent;
  Dwg_AcmDimBreakPersReactorImpl am;
} Dwg_Object_ACMDIMBREAKPERSREACTOR;

/* AcMeDGraph */
typedef struct _dwg_object_ACMEDGRAPH
{
  struct _dwg_object_object *parent;
  Dwg_AcMeDGraphImpl am;
} Dwg_Object_ACMEDGRAPH;

/* AcMeDGrNode */
typedef struct _dwg_object_ACMEDGRNODE
{
  struct _dwg_object_object *parent;
  Dwg_AcMeDGrNodeImpl am;
} Dwg_Object_ACMEDGRNODE;

/* AcmFCF */
typedef struct _dwg_entity_ACMFCFRAME
{
  struct _dwg_object_entity *parent;
  Dwg_AcmFCF am;
} Dwg_Entity_ACMFCFRAME;

/* AcmFCFStdANSI */
typedef struct _dwg_object_ACMFCFSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdANSIImpl am;
} Dwg_Object_ACMFCFSTANDARDANSI;

/* AcmFCFStdANSI82 */
typedef struct _dwg_object_ACMFCFSTANDARDANSI82
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdANSI82Impl am;
} Dwg_Object_ACMFCFSTANDARDANSI82;

/* AcmFCFStdBSI */
typedef struct _dwg_object_ACMFCFSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdBSIImpl am;
} Dwg_Object_ACMFCFSTANDARDBSI;

/* AcmFCFStdBSI2013 */
typedef struct _dwg_object_ACMFCFSTANDARDBSI2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdBSI2013Impl am;
} Dwg_Object_ACMFCFSTANDARDBSI2013;

/* AcmFCFStdCSN */
typedef struct _dwg_object_ACMFCFSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdCSNImpl am;
} Dwg_Object_ACMFCFSTANDARDCSN;

/* AcmFCFStdCSN2013 */
typedef struct _dwg_object_ACMFCFSTANDARDCSN2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdCSN2013Impl am;
} Dwg_Object_ACMFCFSTANDARDCSN2013;

/* AcmFCFStdDIN */
typedef struct _dwg_object_ACMFCFSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdDINImpl am;
} Dwg_Object_ACMFCFSTANDARDDIN;

/* AcmFCFStdDIN2008 */
typedef struct _dwg_object_ACMFCFSTANDARDDIN2008
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdDIN2008Impl am;
} Dwg_Object_ACMFCFSTANDARDDIN2008;

/* AcmFCFStdGB */
typedef struct _dwg_object_ACMFCFSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdGBImpl am;
} Dwg_Object_ACMFCFSTANDARDGB;

/* AcmFCFStdGB2008 */
typedef struct _dwg_object_ACMFCFSTANDARDGB2008
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdGB2008Impl am;
} Dwg_Object_ACMFCFSTANDARDGB2008;

/* AcmFCFStdGOST */
typedef struct _dwg_object_ACMFCFSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdGOSTImpl am;
} Dwg_Object_ACMFCFSTANDARDGOST;

/* AcmFCFStdISO */
typedef struct _dwg_object_ACMFCFSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdISOImpl am;
} Dwg_Object_ACMFCFSTANDARDISO;

/* AcmFCFStdISO2004 */
typedef struct _dwg_object_ACMFCFSTANDARDISO2004
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdISO2004Impl am;
} Dwg_Object_ACMFCFSTANDARDISO2004;

/* AcmFCFStdISO2012 */
typedef struct _dwg_object_ACMFCFSTANDARDISO2012
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdISO2012Impl am;
} Dwg_Object_ACMFCFSTANDARDISO2012;

/* AcmFCFStdJIS */
typedef struct _dwg_object_ACMFCFSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdJISImpl am;
} Dwg_Object_ACMFCFSTANDARDJIS;

/* AcmFCFStdJIS98 */
typedef struct _dwg_object_ACMFCFSTANDARDJIS98
{
  struct _dwg_object_object *parent;
  Dwg_AcmFCFStdJIS98Impl am;
} Dwg_Object_ACMFCFSTANDARDJIS98;

/* AcmFeatId */
typedef struct _dwg_entity_ACMFEATID
{
  struct _dwg_object_entity *parent;
  Dwg_AcmFeatIdImpl am;
} Dwg_Entity_ACMFEATID;

/* AcmIdStdANSI */
typedef struct _dwg_object_ACMIDSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdANSIImpl am;
} Dwg_Object_ACMIDSTANDARDANSI;

/* AcmIdStdANSI82 */
typedef struct _dwg_object_ACMIDSTANDARDANSI82
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdANSI82Impl am;
} Dwg_Object_ACMIDSTANDARDANSI82;

/* AcmIdStdBSI */
typedef struct _dwg_object_ACMIDSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdBSIImpl am;
} Dwg_Object_ACMIDSTANDARDBSI;

/* AcmIdStdBSI2013 */
typedef struct _dwg_object_ACMIDSTANDARDBSI2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdBSI2013Impl am;
} Dwg_Object_ACMIDSTANDARDBSI2013;

/* AcmIdStdCSN */
typedef struct _dwg_object_ACMIDSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdCSNImpl am;
} Dwg_Object_ACMIDSTANDARDCSN;

/* AcmIdStdCSN2013 */
typedef struct _dwg_object_ACMIDSTANDARDCSN2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdCSN2013Impl am;
} Dwg_Object_ACMIDSTANDARDCSN2013;

/* AcmIdStdDIN */
typedef struct _dwg_object_ACMIDSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdDINImpl am;
} Dwg_Object_ACMIDSTANDARDDIN;

/* AcmIdStdDIN2008 */
typedef struct _dwg_object_ACMIDSTANDARDDIN2008
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdDIN2008Impl am;
} Dwg_Object_ACMIDSTANDARDDIN2008;

/* AcmIdStdDIN2012 */
typedef struct _dwg_object_ACMIDSTANDARDDIN2012
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdDIN2012Impl am;
} Dwg_Object_ACMIDSTANDARDDIN2012;

/* AcmIdStdGB */
typedef struct _dwg_object_ACMIDSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdGBImpl am;
} Dwg_Object_ACMIDSTANDARDGB;

/* AcmIdStdGB2008 */
typedef struct _dwg_object_ACMIDSTANDARDGB2008
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdGB2008Impl am;
} Dwg_Object_ACMIDSTANDARDGB2008;

/* AcmIdStdGOST */
typedef struct _dwg_object_ACMIDSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdGOSTImpl am;
} Dwg_Object_ACMIDSTANDARDGOST;

/* AcmIdStdISO */
typedef struct _dwg_object_ACMIDSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdISOImpl am;
} Dwg_Object_ACMIDSTANDARDISO;

/* AcmIdStdISO2004 */
typedef struct _dwg_object_ACMIDSTANDARDISO2004
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdISO2004Impl am;
} Dwg_Object_ACMIDSTANDARDISO2004;

/* AcmIdStdISO2012 */
typedef struct _dwg_object_ACMIDSTANDARDISO2012
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdISO2012Impl am;
} Dwg_Object_ACMIDSTANDARDISO2012;

/* AcmIdStdJIS1998 */
typedef struct _dwg_object_ACMIDSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdJIS1998Impl am;
} Dwg_Object_ACMIDSTANDARDJIS;

/* AcmIdStdJIS */
typedef struct _dwg_object_ACMIDSTDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmIdStdJISImpl am;
} Dwg_Object_ACMIDSTDJIS;

/* AcmJoint */
typedef struct _dwg_entity_ACMJOINT
{
  struct _dwg_object_entity *parent;
  Dwg_AcmJointImpl am;
} Dwg_Entity_ACMJOINT;

/* AcmJointStdGOST */
typedef struct _dwg_object_ACMJOINTSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmJointStdGOSTImpl am;
} Dwg_Object_ACMJOINTSTANDARDGOST;

/* AcmMarkStampStdGOST */
typedef struct _dwg_object_ACMMARKSTAMPSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmMarkStampStdGOSTImpl am;
} Dwg_Object_ACMMARKSTAMPSTANDARDGOST;

/* AmdtNoteStdANSI */
typedef struct _dwg_object_ACMNOTESTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdANSIImpl am;
} Dwg_Object_ACMNOTESTANDARDANSI;

/* AmdtNoteStdBSI */
typedef struct _dwg_object_ACMNOTESTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdBSIImpl am;
} Dwg_Object_ACMNOTESTANDARDBSI;

/* AmdtNoteStdCSN */
typedef struct _dwg_object_ACMNOTESTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdCSNImpl am;
} Dwg_Object_ACMNOTESTANDARDCSN;

/* AmdtNoteStdDIN */
typedef struct _dwg_object_ACMNOTESTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdDINImpl am;
} Dwg_Object_ACMNOTESTANDARDDIN;

/* AmdtNoteStdGB */
typedef struct _dwg_object_ACMNOTESTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdGBImpl am;
} Dwg_Object_ACMNOTESTANDARDGB;

/* AmdtNoteStdGOST */
typedef struct _dwg_object_ACMNOTESTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdGOSTImpl am;
} Dwg_Object_ACMNOTESTANDARDGOST;

/* AmdtNoteStdISO */
typedef struct _dwg_object_ACMNOTESTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdISOImpl am;
} Dwg_Object_ACMNOTESTANDARDISO;

/* AmdtNoteStdJIS */
typedef struct _dwg_object_ACMNOTESTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteStdJISImpl am;
} Dwg_Object_ACMNOTESTANDARDJIS;

/* AcmParamPropMgr */
typedef struct _dwg_object_ACMPARAMPROPMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcmParamPropMgrImpl am;
} Dwg_Object_ACMPARAMPROPMGR;

/* AcmPartList */
typedef struct _dwg_entity_ACMPARTLIST
{
  struct _dwg_object_entity *parent;
  Dwg_AcmPartListImpl am;
} Dwg_Entity_ACMPARTLIST;

/* AcmPartRef */
typedef struct _dwg_entity_ACMPARTREF
{
  struct _dwg_object_entity *parent;
  Dwg_AcmPartRefImpl am;
} Dwg_Entity_ACMPARTREF;

/* AcmPPTemplateMgr */
typedef struct _dwg_object_ACMPPTEMPLATEMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcmPPTemplateMgrImpl am;
} Dwg_Object_ACMPPTEMPLATEMGR;

/* AcmPPViewDataFiler */
typedef struct _dwg_object_ACMPPVIEWDATAFILER
{
  struct _dwg_object_object *parent;
  Dwg_AcmPPViewDataFilerImpl am;
} Dwg_Object_ACMPPVIEWDATAFILER;

/* AmdtSectionSymStdANSI */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdANSIImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDANSI;

/* AmdtSectionSymStdBSI */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdBSIImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDBSI;

/* AmdtSectionSymStdBSI2001 */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDBSI2001
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdBSI2001Impl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDBSI2001;

/* AmdtSectionSymStdCSN */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdCSNImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDCSN;

/* AmdtSectionSymStdCSN2002 */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDCSN2002
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdCSN2002Impl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDCSN2002;

/* AmdtSectionSymStdCustom */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDCUSTOM
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdCustomImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDCUSTOM;

/* AmdtSectionSymStdDIN */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdDINImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDDIN;

/* AmdtSectionSymStdGB */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdGBImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDGB;

/* AmdtSectionSymStdGB1998 */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDGB1998
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdGB1998Impl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDGB1998;

/* AmdtSectionSymStdGOST */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdGOSTImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDGOST;

/* AmdtSectionSymStdISO */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdISOImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDISO;

/* AmdtSectionSymStdISO2001 */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDISO2001
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdISO2001Impl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDISO2001;

/* AmdtSectionSymStdJIS */
typedef struct _dwg_object_ACMSECTIONSYMSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSectionSymStdJISImpl am;
} Dwg_Object_ACMSECTIONSYMSTANDARDJIS;

/* AcmStandardANSI */
typedef struct _dwg_object_ACMSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardANSIImpl am;
} Dwg_Object_ACMSTANDARDANSI;

/* AcmStandardBSI */
typedef struct _dwg_object_ACMSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardBSIImpl am;
} Dwg_Object_ACMSTANDARDBSI;

/* AcmStandardCSN */
typedef struct _dwg_object_ACMSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardCSNImpl am;
} Dwg_Object_ACMSTANDARDCSN;

/* AcmStandardDIN */
typedef struct _dwg_object_ACMSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardDINImpl am;
} Dwg_Object_ACMSTANDARDDIN;

/* AcmStandardGB */
typedef struct _dwg_object_ACMSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardGBImpl am;
} Dwg_Object_ACMSTANDARDGB;

/* AcmStandardGOST */
typedef struct _dwg_object_ACMSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardGOSTImpl am;
} Dwg_Object_ACMSTANDARDGOST;

/* AcmStandardISO */
typedef struct _dwg_object_ACMSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardISOImpl am;
} Dwg_Object_ACMSTANDARDISO;

/* AcmStandardJIS */
typedef struct _dwg_object_ACMSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmStandardJISImpl am;
} Dwg_Object_ACMSTANDARDJIS;

/* AcmSurfTextStdGB2006 */
typedef struct _dwg_object_ACMSURFSTANDARDGB2006
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdGB2006Impl am;
} Dwg_Object_ACMSURFSTANDARDGB2006;

/* AcmSurfaceTexture */
typedef struct _dwg_entity_ACMSURFSYM
{
  struct _dwg_object_entity *parent;
  Dwg_AcmSurfaceTextureImpl am;
} Dwg_Entity_ACMSURFSYM;

/* AcmSurfTextStdANSI */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdANSIImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDANSI;

/* AcmSurfTextStdBSI */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdBSIImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDBSI;

/* AcmSurfTextStdBSI2002 */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDBSI2002
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdBSI2002Impl am;
} Dwg_Object_ACMSURFTEXTSTANDARDBSI2002;

/* AcmSurfTextStdCSN */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdCSNImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDCSN;

/* AcmSurfTextStdDIN */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdDINImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDDIN;

/* AcmSurfTextStdDIN2002 */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDDIN2002
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdDIN2002Impl am;
} Dwg_Object_ACMSURFTEXTSTANDARDDIN2002;

/* AcmSurfTextStdGB */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdGBImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDGB;

/* AcmSurfTextStdGOST */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdGOSTImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDGOST;

/* AcmSurfTextStdGOST2002 */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDGOST2002
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdGOST2002Impl am;
} Dwg_Object_ACMSURFTEXTSTANDARDGOST2002;

/* AcmSurfTextStdISO */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdISOImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDISO;

/* AcmSurfTextStdISO2002 */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDISO2002
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdISO2002Impl am;
} Dwg_Object_ACMSURFTEXTSTANDARDISO2002;

/* AcmSurfTextStdJIS */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdJISImpl am;
} Dwg_Object_ACMSURFTEXTSTANDARDJIS;

/* AcmSurfTextStdJIS2003 */
typedef struct _dwg_object_ACMSURFTEXTSTANDARDJIS2003
{
  struct _dwg_object_object *parent;
  Dwg_AcmSurfTextStdJIS2003Impl am;
} Dwg_Object_ACMSURFTEXTSTANDARDJIS2003;

/* AcmTaperStdANSI */
typedef struct _dwg_object_ACMTAPERSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdANSIImpl am;
} Dwg_Object_ACMTAPERSTANDARDANSI;

/* AcmTaperStdBSI */
typedef struct _dwg_object_ACMTAPERSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdBSIImpl am;
} Dwg_Object_ACMTAPERSTANDARDBSI;

/* AcmTaperStdCSN */
typedef struct _dwg_object_ACMTAPERSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdCSNImpl am;
} Dwg_Object_ACMTAPERSTANDARDCSN;

/* AcmTaperStdDIN */
typedef struct _dwg_object_ACMTAPERSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdDINImpl am;
} Dwg_Object_ACMTAPERSTANDARDDIN;

/* AcmTaperStdGB */
typedef struct _dwg_object_ACMTAPERSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdGBImpl am;
} Dwg_Object_ACMTAPERSTANDARDGB;

/* AcmTaperStdGOST */
typedef struct _dwg_object_ACMTAPERSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdGOSTImpl am;
} Dwg_Object_ACMTAPERSTANDARDGOST;

/* AcmTaperStdISO */
typedef struct _dwg_object_ACMTAPERSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdISOImpl am;
} Dwg_Object_ACMTAPERSTANDARDISO;

/* AcmTaperStdJIS */
typedef struct _dwg_object_ACMTAPERSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmTaperStdJISImpl am;
} Dwg_Object_ACMTAPERSTANDARDJIS;

/* AcmTaper */
typedef struct _dwg_entity_ACMTAPERSYM
{
  struct _dwg_object_entity *parent;
  Dwg_AcmTaperImpl am;
} Dwg_Entity_ACMTAPERSYM;

/* AmdtThreadLineStdANSI */
typedef struct _dwg_object_ACMTHREADLINESTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdANSIImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDANSI;

/* AmdtThreadLineStdBSI */
typedef struct _dwg_object_ACMTHREADLINESTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdBSIImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDBSI;

/* AmdtThreadLineStdCSN */
typedef struct _dwg_object_ACMTHREADLINESTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdCSNImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDCSN;

/* AmdtThreadLineStdDIN */
typedef struct _dwg_object_ACMTHREADLINESTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdDINImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDDIN;

/* AmdtThreadLineStdGB */
typedef struct _dwg_object_ACMTHREADLINESTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdGBImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDGB;

/* AmdtThreadLineStdISO */
typedef struct _dwg_object_ACMTHREADLINESTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdISOImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDISO;

/* AmdtThreadLineStdJIS */
typedef struct _dwg_object_ACMTHREADLINESTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtThreadLineStdJISImpl am;
} Dwg_Object_ACMTHREADLINESTANDARDJIS;

/* AcmWeldingStdANSI */
typedef struct _dwg_object_ACMWELDINGSTANDARDANSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdANSIImpl am;
} Dwg_Object_ACMWELDINGSTANDARDANSI;

/* AcmWeldingStdBSI */
typedef struct _dwg_object_ACMWELDINGSTANDARDBSI
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdBSIImpl am;
} Dwg_Object_ACMWELDINGSTANDARDBSI;

/* AcmWeldingStdCSN */
typedef struct _dwg_object_ACMWELDINGSTANDARDCSN
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdCSNImpl am;
} Dwg_Object_ACMWELDINGSTANDARDCSN;

/* AcmWeldingStdDIN */
typedef struct _dwg_object_ACMWELDINGSTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdDINImpl am;
} Dwg_Object_ACMWELDINGSTANDARDDIN;

/* AcmWeldingStdGB */
typedef struct _dwg_object_ACMWELDINGSTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdGBImpl am;
} Dwg_Object_ACMWELDINGSTANDARDGB;

/* AcmWeldingStdGOST */
typedef struct _dwg_object_ACMWELDINGSTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdGOSTImpl am;
} Dwg_Object_ACMWELDINGSTANDARDGOST;

/* AcmWeldingStdISO */
typedef struct _dwg_object_ACMWELDINGSTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdISOImpl am;
} Dwg_Object_ACMWELDINGSTANDARDISO;

/* AcmWeldingStdJIS */
typedef struct _dwg_object_ACMWELDINGSTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdJISImpl am;
} Dwg_Object_ACMWELDINGSTANDARDJIS;

/* AcmWeldingStdDIN2014 */
typedef struct _dwg_object_ACMWELDSTANDARDDIN2014
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdDIN2014Impl am;
} Dwg_Object_ACMWELDSTANDARDDIN2014;

/* AcmWeldingStdISO2013 */
typedef struct _dwg_object_ACMWELDSTANDARDISO2013
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdISO2013Impl am;
} Dwg_Object_ACMWELDSTANDARDISO2013;

/* AcmWeldingStdISO2019 */
typedef struct _dwg_object_ACMWELDSTANDARDISO2019
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdISO2019Impl am;
} Dwg_Object_ACMWELDSTANDARDISO2019;

/* AcmWeldingStdJIS2016 */
typedef struct _dwg_object_ACMWELDSTANDARDJIS2016
{
  struct _dwg_object_object *parent;
  Dwg_AcmWeldingStdJIS2016Impl am;
} Dwg_Object_ACMWELDSTANDARDJIS2016;

/* AcmWelding */
typedef struct _dwg_entity_ACMWELDSYM
{
  struct _dwg_object_entity *parent;
  Dwg_AcmWeldingImpl am;
} Dwg_Entity_ACMWELDSYM;

/* AcRfAttGeneralMgr */
typedef struct _dwg_object_ACRFATTGENMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcRfAttGeneralMgrImpl am;
} Dwg_Object_ACRFATTGENMGR;

/* AcRfInsAdjuster */
typedef struct _dwg_object_ACRFINSADJ
{
  struct _dwg_object_object *parent;
  Dwg_AcRfInsAdjusterImpl am;
} Dwg_Object_ACRFINSADJ;

/* AcRfInsAdjusterMgr */
typedef struct _dwg_object_ACRFINSADJUSTERMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcRfInsAdjusterMgr am;
} Dwg_Object_ACRFINSADJUSTERMGR;

/* AcRfMCADAPIAttHolder */
typedef struct _dwg_object_ACRFMCADAPIATTHOLDER
{
  struct _dwg_object_object *parent;
  Dwg_AcRfMCADAPIAttHolderImpl am;
} Dwg_Object_ACRFMCADAPIATTHOLDER;

/* AcRfObjAttGroupMgr */
typedef struct _dwg_object_ACRFOBJATTMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcRfObjAttGroupMgrImpl am;
} Dwg_Object_ACRFOBJATTMGR;

/* AcRfVportInsAdjuster */
typedef struct _dwg_object_ACRFVPORTINSADJ
{
  struct _dwg_object_object *parent;
  Dwg_AcRfVportInsAdjusterImpl am;
} Dwg_Object_ACRFVPORTINSADJ;

/* AcAmXrefMgr2d */
typedef struct _dwg_object_AC_AM_2D_XREF_MGR
{
  struct _dwg_object_object *parent;
  Dwg_AcAmXrefMgr2dImpl am;
} Dwg_Object_AC_AM_2D_XREF_MGR;

/* AcAmBasicView */
typedef struct _dwg_object_AC_AM_BASIC_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AcAmBasicViewImpl am;
} Dwg_Object_AC_AM_BASIC_VIEW;

/* AcAmBasicViewDef */
typedef struct _dwg_object_AC_AM_BASIC_VIEW_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmBasicViewDefImpl am;
} Dwg_Object_AC_AM_BASIC_VIEW_DEF;

/* AcAmComplexHideSituation */
typedef struct _dwg_object_AC_AM_COMPLEX_HIDE_SITUATION
{
  struct _dwg_object_object *parent;
  Dwg_AcAmComplexHideSituationImpl am;
} Dwg_Object_AC_AM_COMPLEX_HIDE_SITUATION;

/* AcAmCompViewDef */
typedef struct _dwg_object_AC_AM_COMP_VIEW_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmCompViewDefImpl am;
} Dwg_Object_AC_AM_COMP_VIEW_DEF;

/* AcAmCompView */
typedef struct _dwg_object_AC_AM_COMP_VIEW_INST
{
  struct _dwg_object_object *parent;
  Dwg_AcAmCompViewImpl am;
} Dwg_Object_AC_AM_COMP_VIEW_INST;

/* AcAmDetailView */
typedef struct _dwg_object_AC_AM_DETAIL_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AcAmDetailViewImpl am;
} Dwg_Object_AC_AM_DETAIL_VIEW;

/* AcAmDetailViewDef */
typedef struct _dwg_object_AC_AM_DETAIL_VIEW_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmDetailViewDefImpl am;
} Dwg_Object_AC_AM_DETAIL_VIEW_DEF;

/* AcAmHideSituation */
typedef struct _dwg_object_AC_AM_HIDE_SITUATION
{
  struct _dwg_object_object *parent;
  Dwg_AcAmHideSituationImpl am;
} Dwg_Object_AC_AM_HIDE_SITUATION;

/* AcAmMapperCache */
typedef struct _dwg_object_AC_AM_MAPPER_CACHE
{
  struct _dwg_object_object *parent;
  Dwg_AcAmMapperCacheImpl am;
} Dwg_Object_AC_AM_MAPPER_CACHE;

/* AcAmMasterViewDef */
typedef struct _dwg_object_AC_AM_MASTER_VIEW_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmMasterViewDefImpl am;
} Dwg_Object_AC_AM_MASTER_VIEW_DEF;

/* AcAmMVDdepMgr */
typedef struct _dwg_object_AC_AM_MVD_DEP_MGR
{
  struct _dwg_object_object *parent;
  Dwg_AcAmMVDdepMgrImpl am;
} Dwg_Object_AC_AM_MVD_DEP_MGR;

/* AcAmOverrideFilter */
typedef struct _dwg_object_AC_AM_OVERRIDE_FILTER
{
  struct _dwg_object_object *parent;
  Dwg_AcAmOverrideFilterImpl am;
} Dwg_Object_AC_AM_OVERRIDE_FILTER;

/* AcAmPropertiesOverride */
typedef struct _dwg_object_AC_AM_PROPS_OVERRIDE
{
  struct _dwg_object_object *parent;
  Dwg_AcAmPropertiesOverrideImpl am;
} Dwg_Object_AC_AM_PROPS_OVERRIDE;

/* AcAmShaftHideSituation */
typedef struct _dwg_object_AC_AM_SHAFT_HIDE_SITUATION
{
  struct _dwg_object_object *parent;
  Dwg_AcAmShaftHideSituationImpl am;
} Dwg_Object_AC_AM_SHAFT_HIDE_SITUATION;

/* AcAmStdpViewDef */
typedef struct _dwg_object_AC_AM_STDP_VIEW_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AcAmStdpViewDefImpl am;
} Dwg_Object_AC_AM_STDP_VIEW_DEF;

/* AcAmContextMgr */
typedef struct _dwg_object_AMCONTEXTMGR
{
  struct _dwg_object_object *parent;
  Dwg_AcAmContextMgrImpl am;
} Dwg_Object_AMCONTEXTMGR;

/* AmdtAcmWblockBomEntity */
typedef struct _dwg_entity_AMDTACMWBLOCKBOMENTITY
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtAcmWblockBomEntityImpl am;
} Dwg_Entity_AMDTACMWBLOCKBOMENTITY;

/* AmdtAnnotationLabel */
typedef struct _dwg_entity_AMDTANNOTATIONLABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtAnnotationLabelImpl am;
} Dwg_Entity_AMDTANNOTATIONLABEL;

/* AmdtDetailSym */
typedef struct _dwg_entity_AMDTDETAILSYM
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtDetailSymImpl am;
} Dwg_Entity_AMDTDETAILSYM;

/* AmdtDetailSymLabel */
typedef struct _dwg_entity_AMDTDETAILSYMLABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtDetailSymLabelImpl am;
} Dwg_Entity_AMDTDETAILSYMLABEL;

/* AmdtEdgeLibObject */
typedef struct _dwg_object_AMDTEDGELIBOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeLibObjectImpl am;
} Dwg_Object_AMDTEDGELIBOBJECT;

/* AmdtEdgeLibrary */
typedef struct _dwg_object_AMDTEDGELIBRARY
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeLibrary am;
} Dwg_Object_AMDTEDGELIBRARY;

/* AmdtEdgeStdDIN */
typedef struct _dwg_object_AMDTEDGESTANDARDDIN
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdDINImpl am;
} Dwg_Object_AMDTEDGESTANDARDDIN;

/* AmdtEdgeStdDIN13715 */
typedef struct _dwg_object_AMDTEDGESTANDARDDIN13715
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdDIN13715Impl am;
} Dwg_Object_AMDTEDGESTANDARDDIN13715;

/* AmdtEdgeStdGB */
typedef struct _dwg_object_AMDTEDGESTANDARDGB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdGBImpl am;
} Dwg_Object_AMDTEDGESTANDARDGB;

/* AmdtEdgeStdGOST */
typedef struct _dwg_object_AMDTEDGESTANDARDGOST
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdGOSTImpl am;
} Dwg_Object_AMDTEDGESTANDARDGOST;

/* AmdtEdgeStdGOST13715 */
typedef struct _dwg_object_AMDTEDGESTANDARDGOST13715
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdGOST13715Impl am;
} Dwg_Object_AMDTEDGESTANDARDGOST13715;

/* AmdtEdgeStdISO */
typedef struct _dwg_object_AMDTEDGESTANDARDISO
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdISOImpl am;
} Dwg_Object_AMDTEDGESTANDARDISO;

/* AmdtEdgeStdISO13715 */
typedef struct _dwg_object_AMDTEDGESTANDARDISO13715
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdISO13715Impl am;
} Dwg_Object_AMDTEDGESTANDARDISO13715;

/* AmdtEdgeStdJIS */
typedef struct _dwg_object_AMDTEDGESTANDARDJIS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtEdgeStdJISImpl am;
} Dwg_Object_AMDTEDGESTANDARDJIS;

/* AmdtEdge */
typedef struct _dwg_entity_AMDTEDGESYM
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtEdgeImpl am;
} Dwg_Entity_AMDTEDGESYM;

/* AmdtFCFLibObject */
typedef struct _dwg_object_AMDTFCFLIBOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AmdtFCFLibObjectImpl am;
} Dwg_Object_AMDTFCFLIBOBJECT;

/* AmdtFCFLibrary */
typedef struct _dwg_object_AMDTFCFLIBRARY
{
  struct _dwg_object_object *parent;
  Dwg_AmdtFCFLibrary am;
} Dwg_Object_AMDTFCFLIBRARY;

/* AmdtFormulaUpdateDispatcher */
typedef struct _dwg_object_AMDTFORMULAUPDATEDISPATCHER
{
  struct _dwg_object_object *parent;
  Dwg_AmdtFormulaUpdateDispatcherImpl am;
} Dwg_Object_AMDTFORMULAUPDATEDISPATCHER;

/* AmdtPartListGroupItem */
typedef struct _dwg_object_AMDTGROUPOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AmdtPartListGroupItemImpl am;
} Dwg_Object_AMDTGROUPOBJECT;

/* AmdtInternalReactor */
typedef struct _dwg_object_AMDTINTERNALREACTOR
{
  struct _dwg_object_object *parent;
  Dwg_AmdtInternalReactor am;
} Dwg_Object_AMDTINTERNALREACTOR;

/* AmdtItemFilter */
typedef struct _dwg_object_AMDTITEMFILTER
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterImpl am;
} Dwg_Object_AMDTITEMFILTER;

/* AmdtItemFilterBalloonedOnly */
typedef struct _dwg_object_AMDTITEMFILTERBALLOONEDONLY
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterBalloonedOnlyImpl am;
} Dwg_Object_AMDTITEMFILTERBALLOONEDONLY;

/* AmdtItemFilterCustom */
typedef struct _dwg_object_AMDTITEMFILTERCUSTOM
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterCustomImpl am;
} Dwg_Object_AMDTITEMFILTERCUSTOM;

/* AmdtItemFilterParts */
typedef struct _dwg_object_AMDTITEMFILTERPARTS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterPartsImpl am;
} Dwg_Object_AMDTITEMFILTERPARTS;

/* AmdtItemFilterStdParts */
typedef struct _dwg_object_AMDTITEMFILTERSTDPARTS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterStdPartsImpl am;
} Dwg_Object_AMDTITEMFILTERSTDPARTS;

/* AmdtJointLibObject */
typedef struct _dwg_object_AMDTJOINTLIBOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AmdtJointLibObjectImpl am;
} Dwg_Object_AMDTJOINTLIBOBJECT;

/* AmdtJointLibrary */
typedef struct _dwg_object_AMDTJOINTLIBRARY
{
  struct _dwg_object_object *parent;
  Dwg_AmdtJointLibrary am;
} Dwg_Object_AMDTJOINTLIBRARY;

/* AmdtNamedAttribute */
typedef struct _dwg_object_AMDTNAMEDATTR
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNamedAttributeImpl am;
} Dwg_Object_AMDTNAMEDATTR;

/* AmdtNote */
typedef struct _dwg_entity_AMDTNOTE
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtNoteImpl am;
} Dwg_Entity_AMDTNOTE;

/* AmdtNoteTemplateDB */
typedef struct _dwg_object_AMDTNOTETEMPLATEDB
{
  struct _dwg_object_object *parent;
  Dwg_AmdtNoteTemplateDBImpl am;
} Dwg_Object_AMDTNOTETEMPLATEDB;

/* AmdtItemFilterRange */
typedef struct _dwg_object_AMDTRANGEFLTR
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterRangeImpl am;
} Dwg_Object_AMDTRANGEFLTR;

/* AmdtSectionSym */
typedef struct _dwg_entity_AMDTSECTIONSYM
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtSectionSymImpl am;
} Dwg_Entity_AMDTSECTIONSYM;

/* AmdtSectionSymLabel */
typedef struct _dwg_entity_AMDTSECTIONSYMLABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AmdtSectionSymLabelImpl am;
} Dwg_Entity_AMDTSECTIONSYMLABEL;

/* AmdtItemFilterSheet */
typedef struct _dwg_object_AMDTSHEETFLTR
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterSheetImpl am;
} Dwg_Object_AMDTSHEETFLTR;

/* AmdtSurfProcess */
typedef struct _dwg_object_AMDTSURFPROCESS
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSurfProcessImpl am;
} Dwg_Object_AMDTSURFPROCESS;

/* AmdtSurfTextLibObject */
typedef struct _dwg_object_AMDTSURFTEXTLIBOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSurfTextLibObjectImpl am;
} Dwg_Object_AMDTSURFTEXTLIBOBJECT;

/* AmdtSurfTextLibrary */
typedef struct _dwg_object_AMDTSURFTEXTLIBRARY
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSurfTextLibrary am;
} Dwg_Object_AMDTSURFTEXTLIBRARY;

/* AmdtSystemAttribute */
typedef struct _dwg_object_AMDTSYSATTR
{
  struct _dwg_object_object *parent;
  Dwg_AmdtSystemAttributeImpl am;
} Dwg_Object_AMDTSYSATTR;

/* AmdtItemFilterView */
typedef struct _dwg_object_AMDTVIEWFLTR
{
  struct _dwg_object_object *parent;
  Dwg_AmdtItemFilterViewImpl am;
} Dwg_Object_AMDTVIEWFLTR;

/* AmdtWeldingLibObject */
typedef struct _dwg_object_AMDTWELDINGLIBOBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AmdtWeldingLibObjectImpl am;
} Dwg_Object_AMDTWELDINGLIBOBJECT;

/* AmdtWeldingLibrary */
typedef struct _dwg_object_AMDTWELDINGLIBRARY
{
  struct _dwg_object_object *parent;
  Dwg_AmdtWeldingLibrary am;
} Dwg_Object_AMDTWELDINGLIBRARY;

/* AmgCamSymDiagram */
typedef struct _dwg_entity_AMGCAMSYMDIAGRAM
{
  struct _dwg_object_entity *parent;
  Dwg_AmgCamSymDiagramImpl am;
} Dwg_Entity_AMGCAMSYMDIAGRAM;

/* AmgCamSymFlatCam */
typedef struct _dwg_entity_AMGCAMSYMFLATCAM
{
  struct _dwg_object_entity *parent;
  Dwg_AmgCamSymFlatCamImpl am;
} Dwg_Entity_AMGCAMSYMFLATCAM;

/* AmgCamSymFollower */
typedef struct _dwg_entity_AMGCAMSYMFOLLOWER
{
  struct _dwg_object_entity *parent;
  Dwg_AmgCamSymFollowerImpl am;
} Dwg_Entity_AMGCAMSYMFOLLOWER;

/* AmgCamSymTable */
typedef struct _dwg_entity_AMGCAMSYMTABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AmgCamSymTableImpl am;
} Dwg_Entity_AMGCAMSYMTABLE;

/* AmgObjPropCfg */
typedef struct _dwg_object_AMGOBJPROPCFG
{
  struct _dwg_object_object *parent;
  Dwg_AmgObjPropCfgImpl am;
} Dwg_Object_AMGOBJPROPCFG;

/* AmgSettingsObj */
typedef struct _dwg_object_AMGSETTINGSOBJ
{
  struct _dwg_object_object *parent;
  Dwg_AmgSettingsObjImpl am;
} Dwg_Object_AMGSETTINGSOBJ;

/* AmiMaster */
typedef struct _dwg_object_AMIMASTER
{
  struct _dwg_object_object *parent;
  Dwg_AmiMasterImpl am;
} Dwg_Object_AMIMASTER;

/* AcAdBullsEyeCl */
typedef struct _dwg_object_AM_ADCIRCTRLINE
{
  struct _dwg_object_object *parent;
  Dwg_AcAdBullsEyeClImpl am;
} Dwg_Object_AM_ADCIRCTRLINE;

/* AcAdLineCl */
typedef struct _dwg_object_AM_ADLINCTRLINE
{
  struct _dwg_object_object *parent;
  Dwg_AcAdLineClImpl am;
} Dwg_Object_AM_ADLINCTRLINE;

/* AcDmBaseView */
typedef struct _dwg_object_AM_BASE_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AcDmBaseViewImpl am;
} Dwg_Object_AM_BASE_VIEW;

/* AcDmBaseViewOr */
typedef struct _dwg_object_AM_BASE_VIEW_ORIENT
{
  struct _dwg_object_object *parent;
  Dwg_AcDmBaseViewOrImpl am;
} Dwg_Object_AM_BASE_VIEW_ORIENT;

/* AcDmClDflts */
typedef struct _dwg_object_AM_CLDFLTS
{
  struct _dwg_object_object *parent;
  Dwg_AcDmClDfltsImpl am;
} Dwg_Object_AM_CLDFLTS;

/* AcDmDwgMgr */
typedef struct _dwg_object_AM_DRAWING_MGR
{
  struct _dwg_object_object *parent;
  Dwg_AcDmDwgMgrImpl am;
} Dwg_Object_AM_DRAWING_MGR;

/* AcDmDwgMgrName */
typedef struct _dwg_object_AM_DWGMGR_NAME
{
  struct _dwg_object_object *parent;
  Dwg_AcDmDwgMgrNameImpl am;
} Dwg_Object_AM_DWGMGR_NAME;

/* AcDmDwgDocument */
typedef struct _dwg_object_AM_DWG_DOCUMENT
{
  struct _dwg_object_object *parent;
  Dwg_AcDmDwgDocumentImpl am;
} Dwg_Object_AM_DWG_DOCUMENT;

/* AcDmSheet */
typedef struct _dwg_object_AM_DWG_SHEET
{
  struct _dwg_object_object *parent;
  Dwg_AcDmSheetImpl am;
} Dwg_Object_AM_DWG_SHEET;

/* AcDmViewport */
typedef struct _dwg_object_AM_DWG_VIEWPORT
{
  struct _dwg_object_object *parent;
  Dwg_AcDmViewportImpl am;
} Dwg_Object_AM_DWG_VIEWPORT;

/* AcDmGrefAxisDef */
typedef struct _dwg_object_AM_GREF_AXIS
{
  struct _dwg_object_object *parent;
  Dwg_AcDmGrefAxisDefImpl am;
} Dwg_Object_AM_GREF_AXIS;

/* AcDmGrefPlnDef */
typedef struct _dwg_object_AM_GREF_PLANE
{
  struct _dwg_object_object *parent;
  Dwg_AcDmGrefPlnDefImpl am;
} Dwg_Object_AM_GREF_PLANE;

/* AcDmOrthoView */
typedef struct _dwg_object_AM_ORTHO_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AcDmOrthoViewImpl am;
} Dwg_Object_AM_ORTHO_VIEW;

/* AcDmOrthoViewOr */
typedef struct _dwg_object_AM_ORTHO_VIEW_ORIENT
{
  struct _dwg_object_object *parent;
  Dwg_AcDmOrthoViewOrImpl am;
} Dwg_Object_AM_ORTHO_VIEW_ORIENT;

/* AcDmViewDimDiameter */
typedef struct _dwg_object_AM_VIEWDIMDIAMETER
{
  struct _dwg_object_object *parent;
  Dwg_AcDmViewDimDiameterImpl am;
} Dwg_Object_AM_VIEWDIMDIAMETER;

/* AcDmViewDimLinear */
typedef struct _dwg_object_AM_VIEWDIMLINEAR
{
  struct _dwg_object_object *parent;
  Dwg_AcDmViewDimLinear am;
} Dwg_Object_AM_VIEWDIMLINEAR;

/* AcDmViewDimParMap */
typedef struct _dwg_object_AM_VIEWDIMPARMAP
{
  struct _dwg_object_object *parent;
  Dwg_AcDmViewDimParMapImpl am;
} Dwg_Object_AM_VIEWDIMPARMAP;

/* AcDmDwgViewDisplay */
typedef struct _dwg_object_AM_VIEW_DISPLAY
{
  struct _dwg_object_object *parent;
  Dwg_AcDmDwgViewDisplay am;
} Dwg_Object_AM_VIEW_DISPLAY;

/* AcDmSelectViewEntFilter */
typedef struct _dwg_object_AM_VIEW_SELECT_FILTER
{
  struct _dwg_object_object *parent;
  Dwg_AcDmSelectViewEntFilterImpl am;
} Dwg_Object_AM_VIEW_SELECT_FILTER;

/* AcDmViewAnnotAdapter */
typedef struct _dwg_object_AM_VWNOTEADAPTER
{
  struct _dwg_object_object *parent;
  Dwg_AcDmViewAnnotAdapterImpl am;
} Dwg_Object_AM_VWNOTEADAPTER;

/* StructBtnState */
typedef struct _dwg_object_CAMSSTRUCTBTNSTATE
{
  struct _dwg_object_object *parent;
  Dwg_StructBtnStateImpl am;
} Dwg_Object_CAMSSTRUCTBTNSTATE;

/* AcImStaticVarManager */
typedef struct _dwg_object_IM_STATIC_MAN
{
  struct _dwg_object_object *parent;
  Dwg_AcImStaticVarManagerImpl am;
} Dwg_Object_IM_STATIC_MAN;

/* MApiAmModule */
typedef struct _dwg_object_MAPIAMMODULE
{
  struct _dwg_object_object *parent;
  Dwg_MApiAmModuleImpl am;
} Dwg_Object_MAPIAMMODULE;

/* AmgNewParListFiler */
typedef struct _dwg_object_NEWSTDPARTPARLIST
{
  struct _dwg_object_object *parent;
  Dwg_AmgNewParListFiler am;
} Dwg_Object_NEWSTDPARTPARLIST;

/* AmgStdPart */
typedef struct _dwg_entity_STDPART2D
{
  struct _dwg_object_entity *parent;
  Dwg_AmgStdPart am;
} Dwg_Entity_STDPART2D;

/* AcImSysVar */
typedef struct _dwg_object_SYSTEM_VAR_BASE
{
  struct _dwg_object_object *parent;
  Dwg_AcImSysVarImpl am;
} Dwg_Object_SYSTEM_VAR_BASE;
/* End of the AM classes */

#endif /* DWG_AM_H */
