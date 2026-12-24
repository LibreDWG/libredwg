// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_USER_DEFINED_ATTRIBUTE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_USER_DEFINED_ATTRIBUTE *_obj
      = dwg_object_to_AECC_USER_DEFINED_ATTRIBUTE (obj);
  Dwg_AECCDbUserDefinedAttribute *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbUserDefinedAttribute, use_default_value, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbUserDefinedAttribute, has_bounds, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbUserDefinedAttribute, unknown_160, BL);
#endif
}
