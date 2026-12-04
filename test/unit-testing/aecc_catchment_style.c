// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_CATCHMENT_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_CATCHMENT_STYLE *_obj
      = dwg_object_to_AECC_CATCHMENT_STYLE (obj);
  Dwg_AECCDbCatchmentAreaStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_unknown_refs,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCatchmentAreaStyle, unknown_1, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCatchmentAreaStyle, unknown_2, BL);
#endif
}
