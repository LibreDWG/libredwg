// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_MAPCHECK
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_MAPCHECK *_obj = dwg_object_to_AECC_MAPCHECK (obj);
  Dwg_AECCDbMapcheck *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_b8, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_d8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_e0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_e8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_f0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_f8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, num_sides, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_100, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMapcheck, unknown_101, B);
#endif
}
