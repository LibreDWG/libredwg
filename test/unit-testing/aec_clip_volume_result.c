// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_CLIP_VOLUME_RESULT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_CLIP_VOLUME_RESULT *_obj
      = dwg_object_to_AEC_CLIP_VOLUME_RESULT (obj);
  Dwg_AECDbClipVolRes *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbClipVolRes, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbClipVolRes, version, BS, 80);
#endif
}
