// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_OVERRIDE_FILTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_OVERRIDE_FILTER *_obj
      = dwg_object_to_AC_AM_OVERRIDE_FILTER (obj);
  Dwg_AcAmOverrideFilterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmOverrideFilterImpl, unknown_1f8, B);
#endif
}
