// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_STDSIZE_OPENINGS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_STDSIZE_OPENINGS *_obj
      = dwg_object_to_AEC_STDSIZE_OPENINGS (obj);
  Dwg_AECDbStdSizeOpeningList *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbStdSizeOpeningList, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbStdSizeOpeningList, version, BS, 80);
#endif
}
