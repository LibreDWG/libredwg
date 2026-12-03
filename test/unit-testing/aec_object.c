// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_OBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_OBJECT *_obj = dwg_object_to_AEC_OBJECT (obj);
  Dwg_AECDbObject *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECDbObject, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbObject, version, BS, 80);
#endif
}
