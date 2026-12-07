// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_FUSIONBULLETIN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_fusionbulletin *_obj = dwg_object_to_FUSIONBULLETIN (obj);

  // no fields
  if (!_obj)
    fail ("FUSIONBULLETIN");

#endif
}
