// unstable
#define DWG_TYPE DWG_TYPE_ASSOCTRIMMINGBODYACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONPARAM_fields;
  BITCODE_BL asdap_class_version;
  BITCODE_H dep;
  BITCODE_BS abap_class_version;
  BITCODE_B has_body;
  BITCODE_BS afap_class_version;
  BITCODE_BL index;
  BITCODE_BS class_version;
  BITCODE_RC relation;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assoctrimmingbodyactionparam *_obj
      = dwg_object_to_ASSOCTRIMMINGBODYACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCTRIMMINGBODYACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, asdap_class_version,
                   BL);
  CHK_ENTITY_H (_obj, ASSOCTRIMMINGBODYACTIONPARAM, dep);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, abap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, has_body, B);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, afap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, index, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGBODYACTIONPARAM, relation, RC);
}
