// DEBUGGING
#define DWG_TYPE DWG_TYPE_NEWSTDPARTPARLIST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_NEWSTDPARTPARLIST *_obj = dwg_object_to_NEWSTDPARTPARLIST (obj);
  Dwg_AmgNewParListFiler *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmgNewParListFiler, class_version, BL);
#endif
}
