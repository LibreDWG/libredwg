// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCOMP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMCOMP *_obj = dwg_object_to_ACAMCOMP (obj);
  Dwg_AcAmCompImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmCompImpl, unknown_50, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmCompImpl, unknown_54, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmCompImpl, unknown_55, B);
#endif
}
