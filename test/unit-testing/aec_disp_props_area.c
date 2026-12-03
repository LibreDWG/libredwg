// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_AREA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_AREA *_obj
      = dwg_object_to_AEC_DISP_PROPS_AREA (obj);
  Dwg_AECDbDispPropsArea *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsProfileBased, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsProfileBased, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsProfileBased, bd40, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsArea, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsArea, version, BS, 80);
#endif
}
