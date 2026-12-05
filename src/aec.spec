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
 * aec.spec: the specification of the AEC classes, Architecture (ADT, ACA).
 * At first every C++ class level, as method per action, then the objects
 * and entities.
 * Included by aec.c, which has the macros. The structs are in dwg-aec.h.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 */

DWG_AEC_CLASS (ACAECBinRecord)
  SUBCLASS (AcAecBinRecord)
  FIELD_BL (unknown_20, 90);
  FIELD_BL (num_bytes, 91);
  FIELD_BS (unknown_28, 70);
  FIELD_TF (data, _obj->num_bytes, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpObj)
  SUBCLASS (AecImpObj)
  AEC_VERSION (AECImpObj, 1);
  FIELD_T (name, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC2dSectionHatchRegion)
  AEC_BASE (AECImpObj);
  SUBCLASS (Aec2dSectionHatchRegion)
  AEC_VERSION (AEC2dSectionHatchRegion, 1);
  FIELD_BL (index, 0);
  FIELD_BL (apply_to, 0);
  AEC_TOBJ (boundary, AECGeProfile);
  FIELD_BL (num_materials, 0);
  HANDLE_VECTOR (materials, num_materials, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpArray)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpArray)
  AEC_VERSION (AECImpArray, 1);
  FIELD_BL (num_items, 0);
  AEC_OBJVEC (items, num_items, i1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC2dSectionSegmentGroup)
  AEC_BASE (AECImpObj);
  SUBCLASS (Aec2dSectionSegmentGroup)
  AEC_VERSION (AEC2dSectionSegmentGroup, 1);
  FIELD_HANDLE (material, 5, 0);
  AEC_SUB (array_40, AECImpArray);
  AEC_SUB (array_80, AECImpArray);
  AEC_SUB (array_c0, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAbstractTreeNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAbstractTreeNode)
  AEC_VERSION (AECAbstractTreeNode, 1);
  AEC_SUB (children, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAbstractTreeNodeSpace)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAbstractTreeNodeSpace)
  AEC_VERSION (AECAbstractTreeNodeSpace, 1);
  AEC_SUB (array_38, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAnchorToCurveX)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAnchorToCurveX)
  AEC_VERSION (AECAnchorToCurveX, 1);
  FIELD_BD (offset, 40);
  FIELD_BS (from, 71);
  FIELD_BS (to, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAnchorToCurveY)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAnchorToCurveY)
  AEC_VERSION (AECAnchorToCurveY, 1);
  FIELD_BD (offset, 49);
  FIELD_BS (from, 79);
  FIELD_BS (to, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAnchorToCurveZ)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAnchorToCurveZ)
  AEC_VERSION (AECAnchorToCurveZ, 1);
  FIELD_BD (offset, 40);
  FIELD_BS (to, 71);
  FIELD_BS (from, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroupDefNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpAreaGroupDefNode)
  AEC_VERSION (AECImpAreaGroupDefNode, 1);
  FIELD_T (name, 1);
  FIELD_T (description, 2);
  if (_obj->version < 40)
    {
      FIELD_BS (unknown_48, 170);
    }
  FIELD_BS (may_include_area_groups, 171);
  FIELD_HANDLE (proposal_names, 5, 341);
  FIELD_HANDLE (area_group_style, 5, 0);
  FIELD_BL (num_algorithms, 0);
  AEC_T_VECTOR (algorithms, num_algorithms, 3);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAreaGroupDefNode)
  AEC_BASE (AECAbstractTreeNode);
  SUBCLASS (AecAreaGroupDefNode)
  AEC_VERSION (AECAreaGroupDefNode, 1);
  AEC_SUB (unknown_80, AECImpAreaGroupDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAttribute)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecAttribute)
  AEC_VERSION (AECAttribute, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAttributeAecId)
  AEC_BASE (AECAttribute);
  SUBCLASS (AecAttributeAecId)
  AEC_VERSION (AECAttributeAecId, 1);
  FIELD_RC (object_ref_type, 0);
  if (_obj->object_ref_type == 0)
    {
      FIELD_HANDLE (object_ref_target, 4, 0);
    }
  if (_obj->object_ref_type == 1)
    {
      FIELD_HANDLE (object_ref_target_h4, 5, 0);
      FIELD_T (object_ref_handle, 0);
    }
  if (_obj->object_ref_type == 2)
    {
      FIELD_HANDLE (object_ref_target_h5, 4, 0);
      FIELD_HANDLE (object_ref_path, 5, 0);
    }
  if (_obj->object_ref_type == 3)
    {
      FIELD_HANDLE (object_ref_target_h4x, 5, 0);
      FIELD_RC (object_ref_flags, 0);
      FIELD_T (object_ref_handle_x, 0);
      FIELD_HANDLE (object_ref_path_x, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECAttributeUnknown1)
  AEC_BASE (AECAttribute);
  SUBCLASS (AECAttributeUnknown1)
  AEC_VERSION (AECAttributeUnknown1, 1);
  FIELD_BL (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingVerticalComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailingVerticalComponent)
  AEC_VERSION (AECRailingVerticalComponent, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECBaluster)
  AEC_BASE (AECRailingVerticalComponent);
  SUBCLASS (AecBaluster)
  AEC_VERSION (AECBaluster, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECBrepFacets)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecBrepFacets)
  AEC_VERSION (AECBrepFacets, 1);
  FIELD_BL (num_vertices, 0);
  AEC_3BD_VECTOR (vertices, num_vertices, 14);
  FIELD_BL (num_face_data, 0);
  FIELD_VECTOR (face_data, BS, num_face_data, 63);
  FIELD_B (unknown_68, 0);
  if (_obj->unknown_68)
    {
      FIELD_BS (num_unknown_70, 0);
      AEC_REPEAT (_obj->num_unknown_70, unknown_70s, Dwg_AECBrepFacets_unknown_70s, i1)
          FIELD_RC (unknown_70s[i1].unknown_70, 280);
      AEC_END_REPEAT (unknown_70s)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbEntity)
  SUBCLASS (AecDbEntity)
  AEC_VERSION (AECDbEntity, 40);
  AEC_OBJ (imp);
  AEC_OBJ (ext);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbGeo)
  AEC_BASE (AECDbEntity);
  SUBCLASS (AecDbGeo)
  AEC_VERSION (AECDbGeo, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbContour)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbContour, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbObject)
  SUBCLASS (AecDbObject)
  AEC_VERSION (AECDbObject, 40);
  AEC_OBJ (imp);
  AEC_OBJ (ext);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDictRecord)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbDictRecord)
  AEC_VERSION (AECDbDictRecord, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbContourStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbContourStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPoint)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbPoint, 21);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRep)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispRep)
  AEC_VERSION (AECDbDispRep, 2);
  FIELD_B (b70, 70);
  FIELD_HANDLE (disp_props, 5, 340);
  FIELD_T (extended_name, 3);
  FIELD_B (is_background, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewContour)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbViewContour, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPoint)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCDbViewPoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeometryVersionContainer)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeometryVersionContainer)
  AEC_VERSION (AECGeometryVersionContainer, 1);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECGeometryVersionContainer_items, i1)
      FIELD_RC (items[i1].reference_unknown_18, 0);
      FIELD_HANDLE (items[i1].reference_id, 4, 0);
      FIELD_T (items[i1].reference_geometry_version, 0);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpEnt)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpEnt)
  AEC_VERSION (AECImpEnt, 1);
  FIELD_BS (unknown_38, 171);
  if (_obj->version >= 40)
    {
      FIELD_RC (flags, 0);
      if ((_obj->flags & 1) == 0)
        {
          FIELD_B (unknown_3a, 0);
          AEC_ECS (scaling_extents);
        }
      if (_obj->version >= 50)
        {
          AEC_TOBJ (unknown_48, AECClassificationArray);
        }
      if ((_obj->flags & 2) != 0)
        {
          AEC_SUB (geometry_version_container, AECGeometryVersionContainer);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpGeo)
  AEC_BASE (AECImpEnt);
  SUBCLASS (AecImpGeo)
  AEC_VERSION (AECImpGeo, 1);
  AEC_ECS (ecs);
  if (_obj->version >= 60)
    {
      FIELD_T (unknown_d8, 0);
    }
  FIELD_HANDLE (h360, 3, 360);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpContour)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AeccImpContour)
  FIELD_BS (contour_version, 170);
  if (aec_version == 20)
    {
      FIELD_B (unknown_r20, 0);
    }
  FIELD_BL (is_closed, 0);
  FIELD_BD (elevation, 0);
  FIELD_BL (num_vertices, 0);
  AEC_2RD_VECTOR (vertices, num_vertices, 0);
  FIELD_BL (num_label_locations, 0);
  AEC_3BD_VECTOR (label_locations, num_label_locations, 0);
  if ((_obj->is_closed & 0x30) != 0)
    {
      FIELD_2RD (unknown_118, 0);
    }
  if ((_obj->is_closed & 0xfffffefe) == 0x38 || _obj->is_closed == 0x13c || _obj->is_closed == 0x13d)
    {
      FIELD_2RD (unknown_128, 0);
    }
  FIELD_HANDLE (contour_style, 5, 0);
  AEC_ECS (unknown_150);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDictRecord)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpDictRecord)
  AEC_VERSION (AECImpDictRecord, 1);
  if (_obj->version >= 2)
    {
      FIELD_T (description, 3);
    }
  if (_obj->version >= 50)
    {
      AEC_TOBJ (classifications, AECClassificationArray);
      FIELD_RC (flags, 0);
    }
  else
    {
      if (_obj->version >= 40)
        {
          FIELD_BL (num_classification_defs, 0);
          HANDLE_VECTOR (classification_defs, num_classification_defs, 5, 0);
          FIELD_BL (num_classification_ids, 0);
          HANDLE_VECTOR (classification_ids, num_classification_ids, 5, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpContourStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AeccImpContourStyle)
  AEC_VERSION (AECCImpContourStyle, 1);
  FIELD_T (unknown_58, 0);
  FIELD_T (unknown_60, 0);
  FIELD_T (unknown_68, 0);
  FIELD_BD (label_offset, 0);
  FIELD_BD (line_width, 0);
  FIELD_BD (text_height, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BS (text_color, 0);
  FIELD_BS (unknown_92, 0);
  FIELD_BS (unknown_94, 0);
  FIELD_BS (contour_display, 0);
  FIELD_BS (unknown_98, 0);
  FIELD_BS (unknown_9a, 0);
  FIELD_BS (is_break_contour_for_label, 0);
  FIELD_BL (label_orientation, 0);
  FIELD_BL (border_type, 0);
  FIELD_BL (precision, 0);
  FIELD_BL (smoothing_val, 0);
  FIELD_BL (readability, 0);
  FIELD_BL (unknown_b4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPoint)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AeccImpPoint)
  AEC_VERSION (AECCImpPoint, 1);
  FIELD_BL (number, 0);
  FIELD_3BD (unknown_f0, 0);
  FIELD_T (unknown_108, 0);
  FIELD_T (unknown_110, 0);
  FIELD_T (unknown_118, 0);
  FIELD_B (is_raw_description, 0);
  FIELD_T (unknown_128, 0);
  FIELD_T (unknown_130, 0);
  FIELD_T (unknown_138, 0);
  FIELD_3BD (unknown_140, 0);
  FIELD_B (is_point_marker, 0);
  FIELD_B (unknown_159, 0);
  FIELD_BS (marker, 0);
  FIELD_BD (marker_size, 0);
  FIELD_T (unknown_168, 0);
  FIELD_BD (text_size, 0);
  FIELD_B (is_number_visible, 0);
  FIELD_B (is_elevation_visible, 0);
  FIELD_B (is_description_visible, 0);
  FIELD_BS (number_color, 0);
  FIELD_BS (elevation_color, 0);
  FIELD_BS (descr_color, 0);
  FIELD_B (is_auto_leader, 0);
  FIELD_BD (text_rotation, 0);
  FIELD_B (is_align_marker_with_text, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCViewGrade)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AECCViewGrade, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECClassificationArray)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecClassificationArray)
  AEC_VERSION (AECClassificationArray, 1);
  FIELD_BL (num_vec_38, 0);
  HANDLE_VECTOR (vec_38, num_vec_38, 5, 0);
  FIELD_BL (num_vec_50, 0);
  HANDLE_VECTOR (vec_50, num_vec_50, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpTree)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpTree)
  AEC_VERSION (AECImpTree, 1);
  FIELD_RC (unknown_38, 0);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECClassificationTree)
  AEC_BASE (AECImpTree);
  SUBCLASS (AecClassificationTree)
  AEC_VERSION (AECClassificationTree, 1);
  FIELD_HANDLE (item, 5, 0);
  FIELD_RC (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECContentBlock)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecContentBlock)
  AEC_VERSION (AECContentBlock, 1);
  FIELD_T (t2, 2);
  FIELD_BL (bl90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDispComp)
  AEC_VERSION (AECDispComp, 1);
  FIELD_B (b70, 70);
  FIELD_B (b71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispCompEnt)
  AEC_BASE (AECDispComp);
  SUBCLASS (AecDispCompEnt)
  AEC_VERSION (AECDispCompEnt, 1);
  FIELD_B (is_visible, 71);
  FIELD_HANDLE (layer, 5, 340);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 62);
    }
  else
    {
      FIELD_BS (color_index, 62);
    }
  FIELD_HANDLE (linetype, 5, 341);
  FIELD_BS (line_weight, 173);
  FIELD_BD (lt_scale, 40);
  FIELD_BS (plot_style_name_type, 174);
  FIELD_HANDLE (plot_style, 5, 342);
  if (_obj->version >= 40)
    {
      FIELD_BS (unknown_a8, 0);
    }
  if (_obj->version >= 70)
    {
      FIELD_BL (material_flags, 0);
      FIELD_T (unknown_b0, 0);
      FIELD_BL (layer_key_id, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomOpeningBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecCustomOpeningBlock)
  AEC_VERSION (AECCustomOpeningBlock, 40);
  FIELD_HANDLE (block, 5, 0);
  FIELD_BS (x_position, 71);
  FIELD_3BD (insertion_offset, 15);
  FIELD_RC (display_option, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomDoorBlock)
  AEC_BASE (AECCustomOpeningBlock);
  SUBCLASS (AecCustomDoorBlock)
  AEC_VERSION (AECCustomDoorBlock, 40);
  FIELD_RCd (block_position, 71);
  FIELD_RCd (single_index, 72);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayoutNode)
  AEC_VERSION (AECLayoutNode, 1);
  FIELD_BL (bl90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomGridNode)
  AEC_BASE (AECLayoutNode);
  SUBCLASS (AecCustomGridNode)
  AEC_VERSION (AECCustomGridNode, 1);
  FIELD_BS (type, 70);
  if (_obj->type == 2)
    {
      FIELD_BS (num_segments, 90);
      AEC_REPEAT (_obj->num_segments, segments, Dwg_AECCustomGridNode_segments, i1)
          FIELD_BL (segments[i1].segment, 91);
      AEC_END_REPEAT (segments)
      FIELD_BL (num_params, 0);
      FIELD_VECTOR (params, BD, num_params, 40);
    }
  else
    {
      FIELD_BL (single_segment, 91);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomMemberBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecCustomMemberBlock)
  AEC_VERSION (AECCustomMemberBlock, 1);
  FIELD_HANDLE (block, 5, 341);
  FIELD_BS (position_flags, 71);
  FIELD_3BD (insertion_offset, 15);
  FIELD_BD (start_offset_x, 40);
  FIELD_BD (end_offset_x, 41);
  FIELD_BD (space_between, 42);
  if (_obj->version >= 40)
    {
      FIELD_RC (display_condition, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_RC (operation_type, 0);
      FIELD_BS (num_unknown_110, 0);
      AEC_REPEAT (_obj->num_unknown_110, unknown_110, Dwg_AECCustomMemberBlock_unknown_110, i1)
          FIELD_BL (unknown_110[i1].unknown_110_item, 0);
      AEC_END_REPEAT (unknown_110)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomOpenFillerBlock)
  AEC_BASE (AECCustomOpeningBlock);
  SUBCLASS (AecCustomOpenFillerBlock)
  AEC_VERSION (AECCustomOpenFillerBlock, 1);
  FIELD_RC (block_position, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomRailingRepresentation)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecCustomRailingRepresentation)
  AEC_VERSION (AECCustomRailingRepresentation, 1);
  FIELD_BL (x_position, 90);
  FIELD_BS (is_baluster_component, 72);
  FIELD_RC (attach_to, 281);
  FIELD_BS (selection_start, 73);
  FIELD_BS (selection_end, 74);
  FIELD_BD (z_rotation, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomRailingBlock)
  AEC_BASE (AECCustomRailingRepresentation);
  SUBCLASS (AecCustomRailingBlock)
  AEC_VERSION (AECCustomRailingBlock, 1);
  FIELD_HANDLE (block, 5, 0);
  FIELD_3BD (insertion_point, 15);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomRailingProfile)
  AEC_BASE (AECCustomRailingRepresentation);
  SUBCLASS (AecCustomRailingProfile)
  AEC_VERSION (AECCustomRailingProfile, 1);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_2RD (insertion_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCustomWindowBlock)
  AEC_BASE (AECCustomOpeningBlock);
  SUBCLASS (AecCustomWindowBlock)
  AEC_VERSION (AECCustomWindowBlock, 1);
  FIELD_RCd (block_position, 71);
  FIELD_RCd (single_index, 72);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDb2dSection)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDb2dSection)
  AEC_VERSION (AECDb2dSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDb2dSectionStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDb2dSectionStyle)
  AEC_VERSION (AECDb2dSectionStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchor)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbAnchor)
  AEC_VERSION (AECDbAnchor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToRef)
  AEC_BASE (AECDbAnchor);
  SUBCLASS (AecDbAnchorToRef)
  AEC_VERSION (AECDbAnchorToRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToLayoutNode)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToLayoutNode)
  AEC_VERSION (AECDbAnchorEntToLayoutNode, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorLeadEntToNode)
  AEC_BASE (AECDbAnchorEntToLayoutNode);
  SUBCLASS (AecDbAnchorLeadEntToNode)
  AEC_VERSION (AECDbAnchorLeadEntToNode, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorBubToColumnGrid)
  AEC_BASE (AECDbAnchorLeadEntToNode);
  SUBCLASS (AecDbAnchorBubToColumnGrid)
  AEC_VERSION (AECDbAnchorBubToColumnGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToCurve)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToCurve)
  AEC_VERSION (AECDbAnchorEntToCurve, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToEnt)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToEnt)
  AEC_VERSION (AECDbAnchorEntToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToGridAssembly)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorEntToGridAssembly)
  AEC_VERSION (AECDbAnchorEntToGridAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToLayoutCell)
  AEC_BASE (AECDbAnchorEntToLayoutNode);
  SUBCLASS (AecDbAnchorEntToLayoutCell)
  AEC_VERSION (AECDbAnchorEntToLayoutCell, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToLayoutVolume)
  AEC_BASE (AECDbAnchorEntToLayoutCell);
  SUBCLASS (AecDbAnchorEntToLayoutVolume)
  AEC_VERSION (AECDbAnchorEntToLayoutVolume, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToStairLanding)
  AEC_BASE (AECDbAnchorEntToCurve);
  SUBCLASS (AecDbAnchorEntToStairLanding)
  AEC_VERSION (AECDbAnchorEntToStairLanding, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorEntToWall)
  AEC_BASE (AECDbAnchorEntToCurve);
  SUBCLASS (AecDbAnchorEntToWall)
  AEC_VERSION (AECDbAnchorEntToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorTagToEnt)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorTagToEnt)
  AEC_VERSION (AECDbAnchorTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorExtendedTagToEnt)
  AEC_BASE (AECDbAnchorTagToEnt);
  SUBCLASS (AecDbAnchorExtendedTagToEnt)
  AEC_VERSION (AECDbAnchorExtendedTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorRailing)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorRailing)
  AEC_VERSION (AECDbAnchorRailing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorFreeRailingToStair)
  AEC_BASE (AECDbAnchorRailing);
  SUBCLASS (AecDbAnchorFreeRailingToStair)
  AEC_VERSION (AECDbAnchorFreeRailingToStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorMVBToUCS)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorMVBToUCS)
  AEC_VERSION (AECDbAnchorMVBToUCS, 1);
  if (_obj->version > 60)
    {
      FIELD_B (unknown_48, 0);
      FIELD_BD (unknown_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorOpeningBaseToWall)
  AEC_BASE (AECDbAnchorEntToWall);
  SUBCLASS (AecDbAnchorOpeningBaseToWall)
  AEC_VERSION (AECDbAnchorOpeningBaseToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorPointToEnt)
  AEC_BASE (AECDbAnchorEntToEnt);
  SUBCLASS (AecDbAnchorPointToEnt)
  AEC_VERSION (AECDbAnchorPointToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorRailingToObjects)
  AEC_BASE (AECDbAnchorRailing);
  SUBCLASS (AecDbAnchorRailingToObjects)
  AEC_VERSION (AECDbAnchorRailingToObjects, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorRailingToStair)
  AEC_BASE (AECDbAnchorRailing);
  SUBCLASS (AecDbAnchorRailingToStair)
  AEC_VERSION (AECDbAnchorRailingToStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToNRef)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorToNRef)
  AEC_VERSION (AECDbAnchorToNRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToRefFreeTrans)
  AEC_BASE (AECDbAnchorToRef);
  SUBCLASS (AecDbAnchorToRefFreeTrans)
  AEC_VERSION (AECDbAnchorToRefFreeTrans, 1);
  AEC_ECS (unknown_48);
  AEC_ECS (unknown_a8);
  FIELD_HANDLE (unknown_108, 5, 0);
  FIELD_B (b280, 280);
  FIELD_B (b280_2, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToRefFreeTransOpening)
  AEC_BASE (AECDbAnchorToRefFreeTrans);
  SUBCLASS (AecDbAnchorToRefFreeTransOpening)
  AEC_VERSION (AECDbAnchorToRefFreeTransOpening, 1);
  FIELD_B (b280, 280);
  FIELD_B (b281, 281);
  FIELD_B (b282, 282);
  FIELD_HANDLE (h340, 4, 340);
  FIELD_B (b283, 283);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorToSpaceBoundary)
  AEC_BASE (AECDbAnchorEntToCurve);
  SUBCLASS (AecDbAnchorToSpaceBoundary)
  AEC_VERSION (AECDbAnchorToSpaceBoundary, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAnchorWinAssemblyToWall)
  AEC_BASE (AECDbAnchorOpeningBaseToWall);
  SUBCLASS (AecDbAnchorWinAssemblyToWall)
  AEC_VERSION (AECDbAnchorWinAssemblyToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbArea)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbArea)
  AEC_VERSION (AECDbArea, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaGroup)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbAreaGroup)
  AEC_VERSION (AECDbAreaGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaGroupDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaGroupDef)
  AEC_VERSION (AECDbAreaGroupDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaGroupStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaGroupStyle)
  AEC_VERSION (AECDbAreaGroupStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaModifier)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaModifier)
  AEC_VERSION (AECDbAreaModifier, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaProposalNames)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaProposalNames)
  AEC_VERSION (AECDbAreaProposalNames, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbAreaStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbAreaStyle)
  AEC_VERSION (AECDbAreaStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutTool)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbLayoutTool)
  AEC_VERSION (AECDbLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClipVol)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbClipVol)
  AEC_VERSION (AECDbClipVol, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBdgElevLine)
  AEC_BASE (AECDbClipVol);
  SUBCLASS (AecDbBdgElevLine)
  AEC_VERSION (AECDbBdgElevLine, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClipVolRes)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbClipVolRes)
  AEC_VERSION (AECDbClipVolRes, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBdgSection)
  AEC_BASE (AECDbClipVolRes);
  SUBCLASS (AecDbBdgSection)
  AEC_VERSION (AECDbBdgSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBdgSectionLine)
  AEC_BASE (AECDbClipVol);
  SUBCLASS (AecDbBdgSectionLine)
  AEC_VERSION (AECDbBdgSectionLine, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBlockRef)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbBlockRef)
  AEC_VERSION (AECDbBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBlockRefPath)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbBlockRefPath)
  AEC_VERSION (AECDbBlockRefPath, 1);
  FIELD_BL (num_path, 0);
  AEC_REPEAT (_obj->num_path, path, Dwg_AECDbBlockRefPath_path, i1)
      FIELD_RC (path[i1].reference_type, 0);
      if (_obj->path[i1].reference_type == 0)
        {
          FIELD_HANDLE (path[i1].reference_target, 4, 0);
        }
      if (_obj->path[i1].reference_type == 1)
        {
          FIELD_HANDLE (path[i1].reference_target_h4, 5, 0);
          FIELD_T (path[i1].reference_handle, 0);
        }
      if (_obj->path[i1].reference_type == 2)
        {
          FIELD_HANDLE (path[i1].reference_target_h5, 4, 0);
          FIELD_HANDLE (path[i1].reference_path, 5, 0);
        }
      if (_obj->path[i1].reference_type == 3)
        {
          FIELD_HANDLE (path[i1].reference_target_h4x, 5, 0);
          FIELD_RC (path[i1].reference_flags, 0);
          FIELD_T (path[i1].reference_handle_x, 0);
          FIELD_HANDLE (path[i1].reference_path_x, 5, 0);
        }
  AEC_END_REPEAT (path)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbBlockRefPathDictRec)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbBlockRefPathDictRec)
  AEC_VERSION (AECDbBlockRefPathDictRec, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCamera)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbCamera)
  AEC_VERSION (AECDbCamera, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCellLayoutTool)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbCellLayoutTool)
  AEC_VERSION (AECDbCellLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutGrid2d)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbLayoutGrid2d)
  AEC_VERSION (AECDbLayoutGrid2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCeilingGrid)
  AEC_BASE (AECDbLayoutGrid2d);
  SUBCLASS (AecDbCeilingGrid)
  AEC_VERSION (AECDbCeilingGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClassificationDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbClassificationDef)
  AEC_VERSION (AECDbClassificationDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbClassificationSystemDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbClassificationSystemDef)
  AEC_VERSION (AECDbClassificationSystemDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCleanupGroupDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbCleanupGroupDef)
  AEC_VERSION (AECDbCleanupGroupDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbColumnGrid)
  AEC_BASE (AECDbLayoutGrid2d);
  SUBCLASS (AecDbColumnGrid)
  AEC_VERSION (AECDbColumnGrid, 1);
  if (_obj->version > 60)
    {
      FIELD_B (unknown_70, 0);
      FIELD_BS (unknown_c4, 0);
      FIELD_B (unknown_71, 0);
      FIELD_B (unknown_72, 0);
      FIELD_B (unknown_73, 0);
      FIELD_B (unknown_74, 0);
      FIELD_B (unknown_75, 0);
      FIELD_B (unknown_76, 0);
      FIELD_BD (unknown_80, 0);
      FIELD_BD (unknown_88, 0);
      FIELD_BD (unknown_90, 0);
      FIELD_T (unknown_98, 0);
      FIELD_B (unknown_77, 0);
      FIELD_T (unknown_a0, 0);
      FIELD_BS (unknown_c0, 0);
      FIELD_BS (unknown_c2, 0);
      FIELD_T (unknown_a8, 0);
      FIELD_T (unknown_b0, 0);
      FIELD_T (unknown_b8, 0);
      FIELD_B (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbContour)
  SUBCLASS (AecDbContour)
  FIELD_BS (unknown_20, 0);
  FIELD_BS (unknown_22, 0);
  FIELD_BS (unknown_24, 0);
  FIELD_HANDLE (unknown_28, 5, 0);
  FIELD_BL (unknown_30, 0);
  FIELD_BL (data_size, 0);
  FIELD_TF (data, _obj->data_size, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbGridAssembly)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbGridAssembly)
  AEC_VERSION (AECDbGridAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallLayout)
  AEC_BASE (AECDbGridAssembly);
  SUBCLASS (AecDbCurtainWallLayout)
  AEC_VERSION (AECDbCurtainWallLayout, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbGridAssemblyStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbGridAssemblyStyle)
  AEC_VERSION (AECDbGridAssemblyStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallLayoutStyle)
  AEC_BASE (AECDbGridAssemblyStyle);
  SUBCLASS (AecDbCurtainWallLayoutStyle)
  AEC_VERSION (AECDbCurtainWallLayoutStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallUnit)
  AEC_BASE (AECDbGridAssembly);
  SUBCLASS (AecDbCurtainWallUnit)
  AEC_VERSION (AECDbCurtainWallUnit, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbCurtainWallUnitStyle)
  AEC_BASE (AECDbGridAssemblyStyle);
  SUBCLASS (AecDbCurtainWallUnitStyle)
  AEC_VERSION (AECDbCurtainWallUnitStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDcContent)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDcContent)
  AEC_VERSION (AECDbDcContent, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDimensionGroup)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbDimensionGroup)
  AEC_VERSION (AECDbDimensionGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDimensionGroupOverride)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDimensionGroupOverride)
  AEC_VERSION (AECDbDimensionGroupOverride, 1);
  FIELD_BL (num_chains, 0);
  AEC_REPEAT (_obj->num_chains, chains, Dwg_AECDbDimensionGroupOverride_chains, i1)
      FIELD_BS (chains[i1].chain_index, 0);
      FIELD_BL (chains[i1].num_overrides, 0);
      AEC_REPEAT (_obj->chains[i1].num_overrides, chains[i1].overrides, Dwg_AECDbDimensionGroupOverride_overrides, i2)
          AEC_OBJ (chains[i1].overrides[i2].override_key);
          AEC_OBJ (chains[i1].overrides[i2].override_value);
      AEC_END_REPEAT (chains[i1].overrides)
  AEC_END_REPEAT (chains)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDimensionStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDimensionStyle)
  AEC_VERSION (AECDbDimensionStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispProps)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispProps)
  AEC_VERSION (AECDbDispProps, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispProps2dSection)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispProps2dSection)
  AEC_VERSION (AECDbDispProps2dSection, 40);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  AEC_SUB (array_c8, AECImpArray);
  FIELD_BS (is_use3d_body_component_for_by_material_linework, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsProfileBased)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsProfileBased)
  AEC_VERSION (AECDbDispPropsProfileBased, 1);
  FIELD_BD (bd40, 40);
  AEC_SUB (array_50, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsArea)
  AEC_BASE (AECDbDispPropsProfileBased);
  SUBCLASS (AecDbDispPropsArea)
  AEC_VERSION (AECDbDispPropsArea, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsAreaDecomposed)
  AEC_BASE (AECDbDispPropsProfileBased);
  SUBCLASS (AecDbDispPropsAreaDecomposed)
  AEC_VERSION (AECDbDispPropsAreaDecomposed, 1);
  FIELD_T (t1, 1);
  FIELD_T (tag_prefix, 2);
  FIELD_B (explode_result, 280);
  FIELD_HANDLE (tag_text_style, 5, 340);
  FIELD_HANDLE (dimension_text_style, 5, 341);
  FIELD_BD (tag_height, 40);
  FIELD_BD (dimension_height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsAreaGroup)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsAreaGroup)
  AEC_VERSION (AECDbDispPropsAreaGroup, 1);
  AEC_SUB (components, AECImpArray);
  if (_obj->version >= 40)
    {
      FIELD_3BD (width_3bd, 0);
      FIELD_B (use_display_scale, 281);
    }
  else
    {
      FIELD_BD (width, 40);
      FIELD_BD (height, 41);
    }
  FIELD_HANDLE (text_style, 5, 340);
  FIELD_BD (text_height, 42);
  FIELD_B (draw_all_areas, 280);
  if (_obj->version < 40)
    {
      FIELD_B (use_display_scale_r30, 281);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsCamera)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsCamera)
  AEC_VERSION (AECDbDispPropsCamera, 1);
  FIELD_BD (marker_size_minimized, 40);
  AEC_SUB (array_50, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsClipVol)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsClipVol)
  AEC_VERSION (AECDbDispPropsClipVol, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsClipVolResSubDiv)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsClipVolResSubDiv)
  AEC_VERSION (AECDbDispPropsClipVolResSubDiv, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDimGroup)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDimGroup)
  AEC_VERSION (AECDbDispPropsDimGroup, 1);
  AEC_SUB (display_components, AECImpArray);
  FIELD_HANDLE (dim_style, 5, 340);
  FIELD_B (is_fixed_distance_between_chains, 68);
  FIELD_BL (num_chain_offsets, 0);
  FIELD_VECTOR (chain_offsets, BD, num_chain_offsets, 40);
  FIELD_BD (extension_line_length, 41);
  FIELD_B (is_show_height_of_openings, 69);
  FIELD_BL (num_chain_settings, 0);
  AEC_REPEAT (_obj->num_chain_settings, chain_settings, Dwg_AECDbDispPropsDimGroup_chain_settings, i1)
      FIELD_BL (chain_settings[i1].num_chain_setting_flags, 0);
      AEC_T_VECTOR (chain_settings[i1].chain_setting_flags, chain_settings[i1].num_chain_setting_flags, 1);
  AEC_END_REPEAT (chain_settings)
  if (_obj->version < 40)
    {
      FIELD_BL (num_removed_chains, 0);
      AEC_REPEAT (_obj->num_removed_chains, removed_chains, Dwg_AECDbDispPropsDimGroup_removed_chains, i1)
          FIELD_BL (removed_chains[i1].num_removed_points, 0);
          AEC_REPEAT (_obj->removed_chains[i1].num_removed_points, removed_chains[i1].removed_points, Dwg_AECDbDispPropsDimGroup_removed_points, i2)
              FIELD_3BD (removed_chains[i1].removed_points[i2].removed_point_location, 10);
              FIELD_BL (removed_chains[i1].removed_points[i2].removed_point_type, 91);
              FIELD_BL (removed_chains[i1].removed_points[i2].removed_point_category, 92);
              FIELD_BL (removed_chains[i1].removed_points[i2].removed_point_index, 93);
              FIELD_T (removed_chains[i1].removed_points[i2].removed_point_group, 1);
              FIELD_HANDLE (removed_chains[i1].removed_points[i2].removed_point_primary_object, 4, 330);
              FIELD_HANDLE (removed_chains[i1].removed_points[i2].removed_point_secondary_object, 4, 331);
              FIELD_BS (removed_chains[i1].removed_points[i2].removed_point_tag, 94);
          AEC_END_REPEAT (removed_chains[i1].removed_points)
      AEC_END_REPEAT (removed_chains)
      FIELD_BL (num_moved_chains, 0);
      AEC_REPEAT (_obj->num_moved_chains, moved_chains, Dwg_AECDbDispPropsDimGroup_moved_chains, i1)
          FIELD_BL (moved_chains[i1].num_moved_points, 0);
          AEC_REPEAT (_obj->moved_chains[i1].num_moved_points, moved_chains[i1].moved_points, Dwg_AECDbDispPropsDimGroup_moved_points, i2)
              FIELD_3BD (moved_chains[i1].moved_points[i2].moved_point_location, 10);
              FIELD_BL (moved_chains[i1].moved_points[i2].moved_point_type, 91);
              FIELD_BL (moved_chains[i1].moved_points[i2].moved_point_category, 92);
              FIELD_BL (moved_chains[i1].moved_points[i2].moved_point_index, 93);
              FIELD_T (moved_chains[i1].moved_points[i2].moved_point_group, 1);
              FIELD_HANDLE (moved_chains[i1].moved_points[i2].moved_point_primary_object, 4, 330);
              FIELD_HANDLE (moved_chains[i1].moved_points[i2].moved_point_secondary_object, 4, 331);
              FIELD_BS (moved_chains[i1].moved_points[i2].moved_point_tag, 94);
          AEC_END_REPEAT (moved_chains[i1].moved_points)
      AEC_END_REPEAT (moved_chains)
      FIELD_BL (num_moved_index_chains, 0);
      AEC_REPEAT (_obj->num_moved_index_chains, moved_index_chains, Dwg_AECDbDispPropsDimGroup_moved_index_chains, i1)
          FIELD_BL (moved_index_chains[i1].num_moved_point_indices, 0);
          FIELD_VECTOR (moved_index_chains[i1].moved_point_indices, BL, moved_index_chains[i1].num_moved_point_indices, 0);
      AEC_END_REPEAT (moved_index_chains)
      FIELD_BL (num_offset_chains, 0);
      AEC_REPEAT (_obj->num_offset_chains, offset_chains, Dwg_AECDbDispPropsDimGroup_offset_chains, i1)
          FIELD_BL (offset_chains[i1].num_ext_line_offsets, 0);
          AEC_3BD_VECTOR (offset_chains[i1].ext_line_offsets, offset_chains[i1].num_ext_line_offsets, 0);
      AEC_END_REPEAT (offset_chains)
    }
  FIELD_B (is_use_fixed_length_extension_lines, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDisplayTheme)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDisplayTheme)
  AEC_VERSION (AECDbDispPropsDisplayTheme, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningBase)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsOpeningBase)
  AEC_VERSION (AECDbDispPropsOpeningBase, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_RC (is_container_cut_plane_used, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoor)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsDoor)
  AEC_VERSION (AECDbDispPropsDoor, 1);
  AEC_SUB (unknown_98, AECImpArray);
  FIELD_RC (flags, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
  if (_obj->version >= 40)
    {
      AEC_SUB (muntins_blocks, AECImpArray);
      if ((_obj->flags & 16) == 0)
        {
          AEC_SUB (unknown_128, AECImpArray);
          AEC_SUB (unknown_168, AECImpArray);
        }
      FIELD_BD (arrow_head_size, 0);
      FIELD_BD (arrow_offset, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorNominal)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsDoorNominal)
  AEC_VERSION (AECDbDispPropsDoorNominal, 1);
  AEC_SUB (array_98, AECImpArray);
  if (_obj->version >= 40)
    {
      AEC_SUB (array_d8, AECImpArray);
      AEC_SUB (array_118, AECImpArray);
    }
  FIELD_RC (flags, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
  if (_obj->version >= 40)
    {
      FIELD_BD (arrow_head_size, 0);
      FIELD_BD (arrow_offset, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorPlanGer)
  AEC_BASE (AECDbDispPropsDoor);
  SUBCLASS (AecDbDispPropsDoorPlanGer)
  AEC_VERSION (AECDbDispPropsDoorPlanGer, 40);
  FIELD_RC (num_bifold_chains, 280);
  FIELD_RC (num_double_bifold_chains, 281);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorPlan100)
  AEC_BASE (AECDbDispPropsDoorPlanGer);
  AEC_VERSION (AECDbDispPropsDoorPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorPlan50)
  AEC_BASE (AECDbDispPropsDoorPlanGer);
  AEC_VERSION (AECDbDispPropsDoorPlan50, 40);
  FIELD_RC (frame_display_type, 71);
  FIELD_BD (a_extenstion, 40);
  FIELD_BD (b_extenstion, 41);
  FIELD_B (is_draw_panel_as_single_line, 0);
  FIELD_BD (width_extension, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorThresholdPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDoorThresholdPlan)
  AEC_VERSION (AECDbDispPropsDoorThresholdPlan, 40);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (swing_extension, 40);
  FIELD_BD (other_extension, 41);
  FIELD_BD (swing_depth, 42);
  FIELD_BD (other_depth, 43);
  AEC_SUB (array_78, AECImpArray);
  AEC_SUB (array_b8, AECImpArray);
  FIELD_RC (is_container_cut_plane_used, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsDoorThresholdSymbolPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsDoorThresholdSymbolPlan)
  AEC_VERSION (AECDbDispPropsDoorThresholdSymbolPlan, 1);
  AEC_OBJ (obj_48);
  FIELD_RC (threshold_symbol, 0);
  FIELD_BD (symbol_constant_x, 0);
  FIELD_BD (symbol_constant_y, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsEditInPlaceProfile)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsEditInPlaceProfile)
  AEC_VERSION (AECDbDispPropsEditInPlaceProfile, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsEnt)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsEnt)
  AEC_VERSION (AECDbDispPropsEnt, 1);
  AEC_OBJ (obj_48);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsEntRef)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsEntRef)
  AEC_VERSION (AECDbDispPropsEntRef, 1);
  FIELD_BD (bd40, 40);
  AEC_SUB (array_50, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsGridAssemblyModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsGridAssemblyModel)
  AEC_VERSION (AECDbDispPropsGridAssemblyModel, 40);
  FIELD_BS (is_mitres_at_frame_corners_shown, 0);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BD (cell_marker_size, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsGridAssemblyPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsGridAssemblyPlan)
  AEC_VERSION (AECDbDispPropsGridAssemblyPlan, 1);
  FIELD_BS (flags, 70);
  AEC_SUB (display_components, AECImpArray);
  AEC_SUB (custom_display_components, AECImpArray);
  AEC_SUB (hatch_components, AECImpArray);
  FIELD_BL (num_cut_plane_heights, 0);
  FIELD_VECTOR (cut_plane_heights, BD, num_cut_plane_heights, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsLayoutCurve)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsLayoutCurve)
  AEC_VERSION (AECDbDispPropsLayoutCurve, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_BD (bd40, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsLayoutGrid2d)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsLayoutGrid2d)
  AEC_VERSION (AECDbDispPropsLayoutGrid2d, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_BD (node_radius, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsLayoutGrid3d)
  AEC_BASE (AECDbDispPropsLayoutGrid2d);
  SUBCLASS (AecDbDispPropsLayoutGrid3d)
  AEC_VERSION (AECDbDispPropsLayoutGrid3d, 1);
  AEC_SUB (array_98, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMaskBlock)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMaskBlock)
  AEC_VERSION (AECDbDispPropsMaskBlock, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassElem)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMassElem)
  AEC_VERSION (AECDbDispPropsMassElem, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassElemPlanCommon)
  AEC_BASE (AECDbDispPropsMassElem);
  SUBCLASS (AecDbDispPropsMassElemPlanCommon)
  AEC_VERSION (AECDbDispPropsMassElemPlanCommon, 40);
  AEC_SUB (array_90, AECImpArray);
  FIELD_BD (cut_height, 40);
  FIELD_RC (unknown_d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassGroup)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMassGroup)
  AEC_VERSION (AECDbDispPropsMassGroup, 1);
  FIELD_BD (marker_size, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMassGroupPlanCommon)
  AEC_BASE (AECDbDispPropsMassGroup);
  SUBCLASS (AecDbDispPropsMassGroupPlanCommon)
  AEC_VERSION (AECDbDispPropsMassGroupPlanCommon, 40);
  AEC_SUB (array_98, AECImpArray);
  FIELD_BD (cut_height, 40);
  FIELD_RC (unknown_e0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsMaterial)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsMaterial)
  AEC_VERSION (AECDbDispPropsMaterial, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BL (shp_flags, 0);
  FIELD_HANDLE (render_material, 5, 0);
  FIELD_HANDLE (cut_surface_material, 5, 0);
  FIELD_HANDLE (sectioned_body_material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpening)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsOpening)
  AEC_VERSION (AECDbDispPropsOpening, 1);
  AEC_SUB (array_98, AECImpArray);
  if (_obj->version >= 40)
    {
      FIELD_RC (plan_components_status, 0);
      if ((_obj->plan_components_status & 1) == 0)
        {
          AEC_SUB (array_e0, AECImpArray);
          FIELD_RC (fill_type, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningPlanCommon)
  AEC_BASE (AECDbDispPropsOpening);
  SUBCLASS (AecDbDispPropsOpeningPlanCommon)
  AEC_VERSION (AECDbDispPropsOpeningPlanCommon, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningPlanCommonHatched)
  AEC_BASE (AECDbDispPropsOpeningPlanCommon);
  SUBCLASS (AecDbDispPropsOpeningPlanCommonHatched)
  AEC_VERSION (AECDbDispPropsOpeningPlanCommonHatched, 1);
  FIELD_RC (rc71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsOpeningSillPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsOpeningSillPlan)
  AEC_VERSION (AECDbDispPropsOpeningSillPlan, 1);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (sill_a_extension, 40);
  FIELD_BD (sill_b_extension, 41);
  FIELD_BD (sill_a_depth, 42);
  FIELD_BD (sill_b_depth, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsPolygonModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsPolygonModel)
  AEC_VERSION (AECDbDispPropsPolygonModel, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsPolygonTrueColour)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsPolygonTrueColour)
  AEC_VERSION (AECDbDispPropsPolygonTrueColour, 1);
  FIELD_RC (exterior_fill_color_red, 0);
  FIELD_RC (exterior_fill_color_green, 0);
  FIELD_RC (exterior_fill_color_blue, 0);
  FIELD_RC (interior_fill_color_red, 0);
  FIELD_RC (interior_fill_color_green, 0);
  FIELD_RC (interior_fill_color_blue, 0);
  FIELD_BS (exterior_fill_type, 0);
  FIELD_BS (interior_fill_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsRailingModel)
  AEC_VERSION (AECDbDispPropsRailingModel, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (custom_blocks, AECImpArray);
  FIELD_RC (flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsRailingPlan)
  AEC_VERSION (AECDbDispPropsRailingPlan, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BD (elevation, 40);
  FIELD_BD (distance, 41);
  FIELD_BD (angle, 42);
  AEC_SUB (profiles, AECImpArray);
  FIELD_RC (is_disable_custom_profiles, 71);
  if (_obj->version >= 50)
    {
      AEC_SUB (array_c8, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlanCommon)
  AEC_BASE (AECDbDispPropsRailingPlan);
  SUBCLASS (AecDbDispPropsRailingPlanCommon)
  AEC_VERSION (AECDbDispPropsRailingPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlan100)
  AEC_BASE (AECDbDispPropsRailingPlanCommon);
  AEC_VERSION (AECDbDispPropsRailingPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRailingPlan50)
  AEC_BASE (AECDbDispPropsRailingPlanCommon);
  AEC_VERSION (AECDbDispPropsRailingPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRoof)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsRoof)
  AEC_VERSION (AECDbDispPropsRoof, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSlab)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSlab)
  AEC_VERSION (AECDbDispPropsSlab, 1);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  AEC_SUB (array_58, AECImpArray);
  AEC_SUB (array_98, AECImpArray);
  AEC_SUB (array_d8, AECImpArray);
  AEC_OBJ (obj_118);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRoofSlab)
  AEC_BASE (AECDbDispPropsSlab);
  SUBCLASS (AecDbDispPropsRoofSlab)
  AEC_VERSION (AECDbDispPropsRoofSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSlabPlan)
  AEC_BASE (AECDbDispPropsSlab);
  SUBCLASS (AecDbDispPropsSlabPlan)
  AEC_VERSION (AECDbDispPropsSlabPlan, 1);
  AEC_OBJ (obj_128);
  AEC_OBJ (obj_130);
  AEC_OBJ (obj_138);
  AEC_OBJ (obj_140);
  AEC_OBJ (obj_148);
  AEC_SUB (hatches, AECImpArray);
  FIELD_BD (cut_plane, 40);
  if (_obj->version >= 40)
    {
      FIELD_RC (is_override_cut_plane, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsRoofSlabPlan)
  AEC_BASE (AECDbDispPropsSlabPlan);
  SUBCLASS (AecDbDispPropsRoofSlabPlan)
  AEC_VERSION (AECDbDispPropsRoofSlabPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsScheduleTable)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsScheduleTable)
  AEC_VERSION (AECDbDispPropsScheduleTable, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSlice)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSlice)
  AEC_VERSION (AECDbDispPropsSlice, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpaceBoundary)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpaceBoundary)
  AEC_VERSION (AECDbDispPropsSpaceBoundary, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpaceDecomposed)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpaceDecomposed)
  AEC_VERSION (AECDbDispPropsSpaceDecomposed, 1);
  FIELD_T (t1, 1);
  FIELD_T (tag_prefix, 2);
  FIELD_B (explode_result, 280);
  FIELD_HANDLE (tag_text_style, 5, 0);
  FIELD_HANDLE (dimension_text_style, 5, 0);
  FIELD_BD (tag_height, 40);
  FIELD_BD (dimension_height, 41);
  AEC_SUB (array_80, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpaceModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpaceModel)
  AEC_VERSION (AECDbDispPropsSpaceModel, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsSpacePlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsSpacePlan)
  AEC_VERSION (AECDbDispPropsSpacePlan, 1);
  AEC_SUB (array_48, AECImpArray);
  if (_obj->version >= 50)
    {
      FIELD_BD (cut_plane, 0);
      FIELD_RC (is_override_cut_plane, 0);
      FIELD_BD (unknown_98, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairModel)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsStairModel)
  AEC_VERSION (AECDbDispPropsStairModel, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsStairPlan)
  AEC_VERSION (AECDbDispPropsStairPlan, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  FIELD_BD (cutplane_elevation, 40);
  FIELD_BD (cutplane_distance, 41);
  FIELD_BD (cutplane_angle, 44);
  FIELD_BD (arrow_size, 42);
  FIELD_HANDLE (arrow_dim_style, 5, 340);
  FIELD_BD (arrow_offset, 43);
  FIELD_BS (break_mark_type, 70);
  FIELD_HANDLE (break_mark_block, 5, 341);
  FIELD_B (is_stair_line_for_each_filight, 74);
  FIELD_BS (path_shape, 75);
  FIELD_BS (path_applied_to, 76);
  FIELD_B (standart_arrow, 77);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (text_style, 5, 0);
      FIELD_BD (text_height, 0);
      FIELD_2RD (text_offset, 0);
      FIELD_BS (first_riser_number, 0);
      FIELD_BS (text_alignment, 0);
      FIELD_BS (text_justification, 0);
      FIELD_BS (text_orientation, 0);
      FIELD_BS (flags, 0);
      AEC_SUB (array_148, AECImpArray);
      if (_obj->version >= 50)
        {
          AEC_SUB (array_188, AECImpArray);
          if (_obj->version >= 60)
            {
              FIELD_BD (cut_line_extension, 0);
              FIELD_B (cut_line_extension_b, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlanCommon)
  AEC_BASE (AECDbDispPropsStairPlan);
  SUBCLASS (AecDbDispPropsStairPlanCommon)
  AEC_VERSION (AECDbDispPropsStairPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlan100)
  AEC_BASE (AECDbDispPropsStairPlanCommon);
  AEC_VERSION (AECDbDispPropsStairPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlan50)
  AEC_BASE (AECDbDispPropsStairPlanCommon);
  AEC_VERSION (AECDbDispPropsStairPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsStairPlanOverlapping)
  AEC_BASE (AECDbDispPropsStairPlan);
  SUBCLASS (AecDbDispPropsStairPlanOverlapping)
  AEC_VERSION (AECDbDispPropsStairPlanOverlapping, 1);
  if (_obj->version >= 50)
    {
      AEC_SUB (array_1e0, AECImpArray);
    }
  AEC_SUB (array_220, AECImpArray);
  AEC_SUB (array_260, AECImpArray);
  if (_obj->version >= 50)
    {
      AEC_SUB (array_2a0, AECImpArray);
    }
  AEC_SUB (array_2e0, AECImpArray);
  AEC_SUB (array_320, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWall)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWall)
  AEC_VERSION (AECDbDispPropsWall, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallGraph)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWallGraph)
  AEC_VERSION (AECDbDispPropsWallGraph, 1);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallModel)
  AEC_BASE (AECDbDispPropsWall);
  SUBCLASS (AecDbDispPropsWallModel)
  AEC_VERSION (AECDbDispPropsWallModel, 1);
  FIELD_B (is_display_opening_endcaps, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallPlan)
  AEC_BASE (AECDbDispPropsWall);
  SUBCLASS (AecDbDispPropsWallPlan)
  AEC_VERSION (AECDbDispPropsWallPlan, 1);
  AEC_SUB (array_90, AECImpArray);
  AEC_SUB (array_d0, AECImpArray);
  FIELD_BD (cut_plane, 40);
  FIELD_BL (num_miter_draw_for_comp, 0);
  FIELD_BL (num_miter_draw_for_comp_2, 0);
  FIELD_BL (miter_draw_for_comp_size, 0);
  AEC_REPEAT (_obj->num_miter_draw_for_comp, miter_draw_for_comp, Dwg_AECDbDispPropsWallPlan_miter_draw_for_comp, i1)
      FIELD_BL (miter_draw_for_comp[i1].miter_draw_for_comp, 0);
  AEC_END_REPEAT (miter_draw_for_comp)
  FIELD_BS (flags, 70);
  if ((_obj->flags & 256) != 0)
    {
      FIELD_BL (num_plane_heights, 0);
      FIELD_VECTOR (plane_heights, BD, num_plane_heights, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallSchem)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWallSchem)
  AEC_VERSION (AECDbDispPropsWallSchem, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsXSectionCmn)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsXSectionCmn)
  AEC_VERSION (AECDbDispPropsXSectionCmn, 1);
  AEC_SUB (array_48, AECImpArray);
  AEC_SUB (array_88, AECImpArray);
  AEC_SUB (array_c8, AECImpArray);
  AEC_SUB (array_108, AECImpArray);
  AEC_SUB (array_148, AECImpArray);
  AEC_SUB (array_188, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWallXSection)
  AEC_BASE (AECDbDispPropsXSectionCmn);
  SUBCLASS (AecDbDispPropsWallXSection)
  AEC_VERSION (AECDbDispPropsWallXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindow)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsWindow)
  AEC_VERSION (AECDbDispPropsWindow, 1);
  AEC_SUB (array_98, AECImpArray);
  FIELD_RC (flags, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
  AEC_SUB (muntins_blocks, AECImpArray);
  if (_obj->version >= 40 && (_obj->flags & 16) == 0)
    {
      AEC_SUB (array_128, AECImpArray);
      AEC_SUB (array_168, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowAssemblySillPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWindowAssemblySillPlan)
  AEC_VERSION (AECDbDispPropsWindowAssemblySillPlan, 1);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (sill_a_extension, 40);
  FIELD_BD (sill_b_extension, 41);
  FIELD_BD (sill_a_depth, 42);
  FIELD_BD (sill_b_depth, 43);
  if (_obj->version > 40)
    {
      AEC_SUB (array_78, AECImpArray);
      AEC_SUB (array_b8, AECImpArray);
      FIELD_RC (is_container_cut_plane_used, 71);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowNominal)
  AEC_BASE (AECDbDispPropsOpeningBase);
  SUBCLASS (AecDbDispPropsWindowNominal)
  AEC_VERSION (AECDbDispPropsWindowNominal, 1);
  AEC_SUB (array_98, AECImpArray);
  if (_obj->version >= 40)
    {
      AEC_SUB (array_d8, AECImpArray);
      AEC_SUB (array_118, AECImpArray);
    }
  FIELD_RC (unknown_88, 71);
  if (_obj->version >= 60)
    {
      FIELD_BD (open_percent, 72);
    }
  else
    {
      FIELD_RC (open_percent_rc, 72);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowPlan100)
  AEC_BASE (AECDbDispPropsWindow);
  AEC_VERSION (AECDbDispPropsWindowPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowPlan50)
  AEC_BASE (AECDbDispPropsWindow);
  AEC_VERSION (AECDbDispPropsWindowPlan50, 40);
  FIELD_RC (frame_display_type, 71);
  FIELD_BD (frame_offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsWindowSillPlan)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsWindowSillPlan)
  AEC_VERSION (AECDbDispPropsWindowSillPlan, 40);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
  FIELD_BD (sill_a_extension, 40);
  FIELD_BD (sill_b_extension, 41);
  FIELD_BD (sill_a_depth, 42);
  FIELD_BD (sill_b_depth, 43);
  AEC_SUB (array_78, AECImpArray);
  AEC_SUB (array_b8, AECImpArray);
  FIELD_RC (is_container_cut_plane_used, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispPropsZone)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecDbDispPropsZone)
  AEC_VERSION (AECDbDispPropsZone, 1);
  AEC_SUB (array_48, AECImpArray);
  FIELD_3BD (width, 0);
  FIELD_B (is_user_defined_scaling, 0);
  FIELD_HANDLE (name_text_style, 5, 0);
  FIELD_BD (name_text_height, 0);
  FIELD_B (is_draw_all_zones, 0);
  FIELD_BD (arrow_size, 0);
  FIELD_BD (unknown_c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRep2dSection)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRep2dSection)
  AEC_VERSION (AECDbDispRep2dSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchor)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAnchor)
  AEC_VERSION (AECDbDispRepAnchor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorEntToNode)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAnchorEntToNode)
  AEC_VERSION (AECDbDispRepAnchorEntToNode, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorBubToGrid)
  AEC_BASE (AECDbDispRepAnchorEntToNode);
  SUBCLASS (AecDbDispRepAnchorBubToGrid)
  AEC_VERSION (AECDbDispRepAnchorBubToGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorBubToGridMdl)
  AEC_BASE (AECDbDispRepAnchorBubToGrid);
  SUBCLASS (AecDbDispRepAnchorBubToGridMdl)
  AEC_VERSION (AECDbDispRepAnchorBubToGridMdl, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorBubToGridRcp)
  AEC_BASE (AECDbDispRepAnchorBubToGrid);
  SUBCLASS (AecDbDispRepAnchorBubToGridRcp)
  AEC_VERSION (AECDbDispRepAnchorBubToGridRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorTagToEnt)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAnchorTagToEnt)
  AEC_VERSION (AECDbDispRepAnchorTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAnchorExtendedTagToEnt)
  AEC_BASE (AECDbDispRepAnchorTagToEnt);
  SUBCLASS (AecDbDispRepAnchorExtendedTagToEnt)
  AEC_VERSION (AECDbDispRepAnchorExtendedTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepProfileBased)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepProfileBased)
  AEC_VERSION (AECDbDispRepProfileBased, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepArea)
  AEC_BASE (AECDbDispRepProfileBased);
  SUBCLASS (AecDbDispRepArea)
  AEC_VERSION (AECDbDispRepArea, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepArea100)
  AEC_BASE (AECDbDispRepArea);
  AEC_VERSION (AECDbDispRepArea100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepArea50)
  AEC_BASE (AECDbDispRepArea);
  AEC_VERSION (AECDbDispRepArea50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaDecomposed)
  AEC_BASE (AECDbDispRepProfileBased);
  SUBCLASS (AecDbDispRepAreaDecomposed)
  AEC_VERSION (AECDbDispRepAreaDecomposed, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepAreaGroup)
  AEC_VERSION (AECDbDispRepAreaGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaGroup100)
  AEC_BASE (AECDbDispRepAreaGroup);
  AEC_VERSION (AECDbDispRepAreaGroup100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepAreaGroup50)
  AEC_BASE (AECDbDispRepAreaGroup);
  AEC_VERSION (AECDbDispRepAreaGroup50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVol)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepClipVol)
  AEC_VERSION (AECDbDispRepClipVol, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolModel)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepClipVolModel)
  AEC_VERSION (AECDbDispRepClipVolModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLineModel)
  AEC_BASE (AECDbDispRepClipVolModel);
  SUBCLASS (AecDbDispRepBdgElevLineModel)
  AEC_VERSION (AECDbDispRepBdgElevLineModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLinePlan)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepBdgElevLinePlan)
  AEC_VERSION (AECDbDispRepBdgElevLinePlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLinePlan100)
  AEC_BASE (AECDbDispRepBdgElevLinePlan);
  AEC_VERSION (AECDbDispRepBdgElevLinePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLinePlan50)
  AEC_BASE (AECDbDispRepBdgElevLinePlan);
  AEC_VERSION (AECDbDispRepBdgElevLinePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgElevLineRcp)
  AEC_BASE (AECDbDispRepBdgElevLinePlan);
  SUBCLASS (AecDbDispRepBdgElevLineRcp)
  AEC_VERSION (AECDbDispRepBdgElevLineRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLineModel)
  AEC_BASE (AECDbDispRepClipVolModel);
  SUBCLASS (AecDbDispRepBdgSectionLineModel)
  AEC_VERSION (AECDbDispRepBdgSectionLineModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLinePlan)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepBdgSectionLinePlan)
  AEC_VERSION (AECDbDispRepBdgSectionLinePlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLinePlan100)
  AEC_BASE (AECDbDispRepBdgSectionLinePlan);
  AEC_VERSION (AECDbDispRepBdgSectionLinePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLinePlan50)
  AEC_BASE (AECDbDispRepBdgSectionLinePlan);
  AEC_VERSION (AECDbDispRepBdgSectionLinePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionLineRcp)
  AEC_BASE (AECDbDispRepBdgSectionLinePlan);
  SUBCLASS (AecDbDispRepBdgSectionLineRcp)
  AEC_VERSION (AECDbDispRepBdgSectionLineRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolResult)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepClipVolResult)
  AEC_VERSION (AECDbDispRepClipVolResult, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionModel)
  AEC_BASE (AECDbDispRepClipVolResult);
  SUBCLASS (AecDbDispRepBdgSectionModel)
  AEC_VERSION (AECDbDispRepBdgSectionModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolResSubDiv)
  AEC_BASE (AECDbDispRepClipVolResult);
  SUBCLASS (AecDbDispRepClipVolResSubDiv)
  AEC_VERSION (AECDbDispRepClipVolResSubDiv, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepBdgSectionSubDiv)
  AEC_BASE (AECDbDispRepClipVolResSubDiv);
  SUBCLASS (AecDbDispRepBdgSectionSubDiv)
  AEC_VERSION (AECDbDispRepBdgSectionSubDiv, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCamera)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepCamera)
  AEC_VERSION (AECDbDispRepCamera, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepLayoutGrid2d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepLayoutGrid2d)
  AEC_VERSION (AECDbDispRepLayoutGrid2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGrid)
  AEC_BASE (AECDbDispRepLayoutGrid2d);
  SUBCLASS (AecDbDispRepCeilingGrid)
  AEC_VERSION (AECDbDispRepCeilingGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridModel)
  AEC_BASE (AECDbDispRepCeilingGrid);
  SUBCLASS (AecDbDispRepCeilingGridModel)
  AEC_VERSION (AECDbDispRepCeilingGridModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridPlan100)
  AEC_BASE (AECDbDispRepCeilingGrid);
  AEC_VERSION (AECDbDispRepCeilingGridPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridPlan50)
  AEC_BASE (AECDbDispRepCeilingGrid);
  AEC_VERSION (AECDbDispRepCeilingGridPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCeilingGridRcp)
  AEC_BASE (AECDbDispRepCeilingGrid);
  SUBCLASS (AecDbDispRepCeilingGridRcp)
  AEC_VERSION (AECDbDispRepCeilingGridRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepClipVolPlan)
  AEC_BASE (AECDbDispRepClipVol);
  SUBCLASS (AecDbDispRepClipVolPlan)
  AEC_VERSION (AECDbDispRepClipVolPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGrid)
  AEC_BASE (AECDbDispRepLayoutGrid2d);
  SUBCLASS (AecDbDispRepColumnGrid)
  AEC_VERSION (AECDbDispRepColumnGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridModel)
  AEC_BASE (AECDbDispRepColumnGrid);
  SUBCLASS (AecDbDispRepColumnGridModel)
  AEC_VERSION (AECDbDispRepColumnGridModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridPlan100)
  AEC_BASE (AECDbDispRepColumnGrid);
  AEC_VERSION (AECDbDispRepColumnGridPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridPlan50)
  AEC_BASE (AECDbDispRepColumnGrid);
  AEC_VERSION (AECDbDispRepColumnGridPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepColumnGridRcp)
  AEC_BASE (AECDbDispRepColumnGrid);
  SUBCLASS (AecDbDispRepColumnGridRcp)
  AEC_VERSION (AECDbDispRepColumnGridRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepConfig)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispRepConfig)
  AEC_VERSION (AECDbDispRepConfig, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepGridAssembly)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepGridAssembly)
  AEC_VERSION (AECDbDispRepGridAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayout)
  AEC_BASE (AECDbDispRepGridAssembly);
  SUBCLASS (AecDbDispRepCurtainWallLayout)
  AEC_VERSION (AECDbDispRepCurtainWallLayout, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutModel)
  AEC_BASE (AECDbDispRepCurtainWallLayout);
  SUBCLASS (AecDbDispRepCurtainWallLayoutModel)
  AEC_VERSION (AECDbDispRepCurtainWallLayoutModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutPlan)
  AEC_BASE (AECDbDispRepCurtainWallLayout);
  SUBCLASS (AecDbDispRepCurtainWallLayoutPlan)
  AEC_VERSION (AECDbDispRepCurtainWallLayoutPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutPlan100)
  AEC_BASE (AECDbDispRepCurtainWallLayoutPlan);
  AEC_VERSION (AECDbDispRepCurtainWallLayoutPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutPlan50)
  AEC_BASE (AECDbDispRepCurtainWallLayoutPlan);
  AEC_VERSION (AECDbDispRepCurtainWallLayoutPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallLayoutXSection)
  AEC_BASE (AECDbDispRepCurtainWallLayout);
  SUBCLASS (AecDbDispRepCurtainWallLayoutXSection)
  AEC_VERSION (AECDbDispRepCurtainWallLayoutXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnit)
  AEC_BASE (AECDbDispRepGridAssembly);
  SUBCLASS (AecDbDispRepCurtainWallUnit)
  AEC_VERSION (AECDbDispRepCurtainWallUnit, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitModel)
  AEC_BASE (AECDbDispRepCurtainWallUnit);
  SUBCLASS (AecDbDispRepCurtainWallUnitModel)
  AEC_VERSION (AECDbDispRepCurtainWallUnitModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitPlan)
  AEC_BASE (AECDbDispRepCurtainWallUnit);
  SUBCLASS (AecDbDispRepCurtainWallUnitPlan)
  AEC_VERSION (AECDbDispRepCurtainWallUnitPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitPlan100)
  AEC_BASE (AECDbDispRepCurtainWallUnitPlan);
  AEC_VERSION (AECDbDispRepCurtainWallUnitPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitPlan50)
  AEC_BASE (AECDbDispRepCurtainWallUnitPlan);
  AEC_VERSION (AECDbDispRepCurtainWallUnitPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepCurtainWallUnitXSection)
  AEC_BASE (AECDbDispRepCurtainWallUnit);
  SUBCLASS (AecDbDispRepCurtainWallUnitXSection)
  AEC_VERSION (AECDbDispRepCurtainWallUnitXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepDimGroup)
  AEC_VERSION (AECDbDispRepDimGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroupPlan)
  AEC_BASE (AECDbDispRepDimGroup);
  SUBCLASS (AecDbDispRepDimGroupPlan)
  AEC_VERSION (AECDbDispRepDimGroupPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroupPlan100)
  AEC_BASE (AECDbDispRepDimGroup);
  AEC_VERSION (AECDbDispRepDimGroupPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDimGroupPlan50)
  AEC_BASE (AECDbDispRepDimGroup);
  AEC_VERSION (AECDbDispRepDimGroupPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDisplayTheme)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepDisplayTheme)
  AEC_VERSION (AECDbDispRepDisplayTheme, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningBase)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepOpeningBase)
  AEC_VERSION (AECDbDispRepOpeningBase, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoor)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepDoor)
  AEC_VERSION (AECDbDispRepDoor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorModel)
  AEC_BASE (AECDbDispRepDoor);
  SUBCLASS (AecDbDispRepDoorModel)
  AEC_VERSION (AECDbDispRepDoorModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorElev)
  AEC_BASE (AECDbDispRepDoorModel);
  SUBCLASS (AecDbDispRepDoorElev)
  AEC_VERSION (AECDbDispRepDoorElev, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorPlan)
  AEC_BASE (AECDbDispRepDoor);
  SUBCLASS (AecDbDispRepDoorPlan)
  AEC_VERSION (AECDbDispRepDoorPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorNominal)
  AEC_BASE (AECDbDispRepDoorPlan);
  SUBCLASS (AecDbDispRepDoorNominal)
  AEC_VERSION (AECDbDispRepDoorNominal, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorPlan50)
  AEC_BASE (AECDbDispRepDoorPlan);
  AEC_VERSION (AECDbDispRepDoorPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorPlanHekto)
  AEC_BASE (AECDbDispRepDoorPlan);
  SUBCLASS (AecDbDispRepDoorPlanHekto)
  AEC_VERSION (AECDbDispRepDoorPlanHekto, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorRcp)
  AEC_BASE (AECDbDispRepDoorPlan);
  SUBCLASS (AecDbDispRepDoorRcp)
  AEC_VERSION (AECDbDispRepDoorRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorThresholdPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepDoorThresholdPlan)
  AEC_VERSION (AECDbDispRepDoorThresholdPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorThresholdSymbolPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepDoorThresholdSymbolPlan)
  AEC_VERSION (AECDbDispRepDoorThresholdSymbolPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepDoorXSection)
  AEC_BASE (AECDbDispRepDoor);
  SUBCLASS (AecDbDispRepDoorXSection)
  AEC_VERSION (AECDbDispRepDoorXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepEditInPlaceProfile)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepEditInPlaceProfile)
  AEC_VERSION (AECDbDispRepEditInPlaceProfile, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepEntRef)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepEntRef)
  AEC_VERSION (AECDbDispRepEntRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepLayoutCurve)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepLayoutCurve)
  AEC_VERSION (AECDbDispRepLayoutCurve, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepLayoutGrid3d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepLayoutGrid3d)
  AEC_VERSION (AECDbDispRepLayoutGrid3d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMaskBlockRef)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMaskBlockRef)
  AEC_VERSION (AECDbDispRepMaskBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMaskBlockRefRcp)
  AEC_BASE (AECDbDispRepMaskBlockRef);
  SUBCLASS (AecDbDispRepMaskBlockRefRcp)
  AEC_VERSION (AECDbDispRepMaskBlockRefRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElem)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMassElem)
  AEC_VERSION (AECDbDispRepMassElem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemModel)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemModel)
  AEC_VERSION (AECDbDispRepMassElemModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemPlanCommon)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemPlanCommon)
  AEC_VERSION (AECDbDispRepMassElemPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemPlan100)
  AEC_BASE (AECDbDispRepMassElemPlanCommon);
  AEC_VERSION (AECDbDispRepMassElemPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemPlan50)
  AEC_BASE (AECDbDispRepMassElemPlanCommon);
  AEC_VERSION (AECDbDispRepMassElemPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemSchem)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemSchem)
  AEC_VERSION (AECDbDispRepMassElemSchem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemRcp)
  AEC_BASE (AECDbDispRepMassElemSchem);
  SUBCLASS (AecDbDispRepMassElemRcp)
  AEC_VERSION (AECDbDispRepMassElemRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassElemXSection)
  AEC_BASE (AECDbDispRepMassElem);
  SUBCLASS (AecDbDispRepMassElemXSection)
  AEC_VERSION (AECDbDispRepMassElemXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMassGroup)
  AEC_VERSION (AECDbDispRepMassGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupModel)
  AEC_BASE (AECDbDispRepMassGroup);
  SUBCLASS (AecDbDispRepMassGroupModel)
  AEC_VERSION (AECDbDispRepMassGroupModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlan)
  AEC_BASE (AECDbDispRepMassGroup);
  SUBCLASS (AecDbDispRepMassGroupPlan)
  AEC_VERSION (AECDbDispRepMassGroupPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlan100)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  AEC_VERSION (AECDbDispRepMassGroupPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlan50)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  AEC_VERSION (AECDbDispRepMassGroupPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupPlanRcp)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  SUBCLASS (AecDbDispRepMassGroupPlanRcp)
  AEC_VERSION (AECDbDispRepMassGroupPlanRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupRcp)
  AEC_BASE (AECDbDispRepMassGroupPlan);
  SUBCLASS (AecDbDispRepMassGroupRcp)
  AEC_VERSION (AECDbDispRepMassGroupRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMassGroupXSection)
  AEC_BASE (AECDbDispRepMassGroup);
  SUBCLASS (AecDbDispRepMassGroupXSection)
  AEC_VERSION (AECDbDispRepMassGroupXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMaterial)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMaterial)
  AEC_VERSION (AECDbDispRepMaterial, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMember)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecsDbDispRepMember)
  AEC_VERSION (AECSDbDispRepMember, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMemberXSection)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecDbDispRepMemberXSection)
  AEC_VERSION (AECDbDispRepMemberXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRef)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepMvBlockRef)
  AEC_VERSION (AECDbDispRepMvBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefModel)
  AEC_BASE (AECDbDispRepMvBlockRef);
  SUBCLASS (AecDbDispRepMvBlockRefModel)
  AEC_VERSION (AECDbDispRepMvBlockRefModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefPlan100)
  AEC_BASE (AECDbDispRepMvBlockRef);
  AEC_VERSION (AECDbDispRepMvBlockRefPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefPlan50)
  AEC_BASE (AECDbDispRepMvBlockRef);
  AEC_VERSION (AECDbDispRepMvBlockRefPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepMvBlockRefRcp)
  AEC_BASE (AECDbDispRepMvBlockRef);
  SUBCLASS (AecDbDispRepMvBlockRefRcp)
  AEC_VERSION (AECDbDispRepMvBlockRefRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpening)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepOpening)
  AEC_VERSION (AECDbDispRepOpening, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningModel)
  AEC_BASE (AECDbDispRepOpening);
  SUBCLASS (AecDbDispRepOpeningModel)
  AEC_VERSION (AECDbDispRepOpeningModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlanCommon)
  AEC_BASE (AECDbDispRepOpening);
  SUBCLASS (AecDbDispRepOpeningPlanCommon)
  AEC_VERSION (AECDbDispRepOpeningPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlanCommonHatched)
  AEC_BASE (AECDbDispRepOpeningPlanCommon);
  SUBCLASS (AecDbDispRepOpeningPlanCommonHatched)
  AEC_VERSION (AECDbDispRepOpeningPlanCommonHatched, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlan100)
  AEC_BASE (AECDbDispRepOpeningPlanCommonHatched);
  AEC_VERSION (AECDbDispRepOpeningPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlan50)
  AEC_BASE (AECDbDispRepOpeningPlanCommonHatched);
  AEC_VERSION (AECDbDispRepOpeningPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningPlanReflected)
  AEC_BASE (AECDbDispRepOpeningPlanCommon);
  SUBCLASS (AecDbDispRepOpeningPlanReflected)
  AEC_VERSION (AECDbDispRepOpeningPlanReflected, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepOpeningSillPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepOpeningSillPlan)
  AEC_VERSION (AECDbDispRepOpeningSillPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepPolygon)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepPolygon)
  AEC_VERSION (AECDbDispRepPolygon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepPolygonModel)
  AEC_BASE (AECDbDispRepPolygon);
  SUBCLASS (AecDbDispRepPolygonModel)
  AEC_VERSION (AECDbDispRepPolygonModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepPolygonTrueColour)
  AEC_BASE (AECDbDispRepPolygon);
  SUBCLASS (AecDbDispRepPolygonTrueColour)
  AEC_VERSION (AECDbDispRepPolygonTrueColour, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailing)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepRailing)
  AEC_VERSION (AECDbDispRepRailing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingModel)
  AEC_BASE (AECDbDispRepRailing);
  SUBCLASS (AecDbDispRepRailingModel)
  AEC_VERSION (AECDbDispRepRailingModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlan)
  AEC_BASE (AECDbDispRepRailing);
  SUBCLASS (AecDbDispRepRailingPlan)
  AEC_VERSION (AECDbDispRepRailingPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlanCommon)
  AEC_BASE (AECDbDispRepRailingPlan);
  SUBCLASS (AecDbDispRepRailingPlanCommon)
  AEC_VERSION (AECDbDispRepRailingPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlan100)
  AEC_BASE (AECDbDispRepRailingPlanCommon);
  AEC_VERSION (AECDbDispRepRailingPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingPlan50)
  AEC_BASE (AECDbDispRepRailingPlanCommon);
  AEC_VERSION (AECDbDispRepRailingPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRailingXSection)
  AEC_BASE (AECDbDispRepRailing);
  SUBCLASS (AecDbDispRepRailingXSection)
  AEC_VERSION (AECDbDispRepRailingXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoof)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepRoof)
  AEC_VERSION (AECDbDispRepRoof, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofModel)
  AEC_BASE (AECDbDispRepRoof);
  SUBCLASS (AecDbDispRepRoofModel)
  AEC_VERSION (AECDbDispRepRoofModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlan)
  AEC_BASE (AECDbDispRepRoof);
  SUBCLASS (AecDbDispRepRoofPlan)
  AEC_VERSION (AECDbDispRepRoofPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlan100)
  AEC_BASE (AECDbDispRepRoofPlan);
  AEC_VERSION (AECDbDispRepRoofPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlan50)
  AEC_BASE (AECDbDispRepRoofPlan);
  AEC_VERSION (AECDbDispRepRoofPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofPlanRcp)
  AEC_BASE (AECDbDispRepRoofPlan);
  SUBCLASS (AecDbDispRepRoofPlanRcp)
  AEC_VERSION (AECDbDispRepRoofPlanRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofRcp)
  AEC_BASE (AECDbDispRepRoofPlan);
  SUBCLASS (AecDbDispRepRoofRcp)
  AEC_VERSION (AECDbDispRepRoofRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlab)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSlab)
  AEC_VERSION (AECDbDispRepSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlab)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepRoofSlab)
  AEC_VERSION (AECDbDispRepRoofSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabModel)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepSlabModel)
  AEC_VERSION (AECDbDispRepSlabModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabModel)
  AEC_BASE (AECDbDispRepSlabModel);
  SUBCLASS (AecDbDispRepRoofSlabModel)
  AEC_VERSION (AECDbDispRepRoofSlabModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabPlan)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepSlabPlan)
  AEC_VERSION (AECDbDispRepSlabPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabPlan)
  AEC_BASE (AECDbDispRepSlabPlan);
  SUBCLASS (AecDbDispRepRoofSlabPlan)
  AEC_VERSION (AECDbDispRepRoofSlabPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabPlan100)
  AEC_BASE (AECDbDispRepRoofSlabPlan);
  AEC_VERSION (AECDbDispRepRoofSlabPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabPlan50)
  AEC_BASE (AECDbDispRepRoofSlabPlan);
  AEC_VERSION (AECDbDispRepRoofSlabPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofSlabXSection)
  AEC_BASE (AECDbDispRepRoofSlab);
  SUBCLASS (AecDbDispRepRoofSlabXSection)
  AEC_VERSION (AECDbDispRepRoofSlabXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepRoofXSection)
  AEC_BASE (AECDbDispRepRoof);
  SUBCLASS (AecDbDispRepRoofXSection)
  AEC_VERSION (AECDbDispRepRoofXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepScheduleTable)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepScheduleTable)
  AEC_VERSION (AECDbDispRepScheduleTable, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSet)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDispRepSet)
  AEC_VERSION (AECDbDispRepSet, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabPlan100)
  AEC_BASE (AECDbDispRepSlabPlan);
  AEC_VERSION (AECDbDispRepSlabPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabPlan50)
  AEC_BASE (AECDbDispRepSlabPlan);
  AEC_VERSION (AECDbDispRepSlabPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlabXSection)
  AEC_BASE (AECDbDispRepSlab);
  SUBCLASS (AecDbDispRepSlabXSection)
  AEC_VERSION (AECDbDispRepSlabXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSlice)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSlice)
  AEC_VERSION (AECDbDispRepSlice, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpace)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSpace)
  AEC_VERSION (AECDbDispRepSpace, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundary)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepSpaceBoundary)
  AEC_VERSION (AECDbDispRepSpaceBoundary, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryDgrm)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryDgrm)
  AEC_VERSION (AECDbDispRepSpaceBoundaryDgrm, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryModel)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryModel)
  AEC_VERSION (AECDbDispRepSpaceBoundaryModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryPlan)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryPlan)
  AEC_VERSION (AECDbDispRepSpaceBoundaryPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryPlan100)
  AEC_BASE (AECDbDispRepSpaceBoundaryPlan);
  AEC_VERSION (AECDbDispRepSpaceBoundaryPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryPlan50)
  AEC_BASE (AECDbDispRepSpaceBoundaryPlan);
  AEC_VERSION (AECDbDispRepSpaceBoundaryPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundarySketch)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundarySketch)
  AEC_VERSION (AECDbDispRepSpaceBoundarySketch, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceBoundaryXSection)
  AEC_BASE (AECDbDispRepSpaceBoundary);
  SUBCLASS (AecDbDispRepSpaceBoundaryXSection)
  AEC_VERSION (AECDbDispRepSpaceBoundaryXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceDecomposed)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceDecomposed)
  AEC_VERSION (AECDbDispRepSpaceDecomposed, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceModel)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceModel)
  AEC_VERSION (AECDbDispRepSpaceModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpacePlan)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpacePlan)
  AEC_VERSION (AECDbDispRepSpacePlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpacePlan100)
  AEC_BASE (AECDbDispRepSpacePlan);
  AEC_VERSION (AECDbDispRepSpacePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpacePlan50)
  AEC_BASE (AECDbDispRepSpacePlan);
  AEC_VERSION (AECDbDispRepSpacePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceRcp)
  AEC_BASE (AECDbDispRepSpacePlan);
  SUBCLASS (AecDbDispRepSpaceRcp)
  AEC_VERSION (AECDbDispRepSpaceRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceVolume)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceVolume)
  AEC_VERSION (AECDbDispRepSpaceVolume, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepSpaceXSection)
  AEC_BASE (AECDbDispRepSpace);
  SUBCLASS (AecDbDispRepSpaceXSection)
  AEC_VERSION (AECDbDispRepSpaceXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStair)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepStair)
  AEC_VERSION (AECDbDispRepStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairModel)
  AEC_BASE (AECDbDispRepStair);
  SUBCLASS (AecDbDispRepStairModel)
  AEC_VERSION (AECDbDispRepStairModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlan)
  AEC_BASE (AECDbDispRepStair);
  SUBCLASS (AecDbDispRepStairPlan)
  AEC_VERSION (AECDbDispRepStairPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlanCommon)
  AEC_BASE (AECDbDispRepStairPlan);
  SUBCLASS (AecDbDispRepStairPlanCommon)
  AEC_VERSION (AECDbDispRepStairPlanCommon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlan100)
  AEC_BASE (AECDbDispRepStairPlanCommon);
  AEC_VERSION (AECDbDispRepStairPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlan50)
  AEC_BASE (AECDbDispRepStairPlanCommon);
  AEC_VERSION (AECDbDispRepStairPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairPlanOverlapping)
  AEC_BASE (AECDbDispRepStairPlan);
  SUBCLASS (AecDbDispRepStairPlanOverlapping)
  AEC_VERSION (AECDbDispRepStairPlanOverlapping, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairRcp)
  AEC_BASE (AECDbDispRepStairPlan);
  SUBCLASS (AecDbDispRepStairRcp)
  AEC_VERSION (AECDbDispRepStairRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepStairXSection)
  AEC_BASE (AECDbDispRepStair);
  SUBCLASS (AecDbDispRepStairXSection)
  AEC_VERSION (AECDbDispRepStairXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWall)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepWall)
  AEC_VERSION (AECDbDispRepWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallGraph)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallGraph)
  AEC_VERSION (AECDbDispRepWallGraph, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallModel)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallModel)
  AEC_VERSION (AECDbDispRepWallModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallPlan)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallPlan)
  AEC_VERSION (AECDbDispRepWallPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallPlan100)
  AEC_BASE (AECDbDispRepWallPlan);
  AEC_VERSION (AECDbDispRepWallPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallPlan50)
  AEC_BASE (AECDbDispRepWallPlan);
  AEC_VERSION (AECDbDispRepWallPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallRcp)
  AEC_BASE (AECDbDispRepWallPlan);
  SUBCLASS (AecDbDispRepWallRcp)
  AEC_VERSION (AECDbDispRepWallRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallSchem)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallSchem)
  AEC_VERSION (AECDbDispRepWallSchem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWallXSection)
  AEC_BASE (AECDbDispRepWall);
  SUBCLASS (AecDbDispRepWallXSection)
  AEC_VERSION (AECDbDispRepWallXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindow)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepWindow)
  AEC_VERSION (AECDbDispRepWindow, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssembly)
  AEC_BASE (AECDbDispRepGridAssembly);
  SUBCLASS (AecDbDispRepWindowAssembly)
  AEC_VERSION (AECDbDispRepWindowAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyModel)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblyModel)
  AEC_VERSION (AECDbDispRepWindowAssemblyModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyPlan)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblyPlan)
  AEC_VERSION (AECDbDispRepWindowAssemblyPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyPlan100)
  AEC_BASE (AECDbDispRepWindowAssemblyPlan);
  AEC_VERSION (AECDbDispRepWindowAssemblyPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyPlan50)
  AEC_BASE (AECDbDispRepWindowAssemblyPlan);
  AEC_VERSION (AECDbDispRepWindowAssemblyPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblySillPlan)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblySillPlan)
  AEC_VERSION (AECDbDispRepWindowAssemblySillPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowAssemblyXSection)
  AEC_BASE (AECDbDispRepWindowAssembly);
  SUBCLASS (AecDbDispRepWindowAssemblyXSection)
  AEC_VERSION (AECDbDispRepWindowAssemblyXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowModel)
  AEC_BASE (AECDbDispRepWindow);
  SUBCLASS (AecDbDispRepWindowModel)
  AEC_VERSION (AECDbDispRepWindowModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowElev)
  AEC_BASE (AECDbDispRepWindowModel);
  SUBCLASS (AecDbDispRepWindowElev)
  AEC_VERSION (AECDbDispRepWindowElev, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowPlan)
  AEC_BASE (AECDbDispRepWindow);
  SUBCLASS (AecDbDispRepWindowPlan)
  AEC_VERSION (AECDbDispRepWindowPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowNominal)
  AEC_BASE (AECDbDispRepWindowPlan);
  SUBCLASS (AecDbDispRepWindowNominal)
  AEC_VERSION (AECDbDispRepWindowNominal, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowPlan100)
  AEC_BASE (AECDbDispRepWindowPlan);
  AEC_VERSION (AECDbDispRepWindowPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowPlan50)
  AEC_BASE (AECDbDispRepWindowPlan);
  AEC_VERSION (AECDbDispRepWindowPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowRcp)
  AEC_BASE (AECDbDispRepWindowPlan);
  SUBCLASS (AecDbDispRepWindowRcp)
  AEC_VERSION (AECDbDispRepWindowRcp, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowSillPlan)
  AEC_BASE (AECDbDispRepOpeningBase);
  SUBCLASS (AecDbDispRepWindowSillPlan)
  AEC_VERSION (AECDbDispRepWindowSillPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepWindowXSection)
  AEC_BASE (AECDbDispRepWindow);
  SUBCLASS (AecDbDispRepWindowXSection)
  AEC_VERSION (AECDbDispRepWindowXSection, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepZone)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecDbDispRepZone)
  AEC_VERSION (AECDbDispRepZone, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepZonePlan100)
  AEC_BASE (AECDbDispRepZone);
  AEC_VERSION (AECDbDispRepZonePlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDispRepZonePlan50)
  AEC_BASE (AECDbDispRepZone);
  AEC_VERSION (AECDbDispRepZonePlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDisplayTheme)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbDisplayTheme)
  AEC_VERSION (AECDbDisplayTheme, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDisplayThemeStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDisplayThemeStyle)
  AEC_VERSION (AECDbDisplayThemeStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpeningBase)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbOpeningBase)
  AEC_VERSION (AECDbOpeningBase, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpenFiller)
  AEC_BASE (AECDbOpeningBase);
  SUBCLASS (AecDbOpenFiller)
  AEC_VERSION (AECDbOpenFiller, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDoor)
  AEC_BASE (AECDbOpenFiller);
  SUBCLASS (AecDbDoor)
  AEC_VERSION (AECDbDoor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbDoorStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbDoorStyle)
  AEC_VERSION (AECDbDoorStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbEndcapStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbEndcapStyle)
  AEC_VERSION (AECDbEndcapStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbEntRef)
  AEC_BASE (AECDbBlockRef);
  SUBCLASS (AecDbEntRef)
  AEC_VERSION (AECDbEntRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayerKeyStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbLayerKeyStyle)
  AEC_VERSION (AECDbLayerKeyStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutCurve)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbLayoutCurve)
  AEC_VERSION (AECDbLayoutCurve, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVolumeLayoutTool)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbVolumeLayoutTool)
  AEC_VERSION (AECDbVolumeLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbLayoutGrid3d)
  AEC_BASE (AECDbVolumeLayoutTool);
  SUBCLASS (AecDbLayoutGrid3d)
  AEC_VERSION (AECDbLayoutGrid3d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbListDefinition)
  AEC_BASE (AECDbClassificationSystemDef);
  SUBCLASS (AecDbListDefinition)
  AEC_VERSION (AECDbListDefinition, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbListItem)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbListItem)
  AEC_VERSION (AECDbListItem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMaskBlockDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMaskBlockDef)
  AEC_VERSION (AECDbMaskBlockDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMaskBlockRef)
  AEC_BASE (AECDbBlockRef);
  SUBCLASS (AecDbMaskBlockRef)
  AEC_VERSION (AECDbMaskBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMassElem)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbMassElem)
  AEC_VERSION (AECDbMassElem, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMassElemStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMassElemStyle)
  AEC_VERSION (AECDbMassElemStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMassGroup)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbMassGroup)
  AEC_VERSION (AECDbMassGroup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMaterialDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMaterialDef)
  AEC_VERSION (AECDbMaterialDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMvBlockDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbMvBlockDef)
  AEC_VERSION (AECDbMvBlockDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMvBlockRef)
  AEC_BASE (AECDbBlockRef);
  SUBCLASS (AecDbMvBlockRef)
  AEC_VERSION (AECDbMvBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbMvBlockRefAnnoScaleContextData)
  SUBCLASS (AecDbMvBlockRefAnnoScaleContextData)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbObjectGeometryVersionContainer)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbObjectGeometryVersionContainer)
  AEC_VERSION (AECDbObjectGeometryVersionContainer, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbObjectIdNotificationData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDbObjectIdNotificationData)
  AEC_VERSION (AECDbObjectIdNotificationData, 1);
  FIELD_RC (object_ref_type, 0);
  if (_obj->object_ref_type == 0)
    {
      FIELD_HANDLE (object_ref_target, 4, 0);
    }
  if (_obj->object_ref_type == 1)
    {
      FIELD_HANDLE (object_ref_target_h4, 5, 0);
      FIELD_T (object_ref_handle, 0);
    }
  if (_obj->object_ref_type == 2)
    {
      FIELD_HANDLE (object_ref_target_h5, 4, 0);
      FIELD_HANDLE (object_ref_path, 5, 0);
    }
  if (_obj->object_ref_type == 3)
    {
      FIELD_HANDLE (object_ref_target_h4x, 5, 0);
      FIELD_RC (object_ref_flags, 0);
      FIELD_T (object_ref_handle_x, 0);
      FIELD_HANDLE (object_ref_path_x, 5, 0);
    }
  FIELD_RC (flags, 0);
  if (_obj->version >= 60 && (_obj->flags & 4) != 0)
    {
      FIELD_T (object_version_guid, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpening)
  AEC_BASE (AECDbOpeningBase);
  SUBCLASS (AecDbOpening)
  AEC_VERSION (AECDbOpening, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbOpeningEndcapStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbOpeningEndcapStyle)
  AEC_VERSION (AECDbOpeningEndcapStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPoint)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbPoint)
  AEC_VERSION (AECDbPoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPolygon)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbPolygon)
  AEC_VERSION (AECDbPolygon, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPolygonStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbPolygonStyle)
  AEC_VERSION (AECDbPolygonStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbProfileDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbProfileDef)
  AEC_VERSION (AECDbProfileDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPropSetOverrideContainer)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbPropSetOverrideContainer)
  AEC_VERSION (AECDbPropSetOverrideContainer, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPropertySet)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbPropertySet)
  AEC_VERSION (AECDbPropertySet, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbPropertySetDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbPropertySetDef)
  AEC_VERSION (AECDbPropertySetDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRailing)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbRailing)
  AEC_VERSION (AECDbRailing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRailingStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbRailingStyle)
  AEC_VERSION (AECDbRailingStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRefDoc)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbRefDoc)
  AEC_VERSION (AECDbRefDoc, 1);
  FIELD_T (reference, 2);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoof)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbRoof)
  AEC_VERSION (AECDbRoof, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlabBase)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbSlabBase)
  AEC_VERSION (AECDbSlabBase, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoofSlab)
  AEC_BASE (AECDbSlabBase);
  SUBCLASS (AecDbRoofSlab)
  AEC_VERSION (AECDbRoofSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlabEdgeStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbSlabEdgeStyle)
  AEC_VERSION (AECDbSlabEdgeStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoofSlabEdgeStyle)
  AEC_BASE (AECDbSlabEdgeStyle);
  SUBCLASS (AecDbRoofSlabEdgeStyle)
  AEC_VERSION (AECDbRoofSlabEdgeStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlabStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbSlabStyle)
  AEC_VERSION (AECDbSlabStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbRoofSlabStyle)
  AEC_BASE (AECDbSlabStyle);
  SUBCLASS (AecDbRoofSlabStyle)
  AEC_VERSION (AECDbRoofSlabStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbScheduleDataFormat)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbScheduleDataFormat)
  AEC_VERSION (AECDbScheduleDataFormat, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbScheduleTable)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbScheduleTable)
  AEC_VERSION (AECDbScheduleTable, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbScheduleTableStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbScheduleTableStyle)
  AEC_VERSION (AECDbScheduleTableStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlab)
  AEC_BASE (AECDbSlabBase);
  SUBCLASS (AecDbSlab)
  AEC_VERSION (AECDbSlab, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSlice)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecDbSlice)
  AEC_VERSION (AECDbSlice, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpace)
  AEC_BASE (AECDbCellLayoutTool);
  SUBCLASS (AecDbSpace)
  AEC_VERSION (AECDbSpace, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpaceBoundary)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbSpaceBoundary)
  AEC_VERSION (AECDbSpaceBoundary, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpaceModifier)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AEC_AECDbSPACEMODIFIER)
  AEC_VERSION (AECDbSpaceModifier, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbSpaceStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbSpaceStyle)
  AEC_VERSION (AECDbSpaceStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStair)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbStair)
  AEC_VERSION (AECDbStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStairStyle)
  AEC_VERSION (AECDbStairStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStairWinderStyle)
  AEC_VERSION (AECDbStairWinderStyle, 1);
  FIELD_BS (flags, 70);
  FIELD_HANDLE (type, 5, 340);
  FIELD_BS (tread_in_turn, 71);
  if (_obj->version >= 50)
    {
      FIELD_2RD (initial_turn_point_offset, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderType)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStairWinderType)
  AEC_VERSION (AECDbStairWinderType, 1);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderTypeBalanced)
  AEC_BASE (AECDbStairWinderType);
  SUBCLASS (AecDbStairWinderTypeBalanced)
  AEC_VERSION (AECDbStairWinderTypeBalanced, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderTypeManual)
  AEC_BASE (AECDbStairWinderType);
  SUBCLASS (AecDbStairWinderTypeManual)
  AEC_VERSION (AECDbStairWinderTypeManual, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStairWinderTypeSinglePoint)
  AEC_BASE (AECDbStairWinderType);
  SUBCLASS (AecDbStairWinderTypeSinglePoint)
  AEC_VERSION (AECDbStairWinderTypeSinglePoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbStdSizeOpeningList)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbStdSizeOpeningList)
  AEC_VERSION (AECDbStdSizeOpeningList, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbTextNote)
  AEC_BASE (AECDbObject);
  SUBCLASS (AecDbTextNote)
  AEC_VERSION (AECDbTextNote, 1);
  FIELD_T (note, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVars)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbVars)
  AEC_VERSION (AECDbVars, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVarsArchBase)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecDbVarsArchBase)
  AEC_VERSION (AECDbVarsArchBase, 1);
  FIELD_BS (wall_dimension_mode, 270);
  FIELD_B (default_door_measure_to, 70);
  FIELD_B (default_window_measure_to, 71);
  FIELD_B (wall_display_flags_a8, 72);
  FIELD_B (wall_display_flags_a9, 73);
  FIELD_B (wall_display_flags_aa, 74);
  FIELD_B (wall_display_flags_ab, 75);
  FIELD_B (wall_display_flags_ac, 76);
  FIELD_B (wall_display_flags_ad, 77);
  FIELD_BD (default_roof_thickness, 40);
  FIELD_BD (default_space_height_above_ceiling, 41);
  FIELD_BD (default_floor_boundary_thickness, 42);
  FIELD_BD (default_ceiling_boundary_thickness, 43);
  FIELD_BD (railing_handrail_height, 44);
  FIELD_BD (railing_guardrail_height, 45);
  FIELD_BD (railing_bottomrail_height, 46);
  FIELD_BD (max_slope_riser_height, 47);
  FIELD_BD (min_slope_riser_height, 48);
  FIELD_BD (min_slope_tread_depth, 49);
  FIELD_BD (max_slope_tread_depth, 50);
  FIELD_BD (default_cleanup_radius, 51);
  FIELD_BD (opt_slope_tread_depth, 52);
  FIELD_BD (opt_slope_riser_height, 53);
  FIELD_B (is_stair_presentation_format, 171);
  FIELD_BS (stair_node_osnap, 172);
  FIELD_BS (stair_min_flight_limit_type, 173);
  FIELD_BS (stair_min_treads_per_flight, 174);
  FIELD_BD (stair_min_height_per_flight, 54);
  FIELD_BS (u_shape_stair_alignment, 175);
  FIELD_BD (u_shape_stair_offset, 55);
  FIELD_BS (stair_spiral_arc_constraint, 176);
  FIELD_BD (stair_spiral_arc_total, 56);
  FIELD_BD (stair_spiral_arc_per_tread, 57);
  FIELD_BD (stair_spiral_radius, 58);
  FIELD_BD (headroom_height, 140);
  FIELD_BD (side_clearance, 59);
  FIELD_B (stair_height_measure, 177);
  FIELD_BD (autosnap_radius, 141);
  FIELD_B (is_use_center_line_as_graph_line, 78);
  FIELD_B (is_autosnap_wall_baselines, 271);
  FIELD_B (is_autosnap_grid_edited_baselines, 79);
  if (_obj->version >= 40)
    {
      FIELD_BS (stair_max_flight_limit_type, 0);
      FIELD_BS (stair_max_treads_per_flight, 0);
      FIELD_BD (stair_max_height_per_flight, 0);
      FIELD_B (unknown_138, 0);
      if (_obj->version > 40)
        {
          FIELD_RCd (unknown_148, 0);
          if (_obj->version >= 50)
            {
              FIELD_B (auto_detect_adjacencies, 0);
              FIELD_B (display_attach_changes_warnings, 0);
              FIELD_BD (max_auto_adjacency_dist, 0);
              FIELD_T (space_offset_standard, 0);
              FIELD_T (unknown_160, 0);
              if (_obj->version >= 60)
                {
                  FIELD_BD (space_maximum_gap_size, 0);
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVarsDwgSetup)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecDbVarsDwgSetup)
  AEC_VERSION (AECDbVarsDwgSetup, 20);
  FIELD_B (is_scale_on_insert_enabled, 0);
  FIELD_BS (linear_unit, 0);
  if (_obj->version < 40)
    {
      FIELD_BS (linear_disp_format, 0);
      FIELD_BS (linear_precision, 0);
      FIELD_BS (angular_disp_format, 0);
      FIELD_BS (angular_azimuth_old, 0);
      FIELD_BS (angular_precision, 0);
    }
  else
    {
      FIELD_BS (angular_azimuth, 0);
    }
  FIELD_BS (elevation_precision, 0);
  FIELD_BS (coordinate_precision, 0);
  FIELD_3BD (dwg_base_pt, 0);
  FIELD_3BD (base_pt_ne, 0);
  FIELD_BD (north_rotation_degrees, 0);
  FIELD_BD (drawing_scale, 0);
  FIELD_BD (vertical_scale, 0);
  FIELD_BD (text_height, 0);
  FIELD_BS (area_display_unit, 0);
  FIELD_BS (area_precision, 0);
  FIELD_T (area_suffix, 0);
  FIELD_BS (volume_display_unit, 0);
  FIELD_BS (volume_precision, 0);
  FIELD_T (volume_suffix, 0);
  FIELD_BL (civil_state_flag1, 0);
  FIELD_BL (civil_state_flag2, 0);
  FIELD_BL (civil_state_flag3, 0);
  FIELD_BS (civil_dimaltd, 0);
  FIELD_T (civil_text_style, 0);
  FIELD_T (civil_dimpost, 0);
  FIELD_T (civil_dimapost, 0);
  FIELD_BD (civil_dimexo, 0);
  FIELD_BD (civil_dimscale, 0);
  FIELD_BD (civil_dimaltf, 0);
  FIELD_T (layer_standard, 0);
  FIELD_T (unknown_110, 0);
  FIELD_HANDLE (unknown_120, 4, 0);
  FIELD_BD (facet_deviation, 0);
  FIELD_T (layer_file, 0);
  if (_obj->version >= 30)
    {
      FIELD_B (is_superscript_mm_used, 0);
      FIELD_B (is_trailing_zeroes_for_superscript_suppressed, 0);
      FIELD_B (elevation_label_plus, 0);
      FIELD_B (elevation_label_plus_minus, 0);
      FIELD_BS (current_dim_unit, 0);
    }
  if (_obj->version >= 40)
    {
      FIELD_B (create_dim_override, 0);
      FIELD_B (non_x_ref_configurations, 0);
      FIELD_BS (max_facets_on_circle, 0);
      FIELD_B (always_import_layer_key_style, 0);
      FIELD_BL (last_layer_style_update_time_low, 0);
      FIELD_BL (last_layer_style_update_time_high, 0);
    }
  if (_obj->version > 40)
    {
      if (_obj->version < 70)
        {
          FIELD_RCd (version_history_flags_rc, 0);
        }
      else
        {
          FIELD_BL (version_history_flags, 0);
        }
    }
  if (_obj->version >= 60)
    {
      FIELD_BS (unknown_16e, 0);
      FIELD_BS (unknown_170, 0);
      FIELD_BS (unknown_172, 0);
      FIELD_BS (unknown_174, 0);
      if (_obj->unknown_16e >= 7)
        {
          FIELD_T (unknown_178, 0);
        }
    }
  if (_obj->version >= 70)
    {
      FIELD_B (is_geometry_sharing_enabled, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbVarsMunich)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecDbVarsMunich)
  AEC_VERSION (AECDbVarsMunich, 1);
  FIELD_B (unknown_178, 64);
  FIELD_T (width_opening, 1);
  FIELD_T (height_opening, 1);
  FIELD_T (sill_height_opening, 1);
  FIELD_T (head_height_opening, 1);
  FIELD_T (width_window, 1);
  FIELD_T (height_window, 1);
  FIELD_T (sill_height_window, 1);
  FIELD_T (head_height_window, 1);
  FIELD_T (rough_width_opening, 1);
  FIELD_T (rough_height_opening, 1);
  FIELD_T (width_door, 1);
  FIELD_T (height_door, 1);
  FIELD_T (sill_height_door, 1);
  FIELD_T (head_height_door, 1);
  FIELD_T (rough_width_door, 1);
  FIELD_T (rough_height_door, 1);
  FIELD_T (stair_prefix, 1);
  FIELD_B (is_update_points_immediately, 65);
  FIELD_BL (num_scaled_dim_styles, 0);
  HANDLE_VECTOR (scaled_dim_styles, num_scaled_dim_styles, 4, 330);
  if (_obj->version >= 40)
    {
      FIELD_BS (underline_override, 0);
      FIELD_BS (is_display_door_label_in_cent, 0);
      FIELD_BS (is_display_window_label_in_cent, 0);
      FIELD_BS (is_display_opening_label_in_cent, 0);
      FIELD_BS (is_display_stair_label_in_cent, 0);
    }
  if (aec_version >= 70)
    {
      FIELD_B (unknown_184, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWall)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbWall)
  AEC_VERSION (AECDbWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWallModStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbWallModStyle)
  AEC_VERSION (AECDbWallModStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWallStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbWallStyle)
  AEC_VERSION (AECDbWallStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindow)
  AEC_BASE (AECDbOpenFiller);
  SUBCLASS (AecDbWindow)
  AEC_VERSION (AECDbWindow, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindowAssembly)
  AEC_BASE (AECDbGridAssembly);
  SUBCLASS (AecDbWindowAssembly)
  AEC_VERSION (AECDbWindowAssembly, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindowAssemblyStyle)
  AEC_BASE (AECDbGridAssemblyStyle);
  SUBCLASS (AecDbWindowAssemblyStyle)
  AEC_VERSION (AECDbWindowAssemblyStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbWindowStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbWindowStyle)
  AEC_VERSION (AECDbWindowStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbZone)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AecDbZone)
  AEC_VERSION (AECDbZone, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbZoneDef)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbZoneDef)
  AEC_VERSION (AECDbZoneDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDbZoneStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecDbZoneStyle)
  AEC_VERSION (AECDbZoneStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDimensionOverride)
  AEC_VERSION (AECDimensionOverride, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDimensionOverrideData)
  AEC_VERSION (AECDimensionOverrideData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataOffset)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataOffset)
  AEC_VERSION (AECDimensionOverrideDataOffset, 1);
  FIELD_3BD (offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataTargetExtLinePositions)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataTargetExtLinePositions)
  AEC_VERSION (AECDimensionOverrideDataTargetExtLinePositions, 1);
  FIELD_BS (target_mode_1, 0);
  FIELD_BS (target_mode_2, 0);
  FIELD_BS (target_mode_4, 0);
  FIELD_BS (facing_side, 0);
  FIELD_BL (num_components, 0);
  AEC_REPEAT (_obj->num_components, components, Dwg_AECDimensionOverrideDataTargetExtLinePositions_components, i1)
      FIELD_BS (components[i1].component_id, 0);
      FIELD_BS (components[i1].component_mode_1, 0);
      FIELD_BS (components[i1].component_mode_2, 0);
      FIELD_BS (components[i1].component_mode_4, 0);
  AEC_END_REPEAT (components)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataText)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataText)
  AEC_VERSION (AECDimensionOverrideDataText, 1);
  FIELD_B (unknown_40, 0);
  FIELD_B (unknown_41, 0);
  FIELD_B (is_use_text_measurement, 0);
  FIELD_BD (measurement_d, 0);
  FIELD_B (is_visible, 0);
  FIELD_T (measurement_s, 0);
  FIELD_B (is_underline, 0);
  FIELD_T (prefix, 0);
  FIELD_T (suffix, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDataVisibility)
  AEC_BASE (AECDimensionOverrideData);
  SUBCLASS (AecDimensionOverrideDataVisibility)
  AEC_VERSION (AECDimensionOverrideDataVisibility, 1);
  FIELD_B (is_visible, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideDimTarget)
  AEC_BASE (AECDimensionOverride);
  SUBCLASS (AECDimensionOverrideDimTarget)
  AEC_VERSION (AECDimensionOverrideDimTarget, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideExtLine)
  AEC_BASE (AECDimensionOverride);
  SUBCLASS (AecDimensionOverrideExtLine)
  AEC_VERSION (AECDimensionOverrideExtLine, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyLogical)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDimensionOverrideKeyLogical)
  AEC_VERSION (AECDimensionOverrideKeyLogical, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyDimTarget)
  AEC_BASE (AECDimensionOverrideKeyLogical);
  SUBCLASS (AECDimensionOverrideKeyDimTarget)
  AEC_VERSION (AECDimensionOverrideKeyDimTarget, 1);
  FIELD_RC (target_type, 0);
  if (_obj->target_type == 0 || _obj->target_type == 2)
    {
      FIELD_HANDLE (target_soft_target, 4, 0);
    }
  if (_obj->target_type == 1 || _obj->target_type == 3)
    {
      FIELD_HANDLE (target_target, 5, 0);
    }
  if (_obj->target_type == 3)
    {
      FIELD_RC (target_flag, 0);
    }
  if (_obj->target_type == 1 || _obj->target_type == 3)
    {
      FIELD_T (target_handle, 0);
    }
  if (_obj->target_type == 2 || _obj->target_type == 3)
    {
      FIELD_HANDLE (target_path, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyDimTargetComponents)
  AEC_BASE (AECDimensionOverrideKeyDimTarget);
  SUBCLASS (AECDimensionOverrideKeyDimTargetComponents)
  AEC_VERSION (AECDimensionOverrideKeyDimTargetComponents, 1);
  FIELD_RC (target_style_type, 0);
  if (_obj->target_style_type == 0 || _obj->target_style_type == 2)
    {
      FIELD_HANDLE (target_style_soft_target, 4, 0);
    }
  if (_obj->target_style_type == 1 || _obj->target_style_type == 3)
    {
      FIELD_HANDLE (target_style_target, 5, 0);
    }
  if (_obj->target_style_type == 3)
    {
      FIELD_RC (target_style_flag, 0);
    }
  if (_obj->target_style_type == 1 || _obj->target_style_type == 3)
    {
      FIELD_T (target_style_handle, 0);
    }
  if (_obj->target_style_type == 2 || _obj->target_style_type == 3)
    {
      FIELD_HANDLE (target_style_path, 5, 0);
    }
  FIELD_BS (dimension_rule, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeyExtensionLine)
  AEC_BASE (AECDimensionOverrideKeyLogical);
  SUBCLASS (AecDimensionOverrideKeyExtensionLine)
  AEC_VERSION (AECDimensionOverrideKeyExtensionLine, 1);
  FIELD_BL (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AECDimensionOverrideKeyExtensionLine_points, i1)
      FIELD_3BD (points[i1].point_location, 0);
      if (_obj->version >= 50)
        {
          FIELD_BS (points[i1].point_type, 0);
          FIELD_BS (points[i1].point_category, 0);
          FIELD_BS (points[i1].point_index, 0);
        }
      else
        {
          FIELD_BL (points[i1].point_type_bl, 0);
          FIELD_BL (points[i1].point_category_bl, 0);
          FIELD_BL (points[i1].point_index_bl, 0);
        }
      FIELD_T (points[i1].point_group, 0);
      FIELD_RC (points[i1].point_primary_object_type, 0);
      if (_obj->points[i1].point_primary_object_type == 0 || _obj->points[i1].point_primary_object_type == 2)
        {
          FIELD_HANDLE (points[i1].point_primary_object_soft_target, 4, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 1 || _obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_primary_object_target, 5, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_RC (points[i1].point_primary_object_flag, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 1 || _obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_T (points[i1].point_primary_object_handle, 0);
        }
      if (_obj->points[i1].point_primary_object_type == 2 || _obj->points[i1].point_primary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_primary_object_path, 5, 0);
        }
      FIELD_RC (points[i1].point_secondary_object_type, 0);
      if (_obj->points[i1].point_secondary_object_type == 0 || _obj->points[i1].point_secondary_object_type == 2)
        {
          FIELD_HANDLE (points[i1].point_secondary_object_soft_target, 4, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 1 || _obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_secondary_object_target, 5, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_RC (points[i1].point_secondary_object_flag, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 1 || _obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_T (points[i1].point_secondary_object_handle, 0);
        }
      if (_obj->points[i1].point_secondary_object_type == 2 || _obj->points[i1].point_secondary_object_type == 3)
        {
          FIELD_HANDLE (points[i1].point_secondary_object_path, 5, 0);
        }
      FIELD_BS (points[i1].point_tag, 0);
  AEC_END_REPEAT (points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeySegment)
  AEC_BASE (AECDimensionOverrideKeyLogical);
  SUBCLASS (AecDimensionOverrideKeySegment)
  AEC_VERSION (AECDimensionOverrideKeySegment, 1);
  FIELD_BL (num_start_points, 0);
  AEC_REPEAT (_obj->num_start_points, start_points, Dwg_AECDimensionOverrideKeySegment_start_points, i1)
      FIELD_3BD (start_points[i1].start_point_location, 0);
      if (_obj->version >= 50)
        {
          FIELD_BS (start_points[i1].start_point_type, 0);
          FIELD_BS (start_points[i1].start_point_category, 0);
          FIELD_BS (start_points[i1].start_point_index, 0);
        }
      else
        {
          FIELD_BL (start_points[i1].start_point_type_bl, 0);
          FIELD_BL (start_points[i1].start_point_category_bl, 0);
          FIELD_BL (start_points[i1].start_point_index_bl, 0);
        }
      FIELD_T (start_points[i1].start_point_group, 0);
      FIELD_RC (start_points[i1].start_point_primary_object_type, 0);
      if (_obj->start_points[i1].start_point_primary_object_type == 0 || _obj->start_points[i1].start_point_primary_object_type == 2)
        {
          FIELD_HANDLE (start_points[i1].start_point_primary_object_soft_target, 4, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 1 || _obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_primary_object_target, 5, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_RC (start_points[i1].start_point_primary_object_flag, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 1 || _obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_T (start_points[i1].start_point_primary_object_handle, 0);
        }
      if (_obj->start_points[i1].start_point_primary_object_type == 2 || _obj->start_points[i1].start_point_primary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_primary_object_path, 5, 0);
        }
      FIELD_RC (start_points[i1].start_point_secondary_object_type, 0);
      if (_obj->start_points[i1].start_point_secondary_object_type == 0 || _obj->start_points[i1].start_point_secondary_object_type == 2)
        {
          FIELD_HANDLE (start_points[i1].start_point_secondary_object_soft_target, 4, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 1 || _obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_secondary_object_target, 5, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_RC (start_points[i1].start_point_secondary_object_flag, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 1 || _obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_T (start_points[i1].start_point_secondary_object_handle, 0);
        }
      if (_obj->start_points[i1].start_point_secondary_object_type == 2 || _obj->start_points[i1].start_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (start_points[i1].start_point_secondary_object_path, 5, 0);
        }
      FIELD_BS (start_points[i1].start_point_tag, 0);
  AEC_END_REPEAT (start_points)
  FIELD_BL (num_end_points, 0);
  AEC_REPEAT (_obj->num_end_points, end_points, Dwg_AECDimensionOverrideKeySegment_end_points, i1)
      FIELD_3BD (end_points[i1].end_point_location, 0);
      if (_obj->version >= 50)
        {
          FIELD_BS (end_points[i1].end_point_type, 0);
          FIELD_BS (end_points[i1].end_point_category, 0);
          FIELD_BS (end_points[i1].end_point_index, 0);
        }
      else
        {
          FIELD_BL (end_points[i1].end_point_type_bl, 0);
          FIELD_BL (end_points[i1].end_point_category_bl, 0);
          FIELD_BL (end_points[i1].end_point_index_bl, 0);
        }
      FIELD_T (end_points[i1].end_point_group, 0);
      FIELD_RC (end_points[i1].end_point_primary_object_type, 0);
      if (_obj->end_points[i1].end_point_primary_object_type == 0 || _obj->end_points[i1].end_point_primary_object_type == 2)
        {
          FIELD_HANDLE (end_points[i1].end_point_primary_object_soft_target, 4, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 1 || _obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_primary_object_target, 5, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_RC (end_points[i1].end_point_primary_object_flag, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 1 || _obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_T (end_points[i1].end_point_primary_object_handle, 0);
        }
      if (_obj->end_points[i1].end_point_primary_object_type == 2 || _obj->end_points[i1].end_point_primary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_primary_object_path, 5, 0);
        }
      FIELD_RC (end_points[i1].end_point_secondary_object_type, 0);
      if (_obj->end_points[i1].end_point_secondary_object_type == 0 || _obj->end_points[i1].end_point_secondary_object_type == 2)
        {
          FIELD_HANDLE (end_points[i1].end_point_secondary_object_soft_target, 4, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 1 || _obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_secondary_object_target, 5, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_RC (end_points[i1].end_point_secondary_object_flag, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 1 || _obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_T (end_points[i1].end_point_secondary_object_handle, 0);
        }
      if (_obj->end_points[i1].end_point_secondary_object_type == 2 || _obj->end_points[i1].end_point_secondary_object_type == 3)
        {
          FIELD_HANDLE (end_points[i1].end_point_secondary_object_path, 5, 0);
        }
      FIELD_BS (end_points[i1].end_point_tag, 0);
  AEC_END_REPEAT (end_points)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideKeySegmentAtIndex)
  AEC_BASE (AECDimensionOverrideKeySegment);
  SUBCLASS (AecDimensionOverrideKeySegmentAtIndex)
  AEC_VERSION (AECDimensionOverrideKeySegmentAtIndex, 1);
  FIELD_BL (index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDimensionOverrideSegment)
  AEC_BASE (AECDimensionOverride);
  SUBCLASS (AecDimensionOverrideSegment)
  AEC_VERSION (AECDimensionOverrideSegment, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispComp2dSection)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecDispComp2dSection)
  AEC_VERSION (AECDispComp2dSection, 1);
  FIELD_T (component_name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispCompGaCustom)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecDispCompGaCustom)
  AEC_VERSION (AECDispCompGaCustom, 1);
  FIELD_BS (component_type, 70);
  FIELD_T (name, 3);
  AEC_OBJ (obj_d8);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDispCompHatch)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecDispCompHatch)
  AEC_VERSION (AECDispCompHatch, 1);
  FIELD_BS (hatch_type, 72);
  FIELD_T (name, 2);
  FIELD_BD (custom_spacing, 41);
  FIELD_BD (angle, 42);
  FIELD_B (orientation, 73);
  FIELD_BD (user_defined_spacing, 43);
  FIELD_B (is_double, 74);
  if (_obj->version >= 40)
    {
      FIELD_BD (offset_x, 0);
      FIELD_BD (offset_y, 0);
      if (_obj->version >= 70)
        {
          FIELD_B (unknown_110, 0);
          FIELD_BD (unknown_118, 0);
          FIELD_BD (unknown_120, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeCellFormat)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDisplayThemeCellFormat)
  AEC_VERSION (AECDisplayThemeCellFormat, 1);
  FIELD_HANDLE (text_style, 5, 0);
  FIELD_BD (height, 0);
  FIELD_BD (gap, 0);
  FIELD_BS (rotation, 0);
  FIELD_BS (symbol, 0);
  FIELD_RC (unknown_54, 0);
  FIELD_T (title, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeComponentBase)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDisplayThemeComponentBase)
  AEC_VERSION (AECDisplayThemeComponentBase, 1);
  FIELD_T (name, 0);
  AEC_OBJ (obj_40);
  FIELD_RC (unknown_48, 0);
  AEC_OBJ (obj_50);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeRuleBase)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecDisplayThemeRuleBase)
  AEC_VERSION (AECDisplayThemeRuleBase, 1);
  FIELD_RC (unknown_38, 0);
  AEC_SUB (sub_rules, AECImpArray);
  FIELD_BS (type, 0);
  FIELD_BS (condition, 0);
  FIELD_BS (operator_, 0);
  FIELD_BS (value_type, 0);
  if (_obj->value_type == 3 || _obj->value_type == 19)
    {
      FIELD_BL (value_long, 0);
    }
  if (_obj->value_type == 5)
    {
      FIELD_BD (value_real, 0);
    }
  if (_obj->value_type == 8)
    {
      FIELD_T (value_text, 0);
    }
  if (_obj->value_type == 11)
    {
      FIELD_B (value_bool, 0);
    }
  if (_obj->value_type == 8204)
    {
      FIELD_BL (num_value_items, 0);
      AEC_REPEAT (_obj->num_value_items, value_items, Dwg_AECDisplayThemeRuleBase_value_items, i1)
          FIELD_BS (value_items[i1].value_item_type, 0);
          if (_obj->value_items[i1].value_item_type == 3 || _obj->value_items[i1].value_item_type == 19)
            {
              FIELD_BL (value_items[i1].value_item_long, 0);
            }
          if (_obj->value_items[i1].value_item_type == 5)
            {
              FIELD_BD (value_items[i1].value_item_real, 0);
            }
          if (_obj->value_items[i1].value_item_type == 8)
            {
              FIELD_T (value_items[i1].value_item_text, 0);
            }
          if (_obj->value_items[i1].value_item_type == 11)
            {
              FIELD_B (value_items[i1].value_item_bool, 0);
            }
          if (_obj->value_items[i1].value_item_type == 8204)
            {
              AEC_UNSUPPORTED (AECDisplayThemeRuleBase, "nested AECVariant array");
            }
      AEC_END_REPEAT (value_items)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDisplayThemeScheduleDataRule)
  AEC_BASE (AECDisplayThemeRuleBase);
  SUBCLASS (AecDisplayThemeScheduleDataRule)
  AEC_VERSION (AECDisplayThemeScheduleDataRule, 1);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (property_def_index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMuntinsBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecMuntinsBlock)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECDoorMuntinsBlock)
  AEC_BASE (AECMuntinsBlock);
  SUBCLASS (AecDoorMuntinsBlock)
  AEC_VERSION (AECDoorMuntinsBlock, 40);
  FIELD_T (t2, 2);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_B (b70, 70);
  FIELD_B (b71, 71);
  FIELD_BS (bs280, 280);
  FIELD_RCd (rc281, 281);
  FIELD_RCd (rc282, 282);
  FIELD_RCd (rc283, 283);
  FIELD_RCd (rc284, 284);
  FIELD_RCd (rc285, 285);
  FIELD_RCd (rc286, 286);
  FIELD_RCd (rc288, 288);
  FIELD_RCd (rc287, 287);
  FIELD_BD (unknown_108, 0);
  FIELD_BD (unknown_110, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECEdgeJointConnection)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecEdgeJointConnection)
  AEC_VERSION (AECEdgeJointConnection, 1);
  FIELD_2RD (direction, 40);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFormulaData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecFormulaData)
  AEC_VERSION (AECFormulaData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFormulaDataProp)
  AEC_BASE (AECFormulaData);
  SUBCLASS (AecFormulaDataProp)
  AEC_VERSION (AECFormulaDataProp, 1);
  FIELD_HANDLE (data_format, 5, 0);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (property_def_index, 0);
  FIELD_B (is_local, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFormulaDataQuantity)
  AEC_BASE (AECFormulaData);
  SUBCLASS (AecFormulaDataQuantity)
  AEC_VERSION (AECFormulaDataQuantity, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceSurfaceData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AECImpObj)
  AEC_VERSION (AECSpaceSurfaceData, 1);
  FIELD_T (name, 0);
  FIELD_BL (surface_type, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (properties, 5, 0);
  FIELD_BD (thickness, 0);
  AEC_SUB (array_60, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeProfile)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeProfile)
  AEC_VERSION (AECGeProfile, 1);
  AEC_SUB (rings, AECImpArray);
  FIELD_BS (unknown_78, 70);
  if (_obj->version >= 50)
    {
      AEC_OBJ (attribute);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurface)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecFreeformSpaceSurface)
  AEC_VERSION (AECFreeformSpaceSurface, 1);
  FIELD_BL (face_id, 0);
  FIELD_3BD (ecs_origin, 0);
  FIELD_3BD (ecs_x_axis, 0);
  FIELD_3BD (ecs_y_axis, 0);
  FIELD_3BD (ecs_z_axis, 0);
  AEC_SUB (unknown_a0, AECSpaceSurfaceData);
  AEC_SUB (unknown_140, AECGeProfile);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceSurfaceComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceSurfaceComponent)
  AEC_VERSION (AECSpaceSurfaceComponent, 1);
  FIELD_BD (height, 0);
  FIELD_BD (width, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_BD (location, 0);
  FIELD_T (name, 0);
  FIELD_BL (type, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_B (const_1, 0);
  FIELD_RC (unknown_70, 0);
  FIELD_HANDLE (properties, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfaceComponent)
  AEC_BASE (AECSpaceSurfaceComponent);
  SUBCLASS (AecFreeformSpaceSurfaceComponent)
  AEC_VERSION (AECFreeformSpaceSurfaceComponent, 1);
  AEC_SUB (profile, AECGeProfile);
  AEC_SUB (unknown_component, AECSpaceSurfaceComponent);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfaceCurved)
  AEC_BASE (AECFreeformSpaceSurface);
  SUBCLASS (AecFreeformSpaceSurfaceCurved)
  AEC_VERSION (AECFreeformSpaceSurfaceCurved, 1);
  FIELD_BD (deviation, 0);
  AEC_SUB (array_158, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfaceCylinder)
  AEC_BASE (AECFreeformSpaceSurfaceCurved);
  SUBCLASS (AecFreeformSpaceSurfaceCylinder)
  AEC_VERSION (AECFreeformSpaceSurfaceCylinder, 1);
  FIELD_BD (radius, 0);
  FIELD_RC (is_ccw, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECFreeformSpaceSurfacePlane)
  AEC_BASE (AECFreeformSpaceSurface);
  SUBCLASS (AecFreeformSpaceSurfacePlane)
  AEC_VERSION (AECFreeformSpaceSurfacePlane, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanup)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaCleanup)
  AEC_VERSION (AECGaCleanup, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanupButt)
  AEC_BASE (AECGaCleanup);
  SUBCLASS (AecGaCleanupButt)
  AEC_VERSION (AECGaCleanupButt, 1);
  FIELD_BD (cut_offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanupMitreDouble)
  AEC_BASE (AECGaCleanup);
  SUBCLASS (AecGaCleanupMitreDouble)
  AEC_VERSION (AECGaCleanupMitreDouble, 1);
  FIELD_BD (top_cut_offset, 40);
  FIELD_BD (bottom_cut_offset, 41);
  FIELD_2RD (middle_point_offset, 10);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCleanupMitreSingle)
  AEC_BASE (AECGaCleanup);
  SUBCLASS (AecGaCleanupMitreSingle)
  AEC_VERSION (AECGaCleanupMitreSingle, 1);
  FIELD_BD (top_cut_offset, 40);
  FIELD_BD (bottom_cut_offset, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaComponentSet)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaComponentSet)
  AEC_VERSION (AECGaComponentSet, 1);
  FIELD_BS (next_index, 70);
  AEC_SUB (array_40, AECImpArray);
  AEC_SUB (array_80, AECImpArray);
  AEC_SUB (array_c0, AECImpArray);
  AEC_SUB (array_100, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaCustomBlock)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaCustomBlock)
  AEC_VERSION (AECGaCustomBlock, 1);
  FIELD_BS (x_position, 71);
  FIELD_HANDLE (block, 5, 341);
  FIELD_3BD (insertion_offset, 15);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGaInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGaInterference)
  AEC_VERSION (AECGaInterference, 1);
  FIELD_HANDLE (interference_object, 4, 330);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCompCurve2d)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeCompCurve2d)
  AEC_VERSION (AECGeCompCurve2d, 1);
  FIELD_BS (segments_obj_version, 0);
  FIELD_T (segments_name, 0);
  FIELD_BS (segments_version, 0);
  FIELD_BL (num_segments, 0);
  AEC_OBJVEC (segments, num_segments, i1);
  FIELD_BS (unknown_78, 70);
  FIELD_B (is_closed, 0);
  AEC_REPEAT (_obj->num_segments, vertices, Dwg_AECGeCompCurve2d_vertices, i1)
      FIELD_B (vertices[i1].vertex_is_line, 0);
      FIELD_BD (vertices[i1].vertex_x, 0);
      FIELD_BD (vertices[i1].vertex_y, 0);
      if (!_obj->vertices[i1].vertex_is_line)
        {
          FIELD_BD (vertices[i1].vertex_bulge, 0);
        }
  AEC_END_REPEAT (vertices)
  if (!_obj->is_closed)
    {
      FIELD_BD (end_point_x, 0);
      FIELD_BD (end_point_y, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_OBJ (attribute);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSegment2d)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeSegment2d)
  AEC_VERSION (AECGeSegment2d, 1);
  FIELD_BS (flags, 70);
  if (_obj->version >= 40)
    {
      FIELD_RC (position, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_OBJ (attribute);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCompSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeCompSegment)
  AEC_VERSION (AECGeCompSegment, 1);
  FIELD_BS (gs_marker, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridAssemblyDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeGridAssemblyDef)
  AEC_VERSION (AECGeGridAssemblyDef, 1);
  AEC_SUB (array_38, AECImpArray);
  AEC_SUB (array_78, AECImpArray);
  AEC_SUB (array_b8, AECImpArray);
  AEC_OBJ (obj_f8);
  AEC_OBJ (obj_100);
  AEC_OBJ (obj_108);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCustomAssemblyDef)
  AEC_BASE (AECGeGridAssemblyDef);
  SUBCLASS (AecGeCustomAssemblyDef)
  AEC_VERSION (AECGeCustomAssemblyDef, 1);
  AEC_OBJ (obj_120);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCustomGrid)
  AEC_BASE (AECGeGridAssemblyDef);
  SUBCLASS (AecGeCustomGrid)
  AEC_VERSION (AECGeCustomGrid, 1);
  FIELD_BL (next_segment_index, 90);
  FIELD_BL (next_node_index, 91);
  FIELD_BL (bl92, 92);
  FIELD_BL (bl93, 93);
  AEC_SUB (segments, AECImpArray);
  AEC_SUB (nodes, AECImpArray);
  AEC_SUB (array_1b0, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeCustomGridSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeCustomGridSegment)
  AEC_VERSION (AECGeCustomGridSegment, 1);
  FIELD_BL (bl90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUV)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeGridUV)
  AEC_VERSION (AECGeGridUV, 1);
  FIELD_BD (x_dimension, 46);
  FIELD_BD (y_dimension, 47);
  FIELD_BD (x_bay_size, 44);
  FIELD_BD (y_bay_size, 45);
  FIELD_BD (x_start_offset, 40);
  FIELD_BD (x_end_offset, 42);
  FIELD_BD (y_start_offset, 41);
  FIELD_BD (y_end_offset, 43);
  FIELD_BS (x_spacing_type, 70);
  FIELD_BS (y_spacing_type, 71);
  FIELD_BL (next_index, 90);
  AEC_SUB (array_88, AECImpArray);
  AEC_SUB (array_c8, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVRadial)
  AEC_BASE (AECGeGridUV);
  SUBCLASS (AecGeGridUVRadial)
  AEC_VERSION (AECGeGridUVRadial, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVRect)
  AEC_BASE (AECGeGridUV);
  SUBCLASS (AecGeGridUVRect)
  AEC_VERSION (AECGeGridUVRect, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVW)
  AEC_BASE (AECGeGridUV);
  SUBCLASS (AecGeGridUVW)
  AEC_VERSION (AECGeGridUVW, 1);
  FIELD_BD (z_dimension, 43);
  FIELD_BD (z_bay_size, 42);
  FIELD_BD (z_start_offset, 40);
  FIELD_BD (z_end_offset, 41);
  FIELD_BS (z_spacing_type, 70);
  AEC_SUB (array_138, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeGridUVWRect)
  AEC_BASE (AECGeGridUVW);
  SUBCLASS (AecGeGridUVWRect)
  AEC_VERSION (AECGeGridUVWRect, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDef)
  AEC_BASE (AECGeGridAssemblyDef);
  SUBCLASS (AecGeNestedGridDef)
  AEC_VERSION (AECGeNestedGridDef, 1);
  FIELD_BS (division_index, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivision)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridDivision)
  AEC_VERSION (AECGeNestedGridDivision, 1);
  FIELD_BS (orientation, 70);
  FIELD_BS (bs71, 71);
  FIELD_BD (start_offset, 40);
  FIELD_BD (end_offset, 41);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionByBaseHeights)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionByBaseHeights)
  AEC_VERSION (AECGeNestedGridDivisionByBaseHeights, 1);
  FIELD_BD (baseline_offset, 40);
  FIELD_BD (base_height_offset, 41);
  FIELD_RC (division_type, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionByRise)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionByRise)
  AEC_VERSION (AECGeNestedGridDivisionByRise, 1);
  FIELD_BD (rise_offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionDivideBy)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionDivideBy)
  AEC_VERSION (AECGeNestedGridDivisionDivideBy, 1);
  FIELD_BS (cell_count, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionManual)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionManual)
  AEC_VERSION (AECGeNestedGridDivisionManual, 1);
  AEC_SUB (array_68, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionManualEdgeDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridDivisionManualEdgeDef)
  AEC_VERSION (AECGeNestedGridDivisionManualEdgeDef, 1);
  FIELD_BS (offset_origin, 70);
  FIELD_BD (offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionPline)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionPline)
  AEC_VERSION (AECGeNestedGridDivisionPline, 1);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridDivisionRepeat)
  AEC_BASE (AECGeNestedGridDivision);
  SUBCLASS (AecGeNestedGridDivisionRepeat)
  AEC_VERSION (AECGeNestedGridDivisionRepeat, 1);
  FIELD_BD (cell_dimension, 40);
  FIELD_BS (adjustment_type, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridEdgeDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridEdgeDef)
  AEC_VERSION (AECGeNestedGridEdgeDef, 40);
  FIELD_T (name, 3);
  FIELD_BS (bs70, 70);
  FIELD_BS (is_auto_adjust_depth, 71);
  FIELD_BD (width, 40);
  FIELD_BD (depth, 41);
  FIELD_BD (y_offset, 42);
  FIELD_BD (x_offset, 43);
  FIELD_BD (start_offset, 44);
  FIELD_BD (end_offset, 45);
  FIELD_HANDLE (profile_definition, 5, 340);
  FIELD_BD (profile_rotation, 46);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridInfillDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNestedGridInfillDef)
  AEC_VERSION (AECGeNestedGridInfillDef, 40);
  FIELD_T (name, 3);
  FIELD_BS (bs70, 70);
  FIELD_BD (offset, 40);
  FIELD_BS (alignment, 71);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridInfillArch)
  AEC_BASE (AECGeNestedGridInfillDef);
  SUBCLASS (AecGeNestedGridInfillArch)
  AEC_VERSION (AECGeNestedGridInfillArch, 1);
  FIELD_HANDLE (infill_style, 5, 340);
  FIELD_BD (panel_thickness, 40);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNestedGridSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeNestedGridSegment)
  AEC_VERSION (AECGeNestedGridSegment, 1);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgCellAssignment)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgCellAssignment)
  AEC_VERSION (AECGeNgCellAssignment, 1);
  AEC_OBJ (obj_38);
  AEC_OBJ (obj_40);
  FIELD_BS (bs71, 71);
  FIELD_BS (infill_index, 70);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgCellMergeData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgCellMergeData)
  AEC_VERSION (AECGeNgCellMergeData, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_BL (num_vec_50, 0);
  FIELD_VECTOR (vec_50, BS, num_vec_50, 0);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgCellOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgCellOverride)
  AEC_VERSION (AECGeNgCellOverride, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_BS (infill_index, 70);
  FIELD_RC (frame_removal_location_flags, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgDivisionOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgDivisionOverride)
  AEC_VERSION (AECGeNgDivisionOverride, 1);
  FIELD_BS (cell_as_index, 71);
  FIELD_BS (division_index, 70);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgEdgeAssignment)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgEdgeAssignment)
  AEC_VERSION (AECGeNgEdgeAssignment, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (bs70, 70);
  FIELD_BS (edge_definition_index, 71);
  FIELD_BS (bs72, 72);
  FIELD_T (name, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgEdgeOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgEdgeOverride)
  AEC_VERSION (AECGeNgEdgeOverride, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_BS (edge_definition_index, 70);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeNgEdgeProfileOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeNgEdgeProfileOverride)
  AEC_VERSION (AECGeNgEdgeProfileOverride, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BS, num_vec_38, 0);
  FIELD_HANDLE (profile_definition, 5, 340);
  FIELD_RC (rc280, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGePolyline2d)
  AEC_BASE (AECGeCompCurve2d);
  SUBCLASS (AecGePolyline2d)
  AEC_VERSION (AECGePolyline2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRing)
  AEC_BASE (AECGeCompCurve2d);
  SUBCLASS (AecGeRing)
  AEC_VERSION (AECGeRing, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofBody)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofBody)
  AEC_VERSION (AECGeRoofBody, 1);
  FIELD_BD (thickness, 0);
  FIELD_BS (normal_type, 0);
  AEC_OBJ (obj_48);
  AEC_OBJ (obj_50);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofFace)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofFace)
  AEC_VERSION (AECGeRoofFace, 1);
  FIELD_BL (num_unknown_38, 0);
  AEC_3BD_VECTOR (unknown_38, num_unknown_38, 0);
  FIELD_BS (unknown_40, 0);
  FIELD_B (unknown_42, 0);
  FIELD_BL (num_unknown_48, 0);
  FIELD_VECTOR (unknown_48, BL, num_unknown_48, 0);
  FIELD_BS (unknown_50, 0);
  FIELD_BL (unknown_54, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofLine)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofLine)
  AEC_VERSION (AECGeRoofLine, 1);
  FIELD_3BD (start_point, 0);
  FIELD_3BD (end_point, 0);
  FIELD_BS (face_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofProfile)
  AEC_BASE (AECGeProfile);
  SUBCLASS (AecGeRoofProfile)
  AEC_VERSION (AECGeRoofProfile, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofSegment)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeRoofSegment)
  AEC_VERSION (AECGeRoofSegment, 1);
  FIELD_BL (segment_count, 0);
  FIELD_BD (overhang, 40);
  FIELD_BL (num_face_heights, 0);
  FIELD_BL (face_heights_physical_length, 0);
  FIELD_BL (face_heights_grow_length, 0);
  AEC_REPEAT (_obj->num_face_heights, face_heights, Dwg_AECGeRoofSegment_face_heights, i1)
      FIELD_BD (face_heights[i1].face_height, 0);
  AEC_END_REPEAT (face_heights)
  FIELD_BL (num_face_slopes, 0);
  FIELD_BL (face_slopes_physical_length, 0);
  FIELD_BL (face_slopes_grow_length, 0);
  AEC_REPEAT (_obj->num_face_slopes, face_slopes, Dwg_AECGeRoofSegment_face_slopes, i1)
      FIELD_BD (face_slopes[i1].face_slope, 0);
  AEC_END_REPEAT (face_slopes)
  FIELD_BD (base_height, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeRoofSolution)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeRoofSolution)
  AEC_VERSION (AECGeRoofSolution, 1);
  FIELD_BS (measured_normal_to, 63);
  FIELD_BL (num_thickness, 0);
  FIELD_VECTOR (thickness, BD, num_thickness, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSlabEdge)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecGeSlabEdge)
  AEC_VERSION (AECGeSlabEdge, 1);
  FIELD_BS (index, 70);
  FIELD_HANDLE (slab_edge_style, 5, 0);
  FIELD_BD (angle, 40);
  FIELD_BD (overhang, 41);
  FIELD_RC (orientation, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSlabFace)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGeSlabFace)
  AEC_VERSION (AECGeSlabFace, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (id, 70);
  FIELD_BS (bs71, 71);
  FIELD_RC (is_update_needed, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGeSlabLoop)
  AEC_BASE (AECGeRing);
  SUBCLASS (AecGeSlabLoop)
  AEC_VERSION (AECGeSlabLoop, 1);
  FIELD_BS (bs70, 70);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGraphicsStorage)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGraphicsStorage)
  AEC_VERSION (AECGraphicsStorage, 1);
  FIELD_BL (subdivision, 90);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 0);
    }
  else
    {
      FIELD_BS (color_index, 0);
    }
  FIELD_HANDLE (layer, 5, 340);
  FIELD_HANDLE (linetype, 5, 341);
  FIELD_BS (line_weight, 173);
  FIELD_BD (lt_scale, 40);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (unknown_68, 5, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_HANDLE (unknown_70, 5, 0);
      FIELD_BS (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutCell)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayoutCell)
  AEC_VERSION (AECLayoutCell, 1);
  FIELD_BL (index, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGridAssemblyCell)
  AEC_BASE (AECLayoutCell);
  SUBCLASS (AecGridAssemblyCell)
  AEC_VERSION (AECGridAssemblyCell, 1);
  FIELD_BS (flags, 70);
  FIELD_BS (cell_assignment_index, 71);
  FIELD_HANDLE (infill_style, 5, 340);
  if ((_obj->flags & 2) == 0)
    {
      FIELD_BD (interior_min_x, 40);
      FIELD_BD (interior_min_y, 41);
      FIELD_BD (interior_max_x, 42);
      FIELD_BD (interior_max_y, 43);
    }
  else
    {
      AEC_OBJ (interior_profile);
    }
  FIELD_BD (min_x, 44);
  FIELD_BD (min_y, 45);
  FIELD_BD (max_x, 46);
  FIELD_BD (max_y, 47);
  if ((_obj->flags & 8) != 0)
    {
      FIELD_BS (infill_index, 72);
    }
  FIELD_BL (num_cell_path, 0);
  FIELD_VECTOR (cell_path, BS, num_cell_path, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC_OdGeCurve2d)
  FIELD_RCd (type, 280);
  if (_obj->type == 0 || _obj->type == 1)
    {
      FIELD_2RD (unknown_10, 10);
      FIELD_2RD (unknown_28, 10);
    }
  if (_obj->type == 1)
    {
      FIELD_BD (unknown_40, 40);
      FIELD_BD (unknown_48, 40);
      FIELD_BD (unknown_50, 40);
      FIELD_B (is_clockwise, 70);
      if (aec_version >= 70)
        {
          FIELD_BD (unknown_60, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECGridAssemblyEdge)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecGridAssemblyEdge)
  AEC_VERSION (AECGridAssemblyEdge, 1);
  FIELD_BS (flags, 70);
  FIELD_BS (edge_assignment_index, 71);
  FIELD_BL (index, 90);
  AEC_SUB (curve, AEC_OdGeCurve2d);
  FIELD_BL (num_edge_path, 0);
  FIELD_VECTOR (edge_path, BS, num_edge_path, 73);
  AEC_OBJ (start_cleanup);
  AEC_OBJ (end_cleanup);
  if ((_obj->flags & 128) != 0)
    {
      FIELD_BS (edge_definition_index, 72);
    }
  if ((_obj->flags & 4096) != 0)
    {
      FIELD_HANDLE (profile_definition, 5, 340);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImp2dSection)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImp2dSection)
  AEC_VERSION (AECImp2dSection, 1);
  FIELD_HANDLE (style, 5, 340);
  FIELD_HANDLE (elevation_line, 4, 330);
  FIELD_BS (unknown_f8, 70);
  if (_obj->version >= 40)
    {
      AEC_SUB (segment_groups, AECImpArray);
      AEC_TOBJ (unknown_180, AECGeProfile);
      AEC_TOBJ (unknown_188, AEC2dSectionSegmentGroup);
      AEC_SUB (boundaries, AECImpArray);
      if (_obj->version >= 60)
        {
          FIELD_T (unknown_198, 0);
        }
      if (_obj->version >= 50)
        {
          AEC_OBJ (saved_traits_comp_array);
        }
    }
  else
    {
      AEC_SUB (r18_segments, AECImpArray);
      AEC_SUB (r18_boundaries, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImp2dSectionStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImp2dSectionStyle)
  AEC_VERSION (AECImp2dSectionStyle, 1);
  AEC_SUB (components, AECImpArray);
  AEC_SUB (design_rules, AECImpArray);
  if (_obj->version >= 50)
    {
      FIELD_RC (is_keep_hidden_linework_set, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImp2dSectionUnkSubObj)
  AEC_BASE (AECImpObj);
  SUBCLASS (AECImp2dSectionUnkSubObj)
  AEC_VERSION (AECImp2dSectionUnkSubObj, 1);
  AEC_SUB (array_38, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchor)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpAnchor)
  AEC_VERSION (AECImpAnchor, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorToRef)
  AEC_BASE (AECImpAnchor);
  SUBCLASS (AecImpAnchorToRef)
  AEC_VERSION (AECImpAnchorToRef, 1);
  FIELD_BL (num_refs, 0);
  if (_obj->num_refs == 0)
    {
      if (aec_version >= 80)
        {
          FIELD_HANDLE (unknown_null_id, 5, 0);
        }
    }
  AEC_REPEAT (_obj->num_refs, refs, Dwg_AECImpAnchorToRef_refs, i1)
      if (_obj->version >= 40)
        {
          FIELD_RC (refs[i1].ref_type, 0);
        }
      if ((_obj->version < 40 && aec_leaf_class == 5004) || (_obj->version >= 40 && ((aec_leaf_class == 528 || aec_leaf_class == 529) || _obj->refs[i1].ref_type == 0 || _obj->refs[i1].ref_type == 2)))
        {
          FIELD_HANDLE (refs[i1].target_id, 4, 345);
        }
      if ((_obj->version < 40 && aec_leaf_class != 5004) || (_obj->version >= 40 && (aec_leaf_class != 528 && aec_leaf_class != 529) && (_obj->refs[i1].ref_type == 1 || _obj->refs[i1].ref_type == 3)))
        {
          FIELD_HANDLE (refs[i1].target_id_hard, 5, 345);
        }
      if (_obj->version >= 40 && (aec_leaf_class != 528 && aec_leaf_class != 529) && _obj->refs[i1].ref_type == 3)
        {
          FIELD_RC (refs[i1].unknown_18, 0);
        }
      if (_obj->version >= 40 && (aec_leaf_class != 528 && aec_leaf_class != 529) && (_obj->refs[i1].ref_type == 1 || _obj->refs[i1].ref_type == 3))
        {
          FIELD_T (refs[i1].target_handle, 0);
        }
      if (_obj->version >= 40 && ((aec_leaf_class == 528 || aec_leaf_class == 529) || _obj->refs[i1].ref_type == 2 || _obj->refs[i1].ref_type == 3))
        {
          FIELD_HANDLE (refs[i1].path_id, 5, 0);
        }
      FIELD_BS (refs[i1].unknown_28, 65);
  AEC_END_REPEAT (refs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToLayoutNode)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToLayoutNode)
  AEC_VERSION (AECImpAnchorEntToLayoutNode, 1);
  FIELD_BL (index, 90);
  FIELD_BD (x_rotation, 50);
  FIELD_BD (y_rotation, 50);
  FIELD_BD (z_rotation, 50);
  FIELD_3BD (insertion_offset, 15);
  FIELD_3BD (normal, 16);
  FIELD_BS (is_centered_to_node, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorLeadEntToNode)
  AEC_BASE (AECImpAnchorEntToLayoutNode);
  SUBCLASS (AecImpAnchorLeadEntToNode)
  AEC_VERSION (AECImpAnchorLeadEntToNode, 1);
  FIELD_BD (first_extension, 40);
  FIELD_BD (second_extension, 41);
  FIELD_BD (angle_from_node, 50);
  FIELD_BL (num_vec_d8, 0);
  AEC_2RD_VECTOR (vec_d8, num_vec_d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorBubToColumnGrid)
  AEC_BASE (AECImpAnchorLeadEntToNode);
  SUBCLASS (AecImpAnchorBubToColumnGrid)
  AEC_VERSION (AECImpAnchorBubToColumnGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToCurve)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToCurve)
  AEC_VERSION (AECImpAnchorEntToCurve, 1);
  AEC_SUB (x_params, AECAnchorToCurveX);
  AEC_SUB (y_params, AECAnchorToCurveY);
  AEC_SUB (z_params, AECAnchorToCurveZ);
  FIELD_BS (flip_flags, 70);
  FIELD_BD (z_rotation, 50);
  FIELD_BD (x_rotation, 51);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToEnt)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToEnt)
  AEC_VERSION (AECImpAnchorEntToEnt, 1);
  AEC_ECS (unknown_60);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToGridAssembly)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorEntToGridAssembly)
  AEC_VERSION (AECImpAnchorEntToGridAssembly, 1);
  FIELD_BL (cell_index, 90);
  FIELD_BS (alignment, 70);
  if ((_obj->alignment & 64) != 0)
    {
      FIELD_BD (offset, 44);
    }
  if ((_obj->alignment & 32) != 0)
    {
      FIELD_BD (left_adjustment, 40);
      FIELD_BD (right_adjustment, 41);
      FIELD_BD (bottom_adjustment, 42);
      FIELD_BD (top_adjustment, 43);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToLayoutCell)
  AEC_BASE (AECImpAnchorEntToLayoutNode);
  SUBCLASS (AecImpAnchorEntToLayoutCell)
  AEC_VERSION (AECImpAnchorEntToLayoutCell, 1);
  FIELD_BD (size_offset, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToLayoutVolume)
  AEC_BASE (AECImpAnchorEntToLayoutCell);
  SUBCLASS (AecImpAnchorEntToLayoutVolume)
  AEC_VERSION (AECImpAnchorEntToLayoutVolume, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToSpaceBoundary)
  AEC_BASE (AECImpAnchorEntToCurve);
  SUBCLASS (AecImpAnchorEntToSpaceBoundary)
  AEC_VERSION (AECImpAnchorEntToSpaceBoundary, 1);
  FIELD_BL (edge_index, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToStairLanding)
  AEC_BASE (AECImpAnchorEntToCurve);
  SUBCLASS (AecImpAnchorEntToStairLanding)
  AEC_VERSION (AECImpAnchorEntToStairLanding, 1);
  FIELD_BS (bs70, 70);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorEntToWall)
  AEC_BASE (AECImpAnchorEntToCurve);
  SUBCLASS (AecImpAnchorEntToWall)
  AEC_VERSION (AECImpAnchorEntToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorTagToEnt)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorTagToEnt)
  AEC_VERSION (AECImpAnchorTagToEnt, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorExtendedTagToEnt)
  AEC_BASE (AECImpAnchorTagToEnt);
  SUBCLASS (AecImpAnchorExtendedTagToEnt)
  AEC_VERSION (AECImpAnchorExtendedTagToEnt, 1);
  AEC_ECS (unknown_68);
  FIELD_RC (unknown_c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorRailing)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorRailing)
  AEC_VERSION (AECImpAnchorRailing, 40);
  FIELD_BS (is_automatic_cleanup, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorFreeRailingToStair)
  AEC_BASE (AECImpAnchorRailing);
  SUBCLASS (AecImpAnchorFreeRailingToStair)
  AEC_VERSION (AECImpAnchorFreeRailingToStair, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorMVBToUCS)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorMVBToUCS)
  AEC_VERSION (AECImpAnchorMVBToUCS, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorOpeningBaseToWall)
  AEC_BASE (AECImpAnchorEntToWall);
  SUBCLASS (AecImpAnchorOpeningBaseToWall)
  AEC_VERSION (AECImpAnchorOpeningBaseToWall, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorPointToEnt)
  AEC_BASE (AECImpAnchorEntToEnt);
  SUBCLASS (AecImpAnchorPointToEnt)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorRailingToObjects)
  AEC_BASE (AECImpAnchorRailing);
  SUBCLASS (AecImpAnchorRailingToObjects)
  AEC_VERSION (AECImpAnchorRailingToObjects, 1);
  FIELD_BS (calculation_type, 70);
  FIELD_BD (transform, 50);
  FIELD_BD (bd50, 50);
  FIELD_BD (bd50_2, 50);
  FIELD_BD (bd50_3, 50);
  FIELD_BD (bd50_4, 50);
  FIELD_BD (bd50_5, 50);
  FIELD_BD (bd50_6, 50);
  FIELD_BD (bd50_7, 50);
  FIELD_BD (bd50_8, 50);
  FIELD_BD (bd50_9, 50);
  FIELD_BD (bd50_10, 50);
  FIELD_BD (bd50_11, 50);
  FIELD_BD (bd50_12, 50);
  FIELD_BD (bd50_13, 50);
  FIELD_BD (bd50_14, 50);
  FIELD_BD (bd50_15, 50);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorRailingToStair)
  AEC_BASE (AECImpAnchorRailing);
  SUBCLASS (AecImpAnchorRailingToStair)
  AEC_VERSION (AECImpAnchorRailingToStair, 1);
  FIELD_BS (justification, 63);
  FIELD_BD (side_offset, 40);
  FIELD_BD (start_offset, 41);
  FIELD_BD (end_offset, 42);
  FIELD_BS (component_index, 72);
  FIELD_RC (is_automatic_placement, 280);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorToNRef)
  AEC_BASE (AECImpAnchorToRef);
  SUBCLASS (AecImpAnchorToNRef)
  AEC_VERSION (AECImpAnchorToNRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAnchorWinAssemblyToWall)
  AEC_BASE (AECImpAnchorOpeningBaseToWall);
  SUBCLASS (AecImpAnchorWinAssemblyToWall)
  AEC_VERSION (AECImpAnchorWinAssemblyToWall, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpArea)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpArea)
  AEC_VERSION (AECImpArea, 1);
  FIELD_HANDLE (style, 5, 341);
  AEC_OBJ (obj_f0);
  FIELD_T (name, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroup)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpAreaGroup)
  AEC_VERSION (AECImpAreaGroup, 1);
  FIELD_HANDLE (style, 5, 341);
  if (_obj->version >= 40)
    {
      FIELD_T (name, 1);
    }
  FIELD_BL (num_areas, 0);
  HANDLE_VECTOR (areas, num_areas, 4, 330);
  FIELD_BL (num_area_groups, 0);
  HANDLE_VECTOR (area_groups, num_area_groups, 5, 340);
  if (_obj->version < 40)
    {
      FIELD_T (name_r30, 1);
      FIELD_BS (unknown_128, 0);
    }
  FIELD_BS (may_include_area_groups, 171);
  FIELD_HANDLE (proposal_names, 5, 0);
  FIELD_BL (num_unknown_138, 0);
  AEC_T_VECTOR (unknown_138, num_unknown_138, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroupDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaGroupDef)
  AEC_VERSION (AECImpAreaGroupDef, 1);
  AEC_SUB (area_group_def_node_58, AECAreaGroupDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaGroupStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaGroupStyle)
  AEC_VERSION (AECImpAreaGroupStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaModifier)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaModifier)
  AEC_VERSION (AECImpAreaModifier, 1);
  FIELD_T (formula, 1);
  FIELD_BL (num_params, 0);
  AEC_REPEAT (_obj->num_params, params, Dwg_AECImpAreaModifier_params, i1)
      FIELD_T (params[i1].param_name, 2);
      FIELD_BD (params[i1].param_value, 40);
  AEC_END_REPEAT (params)
  FIELD_BL (num_algorithms, 0);
  AEC_T_VECTOR (algorithms, num_algorithms, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaProposalNames)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaProposalNames)
  AEC_VERSION (AECImpAreaProposalNames, 1);
  FIELD_BL (num_proposal_names, 0);
  AEC_T_VECTOR (proposal_names, num_proposal_names, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAreaStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpAreaStyle)
  AEC_VERSION (AECImpAreaStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDimensionChain)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpDimensionChain)
  AEC_VERSION (AECImpDimensionChain, 1);
  FIELD_BL (num_non_associative_points, 91);
  if (_obj->version >= 50)
    {
      AEC_REPEAT (_obj->num_non_associative_points, non_associative_points, Dwg_AECImpDimensionChain_non_associative_points, i1)
          FIELD_3BD (non_associative_points[i1].non_associative_point_location, 0);
          if (_obj->version >= 50)
            {
              FIELD_BS (non_associative_points[i1].non_associative_point_type, 0);
              FIELD_BS (non_associative_points[i1].non_associative_point_category, 0);
              FIELD_BS (non_associative_points[i1].non_associative_point_index, 0);
            }
          else
            {
              FIELD_BL (non_associative_points[i1].non_associative_point_type_bl, 0);
              FIELD_BL (non_associative_points[i1].non_associative_point_category_bl, 0);
              FIELD_BL (non_associative_points[i1].non_associative_point_index_bl, 0);
            }
          FIELD_T (non_associative_points[i1].non_associative_point_group, 0);
          FIELD_RC (non_associative_points[i1].non_associative_point_primary_object_type, 0);
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 0 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 2)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_primary_object_soft_target, 4, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_primary_object_target, 5, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_RC (non_associative_points[i1].non_associative_point_primary_object_flag, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_T (non_associative_points[i1].non_associative_point_primary_object_handle, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_primary_object_type == 2 || _obj->non_associative_points[i1].non_associative_point_primary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_primary_object_path, 5, 0);
            }
          FIELD_RC (non_associative_points[i1].non_associative_point_secondary_object_type, 0);
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 0 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 2)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_secondary_object_soft_target, 4, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_secondary_object_target, 5, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_RC (non_associative_points[i1].non_associative_point_secondary_object_flag, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 1 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_T (non_associative_points[i1].non_associative_point_secondary_object_handle, 0);
            }
          if (_obj->non_associative_points[i1].non_associative_point_secondary_object_type == 2 || _obj->non_associative_points[i1].non_associative_point_secondary_object_type == 3)
            {
              FIELD_HANDLE (non_associative_points[i1].non_associative_point_secondary_object_path, 5, 0);
            }
          FIELD_BS (non_associative_points[i1].non_associative_point_tag, 0);
      AEC_END_REPEAT (non_associative_points)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpAssociativeDimensionChain)
  AEC_BASE (AECImpDimensionChain);
  SUBCLASS (AecImpAssociativeDimensionChain)
  AEC_VERSION (AECImpAssociativeDimensionChain, 1);
  FIELD_BS (num_references, 0);
  if (_obj->version >= 40)
    {
      AEC_REPEAT (_obj->num_references, references, Dwg_AECImpAssociativeDimensionChain_references, i1)
          FIELD_RC (references[i1].reference_type, 0);
          if (_obj->references[i1].reference_type == 0 || _obj->references[i1].reference_type == 2)
            {
              FIELD_HANDLE (references[i1].reference_soft_target, 4, 0);
            }
          if (_obj->references[i1].reference_type == 1 || _obj->references[i1].reference_type == 3)
            {
              FIELD_HANDLE (references[i1].reference_target, 5, 0);
            }
          if (_obj->references[i1].reference_type == 3)
            {
              FIELD_RC (references[i1].reference_flag, 0);
            }
          if (_obj->references[i1].reference_type == 1 || _obj->references[i1].reference_type == 3)
            {
              FIELD_T (references[i1].reference_handle, 0);
            }
          if (_obj->references[i1].reference_type == 2 || _obj->references[i1].reference_type == 3)
            {
              FIELD_HANDLE (references[i1].reference_path, 5, 0);
            }
      AEC_END_REPEAT (references)
    }
  else
    {
      AEC_REPEAT (_obj->num_references, reference_ids, Dwg_AECImpAssociativeDimensionChain_reference_ids, i1)
          FIELD_HANDLE (reference_ids[i1].reference_id, 4, 340);
      AEC_END_REPEAT (reference_ids)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpBlockRef)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpBlockRef)
  AEC_VERSION (AECImpBlockRef, 1);
  FIELD_HANDLE (h341, 5, 341);
  FIELD_BD (scale, 15);
  FIELD_BD (unknown_f8, 0);
  FIELD_BD (unknown_100, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpBlockRefPathDictRec)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpBlockRefPathDictRec)
  AEC_VERSION (AECImpBlockRefPathDictRec, 1);
  FIELD_BL (num_vec_58, 0);
  HANDLE_VECTOR (vec_58, num_vec_58, 3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpBody)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpBody)
  AEC_VERSION (AECImpBody, 1);
  FIELD_T (t4, 4);
  FIELD_BD (bd140, 140);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCamera)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpCamera)
  AEC_VERSION (AECImpCamera, 40);
  FIELD_T (name, 2);
  FIELD_BD (zoom_length, 40);
  FIELD_BD (focal_length, 41);
  FIELD_HANDLE (view, 5, 340);
  FIELD_BS (bs71, 71);
  FIELD_BS (is_corner_deceleration, 72);
  FIELD_HANDLE (camera_path, 4, 332);
  FIELD_HANDLE (target_path, 4, 331);
  FIELD_3BD (camera_point, 12);
  FIELD_3BD (target_point, 13);
  FIELD_BS (video_regen_type, 75);
  FIELD_BS (frame_count, 73);
  FIELD_BS (frame_rate, 74);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutTool)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpLayoutTool)
  AEC_VERSION (AECImpLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCellLayoutTool)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpCellLayoutTool)
  AEC_VERSION (AECImpCellLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClassificationDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpClassificationDef)
  AEC_VERSION (AECImpClassificationDef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClassificationSystemDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpClassificationSystemDef)
  AEC_VERSION (AECImpClassificationSystemDef, 1);
  if (_obj->version >= 50)
    {
      AEC_SUB (unknown_58, AECClassificationTree);
    }
  else
    {
      FIELD_BL (num_unknown_58_items, 0);
      HANDLE_VECTOR (unknown_58_items, num_unknown_58_items, 5, 0);
    }
  FIELD_BS (num_unknown_f0, 0);
  AEC_REPEAT (_obj->num_unknown_f0, unknown_f0s, Dwg_AECImpClassificationSystemDef_unknown_f0s, i1)
      FIELD_T (unknown_f0s[i1].unknown_f0, 0);
  AEC_END_REPEAT (unknown_f0s)
  FIELD_RC (unknown_108, 0);
  if (_obj->version >= 50)
    {
      FIELD_BS (unknown_10a, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCleanupGroupDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpCleanupGroupDef)
  AEC_VERSION (AECImpCleanupGroupDef, 31);
  FIELD_BS (is_cross_group_migration_allowed, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClipVol)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpClipVol)
  AEC_VERSION (AECImpClipVol, 1);
  FIELD_BL (num_vertices, 0);
  AEC_2RD_VECTOR (vertices, num_vertices, 10);
  FIELD_BL (num_entities, 0);
  HANDLE_VECTOR (entities, num_entities, 4, 331);
  FIELD_BL (num_subdivisions, 0);
  FIELD_VECTOR (subdivisions, BD, num_subdivisions, 45);
  FIELD_BD (start_angle, 50);
  FIELD_BD (end_angle, 51);
  FIELD_BD (start_height, 40);
  FIELD_BD (end_height, 41);
  FIELD_BD (height, 42);
  FIELD_BD (lower_extension, 43);
  FIELD_BS (is_use_model_extents_for_height, 70);
  FIELD_HANDLE (display_set, 5, 340);
  if (_obj->version >= 50)
    {
      FIELD_T (name, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpClipVolRes)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpClipVolRes)
  AEC_VERSION (AECImpClipVolRes, 1);
  AEC_SUB (graphics_stores, AECImpArray);
  FIELD_HANDLE (section_line, 4, 330);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpGridAssembly)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpGridAssembly)
  AEC_VERSION (AECImpGridAssembly, 1);
  FIELD_BS (flags, 70);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BL (next_cell_index, 90);
  FIELD_BL (next_edge_index, 91);
  FIELD_BS (markers_depth, 71);
  AEC_SUB (cells, AECImpArray);
  AEC_SUB (edges, AECImpArray);
  AEC_SUB (interferences, AECImpArray);
  AEC_SUB (merge_data, AECImpArray);
  AEC_SUB (cell_overrides, AECImpArray);
  AEC_SUB (edge_overrides, AECImpArray);
  AEC_SUB (edge_profile_overrides, AECImpArray);
  if ((_obj->flags & 8) != 0)
    {
      FIELD_BS (next_cell_assignment_index, 72);
      FIELD_BS (next_edge_assignment_index, 73);
      AEC_OBJ (unknown_310);
      AEC_OBJ (unknown_318);
    }
  if ((_obj->flags & 16) != 0)
    {
      FIELD_BD (start_miter_angle, 40);
    }
  if ((_obj->flags & 32) != 0)
    {
      FIELD_BD (end_miter_angle, 41);
    }
  if ((_obj->flags & 4) != 0)
    {
      FIELD_BD (unknown_2e8, 42);
      FIELD_BD (unknown_2f0, 43);
      FIELD_BD (unknown_2f8, 44);
      FIELD_BD (unknown_300, 45);
    }
  AEC_OBJ (custom_profile);
  if ((_obj->flags & 2) != 0)
    {
      AEC_OBJ (unknown_328);
    }
  if (_obj->version >= 40)
    {
      AEC_SUB (division_overrides, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallLayout)
  AEC_BASE (AECImpGridAssembly);
  SUBCLASS (AecImpCurtainWallLayout)
  AEC_VERSION (AECImpCurtainWallLayout, 1);
  FIELD_BD (height, 40);
  FIELD_BS (unknown_398, 70);
  FIELD_HANDLE (referenced_curve, 5, 340);
  FIELD_B (is_simple_curve, 0);
  if (_obj->is_simple_curve)
    {
      AEC_SUB (base_curve, AEC_OdGeCurve2d);
    }
  AEC_OBJ (top_cut_line);
  AEC_OBJ (bottom_cut_line);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpGridAssemblyStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpGridAssemblyStyle)
  AEC_VERSION (AECImpGridAssemblyStyle, 40);
  AEC_OBJ (obj_58);
  AEC_OBJ (obj_60);
  FIELD_BS (next_cell_assignment_index, 70);
  FIELD_BS (next_edge_assignment_index, 71);
  AEC_SUB (merge_datas, AECImpArray);
  AEC_SUB (cell_overrides, AECImpArray);
  AEC_SUB (edge_overrides, AECImpArray);
  AEC_SUB (edge_profile_overrides, AECImpArray);
  AEC_SUB (division_overrides, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallLayoutStyle)
  AEC_BASE (AECImpGridAssemblyStyle);
  SUBCLASS (AecImpCurtainWallLayoutStyle)
  AEC_VERSION (AECImpCurtainWallLayoutStyle, 1);
  FIELD_BD (bd42, 42);
  FIELD_BD (bd43, 43);
  FIELD_BD (bd44, 44);
  FIELD_BS (bs70, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallUnit)
  AEC_BASE (AECImpGridAssembly);
  SUBCLASS (AecImpCurtainWallUnit)
  AEC_VERSION (AECImpCurtainWallUnit, 1);
  FIELD_BD (width, 41);
  FIELD_BD (height, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpCurtainWallUnitStyle)
  AEC_BASE (AECImpGridAssemblyStyle);
  SUBCLASS (AecImpCurtainWallUnitStyle)
  AEC_VERSION (AECImpCurtainWallUnitStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDcContent)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDcContent)
  AEC_VERSION (AECImpDcContent, 1);
  FIELD_BL (bl90, 90);
  FIELD_T (t2, 2);
  FIELD_T (t3, 3);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_BL (bl91, 91);
  FIELD_B (b70, 70);
  FIELD_BD (bd43, 43);
  FIELD_B (b71, 71);
  FIELD_BL (bl92, 92);
  FIELD_BL (bl93, 93);
  FIELD_BL (bl94, 94);
  FIELD_BL (num_vec_a8, 0);
  FIELD_VECTOR (vec_a8, BS, num_vec_a8, 0);
  FIELD_T (t7, 7);
  FIELD_T (t9, 9);
  AEC_SUB (array_d0, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDimensionGroup)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpDimensionGroup)
  AEC_VERSION (AECImpDimensionGroup, 1);
  FIELD_HANDLE (style, 5, 341);
  AEC_SUB (dimension_chains, AECImpArray);
  if (_obj->version >= 40)
    {
      FIELD_B (unknown_130, 0);
      FIELD_B (unknown_131, 0);
      FIELD_3BD (unknown_138, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_BD (unknown_150, 0);
      FIELD_BD (unknown_158, 0);
      FIELD_BD (unknown_160, 0);
    }
  if (_obj->version >= 60)
    {
      FIELD_RC (unknown_169, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDimensionStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDimensionStyle)
  AEC_VERSION (AECImpDimensionStyle, 1);
  FIELD_BL (bl91, 91);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDispRepConfig)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDispRepConfig)
  AEC_VERSION (AECImpDispRepConfig, 1);
  FIELD_B (is_viewport_dependent, 70);
  FIELD_HANDLE (default_display_set, 5, 340);
  FIELD_BL (display_set_count, 0);
  AEC_REPEAT (_obj->display_set_count, display_sets, Dwg_AECImpDispRepConfig_display_sets, i1)
      FIELD_HANDLE (display_sets[i1].display_set, 5, 341);
  AEC_END_REPEAT (display_sets)
  FIELD_BL (num_view_directions, 0);
  FIELD_BL (num_view_directions2, 0);
  FIELD_BL (view_directions_grow, 0);
  AEC_REPEAT (_obj->display_set_count, view_directions, Dwg_AECImpDispRepConfig_view_directions, i1)
      FIELD_3BD (view_directions[i1].view_direction, 14);
  AEC_END_REPEAT (view_directions)
  FIELD_HANDLE (fixed_display_set, 5, 342);
  FIELD_B (is_use_fixed_view_direction, 71);
  FIELD_3BD (fixed_view_direction, 15);
  if (_obj->version >= 2)
    {
      FIELD_RC (unknown_a0, 280);
    }
  if (_obj->version >= 40)
    {
      FIELD_BD (cut_plane, 0);
      FIELD_BD (above_range, 0);
      FIELD_BD (below_range, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDispRepSet)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDispRepSet)
  AEC_VERSION (AECImpDispRepSet, 1);
  FIELD_BL (num_disp_reps, 0);
  HANDLE_VECTOR (disp_reps, num_disp_reps, 5, 340);
  if (_obj->version >= 2)
    {
      FIELD_RC (unknown_70, 280);
    }
  if (_obj->version >= 41)
    {
      FIELD_BL (num_live_sections, 0);
      HANDLE_VECTOR (live_sections, num_live_sections, 5, 0);
      if (_obj->version >= 50)
        {
          AEC_TOBJ (unknown_90, AECClassificationArray);
        }
      else
        {
          FIELD_BL (num_classification_defs, 0);
          HANDLE_VECTOR (classification_defs, num_classification_defs, 5, 0);
          FIELD_BL (num_classification_ids, 0);
          HANDLE_VECTOR (classification_ids, num_classification_ids, 5, 0);
        }
      FIELD_BS (unknown_98, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDisplayTheme)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpDisplayTheme)
  AEC_VERSION (AECImpDisplayTheme, 1);
  FIELD_HANDLE (style, 5, 0);
  FIELD_BD (scale, 0);
  FIELD_RC (unknown_f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDisplayThemeStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDisplayThemeStyle)
  AEC_VERSION (AECImpDisplayThemeStyle, 1);
  AEC_SUB (components, AECImpArray);
  FIELD_RC (unknown_98, 0);
  AEC_OBJ (obj_a0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpeningBase)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpOpeningBase)
  AEC_VERSION (AECImpOpeningBase, 1);
  FIELD_BD (width, 40);
  FIELD_BD (height, 41);
  FIELD_BD (rise, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpenFiller)
  AEC_BASE (AECImpOpeningBase);
  SUBCLASS (AecImpOpenFiller)
  AEC_VERSION (AECImpOpenFiller, 1);
  if (_obj->version < 41)
    {
      FIELD_BS (open_percent_bs, 70);
    }
  else
    {
      FIELD_BD (open_percent, 70);
    }
  FIELD_BD (leaf, 43);
  FIELD_BS (measure_to, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDoor)
  AEC_BASE (AECImpOpenFiller);
  SUBCLASS (AecImpDoor)
  AEC_VERSION (AECImpDoor, 1);
  FIELD_HANDLE (style, 5, 345);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpDoorStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpDoorStyle)
  AEC_VERSION (AECImpDoorStyle, 40);
  FIELD_B (auto_adjust_to_width_of_wall, 72);
  FIELD_BD (frame_width, 42);
  FIELD_BD (frame_depth, 43);
  FIELD_BD (stop_width, 40);
  FIELD_BD (stop_depth, 41);
  FIELD_BD (door_thickness, 44);
  FIELD_BS (door_type, 70);
  FIELD_BS (door_shape, 71);
  FIELD_HANDLE (profile, 5, 346);
  FIELD_HANDLE (frame_material, 5, 0);
  FIELD_HANDLE (stop_material, 5, 0);
  FIELD_HANDLE (panel_material, 5, 0);
  FIELD_HANDLE (glass_material, 5, 0);
  FIELD_HANDLE (muntins_material, 5, 0);
  FIELD_BD (glass_thickness, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpEndcapStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpEndcapStyle)
  AEC_VERSION (AECImpEndcapStyle, 1);
  FIELD_BD (return_offset, 40);
  AEC_SUB (polylines, AECImpArray);
  FIELD_BL (num_components, 0);
  FIELD_BL (components_physical_length, 0);
  FIELD_BL (components_grow_length, 0);
  AEC_REPEAT (_obj->num_components, components, Dwg_AECImpEndcapStyle_components, i1)
      FIELD_BL (components[i1].component, 0);
  AEC_END_REPEAT (components)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpEntRef)
  AEC_BASE (AECImpBlockRef);
  SUBCLASS (AecImpEntRef)
  AEC_VERSION (AECImpEntRef, 1);
  FIELD_B (b73, 73);
  FIELD_3BD (offset, 15);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayerKeyStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpLayerKeyStyle)
  AEC_VERSION (AECImpLayerKeyStyle, 1);
  FIELD_T (name, 4);
  FIELD_B (unknown_60, 90);
  AEC_SUB (definitions, AECImpArray);
  FIELD_BL (num_overrides, 70);
  AEC_REPEAT (_obj->num_overrides, overrides, Dwg_AECImpLayerKeyStyle_overrides, i1)
      FIELD_T (overrides[i1].override_by_index, 2);
      FIELD_T (overrides[i1].new_name_by_index, 3);
  AEC_END_REPEAT (overrides)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutCurve)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpLayoutCurve)
  AEC_VERSION (AECImpLayoutCurve, 1);
  FIELD_HANDLE (curve, 5, 341);
  FIELD_BD (start_offset, 40);
  FIELD_BD (end_offset, 41);
  FIELD_BD (spacing, 42);
  FIELD_BL (next_node_index, 90);
  FIELD_BS (spacing_type, 70);
  AEC_SUB (nodes, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutGrid2d)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpLayoutGrid2d)
  AEC_VERSION (AECImpLayoutGrid2d, 1);
  AEC_OBJ (obj_f8);
  FIELD_HANDLE (clip, 4, 331);
  FIELD_BL (num_vec_108, 0);
  HANDLE_VECTOR (vec_108, num_vec_108, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpVolumeLayoutTool)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpVolumeLayoutTool)
  AEC_VERSION (AECImpVolumeLayoutTool, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpLayoutGrid3d)
  AEC_BASE (AECImpVolumeLayoutTool);
  SUBCLASS (AecImpLayoutGrid3d)
  AEC_VERSION (AECImpLayoutGrid3d, 1);
  AEC_OBJ (obj_100);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpListDefinition)
  AEC_BASE (AECImpClassificationSystemDef);
  SUBCLASS (AecImpListDefinition)
  AEC_VERSION (AECImpListDefinition, 1);
  FIELD_RC (unknown_108, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMaskBlockDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMaskBlockDef)
  AEC_VERSION (AECImpMaskBlockDef, 1);
  AEC_OBJ (obj_58);
  FIELD_HANDLE (additional_graphics, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMaskBlockRef)
  AEC_BASE (AECImpBlockRef);
  SUBCLASS (AecImpMaskBlockRef)
  AEC_VERSION (AECImpMaskBlockRef, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElem)
  AEC_BASE (AECImpBody);
  SUBCLASS (AecImpMassElem)
  AEC_VERSION (AECImpMassElem, 40);
  FIELD_HANDLE (style, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemArch)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemArch)
  AEC_VERSION (AECImpMassElemArch, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (radius, 43);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemBRep)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemBRep)
  AEC_VERSION (AECImpMassElemBRep, 1);
  if (_obj->version >= 60)
    {
      FIELD_RC (unknown_1b8, 0);
      FIELD_B (unknown_1b9, 0);
    }
  if (_obj->version >= 40)
    {
      AEC_UNSUPPORTED (AECImpMassElemBRep, "wrModelerData (AModeler::Body::Read)");
    }
  else
    {
      AEC_OBJ (unknown_brep_facets);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemBarrelVault)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemBarrelVault)
  AEC_VERSION (AECImpMassElemBarrelVault, 1);
  FIELD_BD (depth, 43);
  FIELD_BD (width, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemBox)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemBox)
  AEC_VERSION (AECImpMassElemBox, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemCone)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemCone)
  AEC_VERSION (AECImpMassElemCone, 1);
  FIELD_BD (radius, 43);
  FIELD_BD (bd44, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemCylinder)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemCylinder)
  AEC_VERSION (AECImpMassElemCylinder, 1);
  FIELD_BD (depth, 43);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemDome)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemDome)
  AEC_VERSION (AECImpMassElemDome, 1);
  FIELD_BD (radius, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemDoric)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemDoric)
  AEC_VERSION (AECImpMassElemDoric, 1);
  FIELD_BD (radius, 43);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemExtrusion)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemExtrusion)
  AEC_VERSION (AECImpMassElemExtrusion, 1);
  FIELD_HANDLE (profile, 5, 341);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
  if (_obj->version >= 40 && AEC_ISNULL (_obj->profile))
    {
      AEC_OBJ (embedded_profile);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemGable)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemGable)
  AEC_VERSION (AECImpMassElemGable, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
  FIELD_BD (rise, 45);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemIsoc)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemIsoc)
  AEC_VERSION (AECImpMassElemIsoc, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemPyramid)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemPyramid)
  AEC_VERSION (AECImpMassElemPyramid, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemRevolution)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemRevolution)
  AEC_VERSION (AECImpMassElemRevolution, 1);
  FIELD_HANDLE (profile, 5, 341);
  FIELD_BD (radius, 43);
  FIELD_BD (height, 41);
  if (AEC_ISNULL (_obj->profile))
    {
      AEC_OBJ (unknown_138);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemRightTriangle)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemRightTriangle)
  AEC_VERSION (AECImpMassElemRightTriangle, 1);
  FIELD_BD (width, 42);
  FIELD_BD (depth, 44);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemSphere)
  AEC_BASE (AECImpMassElem);
  SUBCLASS (AecImpMassElemSphere)
  AEC_VERSION (AECImpMassElemSphere, 1);
  FIELD_BD (radius, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassElemStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMassElemStyle)
  AEC_VERSION (AECImpMassElemStyle, 1);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMassGroup)
  AEC_BASE (AECImpBody);
  SUBCLASS (AecImpMassGroup)
  AEC_VERSION (AECImpMassGroup, 1);
  FIELD_BL (num_bodies, 0);
  AEC_REPEAT (_obj->num_bodies, bodies, Dwg_AECImpMassGroup_bodies, i1)
      FIELD_BS (bodies[i1].unknown_100, 70);
      FIELD_HANDLE (bodies[i1].unknown_118, 5, 340);
  AEC_END_REPEAT (bodies)
  if (_obj->version >= 60)
    {
      FIELD_B (unknown_138, 0);
    }
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (material, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMaterialDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMaterialDef)
  AEC_VERSION (AECImpMaterialDef, 1);
  FIELD_BL (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMvBlockDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpMvBlockDef)
  AEC_VERSION (AECImpMvBlockDef, 40);
  AEC_SUB (disp_rep_definitions, AECImpArray);
  FIELD_B (unknown_98, 0);
  FIELD_HANDLE (unknown_a0, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpMvBlockRef)
  AEC_BASE (AECImpBlockRef);
  SUBCLASS (AecImpMvBlockRef)
  AEC_VERSION (AECImpMvBlockRef, 1);
  AEC_SUB (view_instances, AECImpArray);
  if (_obj->version >= 60)
    {
      FIELD_BD (unused_1, 0);
      FIELD_BD (unused_2, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpening)
  AEC_BASE (AECImpOpeningBase);
  SUBCLASS (AecImpOpening)
  AEC_VERSION (AECImpOpening, 1);
  FIELD_BS (shape_type, 75);
  FIELD_HANDLE (profile, 5, 345);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpOpeningEndcapStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpOpeningEndcapStyle)
  AEC_VERSION (AECImpOpeningEndcapStyle, 1);
  FIELD_HANDLE (start_jamb_endcap, 5, 0);
  FIELD_HANDLE (end_jamb_endcap, 5, 0);
  FIELD_HANDLE (sill_endcap, 5, 0);
  FIELD_HANDLE (head_endcap, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPoint)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpPoint)
  AEC_VERSION (AECImpPoint, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPolygon)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpPolygon)
  AEC_VERSION (AECImpPolygon, 1);
  AEC_TOBJ (obj_f8, AECGeProfile);
  FIELD_HANDLE (style, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPolygonStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpPolygonStyle)
  AEC_VERSION (AECImpPolygonStyle, 1);
  FIELD_BD (edge_width, 41);
  FIELD_RC (justification, 280);
  if (_obj->version >= 60)
    {
      FIELD_B (unknown_64, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpProfileDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpProfileDef)
  AEC_VERSION (AECImpProfileDef, 40);
  AEC_OBJ (obj_58);
  FIELD_2RD (insertion_point, 0);
  FIELD_RC (extrusion_direction, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPropSetOverrideContainer)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpPropSetOverrideContainer)
  AEC_VERSION (AECImpPropSetOverrideContainer, 1);
  FIELD_BL (num_overrides, 0);
  AEC_REPEAT (_obj->num_overrides, override_property_sets, Dwg_AECImpPropSetOverrideContainer_override_property_sets, i1)
      FIELD_HANDLE (override_property_sets[i1].override_property_set, 3, 0);
  AEC_END_REPEAT (override_property_sets)
  AEC_REPEAT (_obj->num_overrides, override_objects, Dwg_AECImpPropSetOverrideContainer_override_objects, i1)
      FIELD_RC (override_objects[i1].override_object_type, 0);
      if (_obj->override_objects[i1].override_object_type == 0 || _obj->override_objects[i1].override_object_type == 2)
        {
          FIELD_HANDLE (override_objects[i1].override_object_soft_target, 4, 0);
        }
      if (_obj->override_objects[i1].override_object_type == 1 || _obj->override_objects[i1].override_object_type == 3)
        {
          FIELD_HANDLE (override_objects[i1].override_object_target, 5, 0);
          FIELD_RC (override_objects[i1].override_object_flag, 0);
          FIELD_T (override_objects[i1].override_object_handle, 0);
        }
      if (_obj->override_objects[i1].override_object_type == 2 || _obj->override_objects[i1].override_object_type == 3)
        {
          FIELD_HANDLE (override_objects[i1].override_object_path, 5, 0);
        }
  AEC_END_REPEAT (override_objects)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPropertySet)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpPropertySet)
  AEC_VERSION (AECImpPropertySet, 1);
  FIELD_HANDLE (object_ref, 5, 340);
  FIELD_HANDLE (property_set_def, 5, 341);
  AEC_SUB (array_68, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpPropertySetDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpPropertySetDef)
  AEC_VERSION (AECImpPropertySetDef, 1);
  FIELD_BL (last_property_index, 0);
  AEC_SUB (property_defs, AECImpArray);
  FIELD_BS (num_applies_to, 0);
  AEC_REPEAT (_obj->num_applies_to, applies_tos, Dwg_AECImpPropertySetDef_applies_tos, i1)
      FIELD_T (applies_tos[i1].applies_to, 3);
  AEC_END_REPEAT (applies_tos)
  FIELD_BS (unknown_b8, 70);
  FIELD_B (is_applied_to_objects, 72);
  if (_obj->version >= 50)
    {
      AEC_TOBJ (unknown_c0, AECClassificationArray);
      FIELD_RC (unknown_48, 0);
    }
  else
    {
      if (_obj->version >= 40)
        {
          FIELD_BL (num_unknown_c0_defs, 0);
          HANDLE_VECTOR (unknown_c0_defs, num_unknown_c0_defs, 5, 0);
          FIELD_BL (num_unknown_c0_ids, 0);
          HANDLE_VECTOR (unknown_c0_ids, num_unknown_c0_ids, 5, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRail)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpRail)
  AEC_VERSION (AECImpRail, 40);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BS (profile_type, 63);
  FIELD_BD (width, 40);
  FIELD_BD (depth, 41);
  FIELD_BS (justification, 0);
  FIELD_BS (profile_scaling, 0);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailing)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpRailing)
  AEC_VERSION (AECImpRailing, 1);
  FIELD_BD (handrail_horizontal_height, 40);
  FIELD_BD (guardrail_horizontal_height, 41);
  FIELD_BD (bottomrail_horizontal_height, 42);
  FIELD_BD (unknown_150, 43);
  FIELD_BD (handrail_offset_from_post, 44);
  AEC_OBJ (lower_profile);
  AEC_OBJ (handrail);
  AEC_OBJ (guardrail);
  AEC_OBJ (bottomrail);
  FIELD_BD (balusters_max_distance, 45);
  AEC_OBJ (baluster);
  FIELD_BD (unknown_198, 47);
  FIELD_BD (dynamic_posts_max_distance, 49);
  AEC_OBJ (fixed_post);
  AEC_OBJ (dynamic_post);
  FIELD_BS (handrail_offset_side, 63);
  FIELD_BL (flags, 90);
  AEC_SUB (posts, AECImpArray);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BD (guardrail_sloping_height, 50);
  FIELD_BD (handrail_sloping_height, 51);
  FIELD_BD (bottomrail_sloping_height, 52);
  FIELD_BD (bottomrail_spacing, 54);
  FIELD_BS (bottomrail_count, 66);
  FIELD_BS (balusters_per_tread, 65);
  FIELD_BD (guardrail_offset_from_post, 53);
  FIELD_BS (guardrail_offset_side, 64);
  AEC_OBJ (baluster_profile);
  FIELD_BD (guardrail_entire_top_extension, 144);
  FIELD_BD (guardrail_entire_bottom_extension, 145);
  FIELD_BD (guardrail_flight_top_extension, 146);
  FIELD_BD (guardrail_flight_bottom_extension, 147);
  FIELD_BD (handrail_entire_top_extension, 140);
  FIELD_BD (handrail_entire_bottom_extension, 141);
  FIELD_BD (handrail_flight_top_extension, 142);
  FIELD_BD (handrail_flight_bottom_extension, 143);
  FIELD_B (is_add_to_guardrail_entire_top_extension, 0);
  FIELD_B (is_add_to_guardrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_top_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_entire_top_extension, 0);
  FIELD_B (is_add_to_handrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_flight_top_extension, 0);
  FIELD_B (is_add_to_handrail_flight_bottom_extension, 0);
  FIELD_B (is_use_stair_landing_extensions_at_floors, 0);
  FIELD_B (is_use_stair_landing_extensions_at_flights, 0);
  if (_obj->version >= 40)
    {
      FIELD_BD (bottomrail_offset_from_post, 0);
      FIELD_BS (bottomrail_offset_side, 0);
      if (_obj->version >= 50)
        {
          AEC_OBJ (first_fixed_post);
          AEC_OBJ (last_fixed_post);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingPostDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpRailingPostDef)
  AEC_VERSION (AECImpRailingPostDef, 1);
  FIELD_BD (linear_offset, 40);
  FIELD_BS (is_hidden, 70);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpRailingStyle)
  AEC_VERSION (AECImpRailingStyle, 1);
  FIELD_BS (flags, 72);
  FIELD_BD (guardrail_horizontal_height, 41);
  FIELD_BD (guardrail_sloping_height, 50);
  FIELD_BD (guardrail_offset_from_post, 53);
  FIELD_BS (guardrail_offset_side, 64);
  FIELD_BD (handrail_horizontal_height, 40);
  FIELD_BD (handrail_sloping_height, 51);
  FIELD_BD (handrail_offset_from_post, 44);
  FIELD_BS (handrail_offset_side, 63);
  FIELD_BD (bottomrail_horizontal_height, 42);
  FIELD_BD (bottomrail_sloping_height, 52);
  FIELD_BD (bottomrail_spacing, 54);
  FIELD_BS (bottomrail_count, 66);
  FIELD_BD (dynamic_posts_max_distance, 49);
  FIELD_BD (balusters_max_distance, 45);
  FIELD_BS (balusters_per_tread, 65);
  AEC_OBJ (handrail);
  AEC_OBJ (guardrail);
  AEC_OBJ (bottomrail);
  AEC_OBJ (baluster);
  AEC_OBJ (fixed_post);
  AEC_OBJ (dynamic_post);
  FIELD_BD (guardrail_entire_top_extension, 144);
  FIELD_BD (guardrail_entire_bottom_extension, 145);
  FIELD_BD (guardrail_flight_top_extension, 146);
  FIELD_BD (guardrail_flight_bottom_extension, 147);
  FIELD_BD (handrail_entire_top_extension, 140);
  FIELD_BD (handrail_entire_bottom_extension, 141);
  FIELD_BD (handrail_flight_top_extension, 142);
  FIELD_BD (handrail_flight_bottom_extension, 143);
  FIELD_B (is_add_to_guardrail_entire_top_extension, 0);
  FIELD_B (is_add_to_guardrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_top_extension, 0);
  FIELD_B (is_add_to_guardrail_flight_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_entire_top_extension, 0);
  FIELD_B (is_add_to_handrail_entire_bottom_extension, 0);
  FIELD_B (is_add_to_handrail_flight_top_extension, 0);
  FIELD_B (is_add_to_handrail_flight_bottom_extension, 0);
  FIELD_B (is_use_stair_landing_extensions_at_floors, 0);
  FIELD_B (is_use_stair_landing_extensions_at_flights, 0);
  if (_obj->version >= 40)
    {
      FIELD_BD (bottomrail_offset_from_post, 0);
      FIELD_BS (bottomrail_offset_side, 0);
      if (_obj->version >= 50)
        {
          AEC_OBJ (first_fixed_post);
          AEC_OBJ (last_fixed_post);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingVerticalComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpRailingVerticalComponent)
  AEC_VERSION (AECImpRailingVerticalComponent, 40);
  FIELD_BD (rotation, 40);
  FIELD_BD (top_extension, 41);
  FIELD_BS (justification, 0);
  FIELD_BS (profile_scaling, 0);
  FIELD_BD (bottom_extension, 0);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRailingVerticalCompMassing)
  AEC_BASE (AECImpRailingVerticalComponent);
  SUBCLASS (AecImpRailingVerticalCompMassing)
  AEC_VERSION (AECImpRailingVerticalCompMassing, 1);
  AEC_OBJ (obj_68);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpRoof)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpRoof)
  AEC_VERSION (AECImpRoof, 40);
  AEC_OBJ (obj_e8);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECUnitType)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecUnitType)
  AEC_VERSION (AECUnitType, 1);
  FIELD_BL (num_factors, 0);
  AEC_REPEAT (_obj->num_factors, factors, Dwg_AECUnitType_factors, i1)
      FIELD_BL (factors[i1].factor_unit, 0);
      FIELD_BL (factors[i1].factor_exponent, 0);
  AEC_END_REPEAT (factors)
  FIELD_BS (status, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpScheduleDataFormat)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpScheduleDataFormat)
  AEC_VERSION (AECImpScheduleDataFormat, 1);
  FIELD_T (prefix, 1);
  FIELD_T (suffix, 2);
  FIELD_BS (case_, 70);
  FIELD_BS (unit_format, 71);
  FIELD_BS (precision, 72);
  FIELD_BS (decimal_separator, 73);
  FIELD_BS (fraction_format, 74);
  FIELD_B (is_suppress_leading_zeros, 75);
  FIELD_B (is_suppress_trailing_zeros, 76);
  FIELD_B (is_suppress0_feet, 77);
  FIELD_B (is_suppress0_inches, 78);
  FIELD_BD (round_off, 40);
  FIELD_BS (zero_padding, 79);
  FIELD_T (undefined_symbol, 3);
  FIELD_T (false_text, 6);
  FIELD_T (true_text, 4);
  if (_obj->version >= 40)
    {
      FIELD_BS (whole_number_separator, 0);
      FIELD_BS (round_off_type, 0);
      FIELD_BD (scale, 0);
      FIELD_T (not_applicable, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_SUB (unit_type, AECUnitType);
      FIELD_T (unknown_130, 0);
      FIELD_BL (unknown_138, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpScheduleTable)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpScheduleTable)
  AEC_VERSION (AECImpScheduleTable, 1);
  FIELD_HANDLE (style, 5, 345);
  FIELD_BL (num_entries, 0);
  HANDLE_VECTOR (entries, num_entries, 4, 330);
  FIELD_B (is_automatic_update, 70);
  FIELD_B (is_add_new_objects_automatically, 71);
  FIELD_B (is_scan_block_references, 72);
  FIELD_B (is_scan_scan_x_refs, 73);
  FIELD_T (layer_wildcard, 1);
  FIELD_BD (scale, 40);
  if (_obj->version >= 40)
    {
      FIELD_B (is_down_direction, 0);
      FIELD_B (is_repeat_title, 0);
      FIELD_B (is_repeat_headers, 0);
      FIELD_B (is_manual_heights, 0);
      FIELD_BD (spacing, 0);
      FIELD_BD (maximum_height, 0);
      FIELD_BL (num_manual_heights, 0);
      FIELD_VECTOR (manual_heights, BD, num_manual_heights, 0);
      FIELD_B (is_schedule_external_drawing, 0);
      FIELD_T (reference_path, 0);
      FIELD_B (unknown_160, 0);
      if (_obj->unknown_160)
        {
          FIELD_BL (unknown_164, 0);
          FIELD_BL (unknown_168, 0);
          AEC_REPEAT (_obj->unknown_164, rows, Dwg_AECImpScheduleTable_rows, i1)
              AEC_REPEAT (_obj->unknown_168, rows[i1].cells, Dwg_AECImpScheduleTable_cells, i2)
                  FIELD_BS (rows[i1].cells[i2].cell_type, 0);
                  if (_obj->rows[i1].cells[i2].cell_type == 3 || _obj->rows[i1].cells[i2].cell_type == 19)
                    {
                      FIELD_BL (rows[i1].cells[i2].cell_bl, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 5)
                    {
                      FIELD_BD (rows[i1].cells[i2].cell_bd, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 8)
                    {
                      FIELD_T (rows[i1].cells[i2].cell_t, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 11)
                    {
                      FIELD_B (rows[i1].cells[i2].cell_b, 0);
                    }
                  if (_obj->rows[i1].cells[i2].cell_type == 0x200c)
                    {
                      FIELD_BL (rows[i1].cells[i2].cell_num_items, 0);
                      AEC_REPEAT (_obj->rows[i1].cells[i2].cell_num_items, rows[i1].cells[i2].cell_items, Dwg_AECImpScheduleTable_cell_items, i3)
                          FIELD_BS (rows[i1].cells[i2].cell_items[i3].cell_item_type, 0);
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 3 || _obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 19)
                            {
                              FIELD_BL (rows[i1].cells[i2].cell_items[i3].cell_item_bl, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 5)
                            {
                              FIELD_BD (rows[i1].cells[i2].cell_items[i3].cell_item_bd, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 8)
                            {
                              FIELD_T (rows[i1].cells[i2].cell_items[i3].cell_item_t, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 11)
                            {
                              FIELD_B (rows[i1].cells[i2].cell_items[i3].cell_item_b, 0);
                            }
                          if (_obj->rows[i1].cells[i2].cell_items[i3].cell_item_type == 0x200c)
                            {
                              AEC_UNSUPPORTED (AECImpScheduleTable, "nested AECVariant array");
                            }
                      AEC_END_REPEAT (rows[i1].cells[i2].cell_items)
                    }
              AEC_END_REPEAT (rows[i1].cells)
          AEC_END_REPEAT (rows)
        }
      FIELD_RC (unknown_178, 0);
      if (_obj->version >= 50)
        {
          FIELD_T (title, 0);
        }
    }
  if (aec_version >= 70)
    {
      FIELD_B (unknown_188, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpScheduleTableStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpScheduleTableStyle)
  AEC_VERSION (AECImpScheduleTableStyle, 1);
  FIELD_T (title, 1);
  FIELD_B (is_include_quantity_column, 72);
  FIELD_T (unknown_68, 300);
  FIELD_HANDLE (quantity_column_data_format, 5, 340);
  if (_obj->version < 50)
    {
      FIELD_B (obsolete_73, 73);
      FIELD_T (obsolete_301, 301);
      FIELD_HANDLE (obsolete_341, 5, 341);
      FIELD_HANDLE (obsolete_342, 5, 342);
      FIELD_BL (obsolete_92, 92);
    }
  AEC_OBJ (title_override);
  AEC_OBJ (column_override);
  AEC_OBJ (matrix_override);
  AEC_OBJ (unknown_90);
  AEC_OBJ (unknown_98);
  AEC_OBJ (header_tree);
  AEC_OBJ (default_format);
  AEC_SUB (sortings, AECImpArray);
  FIELD_BS (num_applies_to, 0);
  AEC_REPEAT (_obj->num_applies_to, applies_tos, Dwg_AECImpScheduleTableStyle_applies_tos, i1)
      FIELD_T (applies_tos[i1].applies_to, 3);
  AEC_END_REPEAT (applies_tos)
  FIELD_B (is_repeat_first_column, 70);
  if (_obj->version >= 50)
    {
      AEC_TOBJ (unknown_110, AECClassificationArray);
    }
  else
    {
      if (_obj->version >= 40)
        {
          FIELD_BL (num_unknown_110_defs, 0);
          HANDLE_VECTOR (unknown_110_defs, num_unknown_110_defs, 5, 0);
          FIELD_BL (num_unknown_110_ids, 0);
          HANDLE_VECTOR (unknown_110_ids, num_unknown_110_ids, 5, 0);
        }
    }
  if (_obj->version >= 40)
    {
      FIELD_RC (unknown_118, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_B (unknown_119, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlab)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpSlab)
  AEC_VERSION (AECImpSlab, 1);
  AEC_OBJ (slab_face);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BD (horizontal_offset, 40);
  FIELD_BD (vertical_offset, 41);
  FIELD_BD (thickness, 42);
  FIELD_3BD (pivot_point, 10);
  FIELD_RC (unknown_128, 280);
  AEC_SUB (interferences, AECImpArray);
  if (_obj->version >= 50)
    {
      AEC_SUB (custom_geometries, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlabEdgeStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSlabEdgeStyle)
  AEC_VERSION (AECImpSlabEdgeStyle, 40);
  FIELD_HANDLE (fascia, 5, 0);
  FIELD_HANDLE (soffit, 5, 0);
  FIELD_RC (orientation, 70);
  FIELD_BD (angle, 40);
  FIELD_BD (soffit_angle, 41);
  FIELD_BD (overhang, 42);
  FIELD_BD (soffit_offset, 43);
  FIELD_BD (bd44, 44);
  FIELD_BD (horizontal_offset_from_slab_baseline, 45);
  FIELD_HANDLE (fascia_material, 5, 0);
  FIELD_HANDLE (soffit_material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlabStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSlabStyle)
  AEC_VERSION (AECImpSlabStyle, 1);
  AEC_SUB (components, AECImpArray);
  if (_obj->version >= 40 && _obj->version < 50)
    {
      FIELD_HANDLE (material_v40, 5, 0);
    }
  FIELD_HANDLE (internal_edge_style, 5, 340);
  FIELD_HANDLE (perimeter_edge_style, 5, 341);
  FIELD_BD (slope_angle, 40);
  FIELD_BD (vertical_offset, 41);
  FIELD_BD (horizontal_offset, 42);
  FIELD_BD (thickness, 43);
  FIELD_RC (flags, 70);
  if (_obj->version >= 50)
    {
      FIELD_HANDLE (material, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSlice)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecImpSlice)
  AEC_VERSION (AECImpSlice, 1);
  FIELD_BL (num_entities, 0);
  HANDLE_VECTOR (entities, num_entities, 4, 330);
  FIELD_BD (width, 40);
  FIELD_BD (height, 41);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpace)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpSpace)
  AEC_VERSION (AECImpSpace, 1);
  if (_obj->version < 50)
    {
      FIELD_HANDLE (owner_boundary, 5, 341);
    }
  FIELD_HANDLE (style, 5, 342);
  AEC_TOBJ (base_profile, AECGeProfile);
  FIELD_BD (base_height, 40);
  FIELD_BD (ceiling_boundary_thickness, 41);
  FIELD_BD (floor_boundary_thickness, 42);
  FIELD_BD (height_of_space_above_ceiling_boundary, 43);
  if (_obj->version < 50)
    {
      FIELD_BL (num_interference_ids, 0);
      HANDLE_VECTOR (interference_ids, num_interference_ids, 4, 331);
    }
  else
    {
      FIELD_RC (edit_boundary_flags, 0);
      AEC_TOBJ (usable_profile, AECGeProfile);
      AEC_TOBJ (gross_profile, AECGeProfile);
      AEC_TOBJ (net_profile, AECGeProfile);
      if (_obj->version < 60)
        {
          FIELD_BS (geometry_type, 0);
        }
      FIELD_BD (height_below_floor, 0);
      FIELD_BD (calculation_plane1, 0);
      FIELD_BD (calculation_plane2, 0);
      FIELD_BS (justification, 0);
      FIELD_RC (assoc_flags, 0);
      FIELD_BS (offset_boundaries, 0);
      FIELD_T (name, 0);
      FIELD_HANDLE (name_item, 5, 0);
      if (_obj->version < 60 && _obj->geometry_type == 2)
        {
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_188_b, 0);
              FIELD_RC (unknown_188_rc, 0);
            }
          FIELD_B (has_body_188, 0);
          if (_obj->has_body_188)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
          if (_obj->version < 60)
            {
              FIELD_BL (unknown_218, 0);
              FIELD_BL (unknown_21c, 0);
            }
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_220_b, 0);
              FIELD_RC (unknown_220_rc, 0);
            }
          FIELD_B (has_body_220, 0);
          if (_obj->has_body_220)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_2b0_b, 0);
              FIELD_RC (unknown_2b0_rc, 0);
            }
          FIELD_B (has_body_2b0, 0);
          if (_obj->has_body_2b0)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
          if (_obj->version >= 60)
            {
              FIELD_B (unknown_340_b, 0);
              FIELD_RC (unknown_340_rc, 0);
            }
          FIELD_B (has_body_340, 0);
          if (_obj->has_body_340)
            {
              AEC_UNSUPPORTED (AECImpSpace, "ModelerData (AModeler::Body::Read)");
            }
        }
      AEC_SUB (interferences, AECImpArray);
      if (_obj->version >= 60)
        {
          FIELD_BL (unknown_tail_type, 0);
          if (_obj->unknown_tail_type == 1)
            {
              FIELD_BS (unknown_tail_bs, 0);
            }
          if (_obj->unknown_tail_type == 2)
            {
              FIELD_BL (unknown_tail_bl1, 0);
              FIELD_BL (unknown_tail_bl2, 0);
            }
        }
      else
        {
          AEC_TOBJ (floor_surface, AECSpaceSurface);
          AEC_TOBJ (ceiling_surface, AECSpaceSurface);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceProfileBased)
  AEC_BASE (AECImpSpace);
  SUBCLASS (AecImpSpaceProfileBased)
  AEC_VERSION (AECImpSpaceProfileBased, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpace2d)
  AEC_BASE (AECImpSpaceProfileBased);
  SUBCLASS (AecImpSpace2d)
  AEC_VERSION (AECImpSpace2d, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceGraph)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceGraph)
  AEC_VERSION (AECSpaceGraph, 1);
  FIELD_BL (last_edge_index, 90);
  FIELD_BS (edges_obj_version, 0);
  FIELD_T (edges_name, 0);
  FIELD_BS (edges_version, 0);
  FIELD_BL (num_edges, 0);
  AEC_OBJVEC (edges, num_edges, i1);
  AEC_SUB (joints, AECImpArray);
  AEC_SUB (spaces, AECImpArray);
  AEC_REPEAT (_obj->num_edges, boundary_rels, Dwg_AECSpaceGraph_boundary_rels, i1)
      AEC_REPEAT (6, boundary_rels[i1].edge_rels, Dwg_AECSpaceGraph_edge_rels, i2)
          FIELD_BL (boundary_rels[i1].edge_rels[i2].boundary_rel, 91);
      AEC_END_REPEAT (boundary_rels[i1].edge_rels)
  AEC_END_REPEAT (boundary_rels)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceBoundary)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpSpaceBoundary)
  AEC_VERSION (AECImpSpaceBoundary, 1);
  AEC_SUB (space_graph, AECSpaceGraph);
  FIELD_BS (is_manage_contained_spaces, 70);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (interior_material, 5, 0);
      FIELD_HANDLE (exterior_material, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceExtrusion)
  AEC_BASE (AECImpSpaceProfileBased);
  SUBCLASS (AecImpSpaceExtrusion)
  AEC_VERSION (AECImpSpaceExtrusion, 1);
  AEC_TOBJ (floor_surface, AECSpaceSurface);
  AEC_TOBJ (ceiling_surface, AECSpaceSurface);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceFreeform)
  AEC_BASE (AECImpCellLayoutTool);
  SUBCLASS (AecImpSpaceFreeform)
  FIELD_BS (space_version, 170);
  if (_obj->space_version < 50)
    {
      FIELD_HANDLE (owner_boundary, 5, 341);
    }
  FIELD_HANDLE (style, 5, 342);
  AEC_TOBJ (base_profile, AECGeProfile);
  FIELD_BD (base_height, 40);
  FIELD_BD (ceiling_boundary_thickness, 41);
  FIELD_BD (floor_boundary_thickness, 42);
  FIELD_BD (height_of_space_above_ceiling_boundary, 43);
  if (_obj->space_version < 50)
    {
      FIELD_BL (num_interference_ids, 0);
      HANDLE_VECTOR (interference_ids, num_interference_ids, 4, 331);
    }
  else
    {
      FIELD_RC (edit_boundary_flags, 0);
      AEC_TOBJ (usable_profile, AECGeProfile);
      AEC_TOBJ (gross_profile, AECGeProfile);
      AEC_TOBJ (net_profile, AECGeProfile);
      if (_obj->space_version < 60)
        {
          FIELD_BS (geometry_type, 0);
        }
      FIELD_BD (height_below_floor, 0);
      FIELD_BD (calculation_plane1, 0);
      FIELD_BD (calculation_plane2, 0);
      FIELD_BS (justification, 0);
      FIELD_RC (assoc_flags, 0);
      FIELD_BS (offset_boundaries, 0);
      FIELD_T (name, 0);
      FIELD_HANDLE (name_item, 5, 0);
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_188_b, 0);
          FIELD_RC (unknown_188_rc, 0);
        }
      FIELD_B (has_body_188, 0);
      if (_obj->has_body_188)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      if (_obj->space_version < 60)
        {
          FIELD_BL (unknown_218, 0);
          FIELD_BL (unknown_21c, 0);
        }
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_220_b, 0);
          FIELD_RC (unknown_220_rc, 0);
        }
      FIELD_B (has_body_220, 0);
      if (_obj->has_body_220)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_2b0_b, 0);
          FIELD_RC (unknown_2b0_rc, 0);
        }
      FIELD_B (has_body_2b0, 0);
      if (_obj->has_body_2b0)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      if (_obj->space_version >= 60)
        {
          FIELD_B (unknown_340_b, 0);
          FIELD_RC (unknown_340_rc, 0);
        }
      FIELD_B (has_body_340, 0);
      if (_obj->has_body_340)
        {
          AEC_UNSUPPORTED (AECImpSpaceFreeform, "ModelerData (AModeler::Body::Read)");
        }
      AEC_SUB (interferences, AECImpArray);
      if (_obj->space_version >= 60)
        {
          FIELD_BL (unknown_tail_type, 0);
          if (_obj->unknown_tail_type == 1)
            {
              FIELD_BS (unknown_tail_bs, 0);
            }
          if (_obj->unknown_tail_type == 2)
            {
              FIELD_BL (unknown_tail_bl1, 0);
              FIELD_BL (unknown_tail_bl2, 0);
            }
        }
      else
        {
          AEC_TOBJ (floor_surface, AECSpaceSurface);
          AEC_TOBJ (ceiling_surface, AECSpaceSurface);
        }
    }
  AEC_VERSION (AECImpSpaceFreeform, 1);
  FIELD_BL (unknown_468, 0);
  FIELD_BL (unknown_46c, 0);
  if (_obj->unknown_468 == 30)
    {
      FIELD_BL (unknown_470, 0);
      FIELD_RCd (unknown_474, 0);
      FIELD_HANDLE (unknown_478, 4, 0);
    }
  AEC_SUB (unknown_428, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceModifier)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSpaceModifier)
  AEC_VERSION (AECImpSpaceModifier, 1);
  FIELD_T (formula, 1);
  FIELD_BL (num_params, 0);
  AEC_REPEAT (_obj->num_params, params, Dwg_AECImpSpaceModifier_params, i1)
      FIELD_T (params[i1].param_name, 2);
      FIELD_BD (params[i1].param_value, 40);
  AEC_END_REPEAT (params)
  FIELD_BL (num_algorithms, 0);
  AEC_T_VECTOR (algorithms, num_algorithms, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpSpaceStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpSpaceStyle)
  AEC_VERSION (AECImpSpaceStyle, 1);
  FIELD_T (unknown_58, 2);
  FIELD_BL (unknown_60, 90);
  FIELD_BL (unknown_64, 91);
  FIELD_BD (unknown_68, 40);
  FIELD_BD (target_area, 41);
  FIELD_BD (min_area, 42);
  FIELD_BD (max_area, 43);
  FIELD_BD (target_length, 44);
  FIELD_BD (min_length, 45);
  FIELD_BD (max_length, 46);
  FIELD_BD (target_width, 47);
  FIELD_BD (min_width, 48);
  FIELD_BD (max_width, 49);
  FIELD_BD (gross_offset, 50);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (floor_material, 5, 0);
      FIELD_HANDLE (ceiling_material, 5, 0);
      if (_obj->version >= 50)
        {
          FIELD_BD (usable_offset, 0);
          FIELD_HANDLE (name_definition, 5, 0);
          FIELD_BD (net_offset, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStair)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpStair)
  AEC_VERSION (AECImpStair, 1);
  AEC_OBJ (calculator_data);
  AEC_OBJ (stair_creator);
  FIELD_HANDLE (style, 5, 340);
  FIELD_BD (distance_to_first_tread_bottom, 40);
  FIELD_BD (distance_to_first_tread_top, 41);
  FIELD_B (is_add_tread_depth_bottom, 71);
  FIELD_B (is_add_tread_depth_top, 72);
  FIELD_BS (justification, 73);
  FIELD_BL (flags, 90);
  AEC_SUB (components, AECImpArray);
  FIELD_BS (terminate_with, 74);
  FIELD_BS (min_flight_limit_type, 75);
  FIELD_BS (min_flight_limit, 76);
  FIELD_BD (min_flight_height, 42);
  FIELD_BS (is_sloping_risers, 77);
  FIELD_BD (unknown_180, 43);
  FIELD_BD (additional_width, 44);
  FIELD_BD (nosing_length, 45);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (winder_style, 5, 0);
      FIELD_BL (num_tread_angles, 0);
      FIELD_VECTOR (tread_angles, BD, num_tread_angles, 0);
      FIELD_BS (max_flight_limit_type, 0);
      FIELD_BS (max_flight_limit, 0);
      FIELD_BD (max_flight_height, 0);
      AEC_SUB (spans, AECImpArray);
      FIELD_BD (graphics_path_offset, 0);
      if (_obj->version >= 50)
        {
          AEC_SUB (body_modifiers, AECImpArray);
          AEC_SUB (interferences, AECImpArray);
          AEC_OBJ (unknown_290);
          AEC_OBJ (unknown_298);
          AEC_OBJ (unknown_2a0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairCalculatorData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpStairCalculatorData)
  AEC_VERSION (AECImpStairCalculatorData, 1);
  FIELD_BD (unknown_38, 40);
  FIELD_BD (height, 41);
  FIELD_BD (length, 42);
  FIELD_BD (riser, 43);
  FIELD_BD (tread, 44);
  FIELD_BD (calc_value, 45);
  FIELD_BD (tread_thickness, 46);
  FIELD_BD (floor_top_offset, 47);
  FIELD_BD (unknown_78, 140);
  FIELD_BD (floor_top_depth, 141);
  FIELD_BD (floor_bottom_offset, 142);
  FIELD_BD (unknown_90, 143);
  FIELD_BD (floor_bottom_depth, 144);
  FIELD_BD (headroom_height, 145);
  FIELD_BD (unknown_a8, 146);
  FIELD_BD (nosing_length, 147);
  FIELD_BD (riser_thickness, 49);
  FIELD_BD (unknown_c0, 148);
  FIELD_BD (unknown_c8, 149);
  FIELD_BL (riser_count, 90);
  FIELD_BL (type, 93);
  AEC_OBJ (unknown_d8);
  FIELD_B (is_display_risers, 70);
  FIELD_B (is_display_treads, 71);
  FIELD_BD (landing_thickness, 50);
  FIELD_BD (side_clearance, 51);
  FIELD_BD (unknown_f8, 52);
  if (_obj->version >= 50)
    {
      FIELD_BD (unknown_100, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairCalculatorLimits)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpStairCalculatorLimits)
  AEC_VERSION (AECImpStairCalculatorLimits, 1);
  FIELD_BD (bd40, 40);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (bd43, 43);
  FIELD_BD (unknown_68, 0);
  FIELD_BD (unknown_70, 0);
  FIELD_BD (unknown_78, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BD (unknown_90, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_BD (unknown_b0, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_BD (unknown_c0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpStairComponent)
  AEC_VERSION (AECImpStairComponent, 1);
  AEC_OBJ (left_side);
  AEC_OBJ (right_side);
  if (_obj->version >= 50)
    {
      AEC_OBJ (unknown_48);
      AEC_OBJ (unknown_50);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairCustomComponent)
  AEC_BASE (AECImpStairComponent);
  SUBCLASS (AecImpStairCustomComponent)
  AEC_VERSION (AECImpStairCustomComponent, 1);
  FIELD_BS (unknown_60, 0);
  AEC_OBJ (obj_68);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairFlight)
  AEC_BASE (AECImpStairComponent);
  SUBCLASS (AecImpStairFlight)
  AEC_VERSION (AECImpStairFlight, 1);
  FIELD_BD (start_left_offset, 40);
  FIELD_BD (start_right_offset, 41);
  FIELD_BD (end_left_offset, 42);
  FIELD_BD (end_right_offset, 43);
  FIELD_BD (bd44, 44);
  FIELD_BD (bd45, 45);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairFlightArc)
  AEC_BASE (AECImpStairFlight);
  SUBCLASS (AecImpStairFlightArc)
  AEC_VERSION (AECImpStairFlightArc, 40);
  AEC_SUB (_od_ge_curve2d_98, AEC_OdGeCurve2d);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairFlightLinear)
  AEC_BASE (AECImpStairFlight);
  SUBCLASS (AecImpStairFlightLinear)
  AEC_VERSION (AECImpStairFlightLinear, 1);
  FIELD_2RD (start_point, 10);
  FIELD_2RD (end_point, 11);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpStairStyle)
  AEC_VERSION (AECImpStairStyle, 40);
  FIELD_BD (nosing_length, 40);
  AEC_SUB (components, AECImpArray);
  FIELD_BL (is_allow_vary_components, 90);
  FIELD_BD (tread_thickness, 42);
  FIELD_BD (riser_thickness, 43);
  FIELD_BD (landing_thickness, 44);
  FIELD_BD (additional_width, 45);
  FIELD_BD (distance_to_first_tread_top, 46);
  FIELD_BD (distance_to_first_tread_bottom, 47);
  FIELD_B (is_use_rule_based_calculator, 73);
  FIELD_BD (rule_min_limit, 48);
  FIELD_BD (rule_max_limit, 49);
  FIELD_BD (riser_height_mult, 50);
  FIELD_BD (tread_depth_mult, 51);
  FIELD_BD (min_slope_riser_height, 52);
  FIELD_BD (opt_slope_riser_height, 53);
  FIELD_BD (max_slope_riser_height, 54);
  FIELD_BD (max_slope_tread_depth, 55);
  FIELD_BD (opt_slope_tread_depth, 56);
  FIELD_BD (min_slope_tread_depth, 57);
  FIELD_BD (landing_length, 0);
  FIELD_BS (landing_location, 0);
  FIELD_HANDLE (tread_material, 5, 0);
  FIELD_HANDLE (riser_material, 5, 0);
  FIELD_HANDLE (landing_material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStairTurn)
  AEC_BASE (AECImpStairComponent);
  SUBCLASS (AecImpStairTurn)
  AEC_VERSION (AECImpStairTurn, 1);
  FIELD_BS (type, 70);
  FIELD_BD (left_offset, 40);
  FIELD_BD (right_offset, 41);
  FIELD_BL (num_points, 0);
  AEC_2RD_VECTOR (points, num_points, 10);
  if (_obj->version >= 40)
    {
      FIELD_2RD (center_point, 0);
      FIELD_BD (unknown_90, 0);
      FIELD_BD (unknown_98, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpStdSizeOpeningList)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpStdSizeOpeningList)
  AEC_VERSION (AECImpStdSizeOpeningList, 1);
  AEC_SUB (std_size_openings, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWall)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpWall)
  AEC_VERSION (AECImpWall, 1);
  FIELD_HANDLE (style, 5, 341);
  FIELD_HANDLE (cleanup_group_def, 5, 343);
  FIELD_BD (height, 40);
  FIELD_BD (justification, 0);
  FIELD_BD (width, 42);
  FIELD_BD (cleanup_radius, 43);
  AEC_OBJ (top_cut_line);
  AEC_OBJ (bottom_cut_line);
  AEC_SUB (modifiers, AECImpArray);
  AEC_SUB (style_overrides, AECImpArray);
  AEC_SUB (interferences, AECImpArray);
  AEC_SUB (merge_infos, AECImpArray);
  AEC_SUB (custom_geometries, AECImpArray);
  FIELD_BS (graph_line_position, 74);
  if (_obj->version >= 60)
    {
      AEC_SUB (wall_comp_overrides, AECImpArray);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallArc)
  AEC_BASE (AECImpWall);
  SUBCLASS (AecImpWallArc)
  AEC_VERSION (AECImpWallArc, 1);
  FIELD_BD (arc_center, 0);
  FIELD_BD (delta_angle, 0);
  FIELD_B (is_clockwise, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallLinear)
  AEC_BASE (AECImpWall);
  SUBCLASS (AecImpWallLinear)
  AEC_VERSION (AECImpWallLinear, 1);
  FIELD_BD (length, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallModStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpWallModStyle)
  AEC_VERSION (AECImpWallModStyle, 1);
  AEC_OBJ (obj_58);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWallStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpWallStyle)
  AEC_VERSION (AECImpWallStyle, 1);
  FIELD_HANDLE (endcap_style, 5, 340);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (opening_endcap_style, 5, 0);
      FIELD_HANDLE (window_endcap_style, 5, 0);
    }
  FIELD_HANDLE (door_endcap_style, 5, 0);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (window_assembly_endcap_style, 5, 0);
      FIELD_HANDLE (shrinkwrap_material, 5, 0);
    }
  AEC_SUB (components, AECImpArray);
  FIELD_BS (flags, 70);
  FIELD_BD (wall_width, 40);
  FIELD_BD (base_height, 41);
  FIELD_BD (roof_line_offset, 42);
  FIELD_BD (floor_line_offset, 43);
  FIELD_BD (cleanup_radius, 44);
  FIELD_B (automatic_cleanups, 71);
  FIELD_HANDLE (cleanup_group_def, 5, 342);
  FIELD_RCd (justification, 280);
  if (_obj->version >= 50)
    {
      FIELD_B (is_left_side_exterior, 0);
      FIELD_B (is_right_side_exterior, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindow)
  AEC_BASE (AECImpOpenFiller);
  SUBCLASS (AecImpWindow)
  AEC_VERSION (AECImpWindow, 1);
  FIELD_HANDLE (style, 5, 345);
  if (_obj->version >= 70)
    {
      FIELD_B (unknown_130, 0);
      FIELD_BS (unknown_134, 0);
      FIELD_BD (unknown_138, 0);
      FIELD_BD (unknown_140, 0);
      FIELD_BD (unknown_148, 0);
      FIELD_B (unknown_150, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindowAssembly)
  AEC_BASE (AECImpGridAssembly);
  SUBCLASS (AecImpWindowAssembly)
  AEC_VERSION (AECImpWindowAssembly, 1);
  FIELD_BD (width, 41);
  FIELD_BD (height, 40);
  FIELD_BD (rise, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindowAssemblyStyle)
  AEC_BASE (AECImpGridAssemblyStyle);
  SUBCLASS (AecImpWindowAssemblyStyle)
  AEC_VERSION (AECImpWindowAssemblyStyle, 1);
  FIELD_BD (bd43, 43);
  FIELD_BD (bd42, 42);
  FIELD_BD (bd44, 44);
  FIELD_BS (bs70, 70);
  FIELD_BS (shape_type, 71);
  FIELD_HANDLE (profile, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpWindowStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpWindowStyle)
  AEC_VERSION (AECImpWindowStyle, 1);
  FIELD_B (auto_adjust_to_width_of_wall, 72);
  FIELD_BD (frame_width, 42);
  FIELD_BD (frame_depth, 43);
  FIELD_BD (sash_width, 40);
  FIELD_BD (sash_depth, 41);
  FIELD_BD (glass_thickness, 44);
  FIELD_BS (window_type, 70);
  FIELD_BS (window_shape, 71);
  FIELD_HANDLE (profile, 5, 346);
  if (_obj->version >= 40)
    {
      FIELD_HANDLE (frame_material, 5, 0);
      FIELD_HANDLE (sash_material, 5, 0);
      FIELD_HANDLE (glass_material, 5, 0);
      FIELD_HANDLE (muntins_material, 5, 0);
      if (_obj->version >= 70)
        {
          FIELD_B (unknown_b8, 0);
          FIELD_B (is_butt_glazing_at_corner, 0);
          FIELD_BD (corner_frame_width, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZone)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AecImpZone)
  AEC_VERSION (AECImpZone, 1);
  FIELD_HANDLE (style, 5, 0);
  FIELD_T (name, 0);
  FIELD_HANDLE (name_definition, 5, 0);
  FIELD_BD (boundary_offset, 0);
  FIELD_RC (unknown_108, 0);
  AEC_SUB (spaces, AECImpArray);
  AEC_SUB (zones, AECImpArray);
  FIELD_B (may_include_areas, 0);
  FIELD_B (may_include_area_groups, 0);
  FIELD_BL (num_calculation_types, 0);
  AEC_T_VECTOR (calculation_types, num_calculation_types, 0);
  if (_obj->version >= 60)
    {
      FIELD_B (has_unknown_198, 0);
      if (_obj->has_unknown_198)
        {
          AEC_SUB (unknown_198, AECGeProfile);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZoneDefNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpZoneDefNode)
  AEC_VERSION (AECImpZoneDefNode, 1);
  FIELD_T (name, 0);
  FIELD_T (node_description, 0);
  FIELD_BS (can_include_flags, 0);
  FIELD_HANDLE (zone_style, 5, 0);
  FIELD_BL (num_calculation_types, 0);
  AEC_T_VECTOR (calculation_types, num_calculation_types, 0);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECZoneDefNode)
  AEC_BASE (AECAbstractTreeNodeSpace);
  SUBCLASS (AecZoneDefNode)
  AEC_VERSION (AECZoneDefNode, 1);
  AEC_SUB (imp, AECImpZoneDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZoneDef)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpZoneDef)
  AEC_VERSION (AECImpZoneDef, 1);
  AEC_SUB (zone_def_node_58, AECZoneDefNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECImpZoneStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecImpZoneStyle)
  AEC_VERSION (AECImpZoneStyle, 1);
  FIELD_B (is_space_exclusive, 0);
  FIELD_B (is_zone_exclusive, 0);
  FIELD_HANDLE (name_definition, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecIndexSpecifier)
  AEC_VERSION (AECIndexSpecifier, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifierBoundaryEdge)
  AEC_BASE (AECIndexSpecifier);
  SUBCLASS (AecIndexSpecifierBoundaryEdge)
  AEC_VERSION (AECIndexSpecifierBoundaryEdge, 1);
  FIELD_BS (is_bottom, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifierExplicit)
  AEC_BASE (AECIndexSpecifier);
  SUBCLASS (AecIndexSpecifierExplicit)
  AEC_VERSION (AECIndexSpecifierExplicit, 1);
  FIELD_BL (num_vec_40, 0);
  FIELD_VECTOR (vec_40, BS, num_vec_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECIndexSpecifierLocation)
  AEC_BASE (AECIndexSpecifier);
  SUBCLASS (AecIndexSpecifierLocation)
  AEC_VERSION (AECIndexSpecifierLocation, 1);
  FIELD_BS (is_end, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECInstanceBasedValue)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecInstanceBasedValue)
  AEC_VERSION (AECInstanceBasedValue, 1);
  FIELD_BD (base_value, 40);
  FIELD_BD (operand, 41);
  FIELD_BS (operator_, 70);
  FIELD_B (use_base_value, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECInterferenceEntityData)
  AEC_BASE (AECDbObjectIdNotificationData);
  SUBCLASS (AecInterferenceEntityData)
  AEC_VERSION (AECInterferenceEntityData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECInterferenceEntityProfileData)
  AEC_BASE (AECDbObjectIdNotificationData);
  SUBCLASS (AecInterferenceEntityProfileData)
  AEC_VERSION (AECInterferenceEntityProfileData, 1);
  FIELD_RC (save_profile_flags, 0);
  AEC_SUB (ge_profile_78, AECGeProfile);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayerKeyDefinition)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayerKeyDefinition)
  AEC_VERSION (AECLayerKeyDefinition, 1);
  FIELD_T (key, 1);
  FIELD_T (layer_name, 2);
  FIELD_T (lk_description, 3);
  FIELD_T (line_type, 4);
  FIELD_T (plot_style, 5);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 70);
    }
  else
    {
      FIELD_BS (color_index, 70);
    }
  FIELD_BL (line_weight, 90);
  FIELD_B (is_plotted, 280);
  FIELD_BL (num_overrides, 71);
  AEC_REPEAT (_obj->num_overrides, overrides, Dwg_AECLayerKeyDefinition_overrides, i1)
      FIELD_T (overrides[i1].override_by_index, 6);
  AEC_END_REPEAT (overrides)
  if (aec_version >= 70)
    {
      FIELD_BL (unknown_a0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutCurveNode)
  AEC_BASE (AECLayoutNode);
  SUBCLASS (AecLayoutCurveNode)
  AEC_VERSION (AECLayoutCurveNode, 1);
  FIELD_BD (offset_x, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid2dCell)
  AEC_BASE (AECLayoutCell);
  SUBCLASS (AecLayoutGrid2dCell)
  AEC_VERSION (AECLayoutGrid2dCell, 1);
  FIELD_BL (cell_number_along_x, 91);
  FIELD_BL (cell_number_along_y, 92);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid2dNode)
  AEC_BASE (AECLayoutCurveNode);
  SUBCLASS (AecLayoutGrid2dNode)
  AEC_VERSION (AECLayoutGrid2dNode, 1);
  FIELD_BD (offset_y, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid3dCell)
  AEC_BASE (AECLayoutGrid2dCell);
  SUBCLASS (AecLayoutGrid3dCell)
  AEC_VERSION (AECLayoutGrid3dCell, 1);
  FIELD_BL (cell_number_along_z, 91);
  FIELD_BL (cell_plane, 92);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid3dNode)
  AEC_BASE (AECLayoutGrid2dNode);
  SUBCLASS (AecLayoutGrid3dNode)
  AEC_VERSION (AECLayoutGrid3dNode, 1);
  FIELD_BD (offset_z, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutVolume)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLayoutVolume)
  AEC_VERSION (AECLayoutVolume, 1);
  FIELD_BL (index, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLayoutGrid3dVolume)
  AEC_BASE (AECLayoutVolume);
  SUBCLASS (AecLayoutGrid3dVolume)
  AEC_VERSION (AECLayoutGrid3dVolume, 1);
  FIELD_BL (x_position, 91);
  FIELD_BL (y_position, 92);
  FIELD_BL (z_position, 93);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLineWorkComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLineWorkComponent)
  AEC_VERSION (AECLineWorkComponent, 1);
  FIELD_BS (index, 70);
  FIELD_T (name, 3);
  FIELD_T (lw_comp_description, 4);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECLineWorkRule)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecLineWorkRule)
  AEC_VERSION (AECLineWorkRule, 1);
  FIELD_BS (component_index, 70);
  FIELD_BL (unknown_60, 90);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 0);
    }
  else
    {
      FIELD_BS (color_index, 0);
    }
  FIELD_T (lw_rule_description, 3);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockAttribute)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockAttribute)
  AEC_VERSION (AECMvBlockAttribute, 1);
  FIELD_T (prompt, 305);
  FIELD_HANDLE (layer, 5, 340);
  if (_obj->version >= 40)
    {
      FIELD_CMC (color, 0);
    }
  else
    {
      FIELD_BS (color_index, 0);
    }
  FIELD_HANDLE (linetype, 5, 341);
  FIELD_RC (text_horz_alignment, 72);
  FIELD_RC (text_vert_alignment, 73);
  FIELD_3BD (position, 10);
  FIELD_3BD (alignment_point, 11);
  FIELD_3BD (normal, 210);
  FIELD_BD (thickness, 149);
  FIELD_BD (oblique, 51);
  FIELD_BD (rotation, 50);
  FIELD_BD (height, 40);
  FIELD_BD (width_factor, 41);
  FIELD_T (value, 1);
  FIELD_HANDLE (text_style, 5, 342);
  FIELD_B (is_backward, 0);
  FIELD_B (is_upside_down, 0);
  FIELD_T (tag, 2);
  FIELD_B (is_invisible, 70);
  FIELD_BS (unknown_10a, 74);
  FIELD_BS (line_weight, 173);
  FIELD_BD (linetype_scale, 0);
  FIELD_BS (unknown_118, 174);
  FIELD_HANDLE (unknown_120, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockDispRepDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockDispRepDef)
  AEC_VERSION (AECMvBlockDispRepDef, 1);
  FIELD_HANDLE (display_representation, 5, 340);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockViewDefinition)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockViewDefinition)
  AEC_VERSION (AECMvBlockViewDefinition, 1);
  FIELD_HANDLE (block, 5, 341);
  FIELD_BS (bs90, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECMvBlockViewInstance)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecMvBlockViewInstance)
  AEC_VERSION (AECMvBlockViewInstance, 1);
  FIELD_HANDLE (block, 5, 341);
  FIELD_3BD (offset, 15);
  AEC_SUB (array_58, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecOverride)
  AEC_VERSION (AECOverride, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideCalculationModifier)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideCalculationModifier)
  AEC_VERSION (AECOverrideCalculationModifier, 1);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideCanBoundSpaces)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideCanBoundSpaces)
  AEC_VERSION (AECOverrideCanBoundSpaces, 1);
  FIELD_BS (bound_spaces, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideDispProps)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideDispProps)
  AEC_VERSION (AECOverrideDispProps, 1);
  FIELD_HANDLE (disp_rep, 5, 340);
  FIELD_HANDLE (disp_props, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideHatchAlignment)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideHatchAlignment)
  AEC_VERSION (AECOverrideHatchAlignment, 1);
  FIELD_HANDLE (disp_rep, 5, 0);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BS (unknown_50, 0);
  FIELD_BS (is_apply_by_orientation, 0);
  FIELD_BD (offset_x, 0);
  FIELD_BD (offset_y, 0);
  FIELD_BD (rotation, 0);
  FIELD_3BD (plane_origin, 0);
  FIELD_3BD (plane_normal, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideMask)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideMask)
  AEC_VERSION (AECOverrideMask, 1);
  FIELD_HANDLE (display_representation, 5, 340);
  FIELD_HANDLE (mask_block, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideMaterialAssignment)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideMaterialAssignment)
  AEC_VERSION (AECOverrideMaterialAssignment, 1);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BS (component_id, 0);
  FIELD_BL (location_id, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECOverrideScheduleDataLocation)
  AEC_BASE (AECOverride);
  SUBCLASS (AecOverrideScheduleDataLocation)
  AEC_VERSION (AECOverrideScheduleDataLocation, 1);
  FIELD_3BD (location, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECProperty)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecProperty)
  AEC_VERSION (AECProperty, 1);
  FIELD_BL (property_def_index, 92);
  FIELD_BS (type, 70);
  FIELD_BS (value_type, 0);
  if (_obj->value_type == 3 || _obj->value_type == 19)
    {
      FIELD_BL (value_bl, 0);
    }
  if (_obj->value_type == 5)
    {
      FIELD_BD (value_bd, 0);
    }
  if (_obj->value_type == 8)
    {
      FIELD_T (value_t, 0);
    }
  if (_obj->value_type == 11)
    {
      FIELD_B (value_b, 0);
    }
  if (_obj->value_type == 0x200c)
    {
      FIELD_BL (value_num_items, 0);
      AEC_REPEAT (_obj->value_num_items, value_items, Dwg_AECProperty_value_items, i1)
          FIELD_BS (value_items[i1].value_item_type, 0);
          if (_obj->value_items[i1].value_item_type == 3 || _obj->value_items[i1].value_item_type == 19)
            {
              FIELD_BL (value_items[i1].value_item_bl, 0);
            }
          if (_obj->value_items[i1].value_item_type == 5)
            {
              FIELD_BD (value_items[i1].value_item_bd, 0);
            }
          if (_obj->value_items[i1].value_item_type == 8)
            {
              FIELD_T (value_items[i1].value_item_t, 0);
            }
          if (_obj->value_items[i1].value_item_type == 11)
            {
              FIELD_B (value_items[i1].value_item_b, 0);
            }
          if (_obj->value_items[i1].value_item_type == 0x200c)
            {
              AEC_UNSUPPORTED (AECProperty, "nested AECVariant array");
            }
      AEC_END_REPEAT (value_items)
    }
  FIELD_B (is_unspecified, 71);
  if (_obj->version >= 50)
    {
      if (_obj->type == 6)
        {
          FIELD_HANDLE (list_item_hard_pointer_id, 5, 0);
        }
      AEC_SUB (unit_type, AECUnitType);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecPropertyDef)
  AEC_VERSION (AECPropertyDef, 1);
  FIELD_BL (index, 92);
  FIELD_T (name, 1);
  FIELD_BS (type, 70);
  FIELD_B (is_automatic, 0);
  if (_obj->is_automatic)
    {
      FIELD_BL (num_query_infos, 0);
      AEC_REPEAT (_obj->num_query_infos, query_infos, Dwg_AEC_QueryInfo, i1)
          AEC_QUERYINFO (query_infos[i1]);
      AEC_END_REPEAT (query_infos)
    }
  FIELD_HANDLE (data_format, 5, 340);
  FIELD_BS (default_value_type, 0);
  if (_obj->default_value_type == 3 || _obj->default_value_type == 19)
    {
      FIELD_BL (default_value_bl, 0);
    }
  if (_obj->default_value_type == 5)
    {
      FIELD_BD (default_value_bd, 0);
    }
  if (_obj->default_value_type == 8)
    {
      FIELD_T (default_value_t, 0);
    }
  if (_obj->default_value_type == 11)
    {
      FIELD_B (default_value_b, 0);
    }
  if (_obj->default_value_type == 0x200c)
    {
      FIELD_BL (default_value_num_items, 0);
      AEC_REPEAT (_obj->default_value_num_items, default_value_items, Dwg_AECPropertyDef_default_value_items, i1)
          FIELD_BS (default_value_items[i1].default_value_item_type, 0);
          if (_obj->default_value_items[i1].default_value_item_type == 3 || _obj->default_value_items[i1].default_value_item_type == 19)
            {
              FIELD_BL (default_value_items[i1].default_value_item_bl, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 5)
            {
              FIELD_BD (default_value_items[i1].default_value_item_bd, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 8)
            {
              FIELD_T (default_value_items[i1].default_value_item_t, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 11)
            {
              FIELD_B (default_value_items[i1].default_value_item_b, 0);
            }
          if (_obj->default_value_items[i1].default_value_item_type == 0x200c)
            {
              AEC_UNSUPPORTED (AECPropertyDef, "nested AECVariant array");
            }
      AEC_END_REPEAT (default_value_items)
    }
  FIELD_B (is_default_unspecified, 71);
  if (_obj->version >= 50)
    {
      AEC_SUB (unit_type, AECUnitType);
      if (_obj->type == 6)
        {
          FIELD_HANDLE (list_hard_id, 5, 0);
          FIELD_HANDLE (list_item_hard_id, 5, 0);
        }
      FIELD_T (global_name, 0);
      FIELD_RC (is_locked, 0);
      FIELD_BL (order, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefAnchor)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefAnchor)
  AEC_VERSION (AECPropertyDefAnchor, 1);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (propery_def_index, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefClassification)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefClassification)
  AEC_VERSION (AECPropertyDefClassification, 40);
  FIELD_HANDLE (classification_system, 5, 0);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (property_def_index, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefFormula)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefFormula)
  AEC_VERSION (AECPropertyDefFormula, 1);
  FIELD_T (operators, 0);
  FIELD_RCd (use_name_as_desctiption, 0);
  FIELD_BL (num_variables, 0);
  AEC_REPEAT (_obj->num_variables, variables, Dwg_AECPropertyDefFormula_variables, i1)
      FIELD_BL (variables[i1].variable_id, 0);
      if (_obj->version >= 50)
        {
          AEC_OBJ (variables[i1].variable_data);
        }
      else
        {
          FIELD_HANDLE (variables[i1].variable_property_set_def, 5, 0);
          FIELD_BL (variables[i1].variable_property_def_index, 0);
          FIELD_B (variables[i1].variable_is_local, 0);
        }
  AEC_END_REPEAT (variables)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefGraphic)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefGraphic)
  AEC_VERSION (AECPropertyDefGraphic, 1);
  FIELD_BL (type, 0);
  FIELD_T (block_name, 0);
  FIELD_T (path, 0);
  FIELD_BD (rotation, 0);
  FIELD_T (layer_key, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefLocation)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefLocation)
  AEC_VERSION (AECPropertyDefLocation, 1);
  FIELD_T (aec_class_name, 0);
  FIELD_HANDLE (property_set_def, 5, 0);
  FIELD_BL (propery_def_index, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefMaterial)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefMaterial)
  AEC_VERSION (AECPropertyDefMaterial, 1);
  if (_obj->version >= 40)
    {
      FIELD_BL (num_classes, 0);
      AEC_REPEAT (_obj->num_classes, classes, Dwg_AECPropertyDefMaterial_classes, i1)
          FIELD_T (classes[i1].aec_class_name, 0);
          FIELD_BL (classes[i1].material, 0);
      AEC_END_REPEAT (classes)
      FIELD_BL (num_unknown_160, 0);
      AEC_REPEAT (_obj->num_unknown_160, unknown_160s, Dwg_AECPropertyDefMaterial_unknown_160s, i1)
          FIELD_T (unknown_160s[i1].unknown_160, 0);
          FIELD_BL (unknown_160s[i1].unknown_178, 0);
      AEC_END_REPEAT (unknown_160s)
      FIELD_HANDLE (property_set_def, 5, 0);
      FIELD_BL (property_def_index, 0);
      FIELD_RC (use_name_as_desctiption, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECPropertyDefProject)
  AEC_BASE (AECPropertyDef);
  SUBCLASS (AecPropertyDefProject)
  AEC_VERSION (AECPropertyDefProject, 1);
  FIELD_BL (project_info_index, 0);
  FIELD_T (project_name, 0);
  FIELD_T (project_part, 0);
  FIELD_RC (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailing)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailing)
  AEC_VERSION (AECRailing, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingHeightInfo)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailingHeightInfo)
  AEC_VERSION (AECRailingHeightInfo, 1);
  FIELD_BL (num_vec_38, 0);
  FIELD_VECTOR (vec_38, BD, num_vec_38, 0);
  FIELD_BL (num_vec_50, 0);
  FIELD_VECTOR (vec_50, BD, num_vec_50, 0);
  FIELD_BL (num_vec_68, 0);
  FIELD_VECTOR (vec_68, BD, num_vec_68, 0);
  FIELD_BS (bs71, 71);
  AEC_OBJ (obj_80);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingLowerProfile)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRailingLowerProfile)
  AEC_VERSION (AECRailingLowerProfile, 1);
  AEC_OBJ (polyline);
  FIELD_BL (num_node_offsets, 0);
  FIELD_VECTOR (node_offsets, BD, num_node_offsets, 40);
  FIELD_BL (num_node_elevations, 0);
  FIELD_VECTOR (node_elevations, BD, num_node_elevations, 41);
  FIELD_BD (unknown_70, 42);
  FIELD_BD (base_elevation, 43);
  FIELD_BL (num_node_slope_infos, 0);
  FIELD_VECTOR (node_slope_infos, BS, num_node_slope_infos, 73);
  if (_obj->version >= 40)
    {
      AEC_SUB (height_info, AECRailingHeightInfo);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRailingPost)
  AEC_BASE (AECRailingVerticalComponent);
  SUBCLASS (AecRailingPost)
  AEC_VERSION (AECRailingPost, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECRoofComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecRoofComp)
  AEC_VERSION (AECRoofComp, 1);
  AEC_OBJ (obj_38);
  AEC_SUB (normal_type, AECGeRoofSolution);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMember)
  AEC_BASE (AECDbDispProps);
  SUBCLASS (AecsDbDispPropsMember)
  AEC_VERSION (AECSDbDispPropsMember, 1);
  AEC_SUB (components, AECImpArray);
  AEC_SUB (custom_blocks, AECImpArray);
  FIELD_RC (is_disable_cusom_blocks, 71);
  if (_obj->version >= 50)
    {
      FIELD_RC (unknown_c9, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberLogical)
  AEC_BASE (AECSDbDispPropsMember);
  SUBCLASS (AecsDbDispPropsMemberLogical)
  AEC_VERSION (AECSDbDispPropsMemberLogical, 1);
  AEC_SUB (array_d8, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberProjected)
  AEC_BASE (AECSDbDispPropsMember);
  SUBCLASS (AecsDbDispPropsMemberProjected)
  AEC_VERSION (AECSDbDispPropsMemberProjected, 1);
  AEC_SUB (array_d8, AECImpArray);
  AEC_SUB (array_118, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberPlan)
  AEC_BASE (AECSDbDispPropsMemberProjected);
  SUBCLASS (AecsDbDispPropsMemberPlan)
  AEC_VERSION (AECSDbDispPropsMemberPlan, 40);
  AEC_SUB (array_160, AECImpArray);
  AEC_SUB (array_1a0, AECImpArray);
  FIELD_BD (cut_plane, 40);
  FIELD_RC (rc72, 72);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispPropsMemberPlanSketch)
  AEC_BASE (AECSDbDispPropsMemberPlan);
  SUBCLASS (AecsDbDispPropsMemberPlanSketch)
  AEC_VERSION (AECSDbDispPropsMemberPlanSketch, 1);
  AEC_SUB (array_1f8, AECImpArray);
  FIELD_BD (start_offset, 41);
  FIELD_BD (end_offset, 42);
  FIELD_BD (offset, 43);
  FIELD_RC (rc73, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberProjected)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecsDbDispRepMemberProjected)
  AEC_VERSION (AECSDbDispRepMemberProjected, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberElevationDesign)
  AEC_BASE (AECSDbDispRepMemberProjected);
  SUBCLASS (AecsDbDispRepMemberElevationDesign)
  AEC_VERSION (AECSDbDispRepMemberElevationDesign, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberElevationDetail)
  AEC_BASE (AECSDbDispRepMemberProjected);
  SUBCLASS (AecsDbDispRepMemberElevationDetail)
  AEC_VERSION (AECSDbDispRepMemberElevationDetail, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberLogical)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecsDbDispRepMemberLogical)
  AEC_VERSION (AECSDbDispRepMemberLogical, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberModel)
  AEC_BASE (AECSDbDispRepMember);
  SUBCLASS (AecsDbDispRepMemberModel)
  AEC_VERSION (AECSDbDispRepMemberModel, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberModelDesign)
  AEC_BASE (AECSDbDispRepMemberModel);
  SUBCLASS (AecsDbDispRepMemberModelDesign)
  AEC_VERSION (AECSDbDispRepMemberModelDesign, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberModelDetail)
  AEC_BASE (AECSDbDispRepMemberModel);
  SUBCLASS (AecsDbDispRepMemberModelDetail)
  AEC_VERSION (AECSDbDispRepMemberModelDetail, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlan)
  AEC_BASE (AECSDbDispRepMemberProjected);
  SUBCLASS (AecsDbDispRepMemberPlan)
  AEC_VERSION (AECSDbDispRepMemberPlan, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlan100)
  AEC_BASE (AECSDbDispRepMemberPlan);
  AEC_VERSION (AECSDbDispRepMemberPlan100, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlan50)
  AEC_BASE (AECSDbDispRepMemberPlan);
  AEC_VERSION (AECSDbDispRepMemberPlan50, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlanDesign)
  AEC_BASE (AECSDbDispRepMemberPlan);
  SUBCLASS (AecsDbDispRepMemberPlanDesign)
  AEC_VERSION (AECSDbDispRepMemberPlanDesign, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlanDetail)
  AEC_BASE (AECSDbDispRepMemberPlan);
  SUBCLASS (AecsDbDispRepMemberPlanDetail)
  AEC_VERSION (AECSDbDispRepMemberPlanDetail, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbDispRepMemberPlanSketch)
  AEC_BASE (AECSDbDispRepMemberPlan);
  SUBCLASS (AecsDbDispRepMemberPlanSketch)
  AEC_VERSION (AECSDbDispRepMemberPlanSketch, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbMember)
  AEC_BASE (AECDbLayoutTool);
  SUBCLASS (AecsDbMember)
  AEC_VERSION (AECSDbMember, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbMemberNodeShape)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecsDbMemberNodeShape)
  AEC_VERSION (AECSDbMemberNodeShape, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbMemberStyle)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AecsDbMemberStyle)
  AEC_VERSION (AECSDbMemberStyle, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSDbVarsStructureBase)
  AEC_BASE (AECDbVars);
  SUBCLASS (AecsDbVarsStructureBase)
  AEC_VERSION (AECSDbVarsStructureBase, 1);
  FIELD_BD (connection_marker_size, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSImpMember)
  AEC_BASE (AECImpLayoutTool);
  SUBCLASS (AecsImpMember)
  AEC_VERSION (AECSImpMember, 1);
  FIELD_HANDLE (style, 5, 341);
  AEC_SUB (path, AECGePolyline2d);
  FIELD_BS (justification, 73);
  FIELD_BS (member_type, 75);
  FIELD_BD (start_offset, 40);
  FIELD_BD (end_offset, 41);
  FIELD_BD (unknown_118, 42);
  FIELD_BD (unknown_120, 43);
  AEC_SUB (trim_planes, AECImpArray);
  FIELD_RC (is_overall_extents, 74);
  if (_obj->version >= 50)
    {
      AEC_SUB (body_modifiers, AECImpArray);
      AEC_SUB (interferences, AECImpArray);
    }
  if (_obj->version >= 60)
    {
      FIELD_BL (unknown_1f0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSImpMemberNodeShape)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecsImpMemberNodeShape)
  AEC_VERSION (AECSImpMemberNodeShape, 1);
  AEC_SUB (array_58, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSImpMemberStyle)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AecsImpMemberStyle)
  AEC_VERSION (AECSImpMemberStyle, 1);
  AEC_SUB (components, AECImpArray);
  FIELD_BL (next_component_index, 90);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberBodyModifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberBodyModifier)
  AEC_VERSION (AECSMemberBodyModifier, 1);
  FIELD_BS (component_index, 0);
  FIELD_RC (operation, 0);
  AEC_OBJ (body);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberComponent)
  AEC_VERSION (AECSMemberComponent, 40);
  AEC_OBJ (obj_20_20);
  AEC_OBJ (obj_20_28);
  FIELD_BL (bl73, 73);
  FIELD_BS (bs74, 74);
  FIELD_T (t1, 1);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_HANDLE (material, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberInterference)
  AEC_VERSION (AECSMemberInterference, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberNodeComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberNodeComponent)
  AEC_VERSION (AECSMemberNodeComponent, 1);
  FIELD_HANDLE (node_shape, 5, 341);
  FIELD_BD (scale, 40);
  FIELD_BD (rotation, 41);
  FIELD_2RD (offset, 10);
  FIELD_B (is_mirror, 70);
  AEC_OBJ (node_id);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberNodeId)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberNodeId)
  AEC_VERSION (AECSMemberNodeId, 1);
  FIELD_BS (is_relative_to_start, 70);
  FIELD_BS (node_index, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSMemberNodeShapeDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsMemberNodeShapeDef)
  AEC_VERSION (AECSMemberNodeShapeDef, 1);
  AEC_OBJ (profile);
  FIELD_BL (num_curves, 0);
  AEC_REPEAT (_obj->num_curves, curves, Dwg_AECSMemberNodeShapeDef_curves, i1)
      AEC_SUB (curves[i1].curve, AEC_OdGeCurve2d);
  AEC_END_REPEAT (curves)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSTrimPlane)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecsTrimPlane)
  AEC_VERSION (AECSTrimPlane, 1);
  AEC_PLANE (plane);
  FIELD_BS (origin, 68);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableCellFormat)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableCellFormat)
  AEC_VERSION (AECScheduleTableCellFormat, 1);
  FIELD_HANDLE (unknown_38, 5, 341);
  FIELD_HANDLE (text_style, 5, 340);
  FIELD_BS (justification, 70);
  FIELD_BD (text_height, 41);
  FIELD_BD (text_gap, 42);
  FIELD_BD (fixed_cell_width, 40);
  FIELD_BS (orientation, 71);
  FIELD_BS (matrix_symbol, 72);
  FIELD_B (is_use_matrix_symbol_for_true_false, 73);
  if (aec_version >= 70)
    {
      FIELD_B (unknown_71, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableCellFormatOverride)
  AEC_BASE (AECScheduleTableCellFormat);
  SUBCLASS (AecScheduleTableCellFormatOverride)
  AEC_VERSION (AECScheduleTableCellFormatOverride, 1);
  FIELD_BS (is_override_fixed_cell_width, 75);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableSorting)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableSorting)
  AEC_VERSION (AECScheduleTableSorting, 1);
  FIELD_HANDLE (property_set_def, 5, 341);
  FIELD_BL (property_def_index, 92);
  FIELD_B (use_group_header, 71);
  if (_obj->use_group_header)
    {
      FIELD_T (group_header, 2);
    }
  FIELD_B (use_subtotal_header, 73);
  if (_obj->use_subtotal_header)
    {
      FIELD_T (subtotal_header, 3);
    }
  FIELD_BS (order, 70);
  if (_obj->version >= 40)
    {
      FIELD_RC (formula_column, 0);
    }
  if (aec_version >= 70)
    {
      FIELD_B (group, 0);
      FIELD_B (display_subtotals_for_group, 0);
      FIELD_BS (unknown_64, 0);
      FIELD_B (unknown_66, 0);
      FIELD_BD (unknown_68, 0);
      FIELD_BS (unknown_70, 0);
      AEC_OBJ (unknown_72);
      FIELD_B (unknown_73, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleHeaderNode)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableStyleHeaderNode)
  AEC_VERSION (AECScheduleTableStyleHeaderNode, 1);
  if (_obj->version >= 50)
    {
      AEC_OBJ (header_format_override);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleColumn)
  AEC_BASE (AECScheduleTableStyleHeaderNode);
  SUBCLASS (AecScheduleTableStyleColumn)
  AEC_VERSION (AECScheduleTableStyleColumn, 1);
  FIELD_HANDLE (schedule_data_format, 5, 340);
  FIELD_HANDLE (property_set_def, 5, 341);
  FIELD_BL (property_def_index, 92);
  FIELD_T (header, 1);
  FIELD_B (is_matrix, 70);
  FIELD_BS (max_columns, 71);
  FIELD_B (is_total, 73);
  FIELD_BS (type, 74);
  AEC_OBJ (format_override);
  FIELD_BS (example_value_type, 0);
  if (_obj->example_value_type == 3 || _obj->example_value_type == 19)
    {
      FIELD_BL (example_value_bl, 0);
    }
  if (_obj->example_value_type == 5)
    {
      FIELD_BD (example_value_bd, 0);
    }
  if (_obj->example_value_type == 8)
    {
      FIELD_T (example_value_t, 0);
    }
  if (_obj->example_value_type == 11)
    {
      FIELD_B (example_value_b, 0);
    }
  if (_obj->example_value_type == 0x200c)
    {
      FIELD_BL (example_value_num_items, 0);
      AEC_REPEAT (_obj->example_value_num_items, example_value_items, Dwg_AECScheduleTableStyleColumn_example_value_items, i1)
          FIELD_BS (example_value_items[i1].example_value_item_type, 0);
          if (_obj->example_value_items[i1].example_value_item_type == 3 || _obj->example_value_items[i1].example_value_item_type == 19)
            {
              FIELD_BL (example_value_items[i1].example_value_item_bl, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 5)
            {
              FIELD_BD (example_value_items[i1].example_value_item_bd, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 8)
            {
              FIELD_T (example_value_items[i1].example_value_item_t, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 11)
            {
              FIELD_B (example_value_items[i1].example_value_item_b, 0);
            }
          if (_obj->example_value_items[i1].example_value_item_type == 0x200c)
            {
              AEC_UNSUPPORTED (AECScheduleTableStyleColumn, "nested AECVariant array");
            }
      AEC_END_REPEAT (example_value_items)
    }
  if (_obj->version >= 40)
    {
      FIELD_RC (is_hidden, 0);
    }
  if (_obj->version >= 50)
    {
      AEC_TOBJ (unknown_98, AECPropertyDefFormula);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleHeaderTreeNode)
  AEC_BASE (AECScheduleTableStyleHeaderNode);
  SUBCLASS (AecScheduleTableStyleHeaderTreeNode)
  AEC_VERSION (AECScheduleTableStyleHeaderTreeNode, 1);
  FIELD_T (header, 1);
  AEC_SUB (child_nodes, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECScheduleTableStyleHeaderTree)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecScheduleTableStyleHeaderTree)
  AEC_VERSION (AECScheduleTableStyleHeaderTree, 1);
  AEC_SUB (schedule_table_style_header_tree_node_38, AECScheduleTableStyleHeaderTreeNode);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSectionSegment)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSectionSegment)
  AEC_VERSION (AECSectionSegment, 1);
  FIELD_BS (component_index, 70);
  if (_obj->version >= 40)
    {
      FIELD_2RD (start_vertex, 0);
      FIELD_2RD (end_vertex, 0);
    }
  else
    {
      FIELD_BL (unknown_20_24, 90);
      FIELD_BL (unknown_20_28, 91);
    }
  FIELD_BS (linework_type, 71);
  if (_obj->version >= 50)
    {
      FIELD_BL (maintained_disp_comp_ent_id, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSectionVertex)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSectionVertex)
  AEC_VERSION (AECSectionVertex, 1);
  FIELD_2RD (position, 10);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabCustomGeometry)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabCustomGeometry)
  AEC_VERSION (AECSlabCustomGeometry, 40);
  FIELD_BS (component_index, 70);
  FIELD_BS (operation, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabCustomGeometryBody)
  AEC_BASE (AECSlabCustomGeometry);
  SUBCLASS (AecSlabCustomGeometryBody)
  AEC_VERSION (AECSlabCustomGeometryBody, 1);
  AEC_OBJ (obj_48);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabInterference)
  AEC_VERSION (AECSlabInterference, 1);
  if (_obj->version >= 50)
    {
      AEC_OBJ (interference_object);
    }
  else
    {
      FIELD_HANDLE (interference_object_id, 4, 331);
    }
  FIELD_RC (operation_type, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabStyleComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabStyleComp)
  AEC_VERSION (AECSlabStyleComp, 1);
  FIELD_T (name, 2);
  if (_obj->version >= 50)
    {
      AEC_OBJ (position);
      FIELD_BS (index, 0);
      FIELD_HANDLE (material, 5, 0);
    }
  else
    {
      FIELD_BS (unused_bs, 0);
      FIELD_BD (thickness_offset, 0);
      FIELD_BD (thickness, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabStyleCompInstanceBasedValue)
  AEC_BASE (AECInstanceBasedValue);
  SUBCLASS (AecSlabStyleCompInstanceBasedValue)
  AEC_VERSION (AECSlabStyleCompInstanceBasedValue, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSlabStyleCompPos)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSlabStyleCompPos)
  AEC_VERSION (AECSlabStyleCompPos, 1);
  AEC_SUB (slab_style_comp_instance_based_value_38, AECSlabStyleCompInstanceBasedValue);
  AEC_SUB (slab_style_comp_instance_based_value_90, AECSlabStyleCompInstanceBasedValue);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceEdge)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceEdge)
  AEC_VERSION (AECSpaceEdge, 1);
  AEC_SUB (segment, AEC_OdGeCurve2d);
  FIELD_BS (flags, 90);
  FIELD_BD (width, 41);
  FIELD_BD (base_height, 40);
  FIELD_BD (lower_extension, 44);
  FIELD_BD (upper_extension, 43);
  FIELD_BD (justification, 42);
  FIELD_BL (index, 91);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceJoint)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceJoint)
  AEC_VERSION (AECSpaceJoint, 1);
  FIELD_2RD (location, 40);
  AEC_SUB (array_48, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceObject)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecSpaceObject)
  AEC_VERSION (AECSpaceObject, 1);
  FIELD_BS (bs70, 70);
  FIELD_BD (bd40, 40);
  FIELD_HANDLE (space, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceOverrideCalculationModifier)
  AEC_BASE (AECOverride);
  SUBCLASS (AecSpaceOverrideCalculationModifier)
  AEC_VERSION (AECSpaceOverrideCalculationModifier, 1);
  FIELD_BL (num_modifiers, 0);
  HANDLE_VECTOR (modifiers, num_modifiers, 5, 340);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSpaceSurface)
  AEC_BASE (AECGeSegment2d);
  SUBCLASS (AecSpaceSurface)
  AEC_VERSION (AECSpaceSurface, 1);
  FIELD_BD (height_override, 0);
  if (_obj->version >= 60)
    {
      AEC_SUB (surface_data, AECSpaceSurfaceData);
      FIELD_RC (is_override_height, 0);
    }
  else
    {
      AEC_SUB (openings, AECImpArray);
      FIELD_T (name, 0);
      FIELD_BL (surface_type, 0);
      FIELD_HANDLE (style, 5, 0);
      FIELD_BD (thickness, 0);
      FIELD_BD (unused_bd, 0);
      FIELD_RC (is_override_height, 0);
      FIELD_HANDLE (properties, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairBodyModifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairBodyModifier)
  AEC_VERSION (AECStairBodyModifier, 1);
  FIELD_BS (component, 0);
  FIELD_RC (operation, 0);
  AEC_OBJ (obj_40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCalculatorData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCalculatorData)
  AEC_VERSION (AECStairCalculatorData, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCalculatorLimits)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCalculatorLimits)
  AEC_VERSION (AECStairCalculatorLimits, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCompDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCompDef)
  AEC_VERSION (AECStairCompDef, 40);
  FIELD_BS (index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairComponent)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairComponent)
  AEC_VERSION (AECStairComponent, 1);
  AEC_OBJ (obj_38);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreator)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCreator)
  AEC_VERSION (AECStairCreator, 1);
  FIELD_BS (unknown_impl_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorCustom)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorCustom)
  AEC_VERSION (AECStairCreatorCustom, 1);
  AEC_SUB (array_impl_30, AECImpArray);
  AEC_OBJ (obj_impl_70);
  AEC_OBJ (obj_impl_78);
  AEC_OBJ (obj_impl_80);
  AEC_OBJ (obj_impl_88);
  AEC_OBJ (obj_impl_90);
  FIELD_B (unknown_impl_98, 0);
  FIELD_B (unknown_impl_99, 0);
  FIELD_B (unknown_impl_9a, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorMultiLanding)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorMultiLanding)
  AEC_VERSION (AECStairCreatorMultiLanding, 1);
  FIELD_BL (num_vertices, 0);
  AEC_REPEAT (_obj->num_vertices, vertices, Dwg_AECStairCreatorMultiLanding_vertices, i1)
      FIELD_2RD (vertices[i1].vertex, 10);
      FIELD_BS (vertices[i1].vertex_type, 70);
  AEC_END_REPEAT (vertices)
  FIELD_BD (base_width, 40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorSpiral)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorSpiral)
  AEC_VERSION (AECStairCreatorSpiral, 1);
  FIELD_2RD (unknown_impl_30, 0);
  FIELD_2RD (unknown_impl_40, 0);
  FIELD_BD (unknown_impl_28, 0);
  FIELD_BD (unknown_impl_50, 0);
  FIELD_B (unknown_impl_58, 0);
  FIELD_BS (unknown_impl_5c, 0);
  FIELD_BD (unknown_impl_60, 0);
  FIELD_BD (unknown_impl_68, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCreatorUShaped)
  AEC_BASE (AECStairCreator);
  SUBCLASS (AecStairCreatorUShaped)
  AEC_VERSION (AECStairCreatorUShaped, 1);
  FIELD_2RD (start_point, 11);
  FIELD_2RD (end_point, 12);
  FIELD_BL (num_turn_types, 0);
  FIELD_VECTOR (turn_types, BS, num_turn_types, 70);
  FIELD_BD (base_width, 40);
  FIELD_BD (unknown_impl_68, 41);
  FIELD_BS (is_clockwise, 71);
  FIELD_BS (alignment, 72);
  FIELD_BD (alignment_offset, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCustomComponent)
  AEC_BASE (AECStairComponent);
  SUBCLASS (AecStairCustomComponent)
  AEC_VERSION (AECStairCustomComponent, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairCustomTreadDef)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairCustomTreadDef)
  AEC_VERSION (AECStairCustomTreadDef, 1);
  AEC_OBJ (obj_38);
  FIELD_BS (is_landing, 0);
  FIELD_BD (baseline_offset, 0);
  FIELD_BD (rotation_angle, 0);
  FIELD_BD (left_offset, 0);
  FIELD_BD (right_offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairFlight)
  AEC_BASE (AECStairComponent);
  SUBCLASS (AecStairFlight)
  AEC_VERSION (AECStairFlight, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairFlightSpan)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairFlightSpan)
  AEC_VERSION (AECStairFlightSpan, 1);
  FIELD_BD (length, 0);
  FIELD_BS (start_component, 0);
  FIELD_BS (end_component, 0);
  FIELD_BL (num_vec_20_30, 0);
  FIELD_VECTOR (vec_20_30, BS, num_vec_20_30, 0);
  FIELD_BS (flags, 0);
  FIELD_BS (max_riser_count, 0);
  FIELD_BS (min_riser_count, 0);
  FIELD_BS (unknown_20_4e, 0);
  FIELD_BD (landing_extension, 0);
  FIELD_BD (tread, 0);
  FIELD_BS (riser_count, 0);
  FIELD_BD (start_extension, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStairInterference)
  AEC_VERSION (AECStairInterference, 1);
  AEC_OBJ (obj_impl_20);
  FIELD_BS (unknown_impl_b8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairStringerCompDef)
  AEC_BASE (AECStairCompDef);
  SUBCLASS (AecStairStringerCompDef)
  AEC_VERSION (AECStairStringerCompDef, 40);
  FIELD_T (name, 2);
  FIELD_BL (alignment_type, 90);
  FIELD_BD (offset, 40);
  FIELD_BD (width, 41);
  FIELD_BL (stringer_type, 91);
  FIELD_BD (flight_total, 42);
  FIELD_BD (flight_waist, 43);
  FIELD_BD (landing_total, 44);
  FIELD_BD (landing_waist, 45);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BS (cleanup_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStairTurn)
  AEC_BASE (AECStairComponent);
  SUBCLASS (AecStairTurn)
  AEC_VERSION (AECStairTurn, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStdSizeOpening)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecStdSizeOpening)
  AEC_VERSION (AECStdSizeOpening, 1);
  FIELD_BD (width, 40);
  FIELD_BD (height, 41);
  FIELD_BD (rise, 42);
  FIELD_BD (leaf, 43);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AEC_OdGeCurve3d)
  FIELD_RCd (type, 280);
  FIELD_3BD (unknown_10, 10);
  FIELD_3BD (unknown_28, 10);
  if (_obj->type == 4)
    {
      FIELD_3BD (unknown_40, 10);
      FIELD_BD (unknown_58, 40);
      FIELD_BD (unknown_60, 40);
      FIELD_BD (unknown_68, 40);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageArc)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageArc)
  AEC_VERSION (AECStorageArc, 1);
  AEC_SUB (_od_ge_curve3d_20, AEC_OdGeCurve3d);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageFace)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageFace)
  AEC_VERSION (AECStorageFace, 1);
  FIELD_BL (num_vertices, 0);
  AEC_3BD_VECTOR (vertices, num_vertices, 0);
  FIELD_BL (unknown_48, 92);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageHatch)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageHatch)
  AEC_VERSION (AECStorageHatch, 1);
  FIELD_BL (num_vec_20_80, 0);
  AEC_3BD_VECTOR (vec_20_80, num_vec_20_80, 0);
  FIELD_BL (num_vec_20_98, 0);
  AEC_3BD_VECTOR (vec_20_98, num_vec_20_98, 0);
  FIELD_BS (unknown_20_b0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStoragePline)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStoragePline)
  AEC_VERSION (AECStoragePline, 1);
  FIELD_BL (num_vec_20, 0);
  AEC_3BD_VECTOR (vec_20, num_vec_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStoragePoint)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStoragePoint)
  AEC_VERSION (AECStoragePoint, 1);
  FIELD_3BD (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECStorageShell)
  AEC_BASE (AECGraphicsStorage);
  SUBCLASS (AecStorageShell)
  AEC_VERSION (AECStorageShell, 1);
  FIELD_BL (num_vertices, 92);
  FIELD_BL (num_unknown_20_98, 94);
  AEC_REPEAT (_obj->num_vertices, vertices, Dwg_AECStorageShell_vertices, i1)
      FIELD_3BD (vertices[i1].unknown_20_80, 10);
  AEC_END_REPEAT (vertices)
  AEC_REPEAT (_obj->num_unknown_20_98, unknown_20_98s, Dwg_AECStorageShell_unknown_20_98s, i1)
      FIELD_BL (unknown_20_98s[i1].unknown_20_98, 95);
  AEC_END_REPEAT (unknown_20_98s)
  FIELD_BL (edge_flags, 93);
  if ((_obj->edge_flags & 522) != 0)
    {
      AEC_UNSUPPORTED (AECStorageShell, "edge visibility (RC), edge tags (BL), face tags (BL): counts are not in the stream");
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECSubObj)
  SUBCLASS (AECSubObj)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECUnitVar)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecUnitVar)
  AEC_VERSION (AECUnitVar, 1);
  FIELD_BD (value, 0);
  AEC_SUB (unit_type, AECUnitType);
  FIELD_BS (unknown_b0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECViewRelatedOverride)
  AEC_BASE (AECOverride);
  SUBCLASS (AecViewRelatedOverride)
  AEC_VERSION (AECViewRelatedOverride, 1);
  FIELD_HANDLE (dimgroup_override, 5, 0);
  FIELD_HANDLE (disp_rep, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallStyleOverride)
  AEC_VERSION (AECWallStyleOverride, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCleanupRadiusOverride)
  AEC_BASE (AECWallStyleOverride);
  SUBCLASS (AecWallCleanupRadiusOverride)
  AEC_VERSION (AECWallCleanupRadiusOverride, 1);
  FIELD_BS (bs72, 72);
  FIELD_BD (radius, 42);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCompOverride)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecImpWallCompOverride)
  AEC_VERSION (AECWallCompOverride, 1);
  FIELD_BS (component_index, 0);
  FIELD_BS (applied_to_faces, 0);
  FIELD_BS (unknown_40, 0);
  FIELD_B (unknown_42, 0);
  FIELD_B (unknown_43, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_48, 0);
  FIELD_2RD (unknown_50, 0);
  FIELD_BD (ref_angle, 0);
  FIELD_B (is_edit_at_start, 0);
  FIELD_B (is_edit_at_end, 0);
  FIELD_B (unknown_6a, 0);
  FIELD_B (unknown_6b, 0);
  FIELD_BL (unknown_6c, 0);
  FIELD_2RD (ref_point, 0);
  AEC_OBJ (obj_80);
  AEC_OBJ (obj_88);
  AEC_OBJ (obj_90);
  AEC_OBJ (obj_98);
  AEC_OBJ (obj_a0);
  FIELD_B (unknown_a8, 0);
  FIELD_B (unknown_a9, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCustomGeometry)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallCustomGeometry)
  AEC_VERSION (AECWallCustomGeometry, 40);
  FIELD_BS (component_index, 0);
  FIELD_BS (bs71, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCustomGeometryBody)
  AEC_BASE (AECWallCustomGeometry);
  SUBCLASS (AecWallCustomGeometryBody)
  AEC_VERSION (AECWallCustomGeometryBody, 40);
  AEC_OBJ (obj_40);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCustomGeometrySweep)
  AEC_BASE (AECWallCustomGeometry);
  SUBCLASS (AecWallCustomGeometrySweep)
  AEC_VERSION (AECWallCustomGeometrySweep, 1);
  FIELD_HANDLE (profile, 5, 0);
  FIELD_BS (use_profile_dimensions, 0);
  FIELD_BD (start_miter, 0);
  FIELD_BD (end_miter, 0);
  FIELD_BD (offset_within, 0);
  FIELD_BD (offset_vertical, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCutLine)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallCutLine)
  AEC_VERSION (AECWallCutLine, 1);
  FIELD_BS (side, 71);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallCutLineAnchor)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallCutLineAnchor)
  AEC_VERSION (AECWallCutLineAnchor, 1);
  FIELD_BD (horizontal_offset, 40);
  FIELD_BD (vertical_offset, 41);
  FIELD_BS (horizontal_relation, 70);
  FIELD_BS (vertical_relation, 71);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallElev)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallElev)
  AEC_VERSION (AECWallElev, 1);
  FIELD_BD (elevation_offset, 40);
  FIELD_BS (measure_from, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallInterference)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallInterference)
  AEC_VERSION (AECWallInterference, 1);
  if (_obj->version >= 50)
    {
      AEC_OBJ (interference_object);
    }
  else
    {
      FIELD_HANDLE (interference_object_id, 4, 331);
    }
  FIELD_BS (shrinkwrap_effect, 70);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallMergeInfo)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallMergeInfo)
  AEC_VERSION (AECWallMergeInfo, 1);
  FIELD_HANDLE (merger_object, 4, 330);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallModifier)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallModifier)
  AEC_VERSION (AECWallModifier, 40);
  FIELD_BS (component_index, 0);
  FIELD_HANDLE (h341, 5, 341);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BS (bs70, 70);
  FIELD_BS (bs71, 71);
  AEC_OBJ (obj_20_50);
  AEC_OBJ (obj_20_58);
  AEC_OBJ (obj_20_60);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleComp)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallStyleComp)
  AEC_VERSION (AECWallStyleComp, 1);
  FIELD_T (name, 2);
  FIELD_BS (priority, 71);
  AEC_OBJ (position);
  if (_obj->version >= 40)
    {
      FIELD_BS (index, 0);
      FIELD_HANDLE (material, 5, 0);
    }
  if (_obj->version >= 50)
    {
      FIELD_BS (function, 0);
      FIELD_RC (dimension_flags, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleCompPos)
  AEC_BASE (AECImpObj);
  SUBCLASS (AecWallStyleCompPos)
  AEC_VERSION (AECWallStyleCompPos, 1);
  AEC_SUB (wall_elev_38, AECWallElev);
  AEC_SUB (wall_elev_80, AECWallElev);
  AEC_SUB (instance_based_value_c8, AECInstanceBasedValue);
  AEC_SUB (instance_based_value_118, AECInstanceBasedValue);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStyleEndcapOverride)
  AEC_BASE (AECWallStyleOverride);
  SUBCLASS (AecWallStyleEndcapOverride)
  AEC_VERSION (AECWallStyleEndcapOverride, 1);
  FIELD_BS (bs72, 72);
  FIELD_HANDLE (endcap_style, 5, 341);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWallStylePriorityOverride)
  AEC_BASE (AECWallStyleOverride);
  SUBCLASS (AecWallStylePriorityOverride)
  AEC_VERSION (AECWallStylePriorityOverride, 1);
  if (_obj->version >= 50)
    {
      FIELD_BS (component_id, 0);
    }
  else
    {
      FIELD_T (component_name, 2);
    }
  FIELD_BS (position, 72);
  FIELD_BS (priority, 73);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECWindowMuntinsBlock)
  AEC_BASE (AECDispCompEnt);
  SUBCLASS (AecWindowMuntinsBlock)
  AEC_VERSION (AECWindowMuntinsBlock, 40);
  FIELD_T (t2, 2);
  FIELD_BD (bd40, 40);
  FIELD_BD (bd41, 41);
  FIELD_BD (bd42, 42);
  FIELD_B (b70, 70);
  FIELD_B (b71, 71);
  FIELD_BS (bs280, 280);
  FIELD_RCd (rc281, 281);
  FIELD_RCd (rc282, 282);
  FIELD_RCd (rc283, 283);
  FIELD_RCd (rc284, 284);
  FIELD_RCd (rc285, 285);
  FIELD_RCd (rc286, 286);
  FIELD_RCd (rc287, 287);
  FIELD_BD (unknown_108, 0);
  FIELD_BD (unknown_110, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECZoneInterferenceData)
  AEC_BASE (AECInterferenceEntityProfileData);
  SUBCLASS (AecZoneInterferenceData)
  AEC_VERSION (AECZoneInterferenceData, 1);
  FIELD_BS (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AecCvViewSection)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AecCivilBase)
  AEC_VERSION (AecCvViewSection, 1);
