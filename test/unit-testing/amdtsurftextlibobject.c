// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTSURFTEXTLIBOBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTSURFTEXTLIBOBJECT *_obj
      = dwg_object_to_AMDTSURFTEXTLIBOBJECT (obj);
  Dwg_AmdtSurfTextLibObjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtSymbolLibObjectImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtSurfTextLibObjectImpl, is_default, B);
#endif
}
