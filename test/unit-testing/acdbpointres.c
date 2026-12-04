// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBPOINTRES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBPOINTRES *_obj = dwg_object_to_ACDBPOINTRES (obj);
  Dwg_AcDbPointResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeObjectImpl, flags, RC);
#endif
}
