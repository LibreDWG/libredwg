// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_VOLUME_LAYOUT_TOOL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_VOLUME_LAYOUT_TOOL *_obj
      = dwg_object_to_AEC_VOLUME_LAYOUT_TOOL (obj);
  Dwg_AECDbVolumeLayoutTool *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbCellLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbCellLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVolumeLayoutTool, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbVolumeLayoutTool, version, BS, 80);
#endif
}
