// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCBENDIDACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCFDMLEADERACTIONBODY_fields;
  int i;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocbendidactionbody *_obj
      = dwg_object_to_ASSOCBENDIDACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCBENDIDACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBENDIDACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCBENDIDACTIONBODY, mleader);
  CHK_ENTITY_TYPE (_obj, ASSOCBENDIDACTIONBODY, num_ids, BLL);
  CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCBENDIDACTIONBODY, ids, (int)num_ids, BLL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCBENDIDACTIONBODY, bind_tag);

#endif
}
