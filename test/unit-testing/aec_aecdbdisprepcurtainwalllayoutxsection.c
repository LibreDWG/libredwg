// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION *_obj
      = dwg_object_to_AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION (obj);
  Dwg_AECDbDispRepCurtainWallLayoutXSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepGridAssembly, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepGridAssembly, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepCurtainWallLayout, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepCurtainWallLayout, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepCurtainWallLayoutXSection, version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepCurtainWallLayoutXSection, version, BS,
                    80);
#endif
}
