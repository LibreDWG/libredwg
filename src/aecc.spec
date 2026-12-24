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
 * aecc.spec: the specification of the AECC classes, Civil 3D.
 * At first every C++ class level, as method per action, then the objects
 * and entities.
 * Included by aecc.c, which has the macros. The structs are in dwg-aecc.h.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 */

DWG_AEC_CLASS (AECCAlignmentCurveGeometry)
  SUBCLASS (AECCAlignmentCurveGeometry)
  FIELD_HANDLE (parent_alignment, 4, 0);
  FIELD_B (unknown_20, 0);
  FIELD_BL (segment_id1, 0);
  FIELD_BL (spiral_sub_type1, 0);
  FIELD_BL (segment_id2, 0);
  FIELD_BL (spiral_sub_type2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveStationData)
  SUBCLASS (AECCAlignmentCurveStationData)
  FIELD_BL (generic_type, 0);
  FIELD_HANDLE (unknown_28, 4, 0);
  FIELD_BL (sub_type, 0);
  FIELD_T (unknown_38, 0);
  FIELD_BD (station_offset, 0);
  FIELD_BD (param, 0);
  AEC_SUB (curve_geometry, AECCAlignmentCurveGeometry);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSEParameter)
  SUBCLASS (AECCAlignmentSEParameter)
  AEC_SUB (station_data, AECCAlignmentCurveStationData);
  FIELD_BD (curve_smoothing, 0);
  FIELD_BD (parameter_value, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCantCriticalStation)
  SUBCLASS (AECCAlignmentCantCriticalStation)
  AEC_SUB (station_data, AECCAlignmentCurveStationData);
  AEC_SUB (parameter, AECCAlignmentSEParameter);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCrossSlope)
  SUBCLASS (AECCAlignmentCrossSlope)
  FIELD_BL (direction_type, 0);
  FIELD_BL (transition_region_type, 0);
  FIELD_BL (lane_shoulder_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurve)
  SUBCLASS (AECCAlignmentCurve)
  AEC_SUB (segment_id, AECCAlignmentCurveGeometry);
  FIELD_T (unknown_20, 0);
  FIELD_BD (unknown_28, 0);
  FIELD_B (unknown_30, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCExpressionData)
  if (aecc_version >= 582)
    {
      FIELD_BL (num_property_ids, 0);
      FIELD_VECTOR (property_ids, BL, num_property_ids, 0);
    }
  FIELD_T (unknown_18, 0);
  FIELD_BL (num_tokens, 0);
  AEC_REPEAT (_obj->num_tokens, tokens, Dwg_AECCExpressionData_tokens, i1)
      FIELD_RL (tokens[i1].token, 0);
  AEC_END_REPEAT (tokens)
  FIELD_BD (unknown_28, 0);
  FIELD_BL (unknown_30, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSECriteriaProps)
  SUBCLASS (AECCAlignmentSECriteriaProps)
  FIELD_T (unknown_18, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_T (cant_pivot_method, 0);
  FIELD_T (unknown_38, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_48, 0);
  if (aecc_version >= 929)
    {
      FIELD_BL (unknown_4c, 0);
      FIELD_BL (unknown_50, 0);
      FIELD_BL (unknown_54, 0);
      FIELD_BL (unknown_58, 0);
      if (aecc_version >= 1032)
        {
          FIELD_BL (pivot_method, 0);
          AEC_SUB (variant_expression1, AECCExpressionData);
          AEC_SUB (variant_expression2, AECCExpressionData);
        }
      FIELD_BL (unknown_5c, 0);
      FIELD_BL (unknown_60, 0);
    }
  FIELD_BD (normal_lane_width, 0);
  FIELD_BD (normal_shoulder_width, 0);
  FIELD_BD (unknown_78, 0);
  FIELD_BD (normal_lane_slope, 0);
  FIELD_BD (normal_shoulder_slope, 0);
  FIELD_BD (unknown_90, 0);
  if (aecc_version >= 929)
    {
      FIELD_BD (unknown_98, 0);
    }
  FIELD_BD (unknown_a0, 0);
  FIELD_BD (unknown_a8, 0);
  if (aecc_version >= 1032)
    {
      FIELD_BD (unknown_f0, 0);
    }
  FIELD_BL (unknown_b0, 0);
  if (aecc_version >= 1032)
    {
      FIELD_BD (unknown_f8, 0);
    }
  FIELD_BL (unknown_b4, 0);
  FIELD_BL (unknown_b8, 0);
  if (aecc_version >= 929)
    {
      FIELD_BL (unknown_bc, 0);
    }
  FIELD_BL (unknown_c0, 0);
  FIELD_BD (unknown_c8, 0);
  if (aecc_version >= 929)
    {
      FIELD_BL (unknown_d0, 0);
    }
  FIELD_BL (unknown_d4, 0);
  FIELD_BD (unknown_d8, 0);
  FIELD_BL (unknown_e0, 0);
  FIELD_BL (unknown_e4, 0);
  FIELD_B (unknown_ec, 0);
  FIELD_B (unknown_ed, 0);
  if (aecc_version >= 929)
    {
      FIELD_B (unknown_ee, 0);
      FIELD_B (unknown_ef, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveDetails_UnknownSECriteriaData)
  FIELD_BL (unknown_0, 0);
  FIELD_T (unknown_8, 0);
  FIELD_BL (unknown_10, 0);
  FIELD_BD (unknown_18, 0);
  FIELD_BL (unknown_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveDetails_SuperelevationCriteriaInfo)
  FIELD_BL (unknown_0, 0);
  FIELD_BL (unknown_4, 0);
  FIELD_BL (unknown_8, 0);
  FIELD_BL (unknown_c, 0);
  FIELD_BL (unknown_10, 0);
  FIELD_BL (unknown_14, 0);
  if (aecc_version >= 1032)
    {
      FIELD_BL (unknown_30, 0);
      AEC_SUB (unknown_38, AECCAlignmentCurveDetails_UnknownSECriteriaData);
      AEC_SUB (unknown_60, AECCAlignmentCurveDetails_UnknownSECriteriaData);
    }
  FIELD_BL (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
  FIELD_BD (unknown_20, 0);
  FIELD_BD (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveDetails)
  SUBCLASS (AECCAlignmentCurveDetails)
  FIELD_B (has_criteria_props, 0);
  if (_obj->has_criteria_props)
    {
      AEC_SUB (criteria_props, AECCAlignmentSECriteriaProps);
    }
  if (aecc_version >= 929)
    {
      FIELD_B (has_criteria_info, 0);
      if (_obj->has_criteria_info)
        {
          AEC_SUB (criteria_info, AECCAlignmentCurveDetails_SuperelevationCriteriaInfo);
        }
    }
  FIELD_B (unknown_b1, 0);
  FIELD_B (unknown_b2, 0);
  FIELD_B (unknown_b3, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_BD (unknown_c0, 0);
  FIELD_B (unknown_c8, 0);
  FIELD_B (unknown_c9, 0);
  if (aecc_version >= 1032)
    {
      FIELD_B (unknown_ca, 0);
      if (_obj->unknown_ca)
        {
          FIELD_BD (unknown_d8, 0);
          FIELD_BD (unknown_e0, 0);
          FIELD_BD (unknown_e8, 0);
        }
    }
  FIELD_BD (unknown_d0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSEData)
  SUBCLASS (AECCAlignmentSEData)
  AEC_SUB (cross_slope, AECCAlignmentCrossSlope);
  AEC_SUB (parameter, AECCAlignmentSEParameter);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSECriticalStation)
  SUBCLASS (AECCAlignmentSECriticalStation)
  AEC_SUB (station_data, AECCAlignmentCurveStationData);
  FIELD_BL (num_se_data, 0);
  AEC_REPEAT (_obj->num_se_data, se_data, Dwg_AECCAlignmentSECriticalStation_se_data, i1)
      AEC_SUB (se_data[i1].item, AECCAlignmentSEData);
  AEC_END_REPEAT (se_data)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveData)
  SUBCLASS (AECCAlignmentCurveData)
  AEC_SUB (entity_subtype, AECCAlignmentCurveGeometry);
  AEC_SUB (unknown_20, AECCAlignmentCurveGeometry);
  AEC_SUB (curve_details, AECCAlignmentCurveDetails);
  FIELD_BL (num_se_critical_stations, 0);
  AEC_REPEAT (_obj->num_se_critical_stations, se_critical_stations, Dwg_AECCAlignmentCurveData_se_critical_stations, i1)
      AEC_SUB (se_critical_stations[i1].item, AECCAlignmentSECriticalStation);
  AEC_END_REPEAT (se_critical_stations)
  FIELD_BL (num_station_data, 0);
  AEC_REPEAT (_obj->num_station_data, station_data, Dwg_AECCAlignmentCurveData_station_data, i1)
      AEC_SUB (station_data[i1].item, AECCAlignmentCurveStationData);
  AEC_END_REPEAT (station_data)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveData_Cant)
  AEC_SUB (entity_subtype, AECCAlignmentCurveGeometry);
  AEC_SUB (unknown_20, AECCAlignmentCurveGeometry);
  AEC_SUB (curve_details, AECCAlignmentCurveDetails);
  FIELD_BL (num_cant_critical_stations, 0);
  AEC_REPEAT (_obj->num_cant_critical_stations, cant_critical_stations, Dwg_AECCAlignmentCurveData_Cant_cant_critical_stations, i1)
      AEC_SUB (cant_critical_stations[i1].item, AECCAlignmentCantCriticalStation);
  AEC_END_REPEAT (cant_critical_stations)
  FIELD_BL (num_station_data, 0);
  AEC_REPEAT (_obj->num_station_data, station_data, Dwg_AECCAlignmentCurveData_Cant_station_data, i1)
      AEC_SUB (station_data[i1].item, AECCAlignmentCurveStationData);
  AEC_END_REPEAT (station_data)
  FIELD_BD (equilibrium_cant, 0);
  FIELD_BD (maximum_allowable_cant_deficiency, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSmartString)
  FIELD_BL (id, 0);
  if ((_obj->id & 0x80000000) != 0)
    {
      FIELD_T (text, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBinaryDataString)
  if (aecc_version > 360)
    {
      FIELD_BL (num_bytes, 0);
      FIELD_TF (data, _obj->num_bytes, 0);
    }
  else
    {
      FIELD_BS (num_chars, 0);
      FIELD_TF (chars, _obj->num_chars, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSmartReference)
  FIELD_RC (type, 0);
  if (_obj->type == 0 || _obj->type == 2)
    {
      FIELD_HANDLE (soft_target, 4, 0);
    }
  if (_obj->type == 1 || _obj->type == 3)
    {
      FIELD_HANDLE (target, 5, 0);
    }
  if (_obj->type == 3)
    {
      FIELD_RC (flag, 0);
    }
  if (_obj->type == 1 || _obj->type == 3)
    {
      FIELD_T (handle, 0);
    }
  if (_obj->type == 2 || _obj->type == 3)
    {
      FIELD_HANDLE (path, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVariantExpression)
  FIELD_T (expression, 0);
  AEC_STR_FLAG (has_expression, expression);
  if (_obj->has_expression)
    {
      AEC_SUB (data, AECCExpressionData);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVariant2)
  FIELD_BL (id, 0);
  if ((_obj->id & 0x80000000) != 0)
    {
      FIELD_T (name, 0);
    }
  if ((_obj->id & 0x40000000) == 0)
    {
      if ((_obj->id & 0x3f000000) == 0x01000000 || (_obj->id & 0x3f000000) == 0x0d000000)
        {
          FIELD_BL (int32_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x02000000)
        {
          FIELD_BD (double_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x03000000)
        {
          FIELD_RC (bool_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x04000000)
        {
          FIELD_T (string_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x06000000 || (_obj->id & 0x3f000000) == 0x07000000)
        {
          FIELD_2RD (point2d_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x08000000 || (_obj->id & 0x3f000000) == 0x09000000)
        {
          FIELD_3BD (point3d_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0a000000)
        {
          if (aecc_version < 582)
            {
              FIELD_BL (smart_string_id, 0);
            }
          else
            {
              AEC_SUB (smart_string_value, AECCSmartString);
            }
        }
      if ((_obj->id & 0x3f000000) == 0x0b000000)
        {
          FIELD_BL (num_int32_array_value, 0);
          FIELD_VECTOR (int32_array_value, BL, num_int32_array_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0c000000)
        {
          FIELD_BL (num_double_array_value, 0);
          FIELD_VECTOR (double_array_value, BD, num_double_array_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0e000000)
        {
          FIELD_CMC (color_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0f000000)
        {
          FIELD_HANDLE (soft_pointer_value, 4, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x10000000)
        {
          FIELD_HANDLE (hard_pointer_value, 5, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x11000000)
        {
          FIELD_HANDLE (soft_owner_value, 2, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x12000000)
        {
          FIELD_HANDLE (hard_owner_value, 3, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x13000000 || (_obj->id & 0x3f000000) == 0x16000000)
        {
          FIELD_TF (int64_value, 8, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x15000000)
        {
          FIELD_TF (guid_value, 16, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x18000000)
        {
          AEC_SUB (binary_string_value, AECCBinaryDataString);
        }
      if ((_obj->id & 0x3f000000) == 0x19000000)
        {
          FIELD_BL (num_variants, 0);
          AEC_REPEAT (_obj->num_variants, variants, Dwg_AECCVariant2_variants, i1)
              AEC_UNSUPPORTED (AECCVariant2, "AECCVariant list nested too deep");
          AEC_END_REPEAT (variants)
        }
      if ((_obj->id & 0x3f000000) == 0x1a000000)
        {
          AEC_SUB (reference_value, AECCSmartReference);
        }
      if ((_obj->id & 0x3f000000) == 0x20000000 || (_obj->id & 0x3f000000) == 0x24000000)
        {
          AEC_SUB (expression_value, AECCVariantExpression);
        }
      if ((_obj->id & 0x3f000000) == 0x23000000)
        {
          FIELD_BL (num_records, 0);
          AEC_REPEAT (_obj->num_records, records, Dwg_AECCVariant2_records, i1)
              FIELD_TF (records[i1].record, 24, 0);
          AEC_END_REPEAT (records)
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVariant1)
  FIELD_BL (id, 0);
  if ((_obj->id & 0x80000000) != 0)
    {
      FIELD_T (name, 0);
    }
  if ((_obj->id & 0x40000000) == 0)
    {
      if ((_obj->id & 0x3f000000) == 0x01000000 || (_obj->id & 0x3f000000) == 0x0d000000)
        {
          FIELD_BL (int32_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x02000000)
        {
          FIELD_BD (double_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x03000000)
        {
          FIELD_RC (bool_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x04000000)
        {
          FIELD_T (string_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x06000000 || (_obj->id & 0x3f000000) == 0x07000000)
        {
          FIELD_2RD (point2d_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x08000000 || (_obj->id & 0x3f000000) == 0x09000000)
        {
          FIELD_3BD (point3d_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0a000000)
        {
          if (aecc_version < 582)
            {
              FIELD_BL (smart_string_id, 0);
            }
          else
            {
              AEC_SUB (smart_string_value, AECCSmartString);
            }
        }
      if ((_obj->id & 0x3f000000) == 0x0b000000)
        {
          FIELD_BL (num_int32_array_value, 0);
          FIELD_VECTOR (int32_array_value, BL, num_int32_array_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0c000000)
        {
          FIELD_BL (num_double_array_value, 0);
          FIELD_VECTOR (double_array_value, BD, num_double_array_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0e000000)
        {
          FIELD_CMC (color_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0f000000)
        {
          FIELD_HANDLE (soft_pointer_value, 4, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x10000000)
        {
          FIELD_HANDLE (hard_pointer_value, 5, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x11000000)
        {
          FIELD_HANDLE (soft_owner_value, 2, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x12000000)
        {
          FIELD_HANDLE (hard_owner_value, 3, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x13000000 || (_obj->id & 0x3f000000) == 0x16000000)
        {
          FIELD_TF (int64_value, 8, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x15000000)
        {
          FIELD_TF (guid_value, 16, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x18000000)
        {
          AEC_SUB (binary_string_value, AECCBinaryDataString);
        }
      if ((_obj->id & 0x3f000000) == 0x19000000)
        {
          FIELD_BL (num_variants, 0);
          AEC_REPEAT (_obj->num_variants, variants, Dwg_AECCVariant1_variants, i1)
              AEC_SUB (variants[i1].variant, AECCVariant2);
          AEC_END_REPEAT (variants)
        }
      if ((_obj->id & 0x3f000000) == 0x1a000000)
        {
          AEC_SUB (reference_value, AECCSmartReference);
        }
      if ((_obj->id & 0x3f000000) == 0x20000000 || (_obj->id & 0x3f000000) == 0x24000000)
        {
          AEC_SUB (expression_value, AECCVariantExpression);
        }
      if ((_obj->id & 0x3f000000) == 0x23000000)
        {
          FIELD_BL (num_records, 0);
          AEC_REPEAT (_obj->num_records, records, Dwg_AECCVariant1_records, i1)
              FIELD_TF (records[i1].record, 24, 0);
          AEC_END_REPEAT (records)
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVariant)
  FIELD_BL (id, 0);
  if ((_obj->id & 0x80000000) != 0)
    {
      FIELD_T (name, 0);
    }
  if ((_obj->id & 0x40000000) == 0)
    {
      if ((_obj->id & 0x3f000000) == 0x01000000 || (_obj->id & 0x3f000000) == 0x0d000000)
        {
          FIELD_BL (int32_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x02000000)
        {
          FIELD_BD (double_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x03000000)
        {
          FIELD_RC (bool_value, 0);
          if (_obj->id == 0x0304a607 && _obj->bool_value == 1)
            {
              aecc_static = (1) ? 1 : 0;
            }
          if (_obj->id == 0x03001080 && _obj->bool_value == 1)
            {
              aecc_shortcut = (1) ? 1 : 0;
            }
          if (_obj->id == 0x0300fb05 && _obj->bool_value == 1)
            {
              aecc_superimposed = (1) ? 1 : 0;
            }
        }
      if ((_obj->id & 0x3f000000) == 0x04000000)
        {
          FIELD_T (string_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x06000000 || (_obj->id & 0x3f000000) == 0x07000000)
        {
          FIELD_2RD (point2d_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x08000000 || (_obj->id & 0x3f000000) == 0x09000000)
        {
          FIELD_3BD (point3d_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0a000000)
        {
          if (aecc_version < 582)
            {
              FIELD_BL (smart_string_id, 0);
            }
          else
            {
              AEC_SUB (smart_string_value, AECCSmartString);
            }
        }
      if ((_obj->id & 0x3f000000) == 0x0b000000)
        {
          FIELD_BL (num_int32_array_value, 0);
          FIELD_VECTOR (int32_array_value, BL, num_int32_array_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0c000000)
        {
          FIELD_BL (num_double_array_value, 0);
          FIELD_VECTOR (double_array_value, BD, num_double_array_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0e000000)
        {
          FIELD_CMC (color_value, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x0f000000)
        {
          FIELD_HANDLE (soft_pointer_value, 4, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x10000000)
        {
          FIELD_HANDLE (hard_pointer_value, 5, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x11000000)
        {
          FIELD_HANDLE (soft_owner_value, 2, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x12000000)
        {
          FIELD_HANDLE (hard_owner_value, 3, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x13000000 || (_obj->id & 0x3f000000) == 0x16000000)
        {
          FIELD_TF (int64_value, 8, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x15000000)
        {
          FIELD_TF (guid_value, 16, 0);
        }
      if ((_obj->id & 0x3f000000) == 0x18000000)
        {
          AEC_SUB (binary_string_value, AECCBinaryDataString);
        }
      if ((_obj->id & 0x3f000000) == 0x19000000)
        {
          FIELD_BL (num_variants, 0);
          AEC_REPEAT (_obj->num_variants, variants, Dwg_AECCVariant_variants, i1)
              AEC_SUB (variants[i1].variant, AECCVariant1);
          AEC_END_REPEAT (variants)
        }
      if ((_obj->id & 0x3f000000) == 0x1a000000)
        {
          AEC_SUB (reference_value, AECCSmartReference);
        }
      if ((_obj->id & 0x3f000000) == 0x20000000 || (_obj->id & 0x3f000000) == 0x24000000)
        {
          AEC_SUB (expression_value, AECCVariantExpression);
        }
      if ((_obj->id & 0x3f000000) == 0x23000000)
        {
          FIELD_BL (num_records, 0);
          AEC_REPEAT (_obj->num_records, records, Dwg_AECCVariant_records, i1)
              FIELD_TF (records[i1].record, 24, 0);
          AEC_END_REPEAT (records)
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVariantArray)
  FIELD_BL (num_variants, 0);
  AEC_REPEAT (_obj->num_variants, variants, Dwg_AECCVariantArray_variants, i1)
      AEC_SUB (variants[i1].variant, AECCVariant);
  AEC_END_REPEAT (variants)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBaseLabelTraits)
  SUBCLASS (AECCBaseLabelTraits)
  FIELD_B (unknown_18, 0);
  AEC_SUB (unknown_20, AECCVariantArray);
  FIELD_RC (unknown_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentLabelOffset)
  SUBCLASS (AECCAlignmentLabelOffset)
  FIELD_BD (unknown_40, 0);
  FIELD_BL (unknown_48, 0);
  AEC_SUB (traits, AECCBaseLabelTraits);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentLabelOffsetInt)
  SUBCLASS (AECCAlignmentLabelOffsetInt)
  FIELD_BD (int_offset, 0);
  AEC_SUB (offset, AECCAlignmentLabelOffset);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentLabelItem)
  SUBCLASS (AECCAlignmentLabelItem)
  FIELD_BL (unknown_18, 0);
  AEC_SUB (unknown_20, AECCSmartString);
  FIELD_HANDLE (label_style, 5, 0);
  FIELD_B (is_start_station_enabled, 0);
  FIELD_B (is_end_station_enabled, 0);
  FIELD_BD (start_station, 0);
  FIELD_BD (end_station, 0);
  FIELD_BL (dimension_anchor_opt, 0);
  FIELD_BD (dimension_anchor_value, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BL (num_unknown_60, 0);
  AEC_REPEAT (_obj->num_unknown_60, unknown_60, Dwg_AECCAlignmentLabelItem_unknown_60, i1)
      AEC_SUB (unknown_60[i1].item, AECCAlignmentLabelOffsetInt);
  AEC_END_REPEAT (unknown_60)
  FIELD_B (has_unknown_78, 0);
  if (_obj->has_unknown_78)
    {
      AEC_SUB (unknown_78, AECCAlignmentLabelOffset);
    }
  FIELD_B (has_unknown_80, 0);
  if (_obj->has_unknown_80)
    {
      AEC_SUB (unknown_80, AECCAlignmentLabelOffset);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentLabelData)
  SUBCLASS (AECCAlignmentLabelData)
  FIELD_BD (parameter, 0);
  FIELD_BL (segment_number, 0);
  AEC_SUB (traits, AECCBaseLabelTraits);
  FIELD_BL (id, 0);
  FIELD_BL (unknown_50, 0);
  FIELD_BL (subentity_id, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSegmentLabelData)
  AEC_BASE (AECCAlignmentLabelData);
  SUBCLASS (AECCAlignmentSegmentLabelData)
  FIELD_BL (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSegmentLabel)
  AEC_BASE (AECCAlignmentLabelItem);
  SUBCLASS (AECCAlignmentSegmentLabel)
  FIELD_BL (num_label_data, 0);
  AEC_REPEAT (_obj->num_label_data, label_data, Dwg_AECCAlignmentSegmentLabel_label_data, i1)
      FIELD_BL (label_data[i1].data_type, 0);
      AEC_SUB (label_data[i1].data, AECCAlignmentSegmentLabelData);
  AEC_END_REPEAT (label_data)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentCurveLabel)
  AEC_BASE (AECCAlignmentSegmentLabel);
  SUBCLASS (AECCAlignmentCurveLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentDesignSpeed)
  SUBCLASS (AECCAlignmentDesignSpeed)
  FIELD_BS (speed_number, 0);
  FIELD_BD (station, 0);
  FIELD_BD (value, 0);
  FIELD_T (comment, 0);
  if (aecc_version >= 843)
    {
      FIELD_TF (guid, 16, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentMajorStationLabel)
  AEC_BASE (AECCAlignmentLabelItem);
  SUBCLASS (AECCAlignmentMajorStationLabel)
  FIELD_BD (increment, 0);
  FIELD_BL (num_unknown_88, 0);
  FIELD_VECTOR (unknown_88, BD, num_unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentDesignSpeedLabel)
  AEC_BASE (AECCAlignmentMajorStationLabel);
  SUBCLASS (AECCAlignmentDesignSpeedLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentEntity)
  SUBCLASS (AECCAlignmentEntity)
  FIELD_BL (type, 0);
  if (aecc_version >= 929)
    {
      FIELD_BL (insertion_rule, 0);
      FIELD_B (has_insertion_point, 0);
      if (_obj->has_insertion_point)
        {
          FIELD_2RD (insertion_point, 0);
        }
    }
  if (_obj->type > 0x101 && _obj->type != 0x111 && _obj->type != 0x113 && aecc_version >= 678)
    {
      FIELD_B (cbd_unknown_c, 0);
      FIELD_T (cbd_unknown_10, 0);
      FIELD_T (cbd_unknown_18, 0);
      FIELD_T (cbd_unknown_20, 0);
      FIELD_BD (cbd_unknown_28, 0);
      FIELD_BD (cbd_unknown_30, 0);
      if (aecc_version < 751)
        {
          FIELD_BD (cbd_unknown_38, 0);
        }
      else
        {
          FIELD_BL (num_cbd_unknown_40, 0);
          FIELD_VECTOR (cbd_unknown_40, BD, num_cbd_unknown_40, 0);
        }
    }
  if (_obj->type == 0x10c || _obj->type == 0x10d)
    {
      FIELD_BL (id, 0);
      FIELD_BL (entity_id_before, 0);
      FIELD_BL (entity_id_after, 0);
      FIELD_BL (spiral_type, 0);
      FIELD_BL (subtype, 0);
      FIELD_BL (enum_6, 0);
      if (_obj->type == 0x10c && (_obj->subtype == 0x1))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_BD (double_18, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0x2))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_2RD (start_point, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0x3))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_BD (double_9, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0x4))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_2RD (point_d, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0x5))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_BD (double_8, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0xa01))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_BD (double_19, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0xa02))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_2RD (end_point, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0xa03))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_BD (double_b, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0xa04))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_2RD (point_e, 0);
        }
      if (_obj->type == 0x10c && (_obj->subtype == 0xa05))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_14, 0);
          FIELD_BD (double_5, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_6, 0);
          FIELD_BD (double_a, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0x1))
        {
          FIELD_2RD (start_point, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0x2))
        {
          FIELD_BD (double_9, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0x3))
        {
          FIELD_2RD (point_d, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0x4 || _obj->subtype == 0x5))
        {
          FIELD_BD (double_8, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0xa01))
        {
          FIELD_2RD (end_point, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0xa02))
        {
          FIELD_BD (double_b, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0xa03))
        {
          FIELD_2RD (point_e, 0);
        }
      if (_obj->type == 0x10d && (_obj->subtype == 0xa04))
        {
          FIELD_BD (double_a, 0);
        }
    }
  else
    {
      FIELD_BL (subtype, 0);
      if (_obj->type == 0x102)
        {
          FIELD_B (is_clockwise, 0);
        }
      FIELD_BL (id, 0);
      FIELD_BL (entity_id_before, 0);
      FIELD_BL (entity_id_after, 0);
      if (_obj->type > 0x102 && _obj->type != 0x10b && _obj->type != 0x111 && _obj->type != 0x113)
        {
          FIELD_BL (spiral_type, 0);
        }
      if (_obj->type == 0x101 && (_obj->subtype == 0x0 || _obj->subtype == 0x2))
        {
          FIELD_2RD (start_point, 0);
          FIELD_2RD (end_point, 0);
        }
      if (_obj->type == 0x101 && (_obj->subtype == 0x3 || _obj->subtype == 0x4))
        {
          FIELD_2RD (pass_through_point, 0);
        }
      if (_obj->type == 0x101 && (_obj->subtype == 0x5 || _obj->subtype == 0x6))
        {
          FIELD_BD (double_2, 0);
        }
      if (_obj->type == 0x101 && (_obj->subtype == 0xa))
        {
          FIELD_T (text_7, 0);
          FIELD_BL (int_7, 0);
          FIELD_BL (int_6, 0);
          FIELD_BL (num_regression_data, 0);
          AEC_REPEAT (_obj->num_regression_data, regression_data, Dwg_AECCAlignmentEntity_regression_data, i1)
              FIELD_BD (regression_data[i1].unknown_0, 0);
              FIELD_BD (regression_data[i1].unknown_8, 0);
              FIELD_BD (regression_data[i1].unknown_10, 0);
              FIELD_BD (regression_data[i1].unknown_18, 0);
              FIELD_BD (regression_data[i1].unknown_20, 0);
              FIELD_BD (regression_data[i1].unknown_28, 0);
              FIELD_B (regression_data[i1].unknown_30, 0);
              FIELD_B (regression_data[i1].unknown_31, 0);
              FIELD_BL (regression_data[i1].unknown_34, 0);
              FIELD_BL (regression_data[i1].unknown_38, 0);
              FIELD_BL (regression_data[i1].unknown_3c, 0);
          AEC_END_REPEAT (regression_data)
          FIELD_BL (int_8, 0);
          FIELD_B (bool_9, 0);
          FIELD_HANDLE (object_1, 4, 0);
          FIELD_BL (int_9, 0);
          FIELD_B (bool_a, 0);
          FIELD_2RD (start_point, 0);
          FIELD_2RD (end_point, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x0))
        {
          FIELD_2RD (point_4, 0);
          FIELD_BD (double_1, 0);
          FIELD_B (bool_1, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x1))
        {
          FIELD_2RD (point_4, 0);
          FIELD_2RD (pass_through_point, 0);
          FIELD_B (bool_1, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x2))
        {
          FIELD_2RD (start_point, 0);
          FIELD_2RD (pass_through_point, 0);
          FIELD_2RD (end_point, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x8 || _obj->subtype == 0x9 || _obj->subtype == 0x1c))
        {
          FIELD_2RD (pass_through_point, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0xa || _obj->subtype == 0xb))
        {
          FIELD_2RD (pass_through_point, 0);
          FIELD_2RD (vector_1, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0xd || _obj->subtype == 0xe || _obj->subtype == 0xf || _obj->subtype == 0x10 || _obj->subtype == 0x11 || _obj->subtype == 0x12 || _obj->subtype == 0x13 || _obj->subtype == 0x14))
        {
          FIELD_BD (double_1, 0);
          FIELD_2RD (pass_through_point, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x15 || _obj->subtype == 0x27))
        {
          FIELD_BD (double_1, 0);
          FIELD_BD (double_2, 0);
          FIELD_B (bool_1, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x1d || _obj->subtype == 0x1e || _obj->subtype == 0x1f || _obj->subtype == 0x20))
        {
          FIELD_BD (double_1, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x2e || _obj->subtype == 0x2f))
        {
          FIELD_T (text_7, 0);
          FIELD_BL (int_7, 0);
          FIELD_BL (int_6, 0);
          FIELD_BL (num_regression_data, 0);
          AEC_REPEAT (_obj->num_regression_data, regression_data, Dwg_AECCAlignmentEntity_regression_data, i1)
              FIELD_BD (regression_data[i1].unknown_0, 0);
              FIELD_BD (regression_data[i1].unknown_8, 0);
              FIELD_BD (regression_data[i1].unknown_10, 0);
              FIELD_BD (regression_data[i1].unknown_18, 0);
              FIELD_BD (regression_data[i1].unknown_20, 0);
              FIELD_BD (regression_data[i1].unknown_28, 0);
              FIELD_B (regression_data[i1].unknown_30, 0);
              FIELD_B (regression_data[i1].unknown_31, 0);
              FIELD_BL (regression_data[i1].unknown_34, 0);
              FIELD_BL (regression_data[i1].unknown_38, 0);
              FIELD_BL (regression_data[i1].unknown_3c, 0);
          AEC_END_REPEAT (regression_data)
          FIELD_BL (int_8, 0);
          FIELD_B (bool_9, 0);
          FIELD_HANDLE (object_1, 4, 0);
          FIELD_BL (int_9, 0);
          FIELD_B (bool_a, 0);
          FIELD_B (bool_b, 0);
          FIELD_BL (int_a, 0);
          FIELD_BD (double_1, 0);
          FIELD_2RD (pass_through_point, 0);
          FIELD_BL (int_b, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x2d))
        {
          FIELD_T (text_7, 0);
          FIELD_BL (int_7, 0);
          FIELD_BL (int_6, 0);
          FIELD_BL (num_regression_data, 0);
          AEC_REPEAT (_obj->num_regression_data, regression_data, Dwg_AECCAlignmentEntity_regression_data, i1)
              FIELD_BD (regression_data[i1].unknown_0, 0);
              FIELD_BD (regression_data[i1].unknown_8, 0);
              FIELD_BD (regression_data[i1].unknown_10, 0);
              FIELD_BD (regression_data[i1].unknown_18, 0);
              FIELD_BD (regression_data[i1].unknown_20, 0);
              FIELD_BD (regression_data[i1].unknown_28, 0);
              FIELD_B (regression_data[i1].unknown_30, 0);
              FIELD_B (regression_data[i1].unknown_31, 0);
              FIELD_BL (regression_data[i1].unknown_34, 0);
              FIELD_BL (regression_data[i1].unknown_38, 0);
              FIELD_BL (regression_data[i1].unknown_3c, 0);
          AEC_END_REPEAT (regression_data)
          FIELD_BL (int_8, 0);
          FIELD_B (bool_9, 0);
          FIELD_HANDLE (object_1, 4, 0);
          FIELD_BL (int_9, 0);
          FIELD_B (bool_a, 0);
          FIELD_2RD (start_point, 0);
          FIELD_2RD (point_5, 0);
          FIELD_2RD (end_point, 0);
        }
      if (_obj->type == 0x102 && (_obj->subtype == 0x30))
        {
          FIELD_T (text_7, 0);
          FIELD_BL (int_7, 0);
          FIELD_BL (int_6, 0);
          FIELD_BL (num_regression_data, 0);
          AEC_REPEAT (_obj->num_regression_data, regression_data, Dwg_AECCAlignmentEntity_regression_data, i1)
              FIELD_BD (regression_data[i1].unknown_0, 0);
              FIELD_BD (regression_data[i1].unknown_8, 0);
              FIELD_BD (regression_data[i1].unknown_10, 0);
              FIELD_BD (regression_data[i1].unknown_18, 0);
              FIELD_BD (regression_data[i1].unknown_20, 0);
              FIELD_BD (regression_data[i1].unknown_28, 0);
              FIELD_B (regression_data[i1].unknown_30, 0);
              FIELD_B (regression_data[i1].unknown_31, 0);
              FIELD_BL (regression_data[i1].unknown_34, 0);
              FIELD_BL (regression_data[i1].unknown_38, 0);
              FIELD_BL (regression_data[i1].unknown_3c, 0);
          AEC_END_REPEAT (regression_data)
          FIELD_BL (int_8, 0);
          FIELD_B (bool_9, 0);
          FIELD_HANDLE (object_1, 4, 0);
          FIELD_BL (int_9, 0);
          FIELD_B (bool_a, 0);
          FIELD_BL (int_a, 0);
          FIELD_BL (int_b, 0);
          FIELD_B (bool_b, 0);
          FIELD_B (bool_c, 0);
          FIELD_BD (double_1, 0);
          FIELD_BL (int_c, 0);
        }
      if (_obj->type == 0x103 && (_obj->subtype == 0x0))
        {
          FIELD_B (bool_1, 0);
          FIELD_2RD (start_point, 0);
          FIELD_2RD (vector_1, 0);
          FIELD_BD (double_3, 0);
          FIELD_BD (double_f, 0);
          if (aecc_version >= 755)
            {
              FIELD_BD (double_1a, 0);
            }
          if (aecc_version >= 850)
            {
              FIELD_BD (double_1b, 0);
            }
          if (aecc_version >= 850)
            {
              FIELD_BD (double_1c, 0);
            }
        }
      if (_obj->type == 0x103 && (_obj->subtype == 0x1))
        {
          FIELD_B (bool_1, 0);
          FIELD_BD (double_e, 0);
          FIELD_BD (double_3, 0);
          FIELD_2RD (start_point, 0);
          FIELD_2RD (vector_1, 0);
          if (aecc_version >= 755)
            {
              FIELD_BD (double_1a, 0);
            }
          if (aecc_version >= 850)
            {
              FIELD_BD (double_1b, 0);
            }
          if (aecc_version >= 850)
            {
              FIELD_BD (double_1c, 0);
            }
        }
      if (_obj->type == 0x103 && (_obj->subtype == 0x2 || _obj->subtype == 0x5))
        {
          if (aecc_version >= 755)
            {
              FIELD_BD (double_1a, 0);
            }
          if (aecc_version >= 850)
            {
              FIELD_BD (double_1b, 0);
            }
          if (aecc_version >= 850)
            {
              FIELD_BD (double_1c, 0);
            }
        }
      if (_obj->type == 0x103 && (_obj->subtype == 0x6 || _obj->subtype == 0x7 || _obj->subtype == 0x8 || _obj->subtype == 0x9))
        {
          FIELD_B (bool_1, 0);
          FIELD_BD (double_1, 0);
          FIELD_BD (double_2, 0);
          FIELD_BD (double_1a, 0);
          FIELD_BD (double_1b, 0);
        }
      if (_obj->type == 0x103 && (_obj->subtype == 0xc))
        {
          FIELD_B (bool_1, 0);
          FIELD_BD (double_1, 0);
          FIELD_BD (double_1a, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x0 || _obj->subtype == 0x1))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_1, 0);
          FIELD_BD (double_d, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x2 || _obj->subtype == 0x3))
        {
          FIELD_BD (double_3, 0);
          FIELD_BD (double_1, 0);
          FIELD_2RD (pass_through_point, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x4 || _obj->subtype == 0x5))
        {
          FIELD_2RD (pass_through_point, 0);
          FIELD_BD (double_3, 0);
          FIELD_BD (double_1, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x6))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_1, 0);
          FIELD_BD (double_2, 0);
          FIELD_B (bool_1, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x7))
        {
          FIELD_BD (double_1, 0);
          FIELD_BD (double_2, 0);
          FIELD_BD (double_d, 0);
          FIELD_B (bool_1, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0xa0000 || _obj->subtype == 0xa0001))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_1, 0);
          FIELD_BD (double_5, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0xa0002))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_1, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0xa0006))
        {
          FIELD_BD (double_1, 0);
          FIELD_BD (double_d, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0xa000a || _obj->subtype == 0xa000c))
        {
          FIELD_BD (double_3, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x8))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_d, 0);
        }
      if (_obj->type == 0x104 && (_obj->subtype == 0x9))
        {
          FIELD_BD (double_4, 0);
          FIELD_BD (double_5, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0x0))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_d, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0x1))
        {
          FIELD_BD (double_2, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0x4 || _obj->subtype == 0x5))
        {
          FIELD_BD (double_10, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0xa0))
        {
          FIELD_BD (double_3, 0);
          FIELD_2RD (point_b, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0xa1))
        {
          FIELD_BD (double_3, 0);
          FIELD_BD (double_2, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0xa2))
        {
          FIELD_2RD (point_a, 0);
          FIELD_BD (double_3, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0xa3))
        {
          FIELD_BD (double_2, 0);
          FIELD_BD (double_3, 0);
        }
      if (_obj->type == 0x105 && (_obj->subtype == 0xb6))
        {
          FIELD_2RD (pass_through_point, 0);
          FIELD_BD (double_2, 0);
        }
      if (_obj->type == 0x10a && (_obj->subtype == 0x1))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_d, 0);
          FIELD_BD (double_1, 0);
          FIELD_2RD (point_b, 0);
        }
      if (_obj->type == 0x10a && (_obj->subtype == 0x2))
        {
          FIELD_BD (double_c, 0);
          FIELD_BD (double_d, 0);
          FIELD_2RD (point_a, 0);
          FIELD_2RD (point_b, 0);
        }
      if (_obj->type == 0x10a && (_obj->subtype == 0xa1))
        {
          FIELD_2RD (point_a, 0);
          FIELD_BD (double_1, 0);
          FIELD_BD (double_c, 0);
          FIELD_BD (double_d, 0);
        }
      if (_obj->type == 0x10a && (_obj->subtype == 0xa2))
        {
          FIELD_2RD (point_a, 0);
          FIELD_2RD (point_b, 0);
          FIELD_BD (double_c, 0);
          FIELD_BD (double_d, 0);
        }
      if (_obj->type == 0x10b && (_obj->subtype == 0x3))
        {
          FIELD_BL (num_segments, 0);
          AEC_REPEAT (_obj->num_segments, segments, Dwg_AECCAlignmentEntity_segments, i1)
              FIELD_BL (segments[i1].type, 0);
              FIELD_BL (segments[i1].num_points, 0);
              AEC_2RD_VECTOR (segments[i1].points, segments[i1].num_points, 0);
          AEC_END_REPEAT (segments)
        }
      if (_obj->type == 0x111 && (_obj->subtype == 0x0))
        {
          FIELD_BD (double_14, 0);
          FIELD_BD (double_15, 0);
        }
      if (_obj->type == 0x113 && (_obj->subtype == 0x1))
        {
          FIELD_BD (double_14, 0);
          FIELD_BD (double_15, 0);
          FIELD_BD (double_16, 0);
          FIELD_BD (double_17, 0);
          FIELD_B (bool_1, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentEntityIndex)
  SUBCLASS (AECCAlignmentEntityIndex)
  FIELD_BD (num, 0);
  FIELD_T (curve_group_index, 0);
  FIELD_T (curve_group_sub_entity_index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentGeometryPointLabel)
  AEC_BASE (AECCAlignmentLabelItem);
  SUBCLASS (AECCAlignmentGeometryPointLabel)
  FIELD_BL (num_vec_88, 0);
  FIELD_VECTOR (vec_88, BD, num_vec_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentLineLabel)
  AEC_BASE (AECCAlignmentSegmentLabel);
  SUBCLASS (AECCAlignmentLineLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentMaskingRegion_UnkData02)
  FIELD_BD (unknown_0, 0);
  FIELD_BD (unknown_8, 0);
  FIELD_BD (unknown_10, 0);
  FIELD_BL (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
  FIELD_BL (unknown_20, 0);
  FIELD_2RD (unknown_28, 0);
  FIELD_2RD (unknown_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentMaskingRegion)
  SUBCLASS (AECCAlignmentMaskingRegion)
  FIELD_BD (unknown_18, 0);
  FIELD_BD (unknown_20, 0);
  FIELD_B (unknown_28, 0);
  FIELD_T (unknown_30, 0);
  if (aecc_version < 850)
    {
      AEC_SUB (unknown_48, AECCAlignmentMaskingRegion_UnkData02);
      AEC_SUB (unknown_90, AECCAlignmentMaskingRegion_UnkData02);
    }
  else
    {
      FIELD_TF (unknown_38, 16, 0);
      FIELD_TF (unknown_40, 16, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentMinorStationLabel)
  AEC_BASE (AECCAlignmentMajorStationLabel);
  SUBCLASS (AECCAlignmentMinorStationLabel)
  FIELD_BL (parent_station, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSELane)
  SUBCLASS (AECCAlignmentSELane)
  AEC_SUB (cross_slope, AECCAlignmentCrossSlope);
  FIELD_T (unknown_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSELimits)
  SUBCLASS (AECCAlignmentSELimits)
  AEC_SUB (lane, AECCAlignmentSELane);
  AEC_SUB (unknown_20, AECCAlignmentSEParameter);
  AEC_SUB (unknown_28, AECCAlignmentSEParameter);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSpiralLabel)
  AEC_BASE (AECCAlignmentSegmentLabel);
  SUBCLASS (AECCAlignmentSpiralLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentStationEquationLabel)
  AEC_BASE (AECCAlignmentMajorStationLabel);
  SUBCLASS (AECCAlignmentStationEquationLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentStationEquations)
  SUBCLASS (AECCAlignmentStationEquations)
  FIELD_BS (equation_version, 0);
  FIELD_BD (raw_station_back, 0);
  if (_obj->equation_version >= 843)
    {
      FIELD_TF (guid, 16, 0);
    }
  FIELD_BD (station_back, 0);
  FIELD_BD (station_ahead, 0);
  FIELD_B (is_increasing, 0);
  if (_obj->equation_version >= 582)
    {
      FIELD_T (comment, 0);
    }
  if (_obj->equation_version >= 678)
    {
      FIELD_T (equation, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentSuperElevation)
  SUBCLASS (AECCAlignmentSuperElevation)
  FIELD_BD (station, 0);
  FIELD_BL (super_elevation_point_type, 0);
  FIELD_BL (const_1, 0);
  FIELD_BD (left_outside_shoulder, 0);
  FIELD_BD (left_outside_lane, 0);
  FIELD_BD (left_inside_shoulder, 0);
  FIELD_BD (left_inside_lane, 0);
  FIELD_BL (const_2, 0);
  FIELD_BD (right_outside_shoulder, 0);
  FIELD_BD (right_outside_lane, 0);
  FIELD_BD (right_inside_shoulder, 0);
  FIELD_BD (right_inside_lane, 0);
  FIELD_BD (smoothing_curve_length, 0);
  FIELD_T (unknown_70, 0);
  FIELD_BL (unknown_78, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentTangentIntersectionLabel)
  AEC_BASE (AECCAlignmentLabelItem);
  SUBCLASS (AECCAlignmentTangentIntersectionLabel)
  FIELD_BL (num_label_data, 0);
  AEC_REPEAT (_obj->num_label_data, label_data, Dwg_AECCAlignmentTangentIntersectionLabel_label_data, i1)
      FIELD_BL (label_data[i1].data_type, 0);
      AEC_SUB (label_data[i1].data, AECCAlignmentLabelData);
  AEC_END_REPEAT (label_data)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentUnkSubObj)
  SUBCLASS (AECCAlignmentUnkSubObj)
  FIELD_TF (guid, 16, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_B (unknown_30, 0);
  FIELD_BL (unknown_34, 0);
  FIELD_BL (unknown_38, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_BL (unknown_58, 0);
  FIELD_BL (unknown_5c, 0);
  FIELD_BL (unknown_60, 0);
  FIELD_2RD (unknown_68, 0);
  FIELD_2RD (unknown_78, 0);
  if (aecc_version >= 1032)
    {
      FIELD_2RD (unknown_88, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentUnkSubObj2)
  SUBCLASS (AECCAlignmentUnkSubObj2)
  FIELD_BD (unknown_18, 0);
  FIELD_BD (unknown_20, 0);
  FIELD_BD (unknown_28, 0);
  FIELD_BD (unknown_30, 0);
  FIELD_BD (unknown_38, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_48, 0);
  if (aecc_version >= 850)
    {
      FIELD_BD (unknown_50, 0);
      FIELD_BD (unknown_58, 0);
      FIELD_BD (unknown_60, 0);
      FIELD_BL (unknown_68, 0);
      FIELD_BL (unknown_6c, 0);
      FIELD_BL (unknown_70, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentUnkSubObj3)
  SUBCLASS (AECCAlignmentUnkSubObj3)
  FIELD_BL (type, 0);
  FIELD_BD (unknown_20, 0);
  FIELD_BL (unknown_28, 0);
  if (_obj->type == 2 || _obj->type == 4)
    {
      FIELD_BD (unknown_58, 0);
      FIELD_BD (unknown_60, 0);
      FIELD_BD (unknown_68, 0);
      if (_obj->type == 4)
        {
          FIELD_BD (unknown_70, 0);
        }
    }
  else
    {
      if (aecc_version >= 850)
        {
          FIELD_BD (unknown_30, 0);
          FIELD_BL (num_unknown_40, 0);
          FIELD_VECTOR (unknown_40, BD, num_unknown_40, 0);
          FIELD_BL (unknown_38, 0);
        }
      FIELD_BL (unknown_2c, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentUnkSubObj4)
  SUBCLASS (AECCAlignmentUnkSubObj4)
  FIELD_BL (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
  FIELD_HANDLE (unknown_20, 4, 0);
  FIELD_BD (unknown_28, 0);
  FIELD_B (unknown_30, 0);
  FIELD_BD (unknown_38, 0);
  FIELD_B (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_B (has_unknown_60, 0);
  if (_obj->has_unknown_60)
    {
      AEC_SUB (unknown_60, AECCAlignmentUnkSubObj3);
    }
  AEC_REPEAT (4, unknown_68, Dwg_AECCAlignmentUnkSubObj4_unknown_68, i1)
      AEC_SUB (unknown_68[i1].item, AECCAlignmentUnkSubObj2);
  AEC_END_REPEAT (unknown_68)
  FIELD_B (unknown_80, 0);
  FIELD_B (unknown_81, 0);
  FIELD_HANDLE (unknown_88, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAlignmentUnkSubObj5)
  SUBCLASS (AECCAlignmentUnkSubObj5)
  FIELD_BL (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
  AEC_SUB (unknown_20, AECCAlignmentUnkSubObj2);
  FIELD_BD (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbObjectIdNotificationData)
  AEC_BASE (AECImpObj);
  SUBCLASS (AeccDbObjectIdNotificationData)
  AEC_VERSION (AECCDbObjectIdNotificationData, 1);
  FIELD_RC (object_ref_type, 0);
  if (_obj->object_ref_type == 0 || _obj->object_ref_type == 2)
    {
      FIELD_HANDLE (object_ref_soft_target, 4, 0);
    }
  if (_obj->object_ref_type == 1 || _obj->object_ref_type == 3)
    {
      FIELD_HANDLE (object_ref_target, 5, 0);
    }
  if (_obj->object_ref_type == 3)
    {
      FIELD_RC (object_ref_flag, 0);
    }
  if (_obj->object_ref_type == 1 || _obj->object_ref_type == 3)
    {
      FIELD_T (object_ref_handle, 0);
    }
  if (_obj->object_ref_type == 2 || _obj->object_ref_type == 3)
    {
      FIELD_HANDLE (object_ref_path, 5, 0);
    }
  FIELD_RC (flags, 0);
  if (_obj->version >= 60 && (_obj->flags & 4) != 0)
    {
      FIELD_T (object_version_guid, 0);
    }
  if (_obj->object_ref_type != 3 && (_obj->flags & 1) != 0)
    {
      FIELD_RC (unknown_78, 0);
    }
  AECC_VERSION (AECCDbObjectIdNotificationData, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAssemblyGroupEntry)
  SUBCLASS (AECCAssemblyGroupEntry)
  if (aecc_version < 582)
    {
      FIELD_HANDLE (subassembly_id, 5, 0);
      FIELD_HANDLE (base_subassembly_id, 5, 0);
    }
  else
    {
      AEC_SUB (subassembly_ref, AECCDbObjectIdNotificationData);
      AEC_SUB (base_subassembly_ref, AECCDbObjectIdNotificationData);
    }
  FIELD_BL (base_point_index, 0);
  FIELD_BD (offset, 0);
  FIELD_BD (unknown_128, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAssemblyGroup)
  SUBCLASS (AECCAssemblyGroup)
  FIELD_T (name, 0);
  FIELD_T (description, 0);
  FIELD_BL (num_entries, 0);
  AEC_REPEAT (_obj->num_entries, entries, Dwg_AECCAssemblyGroup_entries, i1)
      AEC_SUB (entries[i1].entry, AECCAssemblyGroupEntry);
  AEC_END_REPEAT (entries)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCAssemblyOffsetNode)
  SUBCLASS (AECCAssemblyOffsetNode)
  FIELD_TF (guid, 16, 0);
  FIELD_T (name, 0);
  FIELD_BD (offset, 0);
  FIELD_BD (unknown_30, 0);
  FIELD_BL (num_groups, 0);
  AEC_REPEAT (_obj->num_groups, groups, Dwg_AECCAssemblyOffsetNode_groups, i1)
      AEC_SUB (groups[i1].group, AECCAssemblyGroup);
  AEC_END_REPEAT (groups)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAEntityImp)
  FIELD_BL (id, 0);
  FIELD_BL (prev_id, 0);
  FIELD_BL (next_id, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveImp)
  AEC_BASE (AECCVAEntityImp);
  if (aecc_version >= 482)
    {
      FIELD_BL (unknown_54, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBFParabolaImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_T (unknown_90, 0);
  FIELD_BL (unknown_98, 0);
  FIELD_BL (unknown_9c, 0);
  FIELD_BL (num_regression_data, 0);
  AEC_REPEAT (_obj->num_regression_data, regression_data, Dwg_AECCBFParabolaImp_regression_data, i1)
      FIELD_BD (regression_data[i1].unknown_0, 0);
      FIELD_BD (regression_data[i1].unknown_8, 0);
      FIELD_BD (regression_data[i1].unknown_10, 0);
      FIELD_BD (regression_data[i1].unknown_18, 0);
      FIELD_BD (regression_data[i1].unknown_20, 0);
      FIELD_BD (regression_data[i1].unknown_28, 0);
      FIELD_B (regression_data[i1].unknown_30, 0);
      FIELD_B (regression_data[i1].unknown_31, 0);
      FIELD_BL (regression_data[i1].unknown_34, 0);
      FIELD_BL (regression_data[i1].unknown_38, 0);
      FIELD_BL (regression_data[i1].unknown_3c, 0);
  AEC_END_REPEAT (regression_data)
  FIELD_BL (unknown_a8, 0);
  FIELD_B (unknown_ac, 0);
  FIELD_HANDLE (unknown_b0, 4, 0);
  FIELD_BL (unknown_b8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBFParabola)
  SUBCLASS (AECCBFParabola)
  AEC_SUB (imp, AECCBFParabolaImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBFVAlignFixedParabolaImp)
  AEC_BASE (AECCBFParabolaImp);
  FIELD_2RD (start_point, 0);
  FIELD_2RD (unknown_d0, 0);
  FIELD_2RD (end_point, 0);
  FIELD_BD (unknown_f0, 0);
  FIELD_BD (unknown_f8, 0);
  FIELD_B (unknown_100, 0);
  FIELD_T (unknown_108, 0);
  FIELD_BD (unknown_110, 0);
  FIELD_BD (unknown_118, 0);
  FIELD_BD (unknown_120, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBFVAlignFixedParabola)
  SUBCLASS (AECCBFVAlignFixedParabola)
  AEC_SUB (imp, AECCBFVAlignFixedParabolaImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBFVAlignFloatParabolaImp)
  AEC_BASE (AECCBFParabolaImp);
  FIELD_B (unknown_bc, 0);
  FIELD_BL (unknown_c0, 0);
  FIELD_2RD (unknown_c8, 0);
  FIELD_BL (unknown_d8, 0);
  FIELD_BD (unknown_e0, 0);
  FIELD_BD (unknown_e8, 0);
  FIELD_BD (unknown_f0, 0);
  FIELD_B (unknown_f8, 0);
  FIELD_T (unknown_100, 0);
  FIELD_BD (unknown_108, 0);
  FIELD_BD (unknown_110, 0);
  FIELD_BD (unknown_118, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBFVAlignFloatParabola)
  SUBCLASS (AECCBFVAlignFloatParabola)
  AEC_SUB (imp, AECCBFVAlignFloatParabolaImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBinaryData)
  FIELD_BL (num_bytes, 0);
  FIELD_TF (data, _obj->num_bytes, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCProjectionInfo)
  SUBCLASS (AECCProjectionInfo)
  FIELD_HANDLE (projection_object, 4, 0);
  FIELD_HANDLE (style, 4, 0);
  FIELD_BL (elevation_options, 0);
  FIELD_HANDLE (elevation_source, 4, 0);
  FIELD_BD (projection_elevation, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCBridgeProjectionInfo)
  AEC_BASE (AECCProjectionInfo);
  SUBCLASS (AECCBridgeProjectionInfo)
  FIELD_B (has_label_set, 0);
  if (_obj->has_label_set)
    {
      FIELD_HANDLE (label_set, 4, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCornerRadiusAlignmentData)
  SUBCLASS (AECCCornerRadiusAlignmentData)
  FIELD_B (has_unknown_20, 0);
  if (_obj->has_unknown_20)
    {
      AEC_SUB (unknown_20, AECCAlignmentUnkSubObj4);
    }
  FIELD_B (has_unknown_30, 0);
  if (_obj->has_unknown_30)
    {
      AEC_SUB (unknown_30, AECCAlignmentUnkSubObj4);
    }
  FIELD_B (has_unknown_40, 0);
  if (_obj->has_unknown_40)
    {
      AEC_SUB (unknown_40, AECCAlignmentUnkSubObj5);
    }
  if (aecc_version >= 1214)
    {
      FIELD_B (unknown_68, 0);
    }
  FIELD_HANDLE (unknown_48, 4, 0);
  if (aecc_version >= 1214)
    {
      if (!_obj->unknown_68)
        {
          FIELD_HANDLE (unknown_70, 4, 0);
          FIELD_3BD (unknown_78, 0);
        }
    }
  FIELD_BL (unknown_50, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyEnt)
  SUBCLASS (AECCSubassemblyEnt)
  FIELD_BL (num_vec_18, 0);
  AEC_T_VECTOR (vec_18, num_vec_18, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyPoint)
  AEC_BASE (AECCSubassemblyEnt);
  SUBCLASS (AECCSubassemblyPoint)
  FIELD_BL (automatic_property, 0);
  FIELD_BD (unknown_38, 0);
  FIELD_BD (location, 0);
  FIELD_BD (unknown_48, 0);
  if (aecc_version < 756)
    {
      FIELD_3BD (unknown_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyLink)
  AEC_BASE (AECCSubassemblyEnt);
  SUBCLASS (AECCSubassemblyLink)
  FIELD_BL (display_type, 0);
  if (aecc_version < 756)
    {
      FIELD_B (unknown_34, 0);
      if (aecc_version < 582)
        {
          FIELD_BD (unknown_r1, 0);
        }
    }
  if (aecc_version >= 582)
    {
      FIELD_BL (num_point_indices, 0);
      AEC_REPEAT (_obj->num_point_indices, point_indices, Dwg_AECCSubassemblyLink_point_indices, i1)
          FIELD_RL (point_indices[i1].index, 0);
      AEC_END_REPEAT (point_indices)
    }
  else
    {
      FIELD_BL (num_point_indices_r1, 0);
      FIELD_VECTOR (point_indices_r1, BL, num_point_indices_r1, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyShape)
  AEC_BASE (AECCSubassemblyEnt);
  SUBCLASS (AECCSubassemblyShape)
  FIELD_BL (unknown_30, 0);
  if (aecc_version < 582)
    {
      FIELD_BL (num_link_indices_r1, 0);
      FIELD_VECTOR (link_indices_r1, BL, num_link_indices_r1, 0);
    }
  else
    {
      FIELD_BL (num_link_indices, 0);
      AEC_REPEAT (_obj->num_link_indices, link_indices, Dwg_AECCSubassemblyShape_link_indices, i1)
          FIELD_RL (link_indices[i1].index, 0);
      AEC_END_REPEAT (link_indices)
      if (aecc_version >= 930)
        {
          FIELD_BL (num_unknown_50, 0);
          AEC_REPEAT (_obj->num_unknown_50, unknown_50, Dwg_AECCSubassemblyShape_unknown_50, i1)
              FIELD_BL (unknown_50[i1].num_indices, 0);
              FIELD_VECTOR (unknown_50[i1].indices, BL, unknown_50[i1].num_indices, 0);
          AEC_END_REPEAT (unknown_50)
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCScriptProperty)
  SUBCLASS (AECCScriptProperty)
  FIELD_T (name, 0);
  FIELD_BL (type, 0);
  if (aecc_version < 843)
    {
      FIELD_BL (unknown_24, 0);
    }
  FIELD_T (unknown_28, 0);
  FIELD_T (unknown_30, 0);
  FIELD_T (unknown_38, 0);
  FIELD_BL (unknown_40, 0);
  if ((_obj->type & 15) == 1)
    {
      FIELD_B (bool_value, 0);
    }
  if ((_obj->type & 15) == 2)
    {
      FIELD_BL (int32_value, 0);
    }
  if ((_obj->type & 15) == 3)
    {
      FIELD_BD (double_value, 0);
    }
  if ((_obj->type & 15) == 4)
    {
      FIELD_T (string_value, 0);
    }
  if ((_obj->type & 15) == 5)
    {
      if (aecc_version < 582)
        {
          FIELD_HANDLE (object_id, 5, 0);
        }
      else
        {
          AEC_SUB (object_ref, AECCDbObjectIdNotificationData);
        }
    }
  if ((_obj->type & 15) == 6)
    {
      FIELD_3BD (point3d_value, 0);
    }
  if ((_obj->type & 15) == 7)
    {
      FIELD_BL (num_object_refs, 0);
      AEC_REPEAT (_obj->num_object_refs, object_refs, Dwg_AECCScriptProperty_object_refs, i1)
          if (aecc_version < 582)
            {
              FIELD_HANDLE (object_refs[i1].object_id, 5, 0);
            }
          else
            {
              AEC_SUB (object_refs[i1].object_ref, AECCDbObjectIdNotificationData);
            }
      AEC_END_REPEAT (object_refs)
      if (aecc_version >= 751)
        {
          FIELD_BL (unknown_148, 0);
        }
    }
  FIELD_B (unknown_e0, 0);
  if (_obj->unknown_e0)
    {
      if (aecc_version >= 929)
        {
          FIELD_BS (unknown_fa, 0);
          FIELD_T (unknown_100, 0);
          FIELD_BS (unknown_108, 0);
          FIELD_RCd (unknown_10a, 0);
        }
      FIELD_HANDLE (unknown_e8, 4, 0);
      if (aecc_version >= 929)
        {
          FIELD_RC (unknown_10b, 0);
          FIELD_BS (unknown_10c, 0);
        }
      FIELD_T (unknown_f0, 0);
      FIELD_B (unknown_f8, 0);
    }
  FIELD_B (has_values_list, 0);
  if (_obj->has_values_list)
    {
      FIELD_BL (num_values, 0);
      AEC_REPEAT (_obj->num_values, values, Dwg_AECCScriptProperty_values, i1)
          FIELD_T (values[i1].unknown_0, 0);
          FIELD_T (values[i1].unknown_8, 0);
          FIELD_BL (values[i1].unknown_10, 0);
      AEC_END_REPEAT (values)
    }
  FIELD_BS (unknown_128, 0);
  if (aecc_version > 360 && aecc_version < 843)
    {
      FIELD_B (unknown_12a, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCScriptPropertyGroup)
  FIELD_BL (num_properties, 0);
  AEC_REPEAT (_obj->num_properties, properties, Dwg_AECCScriptPropertyGroup_properties, i1)
      AEC_SUB (properties[i1].property, AECCScriptProperty);
  AEC_END_REPEAT (properties)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyData)
  SUBCLASS (AECCSubassemblyData)
  if (aecc_version >= 361)
    {
      FIELD_BL (has_overriden_geometry, 0);
    }
  if (aecc_version < 582)
    {
      FIELD_HANDLE (subassembly_id, 4, 0);
    }
  else
    {
      AEC_SUB (subassembly_ref, AECCDbObjectIdNotificationData);
    }
  FIELD_BL (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AECCSubassemblyData_points, i1)
      AEC_SUB (points[i1].point, AECCSubassemblyPoint);
  AEC_END_REPEAT (points)
  FIELD_BL (num_links, 0);
  AEC_REPEAT (_obj->num_links, links, Dwg_AECCSubassemblyData_links, i1)
      AEC_SUB (links[i1].link, AECCSubassemblyLink);
  AEC_END_REPEAT (links)
  FIELD_BL (num_shapes, 0);
  AEC_REPEAT (_obj->num_shapes, shapes, Dwg_AECCSubassemblyData_shapes, i1)
      AEC_SUB (shapes[i1].shape, AECCSubassemblyShape);
  AEC_END_REPEAT (shapes)
  if (aecc_version >= 843)
    {
      FIELD_3BD (unknown_108, 0);
      if (aecc_version >= 929)
        {
          FIELD_BD (unknown_120, 0);
        }
    }
  if (aecc_version < 678)
    {
      AEC_REPEAT (8, input_parameters_r1, Dwg_AECCSubassemblyData_input_parameters_r1, i1)
          AEC_SUB (input_parameters_r1[i1].group, AECCScriptPropertyGroup);
      AEC_END_REPEAT (input_parameters_r1)
    }
  else
    {
      AEC_REPEAT (10, input_parameters, Dwg_AECCSubassemblyData_input_parameters, i1)
          AEC_SUB (input_parameters[i1].group, AECCScriptPropertyGroup);
      AEC_END_REPEAT (input_parameters)
    }
  if (aecc_version < 678)
    {
      AEC_REPEAT (8, overridden_parameters_r1, Dwg_AECCSubassemblyData_overridden_parameters_r1, i1)
          AEC_SUB (overridden_parameters_r1[i1].group, AECCScriptPropertyGroup);
      AEC_END_REPEAT (overridden_parameters_r1)
    }
  else
    {
      AEC_REPEAT (10, overridden_parameters, Dwg_AECCSubassemblyData_overridden_parameters, i1)
          AEC_SUB (overridden_parameters[i1].group, AECCScriptPropertyGroup);
      AEC_END_REPEAT (overridden_parameters)
    }
  if (aecc_version < 361)
    {
      FIELD_B (unknown_r1_a, 0);
    }
  FIELD_BL (status, 0);
  FIELD_BL (display_mode, 0);
  if (aecc_version < 361)
    {
      FIELD_B (unknown_r1_b, 0);
    }
  FIELD_BL (unknown_100, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorItem_AngularCorrection)
  if (aecc_version >= 1107)
    {
      FIELD_B (is_valid, 0);
    }
  if (aecc_version < 1107 || _obj->is_valid)
    {
      AEC_REPEAT (9, matrix, Dwg_AECCCorridorItem_AngularCorrection_matrix, i1)
          FIELD_BD (matrix[i1].value, 0);
      AEC_END_REPEAT (matrix)
      FIELD_3BD (unknown_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorItem)
  SUBCLASS (AECCCorridorItem)
  AEC_SUB (base_node, AECCAssemblyOffsetNode);
  FIELD_BL (num_offset_nodes, 0);
  AEC_REPEAT (_obj->num_offset_nodes, offset_nodes, Dwg_AECCCorridorItem_offset_nodes, i1)
      AEC_SUB (offset_nodes[i1].node, AECCAssemblyOffsetNode);
  AEC_END_REPEAT (offset_nodes)
  FIELD_BL (num_subassemblies, 0);
  AEC_REPEAT (_obj->num_subassemblies, subassemblies, Dwg_AECCCorridorItem_subassemblies, i1)
      if (aecc_version < 582)
        {
          FIELD_HANDLE (subassemblies[i1].subassembly_id, 5, 0);
        }
      else
        {
          AEC_SUB (subassemblies[i1].subassembly_ref, AECCDbObjectIdNotificationData);
        }
      AEC_SUB (subassemblies[i1].data, AECCSubassemblyData);
  AEC_END_REPEAT (subassemblies)
  FIELD_BL (has_overriden_geometry, 0);
  if (aecc_version >= 1106)
    {
      FIELD_B (is_correction_required, 0);
      if (_obj->is_correction_required)
        {
          AEC_SUB (correction_58, AECCCorridorItem_AngularCorrection);
          if (aecc_version >= 1107)
            {
              AEC_SUB (correction_c0, AECCCorridorItem_AngularCorrection);
              FIELD_BD (unknown_128, 0);
              FIELD_BD (unknown_130, 0);
              FIELD_B (unknown_138, 0);
              FIELD_B (unknown_139, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorStation)
  SUBCLASS (AECCCorridorStation)
  FIELD_BD (station, 0);
  AEC_SUB (item, AECCCorridorItem);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorOffsetData)
  SUBCLASS (AECCCorridorOffsetData)
  FIELD_TF (guid, 16, 0);
  if (aecc_version < 1214)
    {
      FIELD_HANDLE (alignment_r1, 5, 0);
      FIELD_HANDLE (v_alignment_r1, 5, 0);
    }
  else
    {
      FIELD_HANDLE (unknown_38, 5, 0);
      FIELD_HANDLE (unknown_40, 5, 0);
      FIELD_HANDLE (alignment, 5, 0);
      FIELD_HANDLE (v_alignment, 5, 0);
      FIELD_TF (unknown_28, 16, 0);
    }
  FIELD_BD (unknown_58, 0);
  if (aecc_version >= 1214)
    {
      FIELD_TF (unknown_30, 16, 0);
    }
  FIELD_BD (unknown_60, 0);
  FIELD_B (unknown_68, 0);
  FIELD_B (unknown_69, 0);
  FIELD_BL (num_mapping, 0);
  AEC_REPEAT (_obj->num_mapping, mapping, Dwg_AECCCorridorOffsetData_mapping, i1)
      FIELD_BD (mapping[i1].key, 0);
      FIELD_BD (mapping[i1].value, 0);
  AEC_END_REPEAT (mapping)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorRegion)
  SUBCLASS (AECCCorridorRegion)
  FIELD_BL (num_stations, 0);
  AEC_REPEAT (_obj->num_stations, stations, Dwg_AECCCorridorRegion_stations, i1)
      AEC_SUB (stations[i1].station, AECCCorridorStation);
  AEC_END_REPEAT (stations)
  if (aecc_static == 0)
    {
      FIELD_HANDLE (assembly, 5, 0);
      AEC_SUB (base_node, AECCAssemblyOffsetNode);
      FIELD_BL (num_offset_nodes, 0);
      AEC_REPEAT (_obj->num_offset_nodes, offset_nodes, Dwg_AECCCorridorRegion_offset_nodes, i1)
          AEC_SUB (offset_nodes[i1].node, AECCAssemblyOffsetNode);
      AEC_END_REPEAT (offset_nodes)
      FIELD_T (unknown_58, 0);
      FIELD_T (unknown_60, 0);
    }
  if (aecc_corridor_guids)
    {
      FIELD_TF (unknown_128, 16, 0);
    }
  FIELD_BD (start_station, 0);
  if (aecc_corridor_guids)
    {
      FIELD_TF (unknown_130, 16, 0);
    }
  FIELD_BD (end_station, 0);
  FIELD_B (unknown_78, 0);
  FIELD_B (unknown_79, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BL (unknown_90, 0);
  FIELD_BL (num_unknown_98, 0);
  AEC_REPEAT (_obj->num_unknown_98, unknown_98, Dwg_AECCCorridorRegion_unknown_98, i1)
      FIELD_BD (unknown_98[i1].unknown_0, 0);
      FIELD_T (unknown_98[i1].unknown_8, 0);
  AEC_END_REPEAT (unknown_98)
  FIELD_BD (unknown_b0, 0);
  FIELD_BD (unknown_b8, 0);
  if (aecc_version >= 751)
    {
      FIELD_TF (guid, 16, 0);
      if (aecc_version >= 843)
        {
          FIELD_BL (unknown_138, 0);
        }
      if (aecc_version >= 1032)
        {
          FIELD_BL (unknown_13c, 0);
        }
    }
  FIELD_BL (num_offset_data, 0);
  AEC_REPEAT (_obj->num_offset_data, offset_data, Dwg_AECCCorridorRegion_offset_data, i1)
      AEC_SUB (offset_data[i1].data, AECCCorridorOffsetData);
  AEC_END_REPEAT (offset_data)
  if (aecc_static == 0)
    {
      FIELD_BL (num_script_properties, 0);
      AEC_REPEAT (_obj->num_script_properties, script_properties, Dwg_AECCCorridorRegion_script_properties, i1)
          FIELD_HANDLE (script_properties[i1].unknown_0, 5, 0);
          if (aecc_version < 678)
            {
              AEC_REPEAT (8, script_properties[i1].properties_r1, Dwg_AECCCorridorRegion_properties_r1, i2)
                  AEC_SUB (script_properties[i1].properties_r1[i2].group, AECCScriptPropertyGroup);
              AEC_END_REPEAT (script_properties[i1].properties_r1)
            }
          else
            {
              AEC_REPEAT (10, script_properties[i1].properties, Dwg_AECCCorridorRegion_properties, i2)
                  AEC_SUB (script_properties[i1].properties[i2].group, AECCScriptPropertyGroup);
              AEC_END_REPEAT (script_properties[i1].properties)
            }
      AEC_END_REPEAT (script_properties)
      FIELD_BL (num_unknown_f0, 0);
      FIELD_VECTOR (unknown_f0, BD, num_unknown_f0, 0);
    }
  FIELD_B (is_visible, 0);
  FIELD_BL (unknown_10c, 0);
  FIELD_T (unknown_110, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorFeatureItem)
  SUBCLASS (AECCCorridorFeatureItem)
  FIELD_T (unknown_18, 0);
  FIELD_BL (num_lines, 0);
  AEC_REPEAT (_obj->num_lines, lines, Dwg_AECCCorridorFeatureItem_lines, i1)
      FIELD_BL (lines[i1].num_points, 0);
      AEC_REPEAT (_obj->lines[i1].num_points, lines[i1].points, Dwg_AECCCorridorFeatureItem_points, i2)
          FIELD_BD (lines[i1].points[i2].unknown_0, 0);
          FIELD_BD (lines[i1].points[i2].unknown_8, 0);
          FIELD_BD (lines[i1].points[i2].unknown_10, 0);
          FIELD_BD (lines[i1].points[i2].unknown_18, 0);
          FIELD_B (lines[i1].points[i2].unknown_20, 0);
      AEC_END_REPEAT (lines[i1].points)
  AEC_END_REPEAT (lines)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorFeatureCollection)
  SUBCLASS (AECCCorridorFeatureCollection)
  FIELD_B (unknown_18, 0);
  FIELD_HANDLE (alignment, 5, 0);
  FIELD_TF (unknown_28, 16, 0);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECCCorridorFeatureCollection_items, i1)
      AEC_SUB (items[i1].item, AECCCorridorFeatureItem);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorBaseline)
  SUBCLASS (AECCCorridorBaseline)
  if (aecc_version >= 1106)
    {
      FIELD_HANDLE (unknown_18, 5, 0);
    }
  FIELD_HANDLE (alignment, 5, 0);
  FIELD_HANDLE (v_alignment, 5, 0);
  FIELD_BL (num_regions, 0);
  AEC_REPEAT (_obj->num_regions, regions, Dwg_AECCCorridorBaseline_regions, i1)
      AEC_SUB (regions[i1].region, AECCCorridorRegion);
  AEC_END_REPEAT (regions)
  FIELD_BL (num_cached_features, 0);
  AEC_REPEAT (_obj->num_cached_features, cached_features, Dwg_AECCCorridorBaseline_cached_features, i1)
      AEC_SUB (cached_features[i1].features, AECCCorridorFeatureCollection);
  AEC_END_REPEAT (cached_features)
  FIELD_B (unknown_60, 0);
  if (aecc_version >= 582)
    {
      if (aecc_version < 1032)
        {
          FIELD_B (unknown_61, 0);
        }
      else
        {
          FIELD_BL (unknown_80, 0);
        }
      FIELD_B (unknown_62, 0);
      if (aecc_version >= 678)
        {
          FIELD_T (unknown_68, 0);
        }
      if (aecc_version >= 751)
        {
          FIELD_TF (guid, 16, 0);
          if (aecc_version >= 843)
            {
              FIELD_BL (num_manually_added_stations, 0);
              if (aecc_static == 0)
                {
                  AEC_REPEAT (_obj->num_manually_added_stations, manually_added_stations, Dwg_AECCCorridorBaseline_manually_added_stations, i1)
                      if (aecc_corridor_guids)
                        {
                          FIELD_TF (manually_added_stations[i1].station_guid, 16, 0);
                        }
                      FIELD_BD (manually_added_stations[i1].station, 0);
                      FIELD_T (manually_added_stations[i1].description, 0);
                  AEC_END_REPEAT (manually_added_stations)
                }
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorFeatureStyle)
  SUBCLASS (AECCCorridorFeatureStyle)
  FIELD_T (unknown_18, 0);
  FIELD_B (unknown_20, 0);
  FIELD_B (is_connected, 0);
  FIELD_HANDLE (feature_line_style, 5, 0);
  if (aecc_version >= 751)
    {
      FIELD_BL (num_unknown_30, 0);
      AEC_T_VECTOR (unknown_30, num_unknown_30, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorPart)
  SUBCLASS (AECCCorridorPart)
  FIELD_BL (unknown_18, 0);
  if (aecc_version >= 929)
    {
      FIELD_BL (unknown_1c, 0);
      FIELD_T (unknown_28, 0);
      FIELD_BL (unknown_20, 0);
      FIELD_BL (num_items, 0);
      AEC_REPEAT (_obj->num_items, items, Dwg_AECCCorridorPart_items, i1)
          AEC_SUB (items[i1].item, AECCCorridorItem);
      AEC_END_REPEAT (items)
    }
  else
    {
      AEC_SUB (item_r1, AECCCorridorItem);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorSlopePattern_FeatureLineInfo)
  FIELD_BL (unknown_0, 0);
  FIELD_BL (unknown_4, 0);
  FIELD_T (unknown_8, 0);
  FIELD_B (unknown_10, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCCorridorSlopePattern)
  SUBCLASS (AECCCorridorSlopePattern)
  AEC_SUB (feature_line_18, AECCCorridorSlopePattern_FeatureLineInfo);
  AEC_SUB (feature_line_30, AECCCorridorSlopePattern_FeatureLineInfo);
  FIELD_B (unknown_48, 0);
  FIELD_B (unknown_49, 0);
  FIELD_HANDLE (unknown_50, 5, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_B (unknown_68, 0);
  FIELD_B (unknown_69, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbTreeNode)
  SUBCLASS (AeccDbTreeNode)
  AECC_VERSION (AECCDbTreeNode, 1);
  AEC_SUB (name, AECCSmartString);
  FIELD_T (description, 0);
  FIELD_BL (num_children, 0);
  AEC_REPEAT (_obj->num_children, children, Dwg_AECCDbTreeNode_children, i1)
      FIELD_HANDLE (children[i1].node, 2, 0);
      AEC_SUB (children[i1].name, AECCSmartString);
  AEC_END_REPEAT (children)
  FIELD_BL (num_ref_children, 0);
  AEC_REPEAT (_obj->num_ref_children, ref_children, Dwg_AECCDbTreeNode_ref_children, i1)
      FIELD_HANDLE (ref_children[i1].node, 4, 0);
      AEC_SUB (ref_children[i1].name, AECCSmartString);
  AEC_END_REPEAT (ref_children)
  if (aecc_version < 548)
    {
      AEC_SUB (properties_r1, AECCVariantArray);
    }
  else
    {
      FIELD_B (has_properties, 0);
      if (_obj->has_properties)
        {
          AEC_SUB (properties, AECCVariantArray);
          FIELD_B (has_attribute_tables, 0);
          if (_obj->has_attribute_tables)
            {
              FIELD_BL (num_attribute_tables, 0);
              AEC_REPEAT (_obj->num_attribute_tables, attribute_tables, Dwg_AECCDbTreeNode_attribute_tables, i1)
                  FIELD_BL (attribute_tables[i1].id, 0);
                  if ((_obj->attribute_tables[i1].id & 0x80000000) != 0)
                    {
                      FIELD_T (attribute_tables[i1].name, 0);
                    }
                  FIELD_T (attribute_tables[i1].class_name, 0);
                  FIELD_BL (attribute_tables[i1].num_rows, 0);
                  AEC_STREQ_FLAG (attribute_tables[i1].class_name_is_class_AeccAttributeTable_int_class_AcDbHardPointerId_, attribute_tables[i1].class_name, "class AeccAttributeTable<int,class AcDbHardPointerId>");
                  if (_obj->attribute_tables[i1].class_name_is_class_AeccAttributeTable_int_class_AcDbHardPointerId_)
                    {
                      AEC_REPEAT (_obj->attribute_tables[i1].num_rows, attribute_tables[i1].rows, Dwg_AECCDbTreeNode_rows, i2)
                          FIELD_BL (attribute_tables[i1].rows[i2].key, 0);
                          FIELD_HANDLE (attribute_tables[i1].rows[i2].value, 5, 0);
                      AEC_END_REPEAT (attribute_tables[i1].rows)
                    }
                  else
                    {
                      if (_obj->attribute_tables[i1].num_rows > 0)
                        {
                          AEC_UNSUPPORTED (AECCDbTreeNode, "AeccAttributeTable: rows of another table class");
                        }
                    }
              AEC_END_REPEAT (attribute_tables)
            }
        }
    }
  FIELD_BL (num_property_dependents, 0);
  AEC_REPEAT (_obj->num_property_dependents, property_dependents, Dwg_AECCDbTreeNode_property_dependents, i1)
      FIELD_BL (property_dependents[i1].id, 0);
      if (aecc_version >= 474 && (_obj->property_dependents[i1].id & 0x80000000) != 0)
        {
          FIELD_T (property_dependents[i1].name, 0);
        }
      FIELD_HANDLE (property_dependents[i1].node, 4, 0);
  AEC_END_REPEAT (property_dependents)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbXTreeNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbXTreeNode)
  FIELD_BL (num_references, 0);
  HANDLE_VECTOR (references, num_references, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStyle)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbStyle)
  AEC_REPEAT (2, display_comps, Dwg_AECCDbStyle_display_comps, i1)
      FIELD_BL (display_comps[i1].num_components, 0);
      AEC_REPEAT (_obj->display_comps[i1].num_components, display_comps[i1].components, Dwg_AECCDbStyle_components, i2)
          FIELD_BL (display_comps[i1].components[i2].id, 0);
          AEC_SUB (display_comps[i1].components[i2].component, AECDispCompEnt);
      AEC_END_REPEAT (display_comps[i1].components)
  AEC_END_REPEAT (display_comps)
  if (aecc_version >= 678)
    {
      AEC_REPEAT (2, display_comps_34, Dwg_AECCDbStyle_display_comps_34, i1)
          FIELD_BL (display_comps_34[i1].num_components, 0);
          AEC_REPEAT (_obj->display_comps_34[i1].num_components, display_comps_34[i1].components_34, Dwg_AECCDbStyle_components_34, i2)
              FIELD_BL (display_comps_34[i1].components_34[i2].id, 0);
              AEC_SUB (display_comps_34[i1].components_34[i2].component, AECDispCompEnt);
          AEC_END_REPEAT (display_comps_34[i1].components_34)
      AEC_END_REPEAT (display_comps_34)
    }
  AEC_REPEAT (2, display_hatches, Dwg_AECCDbStyle_display_hatches, i1)
      FIELD_BL (display_hatches[i1].num_hatches, 0);
      AEC_REPEAT (_obj->display_hatches[i1].num_hatches, display_hatches[i1].hatches, Dwg_AECCDbStyle_hatches, i2)
          FIELD_BL (display_hatches[i1].hatches[i2].id, 0);
          AEC_SUB (display_hatches[i1].hatches[i2].hatch, AECDispCompHatch);
      AEC_END_REPEAT (display_hatches[i1].hatches)
  AEC_END_REPEAT (display_hatches)
  if (aecc_version >= 678)
    {
      AEC_REPEAT (2, display_hatches_34, Dwg_AECCDbStyle_display_hatches_34, i1)
          FIELD_BL (display_hatches_34[i1].num_hatches, 0);
          AEC_REPEAT (_obj->display_hatches_34[i1].num_hatches, display_hatches_34[i1].hatches_34, Dwg_AECCDbStyle_hatches_34, i2)
              FIELD_BL (display_hatches_34[i1].hatches_34[i2].id, 0);
              AEC_SUB (display_hatches_34[i1].hatches_34[i2].hatch, AECDispCompHatch);
          AEC_END_REPEAT (display_hatches_34[i1].hatches_34)
      AEC_END_REPEAT (display_hatches_34)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignStnLabelsDlgTemplate)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbAlignStnLabelsDlgTemplate)
  FIELD_BL (num_labels, 0);
  AEC_REPEAT (_obj->num_labels, labels, Dwg_AECCDbAlignStnLabelsDlgTemplate_labels, i1)
      if (aecc_version >= 582)
        {
          FIELD_T (labels[i1].labeling_class, 0);
          AEC_SUB (labels[i1].properties, AECCVariantArray);
          FIELD_B (labels[i1].unknown_20, 0);
          if (aecc_version >= 678)
            {
              AEC_STREQ_FLAG (labels[i1].labeling_class_is_AeccDbAlignmentGeomPointLabeling, labels[i1].labeling_class, "AeccDbAlignmentGeomPointLabeling");
              if (_obj->labels[i1].labeling_class_is_AeccDbAlignmentGeomPointLabeling)
                {
                  FIELD_BL (labels[i1].num_geometry_point_types, 0);
                  FIELD_VECTOR (labels[i1].geometry_point_types, BL, labels[i1].num_geometry_point_types, 0);
                }
              else
                {
                  AEC_STREQ_FLAG (labels[i1].labeling_class_is_AeccDbAlignmentVAGeomPointLabeling, labels[i1].labeling_class, "AeccDbAlignmentVAGeomPointLabeling");
                  if (_obj->labels[i1].labeling_class_is_AeccDbAlignmentVAGeomPointLabeling)
                    {
                      FIELD_BL (labels[i1].num_geometry_point_types, 0);
                      FIELD_VECTOR (labels[i1].geometry_point_types, BL, labels[i1].num_geometry_point_types, 0);
                    }
                  else
                    {
                      AEC_STREQ_FLAG (labels[i1].labeling_class_is_AeccDbVAlignmentHAGeomPointLabeling, labels[i1].labeling_class, "AeccDbVAlignmentHAGeomPointLabeling");
                      if (_obj->labels[i1].labeling_class_is_AeccDbVAlignmentHAGeomPointLabeling)
                        {
                          FIELD_BL (labels[i1].num_geometry_point_types, 0);
                          FIELD_VECTOR (labels[i1].geometry_point_types, BL, labels[i1].num_geometry_point_types, 0);
                        }
                      else
                        {
                          AEC_STREQ_FLAG (labels[i1].labeling_class_is_AeccDbAlignmentSuperelevationLabeling, labels[i1].labeling_class, "AeccDbAlignmentSuperelevationLabeling");
                          if (_obj->labels[i1].labeling_class_is_AeccDbAlignmentSuperelevationLabeling)
                            {
                              FIELD_BL (labels[i1].num_geometry_point_types, 0);
                              FIELD_VECTOR (labels[i1].geometry_point_types, BL, labels[i1].num_geometry_point_types, 0);
                            }
                          else
                            {
                              AEC_STREQ_FLAG (labels[i1].labeling_class_is_AeccDbAlignmentCantLabeling, labels[i1].labeling_class, "AeccDbAlignmentCantLabeling");
                              if (_obj->labels[i1].labeling_class_is_AeccDbAlignmentCantLabeling)
                                {
                                  FIELD_BL (labels[i1].num_geometry_point_types, 0);
                                  FIELD_VECTOR (labels[i1].geometry_point_types, BL, labels[i1].num_geometry_point_types, 0);
                                }
                            }
                        }
                    }
                }
            }
          FIELD_BL (labels[i1].unknown_40, 0);
        }
      else
        {
          FIELD_BL (labels[i1].labeling_type, 0);
          AEC_SUB (labels[i1].unknown_name, AECCSmartString);
          FIELD_HANDLE (labels[i1].label_style, 5, 0);
          FIELD_B (labels[i1].unknown_b1, 0);
          FIELD_B (labels[i1].unknown_b2, 0);
          FIELD_BD (labels[i1].unknown_bd1, 0);
          FIELD_BD (labels[i1].unknown_bd2, 0);
          FIELD_BD (labels[i1].increment, 0);
          FIELD_BL (labels[i1].unknown_enum, 0);
          FIELD_BD (labels[i1].unknown_bd3, 0);
          FIELD_BD (labels[i1].unknown_bd4, 0);
          FIELD_BL (labels[i1].unknown_40, 0);
          FIELD_B (labels[i1].unknown_b3, 0);
          FIELD_B (labels[i1].unknown_b4, 0);
        }
  AEC_END_REPEAT (labels)
  if (aecc_version > 360 && aecc_version < 582)
    {
      FIELD_BL (num_labels_r1, 0);
      AEC_REPEAT (_obj->num_labels_r1, labels_r1, Dwg_AECCDbAlignStnLabelsDlgTemplate_labels_r1, i1)
          FIELD_BL (labels_r1[i1].labeling_type, 0);
          AEC_SUB (labels_r1[i1].unknown_name, AECCSmartString);
          FIELD_HANDLE (labels_r1[i1].label_style, 5, 0);
          FIELD_B (labels_r1[i1].unknown_b1, 0);
          FIELD_B (labels_r1[i1].unknown_b2, 0);
          FIELD_BD (labels_r1[i1].unknown_bd1, 0);
          FIELD_BD (labels_r1[i1].unknown_bd2, 0);
          FIELD_BD (labels_r1[i1].increment, 0);
          FIELD_BL (labels_r1[i1].unknown_enum, 0);
          FIELD_BD (labels_r1[i1].unknown_bd3, 0);
          FIELD_BD (labels_r1[i1].unknown_bd4, 0);
          FIELD_B (labels_r1[i1].unknown_b3, 0);
          FIELD_B (labels_r1[i1].unknown_b4, 0);
      AEC_END_REPEAT (labels_r1)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbEntity)
  AEC_BASE (AECDbEntity);
  SUBCLASS (AeccDbEntity)
  AECC_VERSION (AECCDbEntity, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFeature)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbFeature)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignment)
  AEC_BASE (AECCDbFeature);
  SUBCLASS (AeccDbAlignment)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabeling)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAutoFeatureLabeling)
  AEC_BASE (AECCDbLabeling);
  SUBCLASS (AeccDbAutoFeatureLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbAlignmentLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentCantLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentCantLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabel)
  AEC_BASE (AECCDbLabeling);
  SUBCLASS (AeccDbLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFeatureLabel)
  AEC_BASE (AECCDbLabel);
  SUBCLASS (AeccDbFeatureLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentCurveLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbAlignmentCurveLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentDesignCheckSet)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbAlignmentDesignCheckSet)
  FIELD_BL (num_design_checks, 0);
  AEC_REPEAT (_obj->num_design_checks, design_checks, Dwg_AECCDbAlignmentDesignCheckSet_design_checks, i1)
      FIELD_BL (design_checks[i1].unknown_0, 0);
      FIELD_B (design_checks[i1].unknown_4, 0);
      FIELD_HANDLE (design_checks[i1].unknown_8, 5, 0);
      FIELD_BL (design_checks[i1].unknown_10, 0);
      FIELD_BL (design_checks[i1].unknown_14, 0);
      FIELD_T (design_checks[i1].unknown_18, 0);
      FIELD_BL (design_checks[i1].unknown_20, 0);
  AEC_END_REPEAT (design_checks)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentDesignSpeedLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentDesignSpeedLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentGeomPointLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentGeomPointLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentIndexedPILabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbAlignmentIndexedPILabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentStationLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentStationLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentMinorStationLabeling)
  AEC_BASE (AECCDbAlignmentStationLabeling);
  SUBCLASS (AeccDbAlignmentMinorStationLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentPILabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbAlignmentPILabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentPILabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentPILabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentParcelNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbAlignmentParcelNode)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentSpiralLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbAlignmentSpiralLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentStaEquLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentStaEquLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbAlignmentStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentSuperelevationLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentSuperelevationLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbScheduleTable)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbAlignmentTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentTangentLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbAlignmentTangentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAlignmentVAGeomPointLabeling)
  AEC_BASE (AECCDbAlignmentLabeling);
  SUBCLASS (AeccDbAlignmentVAGeomPointLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAnnotation)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbAnnotation)
  FIELD_BL (unknown_140, 0);
  if (aecc_version >= 678)
    {
      FIELD_BL (unknown_144, 0);
    }
  FIELD_HANDLE (text_style, 5, 0);
  if (aec_version < 361)
    {
      FIELD_HANDLE (unknown_r1, 5, 0);
    }
  FIELD_BD (text_height, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (text_height_expr, AECCSmartString);
    }
  if ((_obj->unknown_140 & 0xfffffffc) == 0xfffc)
    {
      AEC_REPEAT (7, unknown_160, Dwg_AECCDbAnnotation_unknown_160, i1)
          FIELD_BL (unknown_160[i1].unknown_0, 0);
          FIELD_BL (unknown_160[i1].unknown_4, 0);
          FIELD_T (unknown_160[i1].unknown_8, 0);
      AEC_END_REPEAT (unknown_160)
    }
  FIELD_BL (unknown_178, 0);
  FIELD_HANDLE (label_style_collector, 5, 0);
  FIELD_BL (overridden_flags, 0);
  FIELD_BL (overridden_flags2, 0);
  FIELD_BL (locked_flags, 0);
  FIELD_BL (locked_flags2, 0);
  FIELD_B (collector_visibility, 0);
  FIELD_B (visibility, 0);
  if (aec_version > 466)
    {
      FIELD_B (background_mask, 0);
    }
  FIELD_B (tag_display_mode, 0);
  AEC_SUB (anchor_component, AECCSmartString);
  FIELD_BL (anchor_point, 0);
  FIELD_BL (orientation_reference, 0);
  FIELD_BL (forced_insertion, 0);
  if (aecc_version < 751)
    {
      FIELD_B (force_inside_curve_b, 0);
    }
  else
    {
      FIELD_BL (force_inside_curve, 0);
    }
  FIELD_BL (comp_layout_mode, 0);
  FIELD_BL (plan_readable, 0);
  FIELD_BD (readability_bias, 0);
  FIELD_B (flip_anchors_with_text, 0);
  FIELD_BD (x_offset, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (x_offset_expr, AECCSmartString);
    }
  FIELD_BD (y_offset, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (y_offset_expr, AECCSmartString);
    }
  FIELD_B (border_visibility, 0);
  FIELD_BD (border_gap, 0);
  FIELD_B (leader_visibility, 0);
  FIELD_B (unknown_201, 0);
  FIELD_B (leader_type, 0);
  FIELD_B (unknown_208, 0);
  FIELD_BD (leader_arrow_head_size, 0);
  FIELD_HANDLE (leader_arrow_head_style, 5, 0);
  FIELD_CMC (color, 0);
  FIELD_HANDLE (layer, 5, 0);
  FIELD_HANDLE (linetype, 5, 0);
  FIELD_BL (lineweight, 0);
  FIELD_CMC (border_color, 0);
  FIELD_HANDLE (border_linetype, 5, 0);
  FIELD_BL (border_lineweight, 0);
  FIELD_BL (border_type, 0);
  FIELD_CMC (leader_color, 0);
  FIELD_HANDLE (leader_linetype, 5, 0);
  FIELD_BL (leader_lineweight, 0);
  FIELD_BL (leader_attachment, 0);
  FIELD_BL (num_unknown_2b8, 0);
  HANDLE_VECTOR (unknown_2b8, num_unknown_2b8, 4, 0);
  AEC_SUB (unknown_2d0, AECCVariantArray);
  FIELD_BL (class_overridden_flags, 0);
  FIELD_BL (class_locked_flags, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGeo_aec)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbGeo_aec)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGeo)
  AEC_BASE (AECCDbGeo_aec);
  SUBCLASS (AeccDbGeo)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePart)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbPressurePart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAppurtenance)
  AEC_BASE (AECCDbPressurePart);
  SUBCLASS (AeccDbAppurtenance)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePartLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbPressurePartLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAppurtenanceLabel)
  AEC_BASE (AECCDbPressurePartLabel);
  SUBCLASS (AeccDbAppurtenanceLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePartProfileLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbPressurePartProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAppurtenanceProfileLabel)
  AEC_BASE (AECCDbPressurePartProfileLabel);
  SUBCLASS (AeccDbAppurtenanceProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAppurtenanceStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbAppurtenanceStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAssembly)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbAssembly)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAssemblyStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbAssemblyStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFeatureLine)
  AEC_BASE (AECCDbFeature);
  SUBCLASS (AeccDbFeatureLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAutoCorridorFeatureLine)
  AEC_BASE (AECCDbFeatureLine);
  SUBCLASS (AeccDbAutoCorridorFeatureLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbAutoFeatureLine)
  AEC_BASE (AECCDbFeatureLine);
  SUBCLASS (AeccDbAutoFeatureLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbBandStyleSetData)
  SUBCLASS (AECCDbBandStyleSetData)
  FIELD_HANDLE (band_style, 5, 0);
  FIELD_BD (gap, 0);
  FIELD_BL (flags, 0);
  if (aecc_version >= 122)
    {
      FIELD_BD (weeding, 0);
      if (aecc_version >= 400)
        {
          FIELD_HANDLE (data_source, 4, 0);
        }
    }
  if (aecc_version >= 405 && aecc_version < 452)
    {
      FIELD_B (is_label_end_offset, 0);
    }
  if (aecc_version >= 729)
    {
      FIELD_BL (stagger_labels, 0);
      FIELD_BD (stagger_line_height, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbBuildingElementCol)
  SUBCLASS (AeccDbBuildingElementCol)
  AECC_VERSION (AECCDbBuildingElementCol, 1);
  FIELD_T (unknown_18, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_BL (unknown_48, 0);
  FIELD_T (unknown_20, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_T (unknown_28, 0);
  FIELD_T (unknown_30, 0);
  FIELD_BL (num_doors, 0);
  AEC_REPEAT (_obj->num_doors, doors, Dwg_AECCDbBuildingElementCol_doors, i1)
      FIELD_T (doors[i1].unknown_8, 0);
      FIELD_T (doors[i1].unknown_c, 0);
      FIELD_T (doors[i1].unknown_10, 0);
      FIELD_BL (doors[i1].num_unknown_18, 0);
      HANDLE_VECTOR (doors[i1].unknown_18, doors[i1].num_unknown_18, 5, 0);
      FIELD_B (doors[i1].unknown_30, 0);
      FIELD_B (doors[i1].unknown_31, 0);
  AEC_END_REPEAT (doors)
  FIELD_BL (num_floors, 0);
  AEC_REPEAT (_obj->num_floors, floors, Dwg_AECCDbBuildingElementCol_floors, i1)
      FIELD_T (floors[i1].unknown_8, 0);
      FIELD_T (floors[i1].unknown_c, 0);
      FIELD_T (floors[i1].unknown_10, 0);
      FIELD_BL (floors[i1].num_unknown_18, 0);
      HANDLE_VECTOR (floors[i1].unknown_18, floors[i1].num_unknown_18, 5, 0);
      FIELD_BD (floors[i1].unknown_30, 0);
  AEC_END_REPEAT (floors)
  FIELD_BL (num_roofs, 0);
  AEC_REPEAT (_obj->num_roofs, roofs, Dwg_AECCDbBuildingElementCol_roofs, i1)
      FIELD_T (roofs[i1].unknown_8, 0);
      FIELD_T (roofs[i1].unknown_c, 0);
      FIELD_T (roofs[i1].unknown_10, 0);
      FIELD_BL (roofs[i1].num_unknown_18, 0);
      HANDLE_VECTOR (roofs[i1].unknown_18, roofs[i1].num_unknown_18, 5, 0);
      FIELD_BD (roofs[i1].unknown_30, 0);
      FIELD_BD (roofs[i1].unknown_38, 0);
      FIELD_T (roofs[i1].unknown_40, 0);
  AEC_END_REPEAT (roofs)
  FIELD_BL (num_utility_connections, 0);
  AEC_REPEAT (_obj->num_utility_connections, utility_connections, Dwg_AECCDbBuildingElementCol_utility_connections, i1)
      FIELD_T (utility_connections[i1].unknown_8, 0);
      FIELD_T (utility_connections[i1].unknown_10, 0);
      FIELD_T (utility_connections[i1].unknown_18, 0);
      FIELD_3BD (utility_connections[i1].unknown_20, 0);
  AEC_END_REPEAT (utility_connections)
  FIELD_RC (unknown_e8, 0);
  FIELD_T (unknown_38, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbBuildingSite)
  AEC_BASE (AECDbMvBlockRef);
  SUBCLASS (AeccDbBuildingSite)
  AECC_VERSION (AECCDbBuildingSite, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbBuildingSiteStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbBuildingSiteStyle)
  FIELD_HANDLE (marker_style, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCFDBBoundedVolume)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbCFDBBoundedVolume)
  if (aecc_version > 906)
    {
      FIELD_BL (entry_id, 0);
      FIELD_BL (modified_count, 0);
      FIELD_T (unknown_b8, 0);
      FIELD_HANDLE (unknown_c0, 5, 0);
      FIELD_HANDLE (unknown_c8, 5, 0);
      FIELD_B (unknown_100, 0);
      FIELD_BD (unknown_d0, 0);
      FIELD_BD (unknown_d8, 0);
      FIELD_BD (unknown_e0, 0);
      FIELD_BD (unknown_e8, 0);
      FIELD_B (unknown_101, 0);
      FIELD_BD (unknown_f0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCFDBData)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbCFDBData)
  if (aecc_version > 906)
    {
      FIELD_BL (unknown_b8, 0);
      FIELD_BL (next_volume_set_id, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCFDBVolumeSet)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbCFDBVolumeSet)
  if (aecc_version > 906)
    {
      FIELD_BL (entry_id, 0);
      FIELD_T (set_name, 0);
      FIELD_BL (next_volume_surface_id, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCFDBVolumeSurface)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbCFDBVolumeSurface)
  if (aecc_version > 906)
    {
      FIELD_BL (entry_id, 0);
      FIELD_BL (modified_count, 0);
      FIELD_BL (next_bounded_volume_id, 0);
      FIELD_HANDLE (volume_surface, 5, 0);
      FIELD_B (unknown_d0, 0);
      FIELD_BD (unknown_d8, 0);
      FIELD_BD (unknown_e0, 0);
      FIELD_B (unknown_e8, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCSVGrid)
  SUBCLASS (AeccDbCSVGrid)
  AECC_VERSION (AECCDbCSVGrid, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewportConfig)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbViewportConfig)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCSVViewportConfig)
  AEC_BASE (AECCDbViewportConfig);
  SUBCLASS (AeccDbCSVViewportConfig)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileBandLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCantBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AeccDbCantBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCantDiagram)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbCantDiagram)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCatchmentArea)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbCatchmentArea)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCatchmentAreaGroup)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbCatchmentAreaGroup)
  FIELD_BL (num_catchment_areas, 0);
  HANDLE_VECTOR (catchment_areas, num_catchment_areas, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCatchmentAreaGroups)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbCatchmentAreaGroups)
  if (aecc_version >= 905)
    {
      FIELD_BL (num_groups, 0);
      AEC_REPEAT (_obj->num_groups, groups, Dwg_AECCDbCatchmentAreaGroups_groups, i1)
          if (aecc_version >= 922 && aecc_version <= 925)
            {
              FIELD_HANDLE (groups[i1].group_owned, 2, 0);
            }
          else
            {
              FIELD_HANDLE (groups[i1].group, 5, 0);
            }
      AEC_END_REPEAT (groups)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCatchmentAreaLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbCatchmentAreaLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCatchmentAreaStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbCatchmentAreaStyle)
  FIELD_BL (unknown_1, 0);
  FIELD_BL (unknown_2, 0);
  FIELD_HANDLE (unknown_h1, 5, 0);
  FIELD_HANDLE (unknown_h2, 5, 0);
  FIELD_HANDLE (unknown_h3, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCivilViewportConfig)
  AEC_BASE (AECCDbViewportConfig);
  SUBCLASS (AeccDbCivilViewportConfig)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbClassFolderNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbClassFolderNode)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbClassNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbClassNode)
  FIELD_T (unknown_d8, 0);
  if (aecc_version >= 1106)
    {
      FIELD_HANDLE (unknown_e0, 3, 0);
    }
  if (aecc_version <= 360)
    {
      FIELD_BL (num_unknown_r1, 0);
      FIELD_VECTOR (unknown_r1, BL, num_unknown_r1, 0);
      FIELD_BL (unknown_r1_bl, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCogoBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AeccDbCogoBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCogoPoint)
  SUBCLASS (AeccDbCogoPoint)
  AECC_VERSION (AECCDbCogoPoint, 1);
  FIELD_BL (index, 0);
  FIELD_B (is_nested, 0);
  FIELD_B (has_properties, 0);
  if (_obj->has_properties)
    {
      AEC_SUB (properties, AECCVariantArray);
      FIELD_B (unknown_40, 0);
      FIELD_BL (num_label_overrides, 0);
      AEC_REPEAT (_obj->num_label_overrides, label_overrides, Dwg_AECCDbCogoPoint_label_overrides, i1)
          FIELD_BL (label_overrides[i1].unknown_0, 0);
          FIELD_3BD (label_overrides[i1].unknown_8, 0);
      AEC_END_REPEAT (label_overrides)
    }
  if (aecc_version >= 679)
    {
      FIELD_BL (num_projection_point_on_graph, 0);
      AEC_REPEAT (_obj->num_projection_point_on_graph, projection_point_on_graph, Dwg_AECCDbCogoPoint_projection_point_on_graph, i1)
          AEC_SUB (projection_point_on_graph[i1].item, AECCProjectionInfo);
      AEC_END_REPEAT (projection_point_on_graph)
      FIELD_BL (num_unknown_a0, 0);
      AEC_REPEAT (_obj->num_unknown_a0, unknown_a0, Dwg_AECCDbCogoPoint_unknown_a0, i1)
          AEC_SUB (unknown_a0[i1].item, AECCProjectionInfo);
      AEC_END_REPEAT (unknown_a0)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCorridor)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbCorridor)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCorridorStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbCorridorStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPartProfileLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbPartProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeProfileLabelBase)
  AEC_BASE (AECCDbPartProfileLabel);
  SUBCLASS (AeccDbPipeProfileLabelBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCrossingPipeProfileLabel)
  AEC_BASE (AECCDbPipeProfileLabelBase);
  SUBCLASS (AeccDbCrossingPipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipeProfileLabelBase)
  AEC_BASE (AECCDbPressurePartProfileLabel);
  SUBCLASS (AeccDbPressurePipeProfileLabelBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCrossingPressurePipeProfileLabel)
  AEC_BASE (AECCDbPressurePipeProfileLabelBase);
  SUBCLASS (AeccDbCrossingPressurePipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbCurveScheduleTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbCurveScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDictRecord)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AeccDbDictRecord)
  AECC_VERSION (AECCDbDictRecord, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRep)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccDbDispRep)
  AECC_VERSION (AECCDbDispRep, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAppurtenance)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAppurtenance)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAppurtenanceCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAppurtenanceCSV)
  AECC_VERSION (AECCDbDispRepAppurtenanceCSV, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoCorridorFeatureLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoCorridorFeatureLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoCorridorFeatureLineProfile)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoCorridorFeatureLineProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoCorridorFeatureLineSection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoCorridorFeatureLineSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoFeatureLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoFeatureLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoFeatureLineCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoFeatureLineCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoFeatureLineProfile)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoFeatureLineProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepAutoFeatureLineSection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepAutoFeatureLineSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepBSUtilConnector)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepBSUtilConnector)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepBuildingSite)
  AEC_BASE (AECDbDispRepMvBlockRef);
  SUBCLASS (AeccDbDispRepBuildingSite)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepCSVStationSlider)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepCSVStationSlider)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSuperelevationDiagram)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSuperelevationDiagram)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepCantDiagram)
  AEC_BASE (AECCDbDispRepSuperelevationDiagram);
  SUBCLASS (AeccDbDispRepCantDiagram)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepCatchmentArea)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepCatchmentArea)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepFeatureLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepFeatureLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepFeatureLineCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepFeatureLineCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepFeatureLineProfile)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepFeatureLineProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepFeatureLineSection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepFeatureLineSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepFitting)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepFitting)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepFittingCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepFittingCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGrading)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepGrading)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGraph)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepGraph)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGraphCrossSection)
  AEC_BASE (AECCDbDispRepGraph);
  SUBCLASS (AeccDbDispRepGraphCrossSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGraphMassHaulView)
  AEC_BASE (AECCDbDispRepGraph);
  SUBCLASS (AeccDbDispRepGraphMassHaulView)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGraphProfile)
  AEC_BASE (AECCDbDispRepGraph);
  SUBCLASS (AeccDbDispRepGraphProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGraphProfileNetworkPart)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepGraphProfileNetworkPart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepGraphProfilePressurePart)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepGraphProfilePressurePart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepHydroRegion)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepHydroRegion)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepInterference)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepInterference)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepInterferenceCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepInterferenceCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepInterferenceCheck)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepInterferenceCheck)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepIntersection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepIntersection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepMassHaulLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepMassHaulLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepMatchLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepMatchLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepMaterialSection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepMaterialSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepNetwork)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepPipe)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepPipe)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepPipeCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepPipeCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepPressurePartCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepPressurePartCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepPressurePipe)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepPressurePipe)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepPressurePipeCSV)
  AEC_BASE (AECCDbDispRepPressurePartCSV);
  SUBCLASS (AeccDbDispRepPressurePipeCSV)
  AECC_VERSION (AECCDbDispRepPressurePipeCSV, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepPressurePipeNetwork)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepPressurePipeNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepProfileCrossing)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepProfileCrossing)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepProfileProjection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepProfileProjection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepQuantityTakeoffAggregateTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepQuantityTakeoffAggregateTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepRehabWarningMarker)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepRehabWarningMarker)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSampleLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSampleLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSampleLineGroup)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSampleLineGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSectionCorridor)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSectionCorridor)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSectionPipeNetwork)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSectionPipeNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSectionPressurePipeNetwork)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSectionPressurePipeNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSectionProjection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSectionProjection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSectionViewQuantityTakeoffTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSectionViewQuantityTakeoffTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSheet)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSheet)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepStructure)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepStructure)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepStructureCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepStructureCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSurface)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSurface)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSurfaceGrid)
  AEC_BASE (AECCDbDispRepSurface);
  SUBCLASS (AeccDbDispRepSurfaceGrid)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSurfaceGridCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSurfaceGridCSV)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSurfaceTin)
  AEC_BASE (AECCDbDispRepSurface);
  SUBCLASS (AeccDbDispRepSurfaceTin)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepSurfaceTinCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepSurfaceTinCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepVAlignment)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepVAlignment)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepVAlignmentCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepVAlignmentCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDispRepViewFrame)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbDispRepViewFrame)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbDistanceBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AeccDbDistanceBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbExternalDataReference)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbExternalDataReference)
  FIELD_T (database_name, 0);
  FIELD_T (table_name, 0);
  FIELD_T (index_column, 0);
  FIELD_T (value_column, 0);
  FIELD_B (uses_security, 0);
  FIELD_T (username, 0);
  AEC_SUB (password, AECCBinaryData);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbExternalDataReferencesNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbExternalDataReferencesNode)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFace)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbFace)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFaceScheduleTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbFaceScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFeatureLineStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbFeatureLineStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCFeatureLabelTraits)
  SUBCLASS (AECCFeatureLabelTraits)
  FIELD_BD (parameter, 0);
  FIELD_BL (line_number, 0);
  FIELD_B (unknown_24, 0);
  FIELD_RC (is_flipped, 0);
  FIELD_HANDLE (label_style, 5, 0);
  FIELD_3BD (unknown_30, 0);
  if (aecc_version > 360)
    {
      FIELD_BL (id, 0);
    }
  FIELD_BL (unknown_4c, 0);
  FIELD_BL (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteItem)
  SUBCLASS (AECCSiteItem)
  AEC_SUB (label_traits, AECCFeatureLabelTraits);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteItemElevation)
  AEC_BASE (AECCSiteItem);
  SUBCLASS (AECCSiteItemElevation)
  FIELD_BD (elevation, 0);
  if (aecc_version >= 1214)
    {
      FIELD_B (unknown_30, 0);
      FIELD_BD (unknown_38, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteItemGradingCriteria)
  AEC_BASE (AECCSiteItem);
  SUBCLASS (AECCSiteItemGradingCriteria)
  FIELD_HANDLE (grading_criteria, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteFeature_Item)
  FIELD_BL (type, 0);
  if (_obj->type == 0xf || _obj->type == 0x18)
    {
      AEC_SUB (item, AECCSiteItem);
    }
  if (_obj->type == 0x15)
    {
      AEC_SUB (elevation, AECCSiteItemElevation);
    }
  if (_obj->type == 0x16)
    {
      AEC_SUB (grading_criteria, AECCSiteItemGradingCriteria);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteGradingBase)
  SUBCLASS (AECCSiteGradingBase)
  if (aecc_version > 360)
    {
      FIELD_BL (id, 0);
    }
  FIELD_BL (unknown_20, 0);
  FIELD_BD (angle, 0);
  if (aecc_version < 361 && _obj->unknown_20 == 0x104)
    {
      FIELD_BL (unknown_r1_a, 0);
      FIELD_BD (unknown_r1_b, 0);
      FIELD_BL (unknown_r1_c, 0);
      FIELD_B (unknown_r1_d, 0);
      FIELD_RC (unknown_r1_e, 0);
      FIELD_HANDLE (unknown_r1_f, 5, 0);
      FIELD_3BD (unknown_r1_g, 0);
      FIELD_BL (unknown_r1_h, 0);
    }
  FIELD_BL (item_id1, 0);
  FIELD_BL (item_id2, 0);
  FIELD_BL (daylight_line1_id, 0);
  FIELD_HANDLE (daylight_line1_feature_id, 4, 0);
  FIELD_BL (daylight_line2_id, 0);
  FIELD_HANDLE (daylight_line2_feature_id, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteGradingPart)
  AEC_BASE (AECCSiteGradingBase);
  SUBCLASS (AECCSiteGradingPart)
  FIELD_HANDLE (projection_line1_feature_id, 4, 0);
  FIELD_BL (projection_line1_id, 0);
  FIELD_HANDLE (projection_line2_feature_id, 4, 0);
  FIELD_BL (projection_line2_id, 0);
  FIELD_BL (is_cut, 0);
  AEC_UNSUPPORTED (AECCSiteGradingPart, "ModelerData");
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteGrading)
  AEC_BASE (AECCSiteGradingBase);
  SUBCLASS (AECCSiteGrading)
  FIELD_HANDLE (grading_fill_style, 5, 0);
  FIELD_HANDLE (grading_cut_style, 5, 0);
  FIELD_HANDLE (grading_group, 5, 0);
  FIELD_BL (unknown_70, 0);
  FIELD_BL (unknown_74, 0);
  FIELD_BL (first_part_id, 0);
  if (aecc_version >= 582)
    {
      FIELD_HANDLE (base_grading, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteFeature_Grading)
  FIELD_BL (type, 0);
  if (_obj->type == 0 || _obj->type == 5)
    {
      AEC_SUB (base_, AECCSiteGradingBase);
    }
  if (_obj->type == 1)
    {
      AEC_SUB (part, AECCSiteGradingPart);
    }
  if (_obj->type == 2)
    {
      AEC_SUB (grading, AECCSiteGrading);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteEdge)
  SUBCLASS (AECCSiteEdge)
  FIELD_BL (type, 0);
  FIELD_BL (flags, 0);
  FIELD_BL (point_id, 0);
  FIELD_BL (left_face, 0);
  FIELD_BL (right_face, 0);
  if (_obj->type == 1)
    {
      FIELD_BD (bulge, 0);
      FIELD_BL (unknown_38, 0);
      if (_obj->unknown_38 == 1)
        {
          FIELD_2RD (unknown_40, 0);
        }
      if (_obj->unknown_38 == 2)
        {
          FIELD_BD (unknown_50, 0);
          FIELD_BL (unknown_58, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteFeature_Sub)
  FIELD_BL (type, 0);
  if (_obj->type != 2)
    {
      FIELD_BL (id, 0);
      FIELD_HANDLE (object_id, 4, 0);
      FIELD_HANDLE (unknown_28, 4, 0);
      FIELD_BL (flags, 0);
      FIELD_BL (num_edges, 0);
      FIELD_BL (unknown_34, 0);
      AEC_REPEAT (_obj->num_edges, edges, Dwg_AECCSiteFeature_Sub_edges, i1)
          AEC_SUB (edges[i1].edge, AECCSiteEdge);
      AEC_END_REPEAT (edges)
      if (aecc_version < 361)
        {
          FIELD_BL (num_items_r1, 0);
          AEC_REPEAT (_obj->num_items_r1, items_r1, Dwg_AECCSiteFeature_Sub_items_r1, i1)
              AEC_SUB (items_r1[i1].item, AECCSiteFeature_Item);
          AEC_END_REPEAT (items_r1)
        }
      else
        {
          FIELD_BL (num_item_ids, 0);
          FIELD_VECTOR (item_ids, BL, num_item_ids, 0);
        }
      FIELD_BL (num_unknown_68, 0);
      FIELD_VECTOR (unknown_68, BL, num_unknown_68, 0);
      if (aecc_version < 361)
        {
          FIELD_BL (num_gradings_r1, 0);
          AEC_REPEAT (_obj->num_gradings_r1, gradings_r1, Dwg_AECCSiteFeature_Sub_gradings_r1, i1)
              AEC_SUB (gradings_r1[i1].grading, AECCSiteFeature_Grading);
          AEC_END_REPEAT (gradings_r1)
        }
      else
        {
          FIELD_BL (num_grading_ids, 0);
          FIELD_VECTOR (grading_ids, BL, num_grading_ids, 0);
        }
      FIELD_BL (unknown_98, 0);
      if (_obj->unknown_98 == 1)
        {
          FIELD_BL (unknown_9c, 0);
          FIELD_BL (unknown_a0, 0);
          FIELD_BL (num_sub_features, 0);
          AEC_REPEAT (_obj->num_sub_features, sub_features, Dwg_AECCSiteFeature_Sub_sub_features, i1)
              AEC_UNSUPPORTED (AECCSiteFeature_Sub, "AECCSiteFeature nested too deep");
          AEC_END_REPEAT (sub_features)
        }
      if ((_obj->flags & 0x8000) != 0)
        {
          FIELD_BL (unknown_a4, 0);
          FIELD_2RD (unknown_a8, 0);
          FIELD_2RD (unknown_b8, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteFeature)
  SUBCLASS (AECCSiteFeature)
  FIELD_BL (type, 0);
  if (_obj->type != 2)
    {
      FIELD_BL (id, 0);
      FIELD_HANDLE (object_id, 4, 0);
      FIELD_HANDLE (unknown_28, 4, 0);
      FIELD_BL (flags, 0);
      FIELD_BL (num_edges, 0);
      FIELD_BL (unknown_34, 0);
      AEC_REPEAT (_obj->num_edges, edges, Dwg_AECCSiteFeature_edges, i1)
          AEC_SUB (edges[i1].edge, AECCSiteEdge);
      AEC_END_REPEAT (edges)
      if (aecc_version < 361)
        {
          FIELD_BL (num_items_r1, 0);
          AEC_REPEAT (_obj->num_items_r1, items_r1, Dwg_AECCSiteFeature_items_r1, i1)
              AEC_SUB (items_r1[i1].item, AECCSiteFeature_Item);
          AEC_END_REPEAT (items_r1)
        }
      else
        {
          FIELD_BL (num_item_ids, 0);
          FIELD_VECTOR (item_ids, BL, num_item_ids, 0);
        }
      FIELD_BL (num_unknown_68, 0);
      FIELD_VECTOR (unknown_68, BL, num_unknown_68, 0);
      if (aecc_version < 361)
        {
          FIELD_BL (num_gradings_r1, 0);
          AEC_REPEAT (_obj->num_gradings_r1, gradings_r1, Dwg_AECCSiteFeature_gradings_r1, i1)
              AEC_SUB (gradings_r1[i1].grading, AECCSiteFeature_Grading);
          AEC_END_REPEAT (gradings_r1)
        }
      else
        {
          FIELD_BL (num_grading_ids, 0);
          FIELD_VECTOR (grading_ids, BL, num_grading_ids, 0);
        }
      FIELD_BL (unknown_98, 0);
      if (_obj->unknown_98 == 1)
        {
          FIELD_BL (unknown_9c, 0);
          FIELD_BL (unknown_a0, 0);
          FIELD_BL (num_sub_features, 0);
          AEC_REPEAT (_obj->num_sub_features, sub_features, Dwg_AECCSiteFeature_sub_features, i1)
              AEC_SUB (sub_features[i1].feature, AECCSiteFeature_Sub);
          AEC_END_REPEAT (sub_features)
        }
      if ((_obj->flags & 0x8000) != 0)
        {
          FIELD_BL (unknown_a4, 0);
          FIELD_2RD (unknown_a8, 0);
          FIELD_2RD (unknown_b8, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteFace)
  SUBCLASS (AECCSiteFace)
  FIELD_BL (id, 0);
  FIELD_BL (unknown_1c, 0);
  FIELD_HANDLE (parcel, 4, 0);
  FIELD_HANDLE (grading, 4, 0);
  FIELD_BL (unknown_30, 0);
  FIELD_BL (num_contours, 0);
  AEC_REPEAT (_obj->num_contours, contours, Dwg_AECCSiteFace_contours, i1)
      FIELD_BL (contours[i1].unknown_0, 0);
      FIELD_BL (contours[i1].unknown_4, 0);
  AEC_END_REPEAT (contours)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSiteNode)
  SUBCLASS (AECCSiteNode)
  FIELD_BL (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
  FIELD_BL (sub_entry_data_type, 0);
  if (aecc_version > 360)
    {
      FIELD_BL (unknown_24, 0);
      FIELD_BL (num_items, 0);
      AEC_REPEAT (_obj->num_items, items, Dwg_AECCSiteNode_items, i1)
          FIELD_BL (items[i1].id, 0);
          AEC_SUB (items[i1].item, AECCSiteFeature_Item);
      AEC_END_REPEAT (items)
      FIELD_BL (unknown_58, 0);
      FIELD_BL (num_gradings, 0);
      AEC_REPEAT (_obj->num_gradings, gradings, Dwg_AECCSiteNode_gradings, i1)
          FIELD_BL (gradings[i1].id, 0);
          AEC_SUB (gradings[i1].grading, AECCSiteFeature_Grading);
      AEC_END_REPEAT (gradings)
    }
  FIELD_BL (unknown_90, 0);
  FIELD_BL (unknown_94, 0);
  FIELD_BL (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AECCSiteNode_points, i1)
      FIELD_BL (points[i1].id, 0);
      FIELD_3BD (points[i1].point, 0);
      if (aecc_version >= 1214)
        {
          FIELD_B (points[i1].unknown_20, 0);
          FIELD_BD (points[i1].unknown_28, 0);
        }
  AEC_END_REPEAT (points)
  FIELD_BL (unknown_c8, 0);
  FIELD_BL (unknown_cc, 0);
  FIELD_BL (num_features, 0);
  AEC_REPEAT (_obj->num_features, features, Dwg_AECCSiteNode_features, i1)
      AEC_SUB (features[i1].feature, AECCSiteFeature);
  AEC_END_REPEAT (features)
  FIELD_BL (unknown_e8, 0);
  FIELD_BL (num_faces, 0);
  AEC_REPEAT (_obj->num_faces, faces, Dwg_AECCSiteNode_faces, i1)
      AEC_SUB (faces[i1].face, AECCSiteFace);
  AEC_END_REPEAT (faces)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFeatureStyle)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbFeatureStyle)
  AEC_SUB (site, AECCSiteNode);
  if (aecc_version >= 678)
    {
      FIELD_BL (num_unknown_c0, 0);
      HANDLE_VECTOR (unknown_c0, num_unknown_c0, 5, 0);
    }
  FIELD_BL (unknown_d8, 0);
  FIELD_BL (unknown_dc, 0);
  FIELD_BL (unknown_e0, 0);
  FIELD_BL (unknown_e4, 0);
  FIELD_BL (unknown_e8, 0);
  FIELD_BL (unknown_ec, 0);
  FIELD_BL (unknown_f0, 0);
  FIELD_BL (unknown_f4, 0);
  FIELD_BL (unknown_f8, 0);
  FIELD_BL (unknown_fc, 0);
  FIELD_BL (unknown_100, 0);
  FIELD_BL (unknown_104, 0);
  FIELD_BL (num_unknown_108, 0);
  FIELD_VECTOR (unknown_108, BL, num_unknown_108, 0);
  FIELD_BL (num_unknown_120, 0);
  FIELD_VECTOR (unknown_120, BL, num_unknown_120, 0);
  FIELD_BL (num_unknown_138, 0);
  FIELD_VECTOR (unknown_138, BL, num_unknown_138, 0);
  FIELD_BL (num_unknown_150, 0);
  FIELD_VECTOR (unknown_150, BL, num_unknown_150, 0);
  FIELD_BL (num_unknown_168, 0);
  FIELD_VECTOR (unknown_168, BL, num_unknown_168, 0);
  FIELD_BL (num_unknown_180, 0);
  FIELD_VECTOR (unknown_180, BL, num_unknown_180, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFitting)
  AEC_BASE (AECCDbPressurePart);
  SUBCLASS (AeccDbFitting)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFittingLabel)
  AEC_BASE (AECCDbPressurePartLabel);
  SUBCLASS (AeccDbFittingLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFittingProfileLabel)
  AEC_BASE (AECCDbPressurePartProfileLabel);
  SUBCLASS (AeccDbFittingProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFittingStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbFittingStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFlowSegmentLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbFlowSegmentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbFormatManagerObject)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbFormatManagerObject)
  if (aecc_version <= 360)
    {
      AEC_SUB (unknown_r1, AECCSmartString);
    }
  FIELD_RC (file_type, 0);
  FIELD_T (format, 0);
  FIELD_T (unknown_c8, 0);
  FIELD_T (unknown_d0, 0);
  FIELD_T (unknown_d8, 0);
  FIELD_T (unknown_e0, 0);
  FIELD_B (unknown_e8, 0);
  FIELD_B (unknown_e9, 0);
  FIELD_B (unknown_ea, 0);
  FIELD_B (unknown_eb, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGeneralLabel)
  AEC_BASE (AECCDbLabel);
  SUBCLASS (AeccDbGeneralLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGrading)
  AEC_BASE (AECCDbFace);
  SUBCLASS (AeccDbGrading)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGradingCriteria)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGradingCriteria)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGradingCriteriaSet)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGradingCriteriaSet)
  FIELD_BL (num_criteria, 0);
  HANDLE_VECTOR (criteria, num_criteria, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGradingGroup)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbGradingGroup)
  FIELD_HANDLE (owned_site, 4, 0);
  FIELD_BL (num_gradings, 0);
  HANDLE_VECTOR (gradings, num_gradings, 4, 0);
  FIELD_B (is_surface_automatic_created, 0);
  if (_obj->is_surface_automatic_created)
    {
      FIELD_HANDLE (surface, 4, 0);
    }
  FIELD_B (is_volume_base_surface, 0);
  if (_obj->is_volume_base_surface)
    {
      FIELD_HANDLE (volume_base_surface, 4, 0);
    }
  FIELD_BD (tesselation_spacing, 0);
  FIELD_BD (tesselation_angle, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGradingStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGradingStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraph)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbGraph)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphBandStyleSet)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGraphBandStyleSet)
  FIELD_BL (num_bands, 0);
  AEC_REPEAT (_obj->num_bands, bands, Dwg_AECCDbGraphBandStyleSet_bands, i1)
      AEC_UNSUPPORTED (AECCDbGraphBandStyleSet, "AECCDbGraphBandStyleSet: no band data class in the base class");
  AEC_END_REPEAT (bands)
  if (aecc_version > 742)
    {
      FIELD_B (unknown_158, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphCrossSection)
  AEC_BASE (AECCDbGraph);
  SUBCLASS (AeccDbGraphCrossSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphMassHaulView)
  AEC_BASE (AECCDbGraph);
  SUBCLASS (AeccDbGraphMassHaulView)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphProfile)
  AEC_BASE (AECCDbGraph);
  SUBCLASS (AeccDbGraphProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileBandStyleSetData)
  AEC_BASE (AECCDbBandStyleSetData);
  SUBCLASS (AECCDbProfileBandStyleSetData)
  FIELD_HANDLE (parent_line, 5, 0);
  FIELD_HANDLE (graph1, 5, 0);
  FIELD_HANDLE (graph2, 5, 0);
  if (aecc_version >= 432)
    {
      FIELD_TF (material_list, 16, 0);
      FIELD_TF (material, 16, 0);
    }
  if (aecc_version >= 630)
    {
      FIELD_B (unknown_88, 0);
      FIELD_B (unknown_89, 0);
    }
  if (aecc_version >= 652)
    {
      FIELD_BL (num_vertical_geometry_points, 0);
      FIELD_VECTOR (vertical_geometry_points, BL, num_vertical_geometry_points, 0);
      FIELD_BL (num_horizontal_geometry_points, 0);
      FIELD_VECTOR (horizontal_geometry_points, BL, num_horizontal_geometry_points, 0);
    }
  if (aecc_version >= 708)
    {
      FIELD_BL (band_number, 0);
    }
  if (aecc_version >= 743)
    {
      FIELD_BD (major_interval, 0);
      FIELD_BD (minor_interval, 0);
      if (aecc_version == 2)
        {
          FIELD_BD (unknown_108, 0);
          FIELD_BD (unknown_110, 0);
          FIELD_BD (unknown_118, 0);
          FIELD_B (unknown_120, 0);
          FIELD_HANDLE (unknown_128, 5, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphProfileBandStyleSet)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGraphProfileBandStyleSet)
  FIELD_BL (num_bands, 0);
  AEC_REPEAT (_obj->num_bands, bands, Dwg_AECCDbGraphProfileBandStyleSet_bands, i1)
      AEC_SUB (bands[i1].band, AECCDbProfileBandStyleSetData);
  AEC_END_REPEAT (bands)
  if (aecc_version > 742)
    {
      FIELD_B (unknown_158, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphProfileNetworkPart)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbGraphProfileNetworkPart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphProfilePressurePart)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbGraphProfilePressurePart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleBands)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGraphStyleBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleProfileBands)
  AEC_BASE (AECCDbGraphStyleBands);
  SUBCLASS (AeccDbGraphStyleProfileBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphProfileStylePipeNetworkBand)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphProfileStylePipeNetworkBand)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphProfileStylePressureNetworkBand)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphProfileStylePressureNetworkBand)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionBandStyleSetData)
  AEC_BASE (AECCDbBandStyleSetData);
  SUBCLASS (AECCDbSectionBandStyleSetData)
  FIELD_HANDLE (parent_line, 5, 0);
  FIELD_HANDLE (graph1, 5, 0);
  FIELD_HANDLE (graph2, 5, 0);
  if (aecc_version >= 405 && aecc_version < 452)
    {
      FIELD_B (is_label_end_offset2, 0);
    }
  if (aecc_version >= 723)
    {
      FIELD_BL (band_number, 0);
      if (aecc_version >= 743)
        {
          FIELD_BD (major_interval, 0);
          FIELD_BD (minor_interval, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphSectionBandStyleSet)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGraphSectionBandStyleSet)
  FIELD_BL (num_bands, 0);
  AEC_REPEAT (_obj->num_bands, bands, Dwg_AECCDbGraphSectionBandStyleSet_bands, i1)
      AEC_SUB (bands[i1].band, AECCDbSectionBandStyleSetData);
  AEC_END_REPEAT (bands)
  if (aecc_version > 742)
    {
      FIELD_B (unknown_158, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGraphStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSuperelevation)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbGraphStyleSuperelevation)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleCant)
  AEC_BASE (AECCDbGraphStyleSuperelevation);
  SUBCLASS (AeccDbGraphStyleCant)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleCantBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleCantBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleCogoBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleCogoBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleCrossSection)
  AEC_BASE (AECCDbGraphStyle);
  SUBCLASS (AeccDbGraphStyleCrossSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleHorGeometryBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleHorGeometryBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleMassHaulView)
  AEC_BASE (AECCDbGraphStyle);
  SUBCLASS (AeccDbGraphStyleMassHaulView)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleProfile)
  AEC_BASE (AECCDbGraphStyle);
  SUBCLASS (AeccDbGraphStyleProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleProfileDataBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleProfileDataBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleRoadDesignBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleRoadDesignBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSectionBands)
  AEC_BASE (AECCDbGraphStyleBands);
  SUBCLASS (AeccDbGraphStyleSectionBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSectionDataBands)
  AEC_BASE (AECCDbGraphStyleSectionBands);
  SUBCLASS (AeccDbGraphStyleSectionDataBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSectionRoadSurfaceBands)
  AEC_BASE (AECCDbGraphStyleSectionBands);
  SUBCLASS (AeccDbGraphStyleSectionRoadSurfaceBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSectionalDataBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleSectionalDataBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSpeedBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleSpeedBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleSuperElevationBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleSuperElevationBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleTwoAlignsDistanceBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleTwoAlignsDistanceBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbGraphStyleVertGeometryBands)
  AEC_BASE (AECCDbGraphStyleProfileBands);
  SUBCLASS (AeccDbGraphStyleVertGeometryBands)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbHorizontalGeometryBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbImportStormSewerDefaults)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbImportStormSewerDefaults)
  AEC_REPEAT (19, unknown_b8, Dwg_AECCDbImportStormSewerDefaults_unknown_b8, i1)
      FIELD_T (unknown_b8[i1].text, 0);
  AEC_END_REPEAT (unknown_b8)
  FIELD_BL (num_unknown_d0, 0);
  AEC_REPEAT (_obj->num_unknown_d0, unknown_d0, Dwg_AECCDbImportStormSewerDefaults_unknown_d0, i1)
      FIELD_T (unknown_d0[i1].name, 0);
      FIELD_BL (unknown_d0[i1].value, 0);
  AEC_END_REPEAT (unknown_d0)
  FIELD_BL (num_unknown_e8, 0);
  AEC_REPEAT (_obj->num_unknown_e8, unknown_e8, Dwg_AECCDbImportStormSewerDefaults_unknown_e8, i1)
      FIELD_T (unknown_e8[i1].name, 0);
      FIELD_BL (unknown_e8[i1].value, 0);
  AEC_END_REPEAT (unknown_e8)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbInterference)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbInterference)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbInterferenceCheck)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbInterferenceCheck)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbInterferenceStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbInterferenceStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbObject)
  AEC_BASE (AECDbObject);
  SUBCLASS (AeccDbObject)
  AECC_VERSION (AECCDbObject, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbInternalPointsAPI)
  AEC_BASE (AECCDbObject);
  SUBCLASS (AeccDbInternalPointsAPI)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbIntersectionBase)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbIntersectionBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbIntersection)
  AEC_BASE (AECCDbIntersectionBase);
  SUBCLASS (AeccDbIntersection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbIntersectionBaseStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbIntersectionBaseStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbIntersectionLocationLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbIntersectionLocationLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbIntersectionStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbIntersectionStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyle)
  AEC_BASE (AECCDbAnnotation);
  SUBCLASS (AeccDbLabelStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleCollector_Component)
  FIELD_BL (unknown_0, 0);
  FIELD_BD (unknown_8, 0);
  FIELD_BL (unknown_10, 0);
  FIELD_B (unknown_14, 0);
  FIELD_RC (unknown_15, 0);
  FIELD_HANDLE (unknown_18, 5, 0);
  FIELD_BL (unknown_20, 0);
  FIELD_3BD (unknown_28, 0);
  FIELD_B (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleCollector)
  AEC_BASE (AECCDbLabelStyle);
  SUBCLASS (AeccDbLabelStyleCollector)
  FIELD_B (unknown_310, 0);
  FIELD_B (display_mode, 0);
  FIELD_BD (leader_text_height, 0);
  FIELD_B (collector_border_visibility, 0);
  FIELD_BD (border_and_leader_gap, 0);
  FIELD_BL (collector_border_type, 0);
  FIELD_B (collector_background_mask, 0);
  if (aec_version > 465)
    {
      FIELD_B (leader_justification, 0);
    }
  FIELD_CMC (leader_text_color, 0);
  FIELD_HANDLE (collector_border_linetype, 5, 0);
  FIELD_BL (collector_border_lineweight, 0);
  if (aecc_version < 477)
    {
      FIELD_HANDLE (unknown_r1, 3, 0);
    }
  FIELD_BL (num_components, 0);
  AEC_REPEAT (_obj->num_components, indexed_components, Dwg_AECCDbLabelStyleCollector_indexed_components, i1)
      AEC_SUB (indexed_components[i1].component, AECCDbLabelStyleCollector_Component);
      FIELD_BL (indexed_components[i1].index, 0);
  AEC_END_REPEAT (indexed_components)
  AEC_REPEAT (_obj->num_components, components, Dwg_AECCDbLabelStyleCollector_components, i1)
      FIELD_HANDLE (components[i1].component, 3, 0);
  AEC_END_REPEAT (components)
  if (aecc_version >= 476)
    {
      FIELD_BL (num_components_by_order, 0);
      HANDLE_VECTOR (components_by_order, num_components_by_order, 4, 0);
    }
  if (aecc_version >= 929)
    {
      FIELD_BD (unknown_3b8, 0);
    }
  FIELD_HANDLE (unknown_3b0, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelNode)
  AEC_BASE (AECCDbLabelStyleCollector);
  SUBCLASS (AeccDbLabelNode)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleBlock)
  AEC_BASE (AECCDbLabelStyle);
  SUBCLASS (AeccDbLabelStyleBlock)
  FIELD_HANDLE (block, 5, 0);
  FIELD_BD (angle, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (angle_expr, AECCSmartString);
    }
  FIELD_BD (height, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (height_expr, AECCSmartString);
    }
  FIELD_BL (attachment, 0);
  FIELD_HANDLE (parent_, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleRadialLine)
  AEC_BASE (AECCDbLabelStyle);
  SUBCLASS (AeccDbLabelStyleRadialLine)
  FIELD_B (use_end_point_anchor, 0);
  FIELD_T (end_point_anchor_component, 0);
  FIELD_BL (end_point_anchor_point, 0);
  FIELD_BD (start_point_x_offset, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (start_point_x_offset_expr, AECCSmartString);
    }
  FIELD_BD (start_point_y_offset, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (start_point_y_offset_expr, AECCSmartString);
    }
  FIELD_BD (end_point_x_offset, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (end_point_x_offset_expr, AECCSmartString);
    }
  FIELD_BD (end_point_y_offset, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (end_point_y_offset_expr, AECCSmartString);
    }
  FIELD_BD (length, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (length_expr, AECCSmartString);
    }
  FIELD_BD (angle, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (angle_expr, AECCSmartString);
    }
  if (aecc_version >= 929)
    {
      FIELD_BL (length_type, 0);
      FIELD_BD (length_percentage, 0);
      FIELD_BL (unknown_370, 0);
    }
  FIELD_HANDLE (parent_, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleText)
  AEC_BASE (AECCDbLabelStyle);
  SUBCLASS (AeccDbLabelStyleText)
  if (aecc_version < 361)
    {
      FIELD_BS (num_chars, 0);
      FIELD_TF (chars, _obj->num_chars, 0);
    }
  else
    {
      AEC_SUB (contents, AECCBinaryData);
    }
  FIELD_BD (angle, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (angle_expr, AECCSmartString);
    }
  FIELD_BL (attachment, 0);
  FIELD_BL (justification, 0);
  FIELD_B (is_allow_curved_text, 0);
  if (aecc_version >= 929)
    {
      FIELD_BD (unknown_340, 0);
      AEC_SUB (unknown_348, AECCSmartString);
    }
  FIELD_HANDLE (parent_, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleTextIterator)
  AEC_BASE (AECCDbLabelStyleText);
  SUBCLASS (AeccDbLabelStyleTextIterator)
  FIELD_BL (vector_id, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleTextIteratorCurveOrSpiral)
  AEC_BASE (AECCDbLabelStyleTextIterator);
  SUBCLASS (AeccDbLabelStyleTextIteratorCurveOrSpiral)
  FIELD_BL (unknown_368, 0);
  FIELD_BL (unknown_36c, 0);
  AEC_SUB (spiral_context, AECCBinaryData);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleTextPropFieldObject)
  AEC_BASE (AECCDbLabelStyleText);
  SUBCLASS (AeccDbLabelStyleTextPropFieldObject)
  FIELD_B (unknown_358, 0);
  AEC_SUB (reference_class, AECCSmartString);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleTick)
  AEC_BASE (AECCDbLabelStyleBlock);
  SUBCLASS (AeccDbLabelStyleTick)
  FIELD_BL (is_align_with_object_overridden, 0);
  FIELD_BL (is_align_with_object_locked, 0);
  FIELD_B (is_align_with_object, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLabelStyleVectorArrow)
  AEC_BASE (AECCDbLabelStyle);
  SUBCLASS (AeccDbLabelStyleVectorArrow)
  FIELD_BL (fixed_length, 0);
  FIELD_BD (length, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (length_expr, AECCSmartString);
    }
  FIELD_BD (arrow_head_size, 0);
  if (aecc_version >= 582)
    {
      AEC_SUB (arrow_head_size_expr, AECCSmartString);
    }
  FIELD_HANDLE (arrow_head_style, 5, 0);
  if (aecc_version >= 582)
    {
      FIELD_BD (rotation_angle, 0);
      AEC_SUB (rotation_angle_expr, AECCSmartString);
    }
  FIELD_HANDLE (parent_, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLegendScheduleTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbLegendScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUnicodeContainer)
  AEC_SUB (unicode_text, AECCBinaryDataString);
  FIELD_T (text, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLegendScheduleTableStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbLegendScheduleTableStyle)
  FIELD_BL (type, 0);
  FIELD_BL (num_columns, 0);
  AEC_REPEAT (_obj->num_columns, columns, Dwg_AECCDbLegendScheduleTableStyle_columns, i1)
      FIELD_BL (columns[i1].num_data, 0);
      AEC_REPEAT (_obj->columns[i1].num_data, columns[i1].data, Dwg_AECCDbLegendScheduleTableStyle_data, i2)
          FIELD_BL (columns[i1].data[i2].data_type, 0);
          AEC_SUB (columns[i1].data[i2].text, AECCUnicodeContainer);
      AEC_END_REPEAT (columns[i1].data)
      FIELD_BL (columns[i1].unknown_30, 0);
      FIELD_BL (columns[i1].unknown_34, 0);
      FIELD_BD (columns[i1].width, 0);
      if (aecc_version >= 582 && _obj->type == 16)
        {
          FIELD_BL (columns[i1].num_components, 0);
          AEC_REPEAT (_obj->columns[i1].num_components, columns[i1].components, Dwg_AECCDbLegendScheduleTableStyle_components, i2)
              FIELD_BL (columns[i1].components[i2].unknown_0, 0);
              FIELD_T (columns[i1].components[i2].unknown_8, 0);
              FIELD_T (columns[i1].components[i2].unknown_18, 0);
              FIELD_T (columns[i1].components[i2].unknown_10, 0);
          AEC_END_REPEAT (columns[i1].components)
        }
  AEC_END_REPEAT (columns)
  FIELD_BD (data_text_height, 0);
  FIELD_BD (header_text_height, 0);
  FIELD_BD (title_text_height, 0);
  FIELD_HANDLE (title_text_style, 5, 0);
  FIELD_HANDLE (header_text_style, 5, 0);
  FIELD_HANDLE (data_text_style, 5, 0);
  AEC_SUB (title, AECCUnicodeContainer);
  FIELD_BL (title_justification, 0);
  FIELD_BL (sorting_column, 0);
  FIELD_B (is_sorting_ascending, 0);
  FIELD_B (is_wrap_text, 0);
  FIELD_B (is_maintain_view_orientation, 0);
  FIELD_B (is_repeat_title_in_split_tables, 0);
  if (aecc_version >= 582)
    {
      FIELD_B (is_repeat_column_headers_in_split_tables, 0);
      FIELD_B (unknown_1b0, 0);
      if (aecc_version >= 751)
        {
          FIELD_B (unknown_1b1, 0);
        }
    }
  FIELD_T (unknown_1c0, 0);
  FIELD_RC (unknown_1c8, 0);
  FIELD_BL (unknown_1cc, 0);
  FIELD_BL (legend_num_columns, 0);
  AEC_REPEAT (_obj->legend_num_columns, legend_columns, Dwg_AECCDbLegendScheduleTableStyle_legend_columns, i1)
      FIELD_BL (legend_columns[i1].num_data, 0);
      AEC_REPEAT (_obj->legend_columns[i1].num_data, legend_columns[i1].data, Dwg_AECCDbLegendScheduleTableStyle_data, i2)
          FIELD_BL (legend_columns[i1].data[i2].data_type, 0);
          AEC_SUB (legend_columns[i1].data[i2].text, AECCUnicodeContainer);
      AEC_END_REPEAT (legend_columns[i1].data)
      FIELD_BL (legend_columns[i1].unknown_30, 0);
      FIELD_BL (legend_columns[i1].unknown_34, 0);
      FIELD_BD (legend_columns[i1].width, 0);
      if (aecc_version >= 582 && _obj->type == 16)
        {
          FIELD_BL (legend_columns[i1].num_components, 0);
          AEC_REPEAT (_obj->legend_columns[i1].num_components, legend_columns[i1].components, Dwg_AECCDbLegendScheduleTableStyle_legend_columns_components, i2)
              FIELD_BL (legend_columns[i1].components[i2].unknown_0, 0);
              FIELD_T (legend_columns[i1].components[i2].unknown_8, 0);
              FIELD_T (legend_columns[i1].components[i2].unknown_10, 0);
              FIELD_T (legend_columns[i1].components[i2].unknown_18, 0);
          AEC_END_REPEAT (legend_columns[i1].components)
        }
  AEC_END_REPEAT (legend_columns)
  FIELD_BD (legend_data_text_height, 0);
  FIELD_BD (legend_header_text_height, 0);
  FIELD_BD (legend_title_text_height, 0);
  FIELD_HANDLE (legend_title_text_style, 5, 0);
  FIELD_HANDLE (legend_header_text_style, 5, 0);
  FIELD_HANDLE (legend_data_text_style, 5, 0);
  AEC_SUB (legend_title, AECCUnicodeContainer);
  FIELD_BL (legend_title_justification, 0);
  FIELD_BL (legend_sorting_column, 0);
  FIELD_B (legend_is_sorting_ascending, 0);
  FIELD_B (legend_is_wrap_text, 0);
  FIELD_B (legend_is_maintain_view_orientation, 0);
  FIELD_B (legend_is_repeat_title_in_split_tables, 0);
  if (aecc_version >= 582)
    {
      FIELD_B (legend_is_repeat_column_headers_in_split_tables, 0);
      FIELD_B (legend_unknown_1b0, 0);
      if (aecc_version >= 751)
        {
          FIELD_B (legend_unknown_1b1, 0);
        }
    }
  FIELD_BL (unknown_238, 0);
  FIELD_BL (num_unknown_240, 0);
  AEC_T_VECTOR (unknown_240, num_unknown_240, 0);
  FIELD_RC (num_unknown_258, 0);
  AEC_REPEAT (_obj->num_unknown_258, unknown_258, Dwg_AECCDbLegendScheduleTableStyle_unknown_258, i1)
      FIELD_BL (unknown_258[i1].value, 0);
  AEC_END_REPEAT (unknown_258)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLocalCoordSys)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbLocalCoordSys)
  FIELD_T (coord_sys_name, 0);
  AEC_REPEAT (10, unknown_60, Dwg_AECCDbLocalCoordSys_unknown_60, i1)
      FIELD_RD (unknown_60[i1].value, 0);
  AEC_END_REPEAT (unknown_60)
  FIELD_RL (unknown_58, 0);
  FIELD_RC (unknown_54, 0);
  FIELD_TF (padding, 3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLotLine)
  AEC_BASE (AECCDbFeature);
  SUBCLASS (AeccDbLotLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbLotLineScheduleTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbLotLineScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMapCheckSide_SideInfo)
  FIELD_2RD (unknown_0, 0);
  FIELD_BS (unknown_10, 0);
  FIELD_BD (unknown_18, 0);
  FIELD_B (unknown_20, 0);
  FIELD_BD (unknown_28, 0);
  FIELD_2RD (unknown_30, 0);
  FIELD_BS (unknown_40, 0);
  FIELD_BS (unknown_42, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_B (unknown_68, 0);
  FIELD_B (unknown_69, 0);
  FIELD_B (unknown_6a, 0);
  FIELD_B (unknown_6b, 0);
  FIELD_B (unknown_6c, 0);
  FIELD_B (unknown_6d, 0);
  FIELD_BD (unknown_70, 0);
  FIELD_2RD (unknown_78, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BD (unknown_90, 0);
  FIELD_BS (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_B (unknown_b0, 0);
  FIELD_B (unknown_b1, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMapCheckSide)
  SUBCLASS (AECCMapCheckSide)
  AEC_SUB (unknown_18, AECCMapCheckSide_SideInfo);
  AEC_SUB (unknown_d0, AECCMapCheckSide_SideInfo);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMapcheck)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbMapcheck)
  FIELD_BS (unknown_b8, 0);
  FIELD_T (unknown_c0, 0);
  FIELD_2RD (unknown_c8, 0);
  FIELD_BD (unknown_d8, 0);
  FIELD_BD (unknown_e0, 0);
  FIELD_BD (unknown_e8, 0);
  FIELD_BD (unknown_f0, 0);
  FIELD_BD (unknown_f8, 0);
  FIELD_BL (num_sides, 0);
  AEC_REPEAT (_obj->num_sides, sides, Dwg_AECCDbMapcheck_sides, i1)
      AEC_SUB (sides[i1].side, AECCMapCheckSide);
  AEC_END_REPEAT (sides)
  FIELD_B (unknown_100, 0);
  FIELD_B (unknown_101, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMarkerStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbMarkerStyle)
  FIELD_HANDLE (block_id, 5, 0);
  FIELD_BS (symbol, 0);
  FIELD_BD (rotation_angle, 0);
  FIELD_BD (size, 0);
  FIELD_RC (scaling_method, 0);
  FIELD_RC (marker_mode, 0);
  FIELD_BD (fixed_scale, 0);
  FIELD_BD (unknown_170, 0);
  FIELD_BD (unknown_178, 0);
  FIELD_RC (orientation_reference, 0);
  FIELD_BL (block, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMarkerStyleBlockMap)
  AEC_BASE (AECCDbObject);
  SUBCLASS (AeccDbMarkerStyleBlockMap)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMassHaulLine)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbMassHaulLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMassHaulLineStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbMassHaulLineStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMatchLine)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbMatchLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMatchLineLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbMatchLineLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMatchLineStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbMatchLineStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSection)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMaterialSection)
  AEC_BASE (AECCDbSection);
  SUBCLASS (AeccDbMaterialSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbMaterialStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbMaterialStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNameTemplatesNode)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbNameTemplatesNode)
  FIELD_BL (num_templates, 0);
  AEC_REPEAT (_obj->num_templates, templates, Dwg_AECCDbNameTemplatesNode_templates, i1)
      FIELD_T (templates[i1].unknown_0, 0);
      FIELD_BL (templates[i1].unknown_8, 0);
      FIELD_BL (templates[i1].unknown_c, 0);
      FIELD_BL (templates[i1].unknown_10, 0);
  AEC_END_REPEAT (templates)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNameTemplatesRoot)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbNameTemplatesRoot)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkBase)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbNetworkBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetwork)
  AEC_BASE (AECCDbNetworkBase);
  SUBCLASS (AeccDbNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkCatalogDef)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbNetworkCatalogDef)
  AEC_OBJ (part_record);
  FIELD_BS (num_unknown_c0, 0);
  AEC_REPEAT (_obj->num_unknown_c0, unknown_c0, Dwg_AECCDbNetworkCatalogDef_unknown_c0, i1)
      FIELD_T (unknown_c0[i1].unknown_0, 0);
      FIELD_T (unknown_c0[i1].unknown_8, 0);
      FIELD_BL (unknown_c0[i1].unknown_10, 0);
  AEC_END_REPEAT (unknown_c0)
  FIELD_BS (num_unknown_d8, 0);
  AEC_REPEAT (_obj->num_unknown_d8, unknown_d8, Dwg_AECCDbNetworkCatalogDef_unknown_d8, i1)
      FIELD_T (unknown_d8[i1].unknown_0, 0);
      FIELD_T (unknown_d8[i1].unknown_8, 0);
  AEC_END_REPEAT (unknown_d8)
  FIELD_BS (unknown_f0, 0);
  FIELD_BS (unknown_f2, 0);
  if (aecc_version < 843)
    {
      if (aecc_version > 678)
        {
          FIELD_TF (unknown_f8_r1, 33704, 0);
        }
    }
  else
    {
      FIELD_TF (unknown_f8, 928, 0);
      FIELD_BS (num_unknown_108, 0);
      AEC_REPEAT (_obj->num_unknown_108, unknown_108, Dwg_AECCDbNetworkCatalogDef_unknown_108, i1)
          FIELD_RS (unknown_108[i1].value, 0);
      AEC_END_REPEAT (unknown_108)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkPart)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbNetworkPart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkPartConnector)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbNetworkPartConnector)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkPartDef)
  AEC_BASE (AECCDbDictRecord);
  SUBCLASS (AeccDbNetworkPartDef)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkPartRules)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbNetworkPartRules)
  if (aecc_version > 360)
    {
      FIELD_BL (num_rules, 0);
      HANDLE_VECTOR (rules, num_rules, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkPipeRunsDataObject_VariantBucket)
  AEC_SUB (properties, AECCVariantArray);
  FIELD_B (unknown_18, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkPipeRunsDataObject)
  SUBCLASS (AeccDbNetworkPipeRunsDataObject)
  AECC_VERSION (AECCDbNetworkPipeRunsDataObject, 1);
  AEC_SUB (root, AECCDbNetworkPipeRunsDataObject_VariantBucket);
  AEC_UNSUPPORTED (AECCDbNetworkPipeRunsDataObject, "the bucket counts are AECCVariant values (ids 0x130a210d, 0x130a210c, 0x130a2106) of the parent bucket");
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCScriptPropertyCollection)
  SUBCLASS (AECCScriptPropertyCollection)
  AEC_REPEAT (8, groups, Dwg_AECCScriptPropertyCollection_groups, i1)
      AEC_SUB (groups[i1].group, AECCScriptPropertyGroup);
  AEC_END_REPEAT (groups)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkRule)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbNetworkRule)
  FIELD_HANDLE (unknown_d8, 5, 0);
  FIELD_BL (unknown_e0, 0);
  FIELD_BL (unknown_e4, 0);
  FIELD_BL (unknown_e8, 0);
  FIELD_T (unknown_f0, 0);
  FIELD_T (unknown_f8, 0);
  FIELD_T (unknown_100, 0);
  AEC_SUB (unknown_108, AECCScriptPropertyCollection);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRuntimeState)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbRuntimeState)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNetworkState)
  AEC_BASE (AECCDbRuntimeState);
  SUBCLASS (AeccDbNetworkState)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbNoteLabel)
  AEC_BASE (AECCDbLabel);
  SUBCLASS (AeccDbNoteLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbOffsetAlignmentInfo)
  SUBCLASS (AECCDbOffsetAlignmentInfo)
  FIELD_HANDLE (unknown_18, 4, 0);
  FIELD_BD (unknown_30, 0);
  FIELD_BL (unknown_28, 0);
  FIELD_B (unknown_20, 0);
  FIELD_B (unknown_21, 0);
  FIELD_BL (unknown_24, 0);
  FIELD_BL (num_unknown_38, 0);
  AEC_REPEAT (_obj->num_unknown_38, unknown_38, Dwg_AECCDbOffsetAlignmentInfo_unknown_38, i1)
      AEC_SUB (unknown_38[i1].item, AECCAlignmentUnkSubObj2);
  AEC_END_REPEAT (unknown_38)
  FIELD_BL (num_unknown_50, 0);
  AEC_REPEAT (_obj->num_unknown_50, unknown_50, Dwg_AECCDbOffsetAlignmentInfo_unknown_50, i1)
      AEC_SUB (unknown_50[i1].item, AECCAlignmentUnkSubObj3);
  AEC_END_REPEAT (unknown_50)
  FIELD_BL (num_unknown_68, 0);
  AEC_REPEAT (_obj->num_unknown_68, unknown_68, Dwg_AECCDbOffsetAlignmentInfo_unknown_68, i1)
      FIELD_BL (unknown_68[i1].unknown_0, 0);
      FIELD_BL (unknown_68[i1].unknown_4, 0);
      FIELD_BL (unknown_68[i1].num_unknown_8, 0);
      FIELD_VECTOR (unknown_68[i1].unknown_8, BL, unknown_68[i1].num_unknown_8, 0);
  AEC_END_REPEAT (unknown_68)
  if (aecc_version < 850)
    {
      FIELD_BL (num_unknown_98, 0);
      AEC_REPEAT (_obj->num_unknown_98, unknown_98, Dwg_AECCDbOffsetAlignmentInfo_unknown_98, i1)
          FIELD_BD (unknown_98[i1].unknown_0, 0);
          FIELD_BD (unknown_98[i1].unknown_8, 0);
          FIELD_BD (unknown_98[i1].unknown_10, 0);
          FIELD_BL (unknown_98[i1].unknown_18, 0);
          FIELD_BL (unknown_98[i1].unknown_1c, 0);
          FIELD_BL (unknown_98[i1].unknown_20, 0);
          FIELD_2RD (unknown_98[i1].unknown_28, 0);
          FIELD_2RD (unknown_98[i1].unknown_38, 0);
      AEC_END_REPEAT (unknown_98)
    }
  else
    {
      FIELD_BL (num_unknown_80, 0);
      AEC_REPEAT (_obj->num_unknown_80, unknown_80, Dwg_AECCDbOffsetAlignmentInfo_unknown_80, i1)
          FIELD_BD (unknown_80[i1].unknown_0, 0);
          FIELD_TF (unknown_80[i1].guid, 16, 0);
      AEC_END_REPEAT (unknown_80)
      FIELD_BL (type, 0);
      if (_obj->type == 6 || _obj->type == 18)
        {
          FIELD_BL (unknown_b4, 0);
          FIELD_BD (unknown_b8, 0);
          FIELD_BD (unknown_c0, 0);
          if (_obj->type == 6)
            {
              FIELD_BL (num_unknown_d8, 0);
              FIELD_VECTOR (unknown_d8, BL, num_unknown_d8, 0);
              FIELD_BL (num_unknown_f0, 0);
              FIELD_VECTOR (unknown_f0, BL, num_unknown_f0, 0);
              FIELD_BL (unknown_c8, 0);
              FIELD_BL (num_unknown_108, 0);
              FIELD_VECTOR (unknown_108, BL, num_unknown_108, 0);
            }
          FIELD_BL (unknown_cc, 0);
          FIELD_BL (unknown_d0, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbOffsetElevLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbOffsetElevLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPG)
  SUBCLASS (AeccImpPG)
  FIELD_BS (flags, 0);
  FIELD_BL (priority, 0);
  FIELD_HANDLE (label_style, 5, 0);
  FIELD_HANDLE (point_style, 5, 0);
  FIELD_BL (point_count, 0);
  AEC_REPEAT (_obj->point_count, points, Dwg_AECCImpPG_points, i1)
      FIELD_RL (points[i1].id, 0);
  AEC_END_REPEAT (points)
  if ((_obj->flags & 0x200) == 0)
    {
      FIELD_HANDLE (query_statement, 5, 0);
    }
  else
    {
      FIELD_HANDLE (own_query_statement, 3, 0);
    }
  FIELD_B (unknown_78, 0);
  FIELD_B (unknown_79, 0);
  if (_obj->unknown_78)
    {
      FIELD_HANDLE (own_points_node, 3, 0);
      FIELD_HANDLE (own_point_groups_node, 3, 0);
    }
  else
    {
      FIELD_HANDLE (points_node, 5, 0);
      FIELD_HANDLE (point_groups_node, 5, 0);
    }
  FIELD_BL (unknown_7c, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BD (min_point_elevation, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BD (max_point_elevation, 0);
  FIELD_BD (point_group_elevation, 0);
  AEC_SUB (raw_description, AECCSmartString);
  FIELD_HANDLE (settings_node, 5, 0);
  FIELD_HANDLE (point_elevation_ext_data_ref, 5, 0);
  FIELD_HANDLE (raw_description_ext_data_ref, 5, 0);
  AEC_SUB (unknown_100, AECCSmartString);
  FIELD_BL (unknown_108, 0);
  FIELD_BL (unknown_10c, 0);
  AEC_SUB (unknown_110, AECCSmartString);
  FIELD_BL (unknown_118, 0);
  FIELD_BL (unknown_11c, 0);
  FIELD_BS (unknown_120, 0);
  FIELD_BS (unknown_122, 0);
  FIELD_TF (unknown_124, 8, 0);
  FIELD_BL (unknown_12c, 0);
  FIELD_BS (unknown_130, 0);
  FIELD_BS (unknown_132, 0);
  FIELD_TF (unknown_134, 8, 0);
  FIELD_BL (unknown_13c, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAllPointsPG)
  AEC_BASE (AECCImpPG);
  SUBCLASS (AeccImpAllPointsPG)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPG)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbPG)
  FIELD_T (imp_class, 0);
  AEC_STREQ_FLAG (imp_class_is_AeccImpPG, imp_class, "AeccImpPG");
  if (_obj->imp_class_is_AeccImpPG)
    {
      AEC_SUB (imp, AECCImpPG);
    }
  else
    {
      AEC_STREQ_FLAG (imp_class_is_AeccImpAllPointsPG, imp_class, "AeccImpAllPointsPG");
      if (_obj->imp_class_is_AeccImpAllPointsPG)
        {
          AEC_SUB (all_points_imp, AECCImpAllPointsPG);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbParcelFaceLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbParcelFaceLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbParcelNode)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbParcelNode)
  FIELD_HANDLE (unknown_d8, 5, 0);
  FIELD_HANDLE (unknown_e0, 5, 0);
  FIELD_HANDLE (unknown_e8, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbParcelSegmentLabel)
  AEC_BASE (AECCDbGeneralLabel);
  SUBCLASS (AeccDbParcelSegmentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbParcelSegmentTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbParcelSegmentTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbParcelStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbParcelStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPartFamilyItem)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbPartFamilyItem)
  FIELD_T (unknown_d8, 0);
  FIELD_T (unknown_e0, 0);
  FIELD_BL (type, 0);
  FIELD_T (unknown_f0, 0);
  FIELD_T (unknown_f8, 0);
  FIELD_BL (unknown_100, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPartList)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbPartList)
  FIELD_T (unknown_140, 0);
  FIELD_T (unknown_148, 0);
  FIELD_T (unknown_150, 0);
  FIELD_T (unknown_158, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPartPropertyMappings)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbPartPropertyMappings)
  FIELD_BL (unknown_b8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPartSectionLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbPartSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPartSizeFilter)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbPartSizeFilter)
  AEC_OBJ (part_record);
  FIELD_BL (unknown_e0, 0);
  FIELD_HANDLE (unknown_e8, 5, 0);
  FIELD_HANDLE (unknown_f0, 5, 0);
  FIELD_HANDLE (unknown_f8, 5, 0);
  if (aecc_version > 750)
    {
      FIELD_BL (num_unknown_100, 0);
      AEC_T_VECTOR (unknown_100, num_unknown_100, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipe)
  AEC_BASE (AECCDbNetworkPart);
  SUBCLASS (AeccDbPipe)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeAndStructureTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbPipeAndStructureTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbPipeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeNetworkBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeProfileLabel)
  AEC_BASE (AECCDbPipeProfileLabelBase);
  SUBCLASS (AeccDbPipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeRules)
  AEC_BASE (AECCDbNetworkPartRules);
  SUBCLASS (AeccDbPipeRules)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeSectionLabel)
  AEC_BASE (AECCDbPartSectionLabel);
  SUBCLASS (AeccDbPipeSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeStyleBase)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbPipeStyleBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeStyle)
  AEC_BASE (AECCDbPipeStyleBase);
  SUBCLASS (AeccDbPipeStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPipeStyleExtension)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbPipeStyleExtension)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointCloudDataImpl)
  SUBCLASS (AeccDbPointCloudDataImpl)
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_HANDLE (unknown_30, 5, 0);
  FIELD_BL (num_elevation_ranges, 0);
  AEC_REPEAT (_obj->num_elevation_ranges, elevation_ranges, Dwg_AECCDbPointCloudDataImpl_elevation_ranges, i1)
      FIELD_BS (elevation_ranges[i1].unknown_0, 0);
      FIELD_BD (elevation_ranges[i1].unknown_8, 0);
      FIELD_BD (elevation_ranges[i1].unknown_10, 0);
  AEC_END_REPEAT (elevation_ranges)
  FIELD_BD (unknown_50, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_BL (unknown_68, 0);
  FIELD_BL (unknown_6c, 0);
  FIELD_BL (unknown_70, 0);
  FIELD_B (unknown_74, 0);
  FIELD_BL (num_source_files, 0);
  AEC_REPEAT (_obj->num_source_files, source_files, Dwg_AECCDbPointCloudDataImpl_source_files, i1)
      FIELD_T (source_files[i1].unknown_0, 0);
      FIELD_BL (source_files[i1].unknown_8, 0);
      FIELD_BL (source_files[i1].unknown_c, 0);
      FIELD_HANDLE (source_files[i1].unknown_10, 4, 0);
  AEC_END_REPEAT (source_files)
  FIELD_B (unknown_90, 0);
  FIELD_B (unknown_91, 0);
  FIELD_B (unknown_92, 0);
  FIELD_B (unknown_93, 0);
  FIELD_B (unknown_94, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_B (unknown_a8, 0);
  FIELD_BL (unknown_ac, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointCloudData)
  SUBCLASS (AeccDbPointCloudData)
  AECC_VERSION (AECCDbPointCloudData, 1);
  FIELD_HANDLE (impl_owner, 4, 0);
  FIELD_BL (num_impl_reactors, 0);
  HANDLE_VECTOR (impl_reactors, num_impl_reactors, 4, 0);
  if ((dat->from_version >= R_2004))
    {
      FIELD_B (impl_is_xdic_missing, 0);
      if (!_obj->impl_is_xdic_missing)
        {
          FIELD_HANDLE (impl_xdic, 3, 0);
        }
    }
  else
    {
      FIELD_HANDLE (impl_xdic_r2000, 3, 0);
    }
  if ((dat->from_version >= R_2013))
    {
      FIELD_B (impl_has_ds_data, 0);
    }
  AEC_SUB (impl, AECCDbPointCloudDataImpl);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointCloudStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbPointCloudStyle)
  AEC_REPEAT (32, lidar_classification, Dwg_AECCDbPointCloudStyle_lidar_classification, i1)
      FIELD_HANDLE (lidar_classification[i1].unknown_0, 4, 0);
      FIELD_BL (lidar_classification[i1].unknown_8, 0);
      FIELD_B (lidar_classification[i1].unknown_c, 0);
  AEC_END_REPEAT (lidar_classification)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointDescKey2)
  AEC_BASE (AECCDbObject);
  SUBCLASS (AeccDbPointDescKey2)
  FIELD_T (code, 0);
  AEC_SUB (format, AECCSmartString);
  AEC_SUB (layer, AECCSmartString);
  FIELD_BD (marker_fixed_rotation, 0);
  FIELD_BD (fixed_scale_factor, 0);
  FIELD_BS (marker_rotate_parameter, 0);
  FIELD_BS (scale_parameter, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (point_label_style, 5, 0);
  FIELD_BS (applied_flags, 0);
  if (aecc_version >= 929)
    {
      FIELD_BD (label_fixed_rotation, 0);
      FIELD_BS (label_rotate_parameter, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointDescKeySet)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbPointDescKeySet)
  FIELD_BL (num_vec_b8, 0);
  HANDLE_VECTOR (vec_b8, num_vec_b8, 2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointDescKeySetsNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbPointDescKeySetsNode)
  if (aecc_version >= 751)
    {
      FIELD_BL (num_key_sets, 0);
      HANDLE_VECTOR (key_sets, num_key_sets, 4, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointGroup)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbPointGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointGroupsNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbPointGroupsNode)
  FIELD_HANDLE (label_style, 5, 0);
  FIELD_HANDLE (point_style, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointScheduleTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbPointScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointStyle)
  AEC_BASE (AECCDbMarkerStyle);
  SUBCLASS (AeccDbPointStyle)
  FIELD_RC (display_mode, 0);
  FIELD_BD (elevation, 0);
  FIELD_BD (scale_factor, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPointsNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbPointsNode)
  FIELD_BL (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AECCDbPointsNode_points, i1)
      FIELD_BS (points[i1].unknown_28, 0);
      FIELD_3BD (points[i1].position, 0);
      FIELD_BL (points[i1].id, 0);
      FIELD_BS (points[i1].flags, 0);
  AEC_END_REPEAT (points)
  FIELD_BL (num_styles, 0);
  AEC_REPEAT (_obj->num_styles, styles, Dwg_AECCDbPointsNode_styles, i1)
      FIELD_BL (styles[i1].id, 0);
      FIELD_HANDLE (styles[i1].style, 5, 0);
  AEC_END_REPEAT (styles)
  FIELD_BL (num_label_styles, 0);
  AEC_REPEAT (_obj->num_label_styles, label_styles, Dwg_AECCDbPointsNode_label_styles, i1)
      FIELD_BL (label_styles[i1].id, 0);
      FIELD_HANDLE (label_styles[i1].style, 5, 0);
  AEC_END_REPEAT (label_styles)
  if (aecc_version < 514)
    {
      FIELD_BL (num_obs_layers, 0);
      AEC_REPEAT (_obj->num_obs_layers, obs_layers, Dwg_AECCDbPointsNode_obs_layers, i1)
          FIELD_BL (obs_layers[i1].id, 0);
          FIELD_HANDLE (obs_layers[i1].layer, 4, 0);
      AEC_END_REPEAT (obs_layers)
    }
  FIELD_BL (num_description_formats, 0);
  AEC_REPEAT (_obj->num_description_formats, description_formats, Dwg_AECCDbPointsNode_description_formats, i1)
      FIELD_BL (description_formats[i1].id, 0);
      AEC_SUB (description_formats[i1].text, AECCSmartString);
  AEC_END_REPEAT (description_formats)
  FIELD_BL (num_names1, 0);
  AEC_REPEAT (_obj->num_names1, names1, Dwg_AECCDbPointsNode_names1, i1)
      FIELD_BL (names1[i1].id, 0);
      AEC_SUB (names1[i1].text, AECCSmartString);
  AEC_END_REPEAT (names1)
  FIELD_BL (num_names2, 0);
  AEC_REPEAT (_obj->num_names2, names2, Dwg_AECCDbPointsNode_names2, i1)
      AEC_SUB (names2[i1].text, AECCSmartString);
      FIELD_BL (names2[i1].id, 0);
  AEC_END_REPEAT (names2)
  FIELD_BL (num_raw_descriptions, 0);
  AEC_REPEAT (_obj->num_raw_descriptions, raw_descriptions, Dwg_AECCDbPointsNode_raw_descriptions, i1)
      FIELD_BL (raw_descriptions[i1].id, 0);
      AEC_SUB (raw_descriptions[i1].text, AECCSmartString);
  AEC_END_REPEAT (raw_descriptions)
  FIELD_BL (num_unknown_208, 0);
  AEC_REPEAT (_obj->num_unknown_208, unknown_208, Dwg_AECCDbPointsNode_unknown_208, i1)
      FIELD_BL (unknown_208[i1].id, 0);
      FIELD_BL (unknown_208[i1].value, 0);
  AEC_END_REPEAT (unknown_208)
  FIELD_BL (num_xy_scales, 0);
  AEC_REPEAT (_obj->num_xy_scales, xy_scales, Dwg_AECCDbPointsNode_xy_scales, i1)
      FIELD_BL (xy_scales[i1].id, 0);
      FIELD_BD (xy_scales[i1].value, 0);
  AEC_END_REPEAT (xy_scales)
  FIELD_BL (num_z_scales, 0);
  AEC_REPEAT (_obj->num_z_scales, z_scales, Dwg_AECCDbPointsNode_z_scales, i1)
      FIELD_BL (z_scales[i1].id, 0);
      FIELD_BD (z_scales[i1].value, 0);
  AEC_END_REPEAT (z_scales)
  FIELD_BL (num_marker_rotations, 0);
  AEC_REPEAT (_obj->num_marker_rotations, marker_rotations, Dwg_AECCDbPointsNode_marker_rotations, i1)
      FIELD_BL (marker_rotations[i1].id, 0);
      FIELD_BD (marker_rotations[i1].value, 0);
  AEC_END_REPEAT (marker_rotations)
  FIELD_HANDLE (udp_class_node, 4, 0);
  FIELD_BL (num_double_props, 0);
  AEC_REPEAT (_obj->num_double_props, double_props, Dwg_AECCDbPointsNode_double_props, i1)
      AEC_SUB (double_props[i1].name, AECCSmartString);
      FIELD_BL (double_props[i1].num_values, 0);
      AEC_REPEAT (_obj->double_props[i1].num_values, double_props[i1].values, Dwg_AECCDbPointsNode_values, i2)
          FIELD_BL (double_props[i1].values[i2].id, 0);
          FIELD_BD (double_props[i1].values[i2].value, 0);
      AEC_END_REPEAT (double_props[i1].values)
  AEC_END_REPEAT (double_props)
  FIELD_BL (num_bool_props, 0);
  AEC_REPEAT (_obj->num_bool_props, bool_props, Dwg_AECCDbPointsNode_bool_props, i1)
      AEC_SUB (bool_props[i1].name, AECCSmartString);
      FIELD_BL (bool_props[i1].num_values, 0);
      AEC_REPEAT (_obj->bool_props[i1].num_values, bool_props[i1].values, Dwg_AECCDbPointsNode_bool_props_values, i2)
          FIELD_BL (bool_props[i1].values[i2].id, 0);
          FIELD_B (bool_props[i1].values[i2].value, 0);
      AEC_END_REPEAT (bool_props[i1].values)
  AEC_END_REPEAT (bool_props)
  FIELD_BL (num_string_props, 0);
  AEC_REPEAT (_obj->num_string_props, string_props, Dwg_AECCDbPointsNode_string_props, i1)
      AEC_SUB (string_props[i1].name, AECCSmartString);
      FIELD_BL (string_props[i1].num_values, 0);
      AEC_REPEAT (_obj->string_props[i1].num_values, string_props[i1].values, Dwg_AECCDbPointsNode_string_props_values, i2)
          FIELD_BL (string_props[i1].values[i2].id, 0);
          FIELD_T (string_props[i1].values[i2].value, 0);
      AEC_END_REPEAT (string_props[i1].values)
  AEC_END_REPEAT (string_props)
  FIELD_BL (num_int32_props, 0);
  AEC_REPEAT (_obj->num_int32_props, int32_props, Dwg_AECCDbPointsNode_int32_props, i1)
      AEC_SUB (int32_props[i1].name, AECCSmartString);
      FIELD_BL (int32_props[i1].num_values, 0);
      AEC_REPEAT (_obj->int32_props[i1].num_values, int32_props[i1].values, Dwg_AECCDbPointsNode_int32_props_values, i2)
          FIELD_BL (int32_props[i1].values[i2].id, 0);
          FIELD_BL (int32_props[i1].values[i2].value, 0);
      AEC_END_REPEAT (int32_props[i1].values)
  AEC_END_REPEAT (int32_props)
  if (aecc_version > 554)
    {
      FIELD_BL (num_offset_data, 0);
      AEC_REPEAT (_obj->num_offset_data, offset_data, Dwg_AECCDbPointsNode_offset_data, i1)
          FIELD_BL (offset_data[i1].id, 0);
          FIELD_BL (offset_data[i1].num_offsets, 0);
          AEC_REPEAT (_obj->offset_data[i1].num_offsets, offset_data[i1].offsets, Dwg_AECCDbPointsNode_offsets, i2)
              FIELD_BL (offset_data[i1].offsets[i2].key, 0);
              FIELD_3BD (offset_data[i1].offsets[i2].offset, 0);
          AEC_END_REPEAT (offset_data[i1].offsets)
      AEC_END_REPEAT (offset_data)
    }
  if (aecc_version > 558)
    {
      FIELD_BL (num_label_overrides, 0);
      AEC_REPEAT (_obj->num_label_overrides, label_overrides, Dwg_AECCDbPointsNode_label_overrides, i1)
          FIELD_BL (label_overrides[i1].id, 0);
          FIELD_BL (label_overrides[i1].num_overrides, 0);
          AEC_REPEAT (_obj->label_overrides[i1].num_overrides, label_overrides[i1].overrides, Dwg_AECCDbPointsNode_overrides, i2)
              FIELD_HANDLE (label_overrides[i1].overrides[i2].component, 4, 0);
              FIELD_BL (label_overrides[i1].overrides[i2].unknown_8, 0);
              FIELD_T (label_overrides[i1].overrides[i2].text, 0);
          AEC_END_REPEAT (label_overrides[i1].overrides)
      AEC_END_REPEAT (label_overrides)
    }
  if (aecc_version > 850)
    {
      FIELD_BL (num_leader_vertex_positions, 0);
      AEC_REPEAT (_obj->num_leader_vertex_positions, leader_vertex_positions, Dwg_AECCDbPointsNode_leader_vertex_positions, i1)
          FIELD_BL (leader_vertex_positions[i1].id, 0);
          FIELD_BL (leader_vertex_positions[i1].num_positions, 0);
          AEC_3BD_VECTOR (leader_vertex_positions[i1].positions, leader_vertex_positions[i1].num_positions, 0);
      AEC_END_REPEAT (leader_vertex_positions)
      FIELD_BL (num_label_rotations, 0);
      AEC_REPEAT (_obj->num_label_rotations, label_rotations, Dwg_AECCDbPointsNode_label_rotations, i1)
          FIELD_BL (label_rotations[i1].id, 0);
          FIELD_BD (label_rotations[i1].value, 0);
      AEC_END_REPEAT (label_rotations)
      FIELD_BL (num_leader_attachment_options, 0);
      AEC_REPEAT (_obj->num_leader_attachment_options, leader_attachment_options, Dwg_AECCDbPointsNode_leader_attachment_options, i1)
          FIELD_BL (leader_attachment_options[i1].id, 0);
          FIELD_BL (leader_attachment_options[i1].value, 0);
      AEC_END_REPEAT (leader_attachment_options)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressureNetworkBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AeccDbPressureNetworkBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCPartSize)
  SUBCLASS (AECCPartSize)
  FIELD_T (unknown_18, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (render_material, 5, 0);
  AEC_SUB (array_40, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCPartGroup)
  SUBCLASS (AECCPartGroup)
  FIELD_BL (id, 0);
  FIELD_BL (num_part_sizes, 0);
  AEC_REPEAT (_obj->num_part_sizes, part_sizes, Dwg_AECCPartGroup_part_sizes, i1)
      AEC_SUB (part_sizes[i1].part_size, AECCPartSize);
  AEC_END_REPEAT (part_sizes)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCNetworkPartDataFieldData)
  SUBCLASS (AECCNetworkPartDataFieldData)
  FIELD_T (id, 0);
  FIELD_T (description, 0);
  FIELD_T (context, 0);
  FIELD_BS (unknown_30, 0);
  FIELD_BS (unknown_32, 0);
  FIELD_T (units, 0);
  FIELD_B (unknown_40, 0);
  FIELD_BS (unknown_42, 0);
  FIELD_BS (value_type, 0);
  if (_obj->value_type == 1)
    {
      FIELD_BD (double_value, 0);
    }
  if (_obj->value_type == 2)
    {
      FIELD_BS (int_value, 0);
    }
  if (_obj->value_type == 3)
    {
      FIELD_B (bool_value, 0);
    }
  if (_obj->value_type == 4)
    {
      FIELD_T (string_value, 0);
    }
  if (aecc_version >= 1032)
    {
      FIELD_BS (unknown_e0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUnknownGroupData)
  SUBCLASS (AECCUnknownGroupData)
  FIELD_BL (unknown_18, 0);
  FIELD_BL (unknown_1c, 0);
  AEC_SUB (data, AECCNetworkPartDataFieldData);
  FIELD_T (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePartList)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbPressurePartList)
  FIELD_T (unknown_140, 0);
  FIELD_BL (num_pipe_materials, 0);
  AEC_REPEAT (_obj->num_pipe_materials, pipe_materials, Dwg_AECCDbPressurePartList_pipe_materials, i1)
      AEC_SUB (pipe_materials[i1].group, AECCPartGroup);
  AEC_END_REPEAT (pipe_materials)
  FIELD_BL (num_fitting_types, 0);
  AEC_REPEAT (_obj->num_fitting_types, fitting_types, Dwg_AECCDbPressurePartList_fitting_types, i1)
      AEC_SUB (fitting_types[i1].group, AECCPartGroup);
  AEC_END_REPEAT (fitting_types)
  FIELD_BL (num_appurtenance_types, 0);
  AEC_REPEAT (_obj->num_appurtenance_types, appurtenance_types, Dwg_AECCDbPressurePartList_appurtenance_types, i1)
      AEC_SUB (appurtenance_types[i1].group, AECCPartGroup);
  AEC_END_REPEAT (appurtenance_types)
  FIELD_BL (num_unknown_190, 0);
  AEC_REPEAT (_obj->num_unknown_190, unknown_190, Dwg_AECCDbPressurePartList_unknown_190, i1)
      AEC_SUB (unknown_190[i1].data, AECCUnknownGroupData);
  AEC_END_REPEAT (unknown_190)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePartSectionLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbPressurePartSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePartTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbPressurePartTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipe)
  AEC_BASE (AECCDbPressurePart);
  SUBCLASS (AeccDbPressurePipe)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipeLabel)
  AEC_BASE (AECCDbPressurePartLabel);
  SUBCLASS (AeccDbPressurePipeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipeNetwork)
  AEC_BASE (AECCDbNetworkBase);
  SUBCLASS (AeccDbPressurePipeNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipeProfileLabel)
  AEC_BASE (AECCDbPressurePipeProfileLabelBase);
  SUBCLASS (AeccDbPressurePipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipeSectionLabel)
  AEC_BASE (AECCDbPressurePartSectionLabel);
  SUBCLASS (AeccDbPressurePipeSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbPressurePipeStyle)
  AEC_BASE (AECCDbPipeStyleBase);
  SUBCLASS (AeccDbPressurePipeStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileProjection)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbProfileProjection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileCrossing)
  AEC_BASE (AECCDbProfileProjection);
  SUBCLASS (AeccDbProfileCrossing)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileCrossingLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbProfileCrossingLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileDataBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileProjectionLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbProfileProjectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileSectionEntityStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbProfileSectionEntityStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbProfileViewDepthLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbProfileViewDepthLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbQuantityTakeoffAggregateTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbQuantityTakeoffAggregateTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbQuantityTakeoffCriteria_MaterialDefs)
  FIELD_BL (num_defs, 0);
  AEC_REPEAT (_obj->num_defs, defs, Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs_defs, i1)
      FIELD_T (defs[i1].name, 0);
      FIELD_BL (defs[i1].unknown_8, 0);
      if (aecc_version < 843)
        {
          FIELD_BL (defs[i1].unknown_c, 0);
        }
  AEC_END_REPEAT (defs)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbQuantityTakeoffCriteria)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbQuantityTakeoffCriteria)
  FIELD_BL (num_materials, 0);
  AEC_REPEAT (_obj->num_materials, materials, Dwg_AECCDbQuantityTakeoffCriteria_materials, i1)
      FIELD_T (materials[i1].name, 0);
      FIELD_BL (materials[i1].unknown_8, 0);
      FIELD_BL (materials[i1].unknown_c, 0);
      FIELD_BD (materials[i1].unknown_10, 0);
      FIELD_BD (materials[i1].unknown_18, 0);
      FIELD_BD (materials[i1].unknown_20, 0);
      if (aecc_version >= 843)
        {
          FIELD_BL (materials[i1].num_sub_criterias, 0);
          AEC_REPEAT (_obj->materials[i1].num_sub_criterias, materials[i1].sub_criterias, Dwg_AECCDbQuantityTakeoffCriteria_sub_criterias, i2)
              FIELD_T (materials[i1].sub_criterias[i2].name, 0);
              AEC_SUB (materials[i1].sub_criterias[i2].surfaces, AECCDbQuantityTakeoffCriteria_MaterialDefs);
          AEC_END_REPEAT (materials[i1].sub_criterias)
        }
      else
        {
          AEC_SUB (materials[i1].surfaces, AECCDbQuantityTakeoffCriteria_MaterialDefs);
        }
      AEC_SUB (materials[i1].shapes, AECCDbQuantityTakeoffCriteria_MaterialDefs);
      if (aecc_version > 360)
        {
          FIELD_HANDLE (materials[i1].unknown_70, 5, 0);
        }
  AEC_END_REPEAT (materials)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCQueryLine)
  SUBCLASS (AECCQueryLine)
  FIELD_BL (property_id, 0);
  FIELD_B (is_left_parenthesis, 0);
  FIELD_B (is_right_parenthesis, 0);
  FIELD_RC (operator_, 0);
  FIELD_RC (set_operator, 0);
  FIELD_T (value, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbQueryStatement)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbQueryStatement)
  FIELD_B (modify_query, 0);
  FIELD_B (case_sensitive, 0);
  if (aecc_version <= 678)
    {
      FIELD_RC (num_lines_rc, 0);
      AEC_REPEAT (_obj->num_lines_rc, lines_r1, Dwg_AECCDbQueryStatement_lines_r1, i1)
          AEC_SUB (lines_r1[i1].line, AECCQueryLine);
      AEC_END_REPEAT (lines_r1)
    }
  else
    {
      FIELD_BL (num_lines, 0);
      AEC_REPEAT (_obj->num_lines, lines, Dwg_AECCDbQueryStatement_lines, i1)
          AEC_SUB (lines[i1].line, AECCQueryLine);
      AEC_END_REPEAT (lines)
    }
  AEC_UNSUPPORTED (AECCDbQueryStatement, "recursive query expression tree");
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbReferencedItemHost)
  SUBCLASS (AeccDbReferencedItemHost)
  AECC_VERSION (AECCDbReferencedItemHost, 1);
  FIELD_BL (num_unknown_40, 0);
  AEC_REPEAT (_obj->num_unknown_40, unknown_40, Dwg_AECCDbReferencedItemHost_unknown_40, i1)
      FIELD_HANDLE (unknown_40[i1].key, 5, 0);
      FIELD_HANDLE (unknown_40[i1].value, 5, 0);
  AEC_END_REPEAT (unknown_40)
  FIELD_BL (num_unknown_30, 0);
  AEC_REPEAT (_obj->num_unknown_30, unknown_30, Dwg_AECCDbReferencedItemHost_unknown_30, i1)
      FIELD_HANDLE (unknown_30[i1].key, 5, 0);
      FIELD_HANDLE (unknown_30[i1].item, 2, 0);
  AEC_END_REPEAT (unknown_30)
  FIELD_BL (num_unknown_20, 0);
  AEC_T_VECTOR (unknown_20, num_unknown_20, 0);
  FIELD_BS (unknown_18, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbReferencedStyleCache)
  SUBCLASS (AeccDbReferencedStyleCache)
  AECC_VERSION (AECCDbReferencedStyleCache, 1);
  FIELD_BL (num_styles, 0);
  AEC_REPEAT (_obj->num_styles, styles, Dwg_AECCDbReferencedStyleCache_styles, i1)
      FIELD_HANDLE (styles[i1].key, 5, 0);
      FIELD_HANDLE (styles[i1].style, 2, 0);
  AEC_END_REPEAT (styles)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbReferencedStyleInfoHost)
  SUBCLASS (AeccDbReferencedStyleInfoHost)
  AECC_VERSION (AECCDbReferencedStyleInfoHost, 1);
  FIELD_HANDLE (unknown_18, 2, 0);
  FIELD_HANDLE (unknown_20, 2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbReferencedStyleInfoIndex)
  SUBCLASS (AeccDbReferencedStyleInfoIndex)
  AECC_VERSION (AECCDbReferencedStyleInfoIndex, 1);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECCDbReferencedStyleInfoIndex_items, i1)
      FIELD_HANDLE (items[i1].key, 5, 0);
      FIELD_HANDLE (items[i1].value, 5, 0);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbReferencedTemplateHost)
  SUBCLASS (AeccDbReferencedTemplateHost)
  AECC_VERSION (AECCDbReferencedTemplateHost, 1);
  FIELD_HANDLE (unknown_18, 2, 0);
  FIELD_BL (num_unknown_20, 0);
  HANDLE_VECTOR (unknown_20, num_unknown_20, 2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbReferencedTemplateRecordList)
  SUBCLASS (AeccDbReferencedTemplateRecordList)
  AECC_VERSION (AECCDbReferencedTemplateRecordList, 1);
  FIELD_BL (num_records, 0);
  HANDLE_VECTOR (records, num_records, 2, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRegionPersistentReactor)
  AEC_BASE (AECCDbObject);
  SUBCLASS (AeccDbRegionPersistentReactor)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayLinkStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbRoadwayLinkStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayMarkerStyle)
  AEC_BASE (AECCDbMarkerStyle);
  SUBCLASS (AeccDbRoadwayMarkerStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayShapeStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbRoadwayShapeStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayState)
  AEC_BASE (AECCDbRuntimeState);
  SUBCLASS (AeccDbRoadwayState)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayStyleSet_Traits)
  FIELD_BL (unknown_18, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (label_style, 5, 0);
  if (aecc_version > 360)
    {
      FIELD_HANDLE (feature_line_style, 5, 0);
    }
  FIELD_BL (unknown_48, 0);
  if (aecc_version >= 582)
    {
      FIELD_HANDLE (area_fill_style, 5, 0);
      FIELD_HANDLE (render_material, 5, 0);
    }
  if (aecc_version > 678)
    {
      FIELD_BL (num_unknown_60, 0);
      AEC_T_VECTOR (unknown_60, num_unknown_60, 0);
    }
  if (aecc_version >= 1106)
    {
      FIELD_T (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayStyleSet_CustomStyles)
  FIELD_BL (num_styles, 0);
  AEC_REPEAT (_obj->num_styles, styles, Dwg_AECCDbRoadwayStyleSet_CustomStyles_styles, i1)
      FIELD_T (styles[i1].name, 0);
      AEC_SUB (styles[i1].traits, AECCDbRoadwayStyleSet_Traits);
  AEC_END_REPEAT (styles)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRoadwayStyleSet)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbRoadwayStyleSet)
  AEC_SUB (unknown_160, AECCDbRoadwayStyleSet_Traits);
  AEC_SUB (unknown_158, AECCDbRoadwayStyleSet_Traits);
  AEC_SUB (unknown_168, AECCDbRoadwayStyleSet_Traits);
  AEC_SUB (unknown_148, AECCDbRoadwayStyleSet_Traits);
  AEC_SUB (unknown_140, AECCDbRoadwayStyleSet_Traits);
  AEC_SUB (unknown_150, AECCDbRoadwayStyleSet_Traits);
  AEC_SUB (custom_point_code, AECCDbRoadwayStyleSet_CustomStyles);
  AEC_SUB (custom_link_code, AECCDbRoadwayStyleSet_CustomStyles);
  AEC_SUB (custom_shape_code, AECCDbRoadwayStyleSet_CustomStyles);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSettingsNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbSettingsNode)
  if (aecc_version >= 582)
    {
      FIELD_T (unknown_b8, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbRootSettingsNode)
  AEC_BASE (AECCDbSettingsNode);
  SUBCLASS (AeccDbRootSettingsNode)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSampleLine)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbSampleLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSampleLineGroup)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbSampleLineGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSampleLineGroupStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSampleLineGroupStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSampleLineLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbSampleLineLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSampleLineStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSampleLineStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbScheduleTableStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbScheduleTableStyle)
  FIELD_BL (type, 0);
  FIELD_BL (num_columns, 0);
  AEC_REPEAT (_obj->num_columns, columns, Dwg_AECCDbScheduleTableStyle_columns, i1)
      FIELD_BL (columns[i1].num_data, 0);
      AEC_REPEAT (_obj->columns[i1].num_data, columns[i1].data, Dwg_AECCDbScheduleTableStyle_data, i2)
          FIELD_BL (columns[i1].data[i2].data_type, 0);
          AEC_SUB (columns[i1].data[i2].text, AECCUnicodeContainer);
      AEC_END_REPEAT (columns[i1].data)
      FIELD_BL (columns[i1].unknown_30, 0);
      FIELD_BL (columns[i1].unknown_34, 0);
      FIELD_BD (columns[i1].width, 0);
      if (aecc_version >= 582 && _obj->type == 16)
        {
          FIELD_BL (columns[i1].num_components, 0);
          AEC_REPEAT (_obj->columns[i1].num_components, columns[i1].components, Dwg_AECCDbScheduleTableStyle_components, i2)
              FIELD_BL (columns[i1].components[i2].unknown_0, 0);
              FIELD_T (columns[i1].components[i2].unknown_8, 0);
              FIELD_T (columns[i1].components[i2].unknown_18, 0);
              FIELD_T (columns[i1].components[i2].unknown_10, 0);
          AEC_END_REPEAT (columns[i1].components)
        }
  AEC_END_REPEAT (columns)
  FIELD_BD (data_text_height, 0);
  FIELD_BD (header_text_height, 0);
  FIELD_BD (title_text_height, 0);
  FIELD_HANDLE (title_text_style, 5, 0);
  FIELD_HANDLE (header_text_style, 5, 0);
  FIELD_HANDLE (data_text_style, 5, 0);
  AEC_SUB (title, AECCUnicodeContainer);
  FIELD_BL (title_justification, 0);
  FIELD_BL (sorting_column, 0);
  FIELD_B (is_sorting_ascending, 0);
  FIELD_B (is_wrap_text, 0);
  FIELD_B (is_maintain_view_orientation, 0);
  FIELD_B (is_repeat_title_in_split_tables, 0);
  if (aecc_version >= 582)
    {
      FIELD_B (is_repeat_column_headers_in_split_tables, 0);
      FIELD_B (unknown_1b0, 0);
      if (aecc_version >= 751)
        {
          FIELD_B (unknown_1b1, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionBandLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionCorridor)
  AEC_BASE (AECCDbSection);
  SUBCLASS (AeccDbSectionCorridor)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbSectionLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionCorridorPointLabeling)
  AEC_BASE (AECCDbSectionLabeling);
  SUBCLASS (AeccDbSectionCorridorPointLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionCrossingLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSectionCrossingLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionDataBandLabeling)
  AEC_BASE (AECCDbSectionBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionGradeBreakLabeling)
  AEC_BASE (AECCDbSectionLabeling);
  SUBCLASS (AeccDbSectionGradeBreakLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionLabelsDlgTemplate)
  AEC_BASE (AECCDbAlignStnLabelsDlgTemplate);
  SUBCLASS (AeccDbSectionLabelsDlgTemplate)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionOffsetLabeling)
  AEC_BASE (AECCDbSectionLabeling);
  SUBCLASS (AeccDbSectionOffsetLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionMinorOffsetLabeling)
  AEC_BASE (AECCDbSectionOffsetLabeling);
  SUBCLASS (AeccDbSectionMinorOffsetLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionPipeNetwork)
  AEC_BASE (AECCDbSection);
  SUBCLASS (AeccDbSectionPipeNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionPressurePipeNetwork)
  AEC_BASE (AECCDbSection);
  SUBCLASS (AeccDbSectionPressurePipeNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionProjection)
  AEC_BASE (AECCDbSection);
  SUBCLASS (AeccDbSectionProjection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionProjectionLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSectionProjectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionSegmentBandLabeling)
  AEC_BASE (AECCDbSectionBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionSegmentLabeling)
  AEC_BASE (AECCDbSectionLabeling);
  SUBCLASS (AeccDbSectionSegmentLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSectionStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionViewDepthLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSectionViewDepthLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionViewQuantityTakeoffTable)
  AEC_BASE (AECCDbScheduleTable);
  SUBCLASS (AeccDbSectionViewQuantityTakeoffTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSectionalDataBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSheet)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbSheet)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSheetStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSheetStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSlopePatternComponent)
  SUBCLASS (AECCSlopePatternComponent)
  FIELD_BS (line_lenght_type, 0);
  FIELD_BD (lenght, 0);
  FIELD_BD (percent_of_lenght, 0);
  FIELD_BD (maximum_lenght, 0);
  FIELD_BD (grade1, 0);
  FIELD_BD (percent_of_length1, 0);
  FIELD_BD (grade2, 0);
  FIELD_BD (percent_of_length2, 0);
  FIELD_CMC (color, 0);
  FIELD_HANDLE (line_type, 5, 0);
  FIELD_BL (line_weight, 0);
  FIELD_BS (offset_type, 0);
  FIELD_BD (offset_distance, 0);
  FIELD_BD (offset_percent_of_lenght, 0);
  FIELD_BD (offset_minimum_distance, 0);
  FIELD_BD (offset_maximum_distance, 0);
  FIELD_BS (pattern_start, 0);
  FIELD_BD (radial_offset_angle, 0);
  FIELD_B (unknown_b8, 0);
  FIELD_BS (offset_number_of_lines, 0);
  FIELD_BS (symbol_type, 0);
  FIELD_HANDLE (symbol_block_id, 5, 0);
  FIELD_BS (unknown_c8, 0);
  FIELD_BS (symbol_lenght_type, 0);
  FIELD_BD (symbol_lenght, 0);
  FIELD_BD (symbol_percent_of_lenght, 0);
  FIELD_BD (symbol_width_ratio, 0);
  FIELD_BS (symbol_number_of_lines, 0);
  FIELD_CMC (symbol_color, 0);
  FIELD_HANDLE (symbol_line_type, 5, 0);
  FIELD_BL (symbol_line_weight, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSlopePatternStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSlopePatternStyle)
  FIELD_BL (num_components, 0);
  AEC_REPEAT (_obj->num_components, pattern_components, Dwg_AECCDbSlopePatternStyle_pattern_components, i1)
      AEC_SUB (pattern_components[i1].component, AECCSlopePatternComponent);
  AEC_END_REPEAT (pattern_components)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSpanningPipeLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSpanningPipeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSpanningPipeProfileLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSpanningPipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSpeedBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AeccDbSpeedBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStaElevLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbStaElevLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStaOffsetLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbStaOffsetLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStationFormatStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbStationFormatStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStructure)
  AEC_BASE (AECCDbNetworkPart);
  SUBCLASS (AeccDbStructure)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStructureLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbStructureLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStructureProfileLabel)
  AEC_BASE (AECCDbPartProfileLabel);
  SUBCLASS (AeccDbStructureProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStructureRules)
  AEC_BASE (AECCDbNetworkPartRules);
  SUBCLASS (AeccDbStructureRules)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStructureSectionLabel)
  AEC_BASE (AECCDbPartSectionLabel);
  SUBCLASS (AeccDbStructureSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbStructureStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbStructureStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSubAssemblyStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSubAssemblyStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSubassembly)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbSubassembly)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSuperElevationBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSuperelevationDiagram)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbSuperelevationDiagram)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurface)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbSurface)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurfaceContourLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbSurfaceContourLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurfaceElevLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSurfaceElevLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurfaceGrid)
  AEC_BASE (AECCDbSurface);
  SUBCLASS (AeccDbSurfaceGrid)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurfaceSlopeLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSurfaceSlopeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurfaceStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSurfaceStyle)
  FIELD_RC (num_contour_traits, 0);
  AEC_REPEAT (_obj->num_contour_traits, contour_traits, Dwg_AECCDbSurfaceStyle_contour_traits, i1)
      FIELD_CMC (contour_traits[i1].unknown_0, 0);
      FIELD_HANDLE (contour_traits[i1].unknown_20, 5, 0);
      FIELD_HANDLE (contour_traits[i1].unknown_28, 5, 0);
      FIELD_CMC (contour_traits[i1].unknown_30, 0);
      FIELD_CMC (contour_traits[i1].unknown_50, 0);
      FIELD_BS (contour_traits[i1].unknown_70, 0);
      FIELD_BS (contour_traits[i1].unknown_74, 0);
  AEC_END_REPEAT (contour_traits)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSurfaceTin)
  AEC_BASE (AECCDbSurface);
  SUBCLASS (AeccDbSurfaceTin)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSvFigure)
  AEC_BASE (AECCDbFeatureLine);
  SUBCLASS (AeccDbSvFigure)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSvFigureLabel)
  AEC_BASE (AECCDbFeatureLabel);
  SUBCLASS (AeccDbSvFigureLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSvFigureSegmentLabel)
  AEC_BASE (AECCDbGeneralLabel);
  SUBCLASS (AeccDbSvFigureSegmentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSvFigureStyle)
  AEC_BASE (AECCDbFeatureLineStyle);
  SUBCLASS (AeccDbSvFigureStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSvNetwork)
  AEC_BASE (AECCDbEntity);
  SUBCLASS (AeccDbSvNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbSvNetworkStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbSvNetworkStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbTagManager)
  AEC_BASE (AECCDbXTreeNode);
  SUBCLASS (AeccDbTagManager)
  FIELD_BL (unknown_d8, 0);
  FIELD_BL (unknown_dc, 0);
  FIELD_BL (unknown_e0, 0);
  FIELD_BL (unknown_e4, 0);
  FIELD_BL (unknown_e8, 0);
  FIELD_BL (unknown_ec, 0);
  FIELD_BL (unknown_f0, 0);
  FIELD_BL (unknown_f4, 0);
  FIELD_BL (unknown_f8, 0);
  FIELD_BL (unknown_fc, 0);
  FIELD_BL (unknown_100, 0);
  FIELD_BL (unknown_104, 0);
  FIELD_BL (num_tags_108, 0);
  AEC_REPEAT (_obj->num_tags_108, tags_108, Dwg_AECCDbTagManager_tags_108, i1)
      FIELD_HANDLE (tags_108[i1].object, 4, 0);
      FIELD_BL (tags_108[i1].first, 0);
      FIELD_BL (tags_108[i1].second, 0);
  AEC_END_REPEAT (tags_108)
  FIELD_BL (num_tags_138, 0);
  AEC_REPEAT (_obj->num_tags_138, tags_138, Dwg_AECCDbTagManager_tags_138, i1)
      FIELD_HANDLE (tags_138[i1].object, 4, 0);
      FIELD_BL (tags_138[i1].first, 0);
      FIELD_BL (tags_138[i1].second, 0);
  AEC_END_REPEAT (tags_138)
  FIELD_BL (num_tags_168, 0);
  AEC_REPEAT (_obj->num_tags_168, tags_168, Dwg_AECCDbTagManager_tags_168, i1)
      FIELD_HANDLE (tags_168[i1].object, 4, 0);
      FIELD_BL (tags_168[i1].first, 0);
      FIELD_BL (tags_168[i1].second, 0);
  AEC_END_REPEAT (tags_168)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbTreeNodeCloneHelper)
  SUBCLASS (AeccDbTreeNodeCloneHelper)
  AECC_VERSION (AECCDbTreeNodeCloneHelper, 1);
  FIELD_BL (num_nodes, 0);
  HANDLE_VECTOR (nodes, num_nodes, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbTrueSectionPipeNetwork)
  SUBCLASS (AeccDbTrueSectionPipeNetwork)
  AECC_VERSION (AECCDbTrueSectionPipeNetwork, 1);
  FIELD_HANDLE (unknown_28, 4, 0);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECCDbTrueSectionPipeNetwork_items, i1)
      FIELD_HANDLE (items[i1].key, 5, 0);
      FIELD_BL (items[i1].num_parts, 0);
      AEC_REPEAT (_obj->items[i1].num_parts, items[i1].parts, Dwg_AECCDbTrueSectionPipeNetwork_parts, i2)
          FIELD_BL (items[i1].parts[i2].id, 0);
          FIELD_BL (items[i1].parts[i2].num_unknown_8, 0);
          HANDLE_VECTOR (items[i1].parts[i2].unknown_8, items[i1].parts[i2].num_unknown_8, 4, 0);
          FIELD_BL (items[i1].parts[i2].num_unknown_20, 0);
          HANDLE_VECTOR (items[i1].parts[i2].unknown_20, items[i1].parts[i2].num_unknown_20, 4, 0);
      AEC_END_REPEAT (items[i1].parts)
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbUsedPropertySetPathHost)
  SUBCLASS (AeccDbUsedPropertySetPathHost)
  AECC_VERSION (AECCDbUsedPropertySetPathHost, 1);
  FIELD_BL (num_mappings, 0);
  AEC_REPEAT (_obj->num_mappings, mappings, Dwg_AECCDbUsedPropertySetPathHost_mappings, i1)
      FIELD_T (mappings[i1].path, 0);
      FIELD_BL (mappings[i1].unknown_8, 0);
  AEC_END_REPEAT (mappings)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbUserDefinedAttribute)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbUserDefinedAttribute)
  AEC_SUB (default_value, AECCVariant);
  FIELD_BL (guid_name_id, 0);
  if ((_obj->guid_name_id & 0x80000000) != 0)
    {
      FIELD_T (guid_name, 0);
    }
  FIELD_T (type_name, 0);
  AEC_STR_FLAG (has_type_name, type_name);
  if (_obj->has_type_name)
    {
      if (aecc_version > 560)
        {
          AEC_STREQ_FLAG (type_name_is_AeccAttributeTypeInfoExpression, type_name, "AeccAttributeTypeInfoExpression");
          if (_obj->type_name_is_AeccAttributeTypeInfoExpression)
            {
              FIELD_T (expression, 0);
            }
        }
      FIELD_B (use_default_value, 0);
      FIELD_B (has_bounds, 0);
      if (_obj->has_bounds)
        {
          AEC_SUB (lower_bound, AECCVariant);
          AEC_SUB (upper_bound, AECCVariant);
        }
      if ((_obj->guid_name_id & 0x7f000000) == 0x0d000000)
        {
          FIELD_BL (num_enum_values, 0);
          AEC_T_VECTOR (enum_values, num_enum_values, 0);
        }
      if (aecc_version > 460)
        {
          FIELD_HANDLE (attribute_node, 5, 0);
        }
      if (aecc_version > 542)
        {
          FIELD_B (unknown_140, 0);
          FIELD_T (display_name, 0);
        }
      FIELD_T (attribute_description, 0);
      AEC_SUB (udp_classification_name, AECCSmartString);
      if (aecc_version > 443)
        {
          FIELD_BL (unknown_160, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbUserDefinedAttributeClassification)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbUserDefinedAttributeClassification)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAHighLowPointArcImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_BL (is_crest, 0);
  FIELD_2RD (unknown_58, 0);
  FIELD_BD (unknown_68, 0);
  FIELD_BD (unknown_70, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAHighLowPointArc)
  SUBCLASS (AECCVAHighLowPointArc)
  AEC_SUB (imp, AECCVAHighLowPointArcImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFixedArcHLPtInfos)
  SUBCLASS (AeccDbVAlignFixedArcHLPtInfos)
  AECC_VERSION (AECCDbVAlignFixedArcHLPtInfos, 1);
  FIELD_BL (num_entities, 0);
  AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCDbVAlignFixedArcHLPtInfos_entities, i1)
      AEC_SUB (entities[i1].entity, AECCVAHighLowPointArc);
  AEC_END_REPEAT (entities)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAHighLowPointParabolaImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_BL (is_crest, 0);
  FIELD_BL (unknown_58, 0);
  FIELD_2RD (unknown_60, 0);
  FIELD_BD (unknown_70, 0);
  FIELD_BD (unknown_78, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAHighLowPointParabola)
  SUBCLASS (AECCVAHighLowPointParabola)
  AEC_SUB (imp, AECCVAHighLowPointParabolaImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFixedParabolaHLPtInfos)
  SUBCLASS (AeccDbVAlignFixedParabolaHLPtInfos)
  AECC_VERSION (AECCDbVAlignFixedParabolaHLPtInfos, 1);
  FIELD_BL (num_entities, 0);
  AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCDbVAlignFixedParabolaHLPtInfos_entities, i1)
      AEC_SUB (entities[i1].entity, AECCVAHighLowPointParabola);
  AEC_END_REPEAT (entities)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFixedParabolaHLPtPatsPeakInfos)
  SUBCLASS (AeccDbVAlignFixedParabolaHLPtPatsPeakInfos)
  AECC_VERSION (AECCDbVAlignFixedParabolaHLPtPatsPeakInfos, 1);
  FIELD_BL (num_infos, 0);
  AEC_REPEAT (_obj->num_infos, infos, Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos_infos, i1)
      FIELD_BL (infos[i1].unknown_0, 0);
      FIELD_BL (infos[i1].unknown_4, 0);
  AEC_END_REPEAT (infos)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFloatTangentGradeLenInfos)
  SUBCLASS (AeccDbVAlignFloatTangentGradeLenInfos)
  AECC_VERSION (AECCDbVAlignFloatTangentGradeLenInfos, 1);
  FIELD_BL (num_unknown_20, 0);
  FIELD_VECTOR (unknown_20, BL, num_unknown_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFreeCircleInfos)
  SUBCLASS (AeccDbVAlignFreeCircleInfos)
  AECC_VERSION (AECCDbVAlignFreeCircleInfos, 1);
  FIELD_BL (num_entities, 0);
  AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCDbVAlignFreeCircleInfos_entities, i1)
      FIELD_BL (entities[i1].id, 0);
      FIELD_BL (entities[i1].prev_id, 0);
      FIELD_BL (entities[i1].next_id, 0);
      FIELD_BL (entities[i1].type, 0);
      FIELD_2RD (entities[i1].point, 0);
      FIELD_BD (entities[i1].value, 0);
  AEC_END_REPEAT (entities)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFreeCurveConstraintLockInfos)
  SUBCLASS (AeccDbVAlignFreeCurveConstraintLockInfos)
  AECC_VERSION (AECCDbVAlignFreeCurveConstraintLockInfos, 1);
  FIELD_BL (num_infos, 0);
  AEC_REPEAT (_obj->num_infos, infos, Dwg_AECCDbVAlignFreeCurveConstraintLockInfos_infos, i1)
      FIELD_BL (infos[i1].unknown_0, 0);
      FIELD_B (infos[i1].unknown_4, 0);
  AEC_END_REPEAT (infos)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignFreeParabolaPassPtInfos)
  SUBCLASS (AeccDbVAlignFreeParabolaPassPtInfos)
  AECC_VERSION (AECCDbVAlignFreeParabolaPassPtInfos, 1);
  FIELD_BL (num_entities, 0);
  AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCDbVAlignFreeParabolaPassPtInfos_entities, i1)
      FIELD_BL (entities[i1].id, 0);
      FIELD_BL (entities[i1].prev_id, 0);
      FIELD_BL (entities[i1].next_id, 0);
      FIELD_3BD (entities[i1].pass_point, 0);
  AEC_END_REPEAT (entities)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignNotificationInfos)
  SUBCLASS (AeccDbVAlignNotificationInfos)
  AECC_VERSION (AECCDbVAlignNotificationInfos, 1);
  FIELD_BL (num_entity_ids, 0);
  FIELD_VECTOR (entity_ids, BL, num_entity_ids, 0);
  FIELD_B (unknown_38, 0);
  FIELD_B (unknown_39, 0);
  FIELD_B (unknown_3a, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignStnLabelsDlgTemplate)
  AEC_BASE (AECCDbAlignStnLabelsDlgTemplate);
  SUBCLASS (AeccDbVAlignStnLabelsDlgTemplate)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignment)
  AEC_BASE (AECCDbFeature);
  SUBCLASS (AeccDbVAlignment)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbVAlignmentLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentCrestCurveLabeling)
  AEC_BASE (AECCDbVAlignmentLabeling);
  SUBCLASS (AeccDbVAlignmentCrestCurveLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentDesignCheckSet)
  AEC_BASE (AECCDbAlignmentDesignCheckSet);
  SUBCLASS (AeccDbVAlignmentDesignCheckSet)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentHAGeomPointLabeling)
  AEC_BASE (AECCDbVAlignmentLabeling);
  SUBCLASS (AeccDbVAlignmentHAGeomPointLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentLineLabeling)
  AEC_BASE (AECCDbVAlignmentLabeling);
  SUBCLASS (AeccDbVAlignmentLineLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentStationLabeling)
  AEC_BASE (AECCDbVAlignmentLabeling);
  SUBCLASS (AeccDbVAlignmentStationLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentMinorStationLabeling)
  AEC_BASE (AECCDbVAlignmentStationLabeling);
  SUBCLASS (AeccDbVAlignmentMinorStationLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentPVILabeling)
  AEC_BASE (AECCDbVAlignmentLabeling);
  SUBCLASS (AeccDbVAlignmentPVILabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentSagCurveLabeling)
  AEC_BASE (AECCDbVAlignmentLabeling);
  SUBCLASS (AeccDbVAlignmentSagCurveLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbVAlignmentStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVAlignmentStyleExtension)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbVAlignmentStyleExtension)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbVerticalGeometryBandLabeling)
  AEC_BASE (AECCDbProfileBandLabeling);
  SUBCLASS (AECCLand100)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignment)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewAlignment)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewAlignmentCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewLabeling)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentCantLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentCantLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentCurveLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentCurveLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentDesignSpeedLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentDesignSpeedLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentGeomPointLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentGeomPointLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentIndexedPILabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentIndexedPILabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentMinorStationLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentMinorStationLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentPILabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentPILabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentPILabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentPILabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentSpiralLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentSpiralLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentStaEquLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentStaEquLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentStationLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentStationLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentSuperelevationLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentSuperelevationLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewAlignmentTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentTangentLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentTangentLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAlignmentVAGeomPointLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAlignmentVAGeomPointLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAppurtenanceLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAppurtenanceLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAppurtenanceProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewAppurtenanceProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewAssembly)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewAssembly)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewCatchmentAreaLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewCatchmentAreaLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewCorridor)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewCorridor)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewCrossingPipeProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewCrossingPipeProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewCrossingPressurePipeProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewCrossingPressurePipeProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewCurveScheduleTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewCurveScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFace)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewFace)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFaceScheduleTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewFaceScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFeature)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewFeature)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFeatureLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewFeatureLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFittingLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewFittingLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFittingProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewFittingProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFlowSegmentLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewFlowSegmentLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFrame)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbViewFrame)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFrameGroup)
  AEC_BASE (AECCDbGeo);
  SUBCLASS (AeccDbViewFrameGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFrameLabeling)
  AEC_BASE (AECCDbAutoFeatureLabeling);
  SUBCLASS (AeccDbViewFrameLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewFrameStyle)
  AEC_BASE (AECCDbStyle);
  SUBCLASS (AeccDbViewFrameStyle)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewGeneralLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewGeneralLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewHorizontalGeometryBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewHorizontalGeometryBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewIntersectionLocationLabel)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewIntersectionLocationLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewLegendScheduleTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewLegendScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewLineBetweenPointsLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewLineBetweenPointsLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewLotLine)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewLotLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewLotLineCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewLotLineCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewLotLineScheduleTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewLotLineScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewMatchLineLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewMatchLineLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewNoteLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewNoteLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewOffsetElevLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewOffsetElevLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewParcelBoundary)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewParcelBoundary)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewParcelFaceLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewParcelFaceLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewParcelSegmentLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewParcelSegmentLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewParcelSegmentTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewParcelSegmentTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPipeAndStructureTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewPipeAndStructureTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPipeLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPipeLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPipeNetworkBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPipeNetworkBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPipeProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPipeProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPipeSectionLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPipeSectionLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPointEnt)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewPointEnt)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPointGroup)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewPointGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPointScheduleTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewPointScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPortNode)
  AEC_BASE (AECCDbTreeNode);
  SUBCLASS (AeccDbViewPortNode)
  FIELD_HANDLE (viewport, 4, 0);
  FIELD_T (viewport_key, 0);
  FIELD_T (unknown_c8, 0);
  FIELD_T (unknown_d0, 0);
  FIELD_T (unknown_d8, 0);
  FIELD_T (unknown_e0, 0);
  FIELD_T (unknown_e8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPressurePartTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewPressurePartTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPressurePipeLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPressurePipeLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPressurePipeProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPressurePipeProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewPressurePipeSectionLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewPressurePipeSectionLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewProfileCrossingLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewProfileCrossingLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewProfileDataBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewProfileDataBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewProfileProjectionLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewProfileProjectionLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewProfileViewDepthLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewProfileViewDepthLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewRehabNoteLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewRehabNoteLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewRightofWay)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewRightofWay)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSampleLineLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSampleLineLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionCorridorPointLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionCorridorPointLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionCrossingLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionCrossingLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionDataBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionDataBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionGradeBreakLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionGradeBreakLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionMinorOffsetLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionMinorOffsetLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionOffsetLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionOffsetLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionProjectionLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionProjectionLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionSegmentBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionSegmentBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionSegmentLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionSegmentLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionViewDepthLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionViewDepthLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSectionalDataBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSectionalDataBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSpanningPipeLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSpanningPipeLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSpanningPipeProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSpanningPipeProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewStaElevLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewStaElevLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewStaOffsetLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewStaOffsetLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewStructureLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewStructureLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewStructureProfileLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewStructureProfileLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewStructureSectionLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewStructureSectionLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSubassembly)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewSubassembly)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSuperElevationBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSuperElevationBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSurfaceContourLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSurfaceContourLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSurfaceElevLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSurfaceElevLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSurfaceSlopeLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSurfaceSlopeLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvFigure)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewSvFigure)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvFigureCSV)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewSvFigureCSV)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvFigureLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSvFigureLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvFigureProfile)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewSvFigureProfile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvFigureSection)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewSvFigureSection)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvFigureSegmentLabel)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewSvFigureSegmentLabel)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewSvNetwork)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewSvNetwork)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewTangentIntersectionTable)
  AEC_BASE (AECCDbDispRep);
  SUBCLASS (AeccDbViewTangentIntersectionTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentCrestCurveLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentCrestCurveLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentHAGeomPointLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentHAGeomPointLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentLineLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentLineLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentMinorStationLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentMinorStationLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentPVILabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentPVILabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentSagCurveLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentSagCurveLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVAlignmentStationLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVAlignmentStationLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewVerticalGeometryBandLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewVerticalGeometryBandLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCDbViewViewFrameLabeling)
  AEC_BASE (AECCDbViewLabeling);
  SUBCLASS (AeccDbViewViewFrameLabeling)
  FIELD_BS (class_version, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCFormatManagerItem)
  SUBCLASS (AECCFormatManagerItem)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraph_AECCAxisCache)
  FIELD_BL (cache_type, 0);
  if (aecc_version < 361)
    {
      FIELD_3BD (cache_vector_r1, 0);
    }
  FIELD_BD (cache_double1, 0);
  FIELD_BD (cache_double2, 0);
  FIELD_BD (cache_double3, 0);
  if (aecc_version >= 476)
    {
      FIELD_3BD (cache_vector1, 0);
      FIELD_3BD (cache_vector2, 0);
      FIELD_3BD (cache_vector3, 0);
      FIELD_BD (cache_double4, 0);
      FIELD_BD (cache_double5, 0);
      FIELD_BD (cache_double6, 0);
    }
  FIELD_BL (cache_int1, 0);
  FIELD_BL (cache_int2, 0);
  FIELD_T (cache_text1, 0);
  FIELD_T (cache_text2, 0);
  FIELD_BL (num_cache_titles, 0);
  AEC_REPEAT (_obj->num_cache_titles, cache_titles, Dwg_AECCGraph_AECCAxisCache_cache_titles, i1)
      FIELD_BL (cache_titles[i1].type, 0);
      FIELD_T (cache_titles[i1].text1, 0);
      FIELD_T (cache_titles[i1].text2, 0);
      FIELD_BL (cache_titles[i1].unknown_int, 0);
      AEC_SUB (cache_titles[i1].text, AECCBinaryDataString);
      FIELD_BD (cache_titles[i1].height, 0);
      FIELD_3BD (cache_titles[i1].position, 0);
      FIELD_3BD (cache_titles[i1].direction, 0);
      FIELD_BD (cache_titles[i1].double1, 0);
      FIELD_BD (cache_titles[i1].double2, 0);
      FIELD_BD (cache_titles[i1].double3, 0);
      FIELD_BL (cache_titles[i1].location, 0);
  AEC_END_REPEAT (cache_titles)
  FIELD_BL (cache_int3, 0);
  FIELD_BD (cache_double7, 0);
  FIELD_BD (cache_double8, 0);
  FIELD_BD (cache_double9, 0);
  FIELD_BD (cache_double10, 0);
  if (aecc_version >= 476)
    {
      FIELD_BD (cache_double11, 0);
    }
  FIELD_BL (num_cache_ticks, 0);
  AEC_REPEAT (_obj->num_cache_ticks, cache_ticks, Dwg_AECCGraph_AECCAxisCache_cache_ticks, i1)
      FIELD_BL (cache_ticks[i1].tick_type, 0);
      FIELD_3BD (cache_ticks[i1].position, 0);
      FIELD_3BD (cache_ticks[i1].direction, 0);
      FIELD_3BD (cache_ticks[i1].unknown_vector, 0);
      FIELD_BD (cache_ticks[i1].value, 0);
  AEC_END_REPEAT (cache_ticks)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphAxis)
  SUBCLASS (AECCGraphAxis)
  FIELD_BL (type, 0);
  FIELD_3BD (unknown_20, 0);
  FIELD_3BD (axis_vector, 0);
  FIELD_3BD (unknown_50, 0);
  FIELD_3BD (unknown_68, 0);
  FIELD_BL (unknown_80, 0);
  AEC_SUB (title, AECCBinaryDataString);
  FIELD_BD (unknown_90, 0);
  FIELD_3BD (title_insertion_point, 0);
  FIELD_3BD (title_offset, 0);
  FIELD_BD (title_text_height, 0);
  FIELD_BD (unknown_d0, 0);
  FIELD_BD (title_rotation, 0);
  FIELD_BL (unknown_e0, 0);
  if (aecc_version < 678)
    {
      AEC_SUB (cache, AECCGraph_AECCAxisCache);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphComp)
  SUBCLASS (AECCGraphComp)
  FIELD_3BD (origin, 0);
  FIELD_T (view_name, 0);
  FIELD_T (view_description, 0);
  FIELD_BL (graph_type, 0);
  FIELD_BL (flags, 0);
  FIELD_3BD (botom_left_in_cs, 0);
  FIELD_3BD (origin_in_cs, 0);
  FIELD_3BD (top_right_in_cs, 0);
  FIELD_3BD (botom_left_with_offset, 0);
  FIELD_3BD (origin_with_offset, 0);
  FIELD_3BD (top_right, 0);
  FIELD_BL (unknown_48, 0);
  AEC_SUB (title, AECCBinaryDataString);
  FIELD_BD (unknown_58, 0);
  FIELD_3BD (title_insertion_point, 0);
  FIELD_3BD (title_offset, 0);
  FIELD_BD (title_text_height, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BL (title_location, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphCurvesLabel)
  AEC_BASE (AECCAlignmentLabelItem);
  SUBCLASS (AECCGraphCurvesLabel)
  FIELD_BL (num_unknown_88, 0);
  FIELD_VECTOR (unknown_88, BL, num_unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraph_AECCPartCache)
  FIELD_BL (cache_type, 0);
  FIELD_3BD (cache_origin, 0);
  FIELD_BL (num_cache_ticks, 0);
  AEC_REPEAT (_obj->num_cache_ticks, cache_ticks, Dwg_AECCGraph_AECCPartCache_cache_ticks, i1)
      FIELD_BL (cache_ticks[i1].type, 0);
      FIELD_3BD (cache_ticks[i1].position, 0);
      FIELD_3BD (cache_ticks[i1].direction, 0);
  AEC_END_REPEAT (cache_ticks)
  FIELD_BL (num_cache_lines, 0);
  AEC_REPEAT (_obj->num_cache_lines, cache_lines, Dwg_AECCGraph_AECCPartCache_cache_lines, i1)
      FIELD_3BD (cache_lines[i1].point1, 0);
      FIELD_3BD (cache_lines[i1].point2, 0);
      FIELD_3BD (cache_lines[i1].point3, 0);
  AEC_END_REPEAT (cache_lines)
  FIELD_BL (num_cache_parts, 0);
  AEC_REPEAT (_obj->num_cache_parts, cache_parts, Dwg_AECCGraph_AECCPartCache_cache_parts, i1)
      FIELD_BL (cache_parts[i1].type, 0);
      FIELD_3BD (cache_parts[i1].point1, 0);
      FIELD_3BD (cache_parts[i1].point2, 0);
      FIELD_T (cache_parts[i1].text1, 0);
      FIELD_T (cache_parts[i1].text2, 0);
      FIELD_T (cache_parts[i1].text3, 0);
      FIELD_BL (cache_parts[i1].num_points, 0);
      AEC_REPEAT (_obj->cache_parts[i1].num_points, cache_parts[i1].points, Dwg_AECCGraph_AECCPartCache_points, i2)
          FIELD_BL (cache_parts[i1].points[i2].type, 0);
          FIELD_3BD (cache_parts[i1].points[i2].point, 0);
      AEC_END_REPEAT (cache_parts[i1].points)
  AEC_END_REPEAT (cache_parts)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphGridComp)
  SUBCLASS (AECCGraphGridComp)
  FIELD_BL (graph_type, 0);
  FIELD_BL (flags, 0);
  FIELD_3BD (origin, 0);
  FIELD_3BD (unknown_140, 0);
  FIELD_BD (unknown_158, 0);
  FIELD_BD (vertical_scale, 0);
  FIELD_BL (unknown_168, 0);
  FIELD_BL (unknown_16c, 0);
  FIELD_T (view_name, 0);
  FIELD_T (view_description, 0);
  FIELD_BL (unknown_48, 0);
  AEC_SUB (title, AECCBinaryData);
  FIELD_BD (unknown_58, 0);
  FIELD_3BD (title_insertion_point, 0);
  FIELD_3BD (title_offset, 0);
  FIELD_BD (title_text_height, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BL (title_location, 0);
  FIELD_3BD (botom_left_in_cs, 0);
  FIELD_3BD (origin_in_cs, 0);
  FIELD_3BD (top_right_in_cs, 0);
  FIELD_BL (num_axes, 0);
  AEC_REPEAT (_obj->num_axes, axes, Dwg_AECCGraphGridComp_axes, i1)
      AEC_SUB (axes[i1].axis, AECCGraphAxis);
  AEC_END_REPEAT (axes)
  if (aecc_version < 584)
    {
      AEC_SUB (cache, AECCGraph_AECCPartCache);
    }
  FIELD_3BD (botom_left_with_offset, 0);
  FIELD_3BD (origin_with_offset, 0);
  FIELD_3BD (top_right, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphGridComp_rd2007)
  FIELD_BL (graph_type, 0);
  FIELD_BL (flags, 0);
  FIELD_3BD (origin, 0);
  FIELD_3BD (unknown_140, 0);
  FIELD_BD (unknown_158, 0);
  FIELD_BD (vertical_scale, 0);
  FIELD_BL (unknown_168, 0);
  FIELD_BL (unknown_16c, 0);
  FIELD_T (view_name, 0);
  FIELD_T (view_description, 0);
  FIELD_BL (unknown_48, 0);
  AEC_SUB (title, AECCBinaryDataString);
  FIELD_BD (unknown_58, 0);
  FIELD_3BD (title_insertion_point, 0);
  FIELD_3BD (title_offset, 0);
  FIELD_BD (title_text_height, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_BD (unknown_a0, 0);
  FIELD_BL (title_location, 0);
  FIELD_3BD (botom_left_in_cs, 0);
  FIELD_3BD (origin_in_cs, 0);
  FIELD_3BD (top_right_in_cs, 0);
  FIELD_BL (num_axes, 0);
  AEC_REPEAT (_obj->num_axes, axes, Dwg_AECCGraphGridComp_rd2007_axes, i1)
      AEC_SUB (axes[i1].axis, AECCGraphAxis);
  AEC_END_REPEAT (axes)
  AEC_SUB (cache, AECCGraph_AECCPartCache);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphLine)
  SUBCLASS (AECCGraphLine)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphSegmentLabel)
  AEC_BASE (AECCAlignmentLabelItem);
  SUBCLASS (AECCGraphSegmentLabel)
  FIELD_BL (num_unknown_88, 0);
  FIELD_VECTOR (unknown_88, BL, num_unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCGraphSplitPart)
  SUBCLASS (AECCGraphSplitPart)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpEnt)
  AEC_BASE (AECImpEnt);
  SUBCLASS (AeccImpEnt)
  AECC_VERSION (AECCImpEnt, 1);
  FIELD_RC (flags, 0);
  aecc_reference = ((_obj->flags & 2) != 0) ? 1 : 0;
  AEC_SUB (name, AECCSmartString);
  FIELD_T (description, 0);
  FIELD_B (has_properties, 0);
  if (_obj->has_properties)
    {
      AEC_SUB (properties, AECCVariantArray);
      if (aecc_version >= 582)
        {
          FIELD_B (unknown_a8, 0);
        }
    }
  if ((_obj->flags & 2) == 0)
    {
      FIELD_BL (num_label_overrides, 0);
      AEC_REPEAT (_obj->num_label_overrides, label_overrides, Dwg_AECCImpEnt_label_overrides, i1)
          FIELD_BL (label_overrides[i1].unknown_0, 0);
          FIELD_3BD (label_overrides[i1].unknown_8, 0);
          FIELD_B (label_overrides[i1].unknown_20, 0);
      AEC_END_REPEAT (label_overrides)
    }
  else
    {
      FIELD_T (unknown_e8, 0);
      FIELD_T (unknown_f0, 0);
      FIELD_BL (unknown_f8, 0);
      FIELD_BL (unknown_fc, 0);
      FIELD_TF (unknown_100, 8, 0);
      FIELD_TF (unknown_108, 4, 0);
      FIELD_BL (reference_handle_lo, 0);
      FIELD_BL (reference_handle_hi, 0);
      FIELD_BL (unknown_118, 0);
    }
  FIELD_TF (guid, 16, 0);
  if (aecc_version >= 1106)
    {
      FIELD_HANDLE (unknown_b0, 4, 0);
    }
  if (aecc_version > 360 && aecc_version < 582)
    {
      FIELD_BL (num_unknown_r1, 0);
      AEC_REPEAT (_obj->num_unknown_r1, unknown_r1, Dwg_AECCImpEnt_unknown_r1, i1)
          FIELD_BL (unknown_r1[i1].unknown_a, 0);
          FIELD_BL (unknown_r1[i1].unknown_b, 0);
      AEC_END_REPEAT (unknown_r1)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFeature)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpFeature)
  FIELD_BL (unknown_128, 0);
  FIELD_HANDLE (feature_style, 5, 0);
  FIELD_BL (feature_id, 0);
  FIELD_B (unknown_13c, 0);
  FIELD_BL (unknown_140, 0);
  FIELD_BL (unknown_144, 0);
  if (_obj->unknown_144 == 0)
    {
      FIELD_HANDLE (unknown_148, 5, 0);
    }
  if (aecc_version >= 1214)
    {
      FIELD_HANDLE (unknown_150, 4, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSuperElevationRegion)
  SUBCLASS (AECCSuperElevationRegion)
  FIELD_BL (id, 0);
  FIELD_BD (start_station, 0);
  FIELD_BD (end_station, 0);
  FIELD_BD (design_speed1, 0);
  FIELD_BD (design_speed2, 0);
  FIELD_T (unknown_40, 0);
  if (aecc_version >= 678)
    {
      FIELD_T (unknown_48, 0);
    }
  FIELD_T (unknown_50, 0);
  FIELD_T (unknown_58, 0);
  FIELD_T (unknown_60, 0);
  FIELD_BL (corridor_type, 0);
  FIELD_BL (cross_section_shape, 0);
  FIELD_BD (nominal_width, 0);
  FIELD_BD (normal_lane_slope, 0);
  FIELD_BD (normal_shoulder_slope, 0);
  FIELD_BL (design_speed_look_up, 0);
  FIELD_BL (radius_look_up, 0);
  FIELD_BL (outside_super_elev, 0);
  FIELD_BD (outside_val, 0);
  FIELD_BL (inside_super_elev, 0);
  FIELD_BD (inside_val, 0);
  FIELD_BL (unknown_b0, 0);
  FIELD_BL (station_rounding, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignment)
  AEC_BASE (AECCImpFeature);
  SUBCLASS (AeccImpAlignment)
  if (aecc_version < 582)
    {
      FIELD_BL (num_unknown_5b8, 0);
      AEC_REPEAT (_obj->num_unknown_5b8, unknown_5b8, Dwg_AECCImpAlignment_unknown_5b8, i1)
          AEC_SUB (unknown_5b8[i1].item, AECCAlignmentMajorStationLabel);
      AEC_END_REPEAT (unknown_5b8)
      FIELD_BL (num_unknown_5c0, 0);
      AEC_REPEAT (_obj->num_unknown_5c0, unknown_5c0, Dwg_AECCImpAlignment_unknown_5c0, i1)
          AEC_SUB (unknown_5c0[i1].item, AECCAlignmentMinorStationLabel);
      AEC_END_REPEAT (unknown_5c0)
      FIELD_BL (num_unknown_5c8, 0);
      AEC_REPEAT (_obj->num_unknown_5c8, unknown_5c8, Dwg_AECCImpAlignment_unknown_5c8, i1)
          AEC_SUB (unknown_5c8[i1].item, AECCAlignmentGeometryPointLabel);
      AEC_END_REPEAT (unknown_5c8)
      FIELD_BL (num_unknown_5d0, 0);
      AEC_REPEAT (_obj->num_unknown_5d0, unknown_5d0, Dwg_AECCImpAlignment_unknown_5d0, i1)
          AEC_SUB (unknown_5d0[i1].item, AECCAlignmentMajorStationLabel);
      AEC_END_REPEAT (unknown_5d0)
      FIELD_BL (num_unknown_5d8, 0);
      AEC_REPEAT (_obj->num_unknown_5d8, unknown_5d8, Dwg_AECCImpAlignment_unknown_5d8, i1)
          AEC_SUB (unknown_5d8[i1].item, AECCAlignmentMajorStationLabel);
      AEC_END_REPEAT (unknown_5d8)
      FIELD_BL (num_unknown_5e0, 0);
      AEC_REPEAT (_obj->num_unknown_5e0, unknown_5e0, Dwg_AECCImpAlignment_unknown_5e0, i1)
          AEC_SUB (unknown_5e0[i1].item, AECCAlignmentSegmentLabel);
      AEC_END_REPEAT (unknown_5e0)
      FIELD_BL (num_unknown_5e8, 0);
      AEC_REPEAT (_obj->num_unknown_5e8, unknown_5e8, Dwg_AECCImpAlignment_unknown_5e8, i1)
          AEC_SUB (unknown_5e8[i1].item, AECCAlignmentSegmentLabel);
      AEC_END_REPEAT (unknown_5e8)
      FIELD_BL (num_unknown_5f0, 0);
      AEC_REPEAT (_obj->num_unknown_5f0, unknown_5f0, Dwg_AECCImpAlignment_unknown_5f0, i1)
          AEC_SUB (unknown_5f0[i1].item, AECCAlignmentSegmentLabel);
      AEC_END_REPEAT (unknown_5f0)
      FIELD_BL (num_unknown_5f8, 0);
      AEC_REPEAT (_obj->num_unknown_5f8, unknown_5f8, Dwg_AECCImpAlignment_unknown_5f8, i1)
          AEC_SUB (unknown_5f8[i1].item, AECCAlignmentTangentIntersectionLabel);
      AEC_END_REPEAT (unknown_5f8)
      AEC_REPEAT (6, unknown_bl6, Dwg_AECCImpAlignment_unknown_bl6, i1)
          FIELD_BL (unknown_bl6[i1].value, 0);
      AEC_END_REPEAT (unknown_bl6)
      FIELD_HANDLE (unknown_160, 4, 0);
      FIELD_HANDLE (unknown_168, 5, 0);
      FIELD_BL (unknown_bl7, 0);
      FIELD_HANDLE (unknown_170, 5, 0);
    }
  FIELD_HANDLE (style, 5, 0);
  if (!aecc_reference)
    {
      FIELD_T (name, 0);
      FIELD_BL (station_ref_point_entity_id, 0);
      FIELD_BD (station_ref_point_param, 0);
      FIELD_BD (reference_point_station, 0);
      FIELD_B (unknown_1a0, 0);
      if (aecc_version >= 678)
        {
          FIELD_B (unknown_1a1, 0);
          FIELD_T (unknown_1a8, 0);
          FIELD_T (unknown_1b0, 0);
          FIELD_B (unknown_1b8, 0);
          FIELD_T (unknown_1c0, 0);
          FIELD_T (unknown_1c8, 0);
          FIELD_T (unknown_1d0, 0);
          FIELD_B (unknown_1d8, 0);
          FIELD_HANDLE (unknown_1e0, 5, 0);
        }
      FIELD_B (unknown_1e8, 0);
      if (aecc_version >= 929)
        {
          FIELD_B (unknown_601, 0);
          FIELD_B (unknown_602, 0);
          if (aecc_version >= 1032)
            {
              FIELD_BD (track_width, 0);
            }
          FIELD_B (unknown_603, 0);
        }
      FIELD_BL (first_main_entity_id, 0);
      FIELD_BL (num_entities, 0);
      AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCImpAlignment_entities, i1)
          AEC_SUB (entities[i1].entity, AECCAlignmentEntity);
      AEC_END_REPEAT (entities)
      FIELD_BL (num_v_alignments, 0);
      HANDLE_VECTOR (v_alignments, num_v_alignments, 4, 0);
      FIELD_BL (num_graph_profiles, 0);
      HANDLE_VECTOR (graph_profiles, num_graph_profiles, 4, 0);
      FIELD_BL (num_s_line_groups, 0);
      HANDLE_VECTOR (s_line_groups, num_s_line_groups, 4, 0);
      if (aecc_version >= 843)
        {
          FIELD_BL (num_unknown_2d8, 0);
          AEC_REPEAT (_obj->num_unknown_2d8, unknown_2d8, Dwg_AECCImpAlignment_unknown_2d8, i1)
              AEC_SUB (unknown_2d8[i1].item, AECCAlignmentUnkSubObj);
          AEC_END_REPEAT (unknown_2d8)
        }
      FIELD_BL (num_station_equations, 0);
      AEC_REPEAT (_obj->num_station_equations, station_equations, Dwg_AECCImpAlignment_station_equations, i1)
          AEC_SUB (station_equations[i1].equation, AECCAlignmentStationEquations);
      AEC_END_REPEAT (station_equations)
      FIELD_BS (unknown_268, 0);
      FIELD_BL (num_design_speeds, 0);
      AEC_REPEAT (_obj->num_design_speeds, design_speeds, Dwg_AECCImpAlignment_design_speeds, i1)
          AEC_SUB (design_speeds[i1].speed, AECCAlignmentDesignSpeed);
      AEC_END_REPEAT (design_speeds)
      FIELD_BD (station_index_increment, 0);
      if (aecc_version >= 843 && aecc_version < 1032)
        {
          FIELD_T (unknown_608, 0);
        }
      if (aecc_version < 756)
        {
          FIELD_BL (num_super_elevations, 0);
          AEC_REPEAT (_obj->num_super_elevations, super_elevations, Dwg_AECCImpAlignment_super_elevations, i1)
              AEC_SUB (super_elevations[i1].item, AECCAlignmentSuperElevation);
          AEC_END_REPEAT (super_elevations)
          FIELD_BL (num_entity_indexes, 0);
          AEC_REPEAT (_obj->num_entity_indexes, entity_indexes, Dwg_AECCImpAlignment_entity_indexes, i1)
              AEC_SUB (entity_indexes[i1].item, AECCAlignmentEntityIndex);
          AEC_END_REPEAT (entity_indexes)
          FIELD_BL (num_super_elevation_regions, 0);
          AEC_REPEAT (_obj->num_super_elevation_regions, super_elevation_regions, Dwg_AECCImpAlignment_super_elevation_regions, i1)
              AEC_SUB (super_elevation_regions[i1].item, AECCSuperElevationRegion);
          AEC_END_REPEAT (super_elevation_regions)
        }
      if (aecc_version >= 756 && aecc_version < 1032)
        {
          FIELD_BL (num_unknown_660, 0);
          AEC_REPEAT (_obj->num_unknown_660, unknown_660, Dwg_AECCImpAlignment_unknown_660, i1)
              AEC_SUB (unknown_660[i1].item, AECCAlignmentCrossSlope);
          AEC_END_REPEAT (unknown_660)
          FIELD_BL (num_unknown_678, 0);
          AEC_REPEAT (_obj->num_unknown_678, unknown_678, Dwg_AECCImpAlignment_unknown_678, i1)
              AEC_SUB (unknown_678[i1].item, AECCAlignmentCrossSlope);
          AEC_END_REPEAT (unknown_678)
          FIELD_BL (num_unknown_690, 0);
          AEC_REPEAT (_obj->num_unknown_690, unknown_690, Dwg_AECCImpAlignment_unknown_690, i1)
              AEC_SUB (unknown_690[i1].item, AECCAlignmentCrossSlope);
          AEC_END_REPEAT (unknown_690)
          FIELD_BL (num_unknown_6a8, 0);
          AEC_REPEAT (_obj->num_unknown_6a8, unknown_6a8, Dwg_AECCImpAlignment_unknown_6a8, i1)
              AEC_SUB (unknown_6a8[i1].item, AECCAlignmentCrossSlope);
          AEC_END_REPEAT (unknown_6a8)
          FIELD_BL (num_se_limits, 0);
          AEC_REPEAT (_obj->num_se_limits, se_limits, Dwg_AECCImpAlignment_se_limits, i1)
              AEC_SUB (se_limits[i1].item, AECCAlignmentSELimits);
          AEC_END_REPEAT (se_limits)
          FIELD_BL (num_se_lanes, 0);
          AEC_REPEAT (_obj->num_se_lanes, se_lanes, Dwg_AECCImpAlignment_se_lanes, i1)
              AEC_SUB (se_lanes[i1].item, AECCAlignmentSELane);
          AEC_END_REPEAT (se_lanes)
          FIELD_BL (num_curve_data, 0);
          AEC_REPEAT (_obj->num_curve_data, curve_data, Dwg_AECCImpAlignment_curve_data, i1)
              AEC_SUB (curve_data[i1].item, AECCAlignmentCurveData);
          AEC_END_REPEAT (curve_data)
          FIELD_B (unknown_604, 0);
          FIELD_BL (unknown_610, 0);
          FIELD_BL (num_curves, 0);
          AEC_REPEAT (_obj->num_curves, curves, Dwg_AECCImpAlignment_curves, i1)
              AEC_SUB (curves[i1].curve, AECCAlignmentCurve);
          AEC_END_REPEAT (curves)
        }
      if (aecc_version >= 1032)
        {
          FIELD_BL (unknown_628, 0);
          if (_obj->unknown_628 != 0)
            {
              FIELD_B (unknown_605, 0);
              FIELD_BL (num_curves, 0);
              AEC_REPEAT (_obj->num_curves, curves, Dwg_AECCImpAlignment_curves, i1)
                  AEC_SUB (curves[i1].curve, AECCAlignmentCurve);
              AEC_END_REPEAT (curves)
              if (_obj->unknown_628 == 1)
                {
                  FIELD_BL (num_curve_data, 0);
                  AEC_REPEAT (_obj->num_curve_data, curve_data, Dwg_AECCImpAlignment_curve_data, i1)
                      AEC_SUB (curve_data[i1].item, AECCAlignmentCurveData);
                  AEC_END_REPEAT (curve_data)
                }
              else
                {
                  FIELD_BL (num_cant_curve_data, 0);
                  AEC_REPEAT (_obj->num_cant_curve_data, cant_curve_data, Dwg_AECCImpAlignment_cant_curve_data, i1)
                      AEC_SUB (cant_curve_data[i1].item, AECCAlignmentCurveData_Cant);
                  AEC_END_REPEAT (cant_curve_data)
                }
            }
          if (_obj->unknown_628 == 1)
            {
              FIELD_BL (num_unknown_660, 0);
              AEC_REPEAT (_obj->num_unknown_660, unknown_660, Dwg_AECCImpAlignment_unknown_660, i1)
                  AEC_SUB (unknown_660[i1].item, AECCAlignmentCrossSlope);
              AEC_END_REPEAT (unknown_660)
              FIELD_BL (num_unknown_678, 0);
              AEC_REPEAT (_obj->num_unknown_678, unknown_678, Dwg_AECCImpAlignment_unknown_678, i1)
                  AEC_SUB (unknown_678[i1].item, AECCAlignmentCrossSlope);
              AEC_END_REPEAT (unknown_678)
              FIELD_BL (num_unknown_690, 0);
              AEC_REPEAT (_obj->num_unknown_690, unknown_690, Dwg_AECCImpAlignment_unknown_690, i1)
                  AEC_SUB (unknown_690[i1].item, AECCAlignmentCrossSlope);
              AEC_END_REPEAT (unknown_690)
              FIELD_BL (num_unknown_6a8, 0);
              AEC_REPEAT (_obj->num_unknown_6a8, unknown_6a8, Dwg_AECCImpAlignment_unknown_6a8, i1)
                  AEC_SUB (unknown_6a8[i1].item, AECCAlignmentCrossSlope);
              AEC_END_REPEAT (unknown_6a8)
              FIELD_BL (num_se_limits, 0);
              AEC_REPEAT (_obj->num_se_limits, se_limits, Dwg_AECCImpAlignment_se_limits, i1)
                  AEC_SUB (se_limits[i1].item, AECCAlignmentSELimits);
              AEC_END_REPEAT (se_limits)
              FIELD_BL (num_se_lanes, 0);
              AEC_REPEAT (_obj->num_se_lanes, se_lanes, Dwg_AECCImpAlignment_se_lanes, i1)
                  AEC_SUB (se_lanes[i1].item, AECCAlignmentSELane);
              AEC_END_REPEAT (se_lanes)
            }
        }
      if (aecc_version >= 843)
        {
          FIELD_BL (num_entity_indexes, 0);
          AEC_REPEAT (_obj->num_entity_indexes, entity_indexes, Dwg_AECCImpAlignment_entity_indexes, i1)
              AEC_SUB (entity_indexes[i1].item, AECCAlignmentEntityIndex);
          AEC_END_REPEAT (entity_indexes)
        }
      if (aecc_version >= 751)
        {
          FIELD_BL (alignment_type, 0);
          FIELD_BL (unknown_61c, 0);
          FIELD_BL (unknown_620, 0);
          FIELD_BL (unknown_624, 0);
          if (_obj->alignment_type == 3)
            {
              AEC_SUB (corner_radius_data, AECCCornerRadiusAlignmentData);
            }
          if (_obj->alignment_type == 5)
            {
              FIELD_BL (unknown_62c, 0);
            }
          if (_obj->alignment_type == 2)
            {
              AEC_SUB (offset_alignment_info, AECCDbOffsetAlignmentInfo);
            }
          FIELD_BL (num_masking_regions, 0);
          AEC_REPEAT (_obj->num_masking_regions, masking_regions, Dwg_AECCImpAlignment_masking_regions, i1)
              AEC_SUB (masking_regions[i1].item, AECCAlignmentMaskingRegion);
          AEC_END_REPEAT (masking_regions)
          if (aecc_version >= 929)
            {
              FIELD_BL (unknown_618, 0);
            }
        }
    }
  else
    {
      FIELD_T (name, 0);
      FIELD_B (unknown_188, 0);
      FIELD_BL (num_v_alignments, 0);
      HANDLE_VECTOR (v_alignments, num_v_alignments, 4, 0);
      FIELD_BL (num_graph_profiles, 0);
      HANDLE_VECTOR (graph_profiles, num_graph_profiles, 4, 0);
      FIELD_BL (num_s_line_groups, 0);
      HANDLE_VECTOR (s_line_groups, num_s_line_groups, 4, 0);
      if (aecc_version >= 751)
        {
          if (aecc_version >= 843)
            {
              FIELD_BL (num_unknown_2d8, 0);
              AEC_REPEAT (_obj->num_unknown_2d8, unknown_2d8, Dwg_AECCImpAlignment_unknown_2d8, i1)
                  AEC_SUB (unknown_2d8[i1].item, AECCAlignmentUnkSubObj);
              AEC_END_REPEAT (unknown_2d8)
            }
          FIELD_BL (alignment_type, 0);
          FIELD_BL (unknown_61c, 0);
          FIELD_BL (unknown_620, 0);
          FIELD_BL (unknown_624, 0);
          if (_obj->alignment_type == 3)
            {
              AEC_SUB (corner_radius_data, AECCCornerRadiusAlignmentData);
            }
          if (_obj->alignment_type == 5)
            {
              FIELD_BL (unknown_62c, 0);
            }
          if (_obj->alignment_type == 2)
            {
              AEC_SUB (offset_alignment_info, AECCDbOffsetAlignmentInfo);
            }
          if (aecc_version >= 929)
            {
              FIELD_BL (unknown_618, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSmartReferencePropSet)
  FIELD_RC (type, 0);
  if (_obj->type == 0 || _obj->type == 2)
    {
      FIELD_HANDLE (soft_target, 4, 0);
    }
  if (_obj->type == 1 || _obj->type == 3)
    {
      FIELD_HANDLE (target, 5, 0);
      FIELD_RC (flag, 0);
      FIELD_T (handle, 0);
    }
  if (_obj->type == 2 || _obj->type == 3)
    {
      FIELD_HANDLE (path, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCXRefHeader)
  FIELD_BS (header_version, 0);
  FIELD_T (name, 0);
  FIELD_BS (reference_version, 0);
  AEC_SUB (reference, AECCSmartReferencePropSet);
  FIELD_RCd (unknown_40, 0);
  FIELD_BS (unknown_42, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabelingComp)
  SUBCLASS (AECCLabelingComp)
  FIELD_HANDLE (target_object, 5, 0);
  FIELD_B (unknown_20, 0);
  AEC_SUB (properties, AECCVariantArray);
  if (aecc_version < 582)
    {
      FIELD_BL (unknown_40, 0);
    }
  else
    {
      FIELD_B (unknown_44, 0);
      FIELD_B (unknown_45, 0);
      FIELD_B (unknown_46, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabeling_Leaf)
  AEC_SUB (parameters, AECCVariantArray);
  if (aecc_version > 582)
    {
      FIELD_B (unknown_38, 0);
    }
  if (aecc_version < 678)
    {
      FIELD_HANDLE (feature_r1, 5, 0);
    }
  else
    {
      FIELD_RC (feature_type, 0);
      if (_obj->feature_type == 0 || _obj->feature_type == 1)
        {
          FIELD_HANDLE (feature, 5, 0);
        }
      if (_obj->feature_type == 1)
        {
          FIELD_T (feature_handle, 0);
          FIELD_RC (feature_flag, 0);
        }
    }
  if (aecc_version >= 582 && aecc_version < 678)
    {
      FIELD_B (unknown_r2, 0);
    }
  if (aecc_version < 678)
    {
      if (aecc_version < 583)
        {
          FIELD_B (unknown_r1, 0);
        }
    }
  else
    {
      FIELD_B (unknown_68, 0);
    }
  FIELD_BL (type, 0);
  FIELD_BL (num_unknown_70, 0);
  FIELD_VECTOR (unknown_70, BL, num_unknown_70, 0);
  if (aecc_version < 679)
    {
      FIELD_BL (num_components_r1, 0);
      AEC_REPEAT (_obj->num_components_r1, components_r1, Dwg_AECCLabeling_Leaf_components_r1, i1)
          AEC_SUB (components_r1[i1].component, AECCLabelingComp);
      AEC_END_REPEAT (components_r1)
    }
  else
    {
      FIELD_BL (num_viewport_components, 0);
      AEC_REPEAT (_obj->num_viewport_components, viewport_components, Dwg_AECCLabeling_Leaf_viewport_components, i1)
          FIELD_HANDLE (viewport_components[i1].viewport, 4, 0);
          FIELD_BL (viewport_components[i1].num_components, 0);
          AEC_REPEAT (_obj->viewport_components[i1].num_components, viewport_components[i1].components, Dwg_AECCLabeling_Leaf_components, i2)
              AEC_SUB (viewport_components[i1].components[i2].component, AECCLabelingComp);
          AEC_END_REPEAT (viewport_components[i1].components)
      AEC_END_REPEAT (viewport_components)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabeling_Group2)
  AEC_SUB (parameters, AECCVariantArray);
  if (aecc_version > 582)
    {
      FIELD_B (unknown_38, 0);
    }
  if (aecc_version < 678)
    {
      FIELD_HANDLE (feature_r1, 5, 0);
    }
  else
    {
      FIELD_RC (feature_type, 0);
      if (_obj->feature_type == 0 || _obj->feature_type == 1)
        {
          FIELD_HANDLE (feature, 5, 0);
        }
      if (_obj->feature_type == 1)
        {
          FIELD_T (feature_handle, 0);
          FIELD_RC (feature_flag, 0);
        }
    }
  if (aecc_version >= 582 && aecc_version < 678)
    {
      FIELD_B (unknown_r2, 0);
    }
  if (aecc_version < 678)
    {
      if (aecc_version < 583)
        {
          FIELD_B (unknown_r1, 0);
        }
    }
  else
    {
      FIELD_B (unknown_68, 0);
    }
  FIELD_BL (type, 0);
  FIELD_BL (num_unknown_70, 0);
  FIELD_VECTOR (unknown_70, BL, num_unknown_70, 0);
  if (aecc_version < 679)
    {
      FIELD_BL (num_components_r1, 0);
      AEC_REPEAT (_obj->num_components_r1, components_r1, Dwg_AECCLabeling_Group2_components_r1, i1)
          AEC_SUB (components_r1[i1].component, AECCLabelingComp);
      AEC_END_REPEAT (components_r1)
    }
  else
    {
      FIELD_BL (num_sub_labelings, 0);
      AEC_REPEAT (_obj->num_sub_labelings, sub_labelings, Dwg_AECCLabeling_Group2_sub_labelings, i1)
          if (_obj->type == 0x9009 || _obj->type == 0x900a)
            {
              AEC_UNSUPPORTED (AECCLabeling_Group2, "AECCLabeling nested too deep");
            }
          else
            {
              AEC_SUB (sub_labelings[i1].leaf, AECCLabeling_Leaf);
            }
      AEC_END_REPEAT (sub_labelings)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabeling_Group)
  AEC_SUB (parameters, AECCVariantArray);
  if (aecc_version > 582)
    {
      FIELD_B (unknown_38, 0);
    }
  if (aecc_version < 678)
    {
      FIELD_HANDLE (feature_r1, 5, 0);
    }
  else
    {
      FIELD_RC (feature_type, 0);
      if (_obj->feature_type == 0 || _obj->feature_type == 1)
        {
          FIELD_HANDLE (feature, 5, 0);
        }
      if (_obj->feature_type == 1)
        {
          FIELD_T (feature_handle, 0);
          FIELD_RC (feature_flag, 0);
        }
    }
  if (aecc_version >= 582 && aecc_version < 678)
    {
      FIELD_B (unknown_r2, 0);
    }
  if (aecc_version < 678)
    {
      if (aecc_version < 583)
        {
          FIELD_B (unknown_r1, 0);
        }
    }
  else
    {
      FIELD_B (unknown_68, 0);
    }
  FIELD_BL (type, 0);
  FIELD_BL (num_unknown_70, 0);
  FIELD_VECTOR (unknown_70, BL, num_unknown_70, 0);
  if (aecc_version < 679)
    {
      FIELD_BL (num_components_r1, 0);
      AEC_REPEAT (_obj->num_components_r1, components_r1, Dwg_AECCLabeling_Group_components_r1, i1)
          AEC_SUB (components_r1[i1].component, AECCLabelingComp);
      AEC_END_REPEAT (components_r1)
    }
  else
    {
      FIELD_BL (num_sub_labelings, 0);
      AEC_REPEAT (_obj->num_sub_labelings, sub_labelings, Dwg_AECCLabeling_Group_sub_labelings, i1)
          if (_obj->type == 0x9009 || _obj->type == 0x900a)
            {
              AEC_SUB (sub_labelings[i1].group, AECCLabeling_Group2);
            }
          else
            {
              AEC_SUB (sub_labelings[i1].leaf, AECCLabeling_Leaf);
            }
      AEC_END_REPEAT (sub_labelings)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabeling)
  SUBCLASS (AECCLabeling)
  AEC_SUB (parameters, AECCVariantArray);
  if (aecc_version > 582)
    {
      FIELD_B (unknown_38, 0);
    }
  if (aecc_version < 678)
    {
      FIELD_HANDLE (feature_r1, 5, 0);
    }
  else
    {
      FIELD_RC (feature_type, 0);
      if (_obj->feature_type == 0 || _obj->feature_type == 1)
        {
          FIELD_HANDLE (feature, 5, 0);
        }
      if (_obj->feature_type == 1)
        {
          FIELD_T (feature_handle, 0);
          FIELD_RC (feature_flag, 0);
        }
    }
  if (aecc_version >= 582 && aecc_version < 678)
    {
      FIELD_B (unknown_r2, 0);
    }
  if (aecc_version < 678)
    {
      if (aecc_version < 583)
        {
          FIELD_B (unknown_r1, 0);
        }
    }
  else
    {
      FIELD_B (unknown_68, 0);
    }
  FIELD_BL (type, 0);
  FIELD_BL (num_available_props, 0);
  FIELD_VECTOR (available_props, BL, num_available_props, 0);
  if (aecc_version < 679)
    {
      FIELD_BL (num_components_r1, 0);
      AEC_REPEAT (_obj->num_components_r1, components_r1, Dwg_AECCLabeling_components_r1, i1)
          AEC_SUB (components_r1[i1].component, AECCLabelingComp);
      AEC_END_REPEAT (components_r1)
    }
  else
    {
      FIELD_BL (num_sub_labelings, 0);
      AEC_REPEAT (_obj->num_sub_labelings, sub_labelings, Dwg_AECCLabeling_sub_labelings, i1)
          if (_obj->type == 0x9009 || _obj->type == 0x900a)
            {
              AEC_SUB (sub_labelings[i1].group, AECCLabeling_Group);
            }
          else
            {
              AEC_SUB (sub_labelings[i1].leaf, AECCLabeling_Leaf);
            }
      AEC_END_REPEAT (sub_labelings)
      FIELD_BL (num_viewport_components, 0);
      AEC_REPEAT (_obj->num_viewport_components, viewport_components, Dwg_AECCLabeling_viewport_components, i1)
          FIELD_HANDLE (viewport_components[i1].viewport, 4, 0);
          FIELD_BL (viewport_components[i1].num_components, 0);
          AEC_REPEAT (_obj->viewport_components[i1].num_components, viewport_components[i1].components, Dwg_AECCLabeling_components, i2)
              AEC_SUB (viewport_components[i1].components[i2].component, AECCLabelingComp);
          AEC_END_REPEAT (viewport_components[i1].components)
      AEC_END_REPEAT (viewport_components)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpLabeling)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpLabeling)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (base_entity_r1, 4, 0);
    }
  else
    {
      FIELD_HANDLE (unknown_128, 4, 0);
      AEC_SUB (base_entity, AECCXRefHeader);
    }
  FIELD_HANDLE (label_style, 5, 0);
  FIELD_BL (unknown_180, 0);
  if (aecc_version >= 582)
    {
      FIELD_B (is_multy_point, 0);
    }
  if (aecc_version > 678)
    {
      FIELD_BL (unknown_208, 0);
    }
  FIELD_BL (num_label_items, 0);
  AEC_REPEAT (_obj->num_label_items, label_items, Dwg_AECCImpLabeling_label_items, i1)
      AEC_SUB (label_items[i1].item, AECCLabeling);
  AEC_END_REPEAT (label_items)
  FIELD_BL (num_unknown_1a0, 0);
  FIELD_VECTOR (unknown_1a0, BL, num_unknown_1a0, 0);
  FIELD_BL (type, 0);
  if (aecc_version < 679)
    {
      FIELD_BL (num_parameters_r1, 0);
      AEC_REPEAT (_obj->num_parameters_r1, parameters_r1, Dwg_AECCImpLabeling_parameters_r1, i1)
          FIELD_BL (parameters_r1[i1].id, 0);
          FIELD_B (parameters_r1[i1].has_value, 0);
          if (_obj->parameters_r1[i1].has_value)
            {
              AEC_SUB (parameters_r1[i1].value, AECCVariant);
            }
      AEC_END_REPEAT (parameters_r1)
      FIELD_BL (num_unknown_1d8, 0);
      FIELD_VECTOR (unknown_1d8, BL, num_unknown_1d8, 0);
    }
  if (aecc_version >= 582)
    {
      FIELD_BL (dim_type, 0);
      FIELD_BD (dim_value, 0);
      FIELD_BD (weeding, 0);
    }
  if (aecc_version > 678)
    {
      FIELD_BL (stagger_type, 0);
      FIELD_BD (stagger_line_height, 0);
      FIELD_BD (unknown_220, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAutoFeatureLabeling)
  AEC_BASE (AECCImpLabeling);
  SUBCLASS (AeccImpAutoFeatureLabeling)
  FIELD_B (unknown_270, 0);
  FIELD_B (is_use_start_value, 0);
  FIELD_B (is_use_end_value, 0);
  FIELD_BD (real_start_value, 0);
  FIELD_BD (real_end_value, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpAlignmentLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentCantLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentCantLabeling)
  FIELD_BL (num_geometry_point_types, 0);
  FIELD_VECTOR (geometry_point_types, BL, num_geometry_point_types, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpLabel)
  AEC_BASE (AECCImpLabeling);
  SUBCLASS (AeccImpLabel)
  FIELD_3BD (location, 0);
  FIELD_B (unknown_288, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFeatureLabel)
  AEC_BASE (AECCImpLabel);
  SUBCLASS (AeccImpFeatureLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentCurveLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpAlignmentCurveLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentDesignSpeedLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentDesignSpeedLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentGeomPointLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentGeomPointLabeling)
  if (aecc_version >= 678)
    {
      FIELD_BL (num_geometry_point_types, 0);
      FIELD_VECTOR (geometry_point_types, BL, num_geometry_point_types, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentIndexedPILabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpAlignmentIndexedPILabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentStationLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentStationLabeling)
  FIELD_BD (increment, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentMinorStationLabeling)
  AEC_BASE (AECCImpAlignmentStationLabeling);
  SUBCLASS (AeccImpAlignmentMinorStationLabeling)
  FIELD_HANDLE (major_labeling, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentPILabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpAlignmentPILabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentPILabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentPILabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentSpiralLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpAlignmentSpiralLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentStaEquLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentStaEquLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentSuperelevationLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentSuperelevationLabeling)
  if (aecc_version >= 678)
    {
      FIELD_BL (num_geometry_point_types, 0);
      FIELD_VECTOR (geometry_point_types, BL, num_geometry_point_types, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSmartReferenceTables)
  FIELD_RC (type, 0);
  if (_obj->type == 2)
    {
      FIELD_HANDLE (soft_target, 4, 0);
    }
  if (_obj->type == 0 || _obj->type == 1 || _obj->type == 3)
    {
      FIELD_HANDLE (target, 5, 0);
    }
  if (_obj->type == 1 || _obj->type == 3)
    {
      FIELD_RC (flag, 0);
      FIELD_T (handle, 0);
    }
  if (_obj->type == 2 || _obj->type == 3)
    {
      FIELD_HANDLE (path, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpScheduleTable_AlignmentSegmentLabelData)
  FIELD_BD (unknown_28, 0);
  FIELD_BL (unknown_30, 0);
  FIELD_B (unknown_0, 0);
  AEC_SUB (unknown_8, AECCVariantArray);
  FIELD_RC (unknown_20, 0);
  FIELD_BL (unknown_34, 0);
  FIELD_BL (unknown_38, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BL (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMatrix3dBinary)
  AEC_REPEAT (16, entries, Dwg_AECCMatrix3dBinary_entries, i1)
      FIELD_RD (entries[i1].value, 0);
  AEC_END_REPEAT (entries)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpScheduleTable_Alignment)
  AEC_BASE (AECCImpEnt);
  FIELD_HANDLE (self_id, 5, 0);
  FIELD_HANDLE (table_style, 5, 0);
  FIELD_HANDLE (next_table, 5, 0);
  FIELD_HANDLE (prev_table, 5, 0);
  AEC_NULL_FLAG (prev_table_is_null, prev_table);
  if (_obj->prev_table_is_null)
    {
      FIELD_BL (num_entities, 0);
      AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCImpScheduleTable_Alignment_entities, i1)
          AEC_SUB (entities[i1].entity, AECCSmartReferenceTables);
      AEC_END_REPEAT (entities)
      AEC_REPEAT (_obj->num_entities, entity_data, Dwg_AECCImpScheduleTable_Alignment_entity_data, i1)
          FIELD_BL (entity_data[i1].type, 0);
          if (_obj->entity_data[i1].type == 0)
            {
              FIELD_BL (entity_data[i1].num_ids, 0);
              FIELD_VECTOR (entity_data[i1].ids, BL, entity_data[i1].num_ids, 0);
            }
          if (_obj->entity_data[i1].type == 1)
            {
              FIELD_BL (entity_data[i1].num_labels, 0);
              AEC_REPEAT (_obj->entity_data[i1].num_labels, entity_data[i1].labels, Dwg_AECCImpScheduleTable_Alignment_labels, i2)
                  FIELD_B (entity_data[i1].labels[i2].unknown_0, 0);
                  FIELD_HANDLE (entity_data[i1].labels[i2].label, 5, 0);
              AEC_END_REPEAT (entity_data[i1].labels)
            }
          if (_obj->entity_data[i1].type == 2)
            {
              FIELD_BL (entity_data[i1].num_segment_labels, 0);
              AEC_REPEAT (_obj->entity_data[i1].num_segment_labels, entity_data[i1].segment_labels, Dwg_AECCImpScheduleTable_Alignment_segment_labels, i2)
                  if (aecc_version < 582)
                    {
                      AEC_SUB (entity_data[i1].segment_labels[i2].data_r1, AECCImpScheduleTable_AlignmentSegmentLabelData);
                    }
                  else
                    {
                      FIELD_B (entity_data[i1].segment_labels[i2].unknown_0, 0);
                      FIELD_HANDLE (entity_data[i1].segment_labels[i2].label, 5, 0);
                    }
              AEC_END_REPEAT (entity_data[i1].segment_labels)
            }
          if (_obj->entity_data[i1].type == 3)
            {
              FIELD_BL (entity_data[i1].num_labels_3, 0);
              if (aecc_version >= 582)
                {
                  AEC_REPEAT (_obj->entity_data[i1].num_labels_3, entity_data[i1].labels_3, Dwg_AECCImpScheduleTable_Alignment_labels_3, i2)
                      FIELD_B (entity_data[i1].labels_3[i2].unknown_0, 0);
                      FIELD_HANDLE (entity_data[i1].labels_3[i2].label, 5, 0);
                  AEC_END_REPEAT (entity_data[i1].labels_3)
                }
            }
      AEC_END_REPEAT (entity_data)
    }
  FIELD_3BD (table_origin, 0);
  FIELD_BL (rows_limit, 0);
  FIELD_BL (starting_row, 0);
  FIELD_B (is_static_mode, 0);
  FIELD_B (is_tile_across, 0);
  FIELD_BL (tables_limit, 0);
  FIELD_BD (offset, 0);
  AEC_SUB (table_ucs, AECCMatrix3dBinary);
  AEC_SUB (unknown_210, AECCMatrix3dBinary);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentTable)
  AEC_BASE (AECCImpScheduleTable_Alignment);
  SUBCLASS (AeccImpAlignmentTable)
  FIELD_BL (type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentTangentLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpAlignmentTangentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAlignmentVAGeomPointLabeling)
  AEC_BASE (AECCImpAlignmentLabeling);
  SUBCLASS (AeccImpAlignmentVAGeomPointLabeling)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (profile, 5, 0);
    }
  else
    {
      AEC_SUB (profile_ref, AECCXRefHeader);
      FIELD_BL (num_geometry_point_types, 0);
      FIELD_VECTOR (geometry_point_types, BL, num_geometry_point_types, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPointGroup)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpPointGroup)
  FIELD_BS (flags, 0);
  FIELD_BL (priority, 0);
  FIELD_BL (point_count, 0);
  AEC_REPEAT (_obj->point_count, points, Dwg_AECCImpPointGroup_points, i1)
      FIELD_RL (points[i1].id, 0);
  AEC_END_REPEAT (points)
  FIELD_B (unknown_160, 0);
  FIELD_B (unknown_161, 0);
  FIELD_BL (unknown_164, 0);
  FIELD_BD (unknown_168, 0);
  FIELD_BD (unknown_170, 0);
  FIELD_BD (min_point_elevation, 0);
  FIELD_BD (unknown_180, 0);
  FIELD_BD (unknown_188, 0);
  FIELD_BD (max_point_elevation, 0);
  FIELD_BD (point_group_elevation, 0);
  AEC_SUB (raw_description, AECCSmartString);
  AEC_SUB (unknown_1a8, AECCSmartString);
  FIELD_RC (unknown_1b0, 0);
  if (_obj->unknown_1b0 == 0x40)
    {
      FIELD_RC (unknown_1b1, 0);
      if ((_obj->unknown_1b1 & 0x10) != 0)
        {
          FIELD_RC (unknown_1b2, 0);
        }
    }
  if (_obj->unknown_1b0 == 0x90)
    {
      FIELD_RC (unknown_1b2_90, 0);
    }
  FIELD_HANDLE (label_style, 5, 0);
  FIELD_HANDLE (point_style, 5, 0);
  if ((_obj->flags & 0x200) == 0)
    {
      FIELD_HANDLE (query_statement, 5, 0);
    }
  else
    {
      FIELD_HANDLE (own_query_statement, 3, 0);
    }
  if (_obj->unknown_160)
    {
      FIELD_HANDLE (own_points_node, 3, 0);
      FIELD_HANDLE (own_point_groups_node, 3, 0);
    }
  else
    {
      FIELD_HANDLE (points_node, 5, 0);
      FIELD_HANDLE (point_groups_node, 5, 0);
    }
  FIELD_HANDLE (settings_node, 5, 0);
  FIELD_HANDLE (point_elevation_ext_data_ref, 5, 0);
  FIELD_HANDLE (raw_description_ext_data_ref, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAllPointsGroup)
  AEC_BASE (AECCImpPointGroup);
  SUBCLASS (AeccImpAllPointsGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGeo_aec)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpGeo_aec)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGeo)
  AEC_BASE (AECCImpGeo_aec);
  SUBCLASS (AeccImpGeo)
  AEC_ECS (transform);
  FIELD_HANDLE (unknown_190, 3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCPressurePartConnection)
  SUBCLASS (AECCPressurePartConnection)
  FIELD_BL (unknown_18, 0);
  FIELD_3BD (location, 0);
  FIELD_3BD (direction, 0);
  FIELD_BD (engagement_length, 0);
  FIELD_HANDLE (connected_entity, 4, 0);
  FIELD_BL (unknown_60, 0);
  FIELD_BD (diameter_outside, 0);
  FIELD_BD (nominal_diameter, 0);
  FIELD_BD (thickness, 0);
  FIELD_BD (allowable_deflection, 0);
  FIELD_T (joint_end_type, 0);
  FIELD_T (outside_diameter_units, 0);
  FIELD_T (nominal_diameter_units, 0);
  FIELD_T (engagement_length_units, 0);
  FIELD_T (thickness_units, 0);
  FIELD_T (deflection_unit, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePart)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpPressurePart)
  FIELD_HANDLE (network_part_def, 5, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_BL (num_connections, 0);
  AEC_REPEAT (_obj->num_connections, connections, Dwg_AECCImpPressurePart_connections, i1)
      AEC_SUB (connections[i1].connection, AECCPressurePartConnection);
  AEC_END_REPEAT (connections)
  FIELD_BL (num_graphs, 0);
  HANDLE_VECTOR (graphs, num_graphs, 4, 0);
  FIELD_HANDLE (unknown_1e8, 4, 0);
  FIELD_BL (num_unknown_1b8, 0);
  AEC_REPEAT (_obj->num_unknown_1b8, unknown_1b8, Dwg_AECCImpPressurePart_unknown_1b8, i1)
      FIELD_3BD (unknown_1b8[i1].unknown_0, 0);
      FIELD_T (unknown_1b8[i1].unknown_18, 0);
      FIELD_T (unknown_1b8[i1].unknown_20, 0);
      FIELD_BL (unknown_1b8[i1].unknown_28, 0);
      FIELD_BL (unknown_1b8[i1].num_unknown_30, 0);
      HANDLE_VECTOR (unknown_1b8[i1].unknown_30, unknown_1b8[i1].num_unknown_30, 5, 0);
  AEC_END_REPEAT (unknown_1b8)
  AEC_ECS (transform);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAppurtenance)
  AEC_BASE (AECCImpPressurePart);
  SUBCLASS (AeccImpAppurtenance)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePartLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpPressurePartLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAppurtenanceLabel)
  AEC_BASE (AECCImpPressurePartLabel);
  SUBCLASS (AECCImpAppurtenanceLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePartProfileLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpPressurePartProfileLabel)
  AEC_SUB (graph_xref, AECCXRefHeader);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAppurtenanceProfileLabel)
  AEC_BASE (AECCImpPressurePartProfileLabel);
  SUBCLASS (AeccImpAppurtenanceProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAssembly)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpAssembly)
  FIELD_HANDLE (assembly_style, 5, 0);
  FIELD_T (unknown_1a8, 0);
  AEC_SUB (base_node, AECCAssemblyOffsetNode);
  FIELD_BL (num_offset_nodes, 0);
  AEC_REPEAT (_obj->num_offset_nodes, offset_nodes, Dwg_AECCImpAssembly_offset_nodes, i1)
      AEC_SUB (offset_nodes[i1].node, AECCAssemblyOffsetNode);
  AEC_END_REPEAT (offset_nodes)
  FIELD_HANDLE (unknown_1d0, 5, 0);
  FIELD_BL (unknown_1d8, 0);
  if (_obj->unknown_1d8 != 0)
    {
      FIELD_T (unknown_1e0, 0);
    }
  FIELD_BL (unknown_1e8, 0);
  FIELD_BL (unknown_1ec, 0);
  if (aecc_version >= 929)
    {
      FIELD_B (unknown_1f4, 0);
      FIELD_BL (assembly_type, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFeatureLine)
  AEC_BASE (AECCImpFeature);
  SUBCLASS (AeccImpFeatureLine)
  FIELD_HANDLE (feature_line_style, 5, 0);
  if (aecc_version >= 678)
    {
      FIELD_T (feature_line_name, 0);
      if (aecc_version >= 679)
        {
          FIELD_B (has_projections, 0);
          if (_obj->has_projections)
            {
              FIELD_BL (num_graph_profile_projections, 0);
              AEC_REPEAT (_obj->num_graph_profile_projections, graph_profile_projections, Dwg_AECCImpFeatureLine_graph_profile_projections, i1)
                  AEC_SUB (graph_profile_projections[i1].item, AECCProjectionInfo);
              AEC_END_REPEAT (graph_profile_projections)
              FIELD_BL (num_section_crossings, 0);
              AEC_REPEAT (_obj->num_section_crossings, section_crossings, Dwg_AECCImpFeatureLine_section_crossings, i1)
                  AEC_SUB (section_crossings[i1].item, AECCProjectionInfo);
              AEC_END_REPEAT (section_crossings)
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAutoCorridorFeatureLine)
  AEC_BASE (AECCImpFeatureLine);
  SUBCLASS (AeccImpAutoCorridorFeatureLine)
  FIELD_HANDLE (corridor_id, 5, 0);
  FIELD_HANDLE (style_id, 5, 0);
  FIELD_T (unknown_1c0, 0);
  FIELD_TF (guid, 16, 0);
  FIELD_BL (unknown_1d0, 0);
  FIELD_BL (unknown_1d4, 0);
  FIELD_BL (unknown_1d8, 0);
  FIELD_BD (unknown_1e0, 0);
  FIELD_BD (unknown_1e8, 0);
  FIELD_BD (unknown_1f0, 0);
  FIELD_BD (unknown_1f8, 0);
  FIELD_BD (unknown_200, 0);
  FIELD_BD (unknown_208, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpAutoFeatureLine)
  AEC_BASE (AECCImpFeatureLine);
  SUBCLASS (AeccImpAutoFeatureLine)
  FIELD_HANDLE (unknown_1b0, 5, 0);
  FIELD_HANDLE (unknown_1b8, 5, 0);
  FIELD_BL (unknown_1c0, 0);
  FIELD_BD (unknown_1c8, 0);
  FIELD_B (unknown_1e8, 0);
  FIELD_B (unknown_1e9, 0);
  FIELD_BD (unknown_1d0, 0);
  FIELD_B (unknown_1ea, 0);
  FIELD_BD (unknown_1d8, 0);
  FIELD_B (unknown_1eb, 0);
  FIELD_BD (unknown_1e0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpBuildingSite)
  AEC_BASE (AECImpMvBlockRef);
  SUBCLASS (AeccImpBuildingSite)
  AECC_VERSION (AECCImpBuildingSite, 1);
  AEC_SUB (properties, AECCVariantArray);
  if (aecc_version >= 505)
    {
      FIELD_B (has_attribute_tables, 0);
      if (_obj->has_attribute_tables)
        {
          FIELD_BL (num_attribute_tables, 0);
          AEC_REPEAT (_obj->num_attribute_tables, attribute_tables, Dwg_AECCImpBuildingSite_attribute_tables, i1)
              FIELD_BL (attribute_tables[i1].id, 0);
              if ((_obj->attribute_tables[i1].id & 0x80000000) != 0)
                {
                  FIELD_T (attribute_tables[i1].name, 0);
                }
              FIELD_T (attribute_tables[i1].class_name, 0);
              FIELD_BL (attribute_tables[i1].num_rows, 0);
              AEC_STREQ_FLAG (attribute_tables[i1].class_name_is_class_AeccAttributeTable_int_class_AcDbHardPointerId_, attribute_tables[i1].class_name, "class AeccAttributeTable<int,class AcDbHardPointerId>");
              if (_obj->attribute_tables[i1].class_name_is_class_AeccAttributeTable_int_class_AcDbHardPointerId_)
                {
                  AEC_REPEAT (_obj->attribute_tables[i1].num_rows, attribute_tables[i1].rows, Dwg_AECCImpBuildingSite_rows, i2)
                      FIELD_BL (attribute_tables[i1].rows[i2].key, 0);
                      FIELD_HANDLE (attribute_tables[i1].rows[i2].value, 5, 0);
                  AEC_END_REPEAT (attribute_tables[i1].rows)
                }
              else
                {
                  if (_obj->attribute_tables[i1].num_rows > 0)
                    {
                      AEC_UNSUPPORTED (AECCImpBuildingSite, "AeccAttributeTable: rows of another table class");
                    }
                }
          AEC_END_REPEAT (attribute_tables)
        }
    }
  FIELD_HANDLE (unknown_288, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileBandLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpProfileBandLabeling)
  FIELD_BL (band_number, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCantBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpCantBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCantDiagram)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpCantDiagram)
  FIELD_HANDLE (alignment, 5, 0);
  FIELD_HANDLE (graph_style_cant, 5, 0);
  FIELD_3BD (unknown_138, 0);
  FIELD_BL (unknown_150, 0);
  FIELD_BD (start_station, 0);
  FIELD_BD (end_station, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCatchmentArea_Tc)
  FIELD_BL (type, 0);
  if (_obj->type == 1)
    {
      FIELD_BL (num_flow_datas, 0);
      AEC_REPEAT (_obj->num_flow_datas, flow_datas, Dwg_AECCImpCatchmentArea_Tc_flow_datas, i1)
          FIELD_BD (flow_datas[i1].unknown_10, 0);
          FIELD_BD (flow_datas[i1].unknown_18, 0);
          FIELD_BL (flow_datas[i1].type, 0);
          if (_obj->flow_datas[i1].type == 1)
            {
              FIELD_BD (flow_datas[i1].sheet_20, 0);
              FIELD_BD (flow_datas[i1].sheet_28, 0);
            }
          if (_obj->flow_datas[i1].type == 2)
            {
              FIELD_BL (flow_datas[i1].shallow_20, 0);
            }
          if (_obj->flow_datas[i1].type == 3)
            {
              FIELD_BD (flow_datas[i1].channel_20, 0);
              FIELD_BD (flow_datas[i1].channel_28, 0);
              FIELD_BD (flow_datas[i1].channel_30, 0);
            }
      AEC_END_REPEAT (flow_datas)
    }
  if (_obj->type == 2)
    {
      FIELD_BD (time_of_concentration, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCatchmentArea)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpCatchmentArea)
  if (aecc_version >= 916)
    {
      FIELD_HANDLE (unknown_198, 4, 0);
    }
  if (aecc_version < 911)
    {
      FIELD_HANDLE (unknown_180_r1, 4, 0);
    }
  else
    {
      FIELD_HANDLE (unknown_180, 5, 0);
    }
  FIELD_HANDLE (unknown_188, 4, 0);
  if (aecc_version < 909)
    {
      FIELD_HANDLE (unused_1, 4, 0);
      FIELD_HANDLE (unused_2, 4, 0);
    }
  if (aecc_version >= 908)
    {
      FIELD_HANDLE (unknown_190, 5, 0);
    }
  if (aecc_version < 908)
    {
      FIELD_BL (tc_type, 0);
      if (_obj->tc_type == 1)
        {
          FIELD_BL (num_flow_datas, 0);
          AEC_REPEAT (_obj->num_flow_datas, flow_datas, Dwg_AECCImpCatchmentArea_flow_datas, i1)
              FIELD_BD (flow_datas[i1].unknown_10, 0);
              FIELD_BD (flow_datas[i1].unknown_18, 0);
              FIELD_BL (flow_datas[i1].type, 0);
              if (_obj->flow_datas[i1].type == 1)
                {
                  FIELD_BD (flow_datas[i1].sheet_20, 0);
                  FIELD_BD (flow_datas[i1].sheet_28, 0);
                }
              if (_obj->flow_datas[i1].type == 2)
                {
                  FIELD_BL (flow_datas[i1].shallow_20, 0);
                }
              if (_obj->flow_datas[i1].type == 3)
                {
                  FIELD_BD (flow_datas[i1].channel_20, 0);
                  FIELD_BD (flow_datas[i1].channel_28, 0);
                  FIELD_BD (flow_datas[i1].channel_30, 0);
                }
          AEC_END_REPEAT (flow_datas)
        }
    }
  else
    {
      FIELD_BL (tc_method, 0);
      FIELD_BL (num_tcs, 0);
      AEC_REPEAT (_obj->num_tcs, tcs, Dwg_AECCImpCatchmentArea_tcs, i1)
          AEC_SUB (tcs[i1].tc, AECCImpCatchmentArea_Tc);
      AEC_END_REPEAT (tcs)
    }
  FIELD_BL (num_unknown_points_1, 0);
  AEC_3BD_VECTOR (unknown_points_1, num_unknown_points_1, 0);
  FIELD_BL (num_unknown_points_2, 0);
  AEC_3BD_VECTOR (unknown_points_2, num_unknown_points_2, 0);
  FIELD_RC (unknown_rc1, 0);
  FIELD_BL (unknown_bl, 0);
  FIELD_BD (unknown_bd1, 0);
  FIELD_RC (unknown_rc2, 0);
  FIELD_BD (unknown_bd2, 0);
  FIELD_BD (unknown_bd3, 0);
  FIELD_BD (unknown_bd4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCatchmentAreaLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpCatchmentAreaLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCogoBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpCogoBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCorridor_SurfaceData)
  FIELD_TF (guid, 16, 0);
  FIELD_HANDLE (surface, 4, 0);
  FIELD_B (has_surface, 0);
  if (_obj->has_surface)
    {
      AEC_UNSUPPORTED (AECCImpCorridor_SurfaceData, "embedded AECCImpSurfaceTin (rdStandalone)");
    }
  FIELD_T (unknown_20, 0);
  FIELD_B (unknown_28, 0);
  FIELD_B (unknown_29, 0);
  FIELD_HANDLE (unknown_30, 5, 0);
  FIELD_HANDLE (unknown_38, 5, 0);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BL (num_link_codes, 0);
  AEC_REPEAT (_obj->num_link_codes, link_codes, Dwg_AECCImpCorridor_SurfaceData_link_codes, i1)
      FIELD_T (link_codes[i1].code, 0);
      FIELD_B (link_codes[i1].unknown_8, 0);
  AEC_END_REPEAT (link_codes)
  FIELD_BL (num_unknown_60, 0);
  AEC_REPEAT (_obj->num_unknown_60, unknown_60, Dwg_AECCImpCorridor_SurfaceData_unknown_60, i1)
      FIELD_T (unknown_60[i1].code, 0);
      FIELD_B (unknown_60[i1].unknown_8, 0);
  AEC_END_REPEAT (unknown_60)
  FIELD_BL (num_feature_line_codes, 0);
  AEC_REPEAT (_obj->num_feature_line_codes, feature_line_codes, Dwg_AECCImpCorridor_SurfaceData_feature_line_codes, i1)
      FIELD_T (feature_line_codes[i1].code, 0);
      FIELD_B (feature_line_codes[i1].unknown_8, 0);
  AEC_END_REPEAT (feature_line_codes)
  if (aecc_version >= 582)
    {
      FIELD_BL (unknown_90, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCorridor_DatumDef)
  FIELD_BL (unknown_0, 0);
  FIELD_BL (unknown_4, 0);
  FIELD_T (unknown_8, 0);
  FIELD_B (unknown_10, 0);
  FIELD_BD (unknown_18, 0);
  FIELD_BD (unknown_20, 0);
  FIELD_B (unknown_28, 0);
  FIELD_B (unknown_29, 0);
  FIELD_B (unknown_2a, 0);
  FIELD_HANDLE (unknown_30, 4, 0);
  FIELD_TF (unknown_38, 16, 0);
  FIELD_T (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCorridor_Datum2)
  FIELD_T (unknown_0, 0);
  FIELD_T (unknown_8, 0);
  FIELD_HANDLE (material, 5, 0);
  FIELD_BL (type, 0);
  if (_obj->type == 1 || _obj->type == 2 || _obj->type == 4)
    {
      FIELD_BL (num_defs, 0);
      AEC_REPEAT (_obj->num_defs, defs, Dwg_AECCImpCorridor_Datum2_defs, i1)
          AEC_SUB (defs[i1].definition, AECCImpCorridor_DatumDef);
      AEC_END_REPEAT (defs)
    }
  if (_obj->type == 0x40000002 || _obj->type == 0x80000002)
    {
      FIELD_BL (num_points, 0);
      AEC_3BD_VECTOR (points, num_points, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCorridor_Datum)
  FIELD_T (unknown_0, 0);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECCImpCorridor_Datum_items, i1)
      AEC_SUB (items[i1].item, AECCImpCorridor_Datum2);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCorridor)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpCorridor)
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (code_set_style_id, 5, 0);
  FIELD_BL (unknown_138, 0);
  FIELD_BL (unknown_13c, 0);
  FIELD_BL (unknown_140, 0);
  FIELD_B (unknown_144, 0);
  FIELD_BL (unknown_148, 0);
  FIELD_BL (num_feature_styles, 0);
  AEC_REPEAT (_obj->num_feature_styles, feature_styles, Dwg_AECCImpCorridor_feature_styles, i1)
      AEC_SUB (feature_styles[i1].feature_style, AECCCorridorFeatureStyle);
  AEC_END_REPEAT (feature_styles)
  FIELD_BL (num_surfaces, 0);
  AEC_REPEAT (_obj->num_surfaces, surfaces, Dwg_AECCImpCorridor_surfaces, i1)
      AEC_SUB (surfaces[i1].surface, AECCImpCorridor_SurfaceData);
  AEC_END_REPEAT (surfaces)
  if (aecc_static == 0)
    {
      FIELD_BD (unknown_180, 0);
    }
  FIELD_BL (num_datums, 0);
  AEC_REPEAT (_obj->num_datums, datums, Dwg_AECCImpCorridor_datums, i1)
      AEC_SUB (datums[i1].datum, AECCImpCorridor_Datum);
  AEC_END_REPEAT (datums)
  FIELD_BL (num_slope_patterns, 0);
  AEC_REPEAT (_obj->num_slope_patterns, slope_patterns, Dwg_AECCImpCorridor_slope_patterns, i1)
      AEC_SUB (slope_patterns[i1].pattern, AECCCorridorSlopePattern);
  AEC_END_REPEAT (slope_patterns)
  if (aecc_static == 0)
    {
      FIELD_B (unknown_1a0, 0);
      if (aecc_version < 1032)
        {
          FIELD_B (unknown_1a1, 0);
        }
      FIELD_BL (num_unknown_1b0, 0);
      HANDLE_VECTOR (unknown_1b0, num_unknown_1b0, 4, 0);
    }
  if (aecc_version >= 1032)
    {
      FIELD_BL (unknown_1a4, 0);
      aecc_corridor_guids = (_obj->unknown_1a4 == 1) ? 1 : 0;
    }
  FIELD_BL (num_baselines, 0);
  AEC_REPEAT (_obj->num_baselines, baselines, Dwg_AECCImpCorridor_baselines, i1)
      AEC_SUB (baselines[i1].baseline, AECCCorridorBaseline);
  AEC_END_REPEAT (baselines)
  FIELD_3BD (unknown_1e8, 0);
  FIELD_3BD (unknown_200, 0);
  if (aecc_version >= 1032)
    {
      FIELD_BL (unknown_1a8, 0);
    }
  if (aecc_version >= 1106)
    {
      FIELD_BL (num_alignment_datums, 0);
      if (aecc_version < 1107)
        {
          AEC_REPEAT (_obj->num_alignment_datums, alignment_datums_r1, Dwg_AECCImpCorridor_alignment_datums_r1, i1)
              FIELD_BD (alignment_datums_r1[i1].unknown_a, 0);
              FIELD_BD (alignment_datums_r1[i1].unknown_b, 0);
              FIELD_2RD (alignment_datums_r1[i1].unknown_c, 0);
              FIELD_2RD (alignment_datums_r1[i1].unknown_d, 0);
              FIELD_HANDLE (alignment_datums_r1[i1].unknown_e, 4, 0);
          AEC_END_REPEAT (alignment_datums_r1)
        }
      else
        {
          AEC_REPEAT (_obj->num_alignment_datums, alignment_datums, Dwg_AECCImpCorridor_alignment_datums, i1)
              FIELD_HANDLE (alignment_datums[i1].alignment, 4, 0);
              FIELD_BL (alignment_datums[i1].num_items, 0);
              AEC_REPEAT (_obj->alignment_datums[i1].num_items, alignment_datums[i1].items, Dwg_AECCImpCorridor_items, i2)
                  FIELD_BD (alignment_datums[i1].items[i2].unknown_0, 0);
                  FIELD_BD (alignment_datums[i1].items[i2].unknown_8, 0);
                  FIELD_2RD (alignment_datums[i1].items[i2].unknown_10, 0);
                  FIELD_BD (alignment_datums[i1].items[i2].unknown_20, 0);
                  FIELD_BD (alignment_datums[i1].items[i2].unknown_28, 0);
                  FIELD_B (alignment_datums[i1].items[i2].unknown_30, 0);
                  FIELD_B (alignment_datums[i1].items[i2].unknown_31, 0);
                  FIELD_B (alignment_datums[i1].items[i2].unknown_32, 0);
              AEC_END_REPEAT (alignment_datums[i1].items)
          AEC_END_REPEAT (alignment_datums)
        }
      if (aecc_version >= 1214 && aecc_static == 0)
        {
          FIELD_BL (num_unknown_230, 0);
          AEC_REPEAT (_obj->num_unknown_230, unknown_230, Dwg_AECCImpCorridor_unknown_230, i1)
              FIELD_3BD (unknown_230[i1].unknown_0, 0);
              FIELD_BD (unknown_230[i1].unknown_18, 0);
              FIELD_BD (unknown_230[i1].unknown_20, 0);
              FIELD_HANDLE (unknown_230[i1].unknown_28, 4, 0);
          AEC_END_REPEAT (unknown_230)
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPartProfileLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpPartProfileLabel)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (graph, 4, 0);
    }
  else
    {
      AEC_SUB (graph_xref, AECCXRefHeader);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipeProfileLabelBase)
  AEC_BASE (AECCImpPartProfileLabel);
  SUBCLASS (AeccImpPipeProfileLabelBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCrossingPipeProfileLabel)
  AEC_BASE (AECCImpPipeProfileLabelBase);
  SUBCLASS (AeccImpCrossingPipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePipeProfileLabelBase)
  AEC_BASE (AECCImpPressurePartProfileLabel);
  SUBCLASS (AeccImpPressurePipeProfileLabelBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCrossingPressurePipeProfileLabel)
  AEC_BASE (AECCImpPressurePipeProfileLabelBase);
  SUBCLASS (AeccImpCrossingPressurePipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpScheduleTable)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpScheduleTable)
  FIELD_HANDLE (self_id, 5, 0);
  FIELD_HANDLE (table_style, 5, 0);
  FIELD_HANDLE (next_table, 5, 0);
  FIELD_HANDLE (prev_table, 5, 0);
  AEC_NULL_FLAG (prev_table_is_null, prev_table);
  if (_obj->prev_table_is_null)
    {
      FIELD_BL (num_entities, 0);
      AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCImpScheduleTable_entities, i1)
          AEC_SUB (entities[i1].entity, AECCSmartReferenceTables);
      AEC_END_REPEAT (entities)
      AEC_REPEAT (_obj->num_entities, entity_data, Dwg_AECCImpScheduleTable_entity_data, i1)
          FIELD_BL (entity_data[i1].type, 0);
          if (_obj->entity_data[i1].type == 0)
            {
              FIELD_BL (entity_data[i1].num_ids, 0);
              FIELD_VECTOR (entity_data[i1].ids, BL, entity_data[i1].num_ids, 0);
            }
          if (_obj->entity_data[i1].type == 1)
            {
              FIELD_BL (entity_data[i1].num_labels, 0);
              AEC_REPEAT (_obj->entity_data[i1].num_labels, entity_data[i1].labels, Dwg_AECCImpScheduleTable_labels, i2)
                  AEC_SUB (entity_data[i1].labels[i2].traits, AECCFeatureLabelTraits);
              AEC_END_REPEAT (entity_data[i1].labels)
            }
          if (_obj->entity_data[i1].type == 2)
            {
              FIELD_BL (entity_data[i1].num_segment_labels, 0);
              AEC_REPEAT (_obj->entity_data[i1].num_segment_labels, entity_data[i1].segment_labels, Dwg_AECCImpScheduleTable_segment_labels, i2)
                  if (aecc_version < 582)
                    {
                      AEC_SUB (entity_data[i1].segment_labels[i2].data_r1, AECCImpScheduleTable_AlignmentSegmentLabelData);
                    }
                  else
                    {
                      FIELD_B (entity_data[i1].segment_labels[i2].unknown_0, 0);
                      FIELD_HANDLE (entity_data[i1].segment_labels[i2].label, 5, 0);
                    }
              AEC_END_REPEAT (entity_data[i1].segment_labels)
            }
          if (_obj->entity_data[i1].type == 3)
            {
              FIELD_BL (entity_data[i1].num_labels_3, 0);
              if (aecc_version >= 582)
                {
                  AEC_REPEAT (_obj->entity_data[i1].num_labels_3, entity_data[i1].labels_3, Dwg_AECCImpScheduleTable_labels_3, i2)
                      FIELD_B (entity_data[i1].labels_3[i2].unknown_0, 0);
                  AEC_END_REPEAT (entity_data[i1].labels_3)
                }
            }
      AEC_END_REPEAT (entity_data)
    }
  FIELD_3BD (table_origin, 0);
  FIELD_BL (rows_limit, 0);
  FIELD_BL (starting_row, 0);
  FIELD_B (is_static_mode, 0);
  FIELD_B (is_tile_across, 0);
  FIELD_BL (tables_limit, 0);
  FIELD_BD (offset, 0);
  AEC_SUB (table_ucs, AECCMatrix3dBinary);
  AEC_SUB (unknown_210, AECCMatrix3dBinary);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpCurveScheduleTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpCurveScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpDictRecord)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AeccImpDictRecord)
  AECC_VERSION (AECCImpDictRecord, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpDistanceBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpDistanceBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFace)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpFace)
  FIELD_BL (parcel_number, 0);
  FIELD_3BD (unknown_130, 0);
  FIELD_3BD (unknown_148, 0);
  FIELD_BL (flags, 0);
  FIELD_HANDLE (parcel_node, 5, 0);
  FIELD_HANDLE (feature_style, 3, 0);
  FIELD_BL (num_vertices, 0);
  AEC_REPEAT (_obj->num_vertices, vertices, Dwg_AECCImpFace_vertices, i1)
      if (aecc_version < 582)
        {
          FIELD_BL (vertices[i1].unknown_bl, 0);
          FIELD_BL (vertices[i1].id, 0);
          FIELD_3BD (vertices[i1].point, 0);
        }
      else
        {
          FIELD_3BD (vertices[i1].point, 0);
          FIELD_BL (vertices[i1].type, 0);
          if (_obj->vertices[i1].type != 0)
            {
              FIELD_BL (vertices[i1].num_ids, 0);
              FIELD_VECTOR (vertices[i1].ids, BL, vertices[i1].num_ids, 0);
            }
        }
  AEC_END_REPEAT (vertices)
  FIELD_BL (unknown_190, 0);
  FIELD_HANDLE (face_style, 5, 0);
  FIELD_HANDLE (label_style, 5, 0);
  if ((_obj->flags & 2) != 0)
    {
      FIELD_BL (num_styles, 0);
      HANDLE_VECTOR (styles, num_styles, 5, 0);
      FIELD_BL (num_style_references, 0);
      AEC_REPEAT (_obj->num_style_references, style_references, Dwg_AECCImpFace_style_references, i1)
          FIELD_HANDLE (style_references[i1].unknown_0, 5, 0);
          FIELD_BL (style_references[i1].unknown_8, 0);
      AEC_END_REPEAT (style_references)
    }
  if (aecc_version >= 582 && aecc_version < 678)
    {
      FIELD_BL (num_obsolete_labels, 0);
      AEC_REPEAT (_obj->num_obsolete_labels, obsolete_labels, Dwg_AECCImpFace_obsolete_labels, i1)
          FIELD_BD (obsolete_labels[i1].unknown_0, 0);
          FIELD_BL (obsolete_labels[i1].unknown_8, 0);
          FIELD_B (obsolete_labels[i1].unknown_c, 0);
          FIELD_RC (obsolete_labels[i1].unknown_d, 0);
          FIELD_HANDLE (obsolete_labels[i1].unknown_10, 5, 0);
          FIELD_3BD (obsolete_labels[i1].unknown_18, 0);
          FIELD_3BD (obsolete_labels[i1].unknown_30, 0);
      AEC_END_REPEAT (obsolete_labels)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFaceScheduleTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpFaceScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFitting)
  AEC_BASE (AECCImpPressurePart);
  SUBCLASS (AeccImpFitting)
  FIELD_B (unknown_278, 0);
  FIELD_BD (unknown_280, 0);
  FIELD_3BD (unknown_288, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFittingLabel)
  AEC_BASE (AECCImpPressurePartLabel);
  SUBCLASS (AECCImpFittingLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFittingProfileLabel)
  AEC_BASE (AECCImpPressurePartProfileLabel);
  SUBCLASS (AeccImpFittingProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpFlowSegmentLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpFlowSegmentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGeneralLabel)
  AEC_BASE (AECCImpLabel);
  SUBCLASS (AeccImpGeneralLabel)
  FIELD_BL (num_unknown_290, 0);
  FIELD_VECTOR (unknown_290, BL, num_unknown_290, 0);
  FIELD_BL (num_unknown_2a8, 0);
  FIELD_VECTOR (unknown_2a8, BL, num_unknown_2a8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGrading)
  AEC_BASE (AECCImpFace);
  SUBCLASS (AeccImpGrading)
  FIELD_BL (type, 0);
  if (_obj->type == 1)
    {
      FIELD_BL (source_line_id, 0);
      FIELD_HANDLE (unknown_200, 4, 0);
    }
  if (_obj->type == 2)
    {
      FIELD_BL (unknown_208, 0);
    }
  if (aecc_version >= 582)
    {
      FIELD_BL (id, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphLine)
  SUBCLASS (AECCImpGraphLine)
  FIELD_HANDLE (graph_line, 4, 0);
  FIELD_B (is_visible, 0);
  FIELD_B (unknown_21, 0);
  FIELD_B (is_style_overriden, 0);
  FIELD_B (unknown_23, 0);
  FIELD_HANDLE (graph_line_style, 5, 0);
  FIELD_HANDLE (unknown_30, 5, 0);
  if (aecc_version >= 582)
    {
      FIELD_B (unknown_38, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraph)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpGraph)
  FIELD_HANDLE (graph_style, 5, 0);
  FIELD_HANDLE (base_alignment, 5, 0);
  FIELD_BL (num_graph_lines, 0);
  AEC_REPEAT (_obj->num_graph_lines, graph_lines, Dwg_AECCImpGraph_graph_lines, i1)
      AEC_SUB (graph_lines[i1].line, AECCImpGraphLine);
  AEC_END_REPEAT (graph_lines)
  FIELD_BL (num_bands, 0);
  AEC_REPEAT (_obj->num_bands, bands, Dwg_AECCImpGraph_bands, i1)
      AEC_UNSUPPORTED (AECCImpGraph, "AECCImpGraph::CreateBandStyleSetData makes no band");
  AEC_END_REPEAT (bands)
  if (aecc_version >= 743)
    {
      FIELD_B (is_match_increment_to_grid_intervals, 0);
    }
  if (aecc_version < 582)
    {
      AEC_SUB (part_r1, AECCGraphGridComp_rd2007);
    }
  else
    {
      AEC_SUB (main_part, AECCGraphComp);
      FIELD_BL (num_parts, 0);
      AEC_REPEAT (_obj->num_parts, parts, Dwg_AECCImpGraph_parts, i1)
          AEC_SUB (parts[i1].part, AECCGraphGridComp);
      AEC_END_REPEAT (parts)
    }
  if (aecc_version < 506)
    {
      FIELD_BL (num_label_infos, 0);
      AEC_REPEAT (_obj->num_label_infos, label_infos, Dwg_AECCImpGraph_label_infos, i1)
          FIELD_HANDLE (label_infos[i1].unknown_0, 5, 0);
          FIELD_BL (label_infos[i1].num_major_station_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_major_station_labels, label_infos[i1].major_station_labels, Dwg_AECCImpGraph_major_station_labels, i2)
              AEC_SUB (label_infos[i1].major_station_labels[i2].item, AECCAlignmentMajorStationLabel);
          AEC_END_REPEAT (label_infos[i1].major_station_labels)
          FIELD_BL (label_infos[i1].num_minor_station_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_minor_station_labels, label_infos[i1].minor_station_labels, Dwg_AECCImpGraph_minor_station_labels, i2)
              AEC_SUB (label_infos[i1].minor_station_labels[i2].item, AECCAlignmentMinorStationLabel);
          AEC_END_REPEAT (label_infos[i1].minor_station_labels)
          FIELD_BL (label_infos[i1].num_geometry_point_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_geometry_point_labels, label_infos[i1].geometry_point_labels, Dwg_AECCImpGraph_geometry_point_labels, i2)
              AEC_SUB (label_infos[i1].geometry_point_labels[i2].item, AECCAlignmentGeometryPointLabel);
          AEC_END_REPEAT (label_infos[i1].geometry_point_labels)
          AEC_REPEAT (6, label_infos[i1].unknown_bl6, Dwg_AECCImpGraph_unknown_bl6, i2)
              FIELD_BL (label_infos[i1].unknown_bl6[i2].value, 0);
          AEC_END_REPEAT (label_infos[i1].unknown_bl6)
          FIELD_BL (label_infos[i1].num_unknown_50, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_50, label_infos[i1].unknown_50, Dwg_AECCImpGraph_unknown_50, i2)
              AEC_SUB (label_infos[i1].unknown_50[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_50)
          FIELD_BL (label_infos[i1].unknown_bl7, 0);
          FIELD_BL (label_infos[i1].unknown_bl8, 0);
          FIELD_BL (label_infos[i1].num_unknown_68, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_68, label_infos[i1].unknown_68, Dwg_AECCImpGraph_unknown_68, i2)
              AEC_SUB (label_infos[i1].unknown_68[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_68)
          FIELD_BL (label_infos[i1].num_unknown_80, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_80, label_infos[i1].unknown_80, Dwg_AECCImpGraph_unknown_80, i2)
              AEC_SUB (label_infos[i1].unknown_80[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_80)
          FIELD_BL (label_infos[i1].num_unknown_98, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_98, label_infos[i1].unknown_98, Dwg_AECCImpGraph_unknown_98, i2)
              AEC_SUB (label_infos[i1].unknown_98[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_98)
          FIELD_HANDLE (label_infos[i1].unknown_b0, 4, 0);
          FIELD_HANDLE (label_infos[i1].unknown_b8, 5, 0);
          FIELD_BL (label_infos[i1].unknown_c0, 0);
          FIELD_HANDLE (label_infos[i1].unknown_c8, 5, 0);
      AEC_END_REPEAT (label_infos)
    }
  if (aecc_version >= 554)
    {
      FIELD_B (is_splitted, 0);
      FIELD_BL (unknown_23c, 0);
      FIELD_BL (num_split_data, 0);
      AEC_REPEAT (_obj->num_split_data, split_data, Dwg_AECCImpGraph_split_data, i1)
          FIELD_BD (split_data[i1].unknown_0, 0);
          FIELD_BD (split_data[i1].unknown_8, 0);
          FIELD_HANDLE (split_data[i1].unknown_10, 5, 0);
      AEC_END_REPEAT (split_data)
    }
  if (aecc_version >= 557)
    {
      FIELD_HANDLE (unknown_258, 5, 0);
      FIELD_HANDLE (unknown_260, 5, 0);
      FIELD_HANDLE (unknown_268, 5, 0);
      if (aecc_version >= 563)
        {
          FIELD_BD (unknown_270, 0);
        }
    }
  if (aecc_version >= 601)
    {
      FIELD_BL (num_attached_collections, 0);
      AEC_REPEAT (_obj->num_attached_collections, attached_collections, Dwg_AECCImpGraph_attached_collections, i1)
          FIELD_BL (attached_collections[i1].unknown_0, 0);
          FIELD_BL (attached_collections[i1].num_tables, 0);
          AEC_REPEAT (_obj->attached_collections[i1].num_tables, attached_collections[i1].tables, Dwg_AECCImpGraph_tables, i2)
              FIELD_BL (attached_collections[i1].tables[i2].unknown_0, 0);
              FIELD_HANDLE (attached_collections[i1].tables[i2].unknown_8, 5, 0);
              FIELD_BD (attached_collections[i1].tables[i2].unknown_10, 0);
          AEC_END_REPEAT (attached_collections[i1].tables)
          FIELD_BD (attached_collections[i1].unknown_20, 0);
          FIELD_BD (attached_collections[i1].unknown_28, 0);
          FIELD_BL (attached_collections[i1].unknown_30, 0);
          FIELD_BL (attached_collections[i1].unknown_34, 0);
          FIELD_BL (attached_collections[i1].unknown_38, 0);
      AEC_END_REPEAT (attached_collections)
    }
  if (aecc_version >= 635)
    {
      FIELD_B (unknown_2b8, 0);
    }
  if (aecc_version >= 1211)
    {
      FIELD_BD (drafting_buffer_offset_left, 0);
      FIELD_BD (drafting_buffer_offset_right, 0);
      FIELD_BD (drafting_buffer_offset_above, 0);
      FIELD_BD (drafting_buffer_offset_below, 0);
      FIELD_BL (num_unknown_2e0, 0);
      HANDLE_VECTOR (unknown_2e0, num_unknown_2e0, 4, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphCrossSection)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpGraphCrossSection)
  FIELD_HANDLE (graph_style, 5, 0);
  FIELD_HANDLE (base_alignment, 5, 0);
  FIELD_BL (num_graph_lines, 0);
  AEC_REPEAT (_obj->num_graph_lines, graph_lines, Dwg_AECCImpGraphCrossSection_graph_lines, i1)
      AEC_SUB (graph_lines[i1].line, AECCImpGraphLine);
  AEC_END_REPEAT (graph_lines)
  FIELD_BL (num_bands, 0);
  AEC_REPEAT (_obj->num_bands, bands, Dwg_AECCImpGraphCrossSection_bands, i1)
      AEC_SUB (bands[i1].band, AECCDbSectionBandStyleSetData);
  AEC_END_REPEAT (bands)
  if (aecc_version >= 743)
    {
      FIELD_B (is_match_increment_to_grid_intervals, 0);
    }
  if (aecc_version < 582)
    {
      AEC_SUB (part_r1, AECCGraphGridComp_rd2007);
    }
  else
    {
      AEC_SUB (main_part, AECCGraphComp);
      FIELD_BL (num_parts, 0);
      AEC_REPEAT (_obj->num_parts, parts, Dwg_AECCImpGraphCrossSection_parts, i1)
          AEC_SUB (parts[i1].part, AECCGraphGridComp);
      AEC_END_REPEAT (parts)
    }
  if (aecc_version < 506)
    {
      FIELD_BL (num_label_infos, 0);
      AEC_REPEAT (_obj->num_label_infos, label_infos, Dwg_AECCImpGraphCrossSection_label_infos, i1)
          FIELD_HANDLE (label_infos[i1].unknown_0, 5, 0);
          FIELD_BL (label_infos[i1].num_major_station_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_major_station_labels, label_infos[i1].major_station_labels, Dwg_AECCImpGraphCrossSection_major_station_labels, i2)
              AEC_SUB (label_infos[i1].major_station_labels[i2].item, AECCAlignmentMajorStationLabel);
          AEC_END_REPEAT (label_infos[i1].major_station_labels)
          FIELD_BL (label_infos[i1].num_minor_station_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_minor_station_labels, label_infos[i1].minor_station_labels, Dwg_AECCImpGraphCrossSection_minor_station_labels, i2)
              AEC_SUB (label_infos[i1].minor_station_labels[i2].item, AECCAlignmentMinorStationLabel);
          AEC_END_REPEAT (label_infos[i1].minor_station_labels)
          FIELD_BL (label_infos[i1].num_geometry_point_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_geometry_point_labels, label_infos[i1].geometry_point_labels, Dwg_AECCImpGraphCrossSection_geometry_point_labels, i2)
              AEC_SUB (label_infos[i1].geometry_point_labels[i2].item, AECCAlignmentGeometryPointLabel);
          AEC_END_REPEAT (label_infos[i1].geometry_point_labels)
          AEC_REPEAT (6, label_infos[i1].unknown_bl6, Dwg_AECCImpGraphCrossSection_unknown_bl6, i2)
              FIELD_BL (label_infos[i1].unknown_bl6[i2].value, 0);
          AEC_END_REPEAT (label_infos[i1].unknown_bl6)
          FIELD_BL (label_infos[i1].num_unknown_50, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_50, label_infos[i1].unknown_50, Dwg_AECCImpGraphCrossSection_unknown_50, i2)
              AEC_SUB (label_infos[i1].unknown_50[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_50)
          FIELD_BL (label_infos[i1].unknown_bl7, 0);
          FIELD_BL (label_infos[i1].unknown_bl8, 0);
          FIELD_BL (label_infos[i1].num_unknown_68, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_68, label_infos[i1].unknown_68, Dwg_AECCImpGraphCrossSection_unknown_68, i2)
              AEC_SUB (label_infos[i1].unknown_68[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_68)
          FIELD_BL (label_infos[i1].num_unknown_80, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_80, label_infos[i1].unknown_80, Dwg_AECCImpGraphCrossSection_unknown_80, i2)
              AEC_SUB (label_infos[i1].unknown_80[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_80)
          FIELD_BL (label_infos[i1].num_unknown_98, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_98, label_infos[i1].unknown_98, Dwg_AECCImpGraphCrossSection_unknown_98, i2)
              AEC_SUB (label_infos[i1].unknown_98[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_98)
          FIELD_HANDLE (label_infos[i1].unknown_b0, 4, 0);
          FIELD_HANDLE (label_infos[i1].unknown_b8, 5, 0);
          FIELD_BL (label_infos[i1].unknown_c0, 0);
          FIELD_HANDLE (label_infos[i1].unknown_c8, 5, 0);
      AEC_END_REPEAT (label_infos)
    }
  if (aecc_version >= 554)
    {
      FIELD_B (is_splitted, 0);
      FIELD_BL (unknown_23c, 0);
      FIELD_BL (num_split_data, 0);
      AEC_REPEAT (_obj->num_split_data, split_data, Dwg_AECCImpGraphCrossSection_split_data, i1)
          FIELD_BD (split_data[i1].unknown_0, 0);
          FIELD_BD (split_data[i1].unknown_8, 0);
          FIELD_HANDLE (split_data[i1].unknown_10, 5, 0);
      AEC_END_REPEAT (split_data)
    }
  if (aecc_version >= 557)
    {
      FIELD_HANDLE (unknown_258, 5, 0);
      FIELD_HANDLE (unknown_260, 5, 0);
      FIELD_HANDLE (unknown_268, 5, 0);
      if (aecc_version >= 563)
        {
          FIELD_BD (unknown_270, 0);
        }
    }
  if (aecc_version >= 601)
    {
      FIELD_BL (num_attached_collections, 0);
      AEC_REPEAT (_obj->num_attached_collections, attached_collections, Dwg_AECCImpGraphCrossSection_attached_collections, i1)
          FIELD_BL (attached_collections[i1].unknown_0, 0);
          FIELD_BL (attached_collections[i1].num_tables, 0);
          AEC_REPEAT (_obj->attached_collections[i1].num_tables, attached_collections[i1].tables, Dwg_AECCImpGraphCrossSection_tables, i2)
              FIELD_BL (attached_collections[i1].tables[i2].unknown_0, 0);
              FIELD_HANDLE (attached_collections[i1].tables[i2].unknown_8, 5, 0);
              FIELD_BD (attached_collections[i1].tables[i2].unknown_10, 0);
          AEC_END_REPEAT (attached_collections[i1].tables)
          FIELD_BD (attached_collections[i1].unknown_20, 0);
          FIELD_BD (attached_collections[i1].unknown_28, 0);
          FIELD_BL (attached_collections[i1].unknown_30, 0);
          FIELD_BL (attached_collections[i1].unknown_34, 0);
          FIELD_BL (attached_collections[i1].unknown_38, 0);
      AEC_END_REPEAT (attached_collections)
    }
  if (aecc_version >= 635)
    {
      FIELD_B (unknown_2b8, 0);
    }
  if (aecc_version >= 1211)
    {
      FIELD_BD (drafting_buffer_offset_left, 0);
      FIELD_BD (drafting_buffer_offset_right, 0);
      FIELD_BD (drafting_buffer_offset_above, 0);
      FIELD_BD (drafting_buffer_offset_below, 0);
      FIELD_BL (num_unknown_2e0, 0);
      HANDLE_VECTOR (unknown_2e0, num_unknown_2e0, 4, 0);
    }
  FIELD_BL (unknown_300, 0);
  FIELD_HANDLE (unknown_308, 5, 0);
  FIELD_HANDLE (unknown_310, 4, 0);
  FIELD_HANDLE (unknown_318, 5, 0);
  FIELD_BL (unknown_320, 0);
  if (aecc_version < 500)
    {
      FIELD_BL (num_view_labels, 0);
      AEC_REPEAT (_obj->num_view_labels, view_labels, Dwg_AECCImpGraphCrossSection_view_labels, i1)
          AEC_SUB (view_labels[i1].properties, AECCVariantArray);
          FIELD_BL (view_labels[i1].unknown_bl, 0);
      AEC_END_REPEAT (view_labels)
    }
  if (aecc_version >= 158)
    {
      FIELD_BL (num_pgl_infos, 0);
      AEC_REPEAT (_obj->num_pgl_infos, pgl_infos, Dwg_AECCImpGraphCrossSection_pgl_infos, i1)
          FIELD_HANDLE (pgl_infos[i1].unknown_0, 4, 0);
          FIELD_HANDLE (pgl_infos[i1].unknown_8, 4, 0);
          FIELD_HANDLE (pgl_infos[i1].unknown_10, 5, 0);
          FIELD_B (pgl_infos[i1].unknown_18, 0);
          FIELD_B (pgl_infos[i1].unknown_19, 0);
      AEC_END_REPEAT (pgl_infos)
    }
  if (aecc_version >= 628)
    {
      FIELD_BL (num_unknown_358, 0);
      HANDLE_VECTOR (unknown_358, num_unknown_358, 4, 0);
    }
  if (aecc_version >= 706)
    {
      FIELD_BL (unknown_370, 0);
      FIELD_BL (num_unknown_378, 0);
      HANDLE_VECTOR (unknown_378, num_unknown_378, 4, 0);
      FIELD_BL (unknown_390, 0);
      FIELD_BL (num_unknown_398, 0);
      HANDLE_VECTOR (unknown_398, num_unknown_398, 4, 0);
      FIELD_BL (unknown_3b0, 0);
      FIELD_BL (num_unknown_3b8, 0);
      HANDLE_VECTOR (unknown_3b8, num_unknown_3b8, 4, 0);
      FIELD_BL (unknown_3d0, 0);
      FIELD_BL (unknown_3d4, 0);
      FIELD_BL (unknown_3d8, 0);
      FIELD_BL (num_unknown_3e0, 0);
      HANDLE_VECTOR (unknown_3e0, num_unknown_3e0, 4, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphMassHaulView)
  AEC_BASE (AECCImpGraph);
  SUBCLASS (AeccImpGraphMassHaulView)
  if (aecc_version >= 627)
    {
      FIELD_HANDLE (mass_haul_line, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphProfile)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpGraphProfile)
  FIELD_HANDLE (graph_style, 5, 0);
  FIELD_HANDLE (base_alignment, 5, 0);
  FIELD_BL (num_graph_lines, 0);
  AEC_REPEAT (_obj->num_graph_lines, graph_lines, Dwg_AECCImpGraphProfile_graph_lines, i1)
      AEC_SUB (graph_lines[i1].line, AECCImpGraphLine);
  AEC_END_REPEAT (graph_lines)
  FIELD_BL (num_bands, 0);
  AEC_REPEAT (_obj->num_bands, bands, Dwg_AECCImpGraphProfile_bands, i1)
      AEC_SUB (bands[i1].band, AECCDbProfileBandStyleSetData);
  AEC_END_REPEAT (bands)
  if (aecc_version >= 743)
    {
      FIELD_B (is_match_increment_to_grid_intervals, 0);
    }
  if (aecc_version < 582)
    {
      AEC_SUB (part_r1, AECCGraphGridComp_rd2007);
    }
  else
    {
      AEC_SUB (main_part, AECCGraphComp);
      FIELD_BL (num_parts, 0);
      AEC_REPEAT (_obj->num_parts, parts, Dwg_AECCImpGraphProfile_parts, i1)
          AEC_SUB (parts[i1].part, AECCGraphGridComp);
      AEC_END_REPEAT (parts)
    }
  if (aecc_version < 506)
    {
      FIELD_BL (num_label_infos, 0);
      AEC_REPEAT (_obj->num_label_infos, label_infos, Dwg_AECCImpGraphProfile_label_infos, i1)
          FIELD_HANDLE (label_infos[i1].unknown_0, 5, 0);
          FIELD_BL (label_infos[i1].num_major_station_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_major_station_labels, label_infos[i1].major_station_labels, Dwg_AECCImpGraphProfile_major_station_labels, i2)
              AEC_SUB (label_infos[i1].major_station_labels[i2].item, AECCAlignmentMajorStationLabel);
          AEC_END_REPEAT (label_infos[i1].major_station_labels)
          FIELD_BL (label_infos[i1].num_minor_station_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_minor_station_labels, label_infos[i1].minor_station_labels, Dwg_AECCImpGraphProfile_minor_station_labels, i2)
              AEC_SUB (label_infos[i1].minor_station_labels[i2].item, AECCAlignmentMinorStationLabel);
          AEC_END_REPEAT (label_infos[i1].minor_station_labels)
          FIELD_BL (label_infos[i1].num_geometry_point_labels, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_geometry_point_labels, label_infos[i1].geometry_point_labels, Dwg_AECCImpGraphProfile_geometry_point_labels, i2)
              AEC_SUB (label_infos[i1].geometry_point_labels[i2].item, AECCAlignmentGeometryPointLabel);
          AEC_END_REPEAT (label_infos[i1].geometry_point_labels)
          AEC_REPEAT (6, label_infos[i1].unknown_bl6, Dwg_AECCImpGraphProfile_unknown_bl6, i2)
              FIELD_BL (label_infos[i1].unknown_bl6[i2].value, 0);
          AEC_END_REPEAT (label_infos[i1].unknown_bl6)
          FIELD_BL (label_infos[i1].num_unknown_50, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_50, label_infos[i1].unknown_50, Dwg_AECCImpGraphProfile_unknown_50, i2)
              AEC_SUB (label_infos[i1].unknown_50[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_50)
          FIELD_BL (label_infos[i1].unknown_bl7, 0);
          FIELD_BL (label_infos[i1].unknown_bl8, 0);
          FIELD_BL (label_infos[i1].num_unknown_68, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_68, label_infos[i1].unknown_68, Dwg_AECCImpGraphProfile_unknown_68, i2)
              AEC_SUB (label_infos[i1].unknown_68[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_68)
          FIELD_BL (label_infos[i1].num_unknown_80, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_80, label_infos[i1].unknown_80, Dwg_AECCImpGraphProfile_unknown_80, i2)
              AEC_SUB (label_infos[i1].unknown_80[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_80)
          FIELD_BL (label_infos[i1].num_unknown_98, 0);
          AEC_REPEAT (_obj->label_infos[i1].num_unknown_98, label_infos[i1].unknown_98, Dwg_AECCImpGraphProfile_unknown_98, i2)
              AEC_SUB (label_infos[i1].unknown_98[i2].item, AECCGraphSegmentLabel);
          AEC_END_REPEAT (label_infos[i1].unknown_98)
          FIELD_HANDLE (label_infos[i1].unknown_b0, 4, 0);
          FIELD_HANDLE (label_infos[i1].unknown_b8, 5, 0);
          FIELD_BL (label_infos[i1].unknown_c0, 0);
          FIELD_HANDLE (label_infos[i1].unknown_c8, 5, 0);
      AEC_END_REPEAT (label_infos)
    }
  if (aecc_version >= 554)
    {
      FIELD_B (is_splitted, 0);
      FIELD_BL (unknown_23c, 0);
      FIELD_BL (num_split_data, 0);
      AEC_REPEAT (_obj->num_split_data, split_data, Dwg_AECCImpGraphProfile_split_data, i1)
          FIELD_BD (split_data[i1].unknown_0, 0);
          FIELD_BD (split_data[i1].unknown_8, 0);
          FIELD_HANDLE (split_data[i1].unknown_10, 5, 0);
      AEC_END_REPEAT (split_data)
    }
  if (aecc_version >= 557)
    {
      FIELD_HANDLE (unknown_258, 5, 0);
      FIELD_HANDLE (unknown_260, 5, 0);
      FIELD_HANDLE (unknown_268, 5, 0);
      if (aecc_version >= 563)
        {
          FIELD_BD (unknown_270, 0);
        }
    }
  if (aecc_version >= 601)
    {
      FIELD_BL (num_attached_collections, 0);
      AEC_REPEAT (_obj->num_attached_collections, attached_collections, Dwg_AECCImpGraphProfile_attached_collections, i1)
          FIELD_BL (attached_collections[i1].unknown_0, 0);
          FIELD_BL (attached_collections[i1].num_tables, 0);
          AEC_REPEAT (_obj->attached_collections[i1].num_tables, attached_collections[i1].tables, Dwg_AECCImpGraphProfile_tables, i2)
              FIELD_BL (attached_collections[i1].tables[i2].unknown_0, 0);
              FIELD_HANDLE (attached_collections[i1].tables[i2].unknown_8, 5, 0);
              FIELD_BD (attached_collections[i1].tables[i2].unknown_10, 0);
          AEC_END_REPEAT (attached_collections[i1].tables)
          FIELD_BD (attached_collections[i1].unknown_20, 0);
          FIELD_BD (attached_collections[i1].unknown_28, 0);
          FIELD_BL (attached_collections[i1].unknown_30, 0);
          FIELD_BL (attached_collections[i1].unknown_34, 0);
          FIELD_BL (attached_collections[i1].unknown_38, 0);
      AEC_END_REPEAT (attached_collections)
    }
  if (aecc_version >= 635)
    {
      FIELD_B (unknown_2b8, 0);
    }
  if (aecc_version >= 1211)
    {
      FIELD_BD (drafting_buffer_offset_left, 0);
      FIELD_BD (drafting_buffer_offset_right, 0);
      FIELD_BD (drafting_buffer_offset_above, 0);
      FIELD_BD (drafting_buffer_offset_below, 0);
      FIELD_BL (num_unknown_2e0, 0);
      HANDLE_VECTOR (unknown_2e0, num_unknown_2e0, 4, 0);
    }
  FIELD_HANDLE (unknown_300, 5, 0);
  FIELD_HANDLE (unknown_308, 4, 0);
  FIELD_HANDLE (unknown_310, 5, 0);
  FIELD_BL (unknown_318, 0);
  if (aecc_version < 500)
    {
      FIELD_BL (num_view_labels, 0);
      AEC_REPEAT (_obj->num_view_labels, view_labels, Dwg_AECCImpGraphProfile_view_labels, i1)
          AEC_SUB (view_labels[i1].properties, AECCVariantArray);
          FIELD_BL (view_labels[i1].unknown_bl, 0);
      AEC_END_REPEAT (view_labels)
    }
  if (aecc_version >= 310)
    {
      FIELD_BL (num_network_parts, 0);
      HANDLE_VECTOR (network_parts, num_network_parts, 4, 0);
    }
  if (aecc_version >= 1013)
    {
      FIELD_BL (num_unknown_350, 0);
      HANDLE_VECTOR (unknown_350, num_unknown_350, 4, 0);
    }
  if (aecc_version >= 706)
    {
      FIELD_BL (num_unknown_368, 0);
      HANDLE_VECTOR (unknown_368, num_unknown_368, 4, 0);
      FIELD_BL (unknown_380, 0);
      FIELD_BL (num_unknown_388, 0);
      HANDLE_VECTOR (unknown_388, num_unknown_388, 4, 0);
      FIELD_BL (unknown_3a0, 0);
      FIELD_BL (num_unknown_3a8, 0);
      HANDLE_VECTOR (unknown_3a8, num_unknown_3a8, 4, 0);
      FIELD_BL (unknown_3c0, 0);
      FIELD_BL (num_unknown_3c8, 0);
      HANDLE_VECTOR (unknown_3c8, num_unknown_3c8, 4, 0);
      FIELD_BL (unknown_3e0, 0);
      FIELD_BL (unknown_3e4, 0);
      FIELD_BL (unknown_3e8, 0);
      FIELD_BL (num_unknown_3f0, 0);
      HANDLE_VECTOR (unknown_3f0, num_unknown_3f0, 4, 0);
    }
  if (aecc_version >= 742)
    {
      FIELD_BL (num_hatch_areas, 0);
      AEC_REPEAT (_obj->num_hatch_areas, hatch_areas, Dwg_AECCImpGraphProfile_hatch_areas, i1)
          FIELD_T (hatch_areas[i1].unknown_0, 0);
          FIELD_HANDLE (hatch_areas[i1].unknown_8, 5, 0);
          FIELD_BL (hatch_areas[i1].num_boundaries, 0);
          AEC_REPEAT (_obj->hatch_areas[i1].num_boundaries, hatch_areas[i1].boundaries, Dwg_AECCImpGraphProfile_boundaries, i2)
              FIELD_HANDLE (hatch_areas[i1].boundaries[i2].unknown_0, 4, 0);
              FIELD_BS (hatch_areas[i1].boundaries[i2].unknown_8, 0);
          AEC_END_REPEAT (hatch_areas[i1].boundaries)
      AEC_END_REPEAT (hatch_areas)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphProfileNetworkPart_StructureLabels)
  FIELD_HANDLE (graph, 4, 0);
  FIELD_BL (num_obsolete_labels, 0);
  AEC_REPEAT (_obj->num_obsolete_labels, obsolete_labels, Dwg_AECCImpGraphProfileNetworkPart_StructureLabels_obsolete_labels, i1)
      FIELD_3BD (obsolete_labels[i1].location, 0);
      FIELD_BD (obsolete_labels[i1].unknown_18, 0);
      AEC_SUB (obsolete_labels[i1].properties, AECCVariantArray);
      FIELD_BL (obsolete_labels[i1].unknown_38, 0);
  AEC_END_REPEAT (obsolete_labels)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphProfileNetworkPart_PipeLabels)
  FIELD_HANDLE (graph, 4, 0);
  FIELD_BL (num_obsolete_labels, 0);
  AEC_REPEAT (_obj->num_obsolete_labels, obsolete_labels, Dwg_AECCImpGraphProfileNetworkPart_PipeLabels_obsolete_labels, i1)
      FIELD_BD (obsolete_labels[i1].ratio, 0);
      AEC_SUB (obsolete_labels[i1].properties, AECCVariantArray);
      FIELD_BL (obsolete_labels[i1].unknown_20, 0);
  AEC_END_REPEAT (obsolete_labels)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphProfileNetworkPart)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpGraphProfileNetworkPart)
  FIELD_HANDLE (part, 5, 0);
  if (aecc_version < 582)
    {
      FIELD_BL (num_structure_graphs, 0);
      AEC_REPEAT (_obj->num_structure_graphs, structure_graphs, Dwg_AECCImpGraphProfileNetworkPart_structure_graphs, i1)
          AEC_SUB (structure_graphs[i1].labels, AECCImpGraphProfileNetworkPart_StructureLabels);
      AEC_END_REPEAT (structure_graphs)
      FIELD_BL (num_pipe_graphs, 0);
      AEC_REPEAT (_obj->num_pipe_graphs, pipe_graphs, Dwg_AECCImpGraphProfileNetworkPart_pipe_graphs, i1)
          AEC_SUB (pipe_graphs[i1].labels, AECCImpGraphProfileNetworkPart_PipeLabels);
      AEC_END_REPEAT (pipe_graphs)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpGraphProfilePressurePart)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpGraphProfilePressurePart)
  FIELD_HANDLE (part, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpHorizontalGeometryBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpHorizontalGeometryBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpInterference)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpInterference)
  FIELD_HANDLE (interference_style, 5, 0);
  FIELD_T (unknown_1a8, 0);
  FIELD_3BD (unknown_1b0, 0);
  FIELD_HANDLE (first_part, 5, 0);
  FIELD_HANDLE (second_part, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpInterferenceCheck)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpInterferenceCheck)
  FIELD_BL (num_vec_1a0, 0);
  HANDLE_VECTOR (vec_1a0, num_vec_1a0, 5, 0);
  FIELD_HANDLE (unknown_1b8, 5, 0);
  FIELD_HANDLE (unknown_1c0, 5, 0);
  FIELD_B (unknown_1c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpInternalPointGroup)
  AEC_BASE (AECCImpPointGroup);
  SUBCLASS (AeccImpInternalPointGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpObj)
  AEC_BASE (AECImpObj);
  SUBCLASS (AeccImpObj)
  AECC_VERSION (AECCImpObj, 1);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpInternalPointsAPI)
  AEC_BASE (AECCImpObj);
  SUBCLASS (AeccImpInternalPointsAPI)
  FIELD_HANDLE (unused, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpIntersectionBase)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpIntersectionBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCIntersectingAlignmentInfo)
  SUBCLASS (AECCIntersectingAlignmentInfo)
  FIELD_HANDLE (alignment_id, 5, 0);
  FIELD_BL (alignment_number, 0);
  FIELD_BD (alignment_station, 0);
  FIELD_HANDLE (profile_id, 4, 0);
  FIELD_BL (unknown_38, 0);
  FIELD_HANDLE (unknown_40, 4, 0);
  FIELD_BL (unknown_48, 0);
  FIELD_HANDLE (unknown_50, 4, 0);
  FIELD_BL (unknown_58, 0);
  FIELD_HANDLE (unknown_60, 4, 0);
  FIELD_BL (unknown_68, 0);
  FIELD_HANDLE (unknown_70, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpIntersection)
  AEC_BASE (AECCImpIntersectionBase);
  SUBCLASS (AeccImpIntersection)
  FIELD_HANDLE (style, 5, 0);
  FIELD_BL (unknown_138, 0);
  FIELD_BL (unknown_13c, 0);
  FIELD_BL (num_alignments, 0);
  AEC_REPEAT (_obj->num_alignments, alignments, Dwg_AECCImpIntersection_alignments, i1)
      AEC_SUB (alignments[i1].alignment, AECCIntersectingAlignmentInfo);
  AEC_END_REPEAT (alignments)
  FIELD_BL (num_quadrants, 0);
  AEC_REPEAT (_obj->num_quadrants, quadrants, Dwg_AECCImpIntersection_quadrants, i1)
      FIELD_BL (quadrants[i1].unknown_0, 0);
      FIELD_BL (quadrants[i1].unknown_4, 0);
      FIELD_T (quadrants[i1].unknown_8, 0);
      FIELD_HANDLE (quadrants[i1].unknown_10, 4, 0);
      FIELD_HANDLE (quadrants[i1].unknown_18, 4, 0);
      FIELD_HANDLE (quadrants[i1].unknown_20, 4, 0);
      FIELD_HANDLE (quadrants[i1].unknown_28, 4, 0);
      FIELD_BD (quadrants[i1].unknown_30, 0);
      FIELD_B (quadrants[i1].unknown_38, 0);
      FIELD_B (quadrants[i1].unknown_39, 0);
  AEC_END_REPEAT (quadrants)
  FIELD_B (unknown_140, 0);
  FIELD_BD (unknown_148, 0);
  FIELD_BD (unknown_150, 0);
  FIELD_BL (unknown_158, 0);
  FIELD_BD (unknown_160, 0);
  FIELD_T (unknown_168, 0);
  FIELD_T (unknown_170, 0);
  FIELD_HANDLE (unknown_178, 4, 0);
  FIELD_BL (num_unknown_180, 0);
  AEC_REPEAT (_obj->num_unknown_180, unknown_180, Dwg_AECCImpIntersection_unknown_180, i1)
      FIELD_BL (unknown_180[i1].unknown_0, 0);
      FIELD_HANDLE (unknown_180[i1].unknown_8, 4, 0);
      FIELD_TF (unknown_180[i1].unknown_10, 16, 0);
      FIELD_BL (unknown_180[i1].num_items, 0);
      AEC_REPEAT (_obj->unknown_180[i1].num_items, unknown_180[i1].items, Dwg_AECCImpIntersection_items, i2)
          FIELD_BL (unknown_180[i1].items[i2].unknown_0, 0);
          FIELD_BL (unknown_180[i1].items[i2].unknown_4, 0);
          FIELD_TF (unknown_180[i1].items[i2].unknown_8, 16, 0);
          FIELD_BL (unknown_180[i1].items[i2].num_unknown_10, 0);
          FIELD_VECTOR (unknown_180[i1].items[i2].unknown_10, BD, unknown_180[i1].items[i2].num_unknown_10, 0);
      AEC_END_REPEAT (unknown_180[i1].items)
  AEC_END_REPEAT (unknown_180)
  FIELD_BL (num_unknown_188, 0);
  AEC_REPEAT (_obj->num_unknown_188, unknown_188, Dwg_AECCImpIntersection_unknown_188, i1)
      FIELD_BL (unknown_188[i1].unknown_0, 0);
      FIELD_HANDLE (unknown_188[i1].unknown_8, 4, 0);
      FIELD_BL (unknown_188[i1].num_items, 0);
      AEC_REPEAT (_obj->unknown_188[i1].num_items, unknown_188[i1].items, Dwg_AECCImpIntersection_unknown_188_items, i2)
          FIELD_HANDLE (unknown_188[i1].items[i2].unknown_0, 4, 0);
          FIELD_BL (unknown_188[i1].items[i2].unknown_8, 0);
          FIELD_T (unknown_188[i1].items[i2].unknown_10, 0);
      AEC_END_REPEAT (unknown_188[i1].items)
  AEC_END_REPEAT (unknown_188)
  FIELD_B (unknown_1a0, 0);
  FIELD_B (unknown_1a1, 0);
  FIELD_BL (unknown_1a4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpIntersectionLocationLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpIntersectionLocationLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpLegendScheduleTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpLegendScheduleTable)
  FIELD_HANDLE (legend_object, 5, 0);
  FIELD_BL (unknown_2d8, 0);
  FIELD_BL (legend_type, 0);
  FIELD_BL (unknown_2e0, 0);
  FIELD_BL (unknown_2e4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpLotLine)
  AEC_BASE (AECCImpFeature);
  SUBCLASS (AeccImpLotLine)
  FIELD_HANDLE (unknown_160, 5, 0);
  FIELD_BL (unknown_168, 0);
  FIELD_BD (unknown_170, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpLotLineScheduleTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpLotLineScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMarkerStyleBlockMap)
  AEC_BASE (AECCImpObj);
  SUBCLASS (AeccImpMarkerStyleBlockMap)
  FIELD_BL (num_nodes, 0);
  AEC_REPEAT (_obj->num_nodes, nodes, Dwg_AECCImpMarkerStyleBlockMap_nodes, i1)
      FIELD_BL (nodes[i1].unknown_0, 0);
      FIELD_HANDLE (nodes[i1].block, 5, 0);
  AEC_END_REPEAT (nodes)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMassHaulLine_LineDesc)
  FIELD_BL (num_points, 0);
  AEC_3BD_VECTOR (points, num_points, 0);
  FIELD_BL (num_unknown_18, 0);
  AEC_REPEAT (_obj->num_unknown_18, unknown_18, Dwg_AECCImpMassHaulLine_LineDesc_unknown_18, i1)
      FIELD_BL (unknown_18[i1].unknown_0, 0);
      FIELD_BL (unknown_18[i1].unknown_4, 0);
  AEC_END_REPEAT (unknown_18)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMassHaulLine_AreaDesc)
  FIELD_BL (num_unknown_0, 0);
  FIELD_VECTOR (unknown_0, BL, num_unknown_0, 0);
  FIELD_BD (unknown_18, 0);
  FIELD_BD (unknown_20, 0);
  FIELD_BD (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMassHaulLine)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpMassHaulLine)
  FIELD_HANDLE (sample_line_group, 5, 0);
  FIELD_TF (unknown_130, 16, 0);
  FIELD_HANDLE (mass_haul_line_style, 5, 0);
  FIELD_B (unknown_148, 0);
  FIELD_TF (unknown_149, 16, 0);
  FIELD_BD (unknown_160, 0);
  FIELD_BL (unknown_168, 0);
  FIELD_BL (num_balances, 0);
  AEC_REPEAT (_obj->num_balances, balances, Dwg_AECCImpMassHaulLine_balances, i1)
      FIELD_BD (balances[i1].unknown_0, 0);
      FIELD_BD (balances[i1].unknown_8, 0);
      FIELD_BL (balances[i1].unknown_10, 0);
  AEC_END_REPEAT (balances)
  AEC_SUB (unknown_188, AECCImpMassHaulLine_LineDesc);
  AEC_SUB (unknown_1b8, AECCImpMassHaulLine_LineDesc);
  AEC_SUB (unknown_1e8, AECCImpMassHaulLine_LineDesc);
  FIELD_BL (num_unknown_218, 0);
  AEC_REPEAT (_obj->num_unknown_218, unknown_218, Dwg_AECCImpMassHaulLine_unknown_218, i1)
      AEC_SUB (unknown_218[i1].area, AECCImpMassHaulLine_AreaDesc);
  AEC_END_REPEAT (unknown_218)
  AEC_SUB (unknown_230, AECCImpMassHaulLine_LineDesc);
  FIELD_BL (num_unknown_260, 0);
  AEC_REPEAT (_obj->num_unknown_260, unknown_260, Dwg_AECCImpMassHaulLine_unknown_260, i1)
      AEC_SUB (unknown_260[i1].area, AECCImpMassHaulLine_AreaDesc);
  AEC_END_REPEAT (unknown_260)
  AEC_SUB (unknown_278, AECCImpMassHaulLine_LineDesc);
  FIELD_BL (num_unknown_2a8, 0);
  AEC_REPEAT (_obj->num_unknown_2a8, unknown_2a8, Dwg_AECCImpMassHaulLine_unknown_2a8, i1)
      AEC_SUB (unknown_2a8[i1].area, AECCImpMassHaulLine_AreaDesc);
  AEC_END_REPEAT (unknown_2a8)
  AEC_SUB (unknown_2c0, AECCImpMassHaulLine_LineDesc);
  FIELD_BL (num_unknown_2f0, 0);
  AEC_REPEAT (_obj->num_unknown_2f0, unknown_2f0, Dwg_AECCImpMassHaulLine_unknown_2f0, i1)
      AEC_SUB (unknown_2f0[i1].area, AECCImpMassHaulLine_AreaDesc);
  AEC_END_REPEAT (unknown_2f0)
  FIELD_BL (num_unknown_308, 0);
  AEC_REPEAT (_obj->num_unknown_308, unknown_308, Dwg_AECCImpMassHaulLine_unknown_308, i1)
      AEC_SUB (unknown_308[i1].line, AECCImpMassHaulLine_LineDesc);
  AEC_END_REPEAT (unknown_308)
  FIELD_BL (num_unknown_320, 0);
  AEC_REPEAT (_obj->num_unknown_320, unknown_320, Dwg_AECCImpMassHaulLine_unknown_320, i1)
      AEC_SUB (unknown_320[i1].line, AECCImpMassHaulLine_LineDesc);
  AEC_END_REPEAT (unknown_320)
  FIELD_BD (unknown_338, 0);
  FIELD_BD (unknown_340, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMatchLine)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpMatchLine)
  FIELD_BL (unknown_1a0, 0);
  FIELD_BD (start_point, 0);
  FIELD_BD (unknown_1b0, 0);
  FIELD_BD (end_point, 0);
  FIELD_BD (unknown_1c0, 0);
  FIELD_HANDLE (match_line_style, 5, 0);
  FIELD_BD (station, 0);
  FIELD_B (unknown_1d8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMatchLineLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpMatchLineLabeling)
  FIELD_BL (location, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSection)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpSection)
  FIELD_HANDLE (section_style, 5, 0);
  if (aecc_version < 361)
    {
      FIELD_HANDLE (source_object_r1, 4, 0);
      FIELD_B (unknown_r1, 0);
      FIELD_T (unknown_r1_t, 0);
    }
  FIELD_HANDLE (sample_line, 5, 0);
  FIELD_BL (num_points, 0);
  AEC_REPEAT (_obj->num_points, points, Dwg_AECCImpSection_points, i1)
      FIELD_RC (points[i1].unknown_0, 0);
      FIELD_3BD (points[i1].point, 0);
  AEC_END_REPEAT (points)
  FIELD_BL (num_segments, 0);
  AEC_REPEAT (_obj->num_segments, segments, Dwg_AECCImpSection_segments, i1)
      FIELD_RC (segments[i1].unknown_0, 0);
      FIELD_BL (segments[i1].unknown_4, 0);
      FIELD_BL (segments[i1].unknown_8, 0);
      FIELD_BL (segments[i1].unknown_c, 0);
  AEC_END_REPEAT (segments)
  if (aecc_version < 361)
    {
      FIELD_BL (unknown_r1_bl, 0);
    }
  FIELD_BL (update_mode, 0);
  if (aecc_version >= 476)
    {
      FIELD_BL (num_profiles, 0);
      AEC_REPEAT (_obj->num_profiles, profiles, Dwg_AECCImpSection_profiles, i1)
          FIELD_BL (profiles[i1].num_unknown_0, 0);
          FIELD_VECTOR (profiles[i1].unknown_0, BL, profiles[i1].num_unknown_0, 0);
          FIELD_B (profiles[i1].unknown_18, 0);
          FIELD_BD (profiles[i1].unknown_20, 0);
          FIELD_BD (profiles[i1].unknown_30, 0);
          FIELD_BD (profiles[i1].unknown_28, 0);
          FIELD_BL (profiles[i1].unknown_38, 0);
      AEC_END_REPEAT (profiles)
      FIELD_BL (unknown_200, 0);
      FIELD_HANDLE (source_object, 4, 0);
      FIELD_TF (unknown_210, 16, 0);
      FIELD_BL (section_type, 0);
    }
  if (aecc_version >= 582)
    {
      FIELD_B (unknown_224, 0);
      if (_obj->unknown_224)
        {
          AEC_SUB (unknown_228, AECCXRefHeader);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpMaterialSection)
  AEC_BASE (AECCImpSection);
  SUBCLASS (AeccImpMaterialSection)
  FIELD_TF (materail_list_id, 16, 0);
  FIELD_TF (materail_id, 16, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNetworkBase)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpNetworkBase)
  if (aecc_reference || aecc_shortcut)
    {
      FIELD_B (unknown_1a0, 0);
      FIELD_B (unknown_1a1, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNetwork)
  AEC_BASE (AECCImpNetworkBase);
  SUBCLASS (AeccImpNetwork)
  FIELD_BL (num_vec_1b0, 0);
  HANDLE_VECTOR (vec_1b0, num_vec_1b0, 5, 0);
  FIELD_BL (num_vec_1c8, 0);
  HANDLE_VECTOR (vec_1c8, num_vec_1c8, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNetworkPart)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpNetworkPart)
  FIELD_HANDLE (part_definition, 5, 0);
  FIELD_HANDLE (part_style, 5, 0);
  AEC_OBJ (part_record);
  FIELD_BL (num_connectors, 0);
  HANDLE_VECTOR (connectors, num_connectors, 5, 0);
  FIELD_BL (unknown_1d0, 0);
  FIELD_HANDLE (network, 5, 0);
  FIELD_T (part_name, 0);
  FIELD_BL (num_graphs, 0);
  HANDLE_VECTOR (graphs, num_graphs, 4, 0);
  FIELD_HANDLE (graph_part, 4, 0);
  if (aecc_version >= 678)
    {
      FIELD_BL (unknown_208, 0);
      FIELD_HANDLE (unknown_210, 4, 0);
    }
  if (aecc_version >= 476)
    {
      FIELD_HANDLE (unknown_218, 5, 0);
      FIELD_TF (guid, 16, 0);
      FIELD_BL (num_unknown_230, 0);
      HANDLE_VECTOR (unknown_230, num_unknown_230, 5, 0);
      AEC_SUB (unknown_248, AECCScriptPropertyCollection);
      AEC_SUB (unknown_250, AECCScriptPropertyCollection);
      FIELD_BL (unknown_258, 0);
      if (aecc_version >= 582)
        {
          FIELD_B (unknown_25c, 0);
          FIELD_T (unknown_260, 0);
          FIELD_T (unknown_268, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNetworkPartConnector)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpNetworkPartConnector)
  FIELD_HANDLE (pair_connector, 4, 0);
  FIELD_HANDLE (connected_part, 5, 0);
  FIELD_BL (unknown_1b0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNetworkPartDef)
  AEC_BASE (AECCImpDictRecord);
  SUBCLASS (AeccImpNetworkPartDef)
  AEC_SUB (data_fields, AECImpArray);
  FIELD_BS (type, 0);
  if (_obj->type == 0 || _obj->type == 1)
    {
      FIELD_T (unknown_a8, 0);
    }
  if (_obj->type == 2)
    {
      FIELD_T (unknown_b0, 0);
      FIELD_T (unknown_b8, 0);
      FIELD_HANDLE (structure_model_block, 5, 0);
      FIELD_T (unknown_c8, 0);
      FIELD_HANDLE (structure_bounding_shape_block, 5, 0);
    }
  if (_obj->type == 1 || (_obj->type == 2 && aecc_version > 360))
    {
      AEC_SUB (part_profile, AECGeProfile);
    }
  if (_obj->type == 1)
    {
      AEC_SUB (pressure_part_profile, AECGeProfile);
    }
  if (_obj->type == 2 && aecc_version >= 1214)
    {
      FIELD_BL (num_unknown_e8, 0);
      AEC_REPEAT (_obj->num_unknown_e8, unknown_e8, Dwg_AECCImpNetworkPartDef_unknown_e8, i1)
          FIELD_3BD (unknown_e8[i1].unknown_0, 0);
          FIELD_BL (unknown_e8[i1].unknown_18, 0);
          FIELD_B (unknown_e8[i1].unknown_1c, 0);
      AEC_END_REPEAT (unknown_e8)
    }
  if (_obj->type == 4 || _obj->type == 5)
    {
      FIELD_T (unknown_178, 0);
      FIELD_BL (num_block_tables, 0);
      AEC_REPEAT (_obj->num_block_tables, block_tables, Dwg_AECCImpNetworkPartDef_block_tables, i1)
          FIELD_BL (block_tables[i1].unknown_0, 0);
          FIELD_HANDLE (block_tables[i1].block, 5, 0);
      AEC_END_REPEAT (block_tables)
    }
  FIELD_3BD (unknown_100, 0);
  FIELD_3BD (unknown_118, 0);
  FIELD_3BD (unknown_130, 0);
  FIELD_3BD (unknown_148, 0);
  FIELD_3BD (unknown_160, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNetworkState)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpNetworkState)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpNoteLabel)
  AEC_BASE (AECCImpLabel);
  SUBCLASS (AeccImpNoteLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpOffsetElevLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpOffsetElevLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpParcelFaceLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpParcelFaceLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpParcelSegmentLabel)
  AEC_BASE (AECCImpGeneralLabel);
  SUBCLASS (AeccImpParcelSegmentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpParcelSegmentTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpParcelSegmentTable)
  FIELD_BL (type, 0);
  if (aecc_version >= 1032)
    {
      FIELD_BL (num_segments, 0);
      AEC_REPEAT (_obj->num_segments, segments, Dwg_AECCImpParcelSegmentTable_segments, i1)
          AEC_SUB (segments[i1].segment, AECCSmartReference);
          FIELD_BL (segments[i1].unknown_28, 0);
      AEC_END_REPEAT (segments)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPartSectionLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpPartSectionLabel)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (graph, 4, 0);
      FIELD_HANDLE (network_part, 4, 0);
    }
  else
    {
      AEC_SUB (graph_xref, AECCXRefHeader);
      AEC_SUB (network_part_xref, AECCXRefHeader);
    }
  FIELD_BL (part_index, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipe)
  AEC_BASE (AECCImpNetworkPart);
  SUBCLASS (AeccImpPipe)
  FIELD_3BD (start_point, 0);
  FIELD_3BD (end_point, 0);
  FIELD_BD (plan_bulge, 0);
  FIELD_T (unknown_2b0, 0);
  FIELD_BL (unknown_2b8, 0);
  FIELD_HANDLE (unknown_2c0, 5, 0);
  FIELD_B (unknown_2c8, 0);
  if (aecc_version < 582)
    {
      FIELD_BL (num_obsolete_labels, 0);
      AEC_REPEAT (_obj->num_obsolete_labels, obsolete_labels, Dwg_AECCImpPipe_obsolete_labels, i1)
          FIELD_BD (obsolete_labels[i1].ratio, 0);
          AEC_SUB (obsolete_labels[i1].properties, AECCVariantArray);
          FIELD_BL (obsolete_labels[i1].unknown_20, 0);
      AEC_END_REPEAT (obsolete_labels)
    }
  FIELD_BL (flow_direction_method, 0);
  FIELD_BD (unknown_2d0, 0);
  FIELD_BD (unknown_2d8, 0);
  if (aecc_version >= 476)
    {
      FIELD_BL (hold_on_resize_type, 0);
    }
  if (aecc_version >= 751)
    {
      FIELD_TF (hydraulic_data, 1824, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipeAndStructureTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpPipeAndStructureTable)
  FIELD_BL (type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipeLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpPipeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipeNetworkBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpPipeNetworkBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipeProfileLabel)
  AEC_BASE (AECCImpPipeProfileLabelBase);
  SUBCLASS (AeccImpPipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPipeSectionLabel)
  AEC_BASE (AECCImpPartSectionLabel);
  SUBCLASS (AeccImpPipeSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPointScheduleTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpPointScheduleTable)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressureNetworkBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpPressureNetworkBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePartSectionLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpPressurePartSectionLabel)
  AEC_SUB (graph_cross_section_xref, AECCXRefHeader);
  AEC_SUB (pressure_pipe_xref, AECCXRefHeader);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePartTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpPressurePartTable)
  FIELD_BL (type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePipe)
  AEC_BASE (AECCImpPressurePart);
  SUBCLASS (AeccImpPressurePipe)
  FIELD_3BD (start_point, 0);
  FIELD_3BD (end_point, 0);
  FIELD_BD (plan_bulge, 0);
  FIELD_BL (unknown_2b0, 0);
  FIELD_BL (num_vertical_parts, 0);
  AEC_REPEAT (_obj->num_vertical_parts, vertical_parts, Dwg_AECCImpPressurePipe_vertical_parts, i1)
      FIELD_BL (vertical_parts[i1].unknown_0, 0);
      FIELD_BD (vertical_parts[i1].unknown_8, 0);
      FIELD_BD (vertical_parts[i1].unknown_10, 0);
      FIELD_BD (vertical_parts[i1].unknown_18, 0);
      FIELD_BD (vertical_parts[i1].unknown_20, 0);
      FIELD_BD (vertical_parts[i1].unknown_28, 0);
  AEC_END_REPEAT (vertical_parts)
  FIELD_B (unknown_2d0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePipeLabel)
  AEC_BASE (AECCImpPressurePartLabel);
  SUBCLASS (AeccImpPressurePipeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePipeNetwork)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpPressurePipeNetwork)
  FIELD_BL (num_pressure_pipes, 0);
  HANDLE_VECTOR (pressure_pipes, num_pressure_pipes, 5, 0);
  FIELD_BL (num_fittings, 0);
  HANDLE_VECTOR (fittings, num_fittings, 5, 0);
  FIELD_BL (num_appurtenances, 0);
  HANDLE_VECTOR (appurtenances, num_appurtenances, 5, 0);
  FIELD_BL (num_unknown_1f8, 0);
  AEC_REPEAT (_obj->num_unknown_1f8, unknown_1f8, Dwg_AECCImpPressurePipeNetwork_unknown_1f8, i1)
      FIELD_HANDLE (unknown_1f8[i1].id, 4, 0);
  AEC_END_REPEAT (unknown_1f8)
  if (_obj->num_unknown_1f8 != 0)
    {
      FIELD_BL (num_unknown_210, 0);
      HANDLE_VECTOR (unknown_210, num_unknown_210, 5, 0);
    }
  FIELD_HANDLE (current_part_list, 4, 0);
  FIELD_B (unknown_228, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePipeProfileLabel)
  AEC_BASE (AECCImpPressurePipeProfileLabelBase);
  SUBCLASS (AeccImpPressurePipeProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpPressurePipeSectionLabel)
  AEC_BASE (AECCImpPressurePartSectionLabel);
  SUBCLASS (AeccImpPressurePipeSectionLabel)
  FIELD_BL (unknown_368, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileCrossing)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpProfileCrossing)
  FIELD_HANDLE (projected_object_id, 5, 0);
  FIELD_BL (num_projection_infos, 0);
  AEC_REPEAT (_obj->num_projection_infos, projection_infos, Dwg_AECCImpProfileCrossing_projection_infos, i1)
      AEC_SUB (projection_infos[i1].info, AECCProjectionInfo);
  AEC_END_REPEAT (projection_infos)
  FIELD_HANDLE (style_id, 4, 0);
  AEC_REPEAT (_obj->num_projection_infos, crossing_infos, Dwg_AECCImpProfileCrossing_crossing_infos, i1)
      FIELD_HANDLE (crossing_infos[i1].unknown_0, 4, 0);
      FIELD_RC (crossing_infos[i1].unknown_8, 0);
      FIELD_HANDLE (crossing_infos[i1].unknown_10, 4, 0);
      FIELD_HANDLE (crossing_infos[i1].unknown_18, 4, 0);
      FIELD_HANDLE (crossing_infos[i1].unknown_20, 4, 0);
  AEC_END_REPEAT (crossing_infos)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileCrossingLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpProfileCrossingLabel)
  AEC_SUB (unknown_2d0, AECCXRefHeader);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileDataBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpProfileDataBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileProjection)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpProfileProjection)
  FIELD_HANDLE (projected_object_id, 5, 0);
  FIELD_BL (num_projection_infos, 0);
  AEC_REPEAT (_obj->num_projection_infos, projection_infos, Dwg_AECCImpProfileProjection_projection_infos, i1)
      AEC_SUB (projection_infos[i1].info, AECCProjectionInfo);
  AEC_END_REPEAT (projection_infos)
  FIELD_HANDLE (style_id, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileProjectionLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpProfileProjectionLabel)
  AEC_SUB (unknown_2d0, AECCXRefHeader);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpProfileViewDepthLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpProfileViewDepthLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpQuantityTakeoffAggregateTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpQuantityTakeoffAggregateTable)
  FIELD_HANDLE (sub_entry_context, 5, 0);
  FIELD_BL (unknown_2d8, 0);
  FIELD_TF (material_list_id, 16, 0);
  FIELD_TF (material_id, 16, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpRegionPersistentReactor)
  AEC_BASE (AECCImpObj);
  SUBCLASS (AeccImpRegionPersistentReactor)
  FIELD_T (unknown_40, 0);
  FIELD_T (unknown_48, 0);
  FIELD_HANDLE (surface, 5, 0);
  if (aecc_version < 582)
    {
      FIELD_HANDLE (region_r1, 5, 0);
      FIELD_BD (mid_ordinate_distance_r1, 0);
      FIELD_B (unknown_r1, 0);
      FIELD_HANDLE (unknown_60_r1, 5, 0);
      FIELD_BS (mask_type_r1, 0);
      FIELD_BL (priority_r1, 0);
    }
  else
    {
      FIELD_BD (mid_ordinate_distance, 0);
      FIELD_HANDLE (unknown_60, 5, 0);
      FIELD_BS (mask_type, 0);
      FIELD_BL (priority, 0);
      FIELD_B (unknown_70, 0);
      FIELD_BL (num_regions, 0);
      HANDLE_VECTOR (regions, num_regions, 5, 0);
      FIELD_B (is_render_only, 0);
      FIELD_TF (unknown_91, 16, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpRuntimeState)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpRuntimeState)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpRoadwayState)
  AEC_BASE (AECCImpRuntimeState);
  SUBCLASS (AeccImpRoadwayState)
  FIELD_BL (unknown_130, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSampleLine)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpSampleLine)
  FIELD_BD (station, 0);
  FIELD_HANDLE (unknown_1a8, 5, 0);
  FIELD_BL (num_left_parts, 0);
  AEC_REPEAT (_obj->num_left_parts, left_parts, Dwg_AECCImpSampleLine_left_parts, i1)
      FIELD_HANDLE (left_parts[i1].unknown_0, 4, 0);
      FIELD_BL (left_parts[i1].unknown_8, 0);
      FIELD_BD (left_parts[i1].unknown_10, 0);
      FIELD_BD (left_parts[i1].unknown_18, 0);
  AEC_END_REPEAT (left_parts)
  FIELD_BL (num_right_parts, 0);
  AEC_REPEAT (_obj->num_right_parts, right_parts, Dwg_AECCImpSampleLine_right_parts, i1)
      FIELD_HANDLE (right_parts[i1].unknown_0, 4, 0);
      FIELD_BL (right_parts[i1].unknown_8, 0);
      FIELD_BD (right_parts[i1].unknown_10, 0);
      FIELD_BD (right_parts[i1].unknown_18, 0);
  AEC_END_REPEAT (right_parts)
  FIELD_HANDLE (sample_line_style, 5, 0);
  if (aecc_version < 582)
    {
      FIELD_HANDLE (unknown_r1, 5, 0);
    }
  FIELD_HANDLE (sample_line_group, 5, 0);
  FIELD_BL (num_sections, 0);
  HANDLE_VECTOR (sections, num_sections, 4, 0);
  FIELD_BL (num_graph_cross_sections, 0);
  HANDLE_VECTOR (graph_cross_sections, num_graph_cross_sections, 4, 0);
  FIELD_B (is_lock_to_station, 0);
  FIELD_BL (unknown_22c, 0);
  FIELD_BL (unknown_230, 0);
  FIELD_BD (unknown_238, 0);
  FIELD_BL (unknown_240, 0);
  if (aecc_version < 361)
    {
      FIELD_B (unknown_r0, 0);
    }
  FIELD_BL (unknown_244, 0);
  if (aecc_version > 360)
    {
      FIELD_BL (unknown_248, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSamplingSource)
  SUBCLASS (AECCSamplingSource)
  if (aecc_version < 361)
    {
      FIELD_HANDLE (data_source_id_r1, 4, 0);
      FIELD_B (unknown_r1, 0);
      FIELD_T (unknown_r1_t, 0);
    }
  FIELD_HANDLE (section_style, 4, 0);
  FIELD_BL (update_mode, 0);
  FIELD_T (layer_base_name, 0);
  FIELD_BL (layer_mod_type, 0);
  FIELD_T (layer_mod_value, 0);
  FIELD_T (unknown_40, 0);
  if (aecc_version >= 476)
    {
      FIELD_HANDLE (data_source_id, 4, 0);
      FIELD_TF (unknown_50, 16, 0);
      FIELD_BL (type, 0);
      if (aecc_version >= 582)
        {
          FIELD_B (unknown_65, 0);
          if (_obj->unknown_65)
            {
              AEC_SUB (unknown_68, AECCXRefHeader);
            }
        }
      FIELD_B (is_sample, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSectionViewGroup_Unk02)
  FIELD_HANDLE (unknown_0, 5, 0);
  FIELD_BD (unknown_8, 0);
  FIELD_BL (unknown_30, 0);
  FIELD_BD (unknown_10, 0);
  FIELD_HANDLE (unknown_40, 4, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BD (unknown_18, 0);
  FIELD_HANDLE (unknown_48, 4, 0);
  FIELD_TF (unknown_58, 16, 0);
  FIELD_BL (unknown_34, 0);
  FIELD_B (unknown_68, 0);
  if (_obj->unknown_68)
    {
      AEC_SUB (unknown_70, AECCXRefHeader);
    }
  FIELD_HANDLE (unknown_50, 4, 0);
  FIELD_TF (unknown_60, 16, 0);
  FIELD_BL (unknown_38, 0);
  FIELD_B (unknown_69, 0);
  if (_obj->unknown_69)
    {
      AEC_SUB (unknown_b8, AECCXRefHeader);
    }
  if (aecc_version >= 843)
    {
      FIELD_BD (unknown_20, 0);
      FIELD_BD (unknown_28, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSectionViewGroup)
  SUBCLASS (AECCSectionViewGroup)
  FIELD_BL (section_view_group_number, 0);
  FIELD_3BD (unknown_20, 0);
  FIELD_3BD (unknown_38, 0);
  FIELD_3BD (unknown_50, 0);
  FIELD_BL (num_sheets, 0);
  HANDLE_VECTOR (sheets, num_sheets, 4, 0);
  FIELD_HANDLE (sample_line_group_style_id, 5, 0);
  if (aecc_version >= 678)
    {
      FIELD_BL (num_volume_tables, 0);
      AEC_REPEAT (_obj->num_volume_tables, volume_tables, Dwg_AECCSectionViewGroup_volume_tables, i1)
          FIELD_BL (volume_tables[i1].unknown_0, 0);
          FIELD_BL (volume_tables[i1].unknown_4, 0);
          FIELD_BL (volume_tables[i1].unknown_8, 0);
          FIELD_HANDLE (volume_tables[i1].unknown_10, 5, 0);
          FIELD_BD (volume_tables[i1].unknown_18, 0);
          FIELD_BD (volume_tables[i1].unknown_20, 0);
          FIELD_BD (volume_tables[i1].unknown_28, 0);
          FIELD_BL (volume_tables[i1].unknown_30, 0);
          FIELD_BL (volume_tables[i1].unknown_34, 0);
          FIELD_BL (volume_tables[i1].unknown_38, 0);
      AEC_END_REPEAT (volume_tables)
    }
  if (aecc_version >= 751)
    {
      FIELD_B (unknown_94, 0);
      FIELD_BD (unknown_e8, 0);
      FIELD_BD (unknown_f0, 0);
      FIELD_B (unknown_95, 0);
      FIELD_BD (unknown_f8, 0);
      FIELD_BL (unknown_154, 0);
      FIELD_HANDLE (unknown_180, 4, 0);
      FIELD_TF (unknown_160, 16, 0);
      FIELD_BL (unknown_158, 0);
      FIELD_B (unknown_96, 0);
      if (_obj->unknown_96)
        {
          AEC_SUB (unknown_98, AECCXRefHeader);
        }
      FIELD_BL (num_unknown_1a8, 0);
      AEC_REPEAT (_obj->num_unknown_1a8, unknown_1a8, Dwg_AECCSectionViewGroup_unknown_1a8, i1)
          AEC_SUB (unknown_1a8[i1].item, AECCSectionViewGroup_Unk02);
      AEC_END_REPEAT (unknown_1a8)
      if (aecc_version >= 843)
        {
          FIELD_BL (unknown_150, 0);
          FIELD_T (unknown_168, 0);
          FIELD_T (unknown_170, 0);
          FIELD_T (unknown_178, 0);
          FIELD_HANDLE (unknown_188, 5, 0);
          FIELD_BD (paper_vertical_size, 0);
          FIELD_BD (paper_horizontal_size, 0);
          FIELD_BL (plot_rotation, 0);
          FIELD_BL (paper_units, 0);
          FIELD_BD (scale_factor, 0);
          FIELD_BD (print_area_vertical_size, 0);
          FIELD_BD (print_area_horizontal_size, 0);
          FIELD_3BD (unknown_190, 0);
          FIELD_BD (print_area_vertical_offset, 0);
          FIELD_BD (print_area_horizontal_offset, 0);
          FIELD_BD (border_right_upper_corner_horizontal_offset, 0);
          FIELD_BD (border_right_upper_corner_vertical_offset, 0);
          FIELD_B (unknown_e0, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMaterialNode_Node)
  if (aecc_version < 582)
    {
      FIELD_TF (guid_r1, 16, 0);
      FIELD_HANDLE (unknown_10_r1, 5, 0);
      FIELD_BL (unknown_18_r1, 0);
    }
  else
    {
      FIELD_HANDLE (unknown_10, 4, 0);
      FIELD_TF (guid, 16, 0);
      FIELD_BL (unknown_20, 0);
      FIELD_B (unknown_1c, 0);
      if (_obj->unknown_1c)
        {
          AEC_SUB (unknown_28, AECCXRefHeader);
        }
      FIELD_BL (unknown_18, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMaterialNode)
  SUBCLASS (AECCMaterialNode)
  FIELD_TF (guid, 16, 0);
  FIELD_T (name, 0);
  FIELD_BL (quantity_type, 0);
  FIELD_BL (unknown_34, 0);
  FIELD_BD (cut_factor, 0);
  FIELD_BD (fill_factor, 0);
  FIELD_BD (refill_factor, 0);
  if (aecc_version < 843)
    {
      FIELD_BL (num_items_r1, 0);
      AEC_REPEAT (_obj->num_items_r1, items_r1, Dwg_AECCMaterialNode_items_r1, i1)
          AEC_SUB (items_r1[i1].item, AECCMaterialNode_Node);
      AEC_END_REPEAT (items_r1)
    }
  else
    {
      FIELD_BL (unknown_ac, 0);
      if (_obj->unknown_ac != 0)
        {
          FIELD_T (unknown_b0, 0);
          FIELD_BL (num_items, 0);
          AEC_REPEAT (_obj->num_items, items, Dwg_AECCMaterialNode_items, i1)
              AEC_SUB (items[i1].item, AECCMaterialNode_Node);
          AEC_END_REPEAT (items)
        }
    }
  FIELD_BL (num_corridor_shapes, 0);
  AEC_REPEAT (_obj->num_corridor_shapes, corridor_shapes, Dwg_AECCMaterialNode_corridor_shapes, i1)
      FIELD_T (corridor_shapes[i1].name, 0);
      AEC_SUB (corridor_shapes[i1].node, AECCMaterialNode_Node);
  AEC_END_REPEAT (corridor_shapes)
  FIELD_HANDLE (shape_style, 5, 0);
  if (aecc_version >= 843)
    {
      FIELD_BL (unknown_a8, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMaterialListNode_VolumeData)
  FIELD_BL (unknown_0, 0);
  FIELD_HANDLE (unknown_8, 5, 0);
  FIELD_TF (unknown_10, 16, 0);
  FIELD_TF (unknown_20, 16, 0);
  FIELD_BL (num_items, 0);
  AEC_REPEAT (_obj->num_items, items, Dwg_AECCMaterialListNode_VolumeData_items, i1)
      FIELD_BD (items[i1].unknown_0, 0);
      FIELD_BD (items[i1].unknown_8, 0);
      FIELD_BD (items[i1].unknown_10, 0);
      FIELD_BD (items[i1].unknown_18, 0);
      FIELD_BD (items[i1].unknown_20, 0);
      FIELD_BD (items[i1].unknown_28, 0);
      FIELD_BD (items[i1].unknown_30, 0);
      FIELD_BD (items[i1].unknown_38, 0);
      FIELD_BD (items[i1].unknown_40, 0);
      FIELD_BD (items[i1].unknown_48, 0);
      FIELD_BD (items[i1].unknown_50, 0);
      FIELD_HANDLE (items[i1].unknown_58, 5, 0);
  AEC_END_REPEAT (items)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCMaterialListNode)
  SUBCLASS (AECCMaterialListNode)
  FIELD_TF (guid, 16, 0);
  AEC_SUB (unknown_28, AECCBinaryData);
  FIELD_BL (num_materials, 0);
  AEC_REPEAT (_obj->num_materials, materials, Dwg_AECCMaterialListNode_materials, i1)
      AEC_SUB (materials[i1].material, AECCMaterialNode);
  AEC_END_REPEAT (materials)
  FIELD_B (is_curve_tolerance_enabled, 0);
  FIELD_BD (curve_tolerance, 0);
  FIELD_BL (volume_unknown_0, 0);
  FIELD_HANDLE (volume_unknown_8, 4, 0);
  FIELD_HANDLE (volume_unknown_10, 5, 0);
  FIELD_TF (volume_unknown_18, 16, 0);
  AEC_SUB (volume_unknown_28, AECCMaterialListNode_VolumeData);
  FIELD_BL (num_volume_data, 0);
  AEC_REPEAT (_obj->num_volume_data, volume_data, Dwg_AECCMaterialListNode_volume_data, i1)
      AEC_SUB (volume_data[i1].data, AECCMaterialListNode_VolumeData);
  AEC_END_REPEAT (volume_data)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSampleLineGroup)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpSampleLineGroup)
  FIELD_HANDLE (alignment, 5, 0);
  FIELD_HANDLE (unknown_1a8, 5, 0);
  FIELD_BL (num_sample_lines, 0);
  HANDLE_VECTOR (sample_lines, num_sample_lines, 4, 0);
  FIELD_BL (num_sample_sources, 0);
  AEC_REPEAT (_obj->num_sample_sources, sample_sources, Dwg_AECCImpSampleLineGroup_sample_sources, i1)
      AEC_SUB (sample_sources[i1].source, AECCSamplingSource);
  AEC_END_REPEAT (sample_sources)
  FIELD_BL (unknown_1e0, 0);
  FIELD_BL (num_section_view_groups, 0);
  AEC_REPEAT (_obj->num_section_view_groups, section_view_groups, Dwg_AECCImpSampleLineGroup_section_view_groups, i1)
      AEC_SUB (section_view_groups[i1].group, AECCSectionViewGroup);
  AEC_END_REPEAT (section_view_groups)
  FIELD_T (name_template, 0);
  FIELD_B (is_from_start, 0);
  FIELD_B (is_to_end, 0);
  FIELD_BD (start_station, 0);
  FIELD_BD (end_station, 0);
  FIELD_B (is_use_sampling_inc, 0);
  FIELD_BD (inc_along_tangents, 0);
  FIELD_BD (inc_along_curves, 0);
  FIELD_BD (inc_along_spirals, 0);
  FIELD_HANDLE (left_snap_to_alignment, 4, 0);
  FIELD_HANDLE (right_snap_to_alignment, 4, 0);
  FIELD_BD (left_swath_width, 0);
  FIELD_BD (right_swath_width, 0);
  FIELD_B (is_at_range_start, 0);
  FIELD_B (is_at_range_end, 0);
  FIELD_B (is_at_hor_geom_point, 0);
  FIELD_B (is_at_super_elev_critic_station, 0);
  FIELD_B (unknown_254, 0);
  FIELD_RC (unknown_255, 0);
  FIELD_HANDLE (unknown_258, 4, 0);
  FIELD_T (unknown_260, 0);
  FIELD_T (unknown_268, 0);
  FIELD_B (unknown_270, 0);
  FIELD_B (unknown_271, 0);
  FIELD_B (unknown_272, 0);
  FIELD_HANDLE (def_sample_line_style, 5, 0);
  FIELD_HANDLE (def_ls_collector, 5, 0);
  FIELD_T (unknown_288, 0);
  FIELD_T (layer_base_name, 0);
  FIELD_BL (layer_modifier_type, 0);
  FIELD_T (layer_modifier_value, 0);
  if (aecc_version >= 476)
    {
      FIELD_BL (num_material_lists, 0);
      AEC_REPEAT (_obj->num_material_lists, material_lists, Dwg_AECCImpSampleLineGroup_material_lists, i1)
          AEC_SUB (material_lists[i1].list, AECCMaterialListNode);
      AEC_END_REPEAT (material_lists)
    }
  if (aecc_version >= 678)
    {
      FIELD_BL (num_mass_haul_lines, 0);
      HANDLE_VECTOR (mass_haul_lines, num_mass_haul_lines, 4, 0);
      FIELD_BL (num_mass_haul_views, 0);
      HANDLE_VECTOR (mass_haul_views, num_mass_haul_views, 4, 0);
    }
  if (aecc_version >= 843)
    {
      FIELD_BL (unknown_274, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSampleLineLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpSampleLineLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionBandLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpSectionBandLabeling)
  FIELD_BL (band_number, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionCorridor)
  AEC_BASE (AECCImpSection);
  SUBCLASS (AeccImpSectionCorridor)
  FIELD_BL (num_parts, 0);
  AEC_REPEAT (_obj->num_parts, parts, Dwg_AECCImpSectionCorridor_parts, i1)
      AEC_SUB (parts[i1].part, AECCCorridorPart);
  AEC_END_REPEAT (parts)
  FIELD_B (unknown_278, 0);
  FIELD_BD (unknown_280, 0);
  FIELD_BD (unknown_288, 0);
  FIELD_BL (unknown_290, 0);
  FIELD_BL (unknown_294, 0);
  FIELD_BL (unknown_298, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpSectionLabeling)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (graph_cross_section_r1, 4, 0);
    }
  else
    {
      AEC_SUB (graph_cross_section, AECCXRefHeader);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionCorridorPointLabeling)
  AEC_BASE (AECCImpSectionLabeling);
  SUBCLASS (AeccImpSectionCorridorPointLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionCrossingLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSectionCrossingLabel)
  AEC_SUB (unknown_2d0, AECCXRefHeader);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionDataBandLabeling)
  AEC_BASE (AECCImpSectionBandLabeling);
  SUBCLASS (AeccImpSectionDataBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionGradeBreakLabeling)
  AEC_BASE (AECCImpSectionLabeling);
  SUBCLASS (AeccImpSectionGradeBreakLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionOffsetLabeling)
  AEC_BASE (AECCImpSectionLabeling);
  SUBCLASS (AeccImpSectionOffsetLabeling)
  FIELD_BD (increment, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionMinorOffsetLabeling)
  AEC_BASE (AECCImpSectionOffsetLabeling);
  SUBCLASS (AeccImpSectionMinorOffsetLabeling)
  FIELD_HANDLE (major_labeling, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSectionNetworkPart)
  SUBCLASS (AECCSectionNetworkPart)
  FIELD_HANDLE (network_part, 4, 0);
  if (aecc_version >= 482)
    {
      FIELD_B (unknown_20, 0);
      FIELD_BL (type, 0);
    }
  FIELD_BD (section_offset, 0);
  FIELD_BD (structure_offset, 0);
  if (aecc_version >= 482)
    {
      FIELD_BL (num_items, 0);
      AEC_REPEAT (_obj->num_items, items, Dwg_AECCSectionNetworkPart_items, i1)
          FIELD_B (items[i1].unknown_0, 0);
          FIELD_3BD (items[i1].location, 0);
          FIELD_BD (items[i1].station, 0);
          FIELD_3BD (items[i1].cut_direction, 0);
      AEC_END_REPEAT (items)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionPipeNetwork_ObsoleteLblData)
  FIELD_HANDLE (unknown_0, 4, 0);
  FIELD_BL (num_labels, 0);
  AEC_REPEAT (_obj->num_labels, labels, Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_labels, i1)
      FIELD_HANDLE (labels[i1].unknown_0, 4, 0);
      FIELD_BL (labels[i1].unknown_8, 0);
      FIELD_BL (labels[i1].unknown_c, 0);
      FIELD_BL (labels[i1].num_data, 0);
      AEC_REPEAT (_obj->labels[i1].num_data, labels[i1].data, Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_data, i2)
          FIELD_3BD (labels[i1].data[i2].unknown_0, 0);
          FIELD_BD (labels[i1].data[i2].unknown_18, 0);
          FIELD_B (labels[i1].data[i2].has_properties, 0);
          if (_obj->labels[i1].data[i2].has_properties)
            {
              AEC_SUB (labels[i1].data[i2].properties, AECCVariantArray);
            }
          FIELD_BL (labels[i1].data[i2].unknown_38, 0);
      AEC_END_REPEAT (labels[i1].data)
  AEC_END_REPEAT (labels)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionPipeNetwork)
  AEC_BASE (AECCImpSection);
  SUBCLASS (AeccImpSectionPipeNetwork)
  FIELD_BL (num_parts, 0);
  AEC_REPEAT (_obj->num_parts, parts, Dwg_AECCImpSectionPipeNetwork_parts, i1)
      AEC_SUB (parts[i1].part, AECCSectionNetworkPart);
  AEC_END_REPEAT (parts)
  if (aecc_version > 360 && aecc_version < 582)
    {
      FIELD_BL (num_obsolete_labels_290, 0);
      AEC_REPEAT (_obj->num_obsolete_labels_290, obsolete_labels_290, Dwg_AECCImpSectionPipeNetwork_obsolete_labels_290, i1)
          AEC_SUB (obsolete_labels_290[i1].label_data, AECCImpSectionPipeNetwork_ObsoleteLblData);
      AEC_END_REPEAT (obsolete_labels_290)
      FIELD_BL (num_obsolete_labels_2a8, 0);
      AEC_REPEAT (_obj->num_obsolete_labels_2a8, obsolete_labels_2a8, Dwg_AECCImpSectionPipeNetwork_obsolete_labels_2a8, i1)
          AEC_SUB (obsolete_labels_2a8[i1].label_data, AECCImpSectionPipeNetwork_ObsoleteLblData);
      AEC_END_REPEAT (obsolete_labels_2a8)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSectionPressurePart)
  SUBCLASS (AECCSectionPressurePart)
  FIELD_HANDLE (part_id, 4, 0);
  FIELD_3BD (unknown_20, 0);
  FIELD_BD (unknown_90, 0);
  FIELD_3BD (unknown_38, 0);
  FIELD_B (unknown_98, 0);
  FIELD_BL (num_unknown_50, 0);
  HANDLE_VECTOR (unknown_50, num_unknown_50, 5, 0);
  FIELD_BL (num_unknown_68, 0);
  HANDLE_VECTOR (unknown_68, num_unknown_68, 5, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSectionPressurePipe)
  SUBCLASS (AECCSectionPressurePipe)
  FIELD_HANDLE (part_id, 4, 0);
  FIELD_BL (unknown_90, 0);
  FIELD_BL (unknown_94, 0);
  FIELD_3BD (unknown_20, 0);
  FIELD_BD (unknown_98, 0);
  FIELD_3BD (unknown_38, 0);
  FIELD_BL (unknown_a0, 0);
  FIELD_BL (num_unknown_50, 0);
  HANDLE_VECTOR (unknown_50, num_unknown_50, 5, 0);
  FIELD_BL (num_unknown_68, 0);
  HANDLE_VECTOR (unknown_68, num_unknown_68, 5, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionPressurePipeNetwork)
  AEC_BASE (AECCImpSection);
  SUBCLASS (AeccImpSectionPressurePipeNetwork)
  FIELD_HANDLE (unknown_278, 5, 0);
  FIELD_BL (num_parts_data, 0);
  AEC_REPEAT (_obj->num_parts_data, parts_data, Dwg_AECCImpSectionPressurePipeNetwork_parts_data, i1)
      AEC_SUB (parts_data[i1].part, AECCSectionPressurePart);
  AEC_END_REPEAT (parts_data)
  FIELD_BL (num_pipes_data, 0);
  AEC_REPEAT (_obj->num_pipes_data, pipes_data, Dwg_AECCImpSectionPressurePipeNetwork_pipes_data, i1)
      AEC_SUB (pipes_data[i1].pipe, AECCSectionPressurePipe);
  AEC_END_REPEAT (pipes_data)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionProjection)
  AEC_BASE (AECCImpSection);
  SUBCLASS (AeccImpSectionProjection)
  FIELD_BL (num_projection_infos, 0);
  AEC_REPEAT (_obj->num_projection_infos, projection_infos, Dwg_AECCImpSectionProjection_projection_infos, i1)
      AEC_SUB (projection_infos[i1].info, AECCProjectionInfo);
  AEC_END_REPEAT (projection_infos)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionProjectionLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSectionProjectionLabel)
  AEC_SUB (unknown_2d0, AECCXRefHeader);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionSegmentBandLabeling)
  AEC_BASE (AECCImpSectionBandLabeling);
  SUBCLASS (AeccImpSectionSegmentBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionSegmentLabeling)
  AEC_BASE (AECCImpSectionLabeling);
  SUBCLASS (AeccImpSectionSegmentLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionViewDepthLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSectionViewDepthLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionViewQuantityTakeoffTable)
  AEC_BASE (AECCImpScheduleTable);
  SUBCLASS (AeccImpSectionViewQuantityTakeoffTable)
  FIELD_HANDLE (unknown_2d0, 5, 0);
  FIELD_BL (unknown_2d8, 0);
  FIELD_BL (num_materials, 0);
  AEC_REPEAT (_obj->num_materials, materials, Dwg_AECCImpSectionViewQuantityTakeoffTable_materials, i1)
      FIELD_TF (materials[i1].material_list_id, 16, 0);
      FIELD_TF (materials[i1].material_id, 16, 0);
  AEC_END_REPEAT (materials)
  if (aecc_version >= 1032)
    {
      FIELD_HANDLE (unknown_2f8, 5, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSectionalDataBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpSectionalDataBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSheet)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpSheet)
  FIELD_HANDLE (sample_line_group, 5, 0);
  FIELD_HANDLE (sheet_style, 5, 0);
  FIELD_BL (sheet_number, 0);
  if (aecc_version >= 850)
    {
      FIELD_BL (section_view_group_number, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSmartReferenceArray)
  FIELD_BL (num_references, 0);
  AEC_REPEAT (_obj->num_references, references, Dwg_AECCSmartReferenceArray_references, i1)
      AEC_SUB (references[i1].reference, AECCSmartReference);
  AEC_END_REPEAT (references)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSpanningPipeLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSpanningPipeLabel)
  AEC_SUB (spanning_pipes, AECCSmartReferenceArray);
  AEC_SUB (spanning_structures, AECCSmartReferenceArray);
  FIELD_B (is_show_spanning_parts, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSpanningPipeProfileLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSpanningPipeProfileLabel)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (graph, 4, 0);
    }
  else
    {
      AEC_SUB (graph_xref, AECCXRefHeader);
      AEC_SUB (item_contexts, AECCSmartReferenceArray);
      AEC_SUB (unknown_330, AECCSmartReferenceArray);
      FIELD_B (unknown_348, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSpeedBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpSpeedBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpStaElevLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpStaElevLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpStaOffsetLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpStaOffsetLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpStructure)
  AEC_BASE (AECCImpNetworkPart);
  SUBCLASS (AeccImpStructure)
  if (aecc_version < 582)
    {
      FIELD_BL (num_obsolete_labels, 0);
      AEC_REPEAT (_obj->num_obsolete_labels, obsolete_labels, Dwg_AECCImpStructure_obsolete_labels, i1)
          FIELD_3BD (obsolete_labels[i1].location, 0);
          FIELD_BD (obsolete_labels[i1].unknown_18, 0);
          AEC_SUB (obsolete_labels[i1].properties, AECCVariantArray);
          FIELD_BL (obsolete_labels[i1].unknown_38, 0);
      AEC_END_REPEAT (obsolete_labels)
    }
  AEC_OBJ (unknown_278);
  AEC_OBJ (unknown_280);
  if (aecc_version >= 476)
    {
      FIELD_BD (surface_adjustment, 0);
      FIELD_BD (sump_depth, 0);
      FIELD_BD (unknown_298, 0);
      FIELD_B (is_automatic_surface_adjustment, 0);
      FIELD_BL (control_sump_mode, 0);
    }
  if (aecc_version >= 582)
    {
      FIELD_HANDLE (unknown_2a8, 5, 0);
      if (aecc_version > 678)
        {
          FIELD_BD (hydraulic_grade_line, 0);
          FIELD_BD (energy_grade_line, 0);
          FIELD_BD (known_capacity, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpStructureLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpStructureLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpStructureProfileLabel)
  AEC_BASE (AECCImpPartProfileLabel);
  SUBCLASS (AeccImpStructureProfileLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpStructureSectionLabel)
  AEC_BASE (AECCImpPartSectionLabel);
  SUBCLASS (AeccImpStructureSectionLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyLabelTraits)
  SUBCLASS (AECCSubassemblyLabelTraits)
  FIELD_BL (ent_index, 0);
  FIELD_T (unknown_20, 0);
  AEC_SUB (properties, AECCVariantArray);
  FIELD_B (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyLinkLabelTraits)
  SUBCLASS (AECCSubassemblyLinkLabelTraits)
  FIELD_BL (ent_index, 0);
  FIELD_BL (unknown_1c, 0);
  FIELD_T (unknown_20, 0);
  AEC_SUB (properties, AECCVariantArray);
  FIELD_B (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSubassembly)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpSubassembly)
  FIELD_T (unknown_1a0, 0);
  FIELD_T (unknown_1a8, 0);
  FIELD_T (unknown_1b0, 0);
  FIELD_T (unknown_1b8, 0);
  FIELD_T (unknown_1c0, 0);
  FIELD_T (unknown_1c8, 0);
  if (aecc_version >= 1032)
    {
      FIELD_T (unknown_1d0, 0);
    }
  if (aecc_version >= 361)
    {
      FIELD_T (unknown_1d8, 0);
    }
  FIELD_HANDLE (assembly, 4, 0);
  FIELD_HANDLE (subassembly_style, 5, 0);
  AEC_SUB (data, AECCSubassemblyData);
  FIELD_HANDLE (roadway_style_set, 5, 0);
  FIELD_BL (unknown_200, 0);
  FIELD_BL (unknown_204, 0);
  FIELD_BL (unknown_208, 0);
  if (aecc_version < 361)
    {
      FIELD_B (unknown_r1, 0);
    }
  else
    {
      FIELD_BL (unknown_20c, 0);
      FIELD_TF (unknown_210, 16, 0);
    }
  FIELD_B (unknown_218, 0);
  FIELD_BD (default_loop_offset_in_layout_mode, 0);
  FIELD_B (unknown_228, 0);
  FIELD_BL (num_point_overrides, 0);
  AEC_REPEAT (_obj->num_point_overrides, point_overrides, Dwg_AECCImpSubassembly_point_overrides, i1)
      AEC_SUB (point_overrides[i1].traits, AECCSubassemblyLabelTraits);
  AEC_END_REPEAT (point_overrides)
  FIELD_BL (num_link_overrides, 0);
  AEC_REPEAT (_obj->num_link_overrides, link_overrides, Dwg_AECCImpSubassembly_link_overrides, i1)
      AEC_SUB (link_overrides[i1].traits, AECCSubassemblyLinkLabelTraits);
  AEC_END_REPEAT (link_overrides)
  FIELD_BL (num_shape_overrides, 0);
  AEC_REPEAT (_obj->num_shape_overrides, shape_overrides, Dwg_AECCImpSubassembly_shape_overrides, i1)
      AEC_SUB (shape_overrides[i1].traits, AECCSubassemblyLabelTraits);
  AEC_END_REPEAT (shape_overrides)
  if (aecc_version >= 678)
    {
      FIELD_T (unknown_278, 0);
      if (aecc_version >= 679)
        {
          FIELD_B (unknown_280, 0);
          if (aecc_version >= 929)
            {
              FIELD_B (unknown_281, 0);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSuperElevationBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpSuperElevationBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSuperelevationDiagram)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpSuperelevationDiagram)
  FIELD_HANDLE (alignment, 5, 0);
  FIELD_HANDLE (graph_superelevation_style, 5, 0);
  FIELD_3BD (unknown_138, 0);
  FIELD_BL (num_invisible_components, 0);
  AEC_REPEAT (_obj->num_invisible_components, invisible_components, Dwg_AECCImpSuperelevationDiagram_invisible_components, i1)
      AEC_SUB (invisible_components[i1].component, AECCAlignmentCrossSlope);
  AEC_END_REPEAT (invisible_components)
  FIELD_BL (unknown_150, 0);
  FIELD_BD (start_station, 0);
  FIELD_BD (end_station, 0);
  FIELD_BL (num_lanes, 0);
  AEC_REPEAT (_obj->num_lanes, lanes, Dwg_AECCImpSuperelevationDiagram_lanes, i1)
      AEC_SUB (lanes[i1].cross_slope, AECCAlignmentCrossSlope);
      FIELD_CMC (lanes[i1].color, 0);
  AEC_END_REPEAT (lanes)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDef)
  SUBCLASS (AECCSurfaceDef)
  FIELD_BL (is_active, 0);
  FIELD_BL (num_guid_bytes, 0);
  FIELD_TF (guid, _obj->num_guid_bytes, 0);
  FIELD_BL (unknown_34, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefReference)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefReference)
  FIELD_HANDLE (ref, 5, 0);
  FIELD_T (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefPointGroup)
  AEC_BASE (AECCSurfaceDefReference);
  SUBCLASS (AECCSurfaceDefPointGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefAddPoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefAddPoint)
  FIELD_BD (location, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefDeletePoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefDeletePoint)
  FIELD_BD (location, 0);
  FIELD_BD (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefVolume)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefVolume)
  FIELD_HANDLE (base_surface, 5, 0);
  FIELD_HANDLE (comp_surface, 5, 0);
  FIELD_T (unknown_48, 0);
  FIELD_T (unknown_50, 0);
  if (aecc_version >= 678)
    {
      FIELD_BD (cut_factor, 0);
      FIELD_BD (fill_factor, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefVolumeGrid)
  AEC_BASE (AECCSurfaceDefVolume);
  SUBCLASS (AECCSurfaceDefVolumeGrid)
  FIELD_BD (unknown_68, 0);
  FIELD_BD (unknown_70, 0);
  FIELD_BD (unknown_78, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefFile)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefFile)
  FIELD_T (unknown_38, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefLegacyTinFile)
  AEC_BASE (AECCSurfaceDefFile);
  SUBCLASS (AECCSurfaceDefLegacyTinFile)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefVolumeTin)
  AEC_BASE (AECCSurfaceDefVolume);
  SUBCLASS (AECCSurfaceDefVolumeTin)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefGridPointFile)
  AEC_BASE (AECCSurfaceDefFile);
  SUBCLASS (AECCSurfaceDefGridPointFile)
  if (aecc_version >= 678)
    {
      FIELD_B (unknown_48, 0);
      FIELD_BD (unknown_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefMovePoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefMovePoint)
  FIELD_BD (from, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (to, 0);
  FIELD_BD (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefSwapEdge)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefSwapEdge)
  FIELD_BD (location, 0);
  FIELD_BD (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefSmooth)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefSmooth)
  FIELD_BD (unknown_38, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BL (unknown_50, 0);
  FIELD_BL (num_vec_58, 0);
  AEC_3BD_VECTOR (vec_58, num_vec_58, 0);
  FIELD_BL (num_points, 0);
  AEC_3BD_VECTOR (points, num_points, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefPaste)
  AEC_BASE (AECCSurfaceDefReference);
  SUBCLASS (AECCSurfaceDefPaste)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefBreakLine)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefBreakLine)
  FIELD_BL (num_unknown_38, 0);
  HANDLE_VECTOR (unknown_38, num_unknown_38, 5, 0);
  FIELD_BD (min_ordinate_distance, 0);
  FIELD_T (unknown_58, 0);
  FIELD_BL (num_lines, 0);
  AEC_REPEAT (_obj->num_lines, lines, Dwg_AECCSurfaceDefBreakLine_lines, i1)
      FIELD_BL (lines[i1].num_points, 0);
      AEC_3BD_VECTOR (lines[i1].points, lines[i1].num_points, 0);
  AEC_END_REPEAT (lines)
  FIELD_BL (num_unknown_78, 0);
  FIELD_VECTOR (unknown_78, BL, num_unknown_78, 0);
  if (aecc_version >= 582)
    {
      FIELD_BD (supplementing_distance, 0);
    }
  if (aecc_version >= 678)
    {
      FIELD_BD (weeding_distance, 0);
      FIELD_BD (weeding_angle, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefBoundary)
  AEC_BASE (AECCSurfaceDefBreakLine);
  SUBCLASS (AECCSurfaceDefBoundary)
  FIELD_BL (operation, 0);
  FIELD_BL (is_non_destructive, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefWall)
  AEC_BASE (AECCSurfaceDefBreakLine);
  SUBCLASS (AECCSurfaceDefWall)
  FIELD_BL (unknown_a8, 0);
  FIELD_BL (unknown_ac, 0);
  FIELD_BL (unknown_b0, 0);
  FIELD_BL (num_vec_b8, 0);
  FIELD_VECTOR (vec_b8, BD, num_vec_b8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefRiseLower)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefRiseLower)
  FIELD_BD (offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefAddGridPoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefAddGridPoint)
  FIELD_BL (x_coordinate, 0);
  FIELD_BL (y_coordinate, 0);
  FIELD_BD (elevation, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefDeleteGridPoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefDeleteGridPoint)
  FIELD_BL (x_coordinate, 0);
  FIELD_BL (y_coordinate, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefModifyPoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefModifyPoint)
  FIELD_BD (location, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (elevation, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefModifyGridPoint)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefModifyGridPoint)
  FIELD_BL (x_coordinate, 0);
  FIELD_BL (y_coordinate, 0);
  FIELD_BD (elevation, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefAddLine)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefAddLine)
  FIELD_BD (start_point, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (end_point, 0);
  FIELD_BD (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefDeleteLine)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefDeleteLine)
  FIELD_BD (location, 0);
  FIELD_BD (unknown_40, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefBreakLineNonDestructive)
  AEC_BASE (AECCSurfaceDefBreakLine);
  SUBCLASS (AECCSurfaceDefBreakLineNonDestructive)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefMinimizeFlatAreas)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefMinimizeFlatAreas)
  FIELD_BL (unknown_38, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BL (is_add_points_to_flat_edges, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefContour)
  AEC_BASE (AECCSurfaceDefBreakLine);
  SUBCLASS (AECCSurfaceDefContour)
  if (aecc_version < 678)
    {
      FIELD_BD (weeding_distance_r1, 0);
      FIELD_BD (weeding_angle_r1, 0);
      FIELD_BD (supplementing_distance_r1, 0);
    }
  FIELD_BL (unknown_a8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefGridPointFile2012)
  AEC_BASE (AECCSurfaceDefFile);
  SUBCLASS (AECCSurfaceDefGridPointFile2012)
  if (aecc_version >= 678)
    {
      FIELD_T (unknown_58, 0);
      FIELD_B (unknown_48, 0);
      FIELD_BD (unknown_50, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefGradingGroup)
  AEC_BASE (AECCSurfaceDefReference);
  SUBCLASS (AECCSurfaceDefGradingGroup)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefPointFile)
  AEC_BASE (AECCSurfaceDefFile);
  SUBCLASS (AECCSurfaceDefPointFile)
  FIELD_HANDLE (points, 5, 0);
  FIELD_B (unknown_50, 0);
  FIELD_B (unknown_51, 0);
  FIELD_B (unknown_52, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefDrawingObject)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefDrawingObject)
  FIELD_BL (object_type, 0);
  FIELD_BL (is_maintain_edges, 0);
  FIELD_T (unknown_40, 0);
  FIELD_BL (num_points, 0);
  AEC_3BD_VECTOR (points, num_points, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefXMLFile)
  AEC_BASE (AECCSurfaceDefFile);
  SUBCLASS (AECCSurfaceDefXMLFile)
  FIELD_T (unknown_48, 0);
  FIELD_BL (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefTransform)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefTransform)
  AEC_SUB (transform, AECCMatrix3dBinary);
  FIELD_BL (transform_type, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefDeleteMultipleLines)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefDeleteMultipleLines)
  FIELD_BL (num_vec_38, 0);
  AEC_2RD_VECTOR (vec_38, num_vec_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefDeleteMultiplePoints)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefDeleteMultiplePoints)
  FIELD_BL (num_vec_38, 0);
  AEC_2RD_VECTOR (vec_38, num_vec_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefModifyMultiplePoints)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefModifyMultiplePoints)
  FIELD_BL (num_vec_38, 0);
  AEC_2RD_VECTOR (vec_38, num_vec_38, 0);
  FIELD_BD (elevation, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefCreateSnapshot)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefCreateSnapshot)
  FIELD_BL (unknown_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefFromCorridor)
  AEC_BASE (AECCSurfaceDefReference);
  SUBCLASS (AECCSurfaceDefFromCorridor)
  FIELD_TF (unknown_48, 16, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefUnknownDrawingObject)
  AEC_BASE (AECCSurfaceDefDrawingObject);
  SUBCLASS (AECCSurfaceDefUnknownDrawingObject)
  FIELD_BL (num_unknown_60, 0);
  FIELD_VECTOR (unknown_60, BL, num_unknown_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefSimplifySurface)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefSimplifySurface)
  FIELD_BL (unknown_38, 0);
  FIELD_BL (unknown_3c, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BL (num_vec_50, 0);
  AEC_3BD_VECTOR (vec_50, num_vec_50, 0);
  FIELD_BL (unknown_68, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefCreateCropped)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefCreateCropped)
  FIELD_T (unknown_38, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_48, 0);
  FIELD_BL (unknown_4c, 0);
  FIELD_BL (num_vec_50, 0);
  AEC_3BD_VECTOR (vec_50, num_vec_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefCreateCroppedByObject)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefCreateCroppedByObject)
  FIELD_T (unknown_38, 0);
  FIELD_BL (unknown_40, 0);
  FIELD_BL (unknown_44, 0);
  FIELD_BL (unknown_48, 0);
  FIELD_BL (unknown_4c, 0);
  FIELD_BL (unknown_50, 0);
  FIELD_BL (unknown_54, 0);
  FIELD_BL (unknown_58, 0);
  FIELD_BL (unknown_5c, 0);
  FIELD_2RD (unknown_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefUnknownSurface)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefUnknownSurface)
  FIELD_HANDLE (unknown_38, 5, 0);
  FIELD_T (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_HANDLE (unknown_50, 5, 0);
  FIELD_BL (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefAddMultiplePoints)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefAddMultiplePoints)
  FIELD_BL (num_points, 0);
  AEC_3BD_VECTOR (points, num_points, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefAddFromIMXFile)
  AEC_BASE (AECCSurfaceDefFile);
  SUBCLASS (AECCSurfaceDefAddFromIMXFile)
  FIELD_T (unknown_48, 0);
  FIELD_T (unknown_50, 0);
  FIELD_T (unknown_58, 0);
  FIELD_BL (unknown_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceDefExtrapolate)
  AEC_BASE (AECCSurfaceDef);
  SUBCLASS (AECCSurfaceDefExtrapolate)
  FIELD_BL (num_vec_38, 0);
  AEC_3BD_VECTOR (vec_38, num_vec_38, 0);
  FIELD_BD (offset, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurface_Def)
  FIELD_BL (type, 0);
  if (_obj->type == 0)
    {
      AEC_SUB (point_group, AECCSurfaceDefPointGroup);
    }
  if (_obj->type == 1)
    {
      AEC_SUB (add_point, AECCSurfaceDefAddPoint);
    }
  if (_obj->type == 2)
    {
      AEC_SUB (delete_point, AECCSurfaceDefDeletePoint);
    }
  if (_obj->type == 3)
    {
      AEC_SUB (volume_grid, AECCSurfaceDefVolumeGrid);
    }
  if (_obj->type == 5)
    {
      AEC_SUB (legacy_tin_file, AECCSurfaceDefLegacyTinFile);
    }
  if (_obj->type == 6)
    {
      AEC_SUB (volume_tin, AECCSurfaceDefVolumeTin);
    }
  if (_obj->type == 7)
    {
      AEC_SUB (grid_point_file, AECCSurfaceDefGridPointFile);
    }
  if (_obj->type == 8)
    {
      AEC_SUB (move_point, AECCSurfaceDefMovePoint);
    }
  if (_obj->type == 9)
    {
      AEC_SUB (swap_edge, AECCSurfaceDefSwapEdge);
    }
  if (_obj->type == 11)
    {
      AEC_SUB (smooth, AECCSurfaceDefSmooth);
    }
  if (_obj->type == 12)
    {
      AEC_SUB (paste, AECCSurfaceDefPaste);
    }
  if (_obj->type == 13)
    {
      AEC_SUB (boundary, AECCSurfaceDefBoundary);
    }
  if (_obj->type == 14)
    {
      AEC_SUB (break_line, AECCSurfaceDefBreakLine);
    }
  if (_obj->type == 16)
    {
      AEC_SUB (wall, AECCSurfaceDefWall);
    }
  if (_obj->type == 17)
    {
      AEC_SUB (rise_lower, AECCSurfaceDefRiseLower);
    }
  if (_obj->type == 18)
    {
      AEC_SUB (add_grid_point, AECCSurfaceDefAddGridPoint);
    }
  if (_obj->type == 19)
    {
      AEC_SUB (delete_grid_point, AECCSurfaceDefDeleteGridPoint);
    }
  if (_obj->type == 20)
    {
      AEC_SUB (modify_point, AECCSurfaceDefModifyPoint);
    }
  if (_obj->type == 21)
    {
      AEC_SUB (modify_grid_point, AECCSurfaceDefModifyGridPoint);
    }
  if (_obj->type == 22)
    {
      AEC_SUB (add_line, AECCSurfaceDefAddLine);
    }
  if (_obj->type == 23)
    {
      AEC_SUB (delete_line, AECCSurfaceDefDeleteLine);
    }
  if (_obj->type == 24)
    {
      AEC_SUB (break_line_non_destructive, AECCSurfaceDefBreakLineNonDestructive);
    }
  if (_obj->type == 25)
    {
      AEC_SUB (minimize_flat_areas, AECCSurfaceDefMinimizeFlatAreas);
    }
  if (_obj->type == 27)
    {
      AEC_SUB (contour, AECCSurfaceDefContour);
    }
  if (_obj->type == 28)
    {
      AEC_SUB (grid_point_file_2012, AECCSurfaceDefGridPointFile2012);
    }
  if (_obj->type == 29)
    {
      AEC_SUB (grading_group, AECCSurfaceDefGradingGroup);
    }
  if (_obj->type == 30)
    {
      AEC_SUB (point_file, AECCSurfaceDefPointFile);
    }
  if (_obj->type == 31)
    {
      AEC_SUB (drawing_object, AECCSurfaceDefDrawingObject);
    }
  if (_obj->type == 33)
    {
      AEC_SUB (xml_file, AECCSurfaceDefXMLFile);
    }
  if (_obj->type == 34)
    {
      AEC_SUB (transform, AECCSurfaceDefTransform);
    }
  if (_obj->type == 35)
    {
      AEC_SUB (delete_multiple_lines, AECCSurfaceDefDeleteMultipleLines);
    }
  if (_obj->type == 36)
    {
      AEC_SUB (delete_multiple_points, AECCSurfaceDefDeleteMultiplePoints);
    }
  if (_obj->type == 37)
    {
      AEC_SUB (modify_multiple_points, AECCSurfaceDefModifyMultiplePoints);
    }
  if (_obj->type == 40)
    {
      AEC_SUB (create_snapshot, AECCSurfaceDefCreateSnapshot);
    }
  if (_obj->type == 41)
    {
      AEC_SUB (from_corridor, AECCSurfaceDefFromCorridor);
    }
  if (_obj->type == 42)
    {
      AEC_SUB (unknown_drawing_object, AECCSurfaceDefUnknownDrawingObject);
    }
  if (_obj->type == 43)
    {
      AEC_SUB (simplify_surface, AECCSurfaceDefSimplifySurface);
    }
  if (_obj->type == 44)
    {
      AEC_SUB (create_cropped, AECCSurfaceDefCreateCropped);
    }
  if (_obj->type == 45)
    {
      AEC_SUB (create_cropped_by_object, AECCSurfaceDefCreateCroppedByObject);
    }
  if (_obj->type == 46)
    {
      AEC_SUB (unknown_surface, AECCSurfaceDefUnknownSurface);
    }
  if (_obj->type == 47)
    {
      AEC_SUB (add_multiple_points, AECCSurfaceDefAddMultiplePoints);
    }
  if (_obj->type == 50)
    {
      AEC_SUB (add_from_imx_file, AECCSurfaceDefAddFromIMXFile);
    }
  if (_obj->type == 51)
    {
      AEC_SUB (extrapolate, AECCSurfaceDefExtrapolate);
    }
  if (!(_obj->type == 0 || _obj->type == 1 || _obj->type == 2 || _obj->type == 3 || _obj->type == 5 || _obj->type == 6 || _obj->type == 7 || _obj->type == 8 || _obj->type == 9 || _obj->type == 11 || _obj->type == 12 || _obj->type == 13 || _obj->type == 14 || _obj->type == 16 || _obj->type == 17 || _obj->type == 18 || _obj->type == 19 || _obj->type == 20 || _obj->type == 21 || _obj->type == 22 || _obj->type == 23 || _obj->type == 24 || _obj->type == 25 || _obj->type == 27 || _obj->type == 28 || _obj->type == 29 || _obj->type == 30 || _obj->type == 31 || _obj->type == 33 || _obj->type == 34 || _obj->type == 35 || _obj->type == 36 || _obj->type == 37 || _obj->type == 40 || _obj->type == 41 || _obj->type == 42 || _obj->type == 43 || _obj->type == 44 || _obj->type == 45 || _obj->type == 46 || _obj->type == 47 || _obj->type == 50 || _obj->type == 51))
    {
      AEC_UNSUPPORTED (AECCImpSurface_Def, "unknown surface definition type");
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceAnalysisNode)
  SUBCLASS (AECCSurfaceAnalysisNode)
  FIELD_CMC (major_color, 0);
  FIELD_BD (min_value, 0);
  FIELD_BD (max_value, 0);
  FIELD_BD (min_aux_value, 0);
  FIELD_BD (max_aux_value, 0);
  FIELD_2RD (min_point, 0);
  FIELD_2RD (max_point, 0);
  FIELD_BL (unknown_78, 0);
  FIELD_BL (unknown_7c, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_HANDLE (minor_linetype, 5, 0);
  FIELD_HANDLE (major_linetype, 5, 0);
  FIELD_CMC (minor_color, 0);
  FIELD_CMC (unknown_b8, 0);
  FIELD_T (unknown_d8, 0);
  FIELD_BS (unknown_e0, 0);
  FIELD_BS (minor_line_weight, 0);
  FIELD_BS (major_line_weight, 0);
  FIELD_BL (unknown_ec, 0);
  FIELD_T (unknown_f0, 0);
  FIELD_BL (num_unknown_f8, 0);
  FIELD_VECTOR (unknown_f8, BL, num_unknown_f8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedOffset)
  SUBCLASS (AECCWatershedOffset)
  FIELD_BL (unknown_18, 0);
  FIELD_3BD (unknown_20, 0);
  FIELD_3BD (unknown_38, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershed)
  SUBCLASS (AECCWatershed)
  FIELD_BL (id, 0);
  FIELD_BL (num_boundary, 0);
  AEC_3BD_VECTOR (boundary, num_boundary, 0);
  FIELD_3BD (unknown_38, 0);
  FIELD_3BD (unknown_50, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedBPoint)
  AEC_BASE (AECCWatershed);
  SUBCLASS (AECCWatershedBPoint)
  FIELD_BL (num_vec_68, 0);
  AEC_3BD_VECTOR (vec_68, num_vec_68, 0);
  FIELD_BL (num_target_points, 0);
  AEC_3BD_VECTOR (target_points, num_target_points, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedBSegment)
  AEC_BASE (AECCWatershed);
  SUBCLASS (AECCWatershedBSegment)
  FIELD_BL (num_target_segment, 0);
  AEC_3BD_VECTOR (target_segment, num_target_segment, 0);
  FIELD_BL (unknown_80, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedDepression)
  AEC_BASE (AECCWatershed);
  SUBCLASS (AECCWatershedDepression)
  if (aecc_version < 678)
    {
      FIELD_BL (num_unknown_68, 0);
      AEC_3BD_VECTOR (unknown_68, num_unknown_68, 0);
    }
  else
    {
      FIELD_BL (num_unknown_c0, 0);
      FIELD_VECTOR (unknown_c0, BL, num_unknown_c0, 0);
    }
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BL (num_unknown_90, 0);
  AEC_3BD_VECTOR (unknown_90, num_unknown_90, 0);
  FIELD_BL (num_target_points, 0);
  AEC_3BD_VECTOR (target_points, num_target_points, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedFlatArea)
  AEC_BASE (AECCWatershed);
  SUBCLASS (AECCWatershedFlatArea)
  FIELD_BL (num_vec_68, 0);
  FIELD_VECTOR (vec_68, BL, num_vec_68, 0);
  FIELD_BL (unknown_80, 0);
  FIELD_BL (unknown_84, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedMultiDrain)
  AEC_BASE (AECCWatershed);
  SUBCLASS (AECCWatershedMultiDrain)
  FIELD_BL (num_vec_68, 0);
  FIELD_VECTOR (vec_68, BL, num_vec_68, 0);
  FIELD_BL (unknown_80, 0);
  FIELD_BL (num_target_points, 0);
  AEC_3BD_VECTOR (target_points, num_target_points, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCWatershedMultiDrainNotch)
  AEC_BASE (AECCWatershed);
  SUBCLASS (AECCWatershedMultiDrainNotch)
  FIELD_BL (num_vec_68, 0);
  FIELD_VECTOR (vec_68, BL, num_vec_68, 0);
  FIELD_BL (unknown_80, 0);
  FIELD_BL (num_target_segment, 0);
  AEC_3BD_VECTOR (target_segment, num_target_segment, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurface_Watershed)
  FIELD_BL (type, 0);
  if (_obj->type == 0)
    {
      AEC_SUB (boundary_point, AECCWatershedBPoint);
    }
  if (_obj->type == 1)
    {
      AEC_SUB (boundary_segment, AECCWatershedBSegment);
    }
  if (_obj->type == 3)
    {
      AEC_SUB (depression, AECCWatershedDepression);
    }
  if (_obj->type == 4)
    {
      AEC_SUB (flat_area, AECCWatershedFlatArea);
    }
  if (_obj->type == 5)
    {
      AEC_SUB (multi_drain, AECCWatershedMultiDrain);
    }
  if (_obj->type == 7)
    {
      AEC_SUB (multi_drain_notch, AECCWatershedMultiDrainNotch);
    }
  if (!(_obj->type == 0 || _obj->type == 1 || _obj->type == 3 || _obj->type == 4 || _obj->type == 5 || _obj->type == 7))
    {
      AEC_UNSUPPORTED (AECCImpSurface_Watershed, "unknown watershed type");
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurface)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpSurface)
  FIELD_BL (unknown_1a0, 0);
  FIELD_BL (num_definitions, 0);
  FIELD_BL (unknown_1a4, 0);
  FIELD_BL (unknown_1a8, 0);
  FIELD_BL (unknown_1ac, 0);
  FIELD_BL (unknown_1b0, 0);
  FIELD_BL (unknown_1b4, 0);
  FIELD_BL (unknown_1b8, 0);
  AEC_REPEAT (_obj->num_definitions, definitions, Dwg_AECCImpSurface_definitions, i1)
      AEC_SUB (definitions[i1].definition, AECCImpSurface_Def);
  AEC_END_REPEAT (definitions)
  FIELD_RC (num_elevation_analysis, 0);
  AEC_REPEAT (_obj->num_elevation_analysis, elevation_analysis, Dwg_AECCImpSurface_elevation_analysis, i1)
      AEC_SUB (elevation_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (elevation_analysis)
  FIELD_RC (num_slope_analysis, 0);
  AEC_REPEAT (_obj->num_slope_analysis, slope_analysis, Dwg_AECCImpSurface_slope_analysis, i1)
      AEC_SUB (slope_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (slope_analysis)
  FIELD_RC (num_direction_analysis, 0);
  AEC_REPEAT (_obj->num_direction_analysis, direction_analysis, Dwg_AECCImpSurface_direction_analysis, i1)
      AEC_SUB (direction_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (direction_analysis)
  FIELD_RC (num_slope_arrow_analysis, 0);
  AEC_REPEAT (_obj->num_slope_arrow_analysis, slope_arrow_analysis, Dwg_AECCImpSurface_slope_arrow_analysis, i1)
      AEC_SUB (slope_arrow_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (slope_arrow_analysis)
  FIELD_RC (num_contour_analysis, 0);
  AEC_REPEAT (_obj->num_contour_analysis, contour_analysis, Dwg_AECCImpSurface_contour_analysis, i1)
      AEC_SUB (contour_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (contour_analysis)
  FIELD_RC (num_user_contour_analysis, 0);
  AEC_REPEAT (_obj->num_user_contour_analysis, user_contour_analysis, Dwg_AECCImpSurface_user_contour_analysis, i1)
      AEC_SUB (user_contour_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (user_contour_analysis)
  FIELD_BL (num_watershed_analysis, 0);
  AEC_REPEAT (_obj->num_watershed_analysis, watershed_analysis, Dwg_AECCImpSurface_watershed_analysis, i1)
      AEC_SUB (watershed_analysis[i1].node, AECCSurfaceAnalysisNode);
  AEC_END_REPEAT (watershed_analysis)
  FIELD_BD (unknown_280, 0);
  FIELD_B (unknown_288, 0);
  FIELD_B (unknown_289, 0);
  FIELD_B (is_copy_deleted_dependencies, 0);
  if (aecc_version < 582)
    {
      FIELD_BL (num_unknown_448, 0);
      AEC_REPEAT (_obj->num_unknown_448, unknown_448, Dwg_AECCImpSurface_unknown_448, i1)
          FIELD_HANDLE (unknown_448[i1].unknown_0, 5, 0);
          FIELD_HANDLE (unknown_448[i1].unknown_8, 5, 0);
          FIELD_HANDLE (unknown_448[i1].unknown_10, 5, 0);
          FIELD_HANDLE (unknown_448[i1].unknown_18, 5, 0);
      AEC_END_REPEAT (unknown_448)
      FIELD_BL (unknown_290_r1, 0);
      FIELD_BL (num_obsolete_labels, 0);
      AEC_REPEAT (_obj->num_obsolete_labels, obsolete_labels, Dwg_AECCImpSurface_obsolete_labels, i1)
          FIELD_BL (obsolete_labels[i1].unknown_0, 0);
          FIELD_BD (obsolete_labels[i1].unknown_8, 0);
          FIELD_BL (obsolete_labels[i1].unknown_10, 0);
          FIELD_B (obsolete_labels[i1].unknown_14, 0);
          FIELD_RC (obsolete_labels[i1].unknown_15, 0);
          FIELD_HANDLE (obsolete_labels[i1].unknown_18, 5, 0);
          FIELD_3BD (obsolete_labels[i1].unknown_20, 0);
          FIELD_3BD (obsolete_labels[i1].unknown_38, 0);
          FIELD_BL (obsolete_labels[i1].unknown_50, 0);
          FIELD_3BD (obsolete_labels[i1].unknown_58, 0);
          FIELD_3BD (obsolete_labels[i1].unknown_70, 0);
      AEC_END_REPEAT (obsolete_labels)
    }
  else
    {
      FIELD_BL (unknown_28c, 0);
      FIELD_BL (unknown_290, 0);
    }
  FIELD_B (unknown_294, 0);
  FIELD_HANDLE (unknown_298, 5, 0);
  FIELD_BL (unknown_2a0, 0);
  if (aecc_version > 360)
    {
      FIELD_BL (num_watershed_offsets, 0);
      AEC_REPEAT (_obj->num_watershed_offsets, watershed_offsets, Dwg_AECCImpSurface_watershed_offsets, i1)
          AEC_SUB (watershed_offsets[i1].offset, AECCWatershedOffset);
      AEC_END_REPEAT (watershed_offsets)
    }
  FIELD_B (unknown_2c0, 0);
  FIELD_BL (num_watersheds, 0);
  AEC_REPEAT (_obj->num_watersheds, watersheds, Dwg_AECCImpSurface_watersheds, i1)
      AEC_SUB (watersheds[i1].watershed, AECCImpSurface_Watershed);
  AEC_END_REPEAT (watersheds)
  FIELD_B (is_auto_rebuild, 0);
  FIELD_BL (filter, 0);
  FIELD_BL (num_mask_reactors, 0);
  HANDLE_VECTOR (mask_reactors, num_mask_reactors, 5, 0);
  if (aecc_version > 360 && aecc_version < 582)
    {
      FIELD_HANDLE (unknown_r1, 5, 0);
    }
  if (aecc_version >= 751)
    {
      FIELD_BL (num_unknown_460, 0);
      HANDLE_VECTOR (unknown_460, num_unknown_460, 4, 0);
    }
  if (aecc_version >= 752)
    {
      FIELD_B (is_draped, 0);
      if (_obj->is_draped)
        {
          FIELD_BD (drape_size, 0);
          FIELD_BD (unknown_488, 0);
          FIELD_BD (drape_location, 0);
          FIELD_BD (unknown_498, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceContourLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpSurfaceContourLabeling)
  FIELD_BL (num_vec_290, 0);
  AEC_3BD_VECTOR (vec_290, num_vec_290, 0);
  FIELD_B (is_display_label_line, 0);
  FIELD_B (is_display_major_labels, 0);
  FIELD_B (is_display_minor_labels, 0);
  FIELD_B (is_display_user_labels, 0);
  FIELD_HANDLE (major_label_style, 5, 0);
  FIELD_HANDLE (minor_label_style, 5, 0);
  FIELD_HANDLE (user_label_style, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceElevLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSurfaceElevLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceGrid_GridData)
  if (aecc_version >= 678)
    {
      FIELD_TF (unknown_28, 5, 0);
    }
  FIELD_BD (unknown_30, 0);
  FIELD_BD (unknown_38, 0);
  FIELD_BD (unknown_40, 0);
  FIELD_BD (unknown_48, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_BL (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  FIELD_BD (unknown_68, 0);
  FIELD_BL (x_dim, 0);
  FIELD_BL (x_base, 0);
  FIELD_BL (y_dim, 0);
  FIELD_BL (y_base, 0);
  FIELD_BD (unknown_80, 0);
  FIELD_BD (unknown_88, 0);
  FIELD_BL (point_count, 0);
  FIELD_BL (cell_count, 0);
  if (_obj->x_dim != 0)
    {
      AEC_REPEAT (_obj->x_dim, x_base_positions, Dwg_AECCImpSurfaceGrid_GridData_x_base_positions, i1)
          FIELD_RL (x_base_positions[i1].value, 0);
      AEC_END_REPEAT (x_base_positions)
      AEC_REPEAT (_obj->x_dim, x_base_offsets, Dwg_AECCImpSurfaceGrid_GridData_x_base_offsets, i1)
          FIELD_RL (x_base_offsets[i1].value, 0);
      AEC_END_REPEAT (x_base_offsets)
      FIELD_RL (num_points, 0);
      AEC_REPEAT (_obj->num_points, points, Dwg_AECCImpSurfaceGrid_GridData_points, i1)
          FIELD_RD (points[i1].unknown_0, 0);
          FIELD_RL (points[i1].unknown_8, 0);
          FIELD_RL (points[i1].unknown_c, 0);
      AEC_END_REPEAT (points)
    }
  FIELD_BL (unknown_e0, 0);
  FIELD_BL (unknown_e4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceGrid_Data)
  AEC_SUB (data, AECCImpSurfaceGrid_GridData);
  FIELD_BL (num_sub_grids, 0);
  AEC_REPEAT (_obj->num_sub_grids, sub_grids, Dwg_AECCImpSurfaceGrid_Data_sub_grids, i1)
      FIELD_BD (sub_grids[i1].origin_x, 0);
      FIELD_BD (sub_grids[i1].origin_y, 0);
      FIELD_BD (sub_grids[i1].cell_x, 0);
      FIELD_BD (sub_grids[i1].cell_y, 0);
      FIELD_BD (sub_grids[i1].rotation, 0);
      AEC_SUB (sub_grids[i1].data, AECCImpSurfaceGrid_GridData);
  AEC_END_REPEAT (sub_grids)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceGrid)
  AEC_BASE (AECCImpSurface);
  SUBCLASS (AeccImpSurfaceGrid)
  FIELD_T (name, 0);
  FIELD_T (description, 0);
  FIELD_HANDLE (style, 5, 0);
  if (aecc_version >= 678)
    {
      FIELD_T (external_file, 0);
    }
  FIELD_BD (origin_x, 0);
  FIELD_BD (origin_y, 0);
  FIELD_BD (cell_x, 0);
  FIELD_BD (cell_y, 0);
  FIELD_BD (rotation, 0);
  if (aecc_version >= 678)
    {
      AEC_STR_FLAG (has_external_file, external_file);
      if (_obj->has_external_file)
        {
        }
      else
        {
          AEC_SUB (grid_data, AECCImpSurfaceGrid_Data);
        }
    }
  else
    {
      AEC_SUB (grid_data_r1, AECCImpSurfaceGrid_Data);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceSlopeLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSurfaceSlopeLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCTinTriangulator)
  if (aecc_version < 678)
    {
      FIELD_BL (unknown_r1_a, 0);
      FIELD_BL (unknown_r1_b, 0);
      FIELD_BL (num_points_r1_a, 0);
      AEC_REPEAT (_obj->num_points_r1_a, points_r1_a, Dwg_AECCTinTriangulator_points_r1_a, i1)
          FIELD_RL (points_r1_a[i1].flags, 0);
          FIELD_RL (points_r1_a[i1].unknown_4, 0);
          FIELD_RD (points_r1_a[i1].x, 0);
          FIELD_RD (points_r1_a[i1].y, 0);
          FIELD_RD (points_r1_a[i1].z, 0);
      AEC_END_REPEAT (points_r1_a)
      FIELD_BL (unknown_r1_c, 0);
      FIELD_BL (num_points_r1, 0);
      AEC_REPEAT (_obj->num_points_r1, points_r1, Dwg_AECCTinTriangulator_points_r1, i1)
          FIELD_RL (points_r1[i1].flags, 0);
          FIELD_RL (points_r1[i1].unknown_4, 0);
          FIELD_RD (points_r1[i1].x, 0);
          FIELD_RD (points_r1[i1].y, 0);
          FIELD_RD (points_r1[i1].z, 0);
      AEC_END_REPEAT (points_r1)
      FIELD_BL (unknown_r1_d, 0);
      FIELD_BL (num_points_r1_b, 0);
      AEC_REPEAT (_obj->num_points_r1_b, points_r1_b, Dwg_AECCTinTriangulator_points_r1_b, i1)
          FIELD_RL (points_r1_b[i1].flags, 0);
          FIELD_RL (points_r1_b[i1].unknown_4, 0);
          FIELD_RD (points_r1_b[i1].x, 0);
          FIELD_RD (points_r1_b[i1].y, 0);
          FIELD_RD (points_r1_b[i1].z, 0);
      AEC_END_REPEAT (points_r1_b)
      FIELD_BL (unknown_r1_e, 0);
      FIELD_BL (num_points_r1_c, 0);
      AEC_REPEAT (_obj->num_points_r1_c, points_r1_c, Dwg_AECCTinTriangulator_points_r1_c, i1)
          FIELD_RL (points_r1_c[i1].flags, 0);
          FIELD_RL (points_r1_c[i1].unknown_4, 0);
          FIELD_RD (points_r1_c[i1].x, 0);
          FIELD_RD (points_r1_c[i1].y, 0);
          FIELD_RD (points_r1_c[i1].z, 0);
      AEC_END_REPEAT (points_r1_c)
      FIELD_BL (num_triangles_r1, 0);
      AEC_REPEAT (_obj->num_triangles_r1, triangles_r1, Dwg_AECCTinTriangulator_triangles_r1, i1)
          AEC_REPEAT (8, triangles_r1[i1].values, Dwg_AECCTinTriangulator_values, i2)
              FIELD_RL (triangles_r1[i1].values[i2].value, 0);
          AEC_END_REPEAT (triangles_r1[i1].values)
      AEC_END_REPEAT (triangles_r1)
    }
  else
    {
      FIELD_TF (unknown_0, 5, 0);
      FIELD_BL (num_points, 0);
      AEC_REPEAT (4, unknown_30, Dwg_AECCTinTriangulator_unknown_30, i1)
          FIELD_BL (unknown_30[i1].value, 0);
      AEC_END_REPEAT (unknown_30)
      AEC_REPEAT (_obj->num_points, points, Dwg_AECCTinTriangulator_points, i1)
          FIELD_RL (points[i1].flags, 0);
          FIELD_RL (points[i1].unknown_4, 0);
          FIELD_RD (points[i1].x, 0);
          FIELD_RD (points[i1].y, 0);
          FIELD_RD (points[i1].z, 0);
      AEC_END_REPEAT (points)
      FIELD_BL (num_triangles, 0);
      AEC_REPEAT (_obj->num_triangles, triangles, Dwg_AECCTinTriangulator_triangles, i1)
          AEC_REPEAT (8, triangles[i1].values, Dwg_AECCTinTriangulator_values, i2)
              FIELD_RL (triangles[i1].values[i2].value, 0);
          AEC_END_REPEAT (triangles[i1].values)
      AEC_END_REPEAT (triangles)
      if (aecc_version > 678)
        {
          FIELD_BL (num_triangles_2, 0);
          AEC_REPEAT (_obj->num_triangles_2, triangles_2, Dwg_AECCTinTriangulator_triangles_2, i1)
              AEC_REPEAT (8, triangles_2[i1].values, Dwg_AECCTinTriangulator_values, i2)
                  FIELD_RL (triangles_2[i1].values[i2].value, 0);
              AEC_END_REPEAT (triangles_2[i1].values)
          AEC_END_REPEAT (triangles_2)
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceTin_Data)
  AEC_SUB (triangulator, AECCTinTriangulator);
  FIELD_BL (unknown_588, 0);
  if (_obj->unknown_588 == 1)
    {
      AEC_SUB (triangulator_2, AECCTinTriangulator);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSurfaceTin)
  AEC_BASE (AECCImpSurface);
  SUBCLASS (AeccImpSurfaceTin)
  FIELD_T (name, 0);
  FIELD_T (description, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_BL (unknown_4b0, 0);
  FIELD_B (is_convert_proximity_breaklines_to_standard, 0);
  if (!aecc_reference)
    {
      FIELD_BL (is_use_max_elevation_limit, 0);
      FIELD_BD (max_triangle_length, 0);
      FIELD_BD (min_elevation, 0);
      FIELD_BD (max_elevation, 0);
      if (aecc_version >= 678)
        {
          FIELD_T (external_file, 0);
          AEC_STR_FLAG (has_external_file, external_file);
          if (_obj->has_external_file)
            {
            }
          else
            {
              AEC_SUB (tin_data, AECCImpSurfaceTin_Data);
            }
        }
      else
        {
          AEC_SUB (tin_data_r1, AECCImpSurfaceTin_Data);
        }
      if (aecc_version > 678)
        {
          FIELD_BL (unknown_640, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSvFigure)
  AEC_BASE (AECCImpFeatureLine);
  SUBCLASS (AeccImpSvFigure)
  FIELD_TF (unknown_1b0, 16, 0);
  FIELD_BL (unknown_1c0, 0);
  FIELD_BL (unknown_1c4, 0);
  FIELD_B (is_lot_line, 0);
  FIELD_B (is_break_line, 0);
  FIELD_HANDLE (lot_line, 5, 0);
  FIELD_HANDLE (face, 5, 0);
  FIELD_B (unknown_1e0, 0);
  FIELD_T (unknown_1e8, 0);
  FIELD_BL (unknown_1f0, 0);
  FIELD_TF (unknown_1f4, 16, 0);
  FIELD_BL (num_unknown_208, 0);
  AEC_3BD_VECTOR (unknown_208, num_unknown_208, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSvFigureLabel)
  AEC_BASE (AECCImpFeatureLabel);
  SUBCLASS (AeccImpSvFigureLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSvFigureSegmentLabel)
  AEC_BASE (AECCImpGeneralLabel);
  SUBCLASS (AeccImpSvFigureSegmentLabel)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurveyPoint)
  SUBCLASS (AECCSurveyPoint)
  FIELD_BL (parent_setup_index, 0);
  FIELD_BL (number, 0);
  FIELD_BL (type, 0);
  FIELD_3BD (unknown_28, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSvNetworkSetup)
  SUBCLASS (AECCSvNetworkSetup)
  FIELD_BL (number, 0);
  if (aecc_version >= 756)
    {
      FIELD_BL (unknown_40, 0);
    }
  FIELD_BL (first_point_index, 0);
  FIELD_BL (second_point_index, 0);
  FIELD_BL (num_sideshot_point_indices, 0);
  FIELD_VECTOR (sideshot_point_indices, BL, num_sideshot_point_indices, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpSvNetwork)
  AEC_BASE (AECCImpEnt);
  SUBCLASS (AeccImpSvNetwork)
  FIELD_HANDLE (sv_network_style, 5, 0);
  if (aecc_version >= 582)
    {
      FIELD_TF (guid, 16, 0);
      FIELD_BL (unknown_140, 0);
      FIELD_BL (unknown_144, 0);
      FIELD_BL (unknown_148, 0);
      FIELD_BL (num_survey_points, 0);
      AEC_REPEAT (_obj->num_survey_points, survey_points, Dwg_AECCImpSvNetwork_survey_points, i1)
          AEC_SUB (survey_points[i1].point, AECCSurveyPoint);
          if (aecc_version >= 756)
            {
              FIELD_BL (survey_points[i1].index, 0);
            }
      AEC_END_REPEAT (survey_points)
      FIELD_BL (num_descriptions, 0);
      AEC_REPEAT (_obj->num_descriptions, descriptions, Dwg_AECCImpSvNetwork_descriptions, i1)
          FIELD_BL (descriptions[i1].key, 0);
          FIELD_BL (descriptions[i1].unknown_28, 0);
          FIELD_T (descriptions[i1].unknown_30, 0);
          FIELD_T (descriptions[i1].unknown_38, 0);
      AEC_END_REPEAT (descriptions)
      FIELD_BL (num_control_point_indices, 0);
      FIELD_VECTOR (control_point_indices, BL, num_control_point_indices, 0);
      FIELD_BL (num_unk_control_points, 0);
      FIELD_VECTOR (unk_control_points, BL, num_unk_control_points, 0);
      FIELD_BL (num_non_control_point_indices, 0);
      FIELD_VECTOR (non_control_point_indices, BL, num_non_control_point_indices, 0);
      FIELD_BL (num_sideshot_point_indices, 0);
      FIELD_VECTOR (sideshot_point_indices, BL, num_sideshot_point_indices, 0);
      FIELD_BL (num_setups, 0);
      AEC_REPEAT (_obj->num_setups, setups, Dwg_AECCImpSvNetwork_setups, i1)
          AEC_SUB (setups[i1].setup, AECCSvNetworkSetup);
      AEC_END_REPEAT (setups)
      FIELD_BL (num_unknown_270, 0);
      AEC_REPEAT (_obj->num_unknown_270, unknown_270, Dwg_AECCImpSvNetwork_unknown_270, i1)
          FIELD_BL (unknown_270[i1].unknown_0, 0);
          FIELD_BL (unknown_270[i1].unknown_4, 0);
          FIELD_BL (unknown_270[i1].unknown_8, 0);
          FIELD_BL (unknown_270[i1].unknown_c, 0);
          FIELD_3BD (unknown_270[i1].unknown_10, 0);
      AEC_END_REPEAT (unknown_270)
      FIELD_BL (num_directions, 0);
      AEC_REPEAT (_obj->num_directions, directions, Dwg_AECCImpSvNetwork_directions, i1)
          FIELD_BL (directions[i1].unknown_0, 0);
          if (aecc_version >= 756)
            {
              FIELD_BL (directions[i1].unknown_c, 0);
            }
          FIELD_BL (directions[i1].unknown_4, 0);
          FIELD_BL (directions[i1].unknown_8, 0);
      AEC_END_REPEAT (directions)
      FIELD_BL (num_unknown_240, 0);
      AEC_REPEAT (_obj->num_unknown_240, unknown_240, Dwg_AECCImpSvNetwork_unknown_240, i1)
          FIELD_BL (unknown_240[i1].unknown_0, 0);
          FIELD_BL (unknown_240[i1].unknown_4, 0);
          FIELD_BL (unknown_240[i1].unknown_8, 0);
      AEC_END_REPEAT (unknown_240)
      FIELD_BL (num_unknown_258, 0);
      AEC_REPEAT (_obj->num_unknown_258, unknown_258, Dwg_AECCImpSvNetwork_unknown_258, i1)
          FIELD_BL (unknown_258[i1].unknown_0, 0);
          FIELD_BL (unknown_258[i1].unknown_4, 0);
          FIELD_BL (unknown_258[i1].unknown_8, 0);
      AEC_END_REPEAT (unknown_258)
      if (aecc_version >= 678)
        {
          FIELD_BL (unknown_288, 0);
          FIELD_BL (unknown_28c, 0);
        }
    }
  else
    {
      FIELD_BL (num_old_setups, 0);
      AEC_REPEAT (_obj->num_old_setups, old_setups, Dwg_AECCImpSvNetwork_old_setups, i1)
          AEC_REPEAT (2, old_setups[i1].points, Dwg_AECCImpSvNetwork_points, i2)
              FIELD_BL (old_setups[i1].points[i2].unknown_0, 0);
              FIELD_3BD (old_setups[i1].points[i2].location, 0);
              FIELD_BL (old_setups[i1].points[i2].unknown_20, 0);
              FIELD_BL (old_setups[i1].points[i2].unknown_24, 0);
              FIELD_T (old_setups[i1].points[i2].unknown_28, 0);
              FIELD_BD (old_setups[i1].points[i2].unknown_30, 0);
              FIELD_T (old_setups[i1].points[i2].unknown_38, 0);
              FIELD_BL (old_setups[i1].points[i2].unknown_40, 0);
              FIELD_B (old_setups[i1].points[i2].unknown_44, 0);
              FIELD_B (old_setups[i1].points[i2].unknown_45, 0);
              FIELD_B (old_setups[i1].points[i2].unknown_46, 0);
              FIELD_BL (old_setups[i1].points[i2].unknown_48, 0);
          AEC_END_REPEAT (old_setups[i1].points)
          FIELD_BL (old_setups[i1].num_sideshot_points, 0);
          AEC_REPEAT (_obj->old_setups[i1].num_sideshot_points, old_setups[i1].sideshot_points, Dwg_AECCImpSvNetwork_sideshot_points, i2)
              FIELD_BL (old_setups[i1].sideshot_points[i2].unknown_0, 0);
              FIELD_3BD (old_setups[i1].sideshot_points[i2].location, 0);
              FIELD_BL (old_setups[i1].sideshot_points[i2].unknown_20, 0);
              FIELD_BL (old_setups[i1].sideshot_points[i2].unknown_24, 0);
              FIELD_T (old_setups[i1].sideshot_points[i2].unknown_28, 0);
              FIELD_BD (old_setups[i1].sideshot_points[i2].unknown_30, 0);
              FIELD_T (old_setups[i1].sideshot_points[i2].unknown_38, 0);
              FIELD_BL (old_setups[i1].sideshot_points[i2].unknown_40, 0);
              FIELD_B (old_setups[i1].sideshot_points[i2].unknown_44, 0);
              FIELD_B (old_setups[i1].sideshot_points[i2].unknown_45, 0);
              FIELD_B (old_setups[i1].sideshot_points[i2].unknown_46, 0);
              FIELD_BL (old_setups[i1].sideshot_points[i2].unknown_48, 0);
          AEC_END_REPEAT (old_setups[i1].sideshot_points)
      AEC_END_REPEAT (old_setups)
      FIELD_TF (guid_r1, 16, 0);
      FIELD_BL (unknown_140_r1, 0);
      FIELD_BL (unknown_144_r1, 0);
      FIELD_BL (unknown_148_r1, 0);
      FIELD_BL (num_old_lines, 0);
      AEC_REPEAT (_obj->num_old_lines, old_lines, Dwg_AECCImpSvNetwork_old_lines, i1)
          FIELD_3BD (old_lines[i1].start, 0);
          FIELD_3BD (old_lines[i1].end, 0);
      AEC_END_REPEAT (old_lines)
      FIELD_BL (unknown_14c, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVATangent2PtImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_2RD (start_point, 0);
  FIELD_2RD (end_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVATangentThrPtImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_2RD (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACircularCurveImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_BD (unknown_90, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAArcPointImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_2RD (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAArcRadiusImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_BD (unknown_58, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACircularCurve3ThroughPtImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_2RD (unknown_58, 0);
  FIELD_2RD (unknown_68, 0);
  FIELD_2RD (unknown_78, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveImp_Curve2009Data)
  if (aecc_version >= 678)
    {
      FIELD_B (unknown_0, 0);
      FIELD_T (unknown_8, 0);
      FIELD_BD (unknown_10, 0);
      FIELD_BD (unknown_18, 0);
      FIELD_BD (unknown_20, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreeBaseImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_BD (unknown_90, 0);
  if (aecc_version > 360)
    {
      if (aecc_version >= 482)
        {
          FIELD_BL (is_crest, 0);
        }
      FIELD_BD (unknown_58, 0);
      FIELD_BD (unknown_60, 0);
    }
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreePointImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_2RD (unknown_90, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve3PtImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_2RD (start_point, 0);
  FIELD_2RD (unknown_a0, 0);
  FIELD_2RD (end_point, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve2PtGradeImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_2RD (start_point, 0);
  FIELD_2RD (end_point, 0);
  FIELD_BL (unknown_b0, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve2PtParImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_2RD (start_point, 0);
  FIELD_2RD (end_point, 0);
  FIELD_BL (is_crest, 0);
  FIELD_BL (unknown_b4, 0);
  FIELD_BD (unknown_b8, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFromEntParamImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_2RD (unknown_90, 0);
  FIELD_BL (unknown_a0, 0);
  FIELD_BL (unknown_a4, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFromEntPointGradeImp)
  AEC_BASE (AECCVACurveImp);
  FIELD_2RD (unknown_90, 0);
  FIELD_BL (unknown_a0, 0);
  FIELD_BD (unknown_a8, 0);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
  AEC_SUB (unknown_68, AECCVACurveImp_Curve2009Data);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAAsymmetricParabolaImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_BD (unknown_58, 0);
  FIELD_BD (unknown_60, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAUnkEntityImp)
  AEC_BASE (AECCVAEntityImp);
  FIELD_2RD (start_point, 0);
  FIELD_2RD (end_point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignment_Entity)
  FIELD_BL (type, 0);
  FIELD_BL (sub_type, 0);
  if (_obj->type == 0x101 && (_obj->sub_type == 0x0))
    {
      AEC_SUB (tangent_2pt, AECCVATangent2PtImp);
    }
  if (_obj->type == 0x101 && (_obj->sub_type == 0x3 || _obj->sub_type == 0x4))
    {
      AEC_SUB (tangent_thr_pt, AECCVATangentThrPtImp);
    }
  if (_obj->type == 0x101 && (_obj->sub_type == 0x9))
    {
      AEC_SUB (tangent_free, AECCVAEntityImp);
    }
  if (_obj->type == 0x102 && (_obj->sub_type == 0x0))
    {
      AEC_SUB (circular_curve, AECCVACircularCurveImp);
    }
  if (_obj->type == 0x102 && (_obj->sub_type == 0x7))
    {
      AEC_SUB (arc_point, AECCVAArcPointImp);
    }
  if (_obj->type == 0x102 && (_obj->sub_type == 0x9))
    {
      AEC_SUB (arc_radius, AECCVAArcRadiusImp);
    }
  if (_obj->type == 0x102 && (_obj->sub_type == 0xb))
    {
      AEC_SUB (circular_curve_3_through_pt, AECCVACircularCurve3ThroughPtImp);
    }
  if (_obj->type == 0x102 && (_obj->sub_type == 0xf))
    {
      AEC_SUB (high_low_point_arc, AECCVAHighLowPointArcImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0x0))
    {
      AEC_SUB (curve_free_length, AECCVACurveFreeBaseImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0x2))
    {
      AEC_SUB (curve_free_k_value, AECCVACurveFreeBaseImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0x7))
    {
      AEC_SUB (curve_free_point, AECCVACurveFreePointImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0x9))
    {
      AEC_SUB (curve_free_radius, AECCVACurveFreeBaseImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0xb))
    {
      AEC_SUB (curve_3pt, AECCVACurve3PtImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0xc))
    {
      AEC_SUB (curve_2pt_grade, AECCVACurve2PtGradeImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0xd))
    {
      AEC_SUB (curve_2pt_par, AECCVACurve2PtParImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0xe))
    {
      AEC_SUB (high_low_point_parabola, AECCVAHighLowPointParabolaImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0x20 || _obj->sub_type == 0x21))
    {
      AEC_SUB (curve_from_ent_param, AECCVACurveFromEntParamImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0x22 || _obj->sub_type == 0x23))
    {
      AEC_SUB (curve_from_ent_point_grade, AECCVACurveFromEntPointGradeImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0xf0000034))
    {
      AEC_SUB (bf_fixed_parabola, AECCBFVAlignFixedParabolaImp);
    }
  if (_obj->type == 0x103 && (_obj->sub_type == 0xf0000036))
    {
      AEC_SUB (bf_float_parabola, AECCBFVAlignFloatParabolaImp);
    }
  if (_obj->type == 0x104 && (_obj->sub_type == 0xa))
    {
      AEC_SUB (asymmetric_parabola, AECCVAAsymmetricParabolaImp);
    }
  if (_obj->type == 0x105 && (_obj->sub_type == 0x0))
    {
      AEC_SUB (unk_entity, AECCVAUnkEntityImp);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignment_UnknownStruct4)
  FIELD_BL (type, 0);
  FIELD_BL (unknown_4, 0);
  FIELD_HANDLE (unknown_10, 4, 0);
  if (_obj->type == 1)
    {
      FIELD_BD (unknown_8, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignment)
  AEC_BASE (AECCImpFeature);
  SUBCLASS (AeccImpVAlignment)
  FIELD_HANDLE (v_alignment_style, 5, 0);
  if (!aecc_reference)
    {
      FIELD_BL (profile_type, 0);
      FIELD_T (v_alignment_name, 0);
      FIELD_HANDLE (base_alignment, 5, 0);
      FIELD_T (unknown_2f8, 0);
      FIELD_BD (start_offset, 0);
      FIELD_BD (end_offset, 0);
      FIELD_BD (unknown_310, 0);
      FIELD_BD (sample_offset, 0);
      FIELD_BD (unknown_320, 0);
      if (aecc_version >= 1214)
        {
          FIELD_BD (unknown_548, 0);
        }
      FIELD_B (unknown_328, 0);
      FIELD_HANDLE (base_surface, 4, 0);
      FIELD_BL (start_entity_id, 0);
      if (aecc_version >= 678)
        {
          FIELD_B (unknown_380, 0);
          FIELD_T (unknown_388, 0);
          FIELD_T (unknown_390, 0);
          FIELD_B (use_design_criteria_file, 0);
          FIELD_T (unknown_3a0, 0);
          FIELD_B (unknown_3a8, 0);
          FIELD_HANDLE (unknown_3b0, 5, 0);
        }
      FIELD_BL (num_entities, 0);
      AEC_REPEAT (_obj->num_entities, entities, Dwg_AECCImpVAlignment_entities, i1)
          AEC_SUB (entities[i1].entity, AECCImpVAlignment_Entity);
      AEC_END_REPEAT (entities)
      if ((_obj->profile_type & 0xfffffffd) == 0x200)
        {
          FIELD_BL (num_entities_1b0, 0);
          AEC_REPEAT (_obj->num_entities_1b0, entities_1b0, Dwg_AECCImpVAlignment_entities_1b0, i1)
              AEC_SUB (entities_1b0[i1].entity, AECCImpVAlignment_Entity);
          AEC_END_REPEAT (entities_1b0)
          FIELD_BL (num_entities_1f8, 0);
          AEC_REPEAT (_obj->num_entities_1f8, entities_1f8, Dwg_AECCImpVAlignment_entities_1f8, i1)
              AEC_SUB (entities_1f8[i1].entity, AECCImpVAlignment_Entity);
          AEC_END_REPEAT (entities_1f8)
          FIELD_BL (num_entities_240, 0);
          AEC_REPEAT (_obj->num_entities_240, entities_240, Dwg_AECCImpVAlignment_entities_240, i1)
              AEC_SUB (entities_240[i1].entity, AECCImpVAlignment_Entity);
          AEC_END_REPEAT (entities_240)
        }
      if (!aecc_superimposed)
        {
          FIELD_BL (num_unknown_338, 0);
          HANDLE_VECTOR (unknown_338, num_unknown_338, 4, 0);
        }
      else
        {
          FIELD_HANDLE (unknown_350, 5, 0);
          FIELD_BD (unknown_358, 0);
          FIELD_BD (unknown_360, 0);
          FIELD_BL (num_unknown_368, 0);
          AEC_REPEAT (_obj->num_unknown_368, unknown_368, Dwg_AECCImpVAlignment_unknown_368, i1)
              FIELD_BL (unknown_368[i1].num_values, 0);
              FIELD_VECTOR (unknown_368[i1].values, BD, unknown_368[i1].num_values, 0);
          AEC_END_REPEAT (unknown_368)
        }
    }
  else
    {
      FIELD_T (v_alignment_name_ref, 0);
      FIELD_HANDLE (base_alignment_ref, 5, 0);
    }
  if (aecc_version >= 751)
    {
      if (aecc_version < 843)
        {
          FIELD_BD (unknown_438, 0);
          FIELD_BD (unknown_440, 0);
          FIELD_BD (unknown_448, 0);
          FIELD_BL (unknown_450, 0);
          FIELD_BL (unknown_454, 0);
          FIELD_BL (unknown_458, 0);
          FIELD_2RD (unknown_460, 0);
          FIELD_2RD (unknown_470, 0);
        }
      else
        {
          FIELD_TF (unknown_430, 16, 0);
        }
      FIELD_HANDLE (unknown_480, 4, 0);
      if (aecc_version >= 1214)
        {
          FIELD_BL (unknown_550, 0);
          FIELD_BL (unknown_554, 0);
          FIELD_BD (unknown_558, 0);
        }
      FIELD_BD (unknown_490, 0);
      FIELD_B (unknown_498, 0);
      FIELD_B (unknown_499, 0);
      if (aecc_version >= 843)
        {
          FIELD_BL (unknown_4d8, 0);
        }
      FIELD_BL (unknown_4dc, 0);
      FIELD_BL (num_unknown_4e0, 0);
      AEC_REPEAT (_obj->num_unknown_4e0, unknown_4e0, Dwg_AECCImpVAlignment_unknown_4e0, i1)
          FIELD_BD (unknown_4e0[i1].unknown_0, 0);
          FIELD_BD (unknown_4e0[i1].unknown_8, 0);
          FIELD_BD (unknown_4e0[i1].unknown_10, 0);
          FIELD_BD (unknown_4e0[i1].unknown_18, 0);
          FIELD_BD (unknown_4e0[i1].unknown_20, 0);
          FIELD_BL (unknown_4e0[i1].unknown_28, 0);
          FIELD_BL (unknown_4e0[i1].unknown_2c, 0);
          FIELD_BL (unknown_4e0[i1].unknown_30, 0);
      AEC_END_REPEAT (unknown_4e0)
      FIELD_BL (unknown_540, 0);
      FIELD_BL (num_unknown_4f8, 0);
      AEC_REPEAT (_obj->num_unknown_4f8, unknown_4f8, Dwg_AECCImpVAlignment_unknown_4f8, i1)
          FIELD_BL (unknown_4f8[i1].unknown_0, 0);
          FIELD_BL (unknown_4f8[i1].unknown_4, 0);
          FIELD_BL (unknown_4f8[i1].num_unknown_8, 0);
          FIELD_VECTOR (unknown_4f8[i1].unknown_8, BL, unknown_4f8[i1].num_unknown_8, 0);
      AEC_END_REPEAT (unknown_4f8)
      if (aecc_version < 843)
        {
          FIELD_BL (num_unknown_528, 0);
          AEC_REPEAT (_obj->num_unknown_528, unknown_528, Dwg_AECCImpVAlignment_unknown_528, i1)
              FIELD_BD (unknown_528[i1].unknown_0, 0);
              FIELD_BD (unknown_528[i1].unknown_8, 0);
              FIELD_BD (unknown_528[i1].unknown_10, 0);
              FIELD_BL (unknown_528[i1].unknown_18, 0);
              FIELD_BL (unknown_528[i1].unknown_1c, 0);
              FIELD_BL (unknown_528[i1].unknown_20, 0);
              FIELD_2RD (unknown_528[i1].unknown_28, 0);
              FIELD_2RD (unknown_528[i1].unknown_38, 0);
          AEC_END_REPEAT (unknown_528)
        }
      else
        {
          FIELD_BL (num_unknown_510, 0);
          AEC_REPEAT (_obj->num_unknown_510, unknown_510, Dwg_AECCImpVAlignment_unknown_510, i1)
              FIELD_BD (unknown_510[i1].unknown_0, 0);
              FIELD_TF (unknown_510[i1].unknown_8, 16, 0);
          AEC_END_REPEAT (unknown_510)
        }
      if (aecc_version >= 1214)
        {
          FIELD_RCd (unknown_560, 0);
          FIELD_BL (num_unknown_578, 0);
          AEC_REPEAT (_obj->num_unknown_578, unknown_578, Dwg_AECCImpVAlignment_unknown_578, i1)
              FIELD_BD (unknown_578[i1].unknown_0, 0);
              FIELD_BD (unknown_578[i1].unknown_8, 0);
              FIELD_T (unknown_578[i1].unknown_10, 0);
          AEC_END_REPEAT (unknown_578)
        }
      FIELD_B (unknown_49a, 0);
      if (_obj->unknown_49a)
        {
          AEC_SUB (unknown_4a0, AECCImpVAlignment_UnknownStruct4);
        }
      FIELD_B (unknown_4b8, 0);
      if (_obj->unknown_4b8)
        {
          AEC_SUB (unknown_4c0, AECCImpVAlignment_UnknownStruct4);
        }
      FIELD_HANDLE (unknown_488, 4, 0);
      FIELD_BL (unknown_544, 0);
      if (aecc_version >= 1214)
        {
          FIELD_BD (unknown_568, 0);
          FIELD_BL (unknown_570, 0);
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpVAlignmentLabeling)
  if (aecc_version < 678)
    {
      FIELD_HANDLE (graph_profile_r1, 4, 0);
    }
  else
    {
      AEC_SUB (graph_profile, AECCXRefHeader);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentCrestCurveLabeling)
  AEC_BASE (AECCImpVAlignmentLabeling);
  SUBCLASS (AeccImpVAlignmentCrestCurveLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentHAGeomPointLabeling)
  AEC_BASE (AECCImpVAlignmentLabeling);
  SUBCLASS (AeccImpVAlignmentHAGeomPointLabeling)
  if (aecc_version >= 678)
    {
      FIELD_BL (num_unknown_2e0, 0);
      FIELD_VECTOR (unknown_2e0, BL, num_unknown_2e0, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentLineLabeling)
  AEC_BASE (AECCImpVAlignmentLabeling);
  SUBCLASS (AeccImpVAlignmentLineLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentStationLabeling)
  AEC_BASE (AECCImpVAlignmentLabeling);
  SUBCLASS (AeccImpVAlignmentStationLabeling)
  FIELD_BD (increment, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentMinorStationLabeling)
  AEC_BASE (AECCImpVAlignmentStationLabeling);
  SUBCLASS (AeccImpVAlignmentMinorStationLabeling)
  FIELD_HANDLE (major_labeling, 5, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentPVILabeling)
  AEC_BASE (AECCImpVAlignmentLabeling);
  SUBCLASS (AeccImpVAlignmentPVILabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVAlignmentSagCurveLabeling)
  AEC_BASE (AECCImpVAlignmentLabeling);
  SUBCLASS (AeccImpVAlignmentSagCurveLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpVerticalGeometryBandLabeling)
  AEC_BASE (AECCImpProfileBandLabeling);
  SUBCLASS (AeccImpVerticalGeometryBandLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpViewFrame)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpViewFrame)
  FIELD_HANDLE (view_frame_style, 5, 0);
  FIELD_HANDLE (unknown_1a8, 5, 0);
  FIELD_HANDLE (view_frame_group, 5, 0);
  FIELD_B (unknown_1b8, 0);
  FIELD_3BD (unknown_1c0, 0);
  FIELD_2RD (orientation, 0);
  FIELD_BD (start_station, 0);
  FIELD_BD (end_station, 0);
  FIELD_HANDLE (unknown_1f8, 4, 0);
  FIELD_HANDLE (unknown_200, 4, 0);
  FIELD_T (unknown_208, 0);
  FIELD_T (unknown_210, 0);
  FIELD_T (unknown_218, 0);
  FIELD_T (unknown_220, 0);
  FIELD_B (unknown_228, 0);
  FIELD_T (unknown_230, 0);
  FIELD_T (unknown_238, 0);
  FIELD_T (unknown_240, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpViewFrameGroup)
  AEC_BASE (AECCImpGeo);
  SUBCLASS (AeccImpViewFrameGroup)
  FIELD_BL (num_view_frames, 0);
  HANDLE_VECTOR (view_frames, num_view_frames, 4, 0);
  FIELD_BL (num_match_lines, 0);
  HANDLE_VECTOR (match_lines, num_match_lines, 4, 0);
  FIELD_BD (unknown_1d0, 0);
  FIELD_BD (unknown_1d8, 0);
  FIELD_HANDLE (alignment, 4, 0);
  FIELD_HANDLE (unknown_1e8, 5, 0);
  FIELD_HANDLE (unknown_1f0, 5, 0);
  FIELD_HANDLE (unknown_1f8, 5, 0);
  FIELD_T (unknown_200, 0);
  FIELD_HANDLE (unknown_208, 5, 0);
  FIELD_HANDLE (unknown_210, 5, 0);
  FIELD_T (unknown_218, 0);
  FIELD_BL (unknown_220, 0);
  FIELD_BL (unknown_224, 0);
  FIELD_T (unknown_228, 0);
  FIELD_T (unknown_230, 0);
  FIELD_BD (unknown_238, 0);
  FIELD_BD (template_scale, 0);
  FIELD_BD (unknown_248, 0);
  FIELD_BD (unknown_250, 0);
  FIELD_BD (unknown_258, 0);
  FIELD_BD (unknown_260, 0);
  FIELD_B (unknown_268, 0);
  FIELD_BL (unknown_26c, 0);
  FIELD_B (unknown_270, 0);
  FIELD_BD (unknown_278, 0);
  FIELD_HANDLE (unknown_280, 4, 0);
  FIELD_HANDLE (unknown_288, 4, 0);
  if (aecc_version < 751)
    {
      FIELD_T (unknown_290, 0);
    }
  FIELD_BL (unknown_298, 0);
  FIELD_BL (unknown_29c, 0);
  FIELD_BL (unknown_2a0, 0);
  FIELD_T (unknown_2a8, 0);
  FIELD_T (unknown_2b0, 0);
  FIELD_T (unknown_2b8, 0);
  FIELD_T (unknown_2c0, 0);
  FIELD_T (unknown_2c8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCImpViewFrameLabeling)
  AEC_BASE (AECCImpAutoFeatureLabeling);
  SUBCLASS (AeccImpViewFrameLabeling)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabelGroupsInLabelSetExtensionObject)
  AEC_BASE (AECCDbAlignStnLabelsDlgTemplate);
  SUBCLASS (LabelGroupsInLabelSetExtensionObject)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCLabelTraits)
  SUBCLASS (AECCLabelTraits)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCNetworkPartDataField)
  AEC_BASE (AECCImpObj);
  SUBCLASS (AeccNetworkPartDataField)
  AEC_SUB (data, AECCNetworkPartDataFieldData);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCNetworkPartRecord)
  AEC_BASE (AECCImpObj);
  SUBCLASS (AeccNetworkPartRecord)
  AEC_SUB (data_fields, AECImpArray);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCPVI)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSectionPressurePartBase)
  SUBCLASS (AECCSectionPressurePartBase)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSubassemblyEntTraits)
  SUBCLASS (AECCSubassemblyEntTraits)
  FIELD_BL (unknown_18, 0);
  FIELD_T (unknown_20, 0);
  FIELD_T (unknown_28, 0);
  FIELD_HANDLE (style, 5, 0);
  FIELD_HANDLE (label_style, 5, 0);
  if (aecc_version > 360)
    {
      FIELD_HANDLE (feature_line_style, 5, 0);
    }
  FIELD_BL (unknown_48, 0);
  if (aecc_version >= 582)
    {
      FIELD_HANDLE (area_fill_style, 5, 0);
      FIELD_HANDLE (render_material, 5, 0);
    }
  if (aecc_version > 678)
    {
      FIELD_BL (num_unknown_60, 0);
      AEC_T_VECTOR (unknown_60, num_unknown_60, 0);
    }
  if (aecc_version >= 1106)
    {
      FIELD_T (unknown_78, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCSurfaceOpExtrapolateObject)
  SUBCLASS (AeccSurfaceOpExtrapolateObject)
  AECC_VERSION (AECCSurfaceOpExtrapolateObject, 1);
  FIELD_BL (num_ops, 0);
  AEC_REPEAT (_obj->num_ops, ops, Dwg_AECCSurfaceOpExtrapolateObject_ops, i1)
      FIELD_BL (ops[i1].unknown_type, 0);
      AEC_SUB (ops[i1].definition, AECCSurfaceDefExtrapolate);
      FIELD_BL (ops[i1].unknown_8, 0);
  AEC_END_REPEAT (ops)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUColEquationLinear)
  FIELD_BL (num_unknown_28, 0);
  FIELD_VECTOR (unknown_28, BD, num_unknown_28, 0);
  FIELD_BL (num_unknown_40, 0);
  HANDLE_VECTOR (unknown_40, num_unknown_40, 4, 0);
  FIELD_BD (unknown_20, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUColEquationNonlinear)
  FIELD_BS (num_terms, 0);
  AEC_REPEAT (_obj->num_terms, terms, Dwg_AECCUColEquationNonlinear_terms, i1)
      FIELD_BS (terms[i1].type, 0);
      if (_obj->terms[i1].type == 1 || _obj->terms[i1].type == 2)
        {
          FIELD_HANDLE (terms[i1].object, 4, 0);
        }
  AEC_END_REPEAT (terms)
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColObject)
  AEC_BASE (AECDbGeo);
  SUBCLASS (AeccuDbColObject)
  AEC_VERSION (AECCUDbColObject, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColBlock)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColBlock)
  AEC_VERSION (AECCUDbColBlock, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColGeometry)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColGeometry)
  AEC_VERSION (AECCUDbColGeometry, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColCircArc2d)
  AEC_BASE (AECCUDbColGeometry);
  SUBCLASS (AeccuDbColCircArc2d)
  AEC_VERSION (AECCUDbColCircArc2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColWorkPlaneLimit)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColWorkPlaneLimit)
  AEC_VERSION (AECCUDbColWorkPlaneLimit, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConstraint)
  AEC_BASE (AECCUDbColWorkPlaneLimit);
  SUBCLASS (AeccuDbColConstraint)
  AEC_VERSION (AECCUDbColConstraint, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConCoincident)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConCoincident)
  AEC_VERSION (AECCUDbColConCoincident, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConConcentric)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConConcentric)
  AEC_VERSION (AECCUDbColConConcentric, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConEqualDistance)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConEqualDistance)
  AEC_VERSION (AECCUDbColConEqualDistance, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConEqualRadius)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConEqualRadius)
  AEC_VERSION (AECCUDbColConEqualRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConMidpoint)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConMidpoint)
  AEC_VERSION (AECCUDbColConMidpoint, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConNormal)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConNormal)
  AEC_VERSION (AECCUDbColConNormal, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConParallel)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConParallel)
  AEC_VERSION (AECCUDbColConParallel, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConPerpendicular)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConPerpendicular)
  AEC_VERSION (AECCUDbColConPerpendicular, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConSymmetric)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConSymmetric)
  AEC_VERSION (AECCUDbColConSymmetric, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConTangent)
  AEC_BASE (AECCUDbColConstraint);
  SUBCLASS (AeccuDbColConTangent)
  AEC_VERSION (AECCUDbColConTangent, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColConnector)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColConnector)
  AEC_VERSION (AECCUDbColConnector, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimension)
  AEC_BASE (AECCUDbColWorkPlaneLimit);
  SUBCLASS (AeccuDbColDimension)
  AEC_VERSION (AECCUDbColDimension, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimAngle)
  AEC_BASE (AECCUDbColDimension);
  SUBCLASS (AeccuDbColDimAngle)
  AEC_VERSION (AECCUDbColDimAngle, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimRadius)
  AEC_BASE (AECCUDbColDimension);
  SUBCLASS (AeccuDbColDimRadius)
  AEC_VERSION (AECCUDbColDimRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimDiameter)
  AEC_BASE (AECCUDbColDimRadius);
  SUBCLASS (AeccuDbColDimDiameter)
  AEC_VERSION (AECCUDbColDimDiameter, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimDistance)
  AEC_BASE (AECCUDbColDimension);
  SUBCLASS (AeccuDbColDimDistance)
  AEC_VERSION (AECCUDbColDimDistance, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModelLimit)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColModelLimit)
  AEC_VERSION (AECCUDbColModelLimit, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModelDimension)
  AEC_BASE (AECCUDbColModelLimit);
  SUBCLASS (AeccuDbColModelDimension)
  AEC_VERSION (AECCUDbColModelDimension, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimLength)
  AEC_BASE (AECCUDbColModelDimension);
  SUBCLASS (AeccuDbColDimLength)
  AEC_VERSION (AECCUDbColDimLength, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimMajorRadius)
  AEC_BASE (AECCUDbColDimRadius);
  SUBCLASS (AeccuDbColDimMajorRadius)
  AEC_VERSION (AECCUDbColDimMajorRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColDimMinorRadius)
  AEC_BASE (AECCUDbColDimRadius);
  SUBCLASS (AeccuDbColDimMinorRadius)
  AEC_VERSION (AECCUDbColDimMinorRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColEllipArc2d)
  AEC_BASE (AECCUDbColGeometry);
  SUBCLASS (AeccuDbColEllipArc2d)
  AEC_VERSION (AECCUDbColEllipArc2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColLayoutData)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColLayoutData)
  AEC_VERSION (AECCUDbColLayoutData, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColLine2d)
  AEC_BASE (AECCUDbColGeometry);
  SUBCLASS (AeccuDbColLine2d)
  AEC_VERSION (AECCUDbColLine2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModifier)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColModifier)
  AEC_VERSION (AECCUDbColModifier, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModAdd)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModAdd)
  AEC_VERSION (AECCUDbColModAdd, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModCutPlane)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModCutPlane)
  AEC_VERSION (AECCUDbColModCutPlane, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModExtrusion)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModExtrusion)
  AEC_VERSION (AECCUDbColModExtrusion, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModGroup)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModGroup)
  AEC_VERSION (AECCUDbColModGroup, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModPath)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModPath)
  AEC_VERSION (AECCUDbColModPath, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModSubtract)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModSubtract)
  AEC_VERSION (AECCUDbColModSubtract, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColModTransition)
  AEC_BASE (AECCUDbColModifier);
  SUBCLASS (AeccuDbColModTransition)
  AEC_VERSION (AECCUDbColModTransition, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColParameter)
  AEC_BASE (AECDbDictRecord);
  SUBCLASS (AeccuDbColParameter)
  AEC_VERSION (AECCUDbColParameter, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColPoint2d)
  AEC_BASE (AECCUDbColGeometry);
  SUBCLASS (AeccuDbColPoint2d)
  AEC_VERSION (AECCUDbColPoint2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColProfile)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColProfile)
  AEC_VERSION (AECCUDbColProfile, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColWorkPlane)
  AEC_BASE (AECCUDbColObject);
  SUBCLASS (AeccuDbColWorkPlane)
  AEC_VERSION (AECCUDbColWorkPlane, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbColWorkPlaneRef)
  AEC_BASE (AECCUDbColWorkPlane);
  SUBCLASS (AeccuDbColWorkPlaneRef)
  AEC_VERSION (AECCUDbColWorkPlaneRef, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColBlock)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColBlock)
  AEC_VERSION (AECCUDbDispRepColBlock, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColCircArc2d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColCircArc2d)
  AEC_VERSION (AECCUDbDispRepColCircArc2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConCoincident)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConCoincident)
  AEC_VERSION (AECCUDbDispRepColConCoincident, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConConcentric)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConConcentric)
  AEC_VERSION (AECCUDbDispRepColConConcentric, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConEqualDistance)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConEqualDistance)
  AEC_VERSION (AECCUDbDispRepColConEqualDistance, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConEqualRadius)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConEqualRadius)
  AEC_VERSION (AECCUDbDispRepColConEqualRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConMidpoint)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConMidpoint)
  AEC_VERSION (AECCUDbDispRepColConMidpoint, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConNormal)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConNormal)
  AEC_VERSION (AECCUDbDispRepColConNormal, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConParallel)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConParallel)
  AEC_VERSION (AECCUDbDispRepColConParallel, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConPerpendicular)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConPerpendicular)
  AEC_VERSION (AECCUDbDispRepColConPerpendicular, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConSymmetric)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConSymmetric)
  AEC_VERSION (AECCUDbDispRepColConSymmetric, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConTangent)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConTangent)
  AEC_VERSION (AECCUDbDispRepColConTangent, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColConnector)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColConnector)
  AEC_VERSION (AECCUDbDispRepColConnector, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimAngle)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColDimAngle)
  AEC_VERSION (AECCUDbDispRepColDimAngle, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimRadius)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColDimRadius)
  AEC_VERSION (AECCUDbDispRepColDimRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimDiameter)
  AEC_BASE (AECCUDbDispRepColDimRadius);
  SUBCLASS (AeccuDbDispRepColDimDiameter)
  AEC_VERSION (AECCUDbDispRepColDimDiameter, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimDistance)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColDimDistance)
  AEC_VERSION (AECCUDbDispRepColDimDistance, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimLength)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColDimLength)
  AEC_VERSION (AECCUDbDispRepColDimLength, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimMajorRadius)
  AEC_BASE (AECCUDbDispRepColDimRadius);
  SUBCLASS (AeccuDbDispRepColDimMajorRadius)
  AEC_VERSION (AECCUDbDispRepColDimMajorRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColDimMinorRadius)
  AEC_BASE (AECCUDbDispRepColDimRadius);
  SUBCLASS (AeccuDbDispRepColDimMinorRadius)
  AEC_VERSION (AECCUDbDispRepColDimMinorRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColEllipArc2d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColEllipArc2d)
  AEC_VERSION (AECCUDbDispRepColEllipArc2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColLayoutData)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColLayoutData)
  AEC_VERSION (AECCUDbDispRepColLayoutData, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColLine2d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColLine2d)
  AEC_VERSION (AECCUDbDispRepColLine2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModAdd)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModAdd)
  AEC_VERSION (AECCUDbDispRepColModAdd, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModCutPlane)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModCutPlane)
  AEC_VERSION (AECCUDbDispRepColModCutPlane, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModExtrusion)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModExtrusion)
  AEC_VERSION (AECCUDbDispRepColModExtrusion, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModGroup)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModGroup)
  AEC_VERSION (AECCUDbDispRepColModGroup, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModPath)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModPath)
  AEC_VERSION (AECCUDbDispRepColModPath, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModSubtract)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModSubtract)
  AEC_VERSION (AECCUDbDispRepColModSubtract, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModTransition)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModTransition)
  AEC_VERSION (AECCUDbDispRepColModTransition, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColModifier)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColModifier)
  AEC_VERSION (AECCUDbDispRepColModifier, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColPoint2d)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColPoint2d)
  AEC_VERSION (AECCUDbDispRepColPoint2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColProfile)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColProfile)
  AEC_VERSION (AECCUDbDispRepColProfile, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColWorkPlane)
  AEC_BASE (AECDbDispRep);
  SUBCLASS (AeccuDbDispRepColWorkPlane)
  AEC_VERSION (AECCUDbDispRepColWorkPlane, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbDispRepColWorkPlaneRef)
  AEC_BASE (AECCUDbDispRepColWorkPlane);
  SUBCLASS (AeccuDbDispRepColWorkPlaneRef)
  AEC_VERSION (AECCUDbDispRepColWorkPlaneRef, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUDbVarsAeccuCol)
  AEC_BASE (AECDbVars);
  SUBCLASS (AeccuDbVarsAeccuCol)
  AEC_VERSION (AECCUDbVarsAeccuCol, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  if (_obj->version >= 34)
    {
      FIELD_BL (num_items, 0);
      AEC_REPEAT (_obj->num_items, items, Dwg_AECCUDbVarsAeccuCol_items, i1)
          FIELD_HANDLE (items[i1].key, 4, 0);
          FIELD_BL (items[i1].num_objects, 0);
          HANDLE_VECTOR (items[i1].objects, items[i1].num_objects, 4, 0);
      AEC_END_REPEAT (items)
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColObject)
  AEC_BASE (AECImpGeo);
  SUBCLASS (AeccuImpColObject)
  AEC_VERSION (AECCUImpColObject, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BS (unknown_198, 0);
  FIELD_BS (unknown_19c, 0);
  FIELD_T (unknown_1a0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColBlock)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColBlock)
  AEC_VERSION (AECCUImpColBlock, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
  FIELD_BS (unknown_1c0, 0);
  FIELD_B (unknown_1c4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColGeometry)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColGeometry)
  AEC_VERSION (AECCUImpColGeometry, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BS (unknown_1a8, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_BS (unknown_1c0, 0);
  FIELD_B (unknown_1c2, 0);
  FIELD_B (unknown_1c3, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColCircArc2d)
  AEC_BASE (AECCUImpColGeometry);
  SUBCLASS (AeccuImpColCircArc2d)
  AEC_VERSION (AECCUImpColCircArc2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_B (is_circle, 0);
  FIELD_B (unknown_1e9, 0);
  if (_obj->is_circle == 0)
    {
      FIELD_2RD (start_point, 0);
      FIELD_2RD (arc_point, 0);
      FIELD_2RD (end_point, 0);
    }
  else
    {
      FIELD_BD (radius, 0);
      FIELD_2RD (center, 0);
    }
  FIELD_HANDLE (unknown_1d8, 4, 0);
  FIELD_HANDLE (unknown_1e0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColWorkPlaneLimit)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColWorkPlaneLimit)
  AEC_VERSION (AECCUImpColWorkPlaneLimit, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BS (unknown_1a8, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConstraint)
  AEC_BASE (AECCUImpColWorkPlaneLimit);
  SUBCLASS (AeccuImpColConstraint)
  AEC_VERSION (AECCUImpColConstraint, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConCoincident)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConCoincident)
  AEC_VERSION (AECCUImpColConCoincident, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConConcentric)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConConcentric)
  AEC_VERSION (AECCUImpColConConcentric, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConEqualDistance)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConEqualDistance)
  AEC_VERSION (AECCUImpColConEqualDistance, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
  FIELD_HANDLE (unknown_1c8, 4, 0);
  FIELD_HANDLE (unknown_1d0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConEqualRadius)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConEqualRadius)
  AEC_VERSION (AECCUImpColConEqualRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConMidpoint)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConMidpoint)
  AEC_VERSION (AECCUImpColConMidpoint, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
  FIELD_HANDLE (unknown_1c8, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConNormal)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConNormal)
  AEC_VERSION (AECCUImpColConNormal, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConParallel)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConParallel)
  AEC_VERSION (AECCUImpColConParallel, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConPerpendicular)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConPerpendicular)
  AEC_VERSION (AECCUImpColConPerpendicular, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConSymmetric)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConSymmetric)
  AEC_VERSION (AECCUImpColConSymmetric, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
  FIELD_HANDLE (unknown_1c8, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConTangent)
  AEC_BASE (AECCUImpColConstraint);
  SUBCLASS (AeccuImpColConTangent)
  AEC_VERSION (AECCUImpColConTangent, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
  FIELD_B (unknown_1c8, 0);
  FIELD_2RD (unknown_1d0, 0);
  FIELD_2RD (unknown_1e0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColConnector)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColConnector)
  AEC_VERSION (AECCUImpColConnector, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_BS (unknown_1b0, 0);
  FIELD_BS (unknown_1b4, 0);
  FIELD_BS (unknown_1b8, 0);
  FIELD_BS (unknown_1bc, 0);
  FIELD_BS (unknown_1c0, 0);
  FIELD_3BD (unknown_1c8, 0);
  FIELD_BL (num_unknown_1e0, 0);
  HANDLE_VECTOR (unknown_1e0, num_unknown_1e0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimension)
  AEC_BASE (AECCUImpColWorkPlaneLimit);
  SUBCLASS (AeccuImpColDimension)
  AEC_VERSION (AECCUImpColDimension, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BD (unknown_1b8, 0);
  FIELD_2RD (unknown_1c0, 0);
  FIELD_HANDLE (unknown_1d0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimAngle)
  AEC_BASE (AECCUImpColDimension);
  SUBCLASS (AeccuImpColDimAngle)
  AEC_VERSION (AECCUImpColDimAngle, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1d8, 4, 0);
  FIELD_HANDLE (unknown_1e0, 4, 0);
  FIELD_BS (unknown_1e8, 0);
  FIELD_BS (unknown_1ec, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimRadius)
  AEC_BASE (AECCUImpColDimension);
  SUBCLASS (AeccuImpColDimRadius)
  AEC_VERSION (AECCUImpColDimRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1d8, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimDiameter)
  AEC_BASE (AECCUImpColDimRadius);
  SUBCLASS (AeccuImpColDimDiameter)
  AEC_VERSION (AECCUImpColDimDiameter, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimDistance)
  AEC_BASE (AECCUImpColDimension);
  SUBCLASS (AeccuImpColDimDistance)
  AEC_VERSION (AECCUImpColDimDistance, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1d8, 4, 0);
  FIELD_HANDLE (unknown_1e0, 4, 0);
  FIELD_HANDLE (unknown_1e8, 4, 0);
  FIELD_BS (unknown_1f0, 0);
  FIELD_2RD (unknown_1f8, 0);
  FIELD_B (unknown_208, 0);
  FIELD_2RD (unknown_210, 0);
  FIELD_2RD (unknown_220, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModelLimit)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColModelLimit)
  AEC_VERSION (AECCUImpColModelLimit, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModelDimension)
  AEC_BASE (AECCUImpColModelLimit);
  SUBCLASS (AeccuImpColModelDimension)
  AEC_VERSION (AECCUImpColModelDimension, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BD (unknown_1a8, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimLength)
  AEC_BASE (AECCUImpColModelDimension);
  SUBCLASS (AeccuImpColDimLength)
  AEC_VERSION (AECCUImpColDimLength, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1b8, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimMajorRadius)
  AEC_BASE (AECCUImpColDimRadius);
  SUBCLASS (AeccuImpColDimMajorRadius)
  AEC_VERSION (AECCUImpColDimMajorRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColDimMinorRadius)
  AEC_BASE (AECCUImpColDimRadius);
  SUBCLASS (AeccuImpColDimMinorRadius)
  AEC_VERSION (AECCUImpColDimMinorRadius, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColEllipArc2d)
  AEC_BASE (AECCUImpColGeometry);
  SUBCLASS (AeccuImpColEllipArc2d)
  AEC_VERSION (AECCUImpColEllipArc2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_2RD (center, 0);
  FIELD_2RD (major_axis, 0);
  FIELD_2RD (minor_axis, 0);
  FIELD_BD (major_radius, 0);
  FIELD_BD (minor_radius, 0);
  FIELD_BD (start_angle, 0);
  FIELD_BD (end_angle, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColLayoutData)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColLayoutData)
  AEC_VERSION (AECCUImpColLayoutData, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1c0, 4, 0);
  FIELD_HANDLE (unknown_1c8, 4, 0);
  FIELD_HANDLE (unknown_1d0, 4, 0);
  FIELD_HANDLE (unknown_1d8, 4, 0);
  FIELD_HANDLE (unknown_1e0, 4, 0);
  FIELD_HANDLE (unknown_1e8, 4, 0);
  FIELD_BS (unknown_1f0, 0);
  FIELD_BS (unknown_1f4, 0);
  FIELD_BS (unknown_1f8, 0);
  FIELD_BS (unknown_1fc, 0);
  FIELD_BS (unknown_200, 0);
  FIELD_BS (unknown_204, 0);
  FIELD_BS (unknown_208, 0);
  FIELD_BS (unknown_20c, 0);
  FIELD_BS (unknown_210, 0);
  if (_obj->version >= 34)
    {
      FIELD_3BD (unknown_218, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColLine2d)
  AEC_BASE (AECCUImpColGeometry);
  SUBCLASS (AeccuImpColLine2d)
  AEC_VERSION (AECCUImpColLine2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_2RD (start_point, 0);
  FIELD_2RD (end_point, 0);
  FIELD_HANDLE (unknown_1d8, 4, 0);
  FIELD_HANDLE (unknown_1e0, 4, 0);
  FIELD_B (unknown_1e8, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModifier)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColModifier)
  AEC_VERSION (AECCUImpColModifier, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModAdd)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModAdd)
  AEC_VERSION (AECCUImpColModAdd, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BL (num_unknown_1a8, 0);
  HANDLE_VECTOR (unknown_1a8, num_unknown_1a8, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModCutPlane)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModCutPlane)
  AEC_VERSION (AECCUImpColModCutPlane, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_3BD (unknown_1a8, 0);
  FIELD_3BD (unknown_1c0, 0);
  FIELD_HANDLE (unknown_1d8, 4, 0);
  FIELD_BS (unknown_1e0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModExtrusion)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModExtrusion)
  AEC_VERSION (AECCUImpColModExtrusion, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_BD (unknown_1c0, 0);
  FIELD_BS (unknown_1d0, 0);
  FIELD_B (unknown_1d4, 0);
  if (_obj->version >= 34)
    {
      FIELD_B (unknown_1d5, 0);
      FIELD_BD (unknown_1c8, 0);
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModGroup)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModGroup)
  AEC_VERSION (AECCUImpColModGroup, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BL (num_unknown_1a8, 0);
  HANDLE_VECTOR (unknown_1a8, num_unknown_1a8, 4, 0);
  FIELD_BL (num_unused, 0);
  FIELD_VECTOR (unused, BS, num_unused, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModPath)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModPath)
  AEC_VERSION (AECCUImpColModPath, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BS (unknown_1c0, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
  FIELD_HANDLE (unknown_1b8, 4, 0);
  FIELD_HANDLE (unknown_1a8, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModSubtract)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModSubtract)
  AEC_VERSION (AECCUImpColModSubtract, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_BL (num_unknown_1b0, 0);
  HANDLE_VECTOR (unknown_1b0, num_unknown_1b0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColModTransition)
  AEC_BASE (AECCUImpColModifier);
  SUBCLASS (AeccuImpColModTransition)
  AEC_VERSION (AECCUImpColModTransition, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_HANDLE (unknown_1b0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColParameter)
  AEC_BASE (AECImpDictRecord);
  SUBCLASS (AeccuImpColParameter)
  AEC_VERSION (AECCUImpColParameter, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_48, 4, 0);
  FIELD_BD (unknown_50, 0);
  FIELD_B (unknown_70, 0);
  if (_obj->version < 34)
    {
      FIELD_B (unknown_71, 0);
    }
  FIELD_BS (unknown_74, 0);
  FIELD_BS (unknown_78, 0);
  FIELD_T (unknown_58, 0);
  FIELD_T (expression, 0);
  FIELD_T (unknown_68, 0);
  if (_obj->version < 34)
    {
      FIELD_B (has_unknown_88, 0);
      if (_obj->has_unknown_88 != 0)
        {
          AEC_SUB (unknown_88, AECCUColEquationLinear);
        }
      FIELD_B (has_unknown_80, 0);
      if (_obj->has_unknown_80 != 0)
        {
          FIELD_BS (equation_type, 0);
          if (_obj->equation_type == 0)
            {
              AEC_SUB (unknown_80, AECCUColEquationLinear);
            }
          else
            {
              AEC_SUB (unknown_80_nonlinear, AECCUColEquationNonlinear);
            }
        }
    }
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColPoint2d)
  AEC_BASE (AECCUImpColGeometry);
  SUBCLASS (AeccuImpColPoint2d)
  AEC_VERSION (AECCUImpColPoint2d, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_2RD (point, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColProfile)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColProfile)
  AEC_VERSION (AECCUImpColProfile, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1a8, 4, 0);
  FIELD_BL (num_unknown_1b0, 0);
  HANDLE_VECTOR (unknown_1b0, num_unknown_1b0, 4, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColWorkPlane)
  AEC_BASE (AECCUImpColObject);
  SUBCLASS (AeccuImpColWorkPlane)
  AEC_VERSION (AECCUImpColWorkPlane, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_BL (num_unknown_1a8, 0);
  AEC_3BD_VECTOR (unknown_1a8, num_unknown_1a8, 0);
  FIELD_BL (num_unknown_1c0, 0);
  HANDLE_VECTOR (unknown_1c0, num_unknown_1c0, 4, 0);
  FIELD_3BD (origin, 0);
  FIELD_3BD (u_axis, 0);
  FIELD_3BD (v_axis, 0);
  FIELD_B (unknown_1f0, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCUImpColWorkPlaneRef)
  AEC_BASE (AECCUImpColWorkPlane);
  SUBCLASS (AeccuImpColWorkPlaneRef)
  AEC_VERSION (AECCUImpColWorkPlaneRef, 1);
  if (_obj->version >= 20 && _obj->version <= 29)
    {
      FIELD_B (unknown_legacy, 0);
    }
  FIELD_HANDLE (unknown_1f8, 4, 0);
  FIELD_HANDLE (unknown_200, 4, 0);
  FIELD_HANDLE (unknown_208, 4, 0);
  FIELD_BD (unknown_210, 0);
  FIELD_B (unknown_218, 0);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAArcPoint)
  SUBCLASS (AECCVAArcPoint)
  AEC_SUB (imp, AECCVAArcPointImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAArcRadius)
  SUBCLASS (AECCVAArcRadius)
  AEC_SUB (imp, AECCVAArcRadiusImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAAsymmetricParabola)
  SUBCLASS (AECCVAAsymmetricParabola)
  AEC_SUB (imp, AECCVAAsymmetricParabolaImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVABaseCurve)
  SUBCLASS (AECCVABaseCurve)
  AEC_SUB (imp, AECCVAEntityImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACircularCurve)
  SUBCLASS (AECCVACircularCurve)
  AEC_SUB (imp, AECCVACircularCurveImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACircularCurve3ThroughPt)
  SUBCLASS (AECCVACircularCurve3ThroughPt)
  AEC_SUB (imp, AECCVACircularCurve3ThroughPtImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve)
  SUBCLASS (AECCVACurve)
  AEC_SUB (imp, AECCVACurveImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve2PtGrade)
  SUBCLASS (AECCVACurve2PtGrade)
  AEC_SUB (imp, AECCVACurve2PtGradeImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve2PtPar)
  SUBCLASS (AECCVACurve2PtPar)
  AEC_SUB (imp, AECCVACurve2PtParImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurve3Pt)
  SUBCLASS (AECCVACurve3Pt)
  AEC_SUB (imp, AECCVACurve3PtImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreeBase)
  SUBCLASS (AECCVACurveFreeBase)
  AEC_SUB (imp, AECCVACurveImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreeKValue)
  SUBCLASS (AECCVACurveFreeKValue)
  AEC_SUB (imp, AECCVACurveFreeBaseImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreeLength)
  SUBCLASS (AECCVACurveFreeLength)
  AEC_SUB (imp, AECCVACurveFreeBaseImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreePoint)
  SUBCLASS (AECCVACurveFreePoint)
  AEC_SUB (imp, AECCVACurveFreePointImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFreeRadius)
  SUBCLASS (AECCVACurveFreeRadius)
  AEC_SUB (imp, AECCVACurveFreeBaseImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFromEntParam)
  SUBCLASS (AECCVACurveFromEntParam)
  AEC_SUB (imp, AECCVACurveFromEntParamImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVACurveFromEntPointGrade)
  SUBCLASS (AECCVACurveFromEntPointGrade)
  AEC_SUB (imp, AECCVACurveFromEntPointGradeImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAEntity)
  SUBCLASS (AECCVAEntity)
  AEC_SUB (imp, AECCVAEntityImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVATangent)
  SUBCLASS (AECCVATangent)
  AEC_SUB (imp, AECCVAEntityImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVATangent2Pt)
  SUBCLASS (AECCVATangent2Pt)
  AEC_SUB (imp, AECCVATangent2PtImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVATangentFree)
  SUBCLASS (AECCVATangentFree)
  AEC_SUB (imp, AECCVAEntityImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVATangentThrPt)
  SUBCLASS (AECCVATangentThrPt)
  AEC_SUB (imp, AECCVATangentThrPtImp);
DWG_AEC_CLASS_END

DWG_AEC_CLASS (AECCVAUnkEntity)
  SUBCLASS (AECCVAUnkEntity)
  AEC_SUB (imp, AECCVAUnkEntityImp);
DWG_AEC_CLASS_END

// AeccuDbColBlock
DWG_ENTITY (AECCU_COL_BLOCK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColBlock);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConnector
DWG_ENTITY (AECCU_COL_CONNECTOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConnector);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConCoincident
DWG_ENTITY (AECCU_COL_CON_COINCIDENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConCoincident);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConConcentric
DWG_ENTITY (AECCU_COL_CON_CONCENTRIC)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConConcentric);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConEqualDistance
DWG_ENTITY (AECCU_COL_CON_EQUAL_DISTANCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConEqualDistance);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConEqualRadius
DWG_ENTITY (AECCU_COL_CON_EQUAL_RADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConEqualRadius);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConMidpoint
DWG_ENTITY (AECCU_COL_CON_MIDPOINT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConMidpoint);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConNormal
DWG_ENTITY (AECCU_COL_CON_NORMAL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConNormal);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConParallel
DWG_ENTITY (AECCU_COL_CON_PARALLEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConParallel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConPerpendicular
DWG_ENTITY (AECCU_COL_CON_PERPENDICULAR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConPerpendicular);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConSymmetric
DWG_ENTITY (AECCU_COL_CON_SYMMETRIC)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConSymmetric);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColConTangent
DWG_ENTITY (AECCU_COL_CON_TANGENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColConTangent);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimAngle
DWG_ENTITY (AECCU_COL_DIM_ANGLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimAngle);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimDiameter
DWG_ENTITY (AECCU_COL_DIM_DIAMETER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimDiameter);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimDistance
DWG_ENTITY (AECCU_COL_DIM_DISTANCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimDistance);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimLength
DWG_ENTITY (AECCU_COL_DIM_LENGTH)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimLength);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimMajorRadius
DWG_ENTITY (AECCU_COL_DIM_MAJOR_RADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimMajorRadius);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimMinorRadius
DWG_ENTITY (AECCU_COL_DIM_MINOR_RADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimMinorRadius);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColDimRadius
DWG_ENTITY (AECCU_COL_DIM_RADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColDimRadius);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColCircArc2d
DWG_ENTITY (AECCU_COL_GEOMETRY_CIRCARC2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColCircArc2d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColEllipArc2d
DWG_ENTITY (AECCU_COL_GEOMETRY_ELLIPARC2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColEllipArc2d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColLine2d
DWG_ENTITY (AECCU_COL_GEOMETRY_LINE2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColLine2d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColPoint2d
DWG_ENTITY (AECCU_COL_GEOMETRY_POINT2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColPoint2d);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColLayoutData
DWG_ENTITY (AECCU_COL_LAYOUTDATA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColLayoutData);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModAdd
DWG_ENTITY (AECCU_COL_MODIFIER_ADD)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModAdd);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModCutPlane
DWG_ENTITY (AECCU_COL_MODIFIER_CUTPLANE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModCutPlane);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModExtrusion
DWG_ENTITY (AECCU_COL_MODIFIER_EXTRUSION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModExtrusion);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModGroup
DWG_ENTITY (AECCU_COL_MODIFIER_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModPath
DWG_ENTITY (AECCU_COL_MODIFIER_PATH)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModPath);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModSubtract
DWG_ENTITY (AECCU_COL_MODIFIER_SUBTRACT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModSubtract);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColModTransition
DWG_ENTITY (AECCU_COL_MODIFIER_TRANSITION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColModTransition);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColProfile
DWG_ENTITY (AECCU_COL_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColProfile);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColParameter
DWG_OBJECT (AECCU_COL_PROFILE_REL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColParameter);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbColWorkPlane
DWG_ENTITY (AECCU_COL_WORKPLANE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColWorkPlane);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccuDbColWorkPlaneRef
DWG_ENTITY (AECCU_COL_WORKPLANE_REF)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbColWorkPlaneRef);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignment
DWG_ENTITY (AECC_ALIGNMENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignment);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentCantLabeling
DWG_ENTITY (AECC_ALIGNMENT_CANT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentCantLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentCurveLabel
DWG_ENTITY (AECC_ALIGNMENT_CURVE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentCurveLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentDesignSpeedLabeling
DWG_ENTITY (AECC_ALIGNMENT_DESIGNSPEED_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentDesignSpeedLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentDesignCheckSet
DWG_OBJECT (AECC_ALIGNMENT_DESIGN_CHECK_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentDesignCheckSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAlignmentGeomPointLabeling
DWG_ENTITY (AECC_ALIGNMENT_GEOMPOINT_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentGeomPointLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentIndexedPILabel
DWG_ENTITY (AECC_ALIGNMENT_INDEXED_PI_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentIndexedPILabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentLabeling
DWG_ENTITY (AECC_ALIGNMENT_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignStnLabelsDlgTemplate
DWG_OBJECT (AECC_ALIGNMENT_LABEL_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignStnLabelsDlgTemplate);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// LabelGroupsInLabelSetExtensionObject
DWG_OBJECT (AECC_ALIGNMENT_LABEL_SET_EXT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCLabelGroupsInLabelSetExtensionObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAlignmentMinorStationLabeling
DWG_ENTITY (AECC_ALIGNMENT_MINOR_STATION_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentMinorStationLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentParcelNode
DWG_OBJECT (AECC_ALIGNMENT_PARCEL_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentParcelNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAlignmentPILabel
DWG_ENTITY (AECC_ALIGNMENT_PI_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentPILabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentPILabeling
DWG_ENTITY (AECC_ALIGNMENT_PI_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentPILabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentSpiralLabel
DWG_ENTITY (AECC_ALIGNMENT_SPIRAL_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentSpiralLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentStaEquLabeling
DWG_ENTITY (AECC_ALIGNMENT_STAEQU_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentStaEquLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentStationLabeling
DWG_ENTITY (AECC_ALIGNMENT_STATION_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentStationLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentStyle
DWG_OBJECT (AECC_ALIGNMENT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAlignmentSuperelevationLabeling
DWG_ENTITY (AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentSuperelevationLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentTable
DWG_ENTITY (AECC_ALIGNMENT_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentTangentLabel
DWG_ENTITY (AECC_ALIGNMENT_TANGENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentTangentLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAlignmentVAGeomPointLabeling
DWG_ENTITY (AECC_ALIGNMENT_VAGEOMPOINT_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAlignmentVAGeomPointLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAnnotation
DWG_OBJECT (AECC_ANNOTATION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAnnotation);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAppurtenance
DWG_ENTITY (AECC_APPURTENANCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAppurtenance);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAppurtenanceLabel
DWG_ENTITY (AECC_APPURTENANCE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAppurtenanceLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAppurtenanceProfileLabel
DWG_ENTITY (AECC_APPURTENANCE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAppurtenanceProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAppurtenanceStyle
DWG_OBJECT (AECC_APPURTENANCE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAppurtenanceStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAssembly
DWG_ENTITY (AECC_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAssembly);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAssemblyStyle
DWG_OBJECT (AECC_ASSEMBLY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAssemblyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbAutoCorridorFeatureLine
DWG_ENTITY (AECC_AUTO_CORRIDOR_FEATURE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAutoCorridorFeatureLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAutoFeatureLabeling
DWG_ENTITY (AECC_AUTO_FEATURE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAutoFeatureLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbAutoFeatureLine
DWG_ENTITY (AECC_AUTO_FEATURE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbAutoFeatureLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleBands
DWG_OBJECT (AECC_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphBandStyleSet
DWG_OBJECT (AECC_BAND_STYLE_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphBandStyleSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbBuildingElementCol
DWG_OBJECT (AECC_BUILDINGELEMENTCOL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbBuildingElementCol);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbBuildingSite
DWG_ENTITY (AECC_BUILDINGSITE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbBuildingSite);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbBuildingSiteStyle
DWG_OBJECT (AECC_BUILDING_SITE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbBuildingSiteStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCantBandLabeling
DWG_ENTITY (AECC_CANT_BAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCantBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCantDiagram
DWG_ENTITY (AECC_CANT_DIAGRAM_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCantDiagram);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleCant
DWG_OBJECT (AECC_CANT_DIAGRAM_VIEW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleCant);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCatchmentArea
DWG_ENTITY (AECC_CATCHMENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCatchmentArea);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCatchmentAreaLabel
DWG_ENTITY (AECC_CATCHMENTAREA_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCatchmentAreaLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCatchmentAreaStyle
DWG_OBJECT (AECC_CATCHMENT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCatchmentAreaStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNetworkState
DWG_ENTITY (AECC_CIVILBASESTATE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkState);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCivilViewportConfig
DWG_OBJECT (AECC_CIVIL_VIEWPORT_CONFIG)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCivilViewportConfig);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbClassFolderNode
DWG_OBJECT (AECC_CLASS_FOLDER_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbClassFolderNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbClassNode
DWG_OBJECT (AECC_CLASS_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbClassNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCogoBandLabeling
DWG_ENTITY (AECC_COGO_BAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCogoBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCogoPoint
DWG_ENTITY (AECC_COGO_POINT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCogoPoint);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCorridor
DWG_ENTITY (AECC_CORRIDOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCorridor);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCorridorStyle
DWG_OBJECT (AECC_CORRIDOR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCorridorStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCrossingPressurePipeProfileLabel
DWG_ENTITY (AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCrossingPressurePipeProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCrossingPipeProfileLabel
DWG_ENTITY (AECC_CROSSING__PIPE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCrossingPipeProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCSVGrid
DWG_ENTITY (AECC_CSVGRID)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCSVGrid);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCSVViewportConfig
DWG_OBJECT (AECC_CSV_VIEWPORT_CONFIG)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCSVViewportConfig);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCurveScheduleTable
DWG_ENTITY (AECC_CURVE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCurveScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbMarkerStyleBlockMap
DWG_OBJECT (AECC_DBMARKER_STYLE_BLOCK_MAP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMarkerStyleBlockMap);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCFDBData
DWG_OBJECT (AECC_DB_CFDBDATA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCFDBData);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCFDBBoundedVolume
DWG_OBJECT (AECC_DB_CFDB_BOUNDED_VOL_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCFDBBoundedVolume);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCFDBVolumeSet
DWG_OBJECT (AECC_DB_CFDB_VOLUME_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCFDBVolumeSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCFDBVolumeSurface
DWG_OBJECT (AECC_DB_CFDB_VOLUME_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCFDBVolumeSurface);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignFixedArcHLPtInfos
DWG_OBJECT (AECC_DB_FIXED_ARC_HLPT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFixedArcHLPtInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignFixedParabolaHLPtInfos
DWG_OBJECT (AECC_DB_FIXED_PARABOLA_HLPT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFixedParabolaHLPtInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignFixedParabolaHLPtPatsPeakInfos
DWG_OBJECT (AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFixedParabolaHLPtPatsPeakInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignFloatTangentGradeLenInfos
DWG_OBJECT (AECC_DB_FLOAT_TANGENT_GRADELEN)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFloatTangentGradeLenInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDictRecord
DWG_OBJECT (AECC_DICT_RECORD)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDictRecord);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRep
DWG_OBJECT (AECC_DISP_REP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRep);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignment
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignment);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentCantLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentCantLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentCSV
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentCurveLabel
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_CURVE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentCurveLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentDesignSpeedLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentDesignSpeedLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentGeomPointLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentGeomPointLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentIndexedPILabel
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentIndexedPILabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentMinorStationLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentMinorStationLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentPILabel
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_PI_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentPILabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentPILabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_PI_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentPILabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentSpiralLabel
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentSpiralLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentStaEquLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentStaEquLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentStationLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentStationLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewStaOffsetLabel
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewStaOffsetLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentSuperelevationLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentSuperelevationLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentTable
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentTangentLabel
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentTangentLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAlignmentVAGeomPointLabeling
DWG_OBJECT (AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAlignmentVAGeomPointLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAppurtenance
DWG_OBJECT (AECC_DISP_REP_APPURTENANCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAppurtenance);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAppurtenanceCSV
DWG_OBJECT (AECC_DISP_REP_APPURTENANCE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAppurtenanceCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAppurtenanceLabel
DWG_OBJECT (AECC_DISP_REP_APPURTENANCE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAppurtenanceLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAppurtenanceProfileLabel
DWG_OBJECT (AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAppurtenanceProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewAssembly
DWG_OBJECT (AECC_DISP_REP_ASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewAssembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoCorridorFeatureLine
DWG_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoCorridorFeatureLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoCorridorFeatureLineProfile
DWG_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoCorridorFeatureLineProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoCorridorFeatureLineSection
DWG_OBJECT (AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoCorridorFeatureLineSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoFeatureLine
DWG_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoFeatureLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoFeatureLineCSV
DWG_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoFeatureLineCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoFeatureLineProfile
DWG_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoFeatureLineProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepAutoFeatureLineSection
DWG_OBJECT (AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepAutoFeatureLineSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepBuildingSite
DWG_OBJECT (AECC_DISP_REP_BUILDINGSITE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepBuildingSite);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepBSUtilConnector
DWG_OBJECT (AECC_DISP_REP_BUILDINGUTIL_CONNECTOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepBSUtilConnector);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepCantDiagram
DWG_OBJECT (AECC_DISP_REP_CANT_DIAGRAM_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepCantDiagram);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepCatchmentArea
DWG_OBJECT (AECC_DISP_REP_CATCHMENT_AREA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepCatchmentArea);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewCatchmentAreaLabel
DWG_OBJECT (AECC_DISP_REP_CATCHMENT_AREA_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewCatchmentAreaLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewCorridor
DWG_OBJECT (AECC_DISP_REP_CORRIDOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewCorridor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewCrossingPipeProfileLabel
DWG_OBJECT (AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewCrossingPipeProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewCrossingPressurePipeProfileLabel
DWG_OBJECT (AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewCrossingPressurePipeProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepCSVStationSlider
DWG_OBJECT (AECC_DISP_REP_CSVSTATIONSLIDER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepCSVStationSlider);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewCurveScheduleTable
DWG_OBJECT (AECC_DISP_REP_CURVE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewCurveScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFace
DWG_OBJECT (AECC_DISP_REP_FACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFace);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFeature
DWG_OBJECT (AECC_DISP_REP_FEATURE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFeature);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFeatureLabel
DWG_OBJECT (AECC_DISP_REP_FEATURE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFeatureLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepFeatureLine
DWG_OBJECT (AECC_DISP_REP_FEATURE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepFeatureLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepFeatureLineCSV
DWG_OBJECT (AECC_DISP_REP_FEATURE_LINE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepFeatureLineCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepFeatureLineProfile
DWG_OBJECT (AECC_DISP_REP_FEATURE_LINE_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepFeatureLineProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepFeatureLineSection
DWG_OBJECT (AECC_DISP_REP_FEATURE_LINE_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepFeatureLineSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepFitting
DWG_OBJECT (AECC_DISP_REP_FITTING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepFitting);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepFittingCSV
DWG_OBJECT (AECC_DISP_REP_FITTING_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepFittingCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFittingLabel
DWG_OBJECT (AECC_DISP_REP_FITTING_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFittingLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFittingProfileLabel
DWG_OBJECT (AECC_DISP_REP_FITTING_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFittingProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFlowSegmentLabel
DWG_OBJECT (AECC_DISP_REP_FLOW_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFlowSegmentLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewGeneralLabel
DWG_OBJECT (AECC_DISP_REP_GENERAL_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewGeneralLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGrading
DWG_OBJECT (AECC_DISP_REP_GRADING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGrading);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGraph
DWG_OBJECT (AECC_DISP_REP_GRAPH)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGraph);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGraphProfileNetworkPart
DWG_OBJECT (AECC_DISP_REP_GRAPHPROFILE_NETWORKPART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGraphProfileNetworkPart);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGraphProfilePressurePart
DWG_OBJECT (AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGraphProfilePressurePart);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSurfaceGrid
DWG_OBJECT (AECC_DISP_REP_GRID_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSurfaceGrid);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSurfaceGridCSV
DWG_OBJECT (AECC_DISP_REP_GRID_SURFACE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSurfaceGridCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewHorizontalGeometryBandLabeling
DWG_OBJECT (AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewHorizontalGeometryBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepHydroRegion
DWG_OBJECT (AECC_DISP_REP_HYDRO_REGION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepHydroRegion);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepInterferenceCheck
DWG_OBJECT (AECC_DISP_REP_INTERFERENCE_CHECK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepInterferenceCheck);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepInterference
DWG_OBJECT (AECC_DISP_REP_INTERFERENCE_PART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepInterference);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepInterferenceCSV
DWG_OBJECT (AECC_DISP_REP_INTERFERENCE_PART_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepInterferenceCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepIntersection
DWG_OBJECT (AECC_DISP_REP_INTERSECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepIntersection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewIntersectionLocationLabel
DWG_OBJECT (AECC_DISP_REP_INTERSECTION_LOCATION_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewIntersectionLocationLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewLabeling
DWG_OBJECT (AECC_DISP_REP_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewLegendScheduleTable
DWG_OBJECT (AECC_DISP_REP_LEGEND_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewLegendScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewLineBetweenPointsLabel
DWG_OBJECT (AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewLineBetweenPointsLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewLotLineScheduleTable
DWG_OBJECT (AECC_DISP_REP_LINE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewLotLineScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewLotLineCSV
DWG_OBJECT (AECC_DISP_REP_LOTLINE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewLotLineCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepMassHaulLine
DWG_OBJECT (AECC_DISP_REP_MASSHAULLINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepMassHaulLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGraphMassHaulView
DWG_OBJECT (AECC_DISP_REP_MASS_HAUL_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGraphMassHaulView);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewMatchLineLabeling
DWG_OBJECT (AECC_DISP_REP_MATCHLINE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewMatchLineLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepMatchLine
DWG_OBJECT (AECC_DISP_REP_MATCH_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepMatchLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepMaterialSection
DWG_OBJECT (AECC_DISP_REP_MATERIAL_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepMaterialSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepNetwork
DWG_OBJECT (AECC_DISP_REP_NETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepNetwork);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewNoteLabel
DWG_OBJECT (AECC_DISP_REP_NOTE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewNoteLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewOffsetElevLabel
DWG_OBJECT (AECC_DISP_REP_OFFSET_ELEV_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewOffsetElevLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewParcelBoundary
DWG_OBJECT (AECC_DISP_REP_PARCEL_BOUNDARY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewParcelBoundary);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewParcelFaceLabel
DWG_OBJECT (AECC_DISP_REP_PARCEL_FACE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewParcelFaceLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewLotLine
DWG_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewLotLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewParcelSegmentLabel
DWG_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewParcelSegmentLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewParcelSegmentTable
DWG_OBJECT (AECC_DISP_REP_PARCEL_SEGMENT_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewParcelSegmentTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFaceScheduleTable
DWG_OBJECT (AECC_DISP_REP_PARCEL_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFaceScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepPipe
DWG_OBJECT (AECC_DISP_REP_PIPE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepPipe);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPipeNetworkBandLabeling
DWG_OBJECT (AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPipeNetworkBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepPipeCSV
DWG_OBJECT (AECC_DISP_REP_PIPE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepPipeCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPipeLabel
DWG_OBJECT (AECC_DISP_REP_PIPE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPipeLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPipeProfileLabel
DWG_OBJECT (AECC_DISP_REP_PIPE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPipeProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPipeSectionLabel
DWG_OBJECT (AECC_DISP_REP_PIPE_SECTION_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPipeSectionLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPipeAndStructureTable
DWG_OBJECT (AECC_DISP_REP_PIPE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPipeAndStructureTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPointEnt
DWG_OBJECT (AECC_DISP_REP_POINT_ENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPointEnt);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPointGroup
DWG_OBJECT (AECC_DISP_REP_POINT_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPointGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPointScheduleTable
DWG_OBJECT (AECC_DISP_REP_POINT_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPointScheduleTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepPressurePipeNetwork
DWG_OBJECT (AECC_DISP_REP_PRESSUREPIPENETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepPressurePipeNetwork);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepPressurePartCSV
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PART_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepPressurePartCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPressurePartTable
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PART_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPressurePartTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepPressurePipe
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PIPE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepPressurePipe);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepPressurePipeCSV
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepPressurePipeCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPressurePipeLabel
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPressurePipeLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPressurePipeProfileLabel
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPressurePipeProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPressurePipeSectionLabel
DWG_OBJECT (AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPressurePipeSectionLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepVAlignment
DWG_OBJECT (AECC_DISP_REP_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepVAlignment);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewProfileDataBandLabeling
DWG_OBJECT (AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewProfileDataBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepProfileCrossing
DWG_OBJECT (AECC_DISP_REP_PROFILE_CROSSING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepProfileCrossing);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewProfileCrossingLabeling
DWG_OBJECT (AECC_DISP_REP_PROFILE_CROSSING_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewProfileCrossingLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepProfileProjection
DWG_OBJECT (AECC_DISP_REP_PROFILE_PROJECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepProfileProjection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewProfileProjectionLabeling
DWG_OBJECT (AECC_DISP_REP_PROFILE_PROJECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewProfileProjectionLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGraphProfile
DWG_OBJECT (AECC_DISP_REP_PROFILE_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGraphProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewProfileViewDepthLabel
DWG_OBJECT (AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewProfileViewDepthLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepQuantityTakeoffAggregateTable
DWG_OBJECT (AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepQuantityTakeoffAggregateTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewRehabNoteLabel
DWG_OBJECT (AECC_DISP_REP_REHAB_NOTE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewRehabNoteLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepRehabWarningMarker
DWG_OBJECT (AECC_DISP_REP_REHAB_WARNING_MARKER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepRehabWarningMarker);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewRightofWay
DWG_OBJECT (AECC_DISP_REP_RIGHT_OF_WAY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewRightofWay);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSampleLineLabeling
DWG_OBJECT (AECC_DISP_REP_SAMPLELINE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSampleLineLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSampleLine
DWG_OBJECT (AECC_DISP_REP_SAMPLE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSampleLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSampleLineGroup
DWG_OBJECT (AECC_DISP_REP_SAMPLE_LINE_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSampleLineGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSection
DWG_OBJECT (AECC_DISP_REP_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionalDataBandLabeling
DWG_OBJECT (AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionalDataBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionDataBandLabeling
DWG_OBJECT (AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionDataBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionSegmentBandLabeling
DWG_OBJECT (AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionSegmentBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSectionCorridor
DWG_OBJECT (AECC_DISP_REP_SECTION_CORRIDOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSectionCorridor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionCorridorPointLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionCorridorPointLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionCrossingLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_CROSSING_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionCrossingLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionGradeBreakLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionGradeBreakLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionMinorOffsetLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionMinorOffsetLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionOffsetLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionOffsetLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSectionPipeNetwork
DWG_OBJECT (AECC_DISP_REP_SECTION_PIPENETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSectionPipeNetwork);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSectionPressurePipeNetwork
DWG_OBJECT (AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSectionPressurePipeNetwork);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSectionProjection
DWG_OBJECT (AECC_DISP_REP_SECTION_PROJECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSectionProjection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionProjectionLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_PROJECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionProjectionLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionSegmentLabeling
DWG_OBJECT (AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionSegmentLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepGraphCrossSection
DWG_OBJECT (AECC_DISP_REP_SECTION_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepGraphCrossSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSectionViewDepthLabel
DWG_OBJECT (AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSectionViewDepthLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSectionViewQuantityTakeoffTable
DWG_OBJECT (AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSectionViewQuantityTakeoffTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSheet
DWG_OBJECT (AECC_DISP_REP_SHEET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSheet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSpanningPipeLabel
DWG_OBJECT (AECC_DISP_REP_SPANNING_PIPE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSpanningPipeLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSpanningPipeProfileLabel
DWG_OBJECT (AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSpanningPipeProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewStaElevLabel
DWG_OBJECT (AECC_DISP_REP_STATION_ELEV_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewStaElevLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepStructure
DWG_OBJECT (AECC_DISP_REP_STRUCTURE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepStructure);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepStructureCSV
DWG_OBJECT (AECC_DISP_REP_STRUCTURE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepStructureCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewStructureLabel
DWG_OBJECT (AECC_DISP_REP_STRUCTURE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewStructureLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewStructureProfileLabel
DWG_OBJECT (AECC_DISP_REP_STRUCTURE_PROFILE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewStructureProfileLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewStructureSectionLabel
DWG_OBJECT (AECC_DISP_REP_STRUCTURE_SECTION_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewStructureSectionLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSubassembly
DWG_OBJECT (AECC_DISP_REP_SUBASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSubassembly);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSuperElevationBandLabeling
DWG_OBJECT (AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSuperElevationBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSuperelevationDiagram
DWG_OBJECT (AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSuperelevationDiagram);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSurface
DWG_OBJECT (AECC_DISP_REP_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSurface);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSurfaceContourLabeling
DWG_OBJECT (AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSurfaceContourLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSurfaceElevLabel
DWG_OBJECT (AECC_DISP_REP_SURFACE_ELEVATION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSurfaceElevLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSurfaceSlopeLabel
DWG_OBJECT (AECC_DISP_REP_SURFACE_SLOPE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSurfaceSlopeLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvFigureLabel
DWG_OBJECT (AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvFigureLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvFigure
DWG_OBJECT (AECC_DISP_REP_SVFIGURE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvFigure);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvFigureCSV
DWG_OBJECT (AECC_DISP_REP_SVFIGURE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvFigureCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvFigureProfile
DWG_OBJECT (AECC_DISP_REP_SVFIGURE_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvFigureProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvFigureSection
DWG_OBJECT (AECC_DISP_REP_SVFIGURE_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvFigureSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvFigureSegmentLabel
DWG_OBJECT (AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvFigureSegmentLabel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewSvNetwork
DWG_OBJECT (AECC_DISP_REP_SVNETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewSvNetwork);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewTangentIntersectionTable
DWG_OBJECT (AECC_DISP_REP_TANGENT_INTERSECTION_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewTangentIntersectionTable);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSurfaceTin
DWG_OBJECT (AECC_DISP_REP_TIN_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSurfaceTin);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepSurfaceTinCSV
DWG_OBJECT (AECC_DISP_REP_TIN_SURFACE_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepSurfaceTinCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentCrestCurveLabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentCrestCurveLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepVAlignmentCSV
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_CSV)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepVAlignmentCSV);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentHAGeomPointLabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentHAGeomPointLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentLineLabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentLineLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentMinorStationLabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentMinorStationLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentPVILabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentPVILabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentSagCurveLabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentSagCurveLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVAlignmentStationLabeling
DWG_OBJECT (AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVAlignmentStationLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewVerticalGeometryBandLabeling
DWG_OBJECT (AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewVerticalGeometryBandLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewViewFrameLabeling
DWG_OBJECT (AECC_DISP_REP_VIEWFRAME_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewViewFrameLabeling);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDispRepViewFrame
DWG_OBJECT (AECC_DISP_REP_VIEW_FRAME)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDispRepViewFrame);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbDistanceBandLabeling
DWG_ENTITY (AECC_DISTANCE_BAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbDistanceBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbEntity
DWG_ENTITY (AECC_ENTITY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbEntity);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignFreeCircleInfos
DWG_OBJECT (AECC_ENTITYCIRCLEINFOS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFreeCircleInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignFreeParabolaPassPtInfos
DWG_OBJECT (AECC_ENTITYEXTENDPARAM)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFreeParabolaPassPtInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbExternalDataReference
DWG_OBJECT (AECC_EXTERNAL_REFERENCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbExternalDataReference);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbExternalDataReferencesNode
DWG_OBJECT (AECC_EXTERNAL_REFERENCE_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbExternalDataReferencesNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccSurfaceOpExtrapolateObject
DWG_OBJECT (AECC_EXTRAPOLATE_SURFACE_OP_OBJECT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCSurfaceOpExtrapolateObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignFreeCurveConstraintLockInfos
DWG_OBJECT (AECC_FCCL_INFOS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignFreeCurveConstraintLockInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbFeature
DWG_ENTITY (AECC_FEATURE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFeature);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFeatureLineStyle
DWG_OBJECT (AECC_FEATURELINE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFeatureLineStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbFeatureLabel
DWG_ENTITY (AECC_FEATURE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFeatureLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFeatureLine
DWG_ENTITY (AECC_FEATURE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFeatureLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFeatureStyle
DWG_OBJECT (AECC_FEATURE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFeatureStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbFitting
DWG_ENTITY (AECC_FITTING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFitting);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFittingLabel
DWG_ENTITY (AECC_FITTING_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFittingLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFittingProfileLabel
DWG_ENTITY (AECC_FITTING_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFittingProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFittingStyle
DWG_OBJECT (AECC_FITTING_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFittingStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbFlowSegmentLabel
DWG_ENTITY (AECC_FLOWPATH_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFlowSegmentLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFormatManagerObject
DWG_OBJECT (AECC_FORMAT_MANAGER_OBJECT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFormatManagerObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNoteLabel
DWG_ENTITY (AECC_GENERAL_NOTE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNoteLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGeneralLabel
DWG_ENTITY (AECC_GENERAL_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGeneralLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGeo
DWG_ENTITY (AECC_GEO)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGeo);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGeo_aec
DWG_ENTITY (AECC_GEO_AEC)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGeo_aec);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGrading
DWG_ENTITY (AECC_GRADING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGrading);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGradingCriteria
DWG_OBJECT (AECC_GRADING_CRITERIA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGradingCriteria);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGradingCriteriaSet
DWG_OBJECT (AECC_GRADING_CRITERIA_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGradingCriteriaSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGradingGroup
DWG_OBJECT (AECC_GRADING_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGradingGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGradingStyle
DWG_OBJECT (AECC_GRADING_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGradingStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraph
DWG_ENTITY (AECC_GRAPH)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraph);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphProfileNetworkPart
DWG_ENTITY (AECC_GRAPH_PROFILE_NETWORK_PART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphProfileNetworkPart);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphProfilePressurePart
DWG_ENTITY (AECC_GRAPH_PROFILE_PRESSURE_PART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphProfilePressurePart);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphCrossSection
DWG_ENTITY (AECC_GRAPH_SECTION_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphCrossSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyle
DWG_OBJECT (AECC_GRAPH_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSurfaceGrid
DWG_ENTITY (AECC_GRID_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurfaceGrid);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_HORIZONTALGEOMETRYBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbHorizontalGeometryBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbImportStormSewerDefaults
DWG_OBJECT (AECC_IMPORT_STORM_SEWER_DEFAULTS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbImportStormSewerDefaults);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbInterference
DWG_ENTITY (AECC_INTERFERENCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbInterference);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbInterferenceCheck
DWG_ENTITY (AECC_INTERFERENCE_CHECK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbInterferenceCheck);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbInterferenceStyle
DWG_OBJECT (AECC_INTERFERENCE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbInterferenceStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbInternalPointsAPI
DWG_OBJECT (AECC_INTERNAL_POINTS_API)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbInternalPointsAPI);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbIntersection
DWG_ENTITY (AECC_INTERSECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbIntersection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbIntersectionBase
DWG_ENTITY (AECC_INTERSECTION_BASE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbIntersectionBase);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbIntersectionLocationLabel
DWG_ENTITY (AECC_INTERSECTION_LOCATION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbIntersectionLocationLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbIntersectionBaseStyle
DWG_OBJECT (AECC_INTERSECTION_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbIntersectionBaseStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabel
DWG_ENTITY (AECC_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbLabeling
DWG_ENTITY (AECC_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbLabelStyleBlock
DWG_OBJECT (AECC_LABEL_BLOCK_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleBlock);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleCollector
DWG_OBJECT (AECC_LABEL_COLLECTOR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleCollector);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelNode
DWG_OBJECT (AECC_LABEL_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleRadialLine
DWG_OBJECT (AECC_LABEL_RADIAL_LINE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleRadialLine);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyle
DWG_OBJECT (AECC_LABEL_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleTextIteratorCurveOrSpiral
DWG_OBJECT (AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleTextIteratorCurveOrSpiral);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleTextIterator
DWG_OBJECT (AECC_LABEL_TEXT_ITERATOR_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleTextIterator);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleTextPropFieldObject
DWG_OBJECT (AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleTextPropFieldObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleText
DWG_OBJECT (AECC_LABEL_TEXT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleText);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleTick
DWG_OBJECT (AECC_LABEL_TICK_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleTick);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLabelStyleVectorArrow
DWG_OBJECT (AECC_LABEL_VECTOR_ARROW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLabelStyleVectorArrow);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLegendScheduleTable
DWG_ENTITY (AECC_LEGEND_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLegendScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbLegendScheduleTableStyle
DWG_OBJECT (AECC_LEGEND_TABLE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLegendScheduleTableStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLotLineScheduleTable
DWG_ENTITY (AECC_LINE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLotLineScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbLocalCoordSys
DWG_OBJECT (AECC_LOCAL_COORDINATE_SYSTEM)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLocalCoordSys);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbMapcheck
DWG_OBJECT (AECC_MAPCHECK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMapcheck);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbMarkerStyle
DWG_OBJECT (AECC_MARKER_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMarkerStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbMassHaulLine
DWG_ENTITY (AECC_MASSHAULLINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMassHaulLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbMassHaulLineStyle
DWG_OBJECT (AECC_MASS_HAUL_LINE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMassHaulLineStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphMassHaulView
DWG_ENTITY (AECC_MASS_HAUL_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphMassHaulView);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleMassHaulView
DWG_OBJECT (AECC_MASS_HAUL_VIEW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleMassHaulView);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbMatchLine
DWG_ENTITY (AECC_MATCHLINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMatchLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbMatchLineLabeling
DWG_ENTITY (AECC_MATCHLINE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMatchLineLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbMatchLineStyle
DWG_OBJECT (AECC_MATCHLINE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMatchLineStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbMaterialStyle
DWG_OBJECT (AECC_MATERIAL_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMaterialStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNameTemplatesNode
DWG_OBJECT (AECC_NAME_TEMPLATES_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNameTemplatesNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNameTemplatesRoot
DWG_OBJECT (AECC_NAME_TEMPLATES_ROOT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNameTemplatesRoot);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNetwork
DWG_ENTITY (AECC_NETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetwork);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbNetworkBase
DWG_ENTITY (AECC_NETWORK_BASE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkBase);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbNetworkPart
DWG_ENTITY (AECC_NETWORK_PART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkPart);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbNetworkCatalogDef
DWG_OBJECT (AECC_NETWORK_PART_CATALOG_DEF_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkCatalogDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNetworkPartConnector
DWG_ENTITY (AECC_NETWORK_PART_CONNECTOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkPartConnector);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbNetworkPartDef
DWG_OBJECT (AECC_NETWORK_PART_DEF)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkPartDef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPartFamilyItem
DWG_OBJECT (AECC_NETWORK_PART_FAMILY_ITEM)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPartFamilyItem);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPartList
DWG_OBJECT (AECC_NETWORK_PART_LIST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPartList);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNetworkPartRules
DWG_OBJECT (AECC_NETWORK_PART_RULES)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkPartRules);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNetworkPipeRunsDataObject
DWG_OBJECT (AECC_NETWORK_PIPE_RUNS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkPipeRunsDataObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbNetworkRule
DWG_OBJECT (AECC_NETWORK_RULE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbNetworkRule);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbTrueSectionPipeNetwork
DWG_OBJECT (AECC_NETWORK_TRUESECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbTrueSectionPipeNetwork);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignNotificationInfos
DWG_OBJECT (AECC_NOTIFICATIONINFOS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignNotificationInfos);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbObject
DWG_OBJECT (AECC_OBJECT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbObject);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbOffsetElevLabel
DWG_ENTITY (AECC_OFFSET_ELEVATION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbOffsetElevLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbFace
DWG_ENTITY (AECC_PARCEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFace);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbParcelFaceLabel
DWG_ENTITY (AECC_PARCEL_FACE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbParcelFaceLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbParcelNode
DWG_OBJECT (AECC_PARCEL_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbParcelNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbLotLine
DWG_ENTITY (AECC_PARCEL_SEGMENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbLotLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbParcelSegmentLabel
DWG_ENTITY (AECC_PARCEL_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbParcelSegmentLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbParcelSegmentTable
DWG_ENTITY (AECC_PARCEL_SEGMENT_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbParcelSegmentTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbParcelStyle
DWG_OBJECT (AECC_PARCEL_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbParcelStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbFaceScheduleTable
DWG_ENTITY (AECC_PARCEL_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbFaceScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPartProfileLabel
DWG_ENTITY (AECC_PART_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPartProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPartPropertyMappings
DWG_OBJECT (AECC_PART_PROPERTY_MAPPINGS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPartPropertyMappings);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPartSectionLabel
DWG_ENTITY (AECC_PART_SECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPartSectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPartSizeFilter
DWG_OBJECT (AECC_PART_SIZE_FILTER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPartSizeFilter);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPipe
DWG_ENTITY (AECC_PIPE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipe);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_PIPENETWORKBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeNetworkBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPipeLabel
DWG_ENTITY (AECC_PIPE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPipeProfileLabel
DWG_ENTITY (AECC_PIPE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPipeRules
DWG_OBJECT (AECC_PIPE_RULES)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeRules);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPipeSectionLabel
DWG_ENTITY (AECC_PIPE_SECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeSectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPipeAndStructureTable
DWG_ENTITY (AECC_PIPE_STRUCTURE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeAndStructureTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPipeStyle
DWG_OBJECT (AECC_PIPE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPipeStyleBase
DWG_OBJECT (AECC_PIPE_STYLE_BASE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeStyleBase);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPipeStyleExtension
DWG_OBJECT (AECC_PIPE_STYLE_EXTENSION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPipeStyleExtension);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFrameGroup
DWG_ENTITY (AECC_PLANPROD)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFrameGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPointCloudData
DWG_OBJECT (AECC_POINTCLOUD_DATA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointCloudData);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointCloudDataImpl
DWG_OBJECT (AECC_POINTCLOUD_DATA_IMPL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointCloudDataImpl);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointCloudStyle
DWG_OBJECT (AECC_POINTCLOUD_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointCloudStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointDescKey2
DWG_OBJECT (AECC_POINT_DESCRIPTION_KEY2)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointDescKey2);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointDescKeySet
DWG_OBJECT (AECC_POINT_DESCRIPTION_KEY_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointDescKeySet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointDescKeySetsNode
DWG_OBJECT (AECC_POINT_DESCRIPTION_KEY_SET_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointDescKeySetsNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointGroup
DWG_ENTITY (AECC_POINT_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPointGroupsNode
DWG_OBJECT (AECC_POINT_GROUP_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointGroupsNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointsNode
DWG_OBJECT (AECC_POINT_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointsNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPG
DWG_OBJECT (AECC_POINT_PG)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPG);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointStyle
DWG_OBJECT (AECC_POINT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPointScheduleTable
DWG_ENTITY (AECC_POINT_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPointScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressureNetworkBandLabeling
DWG_ENTITY (AECC_PPRESSURENETWORKBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressureNetworkBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePartLabel
DWG_ENTITY (AECC_PRESSUREPART_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePartLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePipe
DWG_ENTITY (AECC_PRESSUREPIPE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePipe);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePipeNetwork
DWG_ENTITY (AECC_PRESSUREPIPES_NETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePipeNetwork);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePipeLabel
DWG_ENTITY (AECC_PRESSUREPIPE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePipeLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePart
DWG_ENTITY (AECC_PRESSURE_PART)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePart);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePartList
DWG_OBJECT (AECC_PRESSURE_PART_LIST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePartList);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbPressurePartSectionLabel
DWG_ENTITY (AECC_PRESSURE_PART_SECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePartSectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePartTable
DWG_ENTITY (AECC_PRESSURE_PART_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePartTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePipeProfileLabel
DWG_ENTITY (AECC_PRESSURE_PIPE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePipeProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePipeSectionLabel
DWG_ENTITY (AECC_PRESSURE_PIPE_SECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePipeSectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbPressurePipeStyle
DWG_OBJECT (AECC_PRESSURE_PIPE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbPressurePipeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignment
DWG_ENTITY (AECC_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignment);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_PROFILEBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_PROFILEDATABAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileDataBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbProfileProjectionLabel
DWG_ENTITY (AECC_PROFILEPROJECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileProjectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbProfileSectionEntityStyle
DWG_OBJECT (AECC_PROFILESECTIONENTITY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileSectionEntityStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbProfileCrossing
DWG_ENTITY (AECC_PROFILE_CROSSING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileCrossing);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbProfileCrossingLabel
DWG_ENTITY (AECC_PROFILE_CROSSING_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileCrossingLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentDesignCheckSet
DWG_OBJECT (AECC_PROFILE_DESIGN_CHECK_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentDesignCheckSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignStnLabelsDlgTemplate
DWG_OBJECT (AECC_PROFILE_LABEL_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignStnLabelsDlgTemplate);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbProfileProjection
DWG_ENTITY (AECC_PROFILE_PROJECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileProjection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentStyle
DWG_OBJECT (AECC_PROFILE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphProfile
DWG_ENTITY (AECC_PROFILE_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphProfile);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleProfileBands
DWG_OBJECT (AECC_PROFILE_VIEW_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleProfileBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphProfileBandStyleSet
DWG_OBJECT (AECC_PROFILE_VIEW_BAND_STYLE_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphProfileBandStyleSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleCantBands
DWG_OBJECT (AECC_PROFILE_VIEW_CANT_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleCantBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleCogoBands
DWG_OBJECT (AECC_PROFILE_VIEW_COGO_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleCogoBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleProfileDataBands
DWG_OBJECT (AECC_PROFILE_VIEW_DATA_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleProfileDataBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbProfileViewDepthLabel
DWG_ENTITY (AECC_PROFILE_VIEW_DEPTH_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbProfileViewDepthLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleTwoAlignsDistanceBands
DWG_OBJECT (AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleTwoAlignsDistanceBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleHorGeometryBands
DWG_OBJECT (AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleHorGeometryBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphProfileStylePipeNetworkBand
DWG_OBJECT (AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphProfileStylePipeNetworkBand);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphProfileStylePressureNetworkBand
DWG_OBJECT (AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphProfileStylePressureNetworkBand);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleRoadDesignBands
DWG_OBJECT (AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleRoadDesignBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleSectionalDataBands
DWG_OBJECT (AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSectionalDataBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleSpeedBands
DWG_OBJECT (AECC_PROFILE_VIEW_SPEED_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSpeedBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleProfile
DWG_OBJECT (AECC_PROFILE_VIEW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleSuperElevationBands
DWG_OBJECT (AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSuperElevationBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleVertGeometryBands
DWG_OBJECT (AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleVertGeometryBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbQuantityTakeoffAggregateTable
DWG_ENTITY (AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbQuantityTakeoffAggregateTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbQuantityTakeoffCriteria
DWG_OBJECT (AECC_QUANTITY_TAKEOFF_CRITERIA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbQuantityTakeoffCriteria);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbMaterialSection
DWG_ENTITY (AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbMaterialSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbQueryStatement
DWG_OBJECT (AECC_QUERY_STATEMENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbQueryStatement);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbReferencedItemHost
DWG_OBJECT (AECC_REFERENCED_ITEM_HOST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbReferencedItemHost);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbReferencedStyleCache
DWG_OBJECT (AECC_REFERENCED_STYLE_CACHE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbReferencedStyleCache);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbReferencedStyleInfoHost
DWG_OBJECT (AECC_REFERENCED_STYLE_INFO_HOST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbReferencedStyleInfoHost);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbReferencedStyleInfoIndex
DWG_OBJECT (AECC_REFERENCED_STYLE_INFO_INDEX)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbReferencedStyleInfoIndex);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbReferencedTemplateHost
DWG_OBJECT (AECC_REFERENCED_TEMPLATE_HOST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbReferencedTemplateHost);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbReferencedTemplateRecordList
DWG_OBJECT (AECC_REFERENCED_TEMPLATE_RECORD_LIST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbReferencedTemplateRecordList);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRegionPersistentReactor
DWG_OBJECT (AECC_REGION_PERSISTENT_REACTOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRegionPersistentReactor);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRoadwayLinkStyle
DWG_OBJECT (AECC_ROADWAYLINK_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRoadwayLinkStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRoadwayMarkerStyle
DWG_OBJECT (AECC_ROADWAYMARKER_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRoadwayMarkerStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRoadwayShapeStyle
DWG_OBJECT (AECC_ROADWAYSHAPE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRoadwayShapeStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRoadwayState
DWG_ENTITY (AECC_ROADWAYSTATE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRoadwayState);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbRoadwayStyleSet
DWG_OBJECT (AECC_ROADWAY_STYLE_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRoadwayStyleSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRootSettingsNode
DWG_OBJECT (AECC_ROOT_SETTINGS_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRootSettingsNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbRuntimeState
DWG_ENTITY (AECC_RUNTIMESTATE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbRuntimeState);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSampleLineLabeling
DWG_ENTITY (AECC_SAMPLELINE_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSampleLineLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSampleLine
DWG_ENTITY (AECC_SAMPLE_LINE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSampleLine);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSampleLineGroup
DWG_ENTITY (AECC_SAMPLE_LINE_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSampleLineGroup);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSampleLineGroupStyle
DWG_OBJECT (AECC_SAMPLE_LINE_GROUP_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSampleLineGroupStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSampleLineStyle
DWG_OBJECT (AECC_SAMPLE_LINE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSampleLineStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSection
DWG_ENTITY (AECC_SECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_SECTIONALDTABAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionalDataBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_SECTIONBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_SECTIONDATABAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionDataBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AECCLand100
DWG_ENTITY (AECC_SECTIONSEGMENTBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionSegmentBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionCorridor
DWG_ENTITY (AECC_SECTION_CORRIDOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionCorridor);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionCorridorPointLabeling
DWG_ENTITY (AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionCorridorPointLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionCrossingLabel
DWG_ENTITY (AECC_SECTION_CROSSING_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionCrossingLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionGradeBreakLabeling
DWG_ENTITY (AECC_SECTION_GRADEBREAK_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionGradeBreakLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionLabeling
DWG_ENTITY (AECC_SECTION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionLabelsDlgTemplate
DWG_OBJECT (AECC_SECTION_LABEL_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionLabelsDlgTemplate);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSectionMinorOffsetLabeling
DWG_ENTITY (AECC_SECTION_MINOR_OFFSET_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionMinorOffsetLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionOffsetLabeling
DWG_ENTITY (AECC_SECTION_OFFSET_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionOffsetLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionPipeNetwork
DWG_ENTITY (AECC_SECTION_PIPE_NETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionPipeNetwork);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionPressurePipeNetwork
DWG_ENTITY (AECC_SECTION_PRESSUREPIPE_NETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionPressurePipeNetwork);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionProjection
DWG_ENTITY (AECC_SECTION_PROJECTION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionProjection);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionProjectionLabel
DWG_ENTITY (AECC_SECTION_PROJECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionProjectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionSegmentLabeling
DWG_ENTITY (AECC_SECTION_SEGMENT_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionSegmentLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionStyle
DWG_OBJECT (AECC_SECTION_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleSectionBands
DWG_OBJECT (AECC_SECTION_VIEW_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSectionBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphSectionBandStyleSet
DWG_OBJECT (AECC_SECTION_VIEW_BAND_STYLE_SET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphSectionBandStyleSet);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleSectionDataBands
DWG_OBJECT (AECC_SECTION_VIEW_DATA_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSectionDataBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSectionViewDepthLabel
DWG_ENTITY (AECC_SECTION_VIEW_DEPTH_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionViewDepthLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSectionViewQuantityTakeoffTable
DWG_ENTITY (AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSectionViewQuantityTakeoffTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleSectionRoadSurfaceBands
DWG_OBJECT (AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSectionRoadSurfaceBands);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbGraphStyleCrossSection
DWG_OBJECT (AECC_SECTION_VIEW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleCrossSection);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSettingsNode
DWG_OBJECT (AECC_SETTINGS_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSettingsNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSheet
DWG_ENTITY (AECC_SHEET)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSheet);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSheetStyle
DWG_OBJECT (AECC_SHEET_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSheetStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSlopePatternStyle
DWG_OBJECT (AECC_SLOPE_PATTERN_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSlopePatternStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSpanningPipeLabel
DWG_ENTITY (AECC_SPANNING_PIPE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSpanningPipeLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSpanningPipeProfileLabel
DWG_ENTITY (AECC_SPANNING_PIPE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSpanningPipeProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSpeedBandLabeling
DWG_ENTITY (AECC_SPEED_BAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSpeedBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbStaElevLabel
DWG_ENTITY (AECC_STATION_ELEVATION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStaElevLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbStationFormatStyle
DWG_OBJECT (AECC_STATION_FORMAT_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStationFormatStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbStaOffsetLabel
DWG_ENTITY (AECC_STATION_OFFSET_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStaOffsetLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbStructure
DWG_ENTITY (AECC_STRUCTURE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStructure);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbStructureLabel
DWG_ENTITY (AECC_STRUCTURE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStructureLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbStructureProfileLabel
DWG_ENTITY (AECC_STRUCTURE_PROFILE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStructureProfileLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbStructureRules
DWG_OBJECT (AECC_STRUCTURE_RULES)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStructureRules);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbStructureSectionLabel
DWG_ENTITY (AECC_STRUCTURE_SECTION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStructureSectionLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbCatchmentAreaGroup
DWG_OBJECT (AECC_STR_CATCHMENT_AREA_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCatchmentAreaGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbCatchmentAreaGroups
DWG_OBJECT (AECC_STR_CATCHMENT_AREA_GROUPS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbCatchmentAreaGroups);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbStructureStyle
DWG_OBJECT (AECC_STUCTURE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStructureStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbStyle
DWG_OBJECT (AECC_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSubassembly
DWG_ENTITY (AECC_SUBASSEMBLY)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSubassembly);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSubAssemblyStyle
DWG_OBJECT (AECC_SUBASSEMBLY_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSubAssemblyStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AECCLand100
DWG_ENTITY (AECC_SUPERELEVATIONBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSuperElevationBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSuperelevationDiagram
DWG_ENTITY (AECC_SUPERELEVATION_DIAGRAM_VIEW)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSuperelevationDiagram);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbGraphStyleSuperelevation
DWG_OBJECT (AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbGraphStyleSuperelevation);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSurface
DWG_ENTITY (AECC_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurface);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSurfaceContourLabeling
DWG_ENTITY (AECC_SURFACE_CONTOUR_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurfaceContourLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSurfaceElevLabel
DWG_ENTITY (AECC_SURFACE_ELEVATION_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurfaceElevLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSurfaceSlopeLabel
DWG_ENTITY (AECC_SURFACE_SLOPE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurfaceSlopeLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSurfaceStyle
DWG_OBJECT (AECC_SURFACE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurfaceStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSvFigureLabel
DWG_ENTITY (AECC_SURVERY_FIGURE_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSvFigureLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSvFigure
DWG_ENTITY (AECC_SVFIGURE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSvFigure);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSvFigureSegmentLabel
DWG_ENTITY (AECC_SVFIGURE_SEGMENT_LABEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSvFigureSegmentLabel);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSvFigureStyle
DWG_OBJECT (AECC_SVFIGURE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSvFigureStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSvNetwork
DWG_ENTITY (AECC_SVNETWORK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSvNetwork);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbSvNetworkStyle
DWG_OBJECT (AECC_SVNETWORK_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSvNetworkStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbScheduleTable
DWG_ENTITY (AECC_TABLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbScheduleTable);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbScheduleTableStyle
DWG_OBJECT (AECC_TABLE_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbScheduleTableStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbTagManager
DWG_OBJECT (AECC_TAG_MANAGER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbTagManager);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbSurfaceTin
DWG_ENTITY (AECC_TIN_SURFACE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbSurfaceTin);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbTreeNode
DWG_OBJECT (AECC_TREE_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbTreeNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbTreeNodeCloneHelper
DWG_OBJECT (AECC_TREE_NODE_CLONE_HELPER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbTreeNodeCloneHelper);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbUsedPropertySetPathHost
DWG_OBJECT (AECC_USED_PROPERTYSET_PATH_HOST)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbUsedPropertySetPathHost);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbUserDefinedAttribute
DWG_OBJECT (AECC_USER_DEFINED_ATTRIBUTE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbUserDefinedAttribute);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbUserDefinedAttributeClassification
DWG_OBJECT (AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbUserDefinedAttributeClassification);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbVAlignmentCrestCurveLabeling
DWG_ENTITY (AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentCrestCurveLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentHAGeomPointLabeling
DWG_ENTITY (AECC_VALIGNMENT_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentHAGeomPointLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentLabeling
DWG_ENTITY (AECC_VALIGNMENT_LABELING)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentLineLabeling
DWG_ENTITY (AECC_VALIGNMENT_LINE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentLineLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentMinorStationLabeling
DWG_ENTITY (AECC_VALIGNMENT_MINOR_STATION_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentMinorStationLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentPVILabeling
DWG_ENTITY (AECC_VALIGNMENT_PVI_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentPVILabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentSagCurveLabeling
DWG_ENTITY (AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentSagCurveLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentStationLabeling
DWG_ENTITY (AECC_VALIGNMENT_STATION_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentStationLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbVAlignmentStyleExtension
DWG_OBJECT (AECC_VALIGNMENT_STYLE_EXTENSION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVAlignmentStyleExtension);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AECCLand100
DWG_ENTITY (AECC_VERTICALGEOMETRYBAND_LABELGROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbVerticalGeometryBandLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbViewFrame
DWG_ENTITY (AECC_VIEWFRAME)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFrame);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbViewFrameLabeling
DWG_ENTITY (AECC_VIEWFRAME_LABEL_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFrameLabeling);
  COMMON_ENTITY_HANDLE_DATA;
DWG_ENTITY_END

// AeccDbViewportConfig
DWG_OBJECT (AECC_VIEWPORT_CONFIG)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewportConfig);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewPortNode
DWG_OBJECT (AECC_VIEWPORT_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewPortNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbViewFrameStyle
DWG_OBJECT (AECC_VIEW_FRAME_STYLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbViewFrameStyle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccDbXTreeNode
DWG_OBJECT (AECC_XTREE_NODE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCDbXTreeNode);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColBlock
DWG_OBJECT (AEC_DISP_REP_COL_BLOCK)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColBlock);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColCircArc2d
DWG_OBJECT (AEC_DISP_REP_COL_CIRCARC2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColCircArc2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConCoincident
DWG_OBJECT (AEC_DISP_REP_COL_CONCOINCIDENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConCoincident);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConConcentric
DWG_OBJECT (AEC_DISP_REP_COL_CONCONCENTRIC)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConConcentric);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConEqualDistance
DWG_OBJECT (AEC_DISP_REP_COL_CONEQUALDISTANCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConEqualDistance);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConEqualRadius
DWG_OBJECT (AEC_DISP_REP_COL_CONEQUALRADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConEqualRadius);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConMidpoint
DWG_OBJECT (AEC_DISP_REP_COL_CONMIDPOINT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConMidpoint);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConnector
DWG_OBJECT (AEC_DISP_REP_COL_CONNECTOR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConnector);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConNormal
DWG_OBJECT (AEC_DISP_REP_COL_CONNORMAL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConNormal);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConParallel
DWG_OBJECT (AEC_DISP_REP_COL_CONPARALLEL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConParallel);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConPerpendicular
DWG_OBJECT (AEC_DISP_REP_COL_CONPERPENDICULAR)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConPerpendicular);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConSymmetric
DWG_OBJECT (AEC_DISP_REP_COL_CONSYMMETRIC)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConSymmetric);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColConTangent
DWG_OBJECT (AEC_DISP_REP_COL_CONTANGENT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColConTangent);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimAngle
DWG_OBJECT (AEC_DISP_REP_COL_DIMANGLE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimAngle);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimDiameter
DWG_OBJECT (AEC_DISP_REP_COL_DIMDIAMETER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimDiameter);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimDistance
DWG_OBJECT (AEC_DISP_REP_COL_DIMDISTANCE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimDistance);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimLength
DWG_OBJECT (AEC_DISP_REP_COL_DIMLENGTH)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimLength);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimMajorRadius
DWG_OBJECT (AEC_DISP_REP_COL_DIMMAJORRADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimMajorRadius);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimMinorRadius
DWG_OBJECT (AEC_DISP_REP_COL_DIMMINORRADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimMinorRadius);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColEllipArc2d
DWG_OBJECT (AEC_DISP_REP_COL_ELLIPARC2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColEllipArc2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColLayoutData
DWG_OBJECT (AEC_DISP_REP_COL_LAYOUTDATA)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColLayoutData);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColLine2d
DWG_OBJECT (AEC_DISP_REP_COL_LINE2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColLine2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModifier
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModifier);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModAdd
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_ADD)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModAdd);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModCutPlane
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_CUTPLANE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModCutPlane);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModExtrusion
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_EXTRUSION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModExtrusion);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModGroup
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_GROUP)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModGroup);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModPath
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_PATH)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModPath);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModSubtract
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_SUBTRACT)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModSubtract);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColModTransition
DWG_OBJECT (AEC_DISP_REP_COL_MODIFIER_TRANSITION)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColModTransition);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColPoint2d
DWG_OBJECT (AEC_DISP_REP_COL_POINT2D)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColPoint2d);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColProfile
DWG_OBJECT (AEC_DISP_REP_COL_PROFILE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColProfile);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColWorkPlane
DWG_OBJECT (AEC_DISP_REP_COL_WORKPLANE)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColWorkPlane);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColWorkPlaneRef
DWG_OBJECT (AEC_DISP_REP_COL_WORKPLANE_REF)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColWorkPlaneRef);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbDispRepColDimRadius
DWG_OBJECT (AEC_DISP_REP_DCM_DIMRADIUS)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbDispRepColDimRadius);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END

// AeccuDbVarsAeccuCol
DWG_OBJECT (AEC_VARS_AECBCOL)
  HANDLE_UNKNOWN_BITS;
  AECC_TOP (AECCUDbVarsAeccuCol);
  START_OBJECT_HANDLE_STREAM;
DWG_OBJECT_END
