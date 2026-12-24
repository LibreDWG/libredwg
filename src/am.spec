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
 * am.spec: the specification of the AM classes, Mechanical.
 * At first every C++ class, as method per action, then the objects and
 * entities with the class which implements them.
 * Included by am.c, which has the macros. The structs are in dwg-am.h.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 */

DWG_AEC_CLASS (DbRef)
  FIELD_RCd (type, 0);
  if (_obj->type == 0)
    {
      FIELD_HANDLE (id, 4, 0);
    }
  if (_obj->type == 1)
    {
      FIELD_HANDLE (vdb_id, 5, 0);
      FIELD_T (handle, 0);
    }
  if (_obj->type == 2)
    {
      FIELD_T (handle_2, 0);
    }
  if (_obj->type == 3)
    {
      FIELD_T (handle_3, 0);
      FIELD_T (handle_3b, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMeObjectImpl)
  AEC_SUB (ref, DbRef);
  FIELD_RC (flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewAnnotationImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, DbRef);
  FIELD_B (unknown_58, 0);
  FIELD_B (unknown_59, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (DbRefAcMeValArray)
  FIELD_BL (count, 0);
  FIELD_BL (phys_length, 0);
  FIELD_BL (grow_length, 0);
  AEC_REPEAT (_obj->count, refs, Dwg_DbRefAcMeValArray_refs, i1)
      AEC_SUB (refs[i1].ref, DbRef);
  AEC_END_REPEAT (refs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmCtrlineImpl)
  AEC_BASE (AcDmViewAnnotationImpl);
  AEC_SUB (unknown_60, DbRefAcMeValArray);
  FIELD_RC (unknown_70, 0);
  FIELD_BD (unknown_78, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_B (unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAdCtrlineImpl)
  AEC_BASE (AcDmCtrlineImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAdBullsEyeClImpl_ObjectIdAndInt8)
  FIELD_RCd (type, 0);
  if (_obj->type == 0)
    {
      FIELD_HANDLE (id, 4, 0);
    }
  else
    {
      FIELD_HANDLE (vdb_id, 5, 0);
      FIELD_T (handle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfGeomImpl)
  FIELD_BS (rf_version, 0);
  if (_obj->rf_version < 1 || _obj->rf_version > 8)
    {
      AEC_UNSUPPORTED (AcRfGeomImpl, "AmdtAcRfVersion: unknown schema");
    }
  am_rfgeom_version = (BITCODE_BL)(_obj->rf_version);
  AEC_SUB (ent_res, DbRef);
  FIELD_BS (status, 0);
  if (_obj->status != 0)
    {
      AEC_UNSUPPORTED (AcRfGeomImpl, "AcRfGeomImpl: error status");
    }
  FIELD_BS (unknown_2a, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfInfPointImpl)
  AEC_BASE (AcRfGeomImpl);
  FIELD_3BD (point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointArcImpl_Nested2)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_UNSUPPORTED (AcRfPointArcImpl_Nested2, "AcRfGeom: nested too deep");
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointEllipseImpl_Nested2)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_UNSUPPORTED (AcRfPointEllipseImpl_Nested2, "AcRfGeom: nested too deep");
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointLineImpl_Nested2)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_UNSUPPORTED (AcRfPointLineImpl_Nested2, "AcRfGeom: nested too deep");
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointLnLnImpl_Nested2)
  AEC_BASE (AcRfInfPointImpl);
  FIELD_B (has_lines, 0);
  if (_obj->has_lines != 0)
    {
      AEC_UNSUPPORTED (AcRfPointLnLnImpl_Nested2, "AcRfGeom: nested too deep");
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointPolylineImpl)
  AEC_BASE (AcRfInfPointImpl);
  AEC_SUB (polyline, AcRfGeomImpl);
  FIELD_BL (unknown_78, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtRfGeomPartImpl)
  AEC_BASE (AcRfGeomImpl);
  FIELD_BS (part_version, 0);
  if (_obj->part_version < 92)
    {
      AEC_UNSUPPORTED (AmdtRfGeomPartImpl, "AmdtRfGeomPartImpl: version < 92");
    }
  AEC_SUB (path, DbRefAcMeValArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfGeom_Nested2)
  FIELD_T (class_name, 0);
  AEC_STREQ_FLAG (class_name_is_AcRfGeom, class_name, "AcRfGeom");
  if (_obj->class_name_is_AcRfGeom)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCurve, class_name, "AcRfCurve");
  if (_obj->class_name_is_AcRfCurve)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCircArc, class_name, "AcRfCircArc");
  if (_obj->class_name_is_AcRfCircArc)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfEllipse, class_name, "AcRfEllipse");
  if (_obj->class_name_is_AcRfEllipse)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfLine, class_name, "AcRfLine");
  if (_obj->class_name_is_AcRfLine)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPolyline, class_name, "AcRfPolyline");
  if (_obj->class_name_is_AcRfPolyline)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSplineCrv, class_name, "AcRfSplineCrv");
  if (_obj->class_name_is_AcRfSplineCrv)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPoint, class_name, "AcRfPoint");
  if (_obj->class_name_is_AcRfPoint)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSurface, class_name, "AcRfSurface");
  if (_obj->class_name_is_AcRfSurface)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCylinder, class_name, "AcRfCylinder");
  if (_obj->class_name_is_AcRfCylinder)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPlane, class_name, "AcRfPlane");
  if (_obj->class_name_is_AcRfPlane)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfInfPoint, class_name, "AcRfInfPoint");
  if (_obj->class_name_is_AcRfInfPoint)
    {
      AEC_SUB (inf_point, AcRfInfPointImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointArc, class_name, "AcRfPointArc");
  if (_obj->class_name_is_AcRfPointArc)
    {
      AEC_SUB (point_arc, AcRfPointArcImpl_Nested2);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointEllipse, class_name, "AcRfPointEllipse");
  if (_obj->class_name_is_AcRfPointEllipse)
    {
      AEC_SUB (point_ellipse, AcRfPointEllipseImpl_Nested2);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointLine, class_name, "AcRfPointLine");
  if (_obj->class_name_is_AcRfPointLine)
    {
      AEC_SUB (point_line, AcRfPointLineImpl_Nested2);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointLnLn, class_name, "AcRfPointLnLn");
  if (_obj->class_name_is_AcRfPointLnLn)
    {
      AEC_SUB (point_lnln, AcRfPointLnLnImpl_Nested2);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointPolyline, class_name, "AcRfPointPolyline");
  if (_obj->class_name_is_AcRfPointPolyline)
    {
      AEC_SUB (point_polyline, AcRfPointPolylineImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AmdtRfGeomPart, class_name, "AmdtRfGeomPart");
  if (_obj->class_name_is_AmdtRfGeomPart)
    {
      AEC_SUB (geom_part, AmdtRfGeomPartImpl);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointArcImpl_Nested)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_SUB (curve, AcRfGeom_Nested2);
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointEllipseImpl_Nested)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_SUB (curve, AcRfGeom_Nested2);
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointLineImpl_Nested)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_SUB (curve, AcRfGeom_Nested2);
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointLnLnImpl_Nested)
  AEC_BASE (AcRfInfPointImpl);
  FIELD_B (has_lines, 0);
  if (_obj->has_lines != 0)
    {
      AEC_SUB (line1, AcRfGeom_Nested2);
      AEC_SUB (line2, AcRfGeom_Nested2);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfGeom_Nested)
  FIELD_T (class_name, 0);
  AEC_STREQ_FLAG (class_name_is_AcRfGeom, class_name, "AcRfGeom");
  if (_obj->class_name_is_AcRfGeom)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCurve, class_name, "AcRfCurve");
  if (_obj->class_name_is_AcRfCurve)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCircArc, class_name, "AcRfCircArc");
  if (_obj->class_name_is_AcRfCircArc)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfEllipse, class_name, "AcRfEllipse");
  if (_obj->class_name_is_AcRfEllipse)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfLine, class_name, "AcRfLine");
  if (_obj->class_name_is_AcRfLine)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPolyline, class_name, "AcRfPolyline");
  if (_obj->class_name_is_AcRfPolyline)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSplineCrv, class_name, "AcRfSplineCrv");
  if (_obj->class_name_is_AcRfSplineCrv)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPoint, class_name, "AcRfPoint");
  if (_obj->class_name_is_AcRfPoint)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSurface, class_name, "AcRfSurface");
  if (_obj->class_name_is_AcRfSurface)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCylinder, class_name, "AcRfCylinder");
  if (_obj->class_name_is_AcRfCylinder)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPlane, class_name, "AcRfPlane");
  if (_obj->class_name_is_AcRfPlane)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfInfPoint, class_name, "AcRfInfPoint");
  if (_obj->class_name_is_AcRfInfPoint)
    {
      AEC_SUB (inf_point, AcRfInfPointImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointArc, class_name, "AcRfPointArc");
  if (_obj->class_name_is_AcRfPointArc)
    {
      AEC_SUB (point_arc, AcRfPointArcImpl_Nested);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointEllipse, class_name, "AcRfPointEllipse");
  if (_obj->class_name_is_AcRfPointEllipse)
    {
      AEC_SUB (point_ellipse, AcRfPointEllipseImpl_Nested);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointLine, class_name, "AcRfPointLine");
  if (_obj->class_name_is_AcRfPointLine)
    {
      AEC_SUB (point_line, AcRfPointLineImpl_Nested);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointLnLn, class_name, "AcRfPointLnLn");
  if (_obj->class_name_is_AcRfPointLnLn)
    {
      AEC_SUB (point_lnln, AcRfPointLnLnImpl_Nested);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointPolyline, class_name, "AcRfPointPolyline");
  if (_obj->class_name_is_AcRfPointPolyline)
    {
      AEC_SUB (point_polyline, AcRfPointPolylineImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AmdtRfGeomPart, class_name, "AmdtRfGeomPart");
  if (_obj->class_name_is_AmdtRfGeomPart)
    {
      AEC_SUB (geom_part, AmdtRfGeomPartImpl);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointArcImpl)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_SUB (curve, AcRfGeom_Nested);
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointEllipseImpl)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_SUB (curve, AcRfGeom_Nested);
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointLineImpl)
  AEC_BASE (AcRfInfPointImpl);
  if (am_rfgeom_version > 6)
    {
      FIELD_B (has_curve, 0);
      if (_obj->has_curve != 0)
        {
          AEC_SUB (curve, AcRfGeom_Nested);
        }
      FIELD_BL (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPointLnLnImpl)
  AEC_BASE (AcRfInfPointImpl);
  FIELD_B (has_lines, 0);
  if (_obj->has_lines != 0)
    {
      AEC_SUB (line1, AcRfGeom_Nested);
      AEC_SUB (line2, AcRfGeom_Nested);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfGeom)
  AM_SUBCLASS (AcRfGeom)
  FIELD_T (class_name, 0);
  AEC_STREQ_FLAG (class_name_is_AcRfGeom, class_name, "AcRfGeom");
  if (_obj->class_name_is_AcRfGeom)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCurve, class_name, "AcRfCurve");
  if (_obj->class_name_is_AcRfCurve)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCircArc, class_name, "AcRfCircArc");
  if (_obj->class_name_is_AcRfCircArc)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfEllipse, class_name, "AcRfEllipse");
  if (_obj->class_name_is_AcRfEllipse)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfLine, class_name, "AcRfLine");
  if (_obj->class_name_is_AcRfLine)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPolyline, class_name, "AcRfPolyline");
  if (_obj->class_name_is_AcRfPolyline)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSplineCrv, class_name, "AcRfSplineCrv");
  if (_obj->class_name_is_AcRfSplineCrv)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPoint, class_name, "AcRfPoint");
  if (_obj->class_name_is_AcRfPoint)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSurface, class_name, "AcRfSurface");
  if (_obj->class_name_is_AcRfSurface)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCylinder, class_name, "AcRfCylinder");
  if (_obj->class_name_is_AcRfCylinder)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPlane, class_name, "AcRfPlane");
  if (_obj->class_name_is_AcRfPlane)
    {
      AEC_SUB (geom, AcRfGeomImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfInfPoint, class_name, "AcRfInfPoint");
  if (_obj->class_name_is_AcRfInfPoint)
    {
      AEC_SUB (inf_point, AcRfInfPointImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointArc, class_name, "AcRfPointArc");
  if (_obj->class_name_is_AcRfPointArc)
    {
      AEC_SUB (point_arc, AcRfPointArcImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointEllipse, class_name, "AcRfPointEllipse");
  if (_obj->class_name_is_AcRfPointEllipse)
    {
      AEC_SUB (point_ellipse, AcRfPointEllipseImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointLine, class_name, "AcRfPointLine");
  if (_obj->class_name_is_AcRfPointLine)
    {
      AEC_SUB (point_line, AcRfPointLineImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointLnLn, class_name, "AcRfPointLnLn");
  if (_obj->class_name_is_AcRfPointLnLn)
    {
      AEC_SUB (point_lnln, AcRfPointLnLnImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointPolyline, class_name, "AcRfPointPolyline");
  if (_obj->class_name_is_AcRfPointPolyline)
    {
      AEC_SUB (point_polyline, AcRfPointPolylineImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AmdtRfGeomPart, class_name, "AmdtRfGeomPart");
  if (_obj->class_name_is_AmdtRfGeomPart)
    {
      AEC_SUB (geom_part, AmdtRfGeomPartImpl);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAdBullsEyeClImpl)
  AEC_BASE (AcAdCtrlineImpl);
  AEC_SUB (unknown_90, AcAdBullsEyeClImpl_ObjectIdAndInt8);
  FIELD_B (unknown_a8, 0);
  FIELD_B (unknown_a9, 0);
  FIELD_BL (num_ids, 0);
  FIELD_BL (ids_phys_length, 0);
  FIELD_BL (ids_grow_length, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcAdBullsEyeClImpl_ids, i1)
      AEC_SUB (ids[i1].id, AcAdBullsEyeClImpl_ObjectIdAndInt8);
  AEC_END_REPEAT (ids)
  FIELD_RC (unknown_c0, 0);
  FIELD_BD (unknown_c8, 0);
  FIELD_BD (unknown_d0, 0);
  FIELD_B (unknown_d8, 0);
  FIELD_BL (unknown_dc, 0);
  AEC_SUB (unknown_e0, AcAdBullsEyeClImpl_ObjectIdAndInt8);
  FIELD_BL (unknown_f8, 0);
  FIELD_BL (unknown_fc, 0);
  FIELD_BL (unknown_100, 0);
  FIELD_BL (unknown_104, 0);
  FIELD_B (unknown_108, 0);
  FIELD_B (unknown_109, 0);
  AEC_SUB (unknown_110, AcAdBullsEyeClImpl_ObjectIdAndInt8);
  FIELD_B (unknown_128, 0);
  AEC_SUB (geom, AcRfGeom);
  FIELD_3BD (unknown_138, 0);
  FIELD_3BD (unknown_150, 0);
  FIELD_BD (unknown_168, 0);
  FIELD_B (unknown_170, 0);
  FIELD_BD (unknown_178, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAdLineClImpl_ObjectIdAndInt8)
  FIELD_RCd (type, 0);
  if (_obj->type == 0)
    {
      FIELD_HANDLE (id, 4, 0);
    }
  else
    {
      FIELD_HANDLE (vdb_id, 5, 0);
      FIELD_T (handle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAdLineClImpl)
  AEC_BASE (AcAdCtrlineImpl);
  AEC_SUB (unknown_90, AcAdLineClImpl_ObjectIdAndInt8);
  FIELD_B (unknown_a8, 0);
  FIELD_B (unknown_a9, 0);
  FIELD_BL (num_ids, 0);
  FIELD_BL (ids_phys_length, 0);
  FIELD_BL (ids_grow_length, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcAdLineClImpl_ids, i1)
      AEC_SUB (ids[i1].id, AcAdLineClImpl_ObjectIdAndInt8);
  AEC_END_REPEAT (ids)
  FIELD_RC (unknown_c0, 0);
  FIELD_BD (unknown_c8, 0);
  FIELD_BD (unknown_d0, 0);
  FIELD_B (unknown_d8, 0);
  FIELD_BL (unknown_dc, 0);
  AEC_SUB (unknown_e0, AcAdLineClImpl_ObjectIdAndInt8);
  FIELD_BL (unknown_f8, 0);
  FIELD_BL (unknown_fc, 0);
  FIELD_BL (unknown_100, 0);
  FIELD_BL (unknown_104, 0);
  FIELD_B (unknown_108, 0);
  FIELD_B (unknown_109, 0);
  AEC_SUB (unknown_110, AcAdLineClImpl_ObjectIdAndInt8);
  FIELD_B (unknown_128, 0);
  AEC_SUB (geom, AcRfGeom);
  FIELD_3BD (unknown_138, 0);
  FIELD_3BD (unknown_150, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMeDGrNodeImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (predecessors, DbRefAcMeValArray);
  AEC_SUB (successors, DbRefAcMeValArray);
  FIELD_BS (unknown_58, 0);
  FIELD_BS (unknown_5a, 0);
  FIELD_BL (node_flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAm2dStructureNodeImpl)
  AEC_BASE (AcMeDGrNodeImpl);
  FIELD_RC (has_name, 0);
  if (_obj->has_name != 0)
    {
      FIELD_T (name, 0);
      AEC_STREQ_FLAG (name_is_MVD, name, "MVD");
      if (_obj->name_is_MVD)
        {
          am_2dnode_is_mvd = (1) ? 1 : 0;
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (DbRefAcMeValList)
  FIELD_BL (num_refs, 0);
  AEC_REPEAT (_obj->num_refs, refs, Dwg_DbRefAcMeValList_refs, i1)
      AEC_SUB (refs[i1].ref, DbRef);
  AEC_END_REPEAT (refs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmGeomPath)
  AEC_SUB (path, DbRefAcMeValList);
  AEC_SUB (ref, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmGeomMapper)
  AEC_SUB (path, AcAmGeomPath);
  AEC_SUB (refs_28, DbRefAcMeValArray);
  AEC_SUB (refs_38, DbRefAcMeValArray);
  FIELD_BL (flags, 0);
  FIELD_BL (overridden_props, 0);
  AEC_SUB (refs_50, DbRefAcMeValArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmIdMapping)
  if (am_schema > 0x32)
    {
      FIELD_B (is_dbref, 0);
    }
  FIELD_BL (num_pairs, 0);
  if (am_schema > 0x32 && _obj->is_dbref != 0)
    {
      AEC_REPEAT (_obj->num_pairs, ref_pairs, Dwg_AcAmIdMapping_ref_pairs, i1)
          AEC_SUB (ref_pairs[i1].key_ref, DbRef);
          AEC_SUB (ref_pairs[i1].value_ref, DbRef);
      AEC_END_REPEAT (ref_pairs)
    }
  else
    {
      AEC_REPEAT (_obj->num_pairs, pairs, Dwg_AcAmIdMapping_pairs, i1)
          FIELD_HANDLE (pairs[i1].key, 4, 0);
          FIELD_HANDLE (pairs[i1].value, 4, 0);
      AEC_END_REPEAT (pairs)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmBasicViewDefImpl)
  AEC_BASE (AcAm2dStructureNodeImpl);
  if (am_schema > 0x35)
    {
      FIELD_HANDLE (unknown_88, 5, 0);
    }
  else
    {
      FIELD_BL (num_mappers, 0);
      AEC_REPEAT (_obj->num_mappers, mappers, Dwg_AcAmBasicViewDefImpl_mappers, i1)
          AEC_SUB (mappers[i1].mapper, AcAmGeomMapper);
      AEC_END_REPEAT (mappers)
    }
  FIELD_HANDLE (unknown_90, 5, 0);
  if (am_2dnode_is_mvd)
    {
      FIELD_HANDLE (unknown_98_soft, 4, 0);
    }
  else
    {
      FIELD_HANDLE (unknown_98, 5, 0);
    }
  FIELD_BL (unknown_80, 0);
  FIELD_BL (unknown_84, 0);
  AEC_SUB (id_mapping, AcAmIdMapping);
  AEC_SUB (refs_d0, DbRefAcMeValArray);
  if (am_schema > 0x31)
    {
      FIELD_BL (view_type, 0);
    }
  else
    {
      FIELD_B (view_type_b, 0);
    }
  FIELD_B (has_guid, 0);
  if (_obj->has_guid != 0)
    {
      FIELD_BINARY (guid, 16, 0);
    }
  if (am_schema > 0x2f)
    {
      AEC_SUB (ref_f0, DbRef);
      AEC_SUB (ref_110, DbRef);
    }
  if (am_schema > 0x37)
    {
      FIELD_BINARY (guid_130, 16, 0);
    }
  else
    {
      if (am_schema > 0x34)
        {
          FIELD_BL (unknown_old_id, 0);
        }
    }
  if (am_schema > 0x3a)
    {
      AEC_SUB (refs_138, DbRefAcMeValArray);
    }
  if (am_schema > 0x49 && _obj->view_type == 12)
    {
      FIELD_HANDLE (annot_view_std_id, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmBasicViewImpl_AcAmLabelData)
  AEC_SUB (ref, DbRef);
  FIELD_B (unknown_20, 0);
  FIELD_3BD (unknown_28, 0);
  FIELD_3BD (unknown_40, 0);
  if (am_schema < 0x46 || am_schema > 0x48)
    {
      FIELD_BL (unknown_58, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMeDBString)
  FIELD_RC (is_set, 0);
  if (_obj->is_set != 0)
    {
      FIELD_T (text, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmBasicViewImpl)
  AEC_BASE (AcAm2dStructureNodeImpl);
  AEC_REPEAT (16, matrix, Dwg_AcAmBasicViewImpl_matrix, i1)
      FIELD_BD (matrix[i1].entry, 0);
  AEC_END_REPEAT (matrix)
  AEC_SUB (ref_100, DbRef);
  AEC_SUB (id_mapping, AcAmIdMapping);
  AEC_SUB (refs_148, DbRefAcMeValArray);
  AEC_SUB (refs_158, DbRefAcMeValList);
  AEC_SUB (ref_160, DbRef);
  FIELD_B (has_guid, 0);
  if (_obj->has_guid != 0)
    {
      FIELD_BINARY (guid, 16, 0);
    }
  FIELD_3BD (unknown_190, 0);
  if (am_schema > 0x37)
    {
      FIELD_BINARY (guid_1a8, 16, 0);
    }
  else
    {
      if (am_schema > 0x34)
        {
          FIELD_BL (unknown_old_id, 0);
        }
    }
  if (am_schema > 0x41)
    {
      FIELD_BL (view_type, 0);
    }
  if (am_schema > 0x42)
    {
      FIELD_HANDLE (owning_def, 4, 0);
    }
  if (am_schema > 0x44 && _obj->view_type == 3)
    {
      AEC_SUB (label_data, AcAmBasicViewImpl_AcAmLabelData);
    }
  if (am_schema > 0x4c)
    {
      AEC_SUB (scale_string, AcMeDBString);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (DbRefAcMeValSet)
  FIELD_BL (unknown_0, 0);
  AEC_SUB (array, DbRefAcMeValArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompDefImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (name, AcMeDBString);
  FIELD_BL (properties, 0);
  FIELD_B (is_solution_up_to_date, 0);
  AEC_SUB (ref_58, DbRef);
  AEC_SUB (refs_78, DbRefAcMeValSet);
  AEC_SUB (refs_90, DbRefAcMeValList);
  AEC_SUB (ref_98, DbRef);
  if (am_schema > 0x29)
    {
      AEC_SUB (refs_b8, DbRefAcMeValSet);
      AEC_SUB (refs_d0, DbRefAcMeValList);
      FIELD_B (has_guid, 0);
      if (_obj->has_guid != 0)
        {
          FIELD_BINARY (guid, 16, 0);
        }
      if (am_schema > 0x34)
        {
          FIELD_RC (phantom_state, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompDefMgrImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (ref_38, DbRef);
  AEC_SUB (refs_58, DbRefAcMeValSet);
  AEC_SUB (refs_70, DbRefAcMeValSet);
  if (am_schema > 0x29)
    {
      AEC_SUB (refs_88, DbRefAcMeValSet);
    }
  if (am_schema > 0x2b)
    {
      FIELD_BL (unknown_a0, 0);
    }
  if (am_schema > 0x33)
    {
      FIELD_BINARY (guid, 16, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompEntImpl)
  AEC_SUB (comp, DbRef);
  AEC_SUB (refs_28, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompEntCloneImpl)
  AEC_BASE (AcAmCompEntImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (name, AcMeDBString);
  FIELD_BL (flags, 0);
  FIELD_B (unknown_54, 0);
  FIELD_B (unknown_55, 0);
  AEC_SUB (ref_58, DbRef);
  AEC_SUB (ref_78, DbRef);
  AEC_SUB (ref_98, DbRef);
  AEC_SUB (ref_b8, DbRef);
  AEC_SUB (ref_d8, DbRef);
  AEC_SUB (ref_f8, DbRef);
  AEC_SUB (refs_118, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompViewDefImpl)
  AEC_BASE (AcAmBasicViewDefImpl);
  AEC_SUB (comp_def, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmCompViewImpl)
  AEC_BASE (AcAmBasicViewImpl);
  AEC_SUB (comp, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmHideSituationImpl_ResBufChain)
  AEC_REPEAT_UNTIL (resbufs, num_resbufs, Dwg_AcAmHideSituationImpl_ResBufChain_resbufs, i1)
      FIELD_BS (resbufs[i1].restype, 0);
      AEC_UNTIL_IF (resbufs[i1].is_end, _obj->resbufs[i1].restype == 5000);
      if (_obj->resbufs[i1].restype == 5005)
        {
          FIELD_T (resbufs[i1].string, 0);
        }
  AEC_END_REPEAT_UNTIL (resbufs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmComplexHideSituationImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_RCd (unknown_38_type, 0);
  FIELD_HANDLE (unknown_38, 4, 0);
  FIELD_RC (has_unknown_48, 0);
  if (_obj->has_unknown_48 != 0)
    {
      FIELD_T (unknown_48, 0);
    }
  FIELD_RC (has_unknown_58, 0);
  if (_obj->has_unknown_58 != 0)
    {
      FIELD_T (unknown_58, 0);
    }
  FIELD_BS (unknown_60, 0);
  AEC_SUB (resbufs, AcAmHideSituationImpl_ResBufChain);
  FIELD_BL (unknown_70, 0);
  FIELD_RC (unknown_74, 0);
  FIELD_RC (unknown_75, 0);
  FIELD_BL (unknown_78, 0);
  FIELD_BL (num_ids, 0);
  FIELD_BL (unknown_7c, 0);
  FIELD_BL (unknown_80, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcAmComplexHideSituationImpl_ids, i1)
      FIELD_RCd (ids[i1].id_type, 0);
      FIELD_HANDLE (ids[i1].id, 4, 0);
  AEC_END_REPEAT (ids)
  FIELD_BL (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmContextImpl_AcAmContextData)
  FIELD_3BD (unknown_0, 0);
  FIELD_3BD (unknown_18, 0);
  FIELD_3BD (unknown_30, 0);
  FIELD_3BD (unknown_48, 0);
  FIELD_3BD (unknown_60, 0);
  FIELD_3BD (unknown_78, 0);
  FIELD_3BD (unknown_90, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_BD (unknown_b0, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_BD (unknown_c0, 0);
  FIELD_BD (unknown_c8, 0);
  FIELD_BS (unknown_d0, 0);
  FIELD_3BD (unknown_d8, 0);
  FIELD_3BD (unknown_f0, 0);
  FIELD_3BD (unknown_108, 0);
  FIELD_RC (has_unknown_128, 0);
  if (_obj->has_unknown_128 == 1)
    {
      FIELD_T (unknown_128, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmContextImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (ref_38, DbRef);
  AEC_SUB (ref_58, DbRef);
  FIELD_BL (has_data, 0);
  if (_obj->has_data == 1)
    {
      AEC_SUB (data, AcAmContextImpl_AcAmContextData);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmContextMgrImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (refs_38, DbRefAcMeValSet);
  AEC_SUB (ref_50, DbRef);
  AEC_SUB (ref_70, DbRef);
  AEC_SUB (ref_90, DbRef);
  AEC_SUB (ref_b0, DbRef);
  AEC_SUB (ref_d0, DbRef);
  AEC_SUB (refs_f0, DbRefAcMeValSet);
  AEC_SUB (refs_108, DbRefAcMeValArray);
  AEC_SUB (refs_118, DbRefAcMeValArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmContextModelerImpl)
  AEC_BASE (AcAmContextImpl);
  AEC_SUB (refs_1b0, DbRefAcMeValSet);
  AEC_SUB (refs_1c8, DbRefAcMeValSet);
  FIELD_B (unknown_1f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmDetailViewDefImpl)
  AEC_BASE (AcAmBasicViewDefImpl);
  FIELD_BS (unknown_150, 0);
  FIELD_RCd (unknown_158_type, 0);
  FIELD_HANDLE (unknown_158, 4, 0);
  FIELD_RCd (unknown_160_type, 0);
  FIELD_HANDLE (unknown_160, 4, 0);
  FIELD_BL (unknown_168, 0);
  FIELD_BL (unknown_16c, 0);
  FIELD_BL (unknown_170, 0);
  FIELD_BL (unknown_174, 0);
  FIELD_BL (unknown_178, 0);
  FIELD_BL (unknown_17c, 0);
  FIELD_BL (unknown_180, 0);
  FIELD_BL (unknown_184, 0);
  FIELD_BL (unknown_188, 0);
  FIELD_BL (unknown_18c, 0);
  FIELD_BL (unknown_190, 0);
  FIELD_BL (unknown_194, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmDetailViewImpl)
  AEC_BASE (AcAmBasicViewImpl);
  FIELD_BS (unknown_238, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmFileLink2d)
  AEC_SUB (ref_0, DbRef);
  AEC_SUB (ref_20, DbRef);
  AEC_SUB (refs_40, DbRefAcMeValArray);
  AEC_SUB (refs_50, DbRefAcMeValArray);
  FIELD_BINARY (guid, 16, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmGrCompDefImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_HANDLE (block_table_record, 5, 0);
  AEC_SUB (ref_40, DbRef);
  AEC_SUB (ref_60, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmHideSituationImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BL (num_paths_38, 0);
  AEC_REPEAT (_obj->num_paths_38, paths_38, Dwg_AcAmHideSituationImpl_paths_38, i1)
      AEC_SUB (paths_38[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_38)
  FIELD_BL (num_paths_40, 0);
  AEC_REPEAT (_obj->num_paths_40, paths_40, Dwg_AcAmHideSituationImpl_paths_40, i1)
      AEC_SUB (paths_40[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_40)
  FIELD_BL (num_paths_48, 0);
  AEC_REPEAT (_obj->num_paths_48, paths_48, Dwg_AcAmHideSituationImpl_paths_48, i1)
      AEC_SUB (paths_48[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_48)
  FIELD_BL (num_paths_50, 0);
  AEC_REPEAT (_obj->num_paths_50, paths_50, Dwg_AcAmHideSituationImpl_paths_50, i1)
      AEC_SUB (paths_50[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_50)
  AEC_SUB (ref_68, DbRef);
  AEC_SUB (unknown_88, AcMeDBString);
  AEC_SUB (unknown_a0, AcMeDBString);
  FIELD_BS (chain_version, 0);
  if (_obj->chain_version < 2)
    {
      AEC_SUB (resbufs, AcAmHideSituationImpl_ResBufChain);
      FIELD_BL (unknown_164, 0);
      AEC_SUB (unknown_168, AcMeDBString);
      AEC_SUB (unknown_180, AcMeDBString);
    }
  FIELD_BL (unknown_b8, 0);
  AEC_SUB (refs_c0, DbRefAcMeValArray);
  AEC_SUB (ref_d0, DbRef);
  FIELD_BL (unknown_bc, 0);
  FIELD_BL (num_paths_58, 0);
  AEC_REPEAT (_obj->num_paths_58, paths_58, Dwg_AcAmHideSituationImpl_paths_58, i1)
      AEC_SUB (paths_58[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_58)
  FIELD_BL (num_path_groups, 0);
  AEC_REPEAT (_obj->num_path_groups, path_groups, Dwg_AcAmHideSituationImpl_path_groups, i1)
      FIELD_BL (path_groups[i1].key, 0);
      FIELD_BL (path_groups[i1].num_group_paths, 0);
      AEC_REPEAT (_obj->path_groups[i1].num_group_paths, path_groups[i1].group_paths, Dwg_AcAmHideSituationImpl_group_paths, i2)
          AEC_SUB (path_groups[i1].group_paths[i2].path, AcAmGeomPath);
      AEC_END_REPEAT (path_groups[i1].group_paths)
  AEC_END_REPEAT (path_groups)
  AEC_SUB (ref_f0, DbRef);
  AEC_SUB (unknown_110, AcMeDBString);
  AEC_SUB (unknown_128, AcMeDBString);
  FIELD_BL (num_paths_140, 0);
  AEC_REPEAT (_obj->num_paths_140, paths_140, Dwg_AcAmHideSituationImpl_paths_140, i1)
      AEC_SUB (paths_140[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_140)
  FIELD_BL (num_paths_148, 0);
  AEC_REPEAT (_obj->num_paths_148, paths_148, Dwg_AcAmHideSituationImpl_paths_148, i1)
      AEC_SUB (paths_148[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_148)
  FIELD_BL (num_paths_150, 0);
  AEC_REPEAT (_obj->num_paths_150, paths_150, Dwg_AcAmHideSituationImpl_paths_150, i1)
      AEC_SUB (paths_150[i1].path, AcAmGeomPath);
  AEC_END_REPEAT (paths_150)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMeDGraphImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (nodes, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmMVDdepMgrImpl)
  AEC_BASE (AcMeDGraphImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmMapperCacheImpl)
  AEC_BASE (AcMeObjectImpl);
  if (am_schema > 0x36)
    {
      AEC_SUB (ref_38, DbRef);
    }
  FIELD_BL (num_mappers, 0);
  AEC_REPEAT (_obj->num_mappers, mappers, Dwg_AcAmMapperCacheImpl_mappers, i1)
      AEC_SUB (mappers[i1].mapper, AcAmGeomMapper);
  AEC_END_REPEAT (mappers)
  if (am_schema > 0x41)
    {
      FIELD_BL (properties, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmMasterViewDefImpl_MVDInternalStruct)
  AEC_SUB (path, DbRefAcMeValList);
  AEC_SUB (ref_8, DbRef);
  AEC_SUB (ref_28, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmMasterViewDefImpl)
  AEC_BASE (AcAmBasicViewDefImpl);
  AEC_SUB (refs_150, DbRefAcMeValSet);
  AEC_SUB (ref_168, DbRef);
  FIELD_BL (num_structs, 0);
  AEC_REPEAT (_obj->num_structs, structs, Dwg_AcAmMasterViewDefImpl_structs, i1)
      AEC_SUB (structs[i1].struct_, AcAmMasterViewDefImpl_MVDInternalStruct);
  AEC_END_REPEAT (structs)
  if (am_schema > 0x42)
    {
      FIELD_BL (num_def_spaces, 0);
      AEC_REPEAT (_obj->num_def_spaces, def_spaces, Dwg_AcAmMasterViewDefImpl_def_spaces, i1)
          FIELD_HANDLE (def_spaces[i1].unknown_0, 5, 0);
          FIELD_HANDLE (def_spaces[i1].unknown_8, 5, 0);
          FIELD_HANDLE (def_spaces[i1].unknown_10, 4, 0);
          AEC_SUB (def_spaces[i1].id_mapping, AcAmIdMapping);
      AEC_END_REPEAT (def_spaces)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmOverrideFilterImpl_FilterInternalStruct)
  FIELD_BL (unknown_0, 0);
  FIELD_CMC (color, 0);
  FIELD_BS (unknown_28, 0);
  FIELD_HANDLE (unknown_30, 5, 0);
  FIELD_HANDLE (unknown_38, 5, 0);
  AEC_SUB (unknown_40, AcMeDBString);
  AEC_SUB (unknown_58, AcMeDBString);
  AEC_SUB (ref_88, DbRef);
  AEC_SUB (unknown_70, AcMeDBString);
  if (am_schema >= 0x2f)
    {
      FIELD_BS (num_pairs, 0);
      AEC_REPEAT (_obj->num_pairs, pairs, Dwg_AcAmOverrideFilterImpl_FilterInternalStruct_pairs, i1)
          FIELD_BL (pairs[i1].second, 0);
          FIELD_BL (pairs[i1].first, 0);
      AEC_END_REPEAT (pairs)
      FIELD_BS (unknown_b0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmOverrideFilterImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, AcMeDBString);
  AEC_SUB (unknown_50, AcMeDBString);
  AEC_SUB (filter_68, AcAmOverrideFilterImpl_FilterInternalStruct);
  AEC_SUB (filter_120, AcAmOverrideFilterImpl_FilterInternalStruct);
  AEC_SUB (ref_1d8, DbRef);
  FIELD_B (unknown_1f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmProjectImpl)
  FIELD_RC (major, 0);
  FIELD_RC (minor, 0);
  FIELD_RC (release, 0);
  FIELD_BS (build, 0);
  am_schema = (BITCODE_BL)(_obj->build);
  AEC_SUB (ref_18, DbRef);
  AEC_SUB (ref_38, DbRef);
  AEC_SUB (ref_58, DbRef);
  AEC_SUB (ref_78, DbRef);
  if (_obj->build > 0x32)
    {
      AEC_SUB (ref_98, DbRef);
      AEC_SUB (ref_b8, DbRef);
    }
  if (_obj->build > 13)
    {
      AEC_SUB (ref_d8, DbRef);
      AEC_SUB (ref_f8, DbRef);
    }
  if (_obj->build >= 0x15 && _obj->build <= 0x1b)
    {
      FIELD_BL (unknown_120, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmPropertiesOverrideImpl_ObjectIdAndInt8)
  FIELD_RCd (type, 0);
  if (_obj->type == 0)
    {
      FIELD_HANDLE (id, 4, 0);
    }
  else
    {
      FIELD_HANDLE (vdb_id, 5, 0);
      FIELD_T (handle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmPropertiesOverrideImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_RC (unknown_38, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BL (num_ids_48, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
  AEC_REPEAT (_obj->num_ids_48, ids_48, Dwg_AcAmPropertiesOverrideImpl_ids_48, i1)
      AEC_SUB (ids_48[i1].id, AcAmPropertiesOverrideImpl_ObjectIdAndInt8);
  AEC_END_REPEAT (ids_48)
  FIELD_BL (unknown_50, 0);
  FIELD_BL (num_ids_60, 0);
  FIELD_BL (unknown_54, 0);
  FIELD_BL (unknown_58, 0);
  AEC_REPEAT (_obj->num_ids_60, ids_60, Dwg_AcAmPropertiesOverrideImpl_ids_60, i1)
      AEC_SUB (ids_60[i1].id, AcAmPropertiesOverrideImpl_ObjectIdAndInt8);
  AEC_END_REPEAT (ids_60)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmShaftCompDefImpl)
  AEC_BASE (AcAmCompDefImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmShaftHideSituationImpl_HideSituationInternal3)
  FIELD_BS (unknown_28, 0);
  AEC_SUB (path, AcAmGeomPath);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmShaftHideSituationImpl)
  AEC_BASE (AcAmHideSituationImpl);
  FIELD_BL (unknown_19c, 0);
  FIELD_BL (unknown_1a0, 0);
  FIELD_BS (unknown_1a4, 0);
  AEC_SUB (resbufs_1a8, AcAmHideSituationImpl_ResBufChain);
  FIELD_BL (unknown_1b0, 0);
  FIELD_RC (unknown_1b4, 0);
  FIELD_RC (unknown_1b5, 0);
  FIELD_BL (unknown_1b8, 0);
  FIELD_BS (unknown_1bc, 0);
  AEC_SUB (resbufs_1c0, AcAmHideSituationImpl_ResBufChain);
  FIELD_BL (unknown_1c8, 0);
  FIELD_RC (unknown_1cc, 0);
  FIELD_RC (unknown_1cd, 0);
  FIELD_BL (num_internals, 0);
  AEC_REPEAT (_obj->num_internals, internals, Dwg_AcAmShaftHideSituationImpl_internals, i1)
      AEC_SUB (internals[i1].internal, AcAmShaftHideSituationImpl_HideSituationInternal3);
  AEC_END_REPEAT (internals)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmStdpCompDefImpl_InternalStruct3)
  FIELD_T (name, 0);
  FIELD_BL (unknown_10, 0);
  FIELD_BL (type, 0);
  if ((_obj->type & 15) == 1 || _obj->type == 5)
    {
      FIELD_BL (int_value, 0);
    }
  if ((_obj->type & 15) == 3)
    {
      FIELD_BD (double_value, 0);
    }
  if ((_obj->type & 15) == 4)
    {
      FIELD_T (string_value, 0);
    }
  if (_obj->type == 6)
    {
      FIELD_3BD (point_value, 0);
    }
  if (_obj->type == 7)
    {
      FIELD_3BD (vector_value, 0);
    }
  if ((_obj->type & 15) == 8)
    {
      FIELD_BL (num_values, 0);
      AEC_REPEAT (_obj->num_values, values, Dwg_AcAmStdpCompDefImpl_InternalStruct3_values, i1)
          AEC_SUB_REC (values[i1].value, AcAmStdpCompDefImpl_InternalStruct3);
      AEC_END_REPEAT (values)
    }
  if (_obj->type == 10)
    {
      FIELD_BINARY (bytes_value, 16, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmStdpCompDefImpl)
  AEC_BASE (AcAmCompDefImpl);
  FIELD_BL (unknown_ec, 0);
  FIELD_BS (unknown_f0, 0);
  FIELD_RC (unknown_f2, 0);
  FIELD_BS (unknown_f4, 0);
  FIELD_T (unknown_f8, 0);
  FIELD_BL (num_values, 0);
  AEC_REPEAT (_obj->num_values, values, Dwg_AcAmStdpCompDefImpl_values, i1)
      AEC_SUB (values[i1].value, AcAmStdpCompDefImpl_InternalStruct3);
  AEC_END_REPEAT (values)
  FIELD_RC (has_unknown_110, 0);
  if (_obj->has_unknown_110 != 0)
    {
      FIELD_T (unknown_110, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmStdpViewDefImpl)
  AEC_BASE (AcAmCompViewDefImpl);
  FIELD_RC (has_unknown_178, 0);
  if (_obj->has_unknown_178 != 0)
    {
      FIELD_T (unknown_178, 0);
    }
  FIELD_B (unknown_180, 0);
  FIELD_BL (unknown_184, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmXrefMgr2dImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BL (num_links, 0);
  AEC_REPEAT (_obj->num_links, links, Dwg_AcAmXrefMgr2dImpl_links, i1)
      AEC_SUB (links[i1].link, AcAmFileLink2d);
  AEC_END_REPEAT (links)
  FIELD_HANDLE (unknown_40, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSymbolStdImpl)
  FIELD_BS (class_version, 0);
  am_symstd_version = (BITCODE_BL)(_obj->class_version);
  FIELD_BD (text_height, 0);
  FIELD_BD (arw_scale, 0);
  FIELD_CMC (text_color, 0);
  FIELD_CMC (leader_color, 0);
  FIELD_BL (arrow_type, 0);
  FIELD_B (text_height_by_standard, 0);
  FIELD_B (text_color_by_standard, 0);
  FIELD_B (arrow_type_by_standard, 0);
  FIELD_B (arw_scale_by_standard, 0);
  FIELD_B (leader_color_by_standard, 0);
  if (_obj->class_version > 0xd1)
    {
      FIELD_B (unknown_d9_1, 0);
      FIELD_B (unknown_d9_2, 0);
      FIELD_B (unknown_d9_3, 0);
      FIELD_B (unknown_d9_4, 0);
      FIELD_B (unknown_d9_5, 0);
      FIELD_B (unknown_d9_6, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgDimStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BS (dimstd_version, 0);
  FIELD_BD (distance_snap, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_T (text_minus, 0);
  FIELD_T (text_plus, 0);
  FIELD_T (fit_grade, 0);
  FIELD_BS (unknown_c8, 0);
  FIELD_BS (unknown_ca, 0);
  AEC_REPEAT (9 + (_obj->dimstd_version != 1) + (_obj->dimstd_version != 1 && _obj->dimstd_version != 2) + (_obj->dimstd_version != 1 && _obj->dimstd_version != 2), dim_styles, Dwg_AcAmgDimStdImpl_dim_styles, i1)
      FIELD_HANDLE (dim_styles[i1].dim_style, 5, 0);
  AEC_END_REPEAT (dim_styles)
  FIELD_B (unknown_d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgFilterDatImpl)
  FIELD_BS (class_version, 0);
  FIELD_T (entity_types, 0);
  FIELD_T (unknown_10, 0);
  FIELD_T (unknown_18, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_B (unknown_30, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (ResBufList_Item)
  FIELD_BS (restype, 0);
  if (_obj->restype == 0xd8f1)
    {
    }
  else
    {
      if ((_obj->restype >= 290 && _obj->restype <= 299))
        {
          FIELD_B (bool_value, 0);
        }
      else
        {
          if ((_obj->restype >= 280 && _obj->restype <= 289))
            {
              FIELD_RCd (int8_value, 0);
            }
          else
            {
              if ((_obj->restype >= 60 && _obj->restype <= 79) || (_obj->restype >= 170 && _obj->restype <= 179) || (_obj->restype >= 270 && _obj->restype <= 279) || (_obj->restype >= 370 && _obj->restype <= 389) || (_obj->restype >= 400 && _obj->restype <= 409) || _obj->restype == 1070 || _obj->restype == 5003)
                {
                  FIELD_BS (int16_value, 0);
                }
              else
                {
                  if ((_obj->restype >= 90 && _obj->restype <= 99) || (_obj->restype >= 420 && _obj->restype <= 429) || (_obj->restype >= 440 && _obj->restype <= 459) || _obj->restype == 1071 || _obj->restype == 5010)
                    {
                      FIELD_BL (int32_value, 0);
                    }
                  else
                    {
                      if ((_obj->restype >= 160 && _obj->restype <= 169))
                        {
                          FIELD_BLL (int64_value, 0);
                        }
                      else
                        {
                          if ((_obj->restype >= 20 && _obj->restype <= 59) || (_obj->restype >= 120 && _obj->restype <= 149) || _obj->restype == 220 || _obj->restype == 230 || (_obj->restype >= 460 && _obj->restype <= 469) || (_obj->restype >= 1020 && _obj->restype <= 1023) || (_obj->restype >= 1030 && _obj->restype <= 1033) || (_obj->restype >= 1040 && _obj->restype <= 1042) || _obj->restype == 5001 || _obj->restype == 5004 || _obj->restype == 5008)
                            {
                              FIELD_BD (double_value, 0);
                            }
                          else
                            {
                              if ((_obj->restype >= 10 && _obj->restype <= 19) || (_obj->restype >= 110 && _obj->restype <= 119) || (_obj->restype >= 210 && _obj->restype <= 219) || (_obj->restype >= 221 && _obj->restype <= 223) || (_obj->restype >= 231 && _obj->restype <= 233) || (_obj->restype >= 1010 && _obj->restype <= 1013) || _obj->restype == 5002 || _obj->restype == 5009)
                                {
                                  FIELD_3BD (point_value, 0);
                                }
                              else
                                {
                                  if (_obj->restype == 5 || _obj->restype == 105 || _obj->restype == 1005)
                                    {
                                      AEC_DBHANDLE (handle_value, 0);
                                    }
                                  else
                                    {
                                      if (_obj->restype == 65535 || (_obj->restype >= 330 && _obj->restype <= 339))
                                        {
                                          FIELD_HANDLE (soft_pointer_value, 4, 0);
                                        }
                                      else
                                        {
                                          if (_obj->restype == 65534 || (_obj->restype >= 340 && _obj->restype <= 349) || _obj->restype == 5006)
                                            {
                                              FIELD_HANDLE (hard_pointer_value, 5, 0);
                                            }
                                          else
                                            {
                                              FIELD_T (string_value, 0);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (ResBufList)
  FIELD_BS (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_ResBufList_items, i1)
      AEC_SUB (items[i1].item, ResBufList_Item);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHc_ColumnData)
  FIELD_RC (unknown_8, 0);
  AEC_SUB (unknown_10, AcMeDBString);
  AEC_SUB (unknown_28, AcMeDBString);
  AEC_SUB (unknown_40, AcMeDBString);
  FIELD_RC (unknown_58, 0);
  FIELD_RC (unknown_5c, 0);
  FIELD_RC (data_type, 0);
  FIELD_RC (unknown_64, 0);
  FIELD_B (unknown_65, 0);
  FIELD_BL (unknown_68, 0);
  AEC_SUB (unknown_70, ResBufList);
  AEC_SUB (unknown_78, ResBufList);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHc_QueryItem)
  FIELD_BL (unknown_8, 0);
  FIELD_RC (unknown_c, 0);
  FIELD_RC (unknown_d, 0);
  FIELD_RC (unknown_e, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHc_SortOrder)
  FIELD_BL (unknown_8, 0);
  AEC_SUB (unknown_10, AcMeDBString);
  AEC_SUB (default_sort_order_value, AcMeDBString);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AcMgHc_SortOrder_items, i1)
      AEC_SUB (items[i1].item, AcMgHc_QueryItem);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgFilteredHoleChartImpl_FilterStruct)
  FIELD_BL (type, 0);
  FIELD_BS (unknown_c, 0);
  if (_obj->type == 1)
    {
      FIELD_BL (unknown_10, 0);
      FIELD_BL (unknown_14, 0);
      FIELD_BL (unknown_18, 0);
      if (_obj->unknown_10 != 1)
        {
          AEC_SUB (unknown_20, AcMeDBString);
        }
    }
  if (_obj->type == 2)
    {
      AEC_SUB (unknown_38, DbRefAcMeValSet);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgFilteredHoleChartImpl)
  FIELD_BS (chart_version, 0);
  if (_obj->chart_version != 0x23)
    {
      AEC_UNSUPPORTED (AcAmgFilteredHoleChartImpl, "AcAmgFilteredHoleChartImpl: unknown version");
    }
  FIELD_BS (unassigned, 0);
  AEC_SUB (unknown_10, DbRefAcMeValSet);
  AEC_SUB (points, DbRefAcMeValSet);
  AEC_SUB (complete_table, DbRef);
  AEC_SUB (overview_table, DbRef);
  FIELD_BL (num_column_data, 0);
  AEC_REPEAT (_obj->num_column_data, column_data, Dwg_AcAmgFilteredHoleChartImpl_column_data, i1)
      AEC_SUB (column_data[i1].column, AcMgHc_ColumnData);
  AEC_END_REPEAT (column_data)
  if (_obj->unassigned == 0)
    {
      FIELD_BL (num_query_items_88, 0);
      AEC_REPEAT (_obj->num_query_items_88, query_items_88, Dwg_AcAmgFilteredHoleChartImpl_query_items_88, i1)
          AEC_SUB (query_items_88[i1].item, AcMgHc_QueryItem);
      AEC_END_REPEAT (query_items_88)
      FIELD_BL (num_query_items_90, 0);
      AEC_REPEAT (_obj->num_query_items_90, query_items_90, Dwg_AcAmgFilteredHoleChartImpl_query_items_90, i1)
          AEC_SUB (query_items_90[i1].item, AcMgHc_QueryItem);
      AEC_END_REPEAT (query_items_90)
      FIELD_BL (unknown_98, 0);
      FIELD_BL (unknown_9c, 0);
      FIELD_BL (unknown_a0, 0);
      FIELD_BL (num_sort_orders_a8, 0);
      AEC_REPEAT (_obj->num_sort_orders_a8, sort_orders_a8, Dwg_AcAmgFilteredHoleChartImpl_sort_orders_a8, i1)
          AEC_SUB (sort_orders_a8[i1].order, AcMgHc_SortOrder);
      AEC_END_REPEAT (sort_orders_a8)
      FIELD_BL (unknown_a4, 0);
      FIELD_BL (num_sort_orders_b0, 0);
      AEC_REPEAT (_obj->num_sort_orders_b0, sort_orders_b0, Dwg_AcAmgFilteredHoleChartImpl_sort_orders_b0, i1)
          AEC_SUB (sort_orders_b0[i1].order, AcMgHc_SortOrder);
      AEC_END_REPEAT (sort_orders_b0)
      AEC_SUB (unknown_b8, AcMeDBString);
      FIELD_BL (num_filters, 0);
      AEC_REPEAT (_obj->num_filters, filters, Dwg_AcAmgFilteredHoleChartImpl_filters, i1)
          AEC_SUB (filters[i1].filter, AcAmgFilteredHoleChartImpl_FilterStruct);
      AEC_END_REPEAT (filters)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AttachData_SurfaceExtension)
  FIELD_BL (unknown_8, 0);
  FIELD_3BD (unknown_10, 0);
  FIELD_BD (unknown_28, 0);
  FIELD_BL (unknown_30, 0);
  FIELD_BD (unknown_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AttachData)
  FIELD_BL (type, 0);
  if (_obj->type != 2 && _obj->type != 4 && _obj->type != 5)
    {
      AEC_UNSUPPORTED (AttachData, "AttachData: unknown type");
    }
  FIELD_B (unknown_8, 0);
  AEC_SUB (geom, AcRfGeom);
  if (_obj->type == 4)
    {
      FIELD_HANDLE (unknown_68, 4, 0);
      FIELD_3BD (unknown_78, 0);
    }
  else
    {
      FIELD_RCd (curve_unknown_68, 0);
      FIELD_HANDLE (curve_unknown_28, 4, 0);
      FIELD_3BD (curve_unknown_e8, 0);
      FIELD_3BD (curve_unknown_100, 0);
      FIELD_3BD (curve_unknown_70, 0);
      FIELD_BD (curve_unknown_88, 0);
      FIELD_B (curve_unknown_90, 0);
      FIELD_B (curve_react, 0);
      FIELD_B (curve_unknown_92, 0);
      FIELD_BD (curve_unknown_98, 0);
      FIELD_BD (curve_unknown_a0, 0);
      if (am_sym_version > 193)
        {
          AEC_SUB (extension, AttachData_SurfaceExtension);
        }
      if (_obj->type == 5)
        {
          FIELD_B (mpspace_unknown, 0);
          if (am_sym_version < 194)
            {
              AEC_SUB (mpspace_extension, AttachData_SurfaceExtension);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCLeaderNode)
  FIELD_3BD (point, 0);
  FIELD_BL (num_nodes, 0);
  FIELD_BS (is_attached, 0);
  FIELD_BL (attach_index, 0);
  if (_obj->is_attached != 0)
    {
      AEC_SUB (attach, AttachData);
    }
  AEC_REPEAT (_obj->num_nodes, nodes, Dwg_AcmCLeaderNode_nodes, i1)
      AEC_SUB_REC (nodes[i1].node, AcmCLeaderNode);
  AEC_END_REPEAT (nodes)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCLeaderGeneral)
  FIELD_BL (arrow_type, 0);
  FIELD_HANDLE (line_type_id, 4, 0);
  FIELD_CMC (color, 0);
  FIELD_3BD (unknown_10, 0);
  FIELD_BD (non_drawing_distance, 0);
  AEC_SUB (root, AcmCLeaderNode);
  FIELD_B (snap_geometry, 0);
  FIELD_BD (arrow_scale, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCLeaderFCF)
  AEC_BASE (AcmCLeaderGeneral);
  FIELD_BL (leader_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCLeaderDatumId)
  AEC_BASE (AcmCLeaderGeneral);
  FIELD_3BD (unknown_98, 0);
  FIELD_3BD (unknown_b0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSymbolImpl)
  FIELD_BS (class_version, 0);
  am_sym_version = (BITCODE_BL)(_obj->class_version);
  FIELD_3BD (origin, 0);
  FIELD_3BD (x_dir, 0);
  FIELD_3BD (y_dir, 0);
  FIELD_3BD (normal, 0);
  FIELD_BD (scale, 0);
  FIELD_HANDLE (standard_id, 5, 0);
  FIELD_HANDLE (server_id, 5, 0);
  if (_obj->class_version > 193)
    {
      FIELD_B (unknown_8c, 0);
    }
  FIELD_BS (num_leaders, 0);
  AEC_REPEAT (_obj->num_leaders, leaders, Dwg_AcmSymbolImpl_leaders, i1)
      if (am_sym_leader == 1)
        {
          AEC_SUB (leaders[i1].leader_fcf, AcmCLeaderFCF);
        }
      else
        {
          if (am_sym_leader == 2)
            {
              AEC_SUB (leaders[i1].leader_datumid, AcmCLeaderDatumId);
            }
          else
            {
              AEC_SUB (leaders[i1].leader, AcmCLeaderGeneral);
            }
        }
  AEC_END_REPEAT (leaders)
  FIELD_BL (attach_index, 0);
  FIELD_BS (is_attached, 0);
  if (_obj->is_attached != 0)
    {
      AEC_SUB (attach, AttachData);
    }
  FIELD_BS (force_lineweight, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHc_ColumnLayout)
  FIELD_RC (unknown_8, 0);
  FIELD_BD (width, 0);
  FIELD_B (unknown_18, 0);
  if (am_holechart_version >= 0x1f)
    {
      FIELD_BL (unknown_1c, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartTableImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_BS (holechart_version, 0);
  am_holechart_version = (BITCODE_BL)(_obj->holechart_version);
  AEC_SUB (filtered_hc, DbRef);
  FIELD_B (show_caption, 0);
  FIELD_B (show_title, 0);
  FIELD_B (unknown_fa, 0);
  FIELD_RC (unknown_fc, 0);
  FIELD_RC (line_spacing, 0);
  FIELD_B (unknown_104, 0);
  FIELD_2RD (unknown_108, 0);
  FIELD_BD (heading_text_gap, 0);
  FIELD_BD (heading_text_height, 0);
  FIELD_CMC (color_128, 0);
  FIELD_BD (row_text_gap, 0);
  FIELD_BD (row_text_height, 0);
  FIELD_CMC (color_158, 0);
  FIELD_HANDLE (text_style_record_id, 5, 0);
  AEC_SUB (unknown_180, AcMeDBString);
  AEC_SUB (unknown_198, AcMeDBString);
  AEC_SUB (unknown_1b0, AcMeDBString);
  FIELD_BL (num_column_layouts, 0);
  AEC_REPEAT (_obj->num_column_layouts, column_layouts, Dwg_AcAmgHoleChartTableImpl_column_layouts, i1)
      AEC_SUB (column_layouts[i1].layout, AcMgHc_ColumnLayout);
  AEC_END_REPEAT (column_layouts)
  AEC_SUB (unknown_1d0, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartCompleteTableImpl)
  AEC_BASE (AcAmgHoleChartTableImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartPointImpl_HCPointDatum)
  FIELD_RC (unknown_8, 0);
  FIELD_BD (unknown_10, 0);
  AEC_SUB (unknown_18, AcMeDBString);
  AEC_SUB (unknown_30, AcMeDBString);
  AEC_SUB (unknown_48, AcMeDBString);
  AEC_SUB (unknown_60, ResBufList);
  AEC_SUB (unknown_68, ResBufList);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartPointImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_BS (holechart_version, 0);
  am_holechart_version = (BITCODE_BL)(_obj->holechart_version);
  AEC_SUB (origin_entity, DbRef);
  FIELD_B (has_geom, 0);
  if (_obj->has_geom)
    {
      AEC_SUB (geom, AcRfGeom);
    }
  AEC_SUB (unknown_140, DbRef);
  FIELD_B (is_using_default_text_position, 0);
  FIELD_2RD (text_position, 0);
  FIELD_BL (unknown_160, 0);
  FIELD_BL (unknown_164, 0);
  FIELD_BL (num_datums, 0);
  AEC_REPEAT (_obj->num_datums, datums, Dwg_AcAmgHoleChartPointImpl_datums, i1)
      AEC_SUB (datums[i1].datum, AcAmgHoleChartPointImpl_HCPointDatum);
  AEC_END_REPEAT (datums)
  FIELD_B (unknown_168, 0);
  AEC_SUB (filtered_hc, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHoleChartLayout)
  FIELD_BS (flags, 0);
  FIELD_RC (label_attachment, 0);
  FIELD_RC (point_identifier, 0);
  FIELD_HANDLE (point_identifier_id, 5, 0);
  FIELD_RC (origin_terminator, 0);
  FIELD_HANDLE (origin_terminator_id, 5, 0);
  FIELD_BD (text_height, 0);
  if (am_holechart_version < 0x1c)
    {
      FIELD_RC (color_index, 0);
    }
  else
    {
      FIELD_CMC (color, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHCLayoutOrigin)
  AEC_BASE (AcMgHoleChartLayout);
  FIELD_2RD (x_arrow_end_pt, 0);
  FIELD_2RD (y_arrow_end_pt, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartOriginImpl_extData)
  FIELD_BS (code, 0);
  if (_obj->code == 1040)
    {
      FIELD_BD (double_value, 0);
    }
  if (_obj->code >= 1000 && _obj->code <= 1002)
    {
      FIELD_T (string_value, 0);
    }
  if (_obj->code == 1070)
    {
      FIELD_BS (int_value, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartOriginImpl_HardOwnedObjects)
  FIELD_RCd (unknown_8, 0);
  FIELD_HANDLE (id, 3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartOriginImpl)
  AEC_BASE (AcAmgHoleChartPointImpl);
  FIELD_BD (horizontal_rotation, 0);
  FIELD_RC (flags_178, 0);
  AEC_SUB (unknown_180, AcMgHCLayoutOrigin);
  AEC_SUB (unknown_200, AcMgHCLayoutOrigin);
  AEC_SUB (unknown_280, AcMeDBString);
  AEC_SUB (unknown_298, AcMeDBString);
  FIELD_BS (num_ext_2b8, 0);
  AEC_REPEAT (_obj->num_ext_2b8, ext_2b8, Dwg_AcAmgHoleChartOriginImpl_ext_2b8, i1)
      AEC_SUB (ext_2b8[i1].ext, AcAmgHoleChartOriginImpl_extData);
  AEC_END_REPEAT (ext_2b8)
  AEC_SUB (unknown_2c0, AcMeDBString);
  AEC_SUB (unknown_2d8, AcMeDBString);
  AEC_SUB (unknown_2f0, AcMeDBString);
  FIELD_BS (num_ext_310, 0);
  AEC_REPEAT (_obj->num_ext_310, ext_310, Dwg_AcAmgHoleChartOriginImpl_ext_310, i1)
      AEC_SUB (ext_310[i1].ext, AcAmgHoleChartOriginImpl_extData);
  AEC_END_REPEAT (ext_310)
  AEC_SUB (unknown_318, AcMeDBString);
  FIELD_BL (last_owned, 0);
  FIELD_BL (unknown_330, 0);
  FIELD_BL (unknown_334, 0);
  AEC_REPEAT ((_obj->last_owned + 1) & 0xffffffff, owned_objects, Dwg_AcAmgHoleChartOriginImpl_owned_objects, i1)
      AEC_SUB (owned_objects[i1].owned, AcAmgHoleChartOriginImpl_HardOwnedObjects);
  AEC_END_REPEAT (owned_objects)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartOverviewTableImpl)
  AEC_BASE (AcAmgHoleChartTableImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgHCLayoutStandard)
  AEC_BASE (AcMgHoleChartLayout);
  if (am_holechart_version > 0x21)
    {
      FIELD_B (text_height_by_standard, 0);
      FIELD_B (text_color_by_standard, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdImpl_TableDisplayOptions)
  AEC_SUB (unknown_8, AcMeDBString);
  AEC_SUB (unknown_20, AcMeDBString);
  FIELD_B (unknown_38, 0);
  FIELD_B (unknown_39, 0);
  FIELD_B (unknown_3a, 0);
  FIELD_RC (unknown_3c, 0);
  FIELD_RC (unknown_40, 0);
  FIELD_B (unknown_44, 0);
  FIELD_2RD (unknown_48, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  if (am_holechart_version < 0x1c)
    {
      FIELD_BS (color_index_68, 0);
      FIELD_BD (unknown_88_old, 0);
      FIELD_BD (unknown_90_old, 0);
      FIELD_BS (color_index_98, 0);
      AEC_SUB (unknown_b8_old, ResBufList);
      if (am_holechart_version > 0x19)
        {
          FIELD_HANDLE (unknown_c0_old, 5, 0);
        }
    }
  else
    {
      FIELD_CMC (color_68, 0);
      FIELD_BD (unknown_88, 0);
      FIELD_BD (unknown_90, 0);
      FIELD_CMC (color_98, 0);
      AEC_SUB (unknown_b8, ResBufList);
      FIELD_HANDLE (unknown_c0, 5, 0);
      if (am_holechart_version != 0x1c)
        {
          AEC_SUB (unknown_c8, AcMeDBString);
          if (am_holechart_version >= 0x22)
            {
              FIELD_B (unknown_e0, 0);
              FIELD_B (unknown_e1, 0);
              FIELD_B (unknown_e2, 0);
              FIELD_B (unknown_e3, 0);
              FIELD_B (unknown_e4, 0);
              FIELD_B (unknown_e5, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BS (holechart_version, 0);
  am_holechart_version = (BITCODE_BL)(_obj->holechart_version);
  FIELD_RC (coord_system_type, 0);
  FIELD_BL (num_strings, 0);
  if (_obj->num_strings < 0x80000000)
    {
      AEC_REPEAT (_obj->num_strings, strings, Dwg_AcAmgHoleChartStdImpl_strings, i1)
          AEC_SUB (strings[i1].string, AcMeDBString);
      AEC_END_REPEAT (strings)
    }
  AEC_SUB (unknown_a8, AcMgHCLayoutStandard);
  AEC_SUB (unknown_110, AcMgHCLayoutStandard);
  AEC_SUB (unknown_178, AcAmgHoleChartStdImpl_TableDisplayOptions);
  AEC_SUB (unknown_268, AcAmgHoleChartStdImpl_TableDisplayOptions);
  FIELD_BL (num_column_keys_358, 0);
  FIELD_VECTOR (column_keys_358, BL, num_column_keys_358, 0);
  FIELD_BL (num_column_keys_360, 0);
  FIELD_VECTOR (column_keys_360, BL, num_column_keys_360, 0);
  FIELD_BL (num_column_data, 0);
  AEC_REPEAT (_obj->num_column_data, column_data, Dwg_AcAmgHoleChartStdImpl_column_data, i1)
      AEC_SUB (column_data[i1].column, AcMgHc_ColumnData);
  AEC_END_REPEAT (column_data)
  FIELD_BL (num_column_layouts_370, 0);
  AEC_REPEAT (_obj->num_column_layouts_370, column_layouts_370, Dwg_AcAmgHoleChartStdImpl_column_layouts_370, i1)
      AEC_SUB (column_layouts_370[i1].layout, AcMgHc_ColumnLayout);
  AEC_END_REPEAT (column_layouts_370)
  FIELD_BL (num_column_layouts_378, 0);
  AEC_REPEAT (_obj->num_column_layouts_378, column_layouts_378, Dwg_AcAmgHoleChartStdImpl_column_layouts_378, i1)
      AEC_SUB (column_layouts_378[i1].layout, AcMgHc_ColumnLayout);
  AEC_END_REPEAT (column_layouts_378)
  FIELD_BL (num_query_items_380, 0);
  AEC_REPEAT (_obj->num_query_items_380, query_items_380, Dwg_AcAmgHoleChartStdImpl_query_items_380, i1)
      AEC_SUB (query_items_380[i1].item, AcMgHc_QueryItem);
  AEC_END_REPEAT (query_items_380)
  FIELD_BL (num_query_items_388, 0);
  AEC_REPEAT (_obj->num_query_items_388, query_items_388, Dwg_AcAmgHoleChartStdImpl_query_items_388, i1)
      AEC_SUB (query_items_388[i1].item, AcMgHc_QueryItem);
  AEC_END_REPEAT (query_items_388)
  if (am_holechart_version >= 0x1e)
    {
      FIELD_BL (unknown_390, 0);
      FIELD_BL (num_sort_orders_398, 0);
      AEC_REPEAT (_obj->num_sort_orders_398, sort_orders_398, Dwg_AcAmgHoleChartStdImpl_sort_orders_398, i1)
          AEC_SUB (sort_orders_398[i1].order, AcMgHc_SortOrder);
      AEC_END_REPEAT (sort_orders_398)
      FIELD_BL (unknown_3a0, 0);
      FIELD_BL (num_sort_orders_3a8, 0);
      AEC_REPEAT (_obj->num_sort_orders_3a8, sort_orders_3a8, Dwg_AcAmgHoleChartStdImpl_sort_orders_3a8, i1)
          AEC_SUB (sort_orders_3a8[i1].order, AcMgHc_SortOrder);
      AEC_END_REPEAT (sort_orders_3a8)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdANSIImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdBSIImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdCSNImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdDINImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdGBImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdGOSTImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdISOImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgHoleChartStdJISImpl)
  AEC_BASE (AcAmgHoleChartStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GenLayerCfg)
  AM_SUBCLASS (GenLayerCfg)
  FIELD_T (key, 0);
  FIELD_T (name, 0);
  FIELD_CMC (true_color, 0);
  FIELD_HANDLE (linetype_id, 5, 0);
  FIELD_BL (lineweight, 0);
  FIELD_BL (attr, 0);
  FIELD_T (comment, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (LayCfgPool)
  AM_SUBCLASS (LayCfgPool)
  FIELD_BS (num_cfgs, 0);
  AEC_REPEAT (_obj->num_cfgs, cfgs, Dwg_LayCfgPool_cfgs, i1)
      AEC_SUB (cfgs[i1].cfg, GenLayerCfg);
  AEC_END_REPEAT (cfgs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GenLayEskCfg)
  AM_SUBCLASS (GenLayEskCfg)
  FIELD_T (e_key, 0);
  FIELD_T (l_key, 0);
  FIELD_CMC (true_color, 0);
  FIELD_HANDLE (linetype_id, 5, 0);
  FIELD_BL (lineweight, 0);
  FIELD_BS (hide, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (EskCfgPool)
  AM_SUBCLASS (EskCfgPool)
  FIELD_BS (num_cfgs, 0);
  AEC_REPEAT (_obj->num_cfgs, cfgs, Dwg_EskCfgPool_cfgs, i1)
      AEC_SUB (cfgs[i1].cfg, GenLayEskCfg);
  AEC_END_REPEAT (cfgs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgLayStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BS (laystd_version, 0);
  FIELD_HANDLE (cfg_obj, 5, 0);
  if (_obj->laystd_version > 1)
    {
      AEC_SUB (lay_cfgs, LayCfgPool);
      AEC_SUB (esk_cfgs, EskCfgPool);
      FIELD_BS (num_lineweights, 0);
      AEC_REPEAT (_obj->num_lineweights, lineweights, Dwg_AcAmgLayStdImpl_lineweights, i1)
          FIELD_BS (lineweights[i1].key, 0);
          FIELD_BL (lineweights[i1].lineweight, 0);
      AEC_END_REPEAT (lineweights)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgTitleStdImpl_MapStrToStr)
  FIELD_BS (num_entries, 0);
  AEC_REPEAT (_obj->num_entries, entries, Dwg_AcAmgTitleStdImpl_MapStrToStr_entries, i1)
      FIELD_T (entries[i1].key, 0);
      FIELD_T (entries[i1].value, 0);
  AEC_END_REPEAT (entries)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgTitleStdImpl_Title)
  FIELD_T (name, 0);
  AEC_SUB (attribs, AcAmgTitleStdImpl_MapStrToStr);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcAmgTitleStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BS (titlestd_version, 0);
  FIELD_T (base_std, 0);
  FIELD_T (def_border, 0);
  FIELD_T (def_title, 0);
  FIELD_T (def_rev, 0);
  AEC_SUB (border_map, AcAmgTitleStdImpl_MapStrToStr);
  AEC_SUB (title_map, AcAmgTitleStdImpl_MapStrToStr);
  AEC_SUB (rev_map, AcAmgTitleStdImpl_MapStrToStr);
  if (am_symstd_version >= 0xa0)
    {
      FIELD_BS (num_additional, 0);
      AEC_REPEAT (_obj->num_additional, additional, Dwg_AcAmgTitleStdImpl_additional, i1)
          AEC_SUB (additional[i1].title, AcAmgTitleStdImpl_Title);
      AEC_END_REPEAT (additional)
      if (am_symstd_version >= 0xb8)
        {
          FIELD_B (is_insert_invert_part, 0);
          FIELD_BD (invert_part_border_width, 0);
          FIELD_BD (invert_part_border_height, 0);
          FIELD_BD (invert_part_text_height, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcCmContextImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (refs, DbRefAcMeValList);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbResObjectImpl)
  AEC_BASE (AcMeObjectImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfStateObjImpl)
  FIELD_B (changed, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfLineStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_3BD (start_point, 0);
  FIELD_3BD (end_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfCircArcStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_3BD (center, 0);
  FIELD_3BD (normal, 0);
  FIELD_3BD (ref_vec, 0);
  FIELD_BD (radius, 0);
  FIELD_BD (start_angle, 0);
  FIELD_BD (end_angle, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfEllipseStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_3BD (center, 0);
  FIELD_3BD (major_axis, 0);
  FIELD_3BD (minor_axis, 0);
  FIELD_BD (major_radius, 0);
  FIELD_BD (minor_radius, 0);
  FIELD_BD (start_angle, 0);
  FIELD_BD (end_angle, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfPolylineStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_BL (num_points, 0);
  FIELD_BL (points_phys_length, 0);
  FIELD_BL (points_grow_length, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AcRfPolylineStateImpl_points, i1)
      FIELD_3BD (points[i1].point, 0);
  AEC_END_REPEAT (points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfNurbCurveStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_B (eval_mode, 0);
  FIELD_B (unused, 0);
  FIELD_BL (degree, 0);
  FIELD_BD (knot_tolerance, 0);
  FIELD_BL (num_knots, 0);
  FIELD_BL (knots_phys_length, 0);
  FIELD_BL (knots_grow_length, 0);
  AEC_REPEAT (_obj->num_knots, knots, Dwg_AcRfNurbCurveStateImpl_knots, i1)
      FIELD_BD (knots[i1].knot, 0);
  AEC_END_REPEAT (knots)
  FIELD_BL (num_weights, 0);
  FIELD_BL (weights_phys_length, 0);
  FIELD_BL (weights_grow_length, 0);
  AEC_REPEAT (_obj->num_weights, weights, Dwg_AcRfNurbCurveStateImpl_weights, i1)
      FIELD_BD (weights[i1].weight, 0);
  AEC_END_REPEAT (weights)
  FIELD_BL (num_ctrl_points, 0);
  FIELD_BL (ctrl_points_phys_length, 0);
  FIELD_BL (ctrl_points_grow_length, 0);
  AEC_REPEAT (_obj->num_ctrl_points, ctrl_points, Dwg_AcRfNurbCurveStateImpl_ctrl_points, i1)
      FIELD_3BD (ctrl_points[i1].ctrl_point, 0);
  AEC_END_REPEAT (ctrl_points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfCompositeCurveStateImpl_Curve)
  FIELD_BL (type, 0);
  if (_obj->type == 11)
    {
      FIELD_3BD (center, 0);
      FIELD_3BD (normal, 0);
      FIELD_3BD (ref_vec, 0);
      FIELD_BD (radius, 0);
      FIELD_BD (start_angle, 0);
      FIELD_BD (end_angle, 0);
    }
  if (_obj->type == 23)
    {
      FIELD_3BD (start_point, 0);
      FIELD_3BD (direction, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfCompositeCurveStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_BL (num_curves, 0);
  if ((_obj->num_curves & 0x80000000) == 0)
    {
      AEC_REPEAT (_obj->num_curves, curves, Dwg_AcRfCompositeCurveStateImpl_curves, i1)
          AEC_SUB (curves[i1].curve, AcRfCompositeCurveStateImpl_Curve);
      AEC_END_REPEAT (curves)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfSurfStateImpl)
  AEC_BASE (AcRfStateObjImpl);
  FIELD_B (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfStateObj)
  AM_SUBCLASS (AcRfStateObj)
  FIELD_T (class_name, 0);
  AEC_STREQ_FLAG (class_name_is_AcRfStateObj, class_name, "AcRfStateObj");
  if (_obj->class_name_is_AcRfStateObj)
    {
      AEC_SUB (state, AcRfStateObjImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPlaneState, class_name, "AcRfPlaneState");
  if (_obj->class_name_is_AcRfPlaneState)
    {
      AEC_SUB (state, AcRfStateObjImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPointState, class_name, "AcRfPointState");
  if (_obj->class_name_is_AcRfPointState)
    {
      AEC_SUB (state, AcRfStateObjImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfLineState, class_name, "AcRfLineState");
  if (_obj->class_name_is_AcRfLineState)
    {
      AEC_SUB (line_state, AcRfLineStateImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCircArcState, class_name, "AcRfCircArcState");
  if (_obj->class_name_is_AcRfCircArcState)
    {
      AEC_SUB (circ_arc_state, AcRfCircArcStateImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfEllipseState, class_name, "AcRfEllipseState");
  if (_obj->class_name_is_AcRfEllipseState)
    {
      AEC_SUB (ellipse_state, AcRfEllipseStateImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfPolylineState, class_name, "AcRfPolylineState");
  if (_obj->class_name_is_AcRfPolylineState)
    {
      AEC_SUB (polyline_state, AcRfPolylineStateImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfNurbCurveState, class_name, "AcRfNurbCurveState");
  if (_obj->class_name_is_AcRfNurbCurveState)
    {
      AEC_SUB (nurb_curve_state, AcRfNurbCurveStateImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfCompositeCurveState, class_name, "AcRfCompositeCurveState");
  if (_obj->class_name_is_AcRfCompositeCurveState)
    {
      AEC_SUB (composite_curve_state, AcRfCompositeCurveStateImpl);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfSurfState, class_name, "AcRfSurfState");
  if (_obj->class_name_is_AcRfSurfState)
    {
      AEC_SUB (surf_state, AcRfSurfStateImpl);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbGeomResImpl)
  AEC_BASE (AcDbResObjectImpl);
  AEC_SUB (state, AcRfStateObj);
  AEC_SUB (adjuster, DbRef);
  AEC_SUB (db_geom_obj, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbCurveResImpl)
  AEC_BASE (AcDbGeomResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbWireCurveResImpl)
  AEC_BASE (AcDbCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbCircArcResImpl)
  AEC_BASE (AcDbWireCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSurfaceResImpl)
  AEC_BASE (AcDbGeomResImpl);
  FIELD_BL (unknown_88, 0);
  FIELD_BL (unknown_8c, 0);
  FIELD_BL (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolSurfResImpl)
  AEC_BASE (AcDbSurfaceResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbCylinderResImpl)
  AEC_BASE (AcDbSolSurfResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbDatTgtResImpl)
  AEC_BASE (AcDbCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbDimensionResImpl)
  AEC_BASE (AcDbCurveResImpl);
  FIELD_BS (unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbEllipseResImpl)
  AEC_BASE (AcDbWireCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbFCFResImpl)
  AEC_BASE (AcDbCurveResImpl);
  FIELD_BS (class_version, 0);
  FIELD_RCd (inv_flag, 0);
  if (_obj->class_version > 204)
    {
      FIELD_BD (offset, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbLineResImpl)
  AEC_BASE (AcDbWireCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbNurbCurveResImpl)
  AEC_BASE (AcDbWireCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbOpPolylineResImpl)
  AEC_BASE (AcDbWireCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbPointResImpl)
  AEC_BASE (AcDbGeomResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbPolylineResImpl)
  AEC_BASE (AcDbWireCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolCurveResImpl)
  AEC_BASE (AcDbCurveResImpl);
  FIELD_BL (subent_type, 0);
  FIELD_BL (subent_index, 0);
  FIELD_BL (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolCircArcResImpl)
  AEC_BASE (AcDbSolCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolEllipEdgeResImpl)
  AEC_BASE (AcDbSolCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolLinEdgResImpl)
  AEC_BASE (AcDbSolCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolPlaneResImpl)
  AEC_BASE (AcDbSolSurfResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbSolSplineEdgeResImpl)
  AEC_BASE (AcDbSolCurveResImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbStdPartRes_ArcImpl)
  AEC_BASE (AcDbCurveResImpl);
  FIELD_BS (unknown_8a, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDbStdPartRes_LineImpl)
  AEC_BASE (AcDbCurveResImpl);
  FIELD_BS (unknown_8a, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmAxisDefImpl)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMeVersionImpl)
  FIELD_RC (major, 0);
  FIELD_RC (minor, 0);
  FIELD_RC (release, 0);
  FIELD_BS (build, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgViewImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BD (unknown_38, 0);
  AEC_REPEAT (16, matrix, Dwg_AcDmDwgViewImpl_matrix, i1)
      FIELD_BD (matrix[i1].value, 0);
  AEC_END_REPEAT (matrix)
  if (am_dm_schema < 0x30)
    {
      AEC_SUB (linetype_name, AcMeDBString);
      FIELD_RC (tangency_type_old, 0);
    }
  else
    {
      FIELD_RC (display_type, 0);
      FIELD_RC (tangency_type, 0);
      if (am_dm_schema > 0x66)
        {
          FIELD_RC (interference_type, 0);
        }
    }
  AEC_SUB (unknown_e8, AcMeDBString);
  FIELD_B (unknown_100, 0);
  FIELD_B (in_limbo, 0);
  FIELD_B (unknown_102, 0);
  if (am_dm_schema < 0x2c)
    {
      FIELD_B (unknown_103_b, 0);
    }
  else
    {
      FIELD_RC (unknown_103, 0);
    }
  FIELD_B (unknown_104, 0);
  FIELD_BL (view_number, 0);
  if (am_dm_schema < 0x30)
    {
      AEC_SUB (unused_1, AcMeDBString);
      AEC_SUB (unused_2, AcMeDBString);
    }
  if (am_dm_schema < 0x31)
    {
      AEC_SUB (layer_name, AcMeDBString);
    }
  else
    {
      FIELD_HANDLE (layer, 5, 0);
      if (am_dm_schema > 0x3d)
        {
          FIELD_HANDLE (unknown_118, 5, 0);
          FIELD_HANDLE (unknown_120, 5, 0);
        }
    }
  AEC_SUB (sheet, DbRef);
  AEC_SUB (parent_view, DbRef);
  AEC_SUB (unknown_168, DbRefAcMeValSet);
  AEC_SUB (all_annotations, DbRefAcMeValSet);
  AEC_SUB (view_orientation, DbRef);
  AEC_SUB (viewport, DbRef);
  AEC_SUB (display, DbRef);
  AEC_SUB (section, DbRef);
  AEC_SUB (view_filter, DbRef);
  if (am_dm_schema >= 0x16)
    {
      AEC_SUB (unknown_238, DbRefAcMeValSet);
      AEC_SUB (aligned_owner_view, DbRef);
      FIELD_RC (unknown_270, 0);
      if (_obj->unknown_270 != 0)
        {
          if (am_dm_schema < 0x2b)
            {
              AEC_SUB (unknown_2b8, AcRfGeom);
              AEC_SUB (unknown_2c0, AcRfGeom);
            }
          else
            {
              AEC_SUB (unknown_278, DbRef);
              AEC_SUB (unknown_298, DbRef);
            }
        }
      if (am_dm_schema >= 0x2d)
        {
          AEC_SUB (unknown_2c8, AcMeDBString);
        }
      if (am_dm_schema >= 0x30)
        {
          AEC_SUB (ctrline_dflts, DbRef);
          FIELD_B (unknown_300, 0);
          FIELD_B (unknown_301, 0);
          FIELD_B (unknown_302, 0);
          if (am_dm_schema > 0x30)
            {
              FIELD_B (automatic_resizing, 0);
              FIELD_BL (num_user_thaw_layers, 0);
              HANDLE_VECTOR (user_thaw_layers, num_user_thaw_layers, 4, 0);
              if (am_dm_schema >= 0x39)
                {
                  AEC_SUB (unknown_310, AcMeVersionImpl);
                  AEC_SUB (unknown_320, AcMeVersionImpl);
                  if (am_dm_schema >= 0x46)
                    {
                      FIELD_HANDLE (linetype, 5, 0);
                      if (am_dm_schema > 0x4c)
                        {
                          FIELD_B (unknown_330, 0);
                        }
                    }
                }
            }
          if (am_dm_schema < 0x46 && _obj->unknown_301 != 0)
            {
              FIELD_BL (num_user_thaw_layers_old, 0);
              HANDLE_VECTOR (user_thaw_layers_old, num_user_thaw_layers_old, 4, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmBaseViewImpl)
  AEC_BASE (AcDmDwgViewImpl);
  FIELD_3BD (unknown_338, 0);
  FIELD_3BD (unknown_350, 0);
  AEC_SUB (model_entities, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewOrientationImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, DbRef);
  AEC_REPEAT (16, matrix, Dwg_AcDmViewOrientationImpl_matrix, i1)
      FIELD_BD (matrix[i1].value, 0);
  AEC_END_REPEAT (matrix)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmBaseViewOrImpl)
  AEC_BASE (AcDmViewOrientationImpl);
  AEC_SUB (unknown_d8, DbRef);
  AEC_SUB (unknown_f8, DbRef);
  FIELD_RC (unknown_118, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmBodyInstanceDataImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_RCd (unknown_38_type, 0);
  FIELD_HANDLE (unknown_38, 4, 0);
  FIELD_RCd (unknown_40_type, 0);
  FIELD_HANDLE (unknown_40, 4, 0);
  FIELD_BL (num_unknown_48, 0);
  HANDLE_VECTOR (unknown_48, num_unknown_48, 4, 0);
  FIELD_BL (unknown_50, 0);
  FIELD_RCd (unknown_58_type, 0);
  FIELD_HANDLE (view_display, 4, 0);
  FIELD_RCd (unknown_60_type, 0);
  FIELD_HANDLE (unknown_60, 4, 0);
  FIELD_B (unknown_68, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmClDfltsImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_B (unknown_38, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BL (unknown_50, 0);
  FIELD_BL (unknown_54, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_B (unknown_68, 0);
  FIELD_B (unknown_69, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDisplayAttribsImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_HANDLE (unknown_38, 4, 0);
  FIELD_CMC (unknown_40, 0);
  FIELD_CMC (unknown_60, 0);
  FIELD_CMC (unknown_80, 0);
  FIELD_RC (unknown_a0, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_BD (unknown_b0, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_B (unknown_c0, 0);
  FIELD_B (unknown_c1, 0);
  FIELD_B (unknown_c2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgDocumentImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (sheets, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgMgrImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_40, AcMeDBString);
  AEC_SUB (unknown_58, AcMeDBString);
  AEC_SUB (unknown_70, AcMeDBString);
  AEC_SUB (unknown_88, AcMeDBString);
  FIELD_BL (unknown_a0, 0);
  FIELD_BL (unknown_a4, 0);
  AEC_SUB (sheet_manager, DbRef);
  AEC_SUB (sys_var_mgr, DbRef);
  FIELD_T (unknown_e8, 0);
  FIELD_BD (unknown_f0, 0);
  FIELD_BD (unknown_f8, 0);
  FIELD_BD (unknown_100, 0);
  FIELD_BL (unknown_108, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgMgrNameImpl)
  AEC_SUB (dwg_mgr, DbRef);
  FIELD_RC (major, 0);
  FIELD_RC (minor, 0);
  FIELD_RC (release, 0);
  FIELD_BS (build, 0);
  am_dm_schema = (BITCODE_BL)(_obj->build);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgViewDisplayImpl_DisplaySubStructure)
  AEC_SUB (refs, DbRefAcMeValArray);
  if (am_dm_schema > 0x33)
    {
      FIELD_B (unknown_10, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgViewDisplayImpl)
  AEC_SUB (view, DbRef);
  if (am_dm_schema < 0x47)
    {
      AEC_SUB (unknown_30, DbRefAcMeValSet);
    }
  AEC_SUB (unknown_48, DbRefAcMeValSet);
  AEC_SUB (unknown_60, AcDmDwgViewDisplayImpl_DisplaySubStructure);
  if (am_dm_schema > 0x13)
    {
      FIELD_B (unknown_78, 0);
      if (am_dm_schema > 0x28)
        {
          FIELD_B (unknown_79, 0);
          if (am_dm_schema > 0x46)
            {
              AEC_SUB (unknown_c0, DbRefAcMeValArray);
              FIELD_RCd (unknown_7a, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmDwgViewDisplay)
  AEC_BASE (AcMeObjectImpl);
  AM_SUBCLASS (AcDmDwgViewDisplay)
  AEC_SUB (impl, AcDmDwgViewDisplayImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmGrefAxisDefImpl)
  AEC_BASE (AcDmAxisDefImpl);
  FIELD_RCd (unknown_38, 0);
  FIELD_HANDLE (unknown_40, 4, 0);
  FIELD_RC (unknown_48, 0);
  FIELD_3BD (unknown_50, 0);
  FIELD_3BD (unknown_68, 0);
  AEC_SUB (geom, AcRfGeom);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmPlaneDefImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BD (plane_a, 0);
  FIELD_BD (plane_b, 0);
  FIELD_BD (plane_c, 0);
  FIELD_BD (plane_d, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmGrefPlnDefImpl)
  AEC_BASE (AcDmPlaneDefImpl);
  AEC_SUB (geom, AcRfGeom);
  FIELD_B (unknown_48, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmOrthoViewImpl)
  AEC_BASE (AcDmDwgViewImpl);
  FIELD_RC (unknown_331, 0);
  FIELD_RC (side, 0);
  FIELD_BD (unknown_338, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmOrthoViewOrImpl)
  AEC_BASE (AcDmViewOrientationImpl);
  FIELD_RC (unknown_d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmPartViewDataImpl)
  AEC_SUB (unknown_8, DbRef);
  FIELD_BL (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmPartViewData)
  AEC_BASE (AcMeObjectImpl);
  AM_SUBCLASS (AcDmPartViewData)
  AEC_SUB (impl, AcDmPartViewDataImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEntityFilterImpl)
  AEC_BASE (AcMeObjectImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmSelectViewEntFilterImpl_ObjectIdAndInt8)
  FIELD_RCd (type, 0);
  if (_obj->type == 0)
    {
      FIELD_HANDLE (id, 4, 0);
    }
  else
    {
      FIELD_HANDLE (vdb_id, 5, 0);
      FIELD_T (handle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmSelectViewEntFilterImpl)
  AEC_BASE (AcDmViewEntityFilterImpl);
  FIELD_B (unknown_38, 0);
  AEC_SUB (unknown_40, AcDmSelectViewEntFilterImpl_ObjectIdAndInt8);
  FIELD_BL (unknown_58, 0);
  FIELD_BL (num_ids, 0);
  FIELD_BL (unknown_5c, 0);
  FIELD_BL (unknown_60, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcDmSelectViewEntFilterImpl_ids, i1)
      AEC_SUB (ids[i1].id, AcDmSelectViewEntFilterImpl_ObjectIdAndInt8);
  AEC_END_REPEAT (ids)
  AEC_SUB (unknown_70, AcDmSelectViewEntFilterImpl_ObjectIdAndInt8);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmSheetImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, DbRefAcMeValSet);
  AEC_SUB (layout, DbRef);
  AEC_SUB (view_dim_par_map, DbRef);
  AEC_SUB (graphic_storage, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewAnnotAdapterImpl)
  AEC_BASE (AcDmViewAnnotationImpl);
  AEC_SUB (unknown_60, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewDimImpl_ObjectIdAndInt8)
  FIELD_RCd (type, 0);
  if (_obj->type == 0)
    {
      FIELD_HANDLE (id, 4, 0);
    }
  else
    {
      FIELD_HANDLE (vdb_id, 5, 0);
      FIELD_T (handle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewDimImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, AcDmViewDimImpl_ObjectIdAndInt8);
  FIELD_B (unknown_50, 0);
  FIELD_B (unknown_51, 0);
  AEC_SUB (unknown_58, AcDmViewDimImpl_ObjectIdAndInt8);
  FIELD_B (unknown_70, 0);
  AEC_REPEAT (16, matrix, Dwg_AcDmViewDimImpl_matrix, i1)
      FIELD_BD (matrix[i1].value, 0);
  AEC_END_REPEAT (matrix)
  AEC_SUB (unknown_f8, AcDmViewDimImpl_ObjectIdAndInt8);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewDimDiameterImpl)
  AEC_BASE (AcDmViewDimImpl);
  AEC_SUB (geom, AcRfGeom);
  FIELD_3BD (unknown_118, 0);
  FIELD_BD (unknown_130, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewDimLinearImpl)
  AEC_SUB (geom_1, AcRfGeom);
  AEC_SUB (geom_2, AcRfGeom);
  FIELD_3BD (unknown_18, 0);
  FIELD_3BD (unknown_30, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewDimLinear)
  AEC_BASE (AcDmViewDimImpl);
  AM_SUBCLASS (AcDmViewDimLinear)
  AEC_SUB (impl, AcDmViewDimLinearImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewDimParMapImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, DbRefAcMeValArray);
  AEC_SUB (unknown_48, DbRefAcMeValArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEntityImpl)
  AEC_SUB (owning_view, DbRef);
  FIELD_BL (unknown_30, 0);
  FIELD_BL (unknown_34, 0);
  FIELD_BS (unknown_38, 0);
  FIELD_BS (unknown_3a, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BS (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEdgeArcImpl)
  AEC_BASE (AcDmViewEntityImpl);
  FIELD_3BD (center, 0);
  FIELD_3BD (normal, 0);
  FIELD_BD (unknown_78, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEdgeCircleImpl)
  AEC_BASE (AcDmViewEntityImpl);
  FIELD_3BD (center, 0);
  FIELD_3BD (normal, 0);
  FIELD_BD (radius, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbEntity_Embedded)
  FIELD_B (entmode_hi, 0);
  FIELD_B (entmode_lo, 0);
  if (_obj->entmode_hi == 0 && _obj->entmode_lo == 0)
    {
      FIELD_HANDLE (ownerhandle, 4, 330);
    }
  FIELD_BL (num_reactors, 0);
  HANDLE_VECTOR (reactors, num_reactors, 4, 0);
  if ((dat->from_version >= R_2004))
    {
      FIELD_B (is_xdic_missing, 0);
      if (!_obj->is_xdic_missing)
        {
          FIELD_HANDLE (xdicobjhandle, 3, 0);
        }
    }
  else
    {
      FIELD_HANDLE (xdicobjhandle_r2000, 3, 0);
    }
  if ((dat->from_version >= R_2013))
    {
      FIELD_B (has_ds_data, 0);
    }
  if (!(dat->from_version >= R_2004))
    {
      FIELD_BL (prev_entity_r2000, 0);
      FIELD_BL (next_entity_r2000, 0);
    }
  FIELD_BS (color, 62);
  if ((dat->from_version >= R_2004))
    {
      if ((_obj->color & 0x8000) != 0)
        {
          if ((_obj->color & 0x4000) != 0)
            {
              FIELD_HANDLE (color_handle, 5, 0);
            }
          else
            {
              FIELD_BL (color_rgb, 420);
            }
        }
      if ((_obj->color & 0x2000) != 0)
        {
          FIELD_BL (color_alpha, 440);
        }
    }
  FIELD_BD (ltype_scale, 48);
  FIELD_HANDLE (layer, 5, 8);
  FIELD_B (ltype_flags_hi, 0);
  FIELD_B (ltype_flags_lo, 0);
  if (_obj->ltype_flags_hi != 0 && _obj->ltype_flags_lo != 0)
    {
      FIELD_HANDLE (ltype, 5, 0);
    }
  if ((dat->from_version >= R_2007))
    {
      FIELD_B (material_flags_hi, 0);
      FIELD_B (material_flags_lo, 0);
      if (_obj->material_flags_hi != 0 && _obj->material_flags_lo != 0)
        {
          FIELD_HANDLE (material, 5, 0);
        }
      FIELD_RC (shadow_flags, 284);
    }
  FIELD_B (plotstyle_flags_hi, 0);
  FIELD_B (plotstyle_flags_lo, 0);
  if (_obj->plotstyle_flags_hi != 0 && _obj->plotstyle_flags_lo != 0)
    {
      FIELD_HANDLE (plotstyle, 5, 0);
    }
  if ((dat->from_version >= R_2010))
    {
      FIELD_B (has_full_visualstyle, 0);
      if (_obj->has_full_visualstyle)
        {
          FIELD_HANDLE (full_visualstyle, 5, 0);
        }
      FIELD_B (has_face_visualstyle, 0);
      if (_obj->has_face_visualstyle)
        {
          FIELD_HANDLE (face_visualstyle, 5, 0);
        }
      FIELD_B (has_edge_visualstyle, 0);
      if (_obj->has_edge_visualstyle)
        {
          FIELD_HANDLE (edge_visualstyle, 5, 0);
        }
    }
  FIELD_BS (invisible, 60);
  FIELD_RC (linewt, 370);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbEllipse_Embedded)
  AEC_SUB (entity, OdDbEntity_Embedded);
  FIELD_3BD (center, 10);
  FIELD_3BD (sm_axis, 11);
  FIELD_3BD (extrusion, 210);
  FIELD_BD (axis_ratio, 40);
  FIELD_BD (start_angle, 41);
  FIELD_BD (end_angle, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEdgeEllipseImpl)
  AEC_BASE (AcDmViewEntityImpl);
  AEC_SUB (ellipse, OdDbEllipse_Embedded);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbLine_Embedded)
  AEC_SUB (entity, OdDbEntity_Embedded);
  FIELD_B (z_is_zero, 0);
  FIELD_RD (start_x, 10);
  FIELD_B (end_x_dd_hi, 0);
  FIELD_B (end_x_dd_lo, 0);
  if (_obj->end_x_dd_hi == 0 && _obj->end_x_dd_lo != 0)
    {
      FIELD_RL (end_x_dd4, 0);
    }
  if (_obj->end_x_dd_hi != 0 && _obj->end_x_dd_lo == 0)
    {
      FIELD_RS (end_x_dd6_hi, 0);
      FIELD_RL (end_x_dd6_lo, 0);
    }
  if (_obj->end_x_dd_hi != 0 && _obj->end_x_dd_lo != 0)
    {
      FIELD_RD (end_x, 0);
    }
  FIELD_RD (start_y, 20);
  FIELD_B (end_y_dd_hi, 0);
  FIELD_B (end_y_dd_lo, 0);
  if (_obj->end_y_dd_hi == 0 && _obj->end_y_dd_lo != 0)
    {
      FIELD_RL (end_y_dd4, 0);
    }
  if (_obj->end_y_dd_hi != 0 && _obj->end_y_dd_lo == 0)
    {
      FIELD_RS (end_y_dd6_hi, 0);
      FIELD_RL (end_y_dd6_lo, 0);
    }
  if (_obj->end_y_dd_hi != 0 && _obj->end_y_dd_lo != 0)
    {
      FIELD_RD (end_y, 0);
    }
  if (!_obj->z_is_zero)
    {
      FIELD_RD (start_z, 30);
      FIELD_B (end_z_dd_hi, 0);
      FIELD_B (end_z_dd_lo, 0);
      if (_obj->end_z_dd_hi == 0 && _obj->end_z_dd_lo != 0)
        {
          FIELD_RL (end_z_dd4, 0);
        }
      if (_obj->end_z_dd_hi != 0 && _obj->end_z_dd_lo == 0)
        {
          FIELD_RS (end_z_dd6_hi, 0);
          FIELD_RL (end_z_dd6_lo, 0);
        }
      if (_obj->end_z_dd_hi != 0 && _obj->end_z_dd_lo != 0)
        {
          FIELD_RD (end_z, 0);
        }
    }
  FIELD_B (thickness_is_0, 0);
  if (!_obj->thickness_is_0)
    {
      FIELD_BD (thickness, 39);
    }
  FIELD_B (extrusion_is_z, 0);
  if (!_obj->extrusion_is_z)
    {
      FIELD_3BD (extrusion, 210);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEdgeLineImpl)
  AEC_BASE (AcDmViewEntityImpl);
  AEC_SUB (line, OdDbLine_Embedded);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbSpline_Embedded)
  AEC_SUB (entity, OdDbEntity_Embedded);
  FIELD_BL (scenario, 0);
  if ((dat->from_version >= R_2013))
    {
      FIELD_BL (splineflags, 0);
      FIELD_BL (knotparam, 0);
    }
  FIELD_BL (degree, 71);
  if (((dat->from_version >= R_2013) && (_obj->knotparam == 15 || ((_obj->splineflags & 1) == 0 && (_obj->scenario & 1) != 0))) || (!(dat->from_version >= R_2013) && (_obj->scenario & 1) != 0))
    {
      FIELD_B (rational, 0);
      FIELD_B (closed, 0);
      FIELD_B (periodic, 0);
      FIELD_BD (knot_tol, 42);
      FIELD_BD (ctrl_tol, 43);
      FIELD_BL (num_knots, 72);
      FIELD_BL (num_ctrl_pts, 73);
      FIELD_B (weighted, 0);
      AEC_REPEAT (_obj->num_knots, knots, Dwg_OdDbSpline_Embedded_knots, i1)
          FIELD_BD (knots[i1].knot, 40);
      AEC_END_REPEAT (knots)
      AEC_REPEAT (_obj->num_ctrl_pts, ctrl_pts, Dwg_OdDbSpline_Embedded_ctrl_pts, i1)
          FIELD_3BD (ctrl_pts[i1].pt, 10);
          if (_obj->weighted)
            {
              FIELD_BD (ctrl_pts[i1].weight, 41);
            }
      AEC_END_REPEAT (ctrl_pts)
    }
  else
    {
      FIELD_BD (fit_tol, 44);
      FIELD_3BD (beg_tan_vec, 12);
      FIELD_3BD (end_tan_vec, 13);
      FIELD_BL (num_fit_pts, 0);
      AEC_3BD_VECTOR (fit_pts, num_fit_pts, 11);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewEdgeSplineImpl)
  AEC_BASE (AcDmViewEntityImpl);
  FIELD_B (unknown_42, 0);
  AEC_SUB (spline, OdDbSpline_Embedded);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewGeometryImpl)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcDmViewportImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (unknown_38, DbRef);
  FIELD_RC (unknown_58, 0);
  FIELD_3BD (unknown_60, 0);
  FIELD_3BD (unknown_78, 0);
  FIELD_3BD (unknown_90, 0);
  AEC_SUB (unknown_a8, DbRef);
  AEC_SUB (unknown_c8, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcGrefMasterImpl)
  AEC_SUB (version, AcMeVersionImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcGrefacadMasterImpl)
  AEC_SUB (version, AcMeVersionImpl);
  FIELD_RC (class_version, 0);
  if (_obj->class_version > 2)
    {
      AEC_UNSUPPORTED (AcGrefacadMasterImpl, "AcGrefacadMasterImpl: class version > 2");
    }
  FIELD_RC (unknown_20, 0);
  FIELD_RC (unknown_21, 0);
  FIELD_RC (unknown_22, 0);
  FIELD_RC (unknown_23, 0);
  FIELD_RC (unknown_24, 0);
  FIELD_RC (unknown_25, 0);
  FIELD_RC (unknown_26, 0);
  FIELD_RC (unknown_27, 0);
  FIELD_RC (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImStaticVarImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BS (unknown_38, 0);
  FIELD_RC (unknown_3a, 0);
  FIELD_T (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImDblStaticVarImpl)
  AEC_BASE (AcImStaticVarImpl);
  FIELD_BD (unknown_48, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_BD (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImIntStaticVarImpl)
  AEC_BASE (AcImStaticVarImpl);
  FIELD_BL (unknown_48, 0);
  FIELD_BL (unknown_4c, 0);
  FIELD_BL (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImSysVarImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (name, AcMeDBString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImIntSysVarImpl)
  AEC_BASE (AcImSysVarImpl);
  FIELD_BL (value, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImRealSysVarImpl)
  AEC_BASE (AcImSysVarImpl);
  FIELD_BD (value, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImStaticVarManagerImpl)
  AEC_SUB (vars, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImStrStaticVarImpl)
  AEC_BASE (AcImStaticVarImpl);
  FIELD_RC (unknown_48, 0);
  FIELD_T (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImStrSysVarImpl)
  AEC_BASE (AcImSysVarImpl);
  AEC_SUB (value, AcMeDBString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcImSysVarManagerImpl)
  AEC_SUB (vars, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (CamSymUnit)
  FIELD_BD (value, 0);
  FIELD_B (unknown_10, 0);
  FIELD_RC (unknown_11, 0);
  FIELD_BS (unknown_12, 0);
  FIELD_BS (unknown_14, 0);
  FIELD_BS (unknown_16, 0);
  FIELD_BS (unknown_18, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (CamSymCustomUnit)
  AEC_BASE (CamSymUnit);
  FIELD_BD (unknown_20, 0);
  FIELD_B (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymProfDataImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (unknown_a, 0);
  FIELD_BS (unknown_c, 0);
  AEC_SUB (unknown_10, CamSymCustomUnit);
  AEC_SUB (unknown_40, CamSymCustomUnit);
  AEC_SUB (unknown_70, CamSymCustomUnit);
  FIELD_B (unknown_a0, 0);
  FIELD_B (unknown_a1, 0);
  FIELD_B (unknown_a2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymNCDataImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (unknown_a, 0);
  FIELD_BS (unknown_c, 0);
  FIELD_BS (unknown_e, 0);
  FIELD_BS (unknown_10, 0);
  FIELD_BS (unknown_12, 0);
  FIELD_BS (unknown_14, 0);
  FIELD_BS (unknown_16, 0);
  FIELD_BS (unknown_18, 0);
  FIELD_B (unknown_1a, 0);
  FIELD_B (unknown_1b, 0);
  FIELD_B (unknown_1c, 0);
  FIELD_B (unknown_1d, 0);
  FIELD_B (unknown_1e, 0);
  FIELD_B (unknown_1f, 0);
  AEC_REPEAT (2, units, Dwg_AcMgCamSymNCDataImpl_units, i1)
      AEC_SUB (units[i1].unit, CamSymUnit);
  AEC_END_REPEAT (units)
  FIELD_B (unknown_28, 0);
  FIELD_3BD (unknown_30, 0);
  FIELD_T (unknown_48, 0);
  FIELD_T (unknown_50, 0);
  AEC_SUB (unknown_58, CamSymUnit);
  FIELD_T (unknown_78, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymMatDataEImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (data_version, 0);
  if (_obj->data_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymMatDataEImpl, "AcMgCamSymMatDataEImpl: unknown version");
    }
  FIELD_T (unknown_10, 0);
  AEC_SUB (unknown_18, CamSymUnit);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymMatDataImpl)
  AEC_BASE (AcMgCamSymMatDataEImpl);
  FIELD_BS (mat_version, 0);
  if (_obj->mat_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymMatDataImpl, "AcMgCamSymMatDataImpl: unknown version");
    }
  AEC_SUB (unknown_48, CamSymUnit);
  AEC_SUB (unknown_68, CamSymUnit);
  AEC_SUB (unknown_88, CamSymUnit);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymVectorImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (data_version, 0);
  if (_obj->data_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymVectorImpl, "AcMgCamSymVectorImpl: unknown version");
    }
  FIELD_B (has_units, 0);
  if (_obj->has_units)
    {
      AEC_REPEAT (2, units, Dwg_AcMgCamSymVectorImpl_units, i1)
          AEC_SUB (units[i1].unit, CamSymUnit);
      AEC_END_REPEAT (units)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymCamDataImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (data_version, 0);
  if (_obj->data_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymCamDataImpl, "AcMgCamSymCamDataImpl: unknown version");
    }
  AEC_SUB (profile, AcMgCamSymProfDataImpl);
  AEC_SUB (nc, AcMgCamSymNCDataImpl);
  AEC_SUB (material, AcMgCamSymMatDataImpl);
  FIELD_B (unknown_1e0, 0);
  AEC_SUB (unknown_1e8, CamSymUnit);
  FIELD_B (unknown_208, 0);
  AEC_SUB (unknown_210, CamSymCustomUnit);
  AEC_SUB (unknown_240, AcMgCamSymVectorImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymCircCamDataImpl)
  AEC_BASE (AcMgCamSymCamDataImpl);
  FIELD_BS (circ_version, 0);
  if (_obj->circ_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymCircCamDataImpl, "AcMgCamSymCircCamDataImpl: unknown version");
    }
  FIELD_BS (unknown_25a, 0);
  FIELD_B (unknown_25c, 0);
  AEC_SUB (unknown_260, CamSymUnit);
  AEC_SUB (unknown_280, CamSymUnit);
  AEC_SUB (unknown_2a0, CamSymUnit);
  AEC_SUB (unknown_2c0, CamSymUnit);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymCylinCamDataImpl)
  AEC_BASE (AcMgCamSymCircCamDataImpl);
  FIELD_BS (cylin_version, 0);
  if (_obj->cylin_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymCylinCamDataImpl, "AcMgCamSymCylinCamDataImpl: unknown version");
    }
  AEC_SUB (unknown_2e8, AcMgCamSymVectorImpl);
  FIELD_B (unknown_2e2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymConeCamDataImpl)
  AEC_BASE (AcMgCamSymCylinCamDataImpl);
  FIELD_BS (cone_version, 0);
  if (_obj->cone_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymConeCamDataImpl, "AcMgCamSymConeCamDataImpl: unknown version");
    }
  AEC_SUB (unknown_308, CamSymUnit);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymCurveSegmentImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (unknown_a, 0);
  FIELD_BS (unknown_c, 0);
  FIELD_BD (unknown_10, 0);
  FIELD_B (unknown_18, 0);
  FIELD_B (unknown_19, 0);
  AEC_REPEAT (13, units, Dwg_AcMgCamSymCurveSegmentImpl_units, i1)
      AEC_SUB (units[i1].unit, CamSymUnit);
  AEC_END_REPEAT (units)
  FIELD_B (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymCurveImpl)
  FIELD_BS (data_version, 0);
  if (_obj->data_version != 0xa0 && _obj->data_version != 0xa1)
    {
      AEC_UNSUPPORTED (AcMgCamSymCurveImpl, "AcMgCamSymCurveImpl: unknown version");
    }
  FIELD_B (unknown_a, 0);
  FIELD_BS (unknown_c, 0);
  FIELD_BS (unknown_e, 0);
  FIELD_BS (unknown_10, 0);
  AEC_REPEAT (7, units, Dwg_AcMgCamSymCurveImpl_units, i1)
      AEC_SUB (units[i1].unit, CamSymUnit);
  AEC_END_REPEAT (units)
  FIELD_BL (unknown_20, 0);
  AEC_SUB (unknown_28, CamSymUnit);
  FIELD_BD (unknown_48, 0);
  FIELD_BL (num_segments, 0);
  if (_obj->num_segments < 0x80000000)
    {
      AEC_REPEAT (_obj->num_segments, segments, Dwg_AcMgCamSymCurveImpl_segments, i1)
          AEC_SUB (segments[i1].segment, AcMgCamSymCurveSegmentImpl);
      AEC_END_REPEAT (segments)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymCylinCamExpShapeDataImpl)
  AEC_BASE (AcMgCamSymCylinCamDataImpl);
  FIELD_BS (shape_version, 0);
  if (_obj->shape_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymCylinCamExpShapeDataImpl, "AcMgCamSymCylinCamExpShapeDataImpl: unknown version");
    }
  FIELD_BS (unknown_302, 0);
  FIELD_B (unknown_304, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymDiagDataImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (data_version, 0);
  if (_obj->data_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymDiagDataImpl, "AcMgCamSymDiagDataImpl: unknown version");
    }
  FIELD_BS (unknown_c, 0);
  AEC_REPEAT (2, units, Dwg_AcMgCamSymDiagDataImpl_units, i1)
      AEC_SUB (units[i1].unit, CamSymUnit);
  AEC_END_REPEAT (units)
  FIELD_B (unknown_18, 0);
  FIELD_B (unknown_19, 0);
  FIELD_B (unknown_1a, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_T (unknown_30, 0);
  FIELD_B (unknown_38, 0);
  FIELD_B (unknown_39, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymFolDataImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (data_version, 0);
  if (_obj->data_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymFolDataImpl, "AcMgCamSymFolDataImpl: unknown version");
    }
  FIELD_BS (unknown_c, 0);
  AEC_SUB (unknown_10, CamSymUnit);
  AEC_SUB (unknown_30, CamSymUnit);
  FIELD_B (unknown_50, 0);
  AEC_SUB (unknown_58, CamSymUnit);
  AEC_SUB (unknown_78, CamSymUnit);
  FIELD_BS (unknown_98, 0);
  AEC_SUB (unknown_a0, CamSymUnit);
  AEC_SUB (unknown_c0, CamSymUnit);
  AEC_SUB (unknown_e0, CamSymUnit);
  AEC_SUB (unknown_100, CamSymUnit);
  FIELD_BS (unknown_120, 0);
  AEC_SUB (material, AcMgCamSymMatDataImpl);
  AEC_SUB (material_e, AcMgCamSymMatDataEImpl);
  AEC_SUB (unknown_208, CamSymUnit);
  AEC_SUB (unknown_228, CamSymUnit);
  AEC_SUB (unknown_248, CamSymUnit);
  FIELD_3BD (unknown_268, 0);
  AEC_SUB (unknown_280, CamSymUnit);
  AEC_SUB (unknown_2a0, CamSymUnit);
  FIELD_B (unknown_2c0, 0);
  AEC_SUB (unknown_2c8, CamSymCustomUnit);
  FIELD_BS (unknown_2f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymLineCamDataImpl)
  AEC_BASE (AcMgCamSymCamDataImpl);
  FIELD_BS (line_version, 0);
  if (_obj->line_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymLineCamDataImpl, "AcMgCamSymLineCamDataImpl: unknown version");
    }
  AEC_SUB (unknown_260, CamSymUnit);
  AEC_SUB (unknown_280, AcMgCamSymVectorImpl);
  AEC_REPEAT (4, units_298, Dwg_AcMgCamSymLineCamDataImpl_units_298, i1)
      AEC_SUB (units_298[i1].unit, CamSymUnit);
  AEC_END_REPEAT (units_298)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (CamSymUnitWithLabel)
  AEC_BASE (CamSymUnit);
  FIELD_T (label, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymResultsDataImpl)
  FIELD_B (unknown_8, 0);
  FIELD_BS (data_version, 0);
  if (_obj->data_version < 0xa0 || _obj->data_version > 0xa2)
    {
      AEC_UNSUPPORTED (AcMgCamSymResultsDataImpl, "AcMgCamSymResultsDataImpl: unknown version");
    }
  AEC_SUB (unknown_10, CamSymUnitWithLabel);
  FIELD_B (unknown_38, 0);
  AEC_REPEAT (5, units_40, Dwg_AcMgCamSymResultsDataImpl_units_40, i1)
      AEC_SUB (units_40[i1].unit, CamSymUnitWithLabel);
  AEC_END_REPEAT (units_40)
  FIELD_B (unknown_48, 0);
  AEC_REPEAT (3, units_50, Dwg_AcMgCamSymResultsDataImpl_units_50, i1)
      AEC_SUB (units_50[i1].unit, CamSymUnitWithLabel);
  AEC_END_REPEAT (units_50)
  FIELD_B (unknown_58, 0);
  AEC_REPEAT (8, units_60, Dwg_AcMgCamSymResultsDataImpl_units_60, i1)
      AEC_SUB (units_60[i1].unit, CamSymUnitWithLabel);
  AEC_END_REPEAT (units_60)
  FIELD_3BD (unknown_68, 0);
  FIELD_3BD (unknown_80, 0);
  FIELD_3BD (unknown_98, 0);
  AEC_REPEAT (4, units_b0, Dwg_AcMgCamSymResultsDataImpl_units_b0, i1)
      AEC_SUB (units_b0[i1].unit, CamSymUnitWithLabel);
  AEC_END_REPEAT (units_b0)
  FIELD_3BD (unknown_b8, 0);
  FIELD_3BD (unknown_d0, 0);
  FIELD_3BD (unknown_e8, 0);
  AEC_REPEAT (6, units_100, Dwg_AcMgCamSymResultsDataImpl_units_100, i1)
      AEC_SUB (units_100[i1].unit, CamSymUnitWithLabel);
  AEC_END_REPEAT (units_100)
  FIELD_B (unknown_108, 0);
  if (_obj->data_version >= 0xa1)
    {
      AEC_REPEAT (6, units_110, Dwg_AcMgCamSymResultsDataImpl_units_110, i1)
          AEC_SUB (units_110[i1].unit, CamSymUnitWithLabel);
      AEC_END_REPEAT (units_110)
    }
  AEC_REPEAT (6, units_118, Dwg_AcMgCamSymResultsDataImpl_units_118, i1)
      AEC_SUB (units_118[i1].unit, CamSymUnitWithLabel);
  AEC_END_REPEAT (units_118)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymSwingFolDataImpl)
  AEC_BASE (AcMgCamSymFolDataImpl);
  FIELD_BS (swing_version, 0);
  if (_obj->swing_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymSwingFolDataImpl, "AcMgCamSymSwingFolDataImpl: unknown version");
    }
  FIELD_BS (unknown_2fc, 0);
  AEC_SUB (unknown_300, AcMgCamSymVectorImpl);
  AEC_SUB (unknown_318, CamSymUnit);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcMgCamSymTransFolDataImpl)
  AEC_BASE (AcMgCamSymFolDataImpl);
  FIELD_BS (trans_version, 0);
  if (_obj->trans_version != 0xa0)
    {
      AEC_UNSUPPORTED (AcMgCamSymTransFolDataImpl, "AcMgCamSymTransFolDataImpl: unknown version");
    }
  AEC_SUB (unknown_300, CamSymUnit);
  AEC_SUB (unknown_320, CamSymUnit);
  AEC_SUB (unknown_340, CamSymUnit);
  AEC_SUB (unknown_360, CamSymUnit);
  FIELD_B (unknown_380, 0);
  AEC_SUB (unknown_388, CamSymUnit);
  AEC_SUB (unknown_3a8, CamSymUnit);
  FIELD_BS (unknown_3c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfAssociativity)
  FIELD_RC (unknown_0, 0);
  FIELD_RC (unknown_1, 0);
  FIELD_RC (unknown_2, 0);
  FIELD_RC (unknown_3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfAttGeneralMgrImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (geom_group_mgrs, DbRefAcMeValSet);
  AEC_SUB (obj_group_mgrs, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AttrAttach)
  AEC_SUB (ref, DbRef);
  AEC_SUB (associativity, AcRfAssociativity);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AttrAttachAcMeValArray)
  FIELD_BL (num_attachs, 0);
  FIELD_BL (phys_length, 0);
  FIELD_BL (grow_length, 0);
  AEC_REPEAT (_obj->num_attachs, attachs, Dwg_AttrAttachAcMeValArray_attachs, i1)
      AEC_SUB (attachs[i1].attach, AttrAttach);
  AEC_END_REPEAT (attachs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfAttGrpManagerImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (attachs, AttrAttachAcMeValArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtReactor)
  AM_SUBCLASS (AmdtReactor)
  AEC_SUB (object_ref, DbRef);
  AEC_SUB (attached, DbRefAcMeValList);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfReactor)
  AEC_BASE (AmdtReactor);
  AM_SUBCLASS (AcRfReactor)
  AEC_SUB (owner_ref, DbRef);
  FIELD_RC (has_geom, 0);
  if (_obj->has_geom != 0)
    {
      AEC_SUB (geom, AcRfGeom);
    }
  FIELD_B (active_notification, 0);
  FIELD_B (changed_state, 0);
  FIELD_B (deleted_state, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfFilterReactor)
  AEC_BASE (AcRfReactor);
  AM_SUBCLASS (AcRfFilterReactor)
  AEC_SUB (ref_70, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfInsAdjusterImpl)
  AEC_BASE (AcMeObjectImpl);
  AEC_SUB (inserts, DbRefAcMeValSet);
  AEC_SUB (owners, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfInsAdjusterMgr)
  AEC_BASE (AcMeObjectImpl);
  AM_SUBCLASS (AcRfInsAdjusterMgr)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfInsReactor)
  AEC_BASE (AmdtReactor);
  AM_SUBCLASS (AcRfInsReactor)
  AEC_SUB (owner_ref, DbRef);
  FIELD_B (owner_erased, 0);
  FIELD_BL (num_inserts, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfMCADAPIAttHolderImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BL (num_atts, 0);
  if ((_obj->num_atts & 0x80000000) == 0)
    {
      AEC_REPEAT (_obj->num_atts, atts, Dwg_AcRfMCADAPIAttHolderImpl_atts, i1)
          FIELD_RCd (atts[i1].type, 0);
          FIELD_HANDLE (atts[i1].id, 3, 0);
      AEC_END_REPEAT (atts)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfObjAttGroupMgrImpl)
  AEC_BASE (AcRfAttGrpManagerImpl);
  AEC_SUB (object_ref, DbRef);
  AEC_SUB (refs_68, DbRefAcMeValSet);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcRfVportInsAdjusterImpl)
  AEC_BASE (AcRfInsAdjusterImpl);
  AEC_SUB (viewport, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCString)
  FIELD_T (text, 0);
  FIELD_BS (flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCColumnDefImpl)
  AEC_SUB (name, AcmCString);
  AEC_SUB (caption, AcmCString);
  FIELD_BS (type, 0);
  FIELD_BS (caption_align, 0);
  FIELD_BS (data_align, 0);
  FIELD_BS (caption_align_2, 0);
  FIELD_BS (data_align_2, 0);
  FIELD_BS (index, 0);
  FIELD_BS (precision, 0);
  FIELD_BS (data_type, 0);
  FIELD_BD (width, 0);
  AEC_SUB (unknown_60, AcmCString);
  FIELD_B (is_visible, 0);
  FIELD_B (is_summed, 0);
  AEC_SUB (data, AcmCString);
  FIELD_B (is_locked, 0);
  FIELD_BS (leading_zeros, 0);
  AEC_SUB (display_prompt, AcmCString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBalloonServiceNoBalloon)
  AM_SUBCLASS (AcmCBalloonServiceNoBalloon)
  FIELD_BL (num_column_list, 0);
  FIELD_VECTOR (column_list, BL, num_column_list, 0);
  FIELD_BD (horiz_distance, 0);
  FIELD_BD (vert_distance, 0);
  AEC_SUB (pattern, AcmCString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBalloonServiceCircular2text)
  AEC_BASE (AcmCBalloonServiceNoBalloon);
  AM_SUBCLASS (AcmCBalloonServiceCircular2text)
  AEC_SUB (pattern2, AcmCString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBalloonServiceBlock)
  AM_SUBCLASS (AcmCBalloonServiceBlock)
  AEC_SUB (name, AcmCString);
  FIELD_RCd (attach_type, 0);
  FIELD_BD (horiz_distance, 0);
  FIELD_BD (vert_distance, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBalloonStdImpl)
  FIELD_BS (arrow, 0);
  FIELD_BS (default_balloon_type, 0);
  FIELD_BD (text_height, 0);
  FIELD_CMC (color, 0);
  FIELD_RCd (attach_type, 0);
  if (_obj->default_balloon_type == 2 || (_obj->default_balloon_type >= 4 && _obj->default_balloon_type <= 7))
    {
      AEC_SUB (default_service, AcmCBalloonServiceNoBalloon);
    }
  if (_obj->default_balloon_type == 3)
    {
      AEC_SUB (default_service_2text, AcmCBalloonServiceCircular2text);
    }
  if (_obj->default_balloon_type == 1000)
    {
      AEC_SUB (default_service_block, AcmCBalloonServiceBlock);
    }
  AEC_SUB (service_circular, AcmCBalloonServiceNoBalloon);
  AEC_SUB (service_open, AcmCBalloonServiceNoBalloon);
  AEC_SUB (service_linear, AcmCBalloonServiceNoBalloon);
  AEC_SUB (service_circular2text, AcmCBalloonServiceCircular2text);
  AEC_SUB (service_polygon, AcmCBalloonServiceNoBalloon);
  AEC_SUB (service_zigzag, AcmCBalloonServiceNoBalloon);
  AEC_SUB (service_block, AcmCBalloonServiceBlock);
  FIELD_B (aux_using, 0);
  if (_obj->aux_using)
    {
      FIELD_BS (aux_arrow, 0);
    }
  FIELD_BD (size_factor, 0);
  FIELD_CMC (balloon_color, 0);
  FIELD_BD (arrow_inset, 0);
  FIELD_B (text_height_by_standard, 0);
  FIELD_B (arrow_by_standard, 0);
  FIELD_B (aux_arrow_by_standard, 0);
  FIELD_B (color_by_standard, 0);
  FIELD_HANDLE (unknown_88, 5, 0);
  FIELD_BS (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCPartListStdImpl)
  FIELD_BS (attach_point, 0);
  FIELD_B (is_heading_enabled, 0);
  FIELD_BD (unknown_10, 0);
  FIELD_BD (unknown_18, 0);
  FIELD_BS (multiple_row, 0);
  FIELD_CMC (head_text_color, 0);
  FIELD_CMC (frame_color, 0);
  FIELD_BD (heading_gap, 0);
  FIELD_BD (row_gap, 0);
  AEC_REPEAT (4, unknown_78s, Dwg_AcmCPartListStdImpl_unknown_78s, i1)
      FIELD_BD (unknown_78s[i1].unknown_78, 0);
  AEC_END_REPEAT (unknown_78s)
  AEC_REPEAT (4, unknown_98s, Dwg_AcmCPartListStdImpl_unknown_98s, i1)
      FIELD_BD (unknown_98s[i1].unknown_98, 0);
  AEC_END_REPEAT (unknown_98s)
  FIELD_BD (head_text_height, 0);
  FIELD_B (title, 0);
  AEC_SUB (unknown_c8, AcmCString);
  FIELD_BL (text_control_head, 0);
  FIELD_BL (text_control_data, 0);
  FIELD_BL (num_unknown_e8, 0);
  FIELD_VECTOR (unknown_e8, BL, num_unknown_e8, 0);
  FIELD_T (unknown_f0, 0);
  FIELD_BS (unknown_f0_flags, 0);
  FIELD_B (filter_empty, 0);
  FIELD_B (is_dsk, 0);
  AEC_STR_FLAG (has_unknown_f0, unknown_f0);
  if (_obj->has_unknown_f0)
    {
      FIELD_BL (num_blocks_ids, 0);
      HANDLE_VECTOR (blocks_ids, num_blocks_ids, 5, 0);
    }
  FIELD_HANDLE (unknown_118, 5, 0);
  FIELD_B (is_grip_frame_enabled, 0);
  FIELD_BD (data_text_height, 0);
  FIELD_HANDLE (text_style_id_130, 5, 0);
  FIELD_HANDLE (text_style_id_138, 5, 0);
  FIELD_CMC (data_text_color, 0);
  FIELD_CMC (unknown_160, 0);
  FIELD_CMC (column_line_color, 0);
  FIELD_B (is_bold_vertical_line, 0);
  FIELD_B (is_column_split_enable, 0);
  FIELD_BL (column_split_wrap, 0);
  FIELD_BL (column_split_style, 0);
  FIELD_BL (column_split_rows, 0);
  FIELD_BL (column_split_sections, 0);
  FIELD_B (text_style_by_standard_1b4, 0);
  FIELD_B (text_style_by_standard_1b5, 0);
  FIELD_B (head_text_height_by_standard, 0);
  FIELD_B (data_text_height_by_standard, 0);
  FIELD_B (head_text_color_by_standard, 0);
  FIELD_B (data_text_color_by_standard, 0);
  FIELD_B (attach_point_by_standard, 0);
  FIELD_HANDLE (unknown_1c0, 5, 0);
  FIELD_BS (unknown_1c8, 0);
  FIELD_HANDLE (unknown_1d0, 5, 0);
  FIELD_BS (unknown_1d8, 0);
  FIELD_HANDLE (unknown_1e0, 5, 0);
  FIELD_BS (unknown_1e8, 0);
  FIELD_B (is_column_split_wrap_around_title, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BL (num_columns, 0);
  AEC_REPEAT (_obj->num_columns, columns, Dwg_AcmBOMStdImpl_columns, i1)
      AEC_SUB (columns[i1].column, AcmCColumnDefImpl);
  AEC_END_REPEAT (columns)
  FIELD_BS (unknown_a0, 0);
  AEC_SUB (balloon_std, AcmCBalloonStdImpl);
  FIELD_BL (prn_line_1, 0);
  FIELD_BL (prn_line_2, 0);
  FIELD_BL (prn_line_3, 0);
  FIELD_BL (prn_line_4, 0);
  FIELD_BL (prn_line_5, 0);
  FIELD_BS (prn_page_prop_c4, 0);
  FIELD_BS (prn_is_header_used, 0);
  FIELD_T (prn_page_text, 0);
  FIELD_BS (prn_height_1, 0);
  FIELD_BS (prn_height_2, 0);
  FIELD_BS (prn_height_3, 0);
  FIELD_T (prn_title_font, 0);
  FIELD_BS (prn_title_font_size, 0);
  FIELD_BS (prn_title_font_bold, 0);
  FIELD_BS (prn_title_font_italic, 0);
  FIELD_T (prn_heading_font, 0);
  FIELD_BS (prn_heading_font_size, 0);
  FIELD_BS (prn_heading_font_bold, 0);
  FIELD_BS (prn_heading_font_italic, 0);
  FIELD_T (prn_item_font, 0);
  FIELD_BS (prn_item_font_size, 0);
  FIELD_BS (prn_item_font_bold, 0);
  FIELD_BS (prn_item_font_italic, 0);
  FIELD_BS (prn_page_prop_106, 0);
  FIELD_BS (prn_margin_1, 0);
  FIELD_BS (prn_margin_2, 0);
  FIELD_BS (prn_margin_3, 0);
  FIELD_BS (prn_margin_4, 0);
  AEC_SUB (part_list_std, AcmCPartListStdImpl);
  AEC_SUB (item_number_start, AcmCString);
  FIELD_BS (item_number_step, 0);
  AEC_SUB (current_bom_name, AcmCString);
  FIELD_BL (num_unknown_150, 0);
  AEC_REPEAT (_obj->num_unknown_150, unknown_150s, Dwg_AcmBOMStdImpl_unknown_150s, i1)
      AEC_SUB (unknown_150s[i1].unknown_150, AcmCString);
  AEC_END_REPEAT (unknown_150s)
  FIELD_BS (default_bom_view_type, 0);
  AEC_SUB (default_bom_view_name, AcmCString);
  FIELD_B (default_bom_view_flag, 0);
  FIELD_BL (num_prop_cols, 0);
  FIELD_VECTOR (prop_cols, BL, num_prop_cols, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdANSIImpl)
  AEC_BASE (AcmBOMStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdBSIImpl)
  AEC_BASE (AcmBOMStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdISOImpl)
  AEC_BASE (AcmBOMStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdCSNImpl)
  AEC_BASE (AcmBOMStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdDINImpl)
  AEC_BASE (AcmBOMStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdGBImpl)
  AEC_BASE (AcmBOMStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCPartListStdGOSTImpl)
  AEC_BASE (AcmCPartListStdImpl);
  FIELD_B (is_auto_sort, 0);
  FIELD_B (is_export_skip_part_enable, 0);
  FIELD_B (unknown_202, 0);
  FIELD_B (unknown_203, 0);
  FIELD_B (unknown_204, 0);
  FIELD_BL (layout_start_from, 0);
  FIELD_BL (layout_increase_by, 0);
  FIELD_BL (layout_skip_category_lines, 0);
  FIELD_BL (export_skip_category_lines, 0);
  AEC_REPEAT (18, unknown_218s, Dwg_AcmCPartListStdGOSTImpl_unknown_218s, i1)
      AEC_SUB (unknown_218s[i1].unknown_218, AcmCString);
  AEC_END_REPEAT (unknown_218s)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdGOSTImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BL (num_columns, 0);
  AEC_REPEAT (_obj->num_columns, columns, Dwg_AcmBOMStdGOSTImpl_columns, i1)
      AEC_SUB (columns[i1].column, AcmCColumnDefImpl);
  AEC_END_REPEAT (columns)
  FIELD_BS (unknown_a0, 0);
  AEC_SUB (balloon_std, AcmCBalloonStdImpl);
  FIELD_BL (prn_line_1, 0);
  FIELD_BL (prn_line_2, 0);
  FIELD_BL (prn_line_3, 0);
  FIELD_BL (prn_line_4, 0);
  FIELD_BL (prn_line_5, 0);
  FIELD_BS (prn_page_prop_c4, 0);
  FIELD_BS (prn_is_header_used, 0);
  FIELD_T (prn_page_text, 0);
  FIELD_BS (prn_height_1, 0);
  FIELD_BS (prn_height_2, 0);
  FIELD_BS (prn_height_3, 0);
  FIELD_T (prn_title_font, 0);
  FIELD_BS (prn_title_font_size, 0);
  FIELD_BS (prn_title_font_bold, 0);
  FIELD_BS (prn_title_font_italic, 0);
  FIELD_T (prn_heading_font, 0);
  FIELD_BS (prn_heading_font_size, 0);
  FIELD_BS (prn_heading_font_bold, 0);
  FIELD_BS (prn_heading_font_italic, 0);
  FIELD_T (prn_item_font, 0);
  FIELD_BS (prn_item_font_size, 0);
  FIELD_BS (prn_item_font_bold, 0);
  FIELD_BS (prn_item_font_italic, 0);
  FIELD_BS (prn_page_prop_106, 0);
  FIELD_BS (prn_margin_1, 0);
  FIELD_BS (prn_margin_2, 0);
  FIELD_BS (prn_margin_3, 0);
  FIELD_BS (prn_margin_4, 0);
  AEC_SUB (part_list_std, AcmCPartListStdGOSTImpl);
  AEC_SUB (item_number_start, AcmCString);
  FIELD_BS (item_number_step, 0);
  AEC_SUB (current_bom_name, AcmCString);
  FIELD_BL (num_unknown_150, 0);
  AEC_REPEAT (_obj->num_unknown_150, unknown_150s, Dwg_AcmBOMStdGOSTImpl_unknown_150s, i1)
      AEC_SUB (unknown_150s[i1].unknown_150, AcmCString);
  AEC_END_REPEAT (unknown_150s)
  FIELD_BS (default_bom_view_type, 0);
  AEC_SUB (default_bom_view_name, AcmCString);
  FIELD_B (default_bom_view_flag, 0);
  FIELD_BL (num_prop_cols, 0);
  FIELD_VECTOR (prop_cols, BL, num_prop_cols, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBOMStdJISImpl)
  AEC_BASE (AcmBOMStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBalloonImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_BL (type, 0);
  FIELD_BL (collection_type, 0);
  FIELD_BS (num_ids, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcmCBalloonImp_ids, i1)
      FIELD_HANDLE (ids[i1].id, 4, 0);
  AEC_END_REPEAT (ids)
  FIELD_HANDLE (user_type_id, 5, 0);
  FIELD_RCd (attach_type, 0);
  FIELD_B (ignore_horizontal_swap, 0);
  FIELD_BD (arrow_inset, 0);
  FIELD_3BD (unknown_78, 0);
  FIELD_B (is_orphaned, 0);
  AEC_SUB (comp_view, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBalloonImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (balloon, AcmCBalloonImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbDictionary)
  FIELD_BL (numitems, 0);
  FIELD_BS (cloning, 281);
  FIELD_RC (is_hardowner, 280);
  AEC_REPEAT (_obj->numitems, items, Dwg_OdDbDictionary_items, i1)
      FIELD_T (items[i1].text, 3);
      FIELD_HANDLE (items[i1].itemhandle, 2, 350);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBomImpl)
  FIELD_BL (class_version, 0);
  AEC_SUB (name, AcmCString);
  FIELD_B (calc_num_item, 0);
  FIELD_BS (num_rows, 0);
  AEC_REPEAT (_obj->num_rows, rows, Dwg_AcmBomImpl_rows, i1)
      FIELD_HANDLE (rows[i1].row, 4, 0);
  AEC_END_REPEAT (rows)
  FIELD_HANDLE (data_entry_id, 5, 0);
  FIELD_HANDLE (block_ref_id, 4, 0);
  FIELD_BS (num_sheet_ids, 0);
  AEC_REPEAT (_obj->num_sheet_ids, assoc_sheet_ids, Dwg_AcmBomImpl_assoc_sheet_ids, i1)
      FIELD_HANDLE (assoc_sheet_ids[i1].id, 4, 0);
  AEC_END_REPEAT (assoc_sheet_ids)
  FIELD_B (is_expanded_bom, 0);
  AEC_SUB (struct_separator, AcmCString);
  FIELD_B (use_assembly_path, 0);
  FIELD_B (visible, 0);
  AEC_SUB (item_number_start, AcmCString);
  FIELD_BS (item_number_step, 0);
  if (_obj->class_version > 140)
    {
      FIELD_B (add_to_browser, 0);
      FIELD_B (single_acm_part_bom, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBom)
  AEC_BASE (OdDbDictionary);
  AM_SUBCLASS (AcmBom)
  AEC_SUB (impl, AcmBomImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBomRowImpl_AcmCBalloonAssocItem)
  AEC_SUB (ref, DbRef);
  FIELD_BL (num_ids, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcmBomRowImpl_AcmCBalloonAssocItem_ids, i1)
      FIELD_HANDLE (ids[i1].id, 4, 0);
  AEC_END_REPEAT (ids)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBomRowImpl_AcmCPartAssocItem)
  FIELD_B (unknown_0, 0);
  AEC_SUB (refs, DbRefAcMeValArray);
  FIELD_BL (num_ids, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcmBomRowImpl_AcmCPartAssocItem_ids, i1)
      FIELD_HANDLE (ids[i1].id, 4, 0);
  AEC_END_REPEAT (ids)
  FIELD_BL (num_balloons, 0);
  AEC_REPEAT (_obj->num_balloons, balloons, Dwg_AcmBomRowImpl_AcmCPartAssocItem_balloons, i1)
      AEC_SUB (balloons[i1].balloon, AcmBomRowImpl_AcmCBalloonAssocItem);
  AEC_END_REPEAT (balloons)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBomRowImpl)
  FIELD_BL (class_version, 0);
  FIELD_BL (rank, 0);
  AEC_SUB (name, AcmCString);
  FIELD_BL (no_item, 0);
  FIELD_HANDLE (data_entry_id, 5, 0);
  FIELD_B (calc_num_item, 0);
  FIELD_B (is_expanded, 0);
  FIELD_BL (num_parts, 0);
  AEC_REPEAT (_obj->num_parts, parts, Dwg_AcmBomRowImpl_parts, i1)
      AEC_SUB (parts[i1].part, AcmBomRowImpl_AcmCPartAssocItem);
  AEC_END_REPEAT (parts)
  FIELD_BS (num_balloons, 0);
  AEC_REPEAT (_obj->num_balloons, all_balloons, Dwg_AcmBomRowImpl_all_balloons, i1)
      FIELD_HANDLE (all_balloons[i1].id_50, 4, 0);
  AEC_END_REPEAT (all_balloons)
  FIELD_BS (num_unknown_58, 0);
  AEC_REPEAT (_obj->num_unknown_58, all_balloons_with_mirrors, Dwg_AcmBomRowImpl_all_balloons_with_mirrors, i1)
      FIELD_HANDLE (all_balloons_with_mirrors[i1].id_58, 4, 0);
  AEC_END_REPEAT (all_balloons_with_mirrors)
  FIELD_BS (num_struct_rows, 0);
  AEC_REPEAT (_obj->num_struct_rows, struct_rows, Dwg_AcmBomRowImpl_struct_rows, i1)
      FIELD_HANDLE (struct_rows[i1].id_48, 4, 0);
  AEC_END_REPEAT (struct_rows)
  FIELD_B (is_hidden, 0);
  FIELD_B (is_phantomed, 0);
  FIELD_BS (num_nm_rows, 0);
  AEC_REPEAT (_obj->num_nm_rows, nm_rows, Dwg_AcmBomRowImpl_nm_rows, i1)
      FIELD_HANDLE (nm_rows[i1].id_68, 4, 0);
  AEC_END_REPEAT (nm_rows)
  AEC_SUB (unknown_70, DbRef);
  FIELD_BS (num_nm_owner_rows, 0);
  AEC_REPEAT (_obj->num_nm_owner_rows, nm_owner_rows, Dwg_AcmBomRowImpl_nm_owner_rows, i1)
      FIELD_HANDLE (nm_owner_rows[i1].id_90, 4, 0);
  AEC_END_REPEAT (nm_owner_rows)
  FIELD_HANDLE (predator, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmBomRowStructImpl)
  AEC_BASE (AcmBomRowImpl);
  AEC_SUB (unknown_b0, DbRef);
  FIELD_BS (num_unknown_d0, 0);
  AEC_REPEAT (_obj->num_unknown_d0, unknown_d0, Dwg_AcmBomRowStructImpl_unknown_d0, i1)
      FIELD_HANDLE (unknown_d0[i1].id_d0, 4, 0);
  AEC_END_REPEAT (unknown_d0)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBtrPathArray)
  FIELD_BL (num_paths, 0);
  AEC_REPEAT (_obj->num_paths, paths, Dwg_AcmCBtrPathArray_paths, i1)
      AEC_SUB (paths[i1].path, DbRefAcMeValArray);
  AEC_END_REPEAT (paths)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCBtrPathArray_Old)
  FIELD_BL (num_ids, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcmCBtrPathArray_Old_ids, i1)
      FIELD_HANDLE (ids[i1].id, 4, 0);
  AEC_END_REPEAT (ids)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCFCFImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_B (all_around, 0);
  FIELD_BS (var_e, 0);
  FIELD_BS (var_f, 0);
  FIELD_T (var_1b, 0);
  FIELD_T (var_1a, 0);
  FIELD_T (var_14, 0);
  FIELD_T (var_15, 0);
  FIELD_T (var_16, 0);
  FIELD_T (var_17, 0);
  FIELD_T (var_18, 0);
  FIELD_T (var_19, 0);
  FIELD_T (var_1c, 0);
  FIELD_T (var_1d, 0);
  FIELD_BS (var_4b, 0);
  FIELD_T (var_4d, 0);
  FIELD_T (var_4e, 0);
  FIELD_T (var_4f, 0);
  FIELD_T (var_4c, 0);
  FIELD_T (var_10, 0);
  FIELD_T (var_11, 0);
  FIELD_T (var_12, 0);
  FIELD_T (var_13, 0);
  if (am_sym_version > 204)
    {
      FIELD_BL (num_segments, 0);
      AEC_REPEAT (_obj->num_segments, segments, Dwg_AcmCFCFImp_segments, i1)
          FIELD_3BD (segments[i1].segment_start, 0);
          FIELD_3BD (segments[i1].segment_end, 0);
      AEC_END_REPEAT (segments)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCIdImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_BS (type_id, 0);
  FIELD_T (var_1e, 0);
  FIELD_T (var_5f, 0);
  FIELD_T (var_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCPartListImp_PartListImpStruct)
  AEC_SUB (unknown_8, AcmCString);
  AEC_SUB (unknown_20, AcmCString);
  AEC_SUB (unknown_38, AcmCString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmPartListGroupObjectImpl)
  FIELD_B (is_grouped, 0);
  if (_obj->is_grouped != 0)
    {
      FIELD_B (grouping_applied, 0);
      FIELD_BL (num_unknown_10, 0);
      FIELD_VECTOR (unknown_10, BL, num_unknown_10, 0);
      FIELD_BL (num_unknown_18, 0);
      AEC_REPEAT (_obj->num_unknown_18, unknown_18, Dwg_AcmPartListGroupObjectImpl_unknown_18, i1)
          FIELD_HANDLE (unknown_18[i1].id_18, 3, 0);
      AEC_END_REPEAT (unknown_18)
      FIELD_BL (num_group_ids, 0);
      AEC_REPEAT (_obj->num_group_ids, group_ids, Dwg_AcmPartListGroupObjectImpl_group_ids, i1)
          FIELD_HANDLE (group_ids[i1].id_20, 5, 0);
      AEC_END_REPEAT (group_ids)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCPartListImp)
  FIELD_B (is_reactored, 0);
  FIELD_3BD (unknown_38, 0);
  FIELD_BS (attach_point, 0);
  FIELD_B (is_heading_enabled, 0);
  FIELD_BD (width, 0);
  FIELD_BD (height, 0);
  FIELD_BL (title, 0);
  AEC_SUB (title_text, AcmCString);
  FIELD_BL (multiple_row, 0);
  FIELD_BL (unknown_94, 0);
  FIELD_BL (unknown_98, 0);
  FIELD_HANDLE (bom_id, 5, 0);
  FIELD_T (unknown_a8_text, 0);
  FIELD_BS (unknown_a8_flags, 0);
  AEC_STR_FLAG (has_unknown_a8_text, unknown_a8_text);
  if (_obj->has_unknown_a8_text)
    {
      FIELD_B (filter_empty, 0);
      FIELD_BL (num_custom_block_ids, 0);
      AEC_REPEAT (_obj->num_custom_block_ids, custom_block_ids, Dwg_AcmCPartListImp_custom_block_ids, i1)
          FIELD_HANDLE (custom_block_ids[i1].id_c8, 5, 0);
      AEC_END_REPEAT (custom_block_ids)
    }
  AEC_SUB (dsk_name, AcmCString);
  FIELD_BL (num_filter_ids, 0);
  AEC_REPEAT (_obj->num_filter_ids, filter_ids, Dwg_AcmCPartListImp_filter_ids, i1)
      FIELD_HANDLE (filter_ids[i1].id_e8, 3, 0);
  AEC_END_REPEAT (filter_ids)
  FIELD_BL (pos_or_sum, 0);
  FIELD_BL (num_unknown_f8, 0);
  AEC_REPEAT (_obj->num_unknown_f8, unknown_f8, Dwg_AcmCPartListImp_unknown_f8, i1)
      FIELD_HANDLE (unknown_f8[i1].id_f8, 5, 0);
  AEC_END_REPEAT (unknown_f8)
  FIELD_B (should_redraw, 0);
  FIELD_BL (num_columns, 0);
  AEC_REPEAT (_obj->num_columns, columns, Dwg_AcmCPartListImp_columns, i1)
      FIELD_BS (columns[i1].column_unknown_0, 0);
      FIELD_BD (columns[i1].column_unknown_8, 0);
  AEC_END_REPEAT (columns)
  FIELD_B (include_expanded_items, 0);
  FIELD_HANDLE (unknown_118, 5, 0);
  FIELD_B (is_grip_frame_enabled, 0);
  FIELD_B (is_formula_bar_enabled, 0);
  FIELD_B (is_result_bar_enabled, 0);
  FIELD_BL (num_unknown_128, 0);
  AEC_REPEAT (_obj->num_unknown_128, unknown_128, Dwg_AcmCPartListImp_unknown_128, i1)
      AEC_SUB (unknown_128[i1].struct_128, AcmCPartListImp_PartListImpStruct);
  AEC_END_REPEAT (unknown_128)
  FIELD_B (is_grid_lines_enabled, 0);
  AEC_SUB (group, AcmPartListGroupObjectImpl);
  AEC_SUB (comp_view, DbRef);
  FIELD_B (column_split_enable, 0);
  FIELD_BL (column_split_wrap, 0);
  FIELD_BL (column_split_style, 0);
  FIELD_BL (column_split_rows, 0);
  FIELD_BL (column_split_sections, 0);
  FIELD_BL (version_activated, 0);
  FIELD_B (column_split_wrap_around_title, 0);
  FIELD_HANDLE (title_id, 4, 0);
  FIELD_BD (title_height, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCSubJointImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_T (var_5d, 0);
  FIELD_T (var_5e, 0);
  FIELD_BS (unknown_58, 0);
  FIELD_BS (unknown_5c, 0);
  FIELD_BS (unknown_5e, 0);
  FIELD_B (unknown_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCWeldImpl)
  FIELD_BS (type, 0);
  FIELD_BS (var_2c, 0);
  FIELD_B (var_2a, 0);
  FIELD_T (var_28, 0);
  FIELD_T (var_1f, 0);
  FIELD_T (var_29, 0);
  FIELD_T (var_2b, 0);
  FIELD_T (var_21, 0);
  FIELD_T (var_23, 0);
  FIELD_T (var_20, 0);
  FIELD_T (var_24, 0);
  FIELD_T (var_25, 0);
  FIELD_T (var_27, 0);
  FIELD_T (var_26, 0);
  FIELD_T (var_22, 0);
  FIELD_B (iso_symbol, 0);
  FIELD_BS (var_58, 0);
  FIELD_BS (var_59, 0);
  FIELD_B (full, 0);
  FIELD_T (var_52, 0);
  FIELD_T (var_53, 0);
  FIELD_T (var_54, 0);
  FIELD_T (var_56, 0);
  FIELD_T (var_57, 0);
  if (am_sym_version >= 208)
    {
      FIELD_BS (var_61, 0);
      FIELD_B (var_62, 0);
      FIELD_T (var_63, 0);
      FIELD_T (var_64, 0);
      FIELD_T (var_65, 0);
      FIELD_T (var_66, 0);
      FIELD_T (var_67, 0);
      FIELD_T (var_68, 0);
      FIELD_T (var_69, 0);
      FIELD_T (var_6a, 0);
      if (am_sym_version > 208)
        {
          FIELD_T (var_6f, 0);
          FIELD_T (var_70, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCSubWeldingImp)
  FIELD_B (new_symbol_rev, 0);
  FIELD_3BD (unknown_38, 0);
  FIELD_BS (area_desc_type, 0);
  FIELD_B (field_weld, 0);
  FIELD_BS (identification_line, 0);
  FIELD_BS (association_type, 0);
  FIELD_B (closed_tail, 0);
  AEC_REPEAT (4, welds, Dwg_AcmCSubWeldingImp_welds, i1)
      FIELD_B (welds[i1].has_weld, 0);
      if (_obj->welds[i1].has_weld != 0)
        {
          AEC_SUB (welds[i1].weld, AcmCWeldImpl);
        }
  AEC_END_REPEAT (welds)
  FIELD_T (var_2d, 0);
  FIELD_T (var_50, 0);
  FIELD_T (var_51, 0);
  FIELD_T (var_55, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCSurfTextImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_RCd (sub_type, 0);
  FIELD_B (all_around, 0);
  FIELD_B (is_majority, 0);
  FIELD_B (forced_tail, 0);
  FIELD_T (var_4, 0);
  FIELD_T (var_d, 0);
  FIELD_T (var_7, 0);
  FIELD_T (var_5, 0);
  FIELD_T (var_a, 0);
  FIELD_T (var_9, 0);
  FIELD_T (var_8, 0);
  FIELD_T (var_2, 0);
  FIELD_T (var_3, 0);
  FIELD_T (var_0, 0);
  FIELD_T (var_1, 0);
  FIELD_T (var_b, 0);
  FIELD_T (var_6, 0);
  FIELD_T (var_c, 0);
  FIELD_BS (unknown_5e, 0);
  FIELD_BS (auto_adjustment, 0);
  FIELD_RCd (lay_from_curve, 0);
  FIELD_BS (num_unknown_60, 0);
  AEC_REPEAT (_obj->num_unknown_60, unknown_60, Dwg_AcmCSurfTextImp_unknown_60, i1)
      FIELD_HANDLE (unknown_60[i1].id_60, 4, 0);
  AEC_END_REPEAT (unknown_60)
  FIELD_BS (num_symbols, 0);
  AEC_REPEAT (_obj->num_symbols, symbols, Dwg_AcmCSurfTextImp_symbols, i1)
      FIELD_HANDLE (symbols[i1].id_68, 4, 0);
  AEC_END_REPEAT (symbols)
  if (am_sym_version >= 142)
    {
      FIELD_T (var_45, 0);
      FIELD_T (var_46, 0);
      FIELD_T (var_47, 0);
      if (am_sym_version >= 169)
        {
          FIELD_T (var_4a, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCSurfaceExtensionLine)
  FIELD_BS (num_points, 0);
  FIELD_BD (offset, 0);
  FIELD_BD (over_shot, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AcmCSurfaceExtensionLine_points, i1)
      FIELD_3BD (points[i1].point, 0);
  AEC_END_REPEAT (points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTaperImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_T (var_3e, 0);
  FIELD_T (var_3f, 0);
  FIELD_B (var_40, 0);
  FIELD_T (var_41, 0);
  FIELD_B (sym_above_curve, 0);
  FIELD_BD (sub_sym_angle, 0);
  FIELD_BD (dim_x, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTargetImp)
  FIELD_3BD (unknown_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTargetBalloonImp)
  AEC_BASE (AcmCTargetImp);
  FIELD_T (var_2f, 0);
  FIELD_T (var_30, 0);
  FIELD_BL (unknown_60, 0);
  FIELD_BL (orientation, 0);
  FIELD_RCd (unknown_68, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTargetCircularAreaImp)
  AEC_BASE (AcmCTargetImp);
  FIELD_BD (radius, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTargetLineImp)
  AEC_BASE (AcmCTargetImp);
  FIELD_3BD (unknown_60, 0);
  FIELD_B (draw_line, 0);
  FIELD_BD (factor, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTargetPointImp)
  AEC_BASE (AcmCTargetImp);
  FIELD_B (draw_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmCTargetRectangularAreaImp)
  AEC_BASE (AcmCTargetImp);
  FIELD_BD (angle, 0);
  FIELD_BD (x_size, 0);
  FIELD_BD (y_size, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDataDictionaryImpl)
  FIELD_BL (magic, 0);
  if (_obj->magic == 123456789)
    {
      FIELD_BL (class_version, 0);
      FIELD_BL (max_index, 0);
      if (_obj->class_version > 37)
        {
          if (_obj->class_version < 140)
            {
              FIELD_BL (num_entries, 0);
              AEC_REPEAT (_obj->num_entries, entries, Dwg_AcmDataDictionaryImpl_entries, i1)
                  FIELD_HANDLE (entries[i1].entry, 4, 0);
              AEC_END_REPEAT (entries)
            }
          else
            {
              AEC_SUB (entry_set, DbRefAcMeValSet);
            }
        }
      if (_obj->class_version > 126)
        {
          if (_obj->class_version < 140)
            {
              FIELD_BL (num_old_paths, 0);
              AEC_REPEAT (_obj->num_old_paths, old_paths, Dwg_AcmDataDictionaryImpl_old_paths, i1)
                  AEC_SUB (old_paths[i1].old_path, AcmCBtrPathArray_Old);
              AEC_END_REPEAT (old_paths)
            }
          else
            {
              AEC_SUB (paths, AcmCBtrPathArray);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDataDictionary)
  AEC_BASE (OdDbDictionary);
  AM_SUBCLASS (AcmDataDictionary)
  AEC_SUB (impl, AcmDataDictionaryImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDataEntryImpl_AcmCAttribute)
  AEC_SUB (name, AcmCString);
  AEC_SUB (value, AcmCString);
  AEC_SUB (unknown_30, AcmCString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDataEntryImpl)
  FIELD_BL (unknown_c, 0);
  FIELD_BL (class_version, 0);
  FIELD_BL (index, 0);
  FIELD_BL (num_attributes, 0);
  AEC_REPEAT (_obj->num_attributes, attributes, Dwg_AcmDataEntryImpl_attributes, i1)
      AEC_SUB (attributes[i1].attribute, AcmDataEntryImpl_AcmCAttribute);
  AEC_END_REPEAT (attributes)
  FIELD_BL (num_assocs, 0);
  AEC_REPEAT (_obj->num_assocs, assocs, Dwg_AcmDataEntryImpl_assocs, i1)
      FIELD_3BD (assocs[i1].assoc_vector, 0);
      FIELD_HANDLE (assocs[i1].assoc_id, 4, 0);
  AEC_END_REPEAT (assocs)
  FIELD_BL (num_row_ids, 0);
  AEC_REPEAT (_obj->num_row_ids, row_ids, Dwg_AcmDataEntryImpl_row_ids, i1)
      FIELD_HANDLE (row_ids[i1].id_28, 4, 0);
  AEC_END_REPEAT (row_ids)
  FIELD_BL (num_part_references, 0);
  AEC_REPEAT (_obj->num_part_references, part_references, Dwg_AcmDataEntryImpl_part_references, i1)
      FIELD_HANDLE (part_references[i1].id_30, 4, 0);
  AEC_END_REPEAT (part_references)
  FIELD_BL (num_unknown_38, 0);
  FIELD_VECTOR (unknown_38, BL, num_unknown_38, 0);
  FIELD_BL (external_index, 0);
  FIELD_B (external_flag, 0);
  FIELD_B (is_dependant, 0);
  FIELD_HANDLE (dependant_data_entry, 4, 0);
  FIELD_B (is_hidden, 0);
  FIELD_B (exclude_from_part_list, 0);
  FIELD_BL (num_standard_part_attributes, 0);
  AEC_REPEAT (_obj->num_standard_part_attributes, standard_part_attributes, Dwg_AcmDataEntryImpl_standard_part_attributes, i1)
      AEC_SUB (standard_part_attributes[i1].attribute, AcmDataEntryImpl_AcmCAttribute);
  AEC_END_REPEAT (standard_part_attributes)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDataEntryBlockImpl)
  AEC_BASE (AcmDataEntryImpl);
  FIELD_BS (block_version, 0);
  FIELD_BL (unknown_68, 0);
  AEC_SUB (block, DbRef);
  AEC_SUB (name, AcmCString);
  FIELD_B (is_name_locked, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDataEntryPartImpl)
  AEC_BASE (AcmDataEntryImpl);
  FIELD_BS (part_version, 0);
  AEC_SUB (part, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSymbolImpl_ExtensionLines)
  FIELD_BS (num_lines, 0);
  AEC_REPEAT (_obj->num_lines, lines, Dwg_AcmSymbolImpl_ExtensionLines_lines, i1)
      AEC_SUB (lines[i1].line, AcmCSurfaceExtensionLine);
  AEC_END_REPEAT (lines)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (id, AcmCIdImp);
  AEC_SUB (extension_lines, AcmSymbolImpl_ExtensionLines);
  FIELD_B (far_side_status, 0);
  FIELD_B (has_sil_leader, 0);
  if (_obj->has_sil_leader != 0)
    {
      AEC_SUB (sil_leader, AcmCLeaderGeneral);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumIdImpl)
  AEC_BASE (AcmIdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumId)
  AM_SUBCLASS (AcmDatumId)
  am_sym_leader = (BITCODE_BL)(2);
  AEC_SUB (impl, AcmDatumIdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_B (draw_leader_arrow, 0);
  FIELD_BD (hatch_angle, 0);
  FIELD_BD (hatch_dist, 0);
  FIELD_BD (unknown_e0, 0);
  FIELD_BD (unknown_e8, 0);
  FIELD_BD (point_size, 0);
  FIELD_CMC (point_color, 0);
  FIELD_HANDLE (border_line_id, 5, 0);
  FIELD_HANDLE (hidden_leader_line_id, 5, 0);
  if (am_symstd_version >= 205)
    {
      FIELD_B (use_border_ltype_for_line_term, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdANSIImpl)
  AEC_BASE (AcmDatumStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdBSIImpl)
  AEC_BASE (AcmDatumStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdBSI2013Impl)
  AEC_BASE (AcmDatumStdBSIImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdISOImpl)
  AEC_BASE (AcmDatumStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdCSNImpl)
  AEC_BASE (AcmDatumStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdCSN2013Impl)
  AEC_BASE (AcmDatumStdCSNImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdDINImpl)
  AEC_BASE (AcmDatumStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdDIN2008Impl)
  AEC_BASE (AcmDatumStdDINImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdGBImpl)
  AEC_BASE (AcmDatumStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdGOSTImpl)
  AEC_BASE (AcmDatumStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdISO2012Impl)
  AEC_BASE (AcmDatumStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumStdJISImpl)
  AEC_BASE (AcmDatumStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDatumTargetImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (balloon, AcmCTargetBalloonImp);
  FIELD_BL (target_type, 0);
  if (_obj->target_type == 0 || _obj->target_type == 2 || _obj->target_type == 6)
    {
      AEC_SUB (target_point, AcmCTargetPointImp);
    }
  else
    {
      if (_obj->target_type == 3)
        {
          AEC_SUB (target_line, AcmCTargetLineImp);
        }
      else
        {
          if (_obj->target_type == 4)
            {
              AEC_SUB (target_circular_area, AcmCTargetCircularAreaImp);
            }
          else
            {
              if (_obj->target_type == 5)
                {
                  AEC_SUB (target_rectangular_area, AcmCTargetRectangularAreaImp);
                }
              else
                {
                  AEC_UNSUPPORTED (AcmDatumTargetImpl, "AcmDatumTargetImpl: unknown target type");
                }
            }
        }
    }
  FIELD_B (is_hidden, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDimBreakPersReactorImpl_ThreePointStruct)
  FIELD_3BD (unknown_0, 0);
  FIELD_3BD (unknown_18, 0);
  FIELD_3BD (unknown_30, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmDimBreakPersReactorImpl)
  FIELD_BS (unknown_0, 0);
  FIELD_BS (unknown_2, 0);
  FIELD_BL (num_breaks, 0);
  AEC_REPEAT (_obj->num_breaks, breaks, Dwg_AcmDimBreakPersReactorImpl_breaks, i1)
      AEC_SUB (breaks[i1].brk, AcmDimBreakPersReactorImpl_ThreePointStruct);
  AEC_END_REPEAT (breaks)
  FIELD_BL (num_points, 0);
  AEC_3BD_VECTOR (points, num_points, 0);
  FIELD_3BD (unknown_18, 0);
  if (_obj->unknown_0 > 0x1b)
    {
      FIELD_BL (num_ids, 0);
      HANDLE_VECTOR (ids, num_ids, 4, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_RCd (has_fcf, 0);
  if (_obj->has_fcf != 0)
    {
      AEC_SUB (fcf, AcmCFCFImp);
    }
  AEC_SUB (extension_lines, AcmSymbolImpl_ExtensionLines);
  FIELD_B (has_sil_leader, 0);
  if (_obj->has_sil_leader != 0)
    {
      AEC_SUB (sil_leader, AcmCLeaderGeneral);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCF)
  AM_SUBCLASS (AcmFCF)
  am_sym_leader = (BITCODE_BL)(1);
  AEC_SUB (impl, AcmFCFImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_HANDLE (gdt_style_id, 5, 0);
  FIELD_BL (num_unknown_a0, 0);
  FIELD_VECTOR (unknown_a0, BL, num_unknown_a0, 0);
  FIELD_BL (num_offered_aux_symbols, 0);
  FIELD_VECTOR (offered_aux_symbols, BL, num_offered_aux_symbols, 0);
  FIELD_B (separate_projected, 0);
  FIELD_B (separate_datum_id, 0);
  FIELD_B (merge_symbol, 0);
  FIELD_B (merge_tolerance, 0);
  FIELD_B (merge_datum, 0);
  FIELD_B (end_padding, 0);
  FIELD_BD (frame_gap, 0);
  if (am_symstd_version >= 192)
    {
      FIELD_BD (surf_ind_leader_arw_scale, 0);
      FIELD_B (surf_ind_leader_arw_scale_by_standard, 0);
      FIELD_BL (surf_ind_leader_arw_type, 0);
      FIELD_B (surf_ind_leader_arw_type_by_standard, 0);
      if (am_symstd_version >= 206)
        {
          FIELD_B (leader_pos, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdANSIImpl)
  AEC_BASE (AcmFCFStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdANSI82Impl)
  AEC_BASE (AcmFCFStdANSIImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdBSIImpl)
  AEC_BASE (AcmFCFStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdBSI2013Impl)
  AEC_BASE (AcmFCFStdBSIImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdISOImpl)
  AEC_BASE (AcmFCFStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdCSNImpl)
  AEC_BASE (AcmFCFStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdCSN2013Impl)
  AEC_BASE (AcmFCFStdCSNImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdDINImpl)
  AEC_BASE (AcmFCFStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdDIN2008Impl)
  AEC_BASE (AcmFCFStdDINImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdISO2004Impl)
  AEC_BASE (AcmFCFStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdGB2008Impl)
  AEC_BASE (AcmFCFStdISO2004Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdGBImpl)
  AEC_BASE (AcmFCFStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdGOSTImpl)
  AEC_BASE (AcmFCFStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdISO2012Impl)
  AEC_BASE (AcmFCFStdISO2004Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdJISImpl)
  AEC_BASE (AcmFCFStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFCFStdJIS98Impl)
  AEC_BASE (AcmFCFStdJISImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmFeatIdImpl)
  AEC_BASE (AcmIdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BS (surf_ind_leader_arw_type, 0);
  FIELD_B (surf_ind_leader_arw_type_by_standard, 0);
  FIELD_BD (surf_ind_leader_arw_scale, 0);
  FIELD_B (surf_ind_leader_arw_scale_by_standard, 0);
  FIELD_HANDLE (far_side_line_type_id, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdANSIImpl)
  AEC_BASE (AcmIdStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdANSI82Impl)
  AEC_BASE (AcmIdStdANSIImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdBSIImpl)
  AEC_BASE (AcmIdStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdBSI2013Impl)
  AEC_BASE (AcmIdStdBSIImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdISOImpl)
  AEC_BASE (AcmIdStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdCSNImpl)
  AEC_BASE (AcmIdStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdCSN2013Impl)
  AEC_BASE (AcmIdStdCSNImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdDINImpl)
  AEC_BASE (AcmIdStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdDIN2008Impl)
  AEC_BASE (AcmIdStdDINImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdDIN2012Impl)
  AEC_BASE (AcmIdStdDIN2008Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdISO2004Impl)
  AEC_BASE (AcmIdStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdGB2008Impl)
  AEC_BASE (AcmIdStdISO2004Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdGBImpl)
  AEC_BASE (AcmIdStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdGOSTImpl)
  AEC_BASE (AcmIdStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdISO2012Impl)
  AEC_BASE (AcmIdStdISO2004Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdJISImpl)
  AEC_BASE (AcmIdStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmIdStdJIS1998Impl)
  AEC_BASE (AcmIdStdJISImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmJointImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (joint, AcmCSubJointImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmJointStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BL (num_unknown_98, 0);
  FIELD_VECTOR (unknown_98, BL, num_unknown_98, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmJointStdGOSTImpl)
  AEC_BASE (AcmJointStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmMarkStampStdImpl_Requirement)
  FIELD_T (unknown_0, 0);
  FIELD_T (unknown_8, 0);
  FIELD_B (unknown_10, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmMarkStampStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BL (num_unknown_98s, 0);
  AEC_REPEAT (_obj->num_unknown_98s, unknown_98s, Dwg_AcmMarkStampStdImpl_unknown_98s, i1)
      AEC_SUB (unknown_98s[i1].unknown_98, AcmMarkStampStdImpl_Requirement);
  AEC_END_REPEAT (unknown_98s)
  FIELD_BL (num_unknown_a0s, 0);
  AEC_REPEAT (_obj->num_unknown_a0s, unknown_a0s, Dwg_AcmMarkStampStdImpl_unknown_a0s, i1)
      AEC_SUB (unknown_a0s[i1].unknown_a0, AcmMarkStampStdImpl_Requirement);
  AEC_END_REPEAT (unknown_a0s)
  FIELD_BL (num_unknown_a8s, 0);
  AEC_REPEAT (_obj->num_unknown_a8s, unknown_a8s, Dwg_AcmMarkStampStdImpl_unknown_a8s, i1)
      AEC_SUB (unknown_a8s[i1].unknown_a8, AcmMarkStampStdImpl_Requirement);
  AEC_END_REPEAT (unknown_a8s)
  FIELD_BL (num_unknown_b0s, 0);
  AEC_REPEAT (_obj->num_unknown_b0s, unknown_b0s, Dwg_AcmMarkStampStdImpl_unknown_b0s, i1)
      AEC_SUB (unknown_b0s[i1].unknown_b0, AcmMarkStampStdImpl_Requirement);
  AEC_END_REPEAT (unknown_b0s)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmMarkStampStdGOSTImpl)
  AEC_BASE (AcmMarkStampStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmPPTemplateMgrImpl)
  FIELD_BL (mgr_version, 0);
  if (_obj->mgr_version < 4)
    {
      FIELD_BL (num_templates, 0);
      HANDLE_VECTOR (templates, num_templates, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmPPViewDataFilerImpl)
  FIELD_BS (filer_version, 0);
  if (_obj->filer_version <= 1)
    {
      FIELD_BS (view_version, 0);
      if (_obj->view_version < 4)
        {
          FIELD_BL (unknown_8, 0);
          FIELD_BL (unknown_c, 0);
          FIELD_BL (view_data, 0);
          FIELD_BL (unknown_14, 0);
          FIELD_BL (unknown_18, 0);
          FIELD_BINARY (guid, 16, 0);
          if (_obj->view_version > 1)
            {
              FIELD_BL (unknown_2c, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmParamPropMgrImpl)
  FIELD_BL (num_properties, 0);
  AEC_REPEAT (_obj->num_properties, properties, Dwg_AcmParamPropMgrImpl_properties, i1)
      FIELD_HANDLE (properties[i1].unknown_0, 5, 0);
      FIELD_T (properties[i1].name, 0);
      FIELD_HANDLE (properties[i1].unknown_10, 5, 0);
  AEC_END_REPEAT (properties)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmPartListImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (part_list, AcmCPartListImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmPartRefImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_HANDLE (data_entry_id, 5, 0);
  FIELD_B (unknown_d0, 0);
  FIELD_HANDLE (unknown_e0, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardImpl_AcmStandardElement)
  AEC_SUB (name, AcmCString);
  FIELD_BS (num_ids, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AcmStandardImpl_AcmStandardElement_ids, i1)
      FIELD_HANDLE (ids[i1].id, 3, 0);
  AEC_END_REPEAT (ids)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardImpl)
  FIELD_BS (class_version, 0);
  FIELD_BD (arw_scale, 0);
  FIELD_CMC (leader_color, 0);
  AEC_SUB (name, AcmCString);
  FIELD_BD (scale, 0);
  AEC_SUB (separator, AcmCString);
  FIELD_CMC (symbol_color, 0);
  FIELD_CMC (text_color, 0);
  FIELD_BD (text_height, 0);
  FIELD_HANDLE (text_style_id, 5, 0);
  FIELD_B (is_metric, 0);
  FIELD_BL (ref_count, 0);
  FIELD_BL (arrow_type, 0);
  FIELD_BS (num_elements, 0);
  AEC_REPEAT (_obj->num_elements, elements, Dwg_AcmStandardImpl_elements, i1)
      AEC_SUB (elements[i1].element, AcmStandardImpl_AcmStandardElement);
  AEC_END_REPEAT (elements)
  FIELD_BL (projection_type, 0);
  FIELD_BL (list_insert_point, 0);
  FIELD_HANDLE (dim_style_id, 5, 0);
  FIELD_BL (dim_style_mode, 0);
  FIELD_HANDLE (arrow_block, 5, 0);
  FIELD_HANDLE (symbol_lt, 5, 0);
  FIELD_BS (symbol_lw, 0);
  FIELD_HANDLE (leader_lt, 5, 0);
  FIELD_BS (leader_lw, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardANSIImpl)
  AEC_BASE (AcmStandardImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardBSIImpl)
  AEC_BASE (AcmStandardImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardISOImpl)
  AEC_BASE (AcmStandardImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardCSNImpl)
  AEC_BASE (AcmStandardISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardDINImpl)
  AEC_BASE (AcmStandardImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardGBImpl)
  AEC_BASE (AcmStandardISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardGOSTImpl)
  AEC_BASE (AcmStandardImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmStandardJISImpl)
  AEC_BASE (AcmStandardImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_B (all_around_allowed, 0);
  FIELD_B (force_tail, 0);
  FIELD_B (fit_circle, 0);
  FIELD_BL (num_lay_symbols, 0);
  FIELD_VECTOR (lay_symbols, BL, num_lay_symbols, 0);
  FIELD_B (majority_allowed, 0);
  FIELD_B (production_multiline, 0);
  FIELD_B (full_list, 0);
  FIELD_BL (num_unknown_b0, 0);
  FIELD_VECTOR (unknown_b0, BL, num_unknown_b0, 0);
  FIELD_BL (num_unknown_b8, 0);
  AEC_T_VECTOR (unknown_b8, num_unknown_b8, 0);
  FIELD_BL (num_unknown_c0, 0);
  AEC_T_VECTOR (unknown_c0, num_unknown_c0, 0);
  FIELD_BL (num_unknown_c8, 0);
  AEC_T_VECTOR (unknown_c8, num_unknown_c8, 0);
  FIELD_BL (num_unknown_d0, 0);
  AEC_T_VECTOR (unknown_d0, num_unknown_d0, 0);
  FIELD_BL (num_unknown_d8, 0);
  AEC_T_VECTOR (unknown_d8, num_unknown_d8, 0);
  FIELD_BL (num_unknown_e0, 0);
  AEC_T_VECTOR (unknown_e0, num_unknown_e0, 0);
  FIELD_BL (num_unknown_e8, 0);
  AEC_T_VECTOR (unknown_e8, num_unknown_e8, 0);
  FIELD_BL (num_unknown_f0, 0);
  AEC_T_VECTOR (unknown_f0, num_unknown_f0, 0);
  FIELD_BL (num_unknown_f8, 0);
  AEC_T_VECTOR (unknown_f8, num_unknown_f8, 0);
  FIELD_BL (num_unknown_100, 0);
  AEC_T_VECTOR (unknown_100, num_unknown_100, 0);
  if (am_symstd_version >= 194)
    {
      FIELD_BD (surf_ind_leader_arw_scale, 0);
      FIELD_B (surf_ind_leader_arw_scale_by_standard, 0);
      FIELD_BL (surf_ind_leader_arw_type, 0);
      FIELD_B (surf_ind_leader_arw_type_by_standard, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdANSIImpl)
  AEC_BASE (AcmSurfTextStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdBSIImpl)
  AEC_BASE (AcmSurfTextStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdBSI2002Impl)
  AEC_BASE (AcmSurfTextStdBSIImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdISOImpl)
  AEC_BASE (AcmSurfTextStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdCSNImpl)
  AEC_BASE (AcmSurfTextStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdDINImpl)
  AEC_BASE (AcmSurfTextStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdDIN2002Impl)
  AEC_BASE (AcmSurfTextStdDINImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdISO2002Impl)
  AEC_BASE (AcmSurfTextStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdGB2006Impl)
  AEC_BASE (AcmSurfTextStdISO2002Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdGBImpl)
  AEC_BASE (AcmSurfTextStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdGOSTImpl)
  AEC_BASE (AcmSurfTextStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdGOST2002Impl)
  AEC_BASE (AcmSurfTextStdGOSTImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdJISImpl)
  AEC_BASE (AcmSurfTextStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfTextStdJIS2003Impl)
  AEC_BASE (AcmSurfTextStdJISImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmSurfaceTextureImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (surface_texture, AcmCSurfTextImp);
  AEC_SUB (extension_lines, AcmSymbolImpl_ExtensionLines);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (taper, AcmCTaperImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BL (num_offered_symbols, 0);
  FIELD_VECTOR (offered_symbols, BL, num_offered_symbols, 0);
  FIELD_BS (dimension_type, 0);
  FIELD_BS (ratio_format, 0);
  FIELD_T (unknown_a8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdANSIImpl)
  AEC_BASE (AcmTaperStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdISOImpl)
  AEC_BASE (AcmTaperStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdBSIImpl)
  AEC_BASE (AcmTaperStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdCSNImpl)
  AEC_BASE (AcmTaperStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdDINImpl)
  AEC_BASE (AcmTaperStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdGBImpl)
  AEC_BASE (AcmTaperStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdGOSTImpl)
  AEC_BASE (AcmTaperStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmTaperStdJISImpl)
  AEC_BASE (AcmTaperStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_RCd (orientation, 0);
  FIELD_RCd (text_align, 0);
  FIELD_RCd (num_sub_weldings, 0);
  AEC_REPEAT (_obj->num_sub_weldings, sub_weldings, Dwg_AcmWeldingImpl_sub_weldings, i1)
      AEC_SUB (sub_weldings[i1].sub_welding, AcmCSubWeldingImp);
  AEC_END_REPEAT (sub_weldings)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_B (allowed_ident_line, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_HANDLE (ident_ltype_id, 5, 0);
  FIELD_BD (ident_line_gap, 0);
  FIELD_BD (symbol_gap, 0);
  FIELD_B (allowed_closed_tail, 0);
  FIELD_BL (num_unknown_d0, 0);
  FIELD_VECTOR (unknown_d0, BL, num_unknown_d0, 0);
  FIELD_B (allowed_iso_symbols, 0);
  if (am_symstd_version >= 205)
    {
      FIELD_BD (scale_factor, 0);
      FIELD_BD (process_gap, 0);
      if (am_symstd_version >= 208)
        {
          FIELD_HANDLE (gdt_style_id, 5, 0);
        }
      if (am_symstd_version >= 209)
        {
          FIELD_T (dist_palette_pos, 0);
          FIELD_T (secondary_dist_palette_pos, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdANSIImpl)
  AEC_BASE (AcmWeldingStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdISOImpl)
  AEC_BASE (AcmWeldingStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdBSIImpl)
  AEC_BASE (AcmWeldingStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdCSNImpl)
  AEC_BASE (AcmWeldingStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdISO2013Impl)
  AEC_BASE (AcmWeldingStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdDIN2014Impl)
  AEC_BASE (AcmWeldingStdISO2013Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdDINImpl)
  AEC_BASE (AcmWeldingStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdGBImpl)
  AEC_BASE (AcmWeldingStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdGOSTImpl)
  AEC_BASE (AcmWeldingStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdISO2019Impl)
  AEC_BASE (AcmWeldingStdISO2013Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdJISImpl)
  AEC_BASE (AcmWeldingStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AcmWeldingStdJIS2016Impl)
  AEC_BASE (AcmWeldingStdJISImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAcmWblockBomEntityImpl)
  FIELD_BL (id, 0);
  if (am_schema > 39)
    {
      FIELD_BL (id_high, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  AEC_SUB (label_pattern, AcmCString);
  FIELD_BS (label_position, 0);
  FIELD_HANDLE (text_style_id, 5, 0);
  FIELD_BD (margin, 0);
  FIELD_B (text_style_by_standard, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdANSIImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdBSIImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdCSNImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdDINImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdGBImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdISOImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnViewStdJISImpl)
  AEC_BASE (AmdtAnViewStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCAnnotationLabelImp)
  FIELD_T (var_48, 0);
  FIELD_3BD (unknown_70, 0);
  AEC_SUB (structure_view_2d, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtAnnotationLabelImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (label, AmdtCAnnotationLabelImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCEdgeImp)
  FIELD_3BD (origin, 0);
  FIELD_T (variable_33, 0);
  FIELD_T (variable_34, 0);
  FIELD_T (variable_35, 0);
  FIELD_B (is_majority, 0);
  FIELD_BS (num_unknown_58, 0);
  AEC_REPEAT (_obj->num_unknown_58, unknown_58, Dwg_AmdtCEdgeImp_unknown_58, i1)
      FIELD_HANDLE (unknown_58[i1].id_58, 4, 0);
  AEC_END_REPEAT (unknown_58)
  FIELD_BS (num_corr_symbols, 0);
  AEC_REPEAT (_obj->num_corr_symbols, corr_symbols, Dwg_AmdtCEdgeImp_corr_symbols, i1)
      FIELD_HANDLE (corr_symbols[i1].id_60, 4, 0);
  AEC_END_REPEAT (corr_symbols)
  FIELD_B (is_all_around, 0);
  FIELD_B (new_symbol_rev, 0);
  FIELD_B (is_std_num, 0);
  if (am_sym_version > 172)
    {
      FIELD_B (is_undefined_size, 0);
      FIELD_B (is_defined_direct, 0);
      FIELD_T (undefined_direction, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbMText_Embedded)
  AEC_SUB (entity, OdDbEntity_Embedded);
  FIELD_3BD (ins_pt, 10);
  FIELD_3BD (extrusion, 210);
  FIELD_3BD (x_axis_dir, 11);
  FIELD_BD (rect_width, 41);
  if ((dat->from_version >= R_2007))
    {
      FIELD_BD (rect_height, 46);
    }
  FIELD_BD (text_height, 40);
  FIELD_BS (attachment, 71);
  FIELD_BS (flow_dir, 72);
  FIELD_BD (extents_height, 0);
  FIELD_BD (extents_width, 0);
  FIELD_T (text, 1);
  FIELD_HANDLE (style, 5, 7);
  FIELD_BS (linespace_style, 73);
  FIELD_BD (linespace_factor, 44);
  FIELD_B (unknown_b0, 0);
  if ((dat->from_version >= R_2004))
    {
      FIELD_BL (bg_fill_flag, 90);
      if ((_obj->bg_fill_flag & 1) != 0 || ((dat->from_version >= R_2018) && (_obj->bg_fill_flag & 0x10) != 0))
        {
          FIELD_BD (bg_fill_scale, 45);
          FIELD_CMC (bg_fill_color, 63);
          FIELD_BL (bg_fill_trans, 441);
        }
    }
  if ((dat->from_version >= R_2018))
    {
      FIELD_B (is_not_annotative, 0);
      if (_obj->is_not_annotative)
        {
          FIELD_BS (class_version, 0);
          FIELD_B (default_flag, 70);
          FIELD_HANDLE (appid, 5, 0);
          FIELD_BL (ignore_attachment, 0);
          FIELD_3BD (embedded_x_axis_dir, 11);
          FIELD_3BD (embedded_ins_pt, 10);
          FIELD_BD (embedded_rect_width, 40);
          FIELD_BD (embedded_rect_height, 41);
          FIELD_BD (embedded_extents_width, 42);
          FIELD_BD (embedded_extents_height, 43);
          FIELD_BS (column_type, 71);
          if (_obj->column_type != 0)
            {
              FIELD_BL (num_column_heights, 72);
              FIELD_BD (column_width, 44);
              FIELD_BD (gutter, 45);
              FIELD_B (auto_height, 73);
              FIELD_B (flow_reversed, 74);
              if (!_obj->auto_height && _obj->column_type == 2)
                {
                  AEC_REPEAT (_obj->num_column_heights & 0xffff, column_heights, Dwg_OdDbMText_Embedded_column_heights, i1)
                      FIELD_BD (column_heights[i1].column_height, 46);
                  AEC_END_REPEAT (column_heights)
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCNoteImp)
  FIELD_3BD (origin, 0);
  AEC_SUB (note_text, OdDbMText_Embedded);
  FIELD_BL (attach_point, 0);
  FIELD_BL (num_template_type, 0);
  FIELD_VECTOR (template_type, BL, num_template_type, 0);
  FIELD_BL (unknown_78, 0);
  FIELD_B (unknown_7c, 0);
  FIELD_B (is_template_driven, 0);
  FIELD_HANDLE (note_template, 4, 0);
  AEC_SUB (comp_def, DbRef);
  FIELD_BL (text_align, 0);
  FIELD_BD (unknown_b0, 0);
  AEC_SUB (structure_view_2d, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BD (center_mark_gap, 0);
  FIELD_BD (center_mark_size, 0);
  FIELD_BD (fixed_factor, 0);
  FIELD_BS (overshoot_type, 0);
  FIELD_B (parametric, 0);
  FIELD_BD (proportional_factor, 0);
  FIELD_B (is_special_center_mark, 0);
  FIELD_B (scale_with_view, 0);
  FIELD_B (overshoot_scale_not, 0);
  if (am_symstd_version >= 184)
    {
      FIELD_B (use_fixed_for_small_obj, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdANSIImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdBSIImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdCSNImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdDINImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdGBImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdISOImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtCenterLineStdJISImpl)
  AEC_BASE (AmdtCenterLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (OdDbCircle_Embedded)
  AEC_SUB (entity, OdDbEntity_Embedded);
  FIELD_3BD (center, 10);
  FIELD_BD (radius, 40);
  FIELD_B (thickness_is_0, 0);
  if (!_obj->thickness_is_0)
    {
      FIELD_BD (thickness, 39);
    }
  FIELD_B (extrusion_is_z, 0);
  if (!_obj->extrusion_is_z)
    {
      FIELD_3BD (extrusion, 210);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymCImp)
  FIELD_3BD (unknown_38, 0);
  FIELD_BD (radius, 0);
  FIELD_3BD (unknown_58, 0);
  FIELD_BD (var_38, 0);
  FIELD_BD (correction_scale_factor, 0);
  FIELD_BD (base_view_scale, 0);
  FIELD_T (var_36, 0);
  FIELD_T (var_37, 0);
  FIELD_B (var_39, 0);
  FIELD_B (var_3a, 0);
  FIELD_B (var_3b, 0);
  FIELD_HANDLE (label_ent_id, 4, 0);
  FIELD_HANDLE (base_view_id, 4, 0);
  FIELD_HANDLE (detail_view_id, 4, 0);
  FIELD_BS (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AmdtDetailSymCImp_points, i1)
      FIELD_3BD (points[i1].point, 0);
  AEC_END_REPEAT (points)
  FIELD_T (source_class, 0);
  // no source geometry without its class
  AEC_STR_FLAG (has_source_class, source_class);
  if (_obj->has_source_class)
    {
      AEC_STREQ_FLAG (source_class_is_AcDbCircle, source_class, "AcDbCircle");
      if (_obj->source_class_is_AcDbCircle)
        {
          AEC_SUB (source_circle, OdDbCircle_Embedded);
        }
      else
        {
          AEC_STREQ_FLAG (source_class_is_AcDbEllipse, source_class, "AcDbEllipse");
          if (_obj->source_class_is_AcDbEllipse)
            {
              AEC_SUB (source_ellipse, OdDbEllipse_Embedded);
            }
          else
            {
              AEC_UNSUPPORTED (AmdtDetailSymCImp, "AmdtDetailSymCImp: embedded entity of another class");
            }
        }
    }
  FIELD_HANDLE (copy_label_ent_id, 4, 0);
  FIELD_B (is_spec_by_abs_scale, 0);
  FIELD_BS (detail_space, 0);
  FIELD_B (unknown_b4, 0);
  FIELD_B (unknown_b5, 0);
  if (am_sym_version > 199)
    {
      FIELD_HANDLE (detail_view_style, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (detail, AmdtDetailSymCImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymLabelImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_BS (label_version, 0);
  FIELD_3BD (unknown_d0, 0);
  FIELD_3BD (unknown_e8, 0);
  FIELD_HANDLE (symbol_ent_id, 4, 0);
  FIELD_BL (label_above, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdLegacyImp)
  FIELD_B (show_border, 0);
  FIELD_B (show_connection_line, 0);
  FIELD_B (show_annot_leader, 0);
  FIELD_B (label_above, 0);
  FIELD_HANDLE (boundary_line_id, 5, 0);
  FIELD_HANDLE (text_style_id, 5, 0);
  FIELD_T (label_pattern, 0);
  FIELD_BS (num_allowed_scales, 0);
  AEC_REPEAT (_obj->num_allowed_scales, allowed_scales, Dwg_AmdtDetailSymStdLegacyImp_allowed_scales, i1)
      FIELD_BD (allowed_scales[i1].scale, 0);
  AEC_END_REPEAT (allowed_scales)
  FIELD_B (text_style_by_standard, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  if (am_symstd_version < 200)
    {
      AEC_SUB (legacy, AmdtDetailSymStdLegacyImp);
    }
  else
    {
      FIELD_HANDLE (detail_view_style_id, 5, 0);
      FIELD_BL (by_standard_flags, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdANSIImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdBSIImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdCSNImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdCustomImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdDINImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdGBImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdGOSTImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdISOImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtDetailSymStdJISImpl)
  AEC_BASE (AmdtDetailSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (edge, AmdtCEdgeImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSymbolLibObjectImpl)
  FIELD_BS (class_version, 0);
  am_sym_version = (BITCODE_BL)(_obj->class_version);
  AEC_SUB (std_name, AcmCString);
  AEC_SUB (sym_std_class_name, AcmCString);
  AEC_SUB (entry_name, AcmCString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeLibObjectImpl)
  AEC_BASE (AmdtSymbolLibObjectImpl);
  AEC_SUB (symbol, AmdtCEdgeImp);
  FIELD_B (is_default, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSymbolLibraryImpl)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSymbolLibrary)
  AEC_BASE (OdDbDictionary);
  AM_SUBCLASS (AmdtSymbolLibrary)
  AEC_SUB (impl, AmdtSymbolLibraryImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeLibrary)
  AEC_BASE (AmdtSymbolLibrary);
  AM_SUBCLASS (AmdtEdgeLibrary)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_B (majority_allowed, 0);
  FIELD_B (full_list, 0);
  FIELD_B (all_around_allowed, 0);
  FIELD_B (std_num_allowed, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdISOImpl)
  AEC_BASE (AmdtEdgeStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdISO13715Impl)
  AEC_BASE (AmdtEdgeStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdDIN13715Impl)
  AEC_BASE (AmdtEdgeStdISO13715Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdDINImpl)
  AEC_BASE (AmdtEdgeStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdGBImpl)
  AEC_BASE (AmdtEdgeStdISO13715Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdGOST13715Impl)
  AEC_BASE (AmdtEdgeStdISO13715Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdGOSTImpl)
  AEC_BASE (AmdtEdgeStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtEdgeStdJISImpl)
  AEC_BASE (AmdtEdgeStdISO13715Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtFCFLibObjectImpl)
  AEC_BASE (AmdtSymbolLibObjectImpl);
  AEC_SUB (symbol, AcmCFCFImp);
  FIELD_B (is_default, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtFCFLibrary)
  AEC_BASE (AmdtSymbolLibrary);
  AM_SUBCLASS (AmdtFCFLibrary)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtFormulaUpdateDispatcherImpl_Group)
  FIELD_BL (num_ids, 0);
  AEC_REPEAT (_obj->num_ids, ids, Dwg_AmdtFormulaUpdateDispatcherImpl_Group_ids, i1)
      FIELD_HANDLE (ids[i1].id, 4, 0);
  AEC_END_REPEAT (ids)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtFormulaUpdateDispatcherImpl)
  AEC_BASE (AcMeObjectImpl);
  FIELD_BS (unknown_38, 0);
  FIELD_BL (num_groups, 0);
  if (_obj->num_groups != 0)
    {
      FIELD_HANDLE (unknown_40, 4, 0);
      AEC_SUB (group, AmdtFormulaUpdateDispatcherImpl_Group);
      AEC_REPEAT (_obj->num_groups - 1, groups, Dwg_AmdtFormulaUpdateDispatcherImpl_groups, i1)
          FIELD_HANDLE (groups[i1].separator, 4, 0);
          AEC_SUB (groups[i1].group, AmdtFormulaUpdateDispatcherImpl_Group);
      AEC_END_REPEAT (groups)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtInternalReactor)
  AM_SUBCLASS (AmdtInternalReactor)
  FIELD_T (class_name, 0);
  AEC_STREQ_FLAG (class_name_is_AmdtReactor, class_name, "AmdtReactor");
  if (_obj->class_name_is_AmdtReactor)
    {
      AEC_SUB (reactor, AmdtReactor);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfReactor, class_name, "AcRfReactor");
  if (_obj->class_name_is_AcRfReactor)
    {
      AEC_SUB (rf_reactor, AcRfReactor);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfFilterReactor, class_name, "AcRfFilterReactor");
  if (_obj->class_name_is_AcRfFilterReactor)
    {
      AEC_SUB (filter_reactor, AcRfFilterReactor);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfInsReactor, class_name, "AcRfInsReactor");
  if (_obj->class_name_is_AcRfInsReactor)
    {
      AEC_SUB (ins_reactor, AcRfInsReactor);
    }
  AEC_STREQ_FLAG (class_name_is_AcRfVportReactor, class_name, "AcRfVportReactor");
  if (_obj->class_name_is_AcRfVportReactor)
    {
      AEC_SUB (ins_reactor, AcRfInsReactor);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterImpl)
  FIELD_BS (class_version, 0);
  FIELD_B (is_on, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterBalloonedOnlyImpl)
  AEC_BASE (AmdtItemFilterImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterCustomImpl)
  AEC_BASE (AmdtItemFilterImpl);
  AEC_SUB (unknown_20, AcmCString);
  FIELD_BL (oper, 0);
  AEC_SUB (unknown_40, AcmCString);
  FIELD_BL (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterPartsImpl)
  AEC_BASE (AmdtItemFilterImpl);
  FIELD_BL (num_parts, 0);
  HANDLE_VECTOR (parts, num_parts, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterRangeImpl)
  AEC_BASE (AmdtItemFilterImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterSheetImpl)
  AEC_BASE (AmdtItemFilterPartsImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterStdPartsImpl)
  AEC_BASE (AmdtItemFilterCustomImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtItemFilterViewImpl)
  AEC_BASE (AmdtItemFilterPartsImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtJointLibObjectImpl)
  AEC_BASE (AmdtSymbolLibObjectImpl);
  AEC_SUB (symbol, AcmCSubJointImp);
  FIELD_B (is_default, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtJointLibrary)
  AEC_BASE (AmdtSymbolLibrary);
  AM_SUBCLASS (AmdtJointLibrary)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmiAttributeImpl)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNamedAttributeImpl)
  AEC_BASE (AmiAttributeImpl);
  AEC_SUB (name, AcMeDBString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_BS (num_sub_notes, 0);
  AEC_REPEAT (_obj->num_sub_notes, sub_notes, Dwg_AmdtNoteImpl_sub_notes, i1)
      AEC_SUB (sub_notes[i1].sub_note, AmdtCNoteImp);
  AEC_END_REPEAT (sub_notes)
  FIELD_B (flip, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteTemplateType)
  FIELD_BL (num_feat_types, 0);
  FIELD_VECTOR (feat_types, BL, num_feat_types, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdImpl_NoteGroup)
  AEC_SUB (name, AcmCString);
  AEC_SUB (value, AcmCString);
  FIELD_B (unknown_30, 0);
  FIELD_BL (num_unknown_38, 0);
  HANDLE_VECTOR (unknown_38, num_unknown_38, 5, 0);
  FIELD_BL (num_unknown_40, 0);
  HANDLE_VECTOR (unknown_40, num_unknown_40, 4, 0);
  FIELD_HANDLE (unknown_48, 3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdImpl_NoteCategory)
  AEC_SUB (type, AmdtNoteTemplateType);
  FIELD_BL (num_groups, 0);
  AEC_REPEAT (_obj->num_groups, groups, Dwg_AmdtNoteStdImpl_NoteCategory_groups, i1)
      AEC_SUB (groups[i1].group, AmdtNoteStdImpl_NoteGroup);
  AEC_END_REPEAT (groups)
  FIELD_BL (num_unknown_10, 0);
  HANDLE_VECTOR (unknown_10, num_unknown_10, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BL (num_categories, 0);
  AEC_REPEAT (_obj->num_categories, categories, Dwg_AmdtNoteStdImpl_categories, i1)
      AEC_SUB (categories[i1].category, AmdtNoteStdImpl_NoteCategory);
  AEC_END_REPEAT (categories)
  FIELD_B (unknown_a0, 0);
  FIELD_BS (unknown_b0, 0);
  FIELD_BS (most_recent_attach_point, 0);
  FIELD_B (landing, 0);
  FIELD_BS (leader_attach_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdANSIImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdBSIImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdCSNImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdDINImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdGBImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdGOSTImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdISOImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteStdJISImpl)
  AEC_BASE (AmdtNoteStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtNoteTemplateDBImpl)
  FIELD_BS (class_version, 0);
  FIELD_BL (num_unknown_8, 0);
  HANDLE_VECTOR (unknown_8, num_unknown_8, 4, 0);
  FIELD_RCd (has_name, 0);
  if (_obj->has_name != 0)
    {
      FIELD_T (name, 0);
    }
  FIELD_RCd (has_value, 0);
  if (_obj->has_value != 0)
    {
      FIELD_T (value, 0);
    }
  FIELD_B (is_default, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtPartListGroupItemImpl)
  FIELD_BS (class_version, 0);
  FIELD_BL (num_rows, 0);
  HANDLE_VECTOR (rows, num_rows, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymCImp)
  FIELD_RCd (line_visibility, 0);
  FIELD_3BD (origin, 0);
  FIELD_3BD (section_side, 0);
  FIELD_T (variable_3c, 0);
  AEC_SUB (section_ent, DbRef);
  FIELD_HANDLE (base_view, 4, 0);
  FIELD_HANDLE (section_view, 4, 0);
  FIELD_B (show_annot, 0);
  FIELD_B (show_arrows, 0);
  FIELD_B (show_plane_names, 0);
  FIELD_BS (num_segments, 0);
  AEC_REPEAT (_obj->num_segments, segment_points, Dwg_AmdtSectionSymCImp_segment_points, i1)
      FIELD_3BD (segment_points[i1].segment_point, 0);
  AEC_END_REPEAT (segment_points)
  FIELD_BS (num_segment_flags, 0);
  AEC_REPEAT (_obj->num_segments, segment_flags, Dwg_AmdtSectionSymCImp_segment_flags, i1)
      FIELD_B (segment_flags[i1].segment_flag, 0);
  AEC_END_REPEAT (segment_flags)
  FIELD_BS (num_segment_names, 0);
  AEC_REPEAT (_obj->num_segments, segment_names, Dwg_AmdtSectionSymCImp_segment_names, i1)
      FIELD_T (segment_names[i1].segment_name, 0);
  AEC_END_REPEAT (segment_names)
  FIELD_BS (num_segment_annot_offsets, 0);
  AEC_REPEAT (_obj->num_segments, segment_annot_offsets, Dwg_AmdtSectionSymCImp_segment_annot_offsets, i1)
      FIELD_3BD (segment_annot_offsets[i1].segment_annot_offset, 0);
  AEC_END_REPEAT (segment_annot_offsets)
  FIELD_BS (num_segment_unknown_40, 0);
  AEC_REPEAT (_obj->num_segments, segments_unknown_40, Dwg_AmdtSectionSymCImp_segments_unknown_40, i1)
      FIELD_3BD (segments_unknown_40[i1].segment_unknown_40, 0);
  AEC_END_REPEAT (segments_unknown_40)
  FIELD_BS (num_segment_types, 0);
  AEC_REPEAT (_obj->num_segments, segment_types, Dwg_AmdtSectionSymCImp_segment_types, i1)
      FIELD_RCd (segment_types[i1].segment_type, 0);
  AEC_END_REPEAT (segment_types)
  FIELD_BD (arrow_line_length, 0);
  FIELD_BD (arrow_line_offset, 0);
  FIELD_B (is_half, 0);
  FIELD_BS (num_segment_unknown_5c, 0);
  AEC_REPEAT (_obj->num_segments, segments_unknown_5c, Dwg_AmdtSectionSymCImp_segments_unknown_5c, i1)
      FIELD_B (segments_unknown_5c[i1].segment_unknown_5c, 0);
  AEC_END_REPEAT (segments_unknown_5c)
  if (am_sym_version > 199)
    {
      FIELD_HANDLE (section_view_style, 5, 0);
      FIELD_B (arrow_to_line, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymImpl)
  AEC_BASE (AcmSymbolImpl);
  AEC_SUB (section, AmdtSectionSymCImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymLabelImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_BS (class_version, 0);
  FIELD_3BD (annot_offset, 0);
  FIELD_3BD (origin, 0);
  AEC_SUB (section_sym, DbRef);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdLegacyImp)
  FIELD_RCd (unknown_0, 0);
  FIELD_B (show_view_label, 0);
  FIELD_B (show_arrowheads, 0);
  FIELD_B (unknown_6, 0);
  FIELD_HANDLE (plane_line_type_id, 5, 0);
  FIELD_HANDLE (text_style_id, 5, 0);
  FIELD_T (label_pattern, 0);
  FIELD_BD (end_line_length, 0);
  FIELD_B (show_all_plane_lines, 0);
  FIELD_BS (plane_line_weight, 0);
  FIELD_CMC (bend_line_color, 0);
  FIELD_B (unknown_50, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_B (unknown_70, 0);
  FIELD_BS (unknown_72, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  if (am_symstd_version < 200)
    {
      AEC_SUB (legacy, AmdtSectionSymStdLegacyImp);
    }
  else
    {
      FIELD_HANDLE (section_view_style_id, 5, 0);
      FIELD_BL (by_standard_flags, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdANSIImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdISOImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdISO2001Impl)
  AEC_BASE (AmdtSectionSymStdISOImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdBSI2001Impl)
  AEC_BASE (AmdtSectionSymStdISO2001Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdBSIImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdCSN2002Impl)
  AEC_BASE (AmdtSectionSymStdISO2001Impl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdCSNImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdCustomImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdDINImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdGBImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdGB1998Impl)
  AEC_BASE (AmdtSectionSymStdGBImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdGOSTImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSectionSymStdJISImpl)
  AEC_BASE (AmdtSectionSymStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSurfProcessImpl_StringAndInt16)
  FIELD_T (text, 0);
  FIELD_BS (value, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSurfProcessImpl)
  FIELD_BL (class_version, 0);
  FIELD_BL (num_processes, 0);
  AEC_REPEAT (_obj->num_processes, processes, Dwg_AmdtSurfProcessImpl_processes, i1)
      AEC_SUB (processes[i1].process, AmdtSurfProcessImpl_StringAndInt16);
  AEC_END_REPEAT (processes)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSurfTextLibObjectImpl)
  AEC_BASE (AmdtSymbolLibObjectImpl);
  AEC_SUB (symbol, AcmCSurfTextImp);
  FIELD_B (is_default, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSurfTextLibrary)
  AEC_BASE (AmdtSymbolLibrary);
  AM_SUBCLASS (AmdtSurfTextLibrary)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtSystemAttributeImpl)
  AEC_BASE (AmdtNamedAttributeImpl);
  FIELD_BS (num_chars, 0);
  FIELD_RC (num_pairs, 0);
  AEC_REPEAT (_obj->num_pairs, pairs, Dwg_AmdtSystemAttributeImpl_pairs, i1)
      FIELD_RC (pairs[i1].first, 0);
      FIELD_RC (pairs[i1].second, 0);
  AEC_END_REPEAT (pairs)
  if (_obj->num_chars < 0x8000)
    {
      AEC_REPEAT (_obj->num_chars, chars, Dwg_AmdtSystemAttributeImpl_chars, i1)
          FIELD_RC (chars[i1].low, 0);
          FIELD_RC (chars[i1].high, 0);
      AEC_END_REPEAT (chars)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdImpl)
  AEC_BASE (AcmSymbolStdImpl);
  FIELD_BD (thickness, 0);
  FIELD_B (unknown_a0, 0);
  FIELD_B (is_vanish_enabled, 0);
  FIELD_HANDLE (line_type_id, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdANSIImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdBSIImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdCSNImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdDINImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdGBImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdISOImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtThreadLineStdJISImpl)
  AEC_BASE (AmdtThreadLineStdImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtWeldingLibObjectImpl)
  AEC_BASE (AmdtSymbolLibObjectImpl);
  AEC_SUB (symbol, AcmCSubWeldingImp);
  FIELD_B (is_default, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmdtWeldingLibrary)
  AEC_BASE (AmdtSymbolLibrary);
  AM_SUBCLASS (AmdtWeldingLibrary)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgBhBgSubEntSeg)
  FIELD_BD (end_segment_param, 0);
  FIELD_T (esk, 0);
  FIELD_BL (applied_action, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgBhBgSubEnt)
  AM_SUBCLASS (AmgBhBgSubEnt)
  FIELD_BL (idx, 0);
  FIELD_BL (num_segments, 0);
  AEC_REPEAT (_obj->num_segments, segments, Dwg_AmgBhBgSubEnt_segments, i1)
      AEC_SUB (segments[i1].segment, AmgBhBgSubEntSeg);
  AEC_END_REPEAT (segments)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgBhBgEntityImpl)
  FIELD_BS (chunk_size, 0);
  FIELD_BINARY (chunk, _obj->chunk_size, 0);
  FIELD_BL (num_subents, 0);
  AEC_REPEAT (_obj->num_subents, subents, Dwg_AmgBhBgEntityImpl_subents, i1)
      AEC_SUB (subents[i1].subent, AmgBhBgSubEnt);
  AEC_END_REPEAT (subents)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgBhBgEntity)
  AM_SUBCLASS (AmgBhBgEntity)
  FIELD_BL (major_version, 0);
  FIELD_BL (minor_version, 0);
  AEC_SUB (bg_entity, AmgBhBgEntityImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgBhHardwareImpl)
  FIELD_BL (major_version, 0);
  FIELD_BL (minor_version, 0);
  FIELD_BS (chunk_size, 0);
  FIELD_BINARY (chunk, _obj->chunk_size, 0);
  FIELD_BL (hide_inside, 0);
  FIELD_BL (default_hide_contour, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgBhHardware)
  AEC_BASE (AmgBhBgEntity);
  AM_SUBCLASS (AmgBhHardware)
  AEC_SUB (hardware, AmgBhHardwareImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgCalcSymbolImpl)
  AEC_BASE (AcmSymbolImpl);
  FIELD_BS (unknown_d0, 0);
  FIELD_B (unknown_d2, 0);
  FIELD_T (unknown_d8, 0);
  FIELD_BL (unknown_e0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgCamSymBaseImpl)
  AEC_BASE (AmgCalcSymbolImpl);
  FIELD_BS (unknown_e4, 0);
  AEC_SUB (curve, AcMgCamSymCurveImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDwgTranslateString)
  FIELD_T (unknown_8, 0);
  FIELD_T (unknown_10, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgCamSymDiagramImpl)
  AEC_BASE (AmgCamSymBaseImpl);
  FIELD_BS (unknown_148, 0);
  FIELD_BS (num_strings, 0);
  if (_obj->num_strings < 0x8000)
    {
      AEC_REPEAT (_obj->num_strings, strings, Dwg_AmgCamSymDiagramImpl_strings, i1)
          AEC_SUB (strings[i1].string, GeDwgTranslateString);
      AEC_END_REPEAT (strings)
    }
  AEC_SUB (diag_data, AcMgCamSymDiagDataImpl);
  FIELD_BS (cam_type, 0);
  if (_obj->cam_type == 1)
    {
      AEC_SUB (line_cam_data, AcMgCamSymLineCamDataImpl);
    }
  else
    {
      if (_obj->cam_type == 2)
        {
          AEC_SUB (circ_cam_data, AcMgCamSymCircCamDataImpl);
        }
      else
        {
          if (_obj->cam_type == 3)
            {
              AEC_SUB (cylin_cam_data, AcMgCamSymCylinCamDataImpl);
            }
          else
            {
              if (_obj->cam_type == 4)
                {
                  AEC_SUB (cone_cam_data, AcMgCamSymConeCamDataImpl);
                }
              else
                {
                  if (_obj->cam_type == 5)
                    {
                      AEC_SUB (cylin_exp_shape_cam_data, AcMgCamSymCylinCamExpShapeDataImpl);
                    }
                  else
                    {
                      AEC_UNSUPPORTED (AmgCamSymDiagramImpl, "AcMgCamSymCamDataImpl: unknown type");
                    }
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgCamSymFlatCamImpl)
  AEC_BASE (AmgCamSymBaseImpl);
  FIELD_BS (unknown_150, 0);
  FIELD_BS (cam_type, 0);
  if (_obj->cam_type == 1)
    {
      AEC_SUB (line_cam_data, AcMgCamSymLineCamDataImpl);
    }
  else
    {
      if (_obj->cam_type == 2)
        {
          AEC_SUB (circ_cam_data, AcMgCamSymCircCamDataImpl);
        }
      else
        {
          if (_obj->cam_type == 3)
            {
              AEC_SUB (cylin_cam_data, AcMgCamSymCylinCamDataImpl);
            }
          else
            {
              if (_obj->cam_type == 4)
                {
                  AEC_SUB (cone_cam_data, AcMgCamSymConeCamDataImpl);
                }
              else
                {
                  if (_obj->cam_type == 5)
                    {
                      AEC_SUB (cylin_exp_shape_cam_data, AcMgCamSymCylinCamExpShapeDataImpl);
                    }
                  else
                    {
                      AEC_UNSUPPORTED (AmgCamSymFlatCamImpl, "AcMgCamSymCamDataImpl: unknown type");
                    }
                }
            }
        }
    }
  FIELD_BS (fol_type, 0);
  if (_obj->fol_type == 1)
    {
      AEC_SUB (trans_fol_data, AcMgCamSymTransFolDataImpl);
    }
  else
    {
      if (_obj->fol_type == 2)
        {
          AEC_SUB (swing_fol_data, AcMgCamSymSwingFolDataImpl);
        }
      else
        {
          AEC_UNSUPPORTED (AmgCamSymFlatCamImpl, "AcMgCamSymFolDataImpl: unknown type");
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgCamSymFollowerImpl)
  AEC_BASE (AmgCamSymBaseImpl);
  FIELD_BS (follower_version, 0);
  if (_obj->follower_version != 0xa0)
    {
      AEC_UNSUPPORTED (AmgCamSymFollowerImpl, "AmgCamSymFollowerImpl: unknown version");
    }
  FIELD_BS (fol_type, 0);
  if (_obj->fol_type == 1)
    {
      AEC_SUB (trans_fol_data, AcMgCamSymTransFolDataImpl);
    }
  else
    {
      if (_obj->fol_type == 2)
        {
          AEC_SUB (swing_fol_data, AcMgCamSymSwingFolDataImpl);
        }
      else
        {
          AEC_UNSUPPORTED (AmgCamSymFollowerImpl, "AcMgCamSymFolDataImpl: unknown type");
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgCamSymTableImpl)
  AEC_BASE (AmgCamSymBaseImpl);
  FIELD_BS (unknown_148, 0);
  AEC_SUB (results, AcMgCamSymResultsDataImpl);
  FIELD_BS (num_strings, 0);
  if (_obj->num_strings < 0x8000)
    {
      AEC_REPEAT (_obj->num_strings, strings, Dwg_AmgCamSymTableImpl_strings, i1)
          AEC_SUB (strings[i1].string, GeDwgTranslateString);
      AEC_END_REPEAT (strings)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeVariant)
  FIELD_BL (id, 0);
  FIELD_BL (type, 0);
  if ((_obj->type & 0x1f) == 1)
    {
      FIELD_BL (int_value, 0);
    }
  if ((_obj->type & 0x1f) == 2)
    {
      FIELD_BINARY (long_value, 8, 0);
    }
  if ((_obj->type & 0x1f) == 3)
    {
      FIELD_BD (double_value, 0);
    }
  if ((_obj->type & 0x1f) == 4)
    {
      FIELD_T (string_value, 0);
    }
  if ((_obj->type & 0x1f) == 5)
    {
      FIELD_BL (pointer_value, 0);
    }
  if ((_obj->type & 0x1f) == 6)
    {
      FIELD_3BD (point_value, 0);
    }
  if ((_obj->type & 0x1f) == 7)
    {
      FIELD_3BD (vector_value, 0);
    }
  if ((_obj->type & 0x1f) == 8)
    {
      FIELD_BL (num_dict, 0);
      AEC_REPEAT (_obj->num_dict, dict, Dwg_GeVariant_dict, i1)
          FIELD_T (dict[i1].key, 0);
          AEC_SUB_REC (dict[i1].value, GeVariant);
      AEC_END_REPEAT (dict)
    }
  if ((_obj->type & 0x1f) == 9)
    {
      FIELD_BL (num_sequence, 0);
      AEC_REPEAT (_obj->num_sequence, sequence, Dwg_GeVariant_sequence, i1)
          AEC_SUB_REC (sequence[i1].value, GeVariant);
      AEC_END_REPEAT (sequence)
    }
  if ((_obj->type & 0x1f) == 10)
    {
      FIELD_BINARY (guid_value, 16, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgNewParListFiler)
  AM_SUBCLASS (AmgNewParListFiler)
  FIELD_BL (class_version, 0);
  AEC_SUB (value, GeVariant);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GenLayCfg)
  AM_SUBCLASS (GenLayCfg)
  FIELD_BS (cfg_version, 0);
  FIELD_BS (standard, 0);
  AEC_SUB (lay_cfgs, LayCfgPool);
  AEC_SUB (esk_cfgs, EskCfgPool);
  FIELD_BS (lg_off, 0);
  FIELD_BS (gray_non_current, 0);
  FIELD_BS (gray_locked, 0);
  FIELD_BS (lock_non_current, 0);
  if (_obj->cfg_version > 2)
    {
      FIELD_BS (freeze_non_current, 0);
    }
  if (_obj->cfg_version < 5)
    {
      FIELD_BS (focus_color_index, 0);
    }
  else
    {
      FIELD_CMC (focus_true_color, 0);
    }
  FIELD_T (lg_norm, 0);
  FIELD_T (cur_lg, 0);
  FIELD_BS (num_lineweights, 0);
  AEC_REPEAT (_obj->num_lineweights, lineweights, Dwg_GenLayCfg_lineweights, i1)
      FIELD_BS (lineweights[i1].key, 0);
      FIELD_BL (lineweights[i1].lineweight, 0);
  AEC_END_REPEAT (lineweights)
  if (_obj->cfg_version > 7)
    {
      FIELD_BL (unknown_98, 0);
      AEC_SUB (unknown_a0, AcMeDBString);
      FIELD_BL (unknown_b8, 0);
      AEC_SUB (unknown_c0, AcMeDBString);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgObjPropCfgImpl)
  AEC_SUB (cfg, GenLayCfg);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgSettingsObjImpl)
  FIELD_BS (settings_version, 0);
  FIELD_T (name, 0);
  FIELD_B (unknown_138, 0);
  AEC_REPEAT_UNTIL (params, num_params, Dwg_AmgSettingsObjImpl_params, i1)
      FIELD_T (params[i1].param_name, 0);
      AEC_UNTIL (params[i1].is_end, params[i1].param_name, "{DWGSETTINGSEND}");
      FIELD_BL (params[i1].type, 0);
      if (_obj->params[i1].type == 5)
        {
          FIELD_T (params[i1].string_value, 0);
        }
      if (_obj->params[i1].type == 0x28)
        {
          FIELD_BD (params[i1].double_value, 0);
        }
      if (_obj->params[i1].type == 0x3f)
        {
          FIELD_BS (params[i1].int_value, 0);
        }
      if (_obj->params[i1].type == 0x118)
        {
          FIELD_B (params[i1].bool_value, 0);
        }
      if (_obj->params[i1].type == 0x154)
        {
          FIELD_HANDLE (params[i1].id_value, 5, 0);
        }
  AEC_END_REPEAT_UNTIL (params)
  AEC_UNTIL_END (params, num_params, is_end, "{DWGSETTINGSEND}");
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeObject)
  FIELD_BL (flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeHnd)
  FIELD_BL (types, 0);
  if ((_obj->types & 2) != 0)
    {
      FIELD_BL (id, 0);
    }
  if ((_obj->types & 1) != 0)
    {
      FIELD_T (handle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDict)
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_GeDict_items, i1)
      FIELD_T (items[i1].key, 0);
      AEC_SUB (items[i1].value, GeVariant);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbEntity)
  AEC_BASE (GeObject);
  if ((am_ge_flags & 0x2) != 0)
    {
      AEC_SUB (handle, GeHnd);
    }
  if ((am_ge_flags & 0x80) != 0)
    {
      FIELD_BL (color, 0);
    }
  if ((am_ge_flags & 0x40) != 0)
    {
      FIELD_T (esk, 0);
    }
  if ((am_ge_flags & 0x200) != 0)
    {
      FIELD_BL (layer_class, 0);
    }
  if ((am_ge_flags & 0x4) != 0)
    {
      FIELD_T (layer, 0);
    }
  if ((am_ge_flags & 0x8) != 0)
    {
      FIELD_T (linestyle, 0);
    }
  if ((am_ge_flags & 0x10) != 0)
    {
      FIELD_BD (linestyle_scale, 0);
    }
  if ((am_ge_flags & 0x20) != 0)
    {
      FIELD_BS (line_weight, 0);
    }
  if ((am_ge_flags & 0x1) != 0)
    {
      AEC_SUB (xdata, GeDict);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbPoint)
  AEC_BASE (GeDbEntity);
  FIELD_BD (x, 0);
  FIELD_BD (y, 0);
  FIELD_BD (z, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbCurve)
  AEC_BASE (GeDbEntity);
  if ((am_ge_flags & 0x100) != 0)
    {
      FIELD_RCd (hide_on_edges, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbLine)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (start_point, 0);
  FIELD_3BD (end_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbXLine)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (base_point, 0);
  FIELD_3BD (direction, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbCircle)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (normal, 0);
  FIELD_3BD (ref_vec, 0);
  FIELD_3BD (center, 0);
  FIELD_BD (radius, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbArc)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (normal, 0);
  FIELD_3BD (start_vector, 0);
  FIELD_3BD (end_vector, 0);
  FIELD_3BD (center, 0);
  FIELD_BD (radius, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbEllipse)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (normal, 0);
  FIELD_3BD (major_axis, 0);
  FIELD_3BD (center, 0);
  FIELD_BD (major_radius, 0);
  FIELD_BD (minor_radius, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbEllArc)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (normal, 0);
  FIELD_3BD (major_axis, 0);
  FIELD_3BD (center, 0);
  FIELD_BD (major_radius, 0);
  FIELD_BD (minor_radius, 0);
  FIELD_3BD (start_vector, 0);
  FIELD_3BD (end_vector, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbPolyline)
  AEC_BASE (GeDbCurve);
  FIELD_3BD (normal, 0);
  if ((am_ge_flags & 0x20) != 0)
    {
      FIELD_BD (constant_width, 0);
    }
  FIELD_BL (num_vertices, 0);
  AEC_REPEAT (_obj->num_vertices, vertices, Dwg_GeDbPolyline_vertices, i1)
      FIELD_3BD (vertices[i1].point, 0);
      FIELD_BD (vertices[i1].bulge, 0);
      FIELD_BS (vertices[i1].unknown_40, 0);
      if ((am_ge_flags & 0x20) != 0)
        {
          if (_obj->constant_width < 0)
            {
              FIELD_BD (vertices[i1].start_width, 0);
              FIELD_BD (vertices[i1].end_width, 0);
            }
        }
  AEC_END_REPEAT (vertices)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GePlane)
  FIELD_RC (type, 0);
  if (_obj->type == 0)
    {
      FIELD_BINARY (coefficients, 32, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbSpline)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbLoop_Curve)
  FIELD_BS (type, 0);
  if (_obj->type == 0x201)
    {
      AEC_SUB (line, GeDbLine);
    }
  else
    {
      if (_obj->type == 0x204)
        {
          AEC_SUB (circle, GeDbCircle);
        }
      else
        {
          if (_obj->type == 0x205)
            {
              AEC_SUB (arc, GeDbArc);
            }
          else
            {
              if (_obj->type == 0x207)
                {
                  AEC_SUB (ell_arc, GeDbEllArc);
                }
              else
                {
                  if (_obj->type == 0x20b)
                    {
                      AEC_SUB (spline, GeDbSpline);
                    }
                  else
                    {
                      AEC_UNSUPPORTED (GeDbLoop_Curve, "GeDbLoop: curve type");
                    }
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbLoop)
  AEC_BASE (GeDbCurve);
  AEC_SUB (plane, GePlane);
  FIELD_BL (num_curves, 0);
  AEC_REPEAT (_obj->num_curves, curves, Dwg_GeDbLoop_curves, i1)
      am_ge_flags = (BITCODE_BL)(0x100);
      AEC_SUB (curves[i1].curve, GeDbLoop_Curve);
  AEC_END_REPEAT (curves)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbRegion_LoopData)
  FIELD_BL (unknown_0, 0);
  am_ge_flags = (BITCODE_BL)(0);
  AEC_SUB (loop, GeDbLoop);
  FIELD_BL (num_loops, 0);
  AEC_REPEAT (_obj->num_loops, loops, Dwg_GeDbRegion_LoopData_loops, i1)
      AEC_SUB_REC (loops[i1].loop, GeDbRegion_LoopData);
  AEC_END_REPEAT (loops)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbRegion)
  AEC_BASE (GeDbEntity);
  AEC_SUB (plane, GePlane);
  FIELD_BL (unknown_c0, 0);
  FIELD_BL (num_loops, 0);
  AEC_REPEAT (_obj->num_loops, loops, Dwg_GeDbRegion_loops, i1)
      AEC_SUB (loops[i1].loop, GeDbRegion_LoopData);
  AEC_END_REPEAT (loops)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbCenterline)
  AEC_BASE (GeDbLine);
  FIELD_BD (overshoot, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbDimension)
  AEC_BASE (GeDbEntity);
  FIELD_T (dimension_text, 0);
  FIELD_T (dimension_style, 0);
  FIELD_3BD (text_position, 0);
  FIELD_3BD (normal, 0);
  FIELD_BD (text_rotation, 0);
  FIELD_BD (unknown_d0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbRotatedDim)
  AEC_BASE (GeDbDimension);
  FIELD_3BD (xline1_point, 0);
  FIELD_3BD (xline2_point, 0);
  FIELD_3BD (dim_line_point, 0);
  FIELD_3BD (rotation, 0);
  FIELD_BD (oblique_ang, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbAlignedDim)
  AEC_BASE (GeDbDimension);
  FIELD_3BD (xline1_point, 0);
  FIELD_3BD (xline2_point, 0);
  FIELD_3BD (dim_line_point, 0);
  FIELD_BD (oblique_ang, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeDbEntity_Any)
  FIELD_BS (type, 0);
  if (_obj->type == 0x101)
    {
      AEC_SUB (point, GeDbPoint);
    }
  if (_obj->type == 0x201)
    {
      AEC_SUB (line, GeDbLine);
    }
  if (_obj->type == 0x203)
    {
      AEC_SUB (xline, GeDbXLine);
    }
  if (_obj->type == 0x204)
    {
      AEC_SUB (circle, GeDbCircle);
    }
  if (_obj->type == 0x205)
    {
      AEC_SUB (arc, GeDbArc);
    }
  if (_obj->type == 0x206)
    {
      AEC_SUB (ellipse, GeDbEllipse);
    }
  if (_obj->type == 0x207)
    {
      AEC_SUB (ell_arc, GeDbEllArc);
    }
  if (_obj->type == 0x208)
    {
      AEC_SUB (polyline, GeDbPolyline);
    }
  if (_obj->type == 0x209)
    {
      AEC_SUB (loop, GeDbLoop);
    }
  if (_obj->type == 0x20a)
    {
      AEC_SUB (region, GeDbRegion);
    }
  if (_obj->type == 0x20b)
    {
      AEC_SUB (spline, GeDbSpline);
    }
  if (_obj->type == 0x20c)
    {
      AEC_SUB (centerline, GeDbCenterline);
    }
  if (_obj->type == 0x301)
    {
      AEC_SUB (rotated_dim, GeDbRotatedDim);
    }
  if (_obj->type == 0x302)
    {
      AEC_SUB (aligned_dim, GeDbAlignedDim);
    }
  if (_obj->type != 0x101 && (_obj->type < 0x201 || _obj->type > 0x20c || _obj->type == 0x202) && _obj->type != 0x301 && _obj->type != 0x302)
    {
      AEC_UNSUPPORTED (GeDbEntity_Any, "entityFactory: entity type");
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (GeCoSystem)
  FIELD_3BD (origin, 0);
  FIELD_3BD (x_axis, 0);
  FIELD_3BD (y_axis, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgStdPartImpl)
  FIELD_BL (archive_version, 0);
  if (_obj->archive_version > 1500)
    {
      AEC_UNSUPPORTED (AmgStdPartImpl, "AmgStdPartImpl: archive version > 1500");
    }
  FIELD_BL (num_entities, 0);
  AEC_REPEAT (_obj->num_entities, entities, Dwg_AmgStdPartImpl_entities, i1)
      am_ge_flags = (BITCODE_BL)(0x240);
      AEC_SUB (entities[i1].entity, GeDbEntity_Any);
  AEC_END_REPEAT (entities)
  if (_obj->archive_version >= 700)
    {
      FIELD_BL (num_ent_z_levels, 0);
      FIELD_VECTOR (ent_z_levels, BL, num_ent_z_levels, 0);
    }
  FIELD_BL (num_points, 0);
  AEC_3BD_VECTOR (points, num_points, 0);
  FIELD_B (has_foreground, 0);
  if (_obj->has_foreground != 0)
    {
      am_ge_flags = (BITCODE_BL)(0xffff);
      AEC_SUB (foreground, GeDbRegion);
      if (_obj->archive_version >= 700)
        {
          FIELD_BL (num_foregrounds, 0);
          AEC_REPEAT (_obj->num_foregrounds, foregrounds, Dwg_AmgStdPartImpl_foregrounds, i1)
              FIELD_B (foregrounds[i1].is_null, 0);
              if (_obj->foregrounds[i1].is_null == 0)
                {
                  am_ge_flags = (BITCODE_BL)(0xffff);
                  AEC_SUB (foregrounds[i1].region, GeDbRegion);
                }
          AEC_END_REPEAT (foregrounds)
        }
    }
  if (_obj->archive_version >= 700)
    {
      FIELD_BD (part_scale, 0);
    }
  AEC_SUB (ics, GeCoSystem);
  FIELD_T (ics_name, 0);
  FIELD_BL (scaling, 0);
  FIELD_BL (ace_flags, 0);
  FIELD_BD (projection_length, 0);
  FIELD_BD (dwg_scale, 0);
  FIELD_BL (part_type, 0);
  AEC_SUB (param_list, GeVariant);
  FIELD_3BD (info_position, 0);
  FIELD_BL (num_soft_pointers, 0);
  HANDLE_VECTOR (soft_pointers, num_soft_pointers, 4, 0);
  if (_obj->archive_version > 700)
    {
      FIELD_CMC (color, 0);
      if (_obj->archive_version >= 800)
        {
          FIELD_BL (num_const_prop_over_subents, 0);
          FIELD_VECTOR (const_prop_over_subents, BL, num_const_prop_over_subents, 0);
          if (_obj->archive_version >= 1000)
            {
              FIELD_BL (flags, 0);
              if (_obj->archive_version >= 1500)
                {
                  FIELD_BL (num_unknown_2f0, 0);
                  AEC_REPEAT (_obj->num_unknown_2f0, unknown_2f0, Dwg_AmgStdPartImpl_unknown_2f0, i1)
                      am_ge_flags = (BITCODE_BL)(0x3);
                      AEC_SUB (unknown_2f0[i1].entity, GeDbEntity_Any);
                  AEC_END_REPEAT (unknown_2f0)
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmgStdPart)
  AEC_BASE (AmgBhHardware);
  AM_SUBCLASS (AmgStdPart)
  AEC_SUB (part, AmgStdPartImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AmiMasterImpl)
  AEC_SUB (version, AcMeVersionImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (MApiAmModuleImpl)
  FIELD_RC (unknown_8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (StructBtnStateImpl)
  FIELD_B (state, 0);
DWG_AEC_CLASS_END

// AcAmComp
DWG_OBJECT (ACAMCOMP)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmCompDef
DWG_OBJECT (ACAMCOMPDEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmCompDefMgr
DWG_OBJECT (ACAMCOMPDEFMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompDefMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmCompEnt
DWG_ENTITY (ACAMCOMPENT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompEntImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcAmCompEntClone
DWG_ENTITY (ACAMCOMPENTCLONE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompEntCloneImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcAmContext
DWG_OBJECT (ACAMCONTEXT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmContextImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmContextModeler
DWG_OBJECT (ACAMCONTEXTMODELER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmContextModelerImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdANSI
DWG_OBJECT (ACAMGBOMSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdBSI
DWG_OBJECT (ACAMGBOMSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdCSN
DWG_OBJECT (ACAMGBOMSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdDIN
DWG_OBJECT (ACAMGBOMSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdGB
DWG_OBJECT (ACAMGBOMSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdGOST
DWG_OBJECT (ACAMGBOMSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdISO
DWG_OBJECT (ACAMGBOMSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBOMStdJIS
DWG_OBJECT (ACAMGBOMSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBOMStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgDimStd
DWG_OBJECT (ACAMGDIMSTD)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgDimStdImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgFilterDat
DWG_OBJECT (ACAMGFILTERDAT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgFilterDatImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgFilteredHoleChart
DWG_OBJECT (ACAMGFILTEREDHOLECHART)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgFilteredHoleChartImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartCompleteTable
DWG_ENTITY (ACAMGHOLECHARTCOMPLETETABLE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartCompleteTableImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcAmgHoleChartOrigin
DWG_ENTITY (ACAMGHOLECHARTORIGIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartOriginImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcAmgHoleChartOverviewTable
DWG_ENTITY (ACAMGHOLECHARTOVERVIEWTABLE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartOverviewTableImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcAmgHoleChartPoint
DWG_ENTITY (ACAMGHOLECHARTPOINT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartPointImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcAmgHoleChartStdANSI
DWG_OBJECT (ACAMGHOLECHARTSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdBSI
DWG_OBJECT (ACAMGHOLECHARTSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdCSN
DWG_OBJECT (ACAMGHOLECHARTSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdDIN
DWG_OBJECT (ACAMGHOLECHARTSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdGB
DWG_OBJECT (ACAMGHOLECHARTSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdGOST
DWG_OBJECT (ACAMGHOLECHARTSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdISO
DWG_OBJECT (ACAMGHOLECHARTSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgHoleChartStdJIS
DWG_OBJECT (ACAMGHOLECHARTSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgHoleChartStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgLayStd
DWG_OBJECT (ACAMGLAYSTD)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgLayStdImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmGrCompDef
DWG_OBJECT (ACAMGRCOMPDEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmGrCompDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmgTitleStd
DWG_OBJECT (ACAMGTITLESTD)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmgTitleStdImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmProject
DWG_OBJECT (ACAMPROJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmProjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmShaftCompDef
DWG_OBJECT (ACAMSHAFTCOMPDEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmShaftCompDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmStdpCompDef
DWG_OBJECT (ACAMSTDPCOMPDEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmStdpCompDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcCmContext
DWG_OBJECT (ACCMCONTEXT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcCmContextImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbCircArcRes
DWG_OBJECT (ACDBCIRCARCRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbCircArcResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbCylinderRes
DWG_OBJECT (ACDBCYLINDERRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbCylinderResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbDatTgtRes
DWG_OBJECT (ACDBDATTGTRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbDatTgtResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbDimensionRes
DWG_OBJECT (ACDBDIMENSIONRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbDimensionResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbEllipseRes
DWG_OBJECT (ACDBELLIPSERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbEllipseResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbFCFRes
DWG_OBJECT (ACDBFCFRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbFCFResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbLineRes
DWG_OBJECT (ACDBLINERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbLineResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbNurbCurveRes
DWG_OBJECT (ACDBNURBCURVERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbNurbCurveResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbOpPolylineRes
DWG_OBJECT (ACDBOPPOLYLINERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbOpPolylineResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbPointRes
DWG_OBJECT (ACDBPOINTRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbPointResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbPolylineRes
DWG_OBJECT (ACDBPOLYLINERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbPolylineResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbResObject
DWG_OBJECT (ACDBRESOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbResObjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbSolCircArcRes
DWG_OBJECT (ACDBSOLCIRCARCRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbSolCircArcResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbSolEllipEdgeRes
DWG_OBJECT (ACDBSOLELLIPEDGERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbSolEllipEdgeResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbSolLinEdgRes
DWG_OBJECT (ACDBSOLLINEDGRES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbSolLinEdgResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbSolPlaneRes
DWG_OBJECT (ACDBSOLPLANERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbSolPlaneResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbSolSplineEdgeRes
DWG_OBJECT (ACDBSOLSPLINEEDGERES)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbSolSplineEdgeResImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbStdPartRes_Arc
DWG_OBJECT (ACDBSTDPARTRES_ARC)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbStdPartRes_ArcImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDbStdPartRes_Line
DWG_OBJECT (ACDBSTDPARTRES_LINE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDbStdPartRes_LineImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmBodyInstanceData
DWG_OBJECT (ACDMBODYINSTANCEDATA)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmBodyInstanceDataImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmDisplayAttribs
DWG_OBJECT (ACDMDISPLAYATTRIBS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmDisplayAttribsImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmPartViewData
DWG_OBJECT (ACDMPARTVIEWDATA)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmPartViewData);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmViewGeometry
DWG_ENTITY (ACDMVIEWGEOM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewGeometryImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcDmViewEdgeArc
DWG_ENTITY (ACDMVWEDARC)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewEdgeArcImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcDmViewEdgeCircle
DWG_ENTITY (ACDMVWEDCIRC)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewEdgeCircleImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcDmViewEdgeEllipse
DWG_ENTITY (ACDMVWEDELLIPSE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewEdgeEllipseImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcDmViewEdgeLine
DWG_ENTITY (ACDMVWEDLINE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewEdgeLineImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcDmViewEdgeSpline
DWG_ENTITY (ACDMVWEDSPLINE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewEdgeSplineImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcGrefacadMaster
DWG_OBJECT (ACGREFACADMASTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcGrefacadMasterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcGrefMaster
DWG_OBJECT (ACGREFMASTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcGrefMasterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImDblStaticVar
DWG_OBJECT (ACIMDBLSTATICVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImDblStaticVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImIntStaticVar
DWG_OBJECT (ACIMINTSTATICVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImIntStaticVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImIntSysVar
DWG_OBJECT (ACIMINTSYSVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImIntSysVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImRealSysVar
DWG_OBJECT (ACIMREALSYSVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImRealSysVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImStaticVar
DWG_OBJECT (ACIMSTATICVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImStaticVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImStrStaticVar
DWG_OBJECT (ACIMSTRSTATICVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImStrStaticVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImStrSysVar
DWG_OBJECT (ACIMSTRSYSVAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImStrSysVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImSysVarManager
DWG_OBJECT (ACIMSYSVARMAN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImSysVarManagerImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdANSI
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdBSI
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdCSN
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdDIN
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdGB
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdISO
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAnViewStdJIS
DWG_OBJECT (ACMANOOTATIONVIEWSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnViewStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBalloon
DWG_ENTITY (ACMBALLOON)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBalloonImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmBom
DWG_OBJECT (ACMBOM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBom);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBomRow
DWG_OBJECT (ACMBOMROW)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBomRowImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmBomRowStruct
DWG_OBJECT (ACMBOMROWSTRUCT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmBomRowStructImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdANSI
DWG_OBJECT (ACMCENTERLINESTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdBSI
DWG_OBJECT (ACMCENTERLINESTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdCSN
DWG_OBJECT (ACMCENTERLINESTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdDIN
DWG_OBJECT (ACMCENTERLINESTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdGB
DWG_OBJECT (ACMCENTERLINESTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdISO
DWG_OBJECT (ACMCENTERLINESTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtCenterLineStdJIS
DWG_OBJECT (ACMCENTERLINESTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtCenterLineStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDataDictionary
DWG_OBJECT (ACMDATADICTIONARY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDataDictionary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDataEntry
DWG_OBJECT (ACMDATAENTRY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDataEntryImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDataEntryBlock
DWG_OBJECT (ACMDATAENTRYBLOCK)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDataEntryBlockImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDataEntryPart
DWG_OBJECT (ACMDATAENTRYPART)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDataEntryPartImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumId
DWG_ENTITY (ACMDATUMID)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumId);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmDatumStdANSI
DWG_OBJECT (ACMDATUMSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdBSI
DWG_OBJECT (ACMDATUMSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdBSI2013
DWG_OBJECT (ACMDATUMSTANDARDBSI2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdBSI2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdCSN
DWG_OBJECT (ACMDATUMSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdCSN2013
DWG_OBJECT (ACMDATUMSTANDARDCSN2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdCSN2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdDIN
DWG_OBJECT (ACMDATUMSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdDIN2008
DWG_OBJECT (ACMDATUMSTANDARDDIN2008)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdDIN2008Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdGB
DWG_OBJECT (ACMDATUMSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdGOST
DWG_OBJECT (ACMDATUMSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdISO
DWG_OBJECT (ACMDATUMSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdISO2012
DWG_OBJECT (ACMDATUMSTANDARDISO2012)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdISO2012Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumStdJIS
DWG_OBJECT (ACMDATUMSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDatumTarget
DWG_ENTITY (ACMDATUMTARGET)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDatumTargetImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtDetailSymStdANSI
DWG_OBJECT (ACMDETAILSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdBSI
DWG_OBJECT (ACMDETAILSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdCSN
DWG_OBJECT (ACMDETAILSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdCustom
DWG_OBJECT (ACMDETAILSTANDARDCUSTOM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdCustomImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdDIN
DWG_OBJECT (ACMDETAILSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdGB
DWG_OBJECT (ACMDETAILSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdGOST
DWG_OBJECT (ACMDETAILSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdISO
DWG_OBJECT (ACMDETAILSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtDetailSymStdJIS
DWG_OBJECT (ACMDETAILSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmDimBreakPersReactor
DWG_OBJECT (ACMDIMBREAKPERSREACTOR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmDimBreakPersReactorImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcMeDGraph
DWG_OBJECT (ACMEDGRAPH)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcMeDGraphImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcMeDGrNode
DWG_OBJECT (ACMEDGRNODE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcMeDGrNodeImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCF
DWG_ENTITY (ACMFCFRAME)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCF);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmFCFStdANSI
DWG_OBJECT (ACMFCFSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdANSI82
DWG_OBJECT (ACMFCFSTANDARDANSI82)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdANSI82Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdBSI
DWG_OBJECT (ACMFCFSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdBSI2013
DWG_OBJECT (ACMFCFSTANDARDBSI2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdBSI2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdCSN
DWG_OBJECT (ACMFCFSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdCSN2013
DWG_OBJECT (ACMFCFSTANDARDCSN2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdCSN2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdDIN
DWG_OBJECT (ACMFCFSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdDIN2008
DWG_OBJECT (ACMFCFSTANDARDDIN2008)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdDIN2008Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdGB
DWG_OBJECT (ACMFCFSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdGB2008
DWG_OBJECT (ACMFCFSTANDARDGB2008)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdGB2008Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdGOST
DWG_OBJECT (ACMFCFSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdISO
DWG_OBJECT (ACMFCFSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdISO2004
DWG_OBJECT (ACMFCFSTANDARDISO2004)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdISO2004Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdISO2012
DWG_OBJECT (ACMFCFSTANDARDISO2012)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdISO2012Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdJIS
DWG_OBJECT (ACMFCFSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFCFStdJIS98
DWG_OBJECT (ACMFCFSTANDARDJIS98)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFCFStdJIS98Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmFeatId
DWG_ENTITY (ACMFEATID)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmFeatIdImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmIdStdANSI
DWG_OBJECT (ACMIDSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdANSI82
DWG_OBJECT (ACMIDSTANDARDANSI82)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdANSI82Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdBSI
DWG_OBJECT (ACMIDSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdBSI2013
DWG_OBJECT (ACMIDSTANDARDBSI2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdBSI2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdCSN
DWG_OBJECT (ACMIDSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdCSN2013
DWG_OBJECT (ACMIDSTANDARDCSN2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdCSN2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdDIN
DWG_OBJECT (ACMIDSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdDIN2008
DWG_OBJECT (ACMIDSTANDARDDIN2008)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdDIN2008Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdDIN2012
DWG_OBJECT (ACMIDSTANDARDDIN2012)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdDIN2012Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdGB
DWG_OBJECT (ACMIDSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdGB2008
DWG_OBJECT (ACMIDSTANDARDGB2008)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdGB2008Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdGOST
DWG_OBJECT (ACMIDSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdISO
DWG_OBJECT (ACMIDSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdISO2004
DWG_OBJECT (ACMIDSTANDARDISO2004)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdISO2004Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdISO2012
DWG_OBJECT (ACMIDSTANDARDISO2012)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdISO2012Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdJIS1998
DWG_OBJECT (ACMIDSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdJIS1998Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmIdStdJIS
DWG_OBJECT (ACMIDSTDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmIdStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmJoint
DWG_ENTITY (ACMJOINT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmJointImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmJointStdGOST
DWG_OBJECT (ACMJOINTSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmJointStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmMarkStampStdGOST
DWG_OBJECT (ACMMARKSTAMPSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmMarkStampStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdANSI
DWG_OBJECT (ACMNOTESTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdBSI
DWG_OBJECT (ACMNOTESTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdCSN
DWG_OBJECT (ACMNOTESTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdDIN
DWG_OBJECT (ACMNOTESTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdGB
DWG_OBJECT (ACMNOTESTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdGOST
DWG_OBJECT (ACMNOTESTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdISO
DWG_OBJECT (ACMNOTESTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNoteStdJIS
DWG_OBJECT (ACMNOTESTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmParamPropMgr
DWG_OBJECT (ACMPARAMPROPMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmParamPropMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmPartList
DWG_ENTITY (ACMPARTLIST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmPartListImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmPartRef
DWG_ENTITY (ACMPARTREF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmPartRefImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmPPTemplateMgr
DWG_OBJECT (ACMPPTEMPLATEMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmPPTemplateMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmPPViewDataFiler
DWG_OBJECT (ACMPPVIEWDATAFILER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmPPViewDataFilerImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdANSI
DWG_OBJECT (ACMSECTIONSYMSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdBSI
DWG_OBJECT (ACMSECTIONSYMSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdBSI2001
DWG_OBJECT (ACMSECTIONSYMSTANDARDBSI2001)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdBSI2001Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdCSN
DWG_OBJECT (ACMSECTIONSYMSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdCSN2002
DWG_OBJECT (ACMSECTIONSYMSTANDARDCSN2002)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdCSN2002Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdCustom
DWG_OBJECT (ACMSECTIONSYMSTANDARDCUSTOM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdCustomImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdDIN
DWG_OBJECT (ACMSECTIONSYMSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdGB
DWG_OBJECT (ACMSECTIONSYMSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdGB1998
DWG_OBJECT (ACMSECTIONSYMSTANDARDGB1998)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdGB1998Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdGOST
DWG_OBJECT (ACMSECTIONSYMSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdISO
DWG_OBJECT (ACMSECTIONSYMSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdISO2001
DWG_OBJECT (ACMSECTIONSYMSTANDARDISO2001)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdISO2001Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSymStdJIS
DWG_OBJECT (ACMSECTIONSYMSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardANSI
DWG_OBJECT (ACMSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardBSI
DWG_OBJECT (ACMSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardCSN
DWG_OBJECT (ACMSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardDIN
DWG_OBJECT (ACMSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardGB
DWG_OBJECT (ACMSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardGOST
DWG_OBJECT (ACMSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardISO
DWG_OBJECT (ACMSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmStandardJIS
DWG_OBJECT (ACMSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmStandardJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdGB2006
DWG_OBJECT (ACMSURFSTANDARDGB2006)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdGB2006Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfaceTexture
DWG_ENTITY (ACMSURFSYM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfaceTextureImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcmSurfTextStdANSI
DWG_OBJECT (ACMSURFTEXTSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdBSI
DWG_OBJECT (ACMSURFTEXTSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdBSI2002
DWG_OBJECT (ACMSURFTEXTSTANDARDBSI2002)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdBSI2002Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdCSN
DWG_OBJECT (ACMSURFTEXTSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdDIN
DWG_OBJECT (ACMSURFTEXTSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdDIN2002
DWG_OBJECT (ACMSURFTEXTSTANDARDDIN2002)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdDIN2002Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdGB
DWG_OBJECT (ACMSURFTEXTSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdGOST
DWG_OBJECT (ACMSURFTEXTSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdGOST2002
DWG_OBJECT (ACMSURFTEXTSTANDARDGOST2002)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdGOST2002Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdISO
DWG_OBJECT (ACMSURFTEXTSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdISO2002
DWG_OBJECT (ACMSURFTEXTSTANDARDISO2002)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdISO2002Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdJIS
DWG_OBJECT (ACMSURFTEXTSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmSurfTextStdJIS2003
DWG_OBJECT (ACMSURFTEXTSTANDARDJIS2003)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmSurfTextStdJIS2003Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdANSI
DWG_OBJECT (ACMTAPERSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdBSI
DWG_OBJECT (ACMTAPERSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdCSN
DWG_OBJECT (ACMTAPERSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdDIN
DWG_OBJECT (ACMTAPERSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdGB
DWG_OBJECT (ACMTAPERSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdGOST
DWG_OBJECT (ACMTAPERSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdISO
DWG_OBJECT (ACMTAPERSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaperStdJIS
DWG_OBJECT (ACMTAPERSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmTaper
DWG_ENTITY (ACMTAPERSYM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmTaperImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtThreadLineStdANSI
DWG_OBJECT (ACMTHREADLINESTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtThreadLineStdBSI
DWG_OBJECT (ACMTHREADLINESTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtThreadLineStdCSN
DWG_OBJECT (ACMTHREADLINESTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtThreadLineStdDIN
DWG_OBJECT (ACMTHREADLINESTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtThreadLineStdGB
DWG_OBJECT (ACMTHREADLINESTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtThreadLineStdISO
DWG_OBJECT (ACMTHREADLINESTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtThreadLineStdJIS
DWG_OBJECT (ACMTHREADLINESTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtThreadLineStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdANSI
DWG_OBJECT (ACMWELDINGSTANDARDANSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdANSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdBSI
DWG_OBJECT (ACMWELDINGSTANDARDBSI)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdBSIImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdCSN
DWG_OBJECT (ACMWELDINGSTANDARDCSN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdCSNImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdDIN
DWG_OBJECT (ACMWELDINGSTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdGB
DWG_OBJECT (ACMWELDINGSTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdGOST
DWG_OBJECT (ACMWELDINGSTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdISO
DWG_OBJECT (ACMWELDINGSTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdJIS
DWG_OBJECT (ACMWELDINGSTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdDIN2014
DWG_OBJECT (ACMWELDSTANDARDDIN2014)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdDIN2014Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdISO2013
DWG_OBJECT (ACMWELDSTANDARDISO2013)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdISO2013Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdISO2019
DWG_OBJECT (ACMWELDSTANDARDISO2019)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdISO2019Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWeldingStdJIS2016
DWG_OBJECT (ACMWELDSTANDARDJIS2016)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingStdJIS2016Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcmWelding
DWG_ENTITY (ACMWELDSYM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcmWeldingImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcRfAttGeneralMgr
DWG_OBJECT (ACRFATTGENMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcRfAttGeneralMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcRfInsAdjuster
DWG_OBJECT (ACRFINSADJ)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcRfInsAdjusterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcRfInsAdjusterMgr
DWG_OBJECT (ACRFINSADJUSTERMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcRfInsAdjusterMgr);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcRfMCADAPIAttHolder
DWG_OBJECT (ACRFMCADAPIATTHOLDER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcRfMCADAPIAttHolderImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcRfObjAttGroupMgr
DWG_OBJECT (ACRFOBJATTMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcRfObjAttGroupMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcRfVportInsAdjuster
DWG_OBJECT (ACRFVPORTINSADJ)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcRfVportInsAdjusterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmXrefMgr2d
DWG_OBJECT (AC_AM_2D_XREF_MGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmXrefMgr2dImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmBasicView
DWG_OBJECT (AC_AM_BASIC_VIEW)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmBasicViewImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmBasicViewDef
DWG_OBJECT (AC_AM_BASIC_VIEW_DEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmBasicViewDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmComplexHideSituation
DWG_OBJECT (AC_AM_COMPLEX_HIDE_SITUATION)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmComplexHideSituationImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmCompViewDef
DWG_OBJECT (AC_AM_COMP_VIEW_DEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompViewDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmCompView
DWG_OBJECT (AC_AM_COMP_VIEW_INST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmCompViewImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmDetailView
DWG_OBJECT (AC_AM_DETAIL_VIEW)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmDetailViewImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmDetailViewDef
DWG_OBJECT (AC_AM_DETAIL_VIEW_DEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmDetailViewDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmHideSituation
DWG_OBJECT (AC_AM_HIDE_SITUATION)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmHideSituationImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmMapperCache
DWG_OBJECT (AC_AM_MAPPER_CACHE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmMapperCacheImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmMasterViewDef
DWG_OBJECT (AC_AM_MASTER_VIEW_DEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmMasterViewDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmMVDdepMgr
DWG_OBJECT (AC_AM_MVD_DEP_MGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmMVDdepMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmOverrideFilter
DWG_OBJECT (AC_AM_OVERRIDE_FILTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmOverrideFilterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmPropertiesOverride
DWG_OBJECT (AC_AM_PROPS_OVERRIDE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmPropertiesOverrideImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmShaftHideSituation
DWG_OBJECT (AC_AM_SHAFT_HIDE_SITUATION)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmShaftHideSituationImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmStdpViewDef
DWG_OBJECT (AC_AM_STDP_VIEW_DEF)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmStdpViewDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAmContextMgr
DWG_OBJECT (AMCONTEXTMGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAmContextMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtAcmWblockBomEntity
DWG_ENTITY (AMDTACMWBLOCKBOMENTITY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAcmWblockBomEntityImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtAnnotationLabel
DWG_ENTITY (AMDTANNOTATIONLABEL)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtAnnotationLabelImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtDetailSym
DWG_ENTITY (AMDTDETAILSYM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtDetailSymLabel
DWG_ENTITY (AMDTDETAILSYMLABEL)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtDetailSymLabelImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtEdgeLibObject
DWG_OBJECT (AMDTEDGELIBOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeLibObjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeLibrary
DWG_OBJECT (AMDTEDGELIBRARY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeLibrary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdDIN
DWG_OBJECT (AMDTEDGESTANDARDDIN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdDINImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdDIN13715
DWG_OBJECT (AMDTEDGESTANDARDDIN13715)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdDIN13715Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdGB
DWG_OBJECT (AMDTEDGESTANDARDGB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdGBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdGOST
DWG_OBJECT (AMDTEDGESTANDARDGOST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdGOSTImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdGOST13715
DWG_OBJECT (AMDTEDGESTANDARDGOST13715)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdGOST13715Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdISO
DWG_OBJECT (AMDTEDGESTANDARDISO)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdISOImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdISO13715
DWG_OBJECT (AMDTEDGESTANDARDISO13715)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdISO13715Impl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdgeStdJIS
DWG_OBJECT (AMDTEDGESTANDARDJIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeStdJISImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtEdge
DWG_ENTITY (AMDTEDGESYM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtEdgeImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtFCFLibObject
DWG_OBJECT (AMDTFCFLIBOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtFCFLibObjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtFCFLibrary
DWG_OBJECT (AMDTFCFLIBRARY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtFCFLibrary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtFormulaUpdateDispatcher
DWG_OBJECT (AMDTFORMULAUPDATEDISPATCHER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtFormulaUpdateDispatcherImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtPartListGroupItem
DWG_OBJECT (AMDTGROUPOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtPartListGroupItemImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtInternalReactor
DWG_OBJECT (AMDTINTERNALREACTOR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtInternalReactor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilter
DWG_OBJECT (AMDTITEMFILTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilterBalloonedOnly
DWG_OBJECT (AMDTITEMFILTERBALLOONEDONLY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterBalloonedOnlyImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilterCustom
DWG_OBJECT (AMDTITEMFILTERCUSTOM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterCustomImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilterParts
DWG_OBJECT (AMDTITEMFILTERPARTS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterPartsImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilterStdParts
DWG_OBJECT (AMDTITEMFILTERSTDPARTS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterStdPartsImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtJointLibObject
DWG_OBJECT (AMDTJOINTLIBOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtJointLibObjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtJointLibrary
DWG_OBJECT (AMDTJOINTLIBRARY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtJointLibrary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNamedAttribute
DWG_OBJECT (AMDTNAMEDATTR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNamedAttributeImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtNote
DWG_ENTITY (AMDTNOTE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtNoteTemplateDB
DWG_OBJECT (AMDTNOTETEMPLATEDB)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtNoteTemplateDBImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilterRange
DWG_OBJECT (AMDTRANGEFLTR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterRangeImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSectionSym
DWG_ENTITY (AMDTSECTIONSYM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtSectionSymLabel
DWG_ENTITY (AMDTSECTIONSYMLABEL)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSectionSymLabelImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmdtItemFilterSheet
DWG_OBJECT (AMDTSHEETFLTR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterSheetImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSurfProcess
DWG_OBJECT (AMDTSURFPROCESS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSurfProcessImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSurfTextLibObject
DWG_OBJECT (AMDTSURFTEXTLIBOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSurfTextLibObjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSurfTextLibrary
DWG_OBJECT (AMDTSURFTEXTLIBRARY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSurfTextLibrary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtSystemAttribute
DWG_OBJECT (AMDTSYSATTR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtSystemAttributeImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtItemFilterView
DWG_OBJECT (AMDTVIEWFLTR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtItemFilterViewImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtWeldingLibObject
DWG_OBJECT (AMDTWELDINGLIBOBJECT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtWeldingLibObjectImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmdtWeldingLibrary
DWG_OBJECT (AMDTWELDINGLIBRARY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmdtWeldingLibrary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmgCamSymDiagram
DWG_ENTITY (AMGCAMSYMDIAGRAM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgCamSymDiagramImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmgCamSymFlatCam
DWG_ENTITY (AMGCAMSYMFLATCAM)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgCamSymFlatCamImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmgCamSymFollower
DWG_ENTITY (AMGCAMSYMFOLLOWER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgCamSymFollowerImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmgCamSymTable
DWG_ENTITY (AMGCAMSYMTABLE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgCamSymTableImpl);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AmgObjPropCfg
DWG_OBJECT (AMGOBJPROPCFG)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgObjPropCfgImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmgSettingsObj
DWG_OBJECT (AMGSETTINGSOBJ)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgSettingsObjImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmiMaster
DWG_OBJECT (AMIMASTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmiMasterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAdBullsEyeCl
DWG_OBJECT (AM_ADCIRCTRLINE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAdBullsEyeClImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcAdLineCl
DWG_OBJECT (AM_ADLINCTRLINE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcAdLineClImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmBaseView
DWG_OBJECT (AM_BASE_VIEW)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmBaseViewImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmBaseViewOr
DWG_OBJECT (AM_BASE_VIEW_ORIENT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmBaseViewOrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmClDflts
DWG_OBJECT (AM_CLDFLTS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmClDfltsImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmDwgMgr
DWG_OBJECT (AM_DRAWING_MGR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmDwgMgrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmDwgMgrName
DWG_OBJECT (AM_DWGMGR_NAME)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmDwgMgrNameImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmDwgDocument
DWG_OBJECT (AM_DWG_DOCUMENT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmDwgDocumentImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmSheet
DWG_OBJECT (AM_DWG_SHEET)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmSheetImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmViewport
DWG_OBJECT (AM_DWG_VIEWPORT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewportImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmGrefAxisDef
DWG_OBJECT (AM_GREF_AXIS)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmGrefAxisDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmGrefPlnDef
DWG_OBJECT (AM_GREF_PLANE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmGrefPlnDefImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmOrthoView
DWG_OBJECT (AM_ORTHO_VIEW)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmOrthoViewImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmOrthoViewOr
DWG_OBJECT (AM_ORTHO_VIEW_ORIENT)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmOrthoViewOrImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmViewDimDiameter
DWG_OBJECT (AM_VIEWDIMDIAMETER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewDimDiameterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmViewDimLinear
DWG_OBJECT (AM_VIEWDIMLINEAR)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewDimLinear);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmViewDimParMap
DWG_OBJECT (AM_VIEWDIMPARMAP)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewDimParMapImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmDwgViewDisplay
DWG_OBJECT (AM_VIEW_DISPLAY)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmDwgViewDisplay);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmSelectViewEntFilter
DWG_OBJECT (AM_VIEW_SELECT_FILTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmSelectViewEntFilterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcDmViewAnnotAdapter
DWG_OBJECT (AM_VWNOTEADAPTER)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcDmViewAnnotAdapterImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// StructBtnState
DWG_OBJECT (CAMSSTRUCTBTNSTATE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (StructBtnStateImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AcImStaticVarManager
DWG_OBJECT (IM_STATIC_MAN)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImStaticVarManagerImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// MApiAmModule
DWG_OBJECT (MAPIAMMODULE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (MApiAmModuleImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmgNewParListFiler
DWG_OBJECT (NEWSTDPARTPARLIST)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgNewParListFiler);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AmgStdPart
DWG_ENTITY (STDPART2D)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AmgStdPart);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AcImSysVar
DWG_OBJECT (SYSTEM_VAR_BASE)
  HANDLE_UNKNOWN_BITS;
  AM_TOP (AcImSysVarImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END
