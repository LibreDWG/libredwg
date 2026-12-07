// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPCUTDEFINITION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepcutdefinition *_obj
      = dwg_object_to_VIEWREPCUTDEFINITION (obj);

  if (!_obj)
    fail ("VIEWREPCUTDEFINITION");
#endif
}