DWG_AEC_CLASS_END

/* The aecc plugin has the AEC classes, but not the AEC objects */
#ifndef AEC_NO_OBJECTS

// AecCivilBase
DWG_ENTITY (AECC_CONTOUR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbContour);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecCivilBase
DWG_OBJECT (AECC_CONTOURVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbViewContour);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_OBJECT (AECC_CONTOUR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbContourStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_OBJECT (AECC_GRADEVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCViewGrade);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_ENTITY (AECC_POINT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbPoint);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecCivilBase
DWG_OBJECT (AECC_POINTVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECCDbViewPoint);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDimGroup
DWG_OBJECT (AECMX_DB_DISP_REP_DIM_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMember
DWG_OBJECT (AECS_DISP_PROPS_MEMBER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMember);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberLogical
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_LOGICAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberLogical);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberPlan
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberPlanSketch
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_PLAN_SKETCH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberPlanSketch);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispPropsMemberProjected
DWG_OBJECT (AECS_DISP_PROPS_MEMBER_PROJECTED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispPropsMemberProjected);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMember
DWG_OBJECT (AECS_DISP_REP_MEMBER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMember);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberElevationDesign
DWG_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DESIGN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberElevationDesign);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberElevationDetail
DWG_OBJECT (AECS_DISP_REP_MEMBER_ELEVATION_DETAIL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberElevationDetail);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberLogical
DWG_OBJECT (AECS_DISP_REP_MEMBER_LOGICAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberLogical);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberModel
DWG_OBJECT (AECS_DISP_REP_MEMBER_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberModelDesign
DWG_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DESIGN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberModelDesign);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberModelDetail
DWG_OBJECT (AECS_DISP_REP_MEMBER_MODEL_DETAIL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberModelDetail);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlan
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlanDesign
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DESIGN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlanDesign);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlanDetail
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN_DETAIL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlanDetail);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberPlanSketch
DWG_OBJECT (AECS_DISP_REP_MEMBER_PLAN_SKETCH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlanSketch);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbDispRepMemberProjected
DWG_OBJECT (AECS_DISP_REP_MEMBER_PROJECTED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberProjected);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbMember
DWG_ENTITY (AECS_MEMBER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbMember);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecsDbMemberNodeShape
DWG_OBJECT (AECS_MEMBER_NODE_SHAPE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbMemberNodeShape);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbMemberStyle
DWG_OBJECT (AECS_MEMBER_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbMemberStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDb2dSectionStyle
DWG_OBJECT (AEC_2DSECTION_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDb2dSectionStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDb2dSection
DWG_ENTITY (AEC_2D_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDb2dSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbAreaGroupDef
DWG_OBJECT (AEC_AECDBAREAGROUPDEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaGroupDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaGroupStyle
DWG_OBJECT (AEC_AECDBAREAGROUPSTYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaGroupStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaModifier
DWG_OBJECT (AEC_AECDBAREAMODIFIER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaModifier);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaProposalNames
DWG_OBJECT (AEC_AECDBAREAPROPOSALNAMES)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaProposalNames);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAreaStyle
DWG_OBJECT (AEC_AECDBAREASTYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREA100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepArea100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREA50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepArea50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREAGROUP100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaGroup100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPAREAGROUP50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaGroup50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLinePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGELEVLINEPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLinePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLinePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPBDGSECTIONLINEPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLinePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCEILINGGRIDPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCOLUMNGRIDPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayoutXSection
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnitXSection
DWG_OBJECT (AEC_AECDBDISPREPCURTAINWALLUNITXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorXSection
DWG_OBJECT (AEC_AECDBDISPREPDOORXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemXSection
DWG_OBJECT (AEC_AECDBDISPREPMASSELEMXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMemberXSection
DWG_OBJECT (AEC_AECDBDISPREPMEMBERXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMemberXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPMVBLOCKREFPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPROOFSLABPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlabXSection
DWG_OBJECT (AEC_AECDBDISPREPROOFSLABXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofXSection
DWG_OBJECT (AEC_AECDBDISPREPROOFXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSLABPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSLABPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlabXSection
DWG_OBJECT (AEC_AECDBDISPREPSLABXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryXSection
DWG_OBJECT (AEC_AECDBDISPREPSPACEBOUNDARYXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpacePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPSPACEPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpacePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceXSection
DWG_OBJECT (AEC_AECDBDISPREPSPACEXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWALLPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWALLPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblyXSection
DWG_OBJECT (AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowXSection
DWG_OBJECT (AEC_AECDBDISPREPWINDOWXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPZONE100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepZonePlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECDBDISPREPZONE50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepZonePlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbZoneDef
DWG_OBJECT (AEC_AECDBZONEDEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbZoneDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbZoneStyle
DWG_OBJECT (AEC_AECDBZONESTYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbZoneStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_AECSDBDISPREPMEMBERPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbDispRepMemberPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchor
DWG_OBJECT (AEC_ANCHOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToRefFreeTrans
DWG_OBJECT (AEC_ANCHORTOREFFREETRANS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToRefFreeTrans);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToRefFreeTransOpening
DWG_OBJECT (AEC_ANCHORTOREFFREETRANSOPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToRefFreeTransOpening);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorBubToColumnGrid
DWG_OBJECT (AEC_ANCHOR_BUB_TO_COLGRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorBubToColumnGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToCurve
DWG_OBJECT (AEC_ANCHOR_ENT_TO_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToCurve);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToEnt
DWG_OBJECT (AEC_ANCHOR_ENT_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToGridAssembly
DWG_OBJECT (AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToGridAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToLayoutCell
DWG_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_CELL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToLayoutCell);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToLayoutNode
DWG_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_NODE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToLayoutNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToLayoutVolume
DWG_OBJECT (AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToLayoutVolume);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToSpaceBoundary
DWG_OBJECT (AEC_ANCHOR_ENT_TO_SPACEBOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToSpaceBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToStairLanding
DWG_OBJECT (AEC_ANCHOR_ENT_TO_STAIR_LANDING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToStairLanding);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorEntToWall
DWG_OBJECT (AEC_ANCHOR_ENT_TO_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorEntToWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorExtendedTagToEnt
DWG_OBJECT (AEC_ANCHOR_EXTENDED_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorExtendedTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorFreeRailingToStair
DWG_OBJECT (AEC_ANCHOR_FREE_RAILING_TO_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorFreeRailingToStair);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorLeadEntToNode
DWG_OBJECT (AEC_ANCHOR_LEAD_ENT_TO_NODE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorLeadEntToNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorMVBToUCS
DWG_OBJECT (AEC_ANCHOR_MVB_TO_UCS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorMVBToUCS);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorOpeningBaseToWall
DWG_OBJECT (AEC_ANCHOR_OPENINGBASE_TO_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorOpeningBaseToWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorPointToEnt
DWG_OBJECT (AEC_ANCHOR_POINT_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorPointToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorRailing
DWG_OBJECT (AEC_ANCHOR_RAILING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorRailing);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorRailingToStair
DWG_OBJECT (AEC_ANCHOR_RAILING_TO_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorRailingToStair);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorTagToEnt
DWG_OBJECT (AEC_ANCHOR_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToNRef
DWG_OBJECT (AEC_ANCHOR_TO_N_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToNRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorToRef
DWG_OBJECT (AEC_ANCHOR_TO_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorToRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbAnchorWinAssemblyToWall
DWG_OBJECT (AEC_ANCHOR_WINASSEMBLY_TO_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAnchorWinAssemblyToWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbArea
DWG_ENTITY (AEC_AREA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbArea);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbAreaGroup
DWG_ENTITY (AEC_AREAGROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbAreaGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBdgElevLine
DWG_ENTITY (AEC_BDG_ELEVLINE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBdgElevLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBdgSection
DWG_ENTITY (AEC_BDG_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBdgSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBdgSectionLine
DWG_ENTITY (AEC_BDG_SECTIONLINE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBdgSectionLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBlockRef
DWG_ENTITY (AEC_BLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBlockRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbBlockRefPath
DWG_OBJECT (AEC_BLOCK_REF_PATH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBlockRefPath);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbBlockRefPathDictRec
DWG_OBJECT (AEC_BLOCK_REF_PATH_DICT_REC)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbBlockRefPathDictRec);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbCamera
DWG_ENTITY (AEC_CAMERA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCamera);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCeilingGrid
DWG_ENTITY (AEC_CEILING_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCeilingGrid);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCellLayoutTool
DWG_ENTITY (AEC_CELL_LAYOUT_TOOL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCellLayoutTool);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbClassificationDef
DWG_OBJECT (AEC_CLASSIFICATION_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClassificationDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbClassificationSystemDef
DWG_OBJECT (AEC_CLASSIFICATION_SYSTEM_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClassificationSystemDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbCleanupGroupDef
DWG_OBJECT (AEC_CLEANUP_GROUP_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCleanupGroupDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbClipVol
DWG_ENTITY (AEC_CLIP_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClipVol);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbClipVolRes
DWG_ENTITY (AEC_CLIP_VOLUME_RESULT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbClipVolRes);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbColumnGrid
DWG_ENTITY (AEC_COLUMN_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbColumnGrid);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCurtainWallLayout
DWG_ENTITY (AEC_CURTAIN_WALL_LAYOUT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallLayout);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCurtainWallLayoutStyle
DWG_OBJECT (AEC_CURTAIN_WALL_LAYOUT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallLayoutStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbCurtainWallUnit
DWG_ENTITY (AEC_CURTAIN_WALL_UNIT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallUnit);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbCurtainWallUnitStyle
DWG_OBJECT (AEC_CURTAIN_WALL_UNIT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbCurtainWallUnitStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecCivilBase
DWG_OBJECT (AEC_CVSECTIONVIEW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AecCvViewSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDimGroupPlan
DWG_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroupPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroupPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DB_DISP_REP_DIM_GROUP_PLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDimGroupPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDcContent
DWG_OBJECT (AEC_DC_CONTENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDcContent);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDictRecord
DWG_OBJECT (AEC_DICT_RECORD)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDictRecord);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDimensionGroup
DWG_ENTITY (AEC_DIMENSION_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDimensionGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbDimensionGroupOverride
DWG_OBJECT (AEC_DIMGROUP_OVERRIDE_CONTAINER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDimensionGroupOverride);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDimensionStyle
DWG_OBJECT (AEC_DIM_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDimensionStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDisplayTheme
DWG_ENTITY (AEC_DISPLAYTHEME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDisplayTheme);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbDisplayThemeStyle
DWG_OBJECT (AEC_DISPLAYTHEME_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDisplayThemeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemPlanCommon
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLAN50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningPlanCommon
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningPlanCommonHatched
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlanCommonHatched);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningPlanReflected
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningPlanReflected);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningSillPlan
DWG_OBJECT (AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupXSection
DWG_OBJECT (AEC_DISPREPMASSGROUPXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingXSection
DWG_OBJECT (AEC_DISPREPRAILINGXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairXSection
DWG_OBJECT (AEC_DISPREPSTAIRXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallXSection
DWG_OBJECT (AEC_DISPREPWALLXSECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassElemPlanCommon
DWG_OBJECT (AEC_DISPROPSMASSELEMPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassElemPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassGroupPlanCommon
DWG_OBJECT (AEC_DISPROPSMASSGROUPPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassGroupPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningPlanCommon
DWG_OBJECT (AEC_DISPROPSOPENINGPLANCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningPlanCommonHatched
DWG_OBJECT (AEC_DISPROPSOPENINGPLANCOMMONHATCHED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningPlanCommonHatched);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningSillPlan
DWG_OBJECT (AEC_DISPROPSOPENINGSILLPLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsXSectionCmn
DWG_OBJECT (AEC_DISPROPSXSECTIONCOMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsXSectionCmn);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallXSection
DWG_OBJECT (AEC_DISPROPSXSECTIONWALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallXSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispProps
DWG_OBJECT (AEC_DISP_PROPS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispProps);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispProps2dSection
DWG_OBJECT (AEC_DISP_PROPS_2D_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispProps2dSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsArea
DWG_OBJECT (AEC_DISP_PROPS_AREA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsArea);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsAreaGroup
DWG_OBJECT (AEC_DISP_PROPS_AREAGROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsAreaGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsAreaDecomposed
DWG_OBJECT (AEC_DISP_PROPS_AREA_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsAreaDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsCamera
DWG_OBJECT (AEC_DISP_PROPS_CAMERA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsCamera);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsClipVol
DWG_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsClipVol);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsClipVolResSubDiv
DWG_OBJECT (AEC_DISP_PROPS_CLIP_VOLUME_RESULT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsClipVolResSubDiv);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDimGroup
DWG_OBJECT (AEC_DISP_PROPS_DIM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDimGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDisplayTheme
DWG_OBJECT (AEC_DISP_PROPS_DISPLAYTHEME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDisplayTheme);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoor
DWG_OBJECT (AEC_DISP_PROPS_DOOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorNominal
DWG_OBJECT (AEC_DISP_PROPS_DOOR_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorPlanGer
DWG_OBJECT (AEC_DISP_PROPS_DOOR_PLAN_GER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorPlanGer);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorThresholdPlan
DWG_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorThresholdPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsDoorThresholdSymbolPlan
DWG_OBJECT (AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsDoorThresholdSymbolPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsEditInPlaceProfile
DWG_OBJECT (AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsEditInPlaceProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsEnt
DWG_OBJECT (AEC_DISP_PROPS_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsEntRef
DWG_OBJECT (AEC_DISP_PROPS_ENT_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsEntRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsGridAssemblyModel
DWG_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsGridAssemblyModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsGridAssemblyPlan
DWG_OBJECT (AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsGridAssemblyPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsLayoutCurve
DWG_OBJECT (AEC_DISP_PROPS_LAYOUT_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsLayoutCurve);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsLayoutGrid2d
DWG_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID2D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsLayoutGrid2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsLayoutGrid3d
DWG_OBJECT (AEC_DISP_PROPS_LAYOUT_GRID3D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsLayoutGrid3d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMaskBlock
DWG_OBJECT (AEC_DISP_PROPS_MASKBLOCK)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMaskBlock);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassElem
DWG_OBJECT (AEC_DISP_PROPS_MASS_ELEM_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassElem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMassGroup
DWG_OBJECT (AEC_DISP_PROPS_MASS_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMassGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsMaterial
DWG_OBJECT (AEC_DISP_PROPS_MATERIAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsMaterial);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpening
DWG_OBJECT (AEC_DISP_PROPS_OPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpening);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsOpeningBase
DWG_OBJECT (AEC_DISP_PROPS_OPENINGBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsOpeningBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsPolygonModel
DWG_OBJECT (AEC_DISP_PROPS_POLYGON_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsPolygonModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsPolygonTrueColour
DWG_OBJECT (AEC_DISP_PROPS_POLYGON_TRUECOLOUR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsPolygonTrueColour);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsProfileBased
DWG_OBJECT (AEC_DISP_PROPS_PROFILEBASED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsProfileBased);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRailingModel
DWG_OBJECT (AEC_DISP_PROPS_RAILING_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRailingPlan
DWG_OBJECT (AEC_DISP_PROPS_RAILING_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRoof
DWG_OBJECT (AEC_DISP_PROPS_ROOF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRoof);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRoofSlab
DWG_OBJECT (AEC_DISP_PROPS_ROOFSLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRoofSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRoofSlabPlan
DWG_OBJECT (AEC_DISP_PROPS_ROOFSLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRoofSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsScheduleTable
DWG_OBJECT (AEC_DISP_PROPS_SCHEDULE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSlab
DWG_OBJECT (AEC_DISP_PROPS_SLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSlabPlan
DWG_OBJECT (AEC_DISP_PROPS_SLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSlice
DWG_OBJECT (AEC_DISP_PROPS_SLICE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSlice);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpaceBoundary
DWG_OBJECT (AEC_DISP_PROPS_SPACE_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpaceBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpaceDecomposed
DWG_OBJECT (AEC_DISP_PROPS_SPACE_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpaceDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpaceModel
DWG_OBJECT (AEC_DISP_PROPS_SPACE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpaceModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsSpacePlan
DWG_OBJECT (AEC_DISP_PROPS_SPACE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsSpacePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairModel
DWG_OBJECT (AEC_DISP_PROPS_STAIR_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairPlan
DWG_OBJECT (AEC_DISP_PROPS_STAIR_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairPlanOverlapping
DWG_OBJECT (AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlanOverlapping);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWall
DWG_OBJECT (AEC_DISP_PROPS_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallGraph
DWG_OBJECT (AEC_DISP_PROPS_WALL_GRAPH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallGraph);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallModel
DWG_OBJECT (AEC_DISP_PROPS_WALL_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallPlan
DWG_OBJECT (AEC_DISP_PROPS_WALL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWallSchem
DWG_OBJECT (AEC_DISP_PROPS_WALL_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWallSchem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindow
DWG_OBJECT (AEC_DISP_PROPS_WINDOW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindow);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindowAssemblySillPlan
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowAssemblySillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindowNominal
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsWindowSillPlan
DWG_OBJECT (AEC_DISP_PROPS_WINDOW_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsWindowSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsZone
DWG_OBJECT (AEC_DISP_PROPS_ZONE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsZone);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRep
DWG_OBJECT (AEC_DISP_REP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRep);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRep2dSection
DWG_OBJECT (AEC_DISP_REP_2D_SECTION)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRep2dSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchor
DWG_OBJECT (AEC_DISP_REP_ANCHOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorBubToGrid
DWG_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorBubToGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorBubToGridMdl
DWG_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorBubToGridMdl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorBubToGridRcp
DWG_OBJECT (AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorBubToGridRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorEntToNode
DWG_OBJECT (AEC_DISP_REP_ANCHOR_ENT_TO_NODE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorEntToNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorExtendedTagToEnt
DWG_OBJECT (AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorExtendedTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAnchorTagToEnt
DWG_OBJECT (AEC_DISP_REP_ANCHOR_TAG_TO_ENT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAnchorTagToEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepArea
DWG_OBJECT (AEC_DISP_REP_AREA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepArea);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAreaGroup
DWG_OBJECT (AEC_DISP_REP_AREAGROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepAreaDecomposed
DWG_OBJECT (AEC_DISP_REP_AREA_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepAreaDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgElevLineModel
DWG_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLineModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgElevLinePlan
DWG_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLinePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgElevLineRcp
DWG_OBJECT (AEC_DISP_REP_BDG_ELEVLINE_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgElevLineRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionLineModel
DWG_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLineModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionLinePlan
DWG_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLinePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionLineRcp
DWG_OBJECT (AEC_DISP_REP_BDG_SECTIONLINE_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionLineRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionModel
DWG_OBJECT (AEC_DISP_REP_BDG_SECTION_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepBdgSectionSubDiv
DWG_OBJECT (AEC_DISP_REP_BDG_SECTION_SUBDIV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepBdgSectionSubDiv);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCamera
DWG_OBJECT (AEC_DISP_REP_CAMERA)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCamera);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCeilingGrid
DWG_OBJECT (AEC_DISP_REP_CEILING_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCeilingGridModel
DWG_OBJECT (AEC_DISP_REP_CEILING_GRID_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCeilingGridRcp
DWG_OBJECT (AEC_DISP_REP_CEILING_GRID_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCeilingGridRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVol
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVol);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolModel
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolPlan
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolResult
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolResult);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepClipVolResSubDiv
DWG_OBJECT (AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepClipVolResSubDiv);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepColumnGrid
DWG_OBJECT (AEC_DISP_REP_COLUMN_GRID)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepColumnGridModel
DWG_OBJECT (AEC_DISP_REP_COLUMN_GRID_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepColumnGridRcp
DWG_OBJECT (AEC_DISP_REP_COLUMN_GRID_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepColumnGridRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepConfig
DWG_OBJECT (AEC_DISP_REP_CONFIG)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepConfig);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayout
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayout);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayoutModel
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallLayoutPlan
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallLayoutPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnit
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnit);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnitModel
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepCurtainWallUnitPlan
DWG_OBJECT (AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepCurtainWallUnitPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDisplayTheme
DWG_OBJECT (AEC_DISP_REP_DISPLAYTHEME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDisplayTheme);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoor
DWG_OBJECT (AEC_DISP_REP_DOOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorElev
DWG_OBJECT (AEC_DISP_REP_DOOR_ELEV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorElev);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorModel
DWG_OBJECT (AEC_DISP_REP_DOOR_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorNominal
DWG_OBJECT (AEC_DISP_REP_DOOR_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorPlan
DWG_OBJECT (AEC_DISP_REP_DOOR_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_DOOR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorPlanHekto
DWG_OBJECT (AEC_DISP_REP_DOOR_PLAN_HEKTO)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorPlanHekto);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorRcp
DWG_OBJECT (AEC_DISP_REP_DOOR_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorThresholdPlan
DWG_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorThresholdPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepDoorThresholdSymbolPlan
DWG_OBJECT (AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepDoorThresholdSymbolPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepEditInPlaceProfile
DWG_OBJECT (AEC_DISP_REP_EDITINPLACEPROFILE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepEditInPlaceProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepEntRef
DWG_OBJECT (AEC_DISP_REP_ENT_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepEntRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepGridAssembly
DWG_OBJECT (AEC_DISP_REP_GRID_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepGridAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepLayoutCurve
DWG_OBJECT (AEC_DISP_REP_LAYOUT_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepLayoutCurve);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepLayoutGrid2d
DWG_OBJECT (AEC_DISP_REP_LAYOUT_GRID2D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepLayoutGrid2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepLayoutGrid3d
DWG_OBJECT (AEC_DISP_REP_LAYOUT_GRID3D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepLayoutGrid3d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMaskBlockRef
DWG_OBJECT (AEC_DISP_REP_MASKBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMaskBlockRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMaskBlockRefRcp
DWG_OBJECT (AEC_DISP_REP_MASKBLOCK_REF_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMaskBlockRefRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElem
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemModel
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemRcp
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassElemSchem
DWG_OBJECT (AEC_DISP_REP_MASS_ELEM_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassElemSchem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroup
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupModel
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupPlan
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMassGroupPlanRcp
DWG_OBJECT (AEC_DISP_REP_MASS_GROUP_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMassGroupPlanRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMaterial
DWG_OBJECT (AEC_DISP_REP_MATERIAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMaterial);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMvBlockRef
DWG_OBJECT (AEC_DISP_REP_MVBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMvBlockRefModel
DWG_OBJECT (AEC_DISP_REP_MVBLOCK_REF_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepMvBlockRefRcp
DWG_OBJECT (AEC_DISP_REP_MVBLOCK_REF_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepMvBlockRefRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpening
DWG_OBJECT (AEC_DISP_REP_OPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpening);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningBase
DWG_OBJECT (AEC_DISP_REP_OPENINGBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepOpeningModel
DWG_OBJECT (AEC_DISP_REP_OPENING_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepOpeningModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepPolygon
DWG_OBJECT (AEC_DISP_REP_POLYGON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepPolygon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepPolygonModel
DWG_OBJECT (AEC_DISP_REP_POLYGON_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepPolygonModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepPolygonTrueColour
DWG_OBJECT (AEC_DISP_REP_POLYGON_TRUECOLOUR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepPolygonTrueColour);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepProfileBased
DWG_OBJECT (AEC_DISP_REP_PROFILEBASED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepProfileBased);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailing
DWG_OBJECT (AEC_DISP_REP_RAILING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailing);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingModel
DWG_OBJECT (AEC_DISP_REP_RAILING_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingPlan
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRailingPlanCommon
DWG_OBJECT (AEC_DISP_REP_RAILING_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRailingPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoof
DWG_OBJECT (AEC_DISP_REP_ROOF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoof);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlab
DWG_OBJECT (AEC_DISP_REP_ROOFSLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlabModel
DWG_OBJECT (AEC_DISP_REP_ROOFSLAB_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofSlabPlan
DWG_OBJECT (AEC_DISP_REP_ROOFSLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofModel
DWG_OBJECT (AEC_DISP_REP_ROOF_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofPlan
DWG_OBJECT (AEC_DISP_REP_ROOF_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepRoofPlanRcp
DWG_OBJECT (AEC_DISP_REP_ROOF_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepRoofPlanRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepScheduleTable
DWG_OBJECT (AEC_DISP_REP_SCHEDULE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSet
DWG_OBJECT (AEC_DISP_REP_SET)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlab
DWG_OBJECT (AEC_DISP_REP_SLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlab);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlabModel
DWG_OBJECT (AEC_DISP_REP_SLAB_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlabPlan
DWG_OBJECT (AEC_DISP_REP_SLAB_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlabPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSlice
DWG_OBJECT (AEC_DISP_REP_SLICE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSlice);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpace
DWG_OBJECT (AEC_DISP_REP_SPACE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpace);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundary
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryDgrm
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryDgrm);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryModel
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundaryPlan
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundaryPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceBoundarySketch
DWG_OBJECT (AEC_DISP_REP_SPACE_BOUNDARY_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceBoundarySketch);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceDecomposed
DWG_OBJECT (AEC_DISP_REP_SPACE_DECOMPOSED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceDecomposed);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceModel
DWG_OBJECT (AEC_DISP_REP_SPACE_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpacePlan
DWG_OBJECT (AEC_DISP_REP_SPACE_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpacePlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceRcp
DWG_OBJECT (AEC_DISP_REP_SPACE_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepSpaceVolume
DWG_OBJECT (AEC_DISP_REP_SPACE_VOLUME)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepSpaceVolume);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStair
DWG_OBJECT (AEC_DISP_REP_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStair);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairModel
DWG_OBJECT (AEC_DISP_REP_STAIR_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairPlan
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairPlanCommon
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairPlanOverlapping
DWG_OBJECT (AEC_DISP_REP_STAIR_PLAN_OVERLAPPING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairPlanOverlapping);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepStairRcp
DWG_OBJECT (AEC_DISP_REP_STAIR_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepStairRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWall
DWG_OBJECT (AEC_DISP_REP_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWall);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallGraph
DWG_OBJECT (AEC_DISP_REP_WALL_GRAPH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallGraph);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallModel
DWG_OBJECT (AEC_DISP_REP_WALL_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallPlan
DWG_OBJECT (AEC_DISP_REP_WALL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallRcp
DWG_OBJECT (AEC_DISP_REP_WALL_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWallSchem
DWG_OBJECT (AEC_DISP_REP_WALL_SCHEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWallSchem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindow
DWG_OBJECT (AEC_DISP_REP_WINDOW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindow);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblySillPlan
DWG_OBJECT (AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblySillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssembly
DWG_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblyModel
DWG_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowAssemblyPlan
DWG_OBJECT (AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowAssemblyPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowElev
DWG_OBJECT (AEC_DISP_REP_WINDOW_ELEV)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowElev);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowModel
DWG_OBJECT (AEC_DISP_REP_WINDOW_MODEL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowModel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowNominal
DWG_OBJECT (AEC_DISP_REP_WINDOW_NOMINAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowNominal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowPlan
DWG_OBJECT (AEC_DISP_REP_WINDOW_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_WINDOW_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_REP_WINDOW_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowRcp
DWG_OBJECT (AEC_DISP_REP_WINDOW_RCP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowRcp);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepWindowSillPlan
DWG_OBJECT (AEC_DISP_REP_WINDOW_SILL_PLAN)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepWindowSillPlan);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispRepZone
DWG_OBJECT (AEC_DISP_REP_ZONE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispRepZone);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsRailingPlanCommon
DWG_OBJECT (AEC_DISP_ROPS_RAILING_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsRailingPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_100)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlan100);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// None
DWG_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_50)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlan50);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDispPropsStairPlanCommon
DWG_OBJECT (AEC_DISP_ROPS_STAIR_PLAN_COMMON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDispPropsStairPlanCommon);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbDoor
DWG_ENTITY (AEC_DOOR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDoor);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbDoorStyle
DWG_OBJECT (AEC_DOOR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbDoorStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbEndcapStyle
DWG_OBJECT (AEC_ENDCAP_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbEndcapStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbEntity
DWG_ENTITY (AEC_ENTITY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbEntRef
DWG_ENTITY (AEC_ENT_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbEntRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbOpeningEndcapStyle
DWG_OBJECT (AEC_FRAME_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpeningEndcapStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbGeo
DWG_ENTITY (AEC_GEO)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbGeo);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbGridAssembly
DWG_ENTITY (AEC_GRID_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbGridAssembly);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbGridAssemblyStyle
DWG_OBJECT (AEC_GRID_ASSEMBLY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbGridAssemblyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbLayerKeyStyle
DWG_OBJECT (AEC_LAYERKEY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayerKeyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbLayoutCurve
DWG_ENTITY (AEC_LAYOUT_CURVE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutCurve);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbLayoutGrid2d
DWG_ENTITY (AEC_LAYOUT_GRID2D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutGrid2d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbLayoutGrid3d
DWG_ENTITY (AEC_LAYOUT_GRID3D)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutGrid3d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbLayoutTool
DWG_ENTITY (AEC_LAYOUT_TOOL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbLayoutTool);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbListDefinition
DWG_OBJECT (AEC_LIST_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbListDefinition);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbListItem
DWG_OBJECT (AEC_LIST_ITEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbListItem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMaskBlockDef
DWG_OBJECT (AEC_MASKBLOCK_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMaskBlockDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMaskBlockRef
DWG_ENTITY (AEC_MASKBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMaskBlockRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbMassElem
DWG_ENTITY (AEC_MASS_ELEM)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMassElem);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbMassElemStyle
DWG_OBJECT (AEC_MASS_ELEM_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMassElemStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMassGroup
DWG_ENTITY (AEC_MASS_GROUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMassGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbMaterialDef
DWG_OBJECT (AEC_MATERIAL_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMaterialDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMvBlockDef
DWG_OBJECT (AEC_MVBLOCK_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMvBlockDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbMvBlockRef
DWG_ENTITY (AEC_MVBLOCK_REF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbMvBlockRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbObject
DWG_OBJECT (AEC_OBJECT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbObjectGeometryVersionContainer
DWG_OBJECT (AEC_OBJECT_GEOMETRY_VERSION_CONTAINER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbObjectGeometryVersionContainer);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbOpenFiller
DWG_ENTITY (AEC_OPENFILLER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpenFiller);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbOpening
DWG_ENTITY (AEC_OPENING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpening);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbOpeningBase
DWG_ENTITY (AEC_OPENINGBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbOpeningBase);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbPoint
DWG_ENTITY (AEC_POINT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPoint);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbPolygon
DWG_ENTITY (AEC_POLYGON)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPolygon);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbPolygonStyle
DWG_OBJECT (AEC_POLYGON_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPolygonStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbProfileDef
DWG_OBJECT (AEC_PROFILE_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbProfileDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbPropertySetDef
DWG_OBJECT (AEC_PROPERTY_SET_DEF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPropertySetDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbPropSetOverrideContainer
DWG_OBJECT (AEC_PROP_SET_OVERRIDE_CONTAINER)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbPropSetOverrideContainer);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRailing
DWG_ENTITY (AEC_RAILING)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRailing);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbRailingStyle
DWG_OBJECT (AEC_RAILING_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRailingStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRefDoc
DWG_OBJECT (AEC_REF_DOC)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRefDoc);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRoof
DWG_ENTITY (AEC_ROOF)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoof);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbRoofSlab
DWG_ENTITY (AEC_ROOFSLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoofSlab);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbRoofSlabEdgeStyle
DWG_OBJECT (AEC_ROOFSLABEDGE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoofSlabEdgeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbRoofSlabStyle
DWG_OBJECT (AEC_ROOFSLAB_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbRoofSlabStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbScheduleDataFormat
DWG_OBJECT (AEC_SCHEDULE_DATA_FORMAT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbScheduleDataFormat);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbScheduleTable
DWG_ENTITY (AEC_SCHEDULE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbScheduleTableStyle
DWG_OBJECT (AEC_SCHEDULE_TABLE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbScheduleTableStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbSlab
DWG_ENTITY (AEC_SLAB)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlab);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSlabBase
DWG_ENTITY (AEC_SLABBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlabBase);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSlabEdgeStyle
DWG_OBJECT (AEC_SLABEDGE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlabEdgeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbSlabStyle
DWG_OBJECT (AEC_SLAB_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlabStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbSlice
DWG_ENTITY (AEC_SLICE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSlice);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSpace
DWG_ENTITY (AEC_SPACE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSpace);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSpaceBoundary
DWG_ENTITY (AEC_SPACE_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSpaceBoundary);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbSpaceStyle
DWG_OBJECT (AEC_SPACE_STYLES)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbSpaceStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStair
DWG_ENTITY (AEC_STAIR)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStair);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbStairStyle
DWG_OBJECT (AEC_STAIR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderStyle
DWG_OBJECT (AEC_STAIR_WINDER_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderType
DWG_OBJECT (AEC_STAIR_WINDER_TYPE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderType);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderTypeBalanced
DWG_OBJECT (AEC_STAIR_WINDER_TYPE_BALANCED)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderTypeBalanced);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderTypeManual
DWG_OBJECT (AEC_STAIR_WINDER_TYPE_MANUAL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderTypeManual);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStairWinderTypeSinglePoint
DWG_OBJECT (AEC_STAIR_WINDER_TYPE_SINGLE_POINT)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStairWinderTypeSinglePoint);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbStdSizeOpeningList
DWG_OBJECT (AEC_STDSIZE_OPENINGS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbStdSizeOpeningList);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbTextNote
DWG_OBJECT (AEC_TEXT_NOTE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbTextNote);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVars
DWG_OBJECT (AEC_VARS)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVars);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVarsArchBase
DWG_OBJECT (AEC_VARS_ARCHBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVarsArchBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVarsDwgSetup
DWG_OBJECT (AEC_VARS_DWG_SETUP)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVarsDwgSetup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVarsMunich
DWG_OBJECT (AEC_VARS_MUNICH)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVarsMunich);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecsDbVarsStructureBase
DWG_OBJECT (AEC_VARS_STRUCTUREBASE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECSDbVarsStructureBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbVolumeLayoutTool
DWG_ENTITY (AEC_VOLUME_LAYOUT_TOOL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbVolumeLayoutTool);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWall
DWG_ENTITY (AEC_WALL)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWall);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWallModStyle
DWG_OBJECT (AEC_WALLMOD_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWallModStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbWallStyle
DWG_OBJECT (AEC_WALL_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWallStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbWindow
DWG_ENTITY (AEC_WINDOW)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindow);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWindowAssembly
DWG_ENTITY (AEC_WINDOW_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindowAssembly);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AecDbWindowAssemblyStyle
DWG_OBJECT (AEC_WINDOW_ASSEMBLY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindowAssemblyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbWindowStyle
DWG_OBJECT (AEC_WINDOW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbWindowStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AecDbZone
DWG_ENTITY (AEC_ZONE)
  HANDLE_UNKNOWN_BITS;
  AEC_TOP (AECDbZone);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

#endif /* AEC_NO_OBJECTS */
