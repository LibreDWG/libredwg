// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_SLICE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_SLICE *_obj = dwg_object_to_AEC_SLICE (obj);
  Dwg_AECDbSlice *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbSlice, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbSlice, version, BS, 80);
#endif
}
