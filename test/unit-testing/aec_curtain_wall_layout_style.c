// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_CURTAIN_WALL_LAYOUT_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_CURTAIN_WALL_LAYOUT_STYLE *_obj
      = dwg_object_to_AEC_CURTAIN_WALL_LAYOUT_STYLE (obj);
  Dwg_AECDbCurtainWallLayoutStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbGridAssemblyStyle, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbGridAssemblyStyle, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbCurtainWallLayoutStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbCurtainWallLayoutStyle, version, BS, 80);
#endif
}
