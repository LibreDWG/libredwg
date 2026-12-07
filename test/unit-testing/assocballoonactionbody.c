// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCBALLOONACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  BITCODE_BS class_version;
  BITCODE_H mleader;
  int i;
  BITCODE_BLL num_ids;
  BITCODE_BLL *ids;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocballoonactionbody *_obj
      = dwg_object_to_ASSOCBALLOONACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCBALLOONACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBALLOONACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCBALLOONACTIONBODY, mleader);
  CHK_ENTITY_TYPE (_obj, ASSOCBALLOONACTIONBODY, num_ids, BLL);
  CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCBALLOONACTIONBODY, ids, (int)num_ids,
                          BLL);

#endif
}
