// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_GREF_AXIS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_GREF_AXIS *_obj = dwg_object_to_AM_GREF_AXIS (obj);
  Dwg_AcDmGrefAxisDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcDmGrefAxisDefImpl, unknown_48, RC);
#endif
}
