// unstable
#define DWG_TYPE DWG_TYPE_IDWSTREAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL class_version;
  BITCODE_BL data_size;
  BITCODE_TF data;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_idwstream *_obj = dwg_object_to_IDWSTREAM (obj);

  CHK_ENTITY_TYPE (_obj, IDWSTREAM, class_version, BL);
  CHK_ENTITY_MAX (_obj, IDWSTREAM, class_version, BL, 1);
  CHK_ENTITY_TYPE (_obj, IDWSTREAM, data_size, BL);
  CHK_ENTITY_BINARY (_obj, IDWSTREAM, data, data_size);
}
