// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCREFTABLEACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCREFTABLEACTIONBODY_fields;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocreftableactionbody *_obj
      = dwg_object_to_ASSOCREFTABLEACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCREFTABLEACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCREFTABLEACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCREFTABLEACTIONBODY, table);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCREFTABLEACTIONBODY, name);

#endif
}
