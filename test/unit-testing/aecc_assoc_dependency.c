// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ASSOC_DEPENDENCY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error, isnew;
  Dwg_Object_ASSOCDEPENDENCY assocdep;
  // AeccDbAssocDependency
  BITCODE_BS c3d_version;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_aecc_assoc_dependency *_obj
      = dwg_object_to_AECC_ASSOC_DEPENDENCY (obj);

  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, class_version, BS);
  CHK_SUBCLASS_MAX (_obj->assocdep, ASSOCDEPENDENCY, class_version, BS, 3);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, status, BL);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, is_read_dep, B);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, is_write_dep, B);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, is_attached_to_object,
                     B);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY,
                     is_delegating_to_owning_action, B);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, order, BLd);
  CHK_SUBCLASS_H (_obj->assocdep, ASSOCDEPENDENCY, dep_on);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, has_name, B);
  CHK_SUBCLASS_UTF8TEXT (_obj->assocdep, ASSOCDEPENDENCY, name);
  CHK_SUBCLASS_TYPE (_obj->assocdep, ASSOCDEPENDENCY, depbodyid, BLd);
  CHK_SUBCLASS_H (_obj->assocdep, ASSOCDEPENDENCY, readdep);
  CHK_SUBCLASS_H (_obj->assocdep, ASSOCDEPENDENCY, dep_body);
  CHK_SUBCLASS_H (_obj->assocdep, ASSOCDEPENDENCY, node);
  // the version of the vertical: at least 127
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_DEPENDENCY, c3d_version, BS);
  if (c3d_version < 127)
    fail ("AECC_ASSOC_DEPENDENCY.c3d_version %u", (unsigned)c3d_version);
#endif
}
