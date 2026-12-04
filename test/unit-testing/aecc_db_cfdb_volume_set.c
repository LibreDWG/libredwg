// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_CFDB_VOLUME_SET
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_CFDB_VOLUME_SET *_obj
      = dwg_object_to_AECC_DB_CFDB_VOLUME_SET (obj);
  Dwg_AECCDbCFDBVolumeSet *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBVolumeSet, unknown_b8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBVolumeSet, unknown_c8, BL);
#endif
}
