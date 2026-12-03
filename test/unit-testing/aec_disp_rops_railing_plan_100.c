// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_ROPS_RAILING_PLAN_100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_ROPS_RAILING_PLAN_100 *_obj
      = dwg_object_to_AEC_DISP_ROPS_RAILING_PLAN_100 (obj);
  Dwg_AECDbDispPropsRailingPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsRailingPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispPropsRailingPlan, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsRailingPlan, elevation, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsRailingPlan, distance, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsRailingPlan, angle, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsRailingPlan,
                     is_disable_custom_profiles, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsRailingPlanCommon, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsRailingPlanCommon, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsRailingPlan100, version, BS, 80);
#endif
}
