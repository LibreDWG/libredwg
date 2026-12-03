// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN *_obj
      = dwg_object_to_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN (obj);
  Dwg_AECDbDispRepCurtainWallLayoutPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepGridAssembly, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepGridAssembly, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepCurtainWallLayout, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepCurtainWallLayout, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepCurtainWallLayoutPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepCurtainWallLayoutPlan, version, BS,
                    80);
#endif
}
