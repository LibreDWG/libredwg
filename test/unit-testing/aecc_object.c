// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_OBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_OBJECT *_obj = dwg_object_to_AECC_OBJECT (obj);
  Dwg_AECCDbObject *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbObject, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbObject, c3d_version, BS, 0x4be);
#endif
}
