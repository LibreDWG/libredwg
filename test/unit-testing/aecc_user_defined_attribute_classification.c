// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION *_obj
      = dwg_object_to_AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION (obj);
  Dwg_AECCDbUserDefinedAttributeClassification *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
#endif
}
