// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100 *_obj
      = dwg_object_to_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100 (obj);
  Dwg_AECDbDispRepCurtainWallLayoutPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepGridAssembly, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepGridAssembly, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepCurtainWallLayout, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepCurtainWallLayout, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepCurtainWallLayoutPlan, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepCurtainWallLayoutPlan, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepCurtainWallLayoutPlan100, version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepCurtainWallLayoutPlan100, version, BS,
                    80);
#endif
}
