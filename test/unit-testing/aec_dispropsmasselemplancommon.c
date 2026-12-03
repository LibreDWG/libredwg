// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPROPSMASSELEMPLANCOMMON
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPROPSMASSELEMPLANCOMMON *_obj
      = dwg_object_to_AEC_DISPROPSMASSELEMPLANCOMMON (obj);
  Dwg_AECDbDispPropsMassElemPlanCommon *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsMassElem, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsMassElem, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsMassElemPlanCommon, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsMassElemPlanCommon, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsMassElemPlanCommon, cut_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsMassElemPlanCommon, unknown_d8, RC);
#endif
}
