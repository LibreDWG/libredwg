// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_STAIR_WINDER_TYPE_SINGLE_POINT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_STAIR_WINDER_TYPE_SINGLE_POINT *_obj
      = dwg_object_to_AEC_STAIR_WINDER_TYPE_SINGLE_POINT (obj);
  Dwg_AECDbStairWinderTypeSinglePoint *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbStairWinderType, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbStairWinderType, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbStairWinderType, bs70, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbStairWinderTypeSinglePoint, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbStairWinderTypeSinglePoint, version, BS, 80);
#endif
}
