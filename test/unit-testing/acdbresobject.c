// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBRESOBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBRESOBJECT *_obj = dwg_object_to_ACDBRESOBJECT (obj);
  Dwg_AcDbResObjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
