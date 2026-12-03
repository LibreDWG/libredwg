// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING *_obj
      = dwg_object_to_AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING (obj);
  Dwg_AECDbDispPropsStairPlanOverlapping *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsStairPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, cutplane_elevation,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, cutplane_distance,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, cutplane_angle, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, arrow_size, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, arrow_offset, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, break_mark_type, BS);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan,
                     is_stair_line_for_each_filight, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, path_shape, BS);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, path_applied_to, BS);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsStairPlan, standart_arrow, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlanOverlapping, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsStairPlanOverlapping, version, BS,
                    80);
#endif
}
