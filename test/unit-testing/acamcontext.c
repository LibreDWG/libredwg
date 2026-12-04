// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCONTEXT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMCONTEXT *_obj = dwg_object_to_ACAMCONTEXT (obj);
  Dwg_AcAmContextImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmContextImpl, has_data, BL);
#endif
}
