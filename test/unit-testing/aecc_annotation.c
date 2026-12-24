// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ANNOTATION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_ANNOTATION *_obj = dwg_object_to_AECC_ANNOTATION (obj);
  Dwg_AECCDbAnnotation *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode,
                     num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, unknown_140, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, unknown_178, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, overridden_flags, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, overridden_flags2, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, locked_flags, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, locked_flags2, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, collector_visibility, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, visibility, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, tag_display_mode, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, anchor_point, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, orientation_reference, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, forced_insertion, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, comp_layout_mode, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, plan_readable, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, readability_bias, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, flip_anchors_with_text, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, x_offset, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, y_offset, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, border_visibility, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, border_gap, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, leader_visibility, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, unknown_201, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, leader_type, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, unknown_208, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, leader_arrow_head_size, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, lineweight, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, border_lineweight, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, border_type, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, leader_lineweight, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, leader_attachment, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, class_overridden_flags, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAnnotation, class_locked_flags, BL);
#endif
}
