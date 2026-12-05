// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIDINTERNALVERSION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL version;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Object_ACIDINTERNALVERSION *_obj
      = dwg_object_to_ACIDINTERNALVERSION (obj);

  CHK_ENTITY_TYPE (_obj, ACIDINTERNALVERSION, version, BL);
  CHK_ENTITY_MAX (_obj, ACIDINTERNALVERSION, version, BL, 10);
#endif
}
