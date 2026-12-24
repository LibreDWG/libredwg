// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_QUERY_STATEMENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_QUERY_STATEMENT *_obj
      = dwg_object_to_AECC_QUERY_STATEMENT (obj);
  Dwg_AECCDbQueryStatement *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbQueryStatement, modify_query, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbQueryStatement, case_sensitive, B);
#endif
}
