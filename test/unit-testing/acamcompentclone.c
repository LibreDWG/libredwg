// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCOMPENTCLONE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACAMCOMPENTCLONE *_obj = dwg_object_to_ACAMCOMPENTCLONE (obj);
  Dwg_AcAmCompEntCloneImpl *aec = &_obj->am;

#endif
}
