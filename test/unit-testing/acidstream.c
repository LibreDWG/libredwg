// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIDSTREAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL class_version;
  BITCODE_BL data_size;
  BITCODE_TF data;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Object_ACIDSTREAM *_obj = dwg_object_to_ACIDSTREAM (obj);

  CHK_ENTITY_TYPE (_obj, ACIDSTREAM, class_version, BL);
  CHK_ENTITY_MAX (_obj, ACIDSTREAM, class_version, BL, 1);
  CHK_ENTITY_TYPE (_obj, ACIDSTREAM, data_size, BL);
  CHK_ENTITY_BINARY (_obj, ACIDSTREAM, data, data_size);
#endif
}
