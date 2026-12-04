// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBELLIPSERES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBELLIPSERES *_obj = dwg_object_to_ACDBELLIPSERES (obj);
  Dwg_AcDbEllipseResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
#endif
}
