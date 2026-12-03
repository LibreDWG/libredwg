// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_RAILING_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_RAILING_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_RAILING_PLAN (obj);
  Dwg_AECDbDispPropsRailingPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsRailingPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlan, elevation, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlan, distance, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlan, angle, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsRailingPlan,
                     is_disable_custom_profiles, RC);
#endif
}
