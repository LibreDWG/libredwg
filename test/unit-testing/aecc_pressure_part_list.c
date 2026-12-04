// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_PRESSURE_PART_LIST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_PRESSURE_PART_LIST *_obj
      = dwg_object_to_AECC_PRESSURE_PART_LIST (obj);
  Dwg_AECCDbPressurePartList *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_unknown_refs,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPressurePartList, num_pipe_materials, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPressurePartList, num_fitting_types, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPressurePartList, num_appurtenance_types,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPressurePartList, num_unknown_190, BL);
#endif
}
