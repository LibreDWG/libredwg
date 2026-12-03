// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_WINDOW_PLAN_50
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_WINDOW_PLAN_50 *_obj
      = dwg_object_to_AEC_DISP_PROPS_WINDOW_PLAN_50 (obj);
  Dwg_AECDbDispPropsWindowPlan50 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsOpeningBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispPropsOpeningBase, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsOpeningBase,
                     is_container_cut_plane_used, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsWindow, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsWindow, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsWindow, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowPlan50, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWindowPlan50, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowPlan50, frame_display_type,
                     RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindowPlan50, frame_offset, BD);
#endif
}
