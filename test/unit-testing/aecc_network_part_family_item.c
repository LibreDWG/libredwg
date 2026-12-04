// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NETWORK_PART_FAMILY_ITEM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NETWORK_PART_FAMILY_ITEM *_obj
      = dwg_object_to_AECC_NETWORK_PART_FAMILY_ITEM (obj);
  Dwg_AECCDbPartFamilyItem *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPartFamilyItem, unknown_e8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPartFamilyItem, unknown_100, BL);
#endif
}
