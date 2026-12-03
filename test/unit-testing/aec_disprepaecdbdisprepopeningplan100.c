// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPREPAECDBDISPREPOPENINGPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGPLAN100 *_obj
      = dwg_object_to_AEC_DISPREPAECDBDISPREPOPENINGPLAN100 (obj);
  Dwg_AECDbDispRepOpeningPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base.base, AECDbObject,
                     version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base.base, AECDbObject,
                    version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbDictRecord,
                     version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbDictRecord,
                    version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDispRep, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDispRep,
                     is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRepOpeningBase,
                     version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRepOpeningBase, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepOpening, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepOpening, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepOpeningPlanCommon, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepOpeningPlanCommon, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepOpeningPlanCommonHatched, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepOpeningPlanCommonHatched, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepOpeningPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepOpeningPlan100, version, BS, 80);
#endif
}
