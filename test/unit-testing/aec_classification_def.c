// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_CLASSIFICATION_DEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_CLASSIFICATION_DEF *_obj
      = dwg_object_to_AEC_CLASSIFICATION_DEF (obj);
  Dwg_AECDbClassificationDef *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbClassificationDef, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbClassificationDef, version, BS, 80);
#endif
}
