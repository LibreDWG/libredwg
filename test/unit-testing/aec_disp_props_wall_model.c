// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_WALL_MODEL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_WALL_MODEL *_obj
      = dwg_object_to_AEC_DISP_PROPS_WALL_MODEL (obj);
  Dwg_AECDbDispPropsWallModel *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsWall, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsWall, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallModel, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWallModel, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallModel,
                     is_display_opening_endcaps, B);
#endif
}
