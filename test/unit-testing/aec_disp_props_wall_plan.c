// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_WALL_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_WALL_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_WALL_PLAN (obj);
  Dwg_AECDbDispPropsWallPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsWall, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsWall, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWallPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallPlan, cut_plane, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallPlan, num_miter_draw_for_comp,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallPlan, num_miter_draw_for_comp_2,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallPlan, miter_draw_for_comp_size,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallPlan, flags, BS);
#endif
}
