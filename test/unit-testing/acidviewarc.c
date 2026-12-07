// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ACIDVIEWARC
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_H viewport;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_acidviewarc *_obj = dwg_object_to_ACIDVIEWARC (obj);

  CHK_ENTITY_H (_obj, ACIDVIEWARC, viewport);
}
