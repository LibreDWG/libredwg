// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS *_obj = dwg_object_to_AEC_DISP_PROPS (obj);
  Dwg_AECDbDispProps *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispProps, version, BS, 80);
#endif
}
