// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_DOOR_PLAN_50
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_DOOR_PLAN_50 *_obj
      = dwg_object_to_AEC_DISP_PROPS_DOOR_PLAN_50 (obj);
  Dwg_AECDbDispPropsDoorPlan50 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispPropsOpeningBase, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispPropsOpeningBase, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispPropsOpeningBase,
                     is_container_cut_plane_used, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsDoor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispPropsDoor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsDoor, unknown_d8, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsDoorPlanGer, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsDoorPlanGer, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsDoorPlanGer, num_bifold_chains,
                     RC);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsDoorPlanGer,
                     num_double_bifold_chains, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorPlan50, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsDoorPlan50, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorPlan50, frame_display_type, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorPlan50, a_extenstion, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorPlan50, b_extenstion, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorPlan50,
                     is_draw_panel_as_single_line, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDoorPlan50, width_extension, BD);
#endif
}
