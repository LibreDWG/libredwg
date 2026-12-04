// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_DWG_VIEWPORT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_DWG_VIEWPORT *_obj = dwg_object_to_AM_DWG_VIEWPORT (obj);
  Dwg_AcDmViewportImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmViewportImpl, unknown_58, RC);
#endif
}
