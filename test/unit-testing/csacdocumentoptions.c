// unstable
#define DWG_TYPE DWG_TYPE_CSACDOCUMENTOPTIONS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL data_size;
  BITCODE_TF data;

  dwg_obj_csacdocumentoptions *_obj = dwg_object_to_CSACDOCUMENTOPTIONS (obj);

  CHK_ENTITY_TYPE (_obj, CSACDOCUMENTOPTIONS, data_size, BL);
  CHK_ENTITY_BINARY (_obj, CSACDOCUMENTOPTIONS, data, data_size);
  // the property stream starts with its name
  if (data && data_size > 9 && memcmp (data, "R2VSetup", 9))
    fail ("CSACDOCUMENTOPTIONS.data %.9s", data);
}
