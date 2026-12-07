// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCBENDNODEACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCFDMLEADERACTIONBODY_fields;
  int i;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocbendnodeactionbody *_obj
      = dwg_object_to_ASSOCBENDNODEACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCBENDNODEACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBENDNODEACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCBENDNODEACTIONBODY, mleader);
  CHK_ENTITY_TYPE (_obj, ASSOCBENDNODEACTIONBODY, num_ids, BLL);
  CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCBENDNODEACTIONBODY, ids, (int)num_ids,
                          BLL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCBENDNODEACTIONBODY, bind_tag);

#endif
}
