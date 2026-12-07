// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCPARTSLISTACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCREFTABLEACTIONBODY_fields;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocpartslistactionbody *_obj
      = dwg_object_to_ASSOCPARTSLISTACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCPARTSLISTACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCPARTSLISTACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCPARTSLISTACTIONBODY, table);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCPARTSLISTACTIONBODY, name);

#endif
}
