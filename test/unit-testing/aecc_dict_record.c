// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DICT_RECORD
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DICT_RECORD *_obj = dwg_object_to_AECC_DICT_RECORD (obj);
  Dwg_AECCDbDictRecord *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbDictRecord, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbDictRecord, c3d_version, BS, 0x4be);
#endif
}
