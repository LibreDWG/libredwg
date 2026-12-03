// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_BDG_ELEVLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_BDG_ELEVLINE *_obj = dwg_object_to_AEC_BDG_ELEVLINE (obj);
  Dwg_AECDbBdgElevLine *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbClipVol, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbClipVol, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbBdgElevLine, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbBdgElevLine, version, BS, 80);
#endif
}
