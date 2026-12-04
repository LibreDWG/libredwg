// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_IMPORT_STORM_SEWER_DEFAULTS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_IMPORT_STORM_SEWER_DEFAULTS *_obj
      = dwg_object_to_AECC_IMPORT_STORM_SEWER_DEFAULTS (obj);
  Dwg_AECCDbImportStormSewerDefaults *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbImportStormSewerDefaults, num_unknown_d0,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbImportStormSewerDefaults, num_unknown_e8,
                     BL);
#endif
}
