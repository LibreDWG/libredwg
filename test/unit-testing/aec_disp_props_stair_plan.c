// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_STAIR_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_STAIR_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_STAIR_PLAN (obj);
  Dwg_AECDbDispPropsStairPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsStairPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, cutplane_elevation, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, cutplane_distance, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, cutplane_angle, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, arrow_size, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, arrow_offset, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, break_mark_type, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan,
                     is_stair_line_for_each_filight, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, path_shape, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, path_applied_to, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsStairPlan, standart_arrow, B);
#endif
}
