// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCBENDTABLEACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCREFTABLEACTIONBODY_fields;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocbendtableactionbody *_obj
      = dwg_object_to_ASSOCBENDTABLEACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCBENDTABLEACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBENDTABLEACTIONBODY, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCBENDTABLEACTIONBODY, table);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCBENDTABLEACTIONBODY, name);

#endif
}
