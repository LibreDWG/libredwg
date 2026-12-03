// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ENTITY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_ENTITY *_obj = dwg_object_to_AEC_ENTITY (obj);
  Dwg_AECDbEntity *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbEntity, version, BS, 80);
#endif
}
