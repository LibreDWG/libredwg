// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPSOURCE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepsource *_obj = dwg_object_to_VIEWREPSOURCE (obj);

  if (!_obj)
    fail ("VIEWREPSOURCE");
#endif
}
