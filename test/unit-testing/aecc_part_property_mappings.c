// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_PART_PROPERTY_MAPPINGS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_PART_PROPERTY_MAPPINGS *_obj
      = dwg_object_to_AECC_PART_PROPERTY_MAPPINGS (obj);
  Dwg_AECCDbPartPropertyMappings *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPartPropertyMappings, unknown_b8, BL);
#endif
}
