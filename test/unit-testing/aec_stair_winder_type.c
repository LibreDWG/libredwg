// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_STAIR_WINDER_TYPE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_STAIR_WINDER_TYPE *_obj
      = dwg_object_to_AEC_STAIR_WINDER_TYPE (obj);
  Dwg_AECDbStairWinderType *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbStairWinderType, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbStairWinderType, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbStairWinderType, bs70, BS);
#endif
}
