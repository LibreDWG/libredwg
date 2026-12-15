// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_PROFILE_REL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECCU_COL_PROFILE_REL *_obj
      = dwg_object_to_AECCU_COL_PROFILE_REL (obj);
  Dwg_AECCUDbColParameter *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColParameter, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColParameter, version, BS, 80);
#endif
}
