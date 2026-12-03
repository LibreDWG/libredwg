// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_CLIP_VOLUME
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_CLIP_VOLUME *_obj = dwg_object_to_AEC_CLIP_VOLUME (obj);
  Dwg_AECDbClipVol *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbClipVol, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbClipVol, version, BS, 80);
#endif
}
