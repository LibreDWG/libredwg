// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_SPACE_DECOMPOSED
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_SPACE_DECOMPOSED *_obj
      = dwg_object_to_AEC_DISP_PROPS_SPACE_DECOMPOSED (obj);
  Dwg_AECDbDispPropsSpaceDecomposed *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsSpaceDecomposed, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsSpaceDecomposed, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsSpaceDecomposed, explode_result, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsSpaceDecomposed, tag_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsSpaceDecomposed, dimension_height,
                     BD);
#endif
}
