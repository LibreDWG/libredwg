// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_CFDBDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_CFDBDATA *_obj = dwg_object_to_AECC_DB_CFDBDATA (obj);
  Dwg_AECCDbCFDBData *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBData, unknown_b8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBData, next_volume_set_id, BL);
#endif
}
