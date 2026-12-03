// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPWALLPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPWALLPLAN100 *_obj
      = dwg_object_to_AEC_AECDBDISPREPWALLPLAN100 (obj);
  Dwg_AECDbDispRepWallPlan100 *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepWall, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepWall, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepWallPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepWallPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepWallPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepWallPlan100, version, BS, 80);
#endif
}
