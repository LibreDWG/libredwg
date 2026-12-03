// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_GEO
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_GEO *_obj = dwg_object_to_AEC_GEO (obj);
  Dwg_AECDbGeo *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbGeo, version, BS, 80);
#endif
}
