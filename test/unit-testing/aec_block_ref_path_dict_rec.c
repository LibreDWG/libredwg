// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_BLOCK_REF_PATH_DICT_REC
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_BLOCK_REF_PATH_DICT_REC *_obj
      = dwg_object_to_AEC_BLOCK_REF_PATH_DICT_REC (obj);
  Dwg_AECDbBlockRefPathDictRec *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbBlockRefPathDictRec, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbBlockRefPathDictRec, version, BS, 80);
#endif
}
