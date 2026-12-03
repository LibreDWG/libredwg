// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPCURTAINWALLUNITPLAN50
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPCURTAINWALLUNITPLAN50 *_obj
      = dwg_object_to_AEC_AECDBDISPREPCURTAINWALLUNITPLAN50 (obj);
  Dwg_AECDbDispRepCurtainWallUnitPlan50 *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepGridAssembly, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepGridAssembly, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepCurtainWallUnit, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepCurtainWallUnit, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepCurtainWallUnitPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepCurtainWallUnitPlan, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepCurtainWallUnitPlan50, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepCurtainWallUnitPlan50, version, BS,
                    80);
#endif
}
