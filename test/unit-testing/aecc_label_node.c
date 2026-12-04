// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_LABEL_NODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_LABEL_NODE *_obj = dwg_object_to_AECC_LABEL_NODE (obj);
  Dwg_AECCDbLabelNode *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECCDbTreeNode,
                     c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECCDbTreeNode,
                    c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECCDbTreeNode,
                     num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECCDbTreeNode,
                     num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECCDbTreeNode,
                     num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, unknown_140, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, unknown_178, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, overridden_flags,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, overridden_flags2,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, locked_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, locked_flags2, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation,
                     collector_visibility, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, visibility, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, tag_display_mode,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, anchor_point, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation,
                     orientation_reference, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, forced_insertion,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, comp_layout_mode,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, plan_readable, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, readability_bias,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation,
                     flip_anchors_with_text, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, x_offset, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, y_offset, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, border_visibility,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, border_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, leader_visibility,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, unknown_201, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, leader_type, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, unknown_208, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation,
                     leader_arrow_head_size, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, lineweight, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, border_lineweight,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, border_type, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, leader_lineweight,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, leader_attachment,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation,
                     class_overridden_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbAnnotation, class_locked_flags,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector, unknown_310, B);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector, display_mode, B);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector, leader_text_height,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector,
                     collector_border_visibility, B);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector,
                     border_and_leader_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector,
                     collector_border_type, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector,
                     collector_background_mask, B);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector,
                     collector_border_lineweight, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleCollector, num_components, BL);
#endif
}
