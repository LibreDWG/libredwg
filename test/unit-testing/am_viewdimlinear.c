// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_VIEWDIMLINEAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_VIEWDIMLINEAR *_obj = dwg_object_to_AM_VIEWDIMLINEAR (obj);
  Dwg_AcDmViewDimLinear *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewDimImpl, unknown_50, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewDimImpl, unknown_51, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewDimImpl, unknown_70, B);
#endif
}
