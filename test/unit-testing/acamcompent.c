// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCOMPENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACAMCOMPENT *_obj = dwg_object_to_ACAMCOMPENT (obj);
  Dwg_AcAmCompEntImpl *aec = &_obj->am;

#endif
}
