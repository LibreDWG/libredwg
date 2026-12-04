// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE *_obj
      = dwg_object_to_AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE (obj);
  Dwg_AECCDbLabelStyleTextIteratorCurveOrSpiral *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base.base, AECCDbTreeNode,
                     c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base.base, AECCDbTreeNode,
                    c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base.base, AECCDbTreeNode,
                     num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base.base, AECCDbTreeNode,
                     num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base.base, AECCDbTreeNode,
                     num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, unknown_140,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, text_height,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, unknown_178,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     overridden_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     overridden_flags2, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, locked_flags,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, locked_flags2,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     collector_visibility, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, visibility,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     tag_display_mode, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, anchor_point,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     orientation_reference, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     forced_insertion, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     comp_layout_mode, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, plan_readable,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     readability_bias, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     flip_anchors_with_text, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, x_offset, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, y_offset, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     border_visibility, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, border_gap,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     leader_visibility, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, unknown_201,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, leader_type,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, unknown_208,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     leader_arrow_head_size, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, lineweight,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     border_lineweight, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation, border_type,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     leader_lineweight, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     leader_attachment, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     class_overridden_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbAnnotation,
                     class_locked_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbLabelStyleText, angle, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbLabelStyleText, attachment, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbLabelStyleText, justification, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbLabelStyleText,
                     is_allow_curved_text, B);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbLabelStyleTextIterator, vector_id, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLabelStyleTextIteratorCurveOrSpiral,
                     unknown_368, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLabelStyleTextIteratorCurveOrSpiral,
                     unknown_36c, BL);
#endif
}
