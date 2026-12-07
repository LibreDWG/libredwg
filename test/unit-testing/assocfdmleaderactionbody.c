// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCFDMLEADERACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCFDMLEADERACTIONBODY_fields;
  int i;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocfdmleaderactionbody *_obj
      = dwg_object_to_ASSOCFDMLEADERACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCFDMLEADERACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCFDMLEADERACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCFDMLEADERACTIONBODY, mleader);
  CHK_ENTITY_TYPE (_obj, ASSOCFDMLEADERACTIONBODY, num_ids, BLL);
  CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCFDMLEADERACTIONBODY, ids, (int)num_ids,
                          BLL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCFDMLEADERACTIONBODY, bind_tag);

#endif
}
