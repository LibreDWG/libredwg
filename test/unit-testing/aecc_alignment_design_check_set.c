// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ALIGNMENT_DESIGN_CHECK_SET
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_ALIGNMENT_DESIGN_CHECK_SET *_obj
      = dwg_object_to_AECC_ALIGNMENT_DESIGN_CHECK_SET (obj);
  Dwg_AECCDbAlignmentDesignCheckSet *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_unknown_refs,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbAlignmentDesignCheckSet, num_design_checks,
                     BL);
#endif
}
