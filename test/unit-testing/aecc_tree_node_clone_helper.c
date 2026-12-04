// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_TREE_NODE_CLONE_HELPER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_TREE_NODE_CLONE_HELPER *_obj
      = dwg_object_to_AECC_TREE_NODE_CLONE_HELPER (obj);
  Dwg_AECCDbTreeNodeCloneHelper *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbTreeNodeCloneHelper, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbTreeNodeCloneHelper, c3d_version, BS, 0x4be);
#endif
}
