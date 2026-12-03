// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN (obj);
  Dwg_AECDbDispPropsGridAssemblyPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsGridAssemblyPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsGridAssemblyPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsGridAssemblyPlan, flags, BS);
#endif
}
