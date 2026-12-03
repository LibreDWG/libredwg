// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN (obj);
  Dwg_AECDbDispPropsWindowAssemblySillPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowAssemblySillPlan, version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWindowAssemblySillPlan, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowAssemblySillPlan,
                     sill_a_extension, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowAssemblySillPlan,
                     sill_b_extension, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowAssemblySillPlan,
                     sill_a_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowAssemblySillPlan,
                     sill_b_depth, BD);
#endif
}
