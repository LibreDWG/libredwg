// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NAME_TEMPLATES_ROOT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NAME_TEMPLATES_ROOT *_obj
      = dwg_object_to_AECC_NAME_TEMPLATES_ROOT (obj);
  Dwg_AECCDbNameTemplatesRoot *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbTreeNode, num_property_dependents,
                     BL);
#endif
}
