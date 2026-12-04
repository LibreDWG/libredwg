// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_ORTHO_VIEW_ORIENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_ORTHO_VIEW_ORIENT *_obj
      = dwg_object_to_AM_ORTHO_VIEW_ORIENT (obj);
  Dwg_AcDmOrthoViewOrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmOrthoViewOrImpl, unknown_d8, RC);
#endif
}
