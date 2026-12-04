// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REGION_PERSISTENT_REACTOR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REGION_PERSISTENT_REACTOR *_obj
      = dwg_object_to_AECC_REGION_PERSISTENT_REACTOR (obj);
  Dwg_AECCDbRegionPersistentReactor *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbObject, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbObject, c3d_version, BS, 0x4be);
#endif
}
