// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_POINT_NODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_POINT_NODE *_obj = dwg_object_to_AECC_POINT_NODE (obj);
  Dwg_AECCDbPointsNode *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_points, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_styles, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_label_styles, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_description_formats, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_names1, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_names2, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_raw_descriptions, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_unknown_208, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_xy_scales, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_z_scales, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_marker_rotations, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_double_props, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_bool_props, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_string_props, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointsNode, num_int32_props, BL);
#endif
}
