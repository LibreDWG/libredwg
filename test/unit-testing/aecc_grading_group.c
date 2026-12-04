// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_GRADING_GROUP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_GRADING_GROUP *_obj = dwg_object_to_AECC_GRADING_GROUP (obj);
  Dwg_AECCDbGradingGroup *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbGradingGroup, unknown_d8, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbGradingGroup, unknown_e8, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbGradingGroup, unknown_f8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbGradingGroup, unknown_100, BD);
#endif
}
