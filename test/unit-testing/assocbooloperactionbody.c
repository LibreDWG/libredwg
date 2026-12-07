// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCBOOLOPERACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  BITCODE_BS class_version;
  BITCODE_BL bool_oper_type, num_set0, num_set1;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assocbooloperactionbody *_obj
      = dwg_object_to_ASSOCBOOLOPERACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCBOOLOPERACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBOOLOPERACTIONBODY, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCBOOLOPERACTIONBODY, bool_oper_type, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBOOLOPERACTIONBODY, num_set0, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBOOLOPERACTIONBODY, num_set1, BL);
}
