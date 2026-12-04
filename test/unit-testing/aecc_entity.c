// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ENTITY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECC_ENTITY *_obj = dwg_object_to_AECC_ENTITY (obj);
  Dwg_AECCDbEntity *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbEntity, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbEntity, c3d_version, BS, 0x4be);
#endif
}
