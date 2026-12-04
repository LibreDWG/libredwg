// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBNURBCURVERES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBNURBCURVERES *_obj = dwg_object_to_ACDBNURBCURVERES (obj);
  Dwg_AcDbNurbCurveResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
#endif
}
