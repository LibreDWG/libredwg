// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_FEATURE_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_FEATURE_STYLE *_obj = dwg_object_to_AECC_FEATURE_STYLE (obj);
  Dwg_AECCDbFeatureStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_d8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_dc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_e0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_e4, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_e8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_ec, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_f0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_f4, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_f8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_fc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_100, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFeatureStyle, unknown_104, BL);
#endif
}
