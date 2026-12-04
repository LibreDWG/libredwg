// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_TAG_MANAGER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_TAG_MANAGER *_obj = dwg_object_to_AECC_TAG_MANAGER (obj);
  Dwg_AECCDbTagManager *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_d8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_dc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_e0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_e4, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_e8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_ec, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_f0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_f4, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_f8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_fc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_100, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, unknown_104, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, num_tags_108, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, num_tags_138, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTagManager, num_tags_168, BL);
#endif
}
