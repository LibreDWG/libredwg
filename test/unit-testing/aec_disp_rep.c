// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP *_obj = dwg_object_to_AEC_DISP_REP (obj);
  Dwg_AECDbDispRep *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRep, is_background, B);
#endif
}
