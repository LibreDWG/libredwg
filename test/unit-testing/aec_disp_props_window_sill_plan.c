// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_WINDOW_SILL_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_WINDOW_SILL_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_WINDOW_SILL_PLAN (obj);
  Dwg_AECDbDispPropsWindowSillPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowSillPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWindowSillPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowSillPlan, sill_a_extension,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowSillPlan, sill_b_extension,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowSillPlan, sill_a_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowSillPlan, sill_b_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowSillPlan,
                     is_container_cut_plane_used, RC);
#endif
}
