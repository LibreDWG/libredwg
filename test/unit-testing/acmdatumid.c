// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDATUMID
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACMDATUMID *_obj = dwg_object_to_ACMDATUMID (obj);
  Dwg_AcmDatumId *aec = &_obj->am;

#endif
}
