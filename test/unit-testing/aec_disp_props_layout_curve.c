// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_LAYOUT_CURVE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_LAYOUT_CURVE *_obj
      = dwg_object_to_AEC_DISP_PROPS_LAYOUT_CURVE (obj);
  Dwg_AECDbDispPropsLayoutCurve *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsLayoutCurve, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsLayoutCurve, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsLayoutCurve, bd40, BD);
#endif
}
