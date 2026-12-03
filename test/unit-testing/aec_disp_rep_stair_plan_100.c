// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_STAIR_PLAN_100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_STAIR_PLAN_100 *_obj
      = dwg_object_to_AEC_DISP_REP_STAIR_PLAN_100 (obj);
  Dwg_AECDbDispRepStairPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepStair, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepStair, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepStairPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepStairPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepStairPlanCommon, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepStairPlanCommon, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepStairPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepStairPlan100, version, BS, 80);
#endif
}
