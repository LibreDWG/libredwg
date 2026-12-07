// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPORIENTATION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  dwg_point_3d eye, target, up_vector;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewreporientation *_obj = dwg_object_to_VIEWREPORIENTATION (obj);

  CHK_ENTITY_3RD (_obj, VIEWREPORIENTATION, eye);
  CHK_ENTITY_3RD (_obj, VIEWREPORIENTATION, target);
  CHK_ENTITY_3RD (_obj, VIEWREPORIENTATION, up_vector);
#endif
}
