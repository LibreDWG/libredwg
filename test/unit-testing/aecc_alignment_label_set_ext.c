// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ALIGNMENT_LABEL_SET_EXT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_ALIGNMENT_LABEL_SET_EXT *_obj
      = dwg_object_to_AECC_ALIGNMENT_LABEL_SET_EXT (obj);
  Dwg_AECCLabelGroupsInLabelSetExtensionObject *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode, c3d_version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode, num_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode,
                     num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode,
                     num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbAlignStnLabelsDlgTemplate, num_labels,
                     BL);
#endif
}
