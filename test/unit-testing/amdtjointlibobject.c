// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTJOINTLIBOBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTJOINTLIBOBJECT *_obj = dwg_object_to_AMDTJOINTLIBOBJECT (obj);
  Dwg_AmdtJointLibObjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtSymbolLibObjectImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtJointLibObjectImpl, is_default, B);
#endif
}
