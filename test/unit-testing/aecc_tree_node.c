// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_TREE_NODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_TREE_NODE *_obj = dwg_object_to_AECC_TREE_NODE (obj);
  Dwg_AECCDbTreeNode *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTreeNode, num_unknown_refs, BL);
#endif
}
