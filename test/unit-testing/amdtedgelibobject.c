// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTEDGELIBOBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTEDGELIBOBJECT *_obj = dwg_object_to_AMDTEDGELIBOBJECT (obj);
  Dwg_AmdtEdgeLibObjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtSymbolLibObjectImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtEdgeLibObjectImpl, is_default, B);
#endif
}
