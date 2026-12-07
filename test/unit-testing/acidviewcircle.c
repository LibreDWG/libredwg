// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ACIDVIEWCIRCLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_H viewport;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_acidviewcircle *_obj = dwg_object_to_ACIDVIEWCIRCLE (obj);

  CHK_ENTITY_H (_obj, ACIDVIEWCIRCLE, viewport);
}
