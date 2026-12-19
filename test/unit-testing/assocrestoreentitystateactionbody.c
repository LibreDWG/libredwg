#define DWG_TYPE DWG_TYPE_ASSOCRESTOREENTITYSTATEACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  BITCODE_BL class_version;
  BITCODE_H backup_entity;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assocrestoreentitystateactionbody *_obj
      = dwg_object_to_ASSOCRESTOREENTITYSTATEACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCRESTOREENTITYSTATEACTIONBODY, aab_version, BL);
  CHK_ENTITY_MAX (_obj, ASSOCRESTOREENTITYSTATEACTIONBODY, aab_version, BL, 2);
  CHK_ENTITY_TYPE (_obj, ASSOCRESTOREENTITYSTATEACTIONBODY, class_version, BL);
  if (class_version != 0)
    fail ("ASSOCRESTOREENTITYSTATEACTIONBODY.class_version %u != 0",
          (unsigned)class_version);
  CHK_ENTITY_H (_obj, ASSOCRESTOREENTITYSTATEACTIONBODY, backup_entity);
  // test-data/2018/assocrestoreentitystateactionbody.dwg: a LINE
  if (!backup_entity || backup_entity->absolute_ref != 0x18B)
    fail ("ASSOCRESTOREENTITYSTATEACTIONBODY.backup_entity != 18B");
}
