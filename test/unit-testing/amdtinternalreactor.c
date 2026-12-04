// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTINTERNALREACTOR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTINTERNALREACTOR *_obj
      = dwg_object_to_AMDTINTERNALREACTOR (obj);
  Dwg_AmdtInternalReactor *aec = &_obj->am;

#endif
}
