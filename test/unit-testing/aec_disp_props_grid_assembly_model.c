// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL *_obj
      = dwg_object_to_AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL (obj);
  Dwg_AECDbDispPropsGridAssemblyModel *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsGridAssemblyModel, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsGridAssemblyModel, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsGridAssemblyModel,
                     is_mitres_at_frame_corners_shown, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsGridAssemblyModel, cell_marker_size,
                     BD);
#endif
}
