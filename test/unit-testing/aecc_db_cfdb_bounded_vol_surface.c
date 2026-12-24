// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_CFDB_BOUNDED_VOL_SURFACE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_CFDB_BOUNDED_VOL_SURFACE *_obj
      = dwg_object_to_AECC_DB_CFDB_BOUNDED_VOL_SURFACE (obj);
  Dwg_AECCDbCFDBBoundedVolume *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, entry_id, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, modified_count, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_100, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_d0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_d8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_e0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_e8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_101, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCFDBBoundedVolume, unknown_f0, BD);
#endif
}
