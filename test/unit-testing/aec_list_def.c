// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_LIST_DEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_LIST_DEF *_obj = dwg_object_to_AEC_LIST_DEF (obj);
  Dwg_AECDbListDefinition *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbClassificationSystemDef, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbClassificationSystemDef, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbListDefinition, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbListDefinition, version, BS, 80);
#endif
}
