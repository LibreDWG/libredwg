// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPORIENTATIONDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewreporientationdef *_obj
      = dwg_object_to_VIEWREPORIENTATIONDEF (obj);

  if (!_obj)
    fail ("VIEWREPORIENTATIONDEF");
#endif
}
