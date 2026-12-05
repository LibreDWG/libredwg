// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIDVERSION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL version;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Object_ACIDVERSION *_obj = dwg_object_to_ACIDVERSION (obj);

  CHK_ENTITY_TYPE (_obj, ACIDVERSION, version, BL);
  CHK_ENTITY_MAX (_obj, ACIDVERSION, version, BL, 1);
#endif
}
