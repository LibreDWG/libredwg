// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_ROPS_RAILING_PLAN_COMMON
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_ROPS_RAILING_PLAN_COMMON *_obj
      = dwg_object_to_AEC_DISP_ROPS_RAILING_PLAN_COMMON (obj);
  Dwg_AECDbDispPropsRailingPlanCommon *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsRailingPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsRailingPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsRailingPlan, elevation, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsRailingPlan, distance, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsRailingPlan, angle, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsRailingPlan,
                     is_disable_custom_profiles, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlanCommon, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsRailingPlanCommon, version, BS, 80);
#endif
}
