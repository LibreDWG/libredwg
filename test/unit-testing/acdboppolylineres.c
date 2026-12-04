// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBOPPOLYLINERES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBOPPOLYLINERES *_obj = dwg_object_to_ACDBOPPOLYLINERES (obj);
  Dwg_AcDbOpPolylineResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
#endif
}
