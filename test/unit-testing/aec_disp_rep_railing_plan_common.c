// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_RAILING_PLAN_COMMON
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_RAILING_PLAN_COMMON *_obj
      = dwg_object_to_AEC_DISP_REP_RAILING_PLAN_COMMON (obj);
  Dwg_AECDbDispRepRailingPlanCommon *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepRailing, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepRailing, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepRailingPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepRailingPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepRailingPlanCommon, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepRailingPlanCommon, version, BS, 80);
#endif
}
