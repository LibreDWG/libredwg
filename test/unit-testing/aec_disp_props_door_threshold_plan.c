// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN (obj);
  Dwg_AECDbDispPropsDoorThresholdPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsDoorThresholdPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdPlan, swing_extension,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdPlan, other_extension,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdPlan, swing_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdPlan, other_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorThresholdPlan,
                     is_container_cut_plane_used, RC);
#endif
}
