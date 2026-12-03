// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN (obj);
  Dwg_AECDbDispPropsDoorThresholdSymbolPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdSymbolPlan, version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsDoorThresholdSymbolPlan, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdSymbolPlan,
                     threshold_symbol, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdSymbolPlan,
                     symbol_constant_x, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdSymbolPlan,
                     symbol_constant_y, BD);
#endif
}
