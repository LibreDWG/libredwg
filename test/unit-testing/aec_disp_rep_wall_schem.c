// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_WALL_SCHEM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_WALL_SCHEM *_obj
      = dwg_object_to_AEC_DISP_REP_WALL_SCHEM (obj);
  Dwg_AECDbDispRepWallSchem *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepWall, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepWall, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepWallSchem, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepWallSchem, version, BS, 80);
#endif
}
