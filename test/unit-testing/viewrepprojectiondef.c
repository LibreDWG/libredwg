// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPPROJECTIONDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepprojectiondef *_obj
      = dwg_object_to_VIEWREPPROJECTIONDEF (obj);

  if (!_obj)
    fail ("VIEWREPPROJECTIONDEF");
#endif
}
