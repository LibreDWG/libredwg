// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_FORMAT_MANAGER_OBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_FORMAT_MANAGER_OBJECT *_obj
      = dwg_object_to_AECC_FORMAT_MANAGER_OBJECT (obj);
  Dwg_AECCDbFormatManagerObject *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFormatManagerObject, unknown_b8, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFormatManagerObject, unknown_e8, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFormatManagerObject, unknown_e9, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFormatManagerObject, unknown_ea, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbFormatManagerObject, unknown_eb, B);
#endif
}
