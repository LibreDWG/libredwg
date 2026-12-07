// unstable
#define DWG_TYPE DWG_TYPE_IDWVERSION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL version;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_idwversion *_obj = dwg_object_to_IDWVERSION (obj);

  CHK_ENTITY_TYPE (_obj, IDWVERSION, version, BL);
  CHK_ENTITY_MAX (_obj, IDWVERSION, version, BL, 1);
}
