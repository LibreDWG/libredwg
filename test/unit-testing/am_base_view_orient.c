// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_BASE_VIEW_ORIENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_BASE_VIEW_ORIENT *_obj
      = dwg_object_to_AM_BASE_VIEW_ORIENT (obj);
  Dwg_AcDmBaseViewOrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmBaseViewOrImpl, unknown_118, RC);
#endif
}
