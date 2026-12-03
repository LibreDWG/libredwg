// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_CURTAIN_WALL_LAYOUT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_CURTAIN_WALL_LAYOUT *_obj
      = dwg_object_to_AEC_CURTAIN_WALL_LAYOUT (obj);
  Dwg_AECDbCurtainWallLayout *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbEntity, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbCellLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbCellLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbGridAssembly, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbGridAssembly, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbCurtainWallLayout, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbCurtainWallLayout, version, BS, 80);
#endif
}
