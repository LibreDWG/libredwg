// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_VARS_AECBCOL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_VARS_AECBCOL *_obj = dwg_object_to_AEC_VARS_AECBCOL (obj);
  Dwg_AECCUDbVarsAeccuCol *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbVars, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbVars, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbVarsAeccuCol, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbVarsAeccuCol, version, BS, 80);
#endif
}
