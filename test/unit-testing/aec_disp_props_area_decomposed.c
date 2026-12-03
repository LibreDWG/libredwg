// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_AREA_DECOMPOSED
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_AREA_DECOMPOSED *_obj
      = dwg_object_to_AEC_DISP_PROPS_AREA_DECOMPOSED (obj);
  Dwg_AECDbDispPropsAreaDecomposed *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsProfileBased, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsProfileBased, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsProfileBased, bd40, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaDecomposed, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsAreaDecomposed, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaDecomposed, explode_result, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaDecomposed, tag_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaDecomposed, dimension_height,
                     BD);
#endif
}
