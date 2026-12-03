// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_WINDOW_PLAN_100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_WINDOW_PLAN_100 *_obj
      = dwg_object_to_AEC_DISP_REP_WINDOW_PLAN_100 (obj);
  Dwg_AECDbDispRepWindowPlan100 *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepOpeningBase, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepOpeningBase, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepWindow, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepWindow, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepWindowPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepWindowPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepWindowPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepWindowPlan100, version, BS, 80);
#endif
}
