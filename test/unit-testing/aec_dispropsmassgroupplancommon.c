// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPROPSMASSGROUPPLANCOMMON
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPROPSMASSGROUPPLANCOMMON *_obj
      = dwg_object_to_AEC_DISPROPSMASSGROUPPLANCOMMON (obj);
  Dwg_AECDbDispPropsMassGroupPlanCommon *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsMassGroup, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsMassGroup, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsMassGroup, marker_size, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsMassGroupPlanCommon, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsMassGroupPlanCommon, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsMassGroupPlanCommon, cut_height,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsMassGroupPlanCommon, unknown_e0,
                     RC);
#endif
}
