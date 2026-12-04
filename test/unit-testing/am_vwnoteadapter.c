// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_VWNOTEADAPTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_VWNOTEADAPTER *_obj = dwg_object_to_AM_VWNOTEADAPTER (obj);
  Dwg_AcDmViewAnnotAdapterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewAnnotationImpl, unknown_58, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewAnnotationImpl, unknown_59, B);
#endif
}
