// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ACIDVIEWSPLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_H viewport;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_acidviewspline *_obj = dwg_object_to_ACIDVIEWSPLINE (obj);

  CHK_ENTITY_H (_obj, ACIDVIEWSPLINE, viewport);
}
