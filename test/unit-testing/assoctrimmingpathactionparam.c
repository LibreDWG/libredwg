// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCTRIMMINGPATHACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONPARAM_fields;
  ASSOCCOMPOUNDACTIONPARAM_fields;
  BITCODE_BL apap_version;
  BITCODE_BS class_version;
  dwg_point_3d proj_vector;
  BITCODE_RC relation;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assoctrimmingpathactionparam *_obj
      = dwg_object_to_ASSOCTRIMMINGPATHACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCTRIMMINGPATHACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, acap_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, bs1, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, num_params, BL);
  CHK_ENTITY_HV (_obj, ASSOCTRIMMINGPATHACTIONPARAM, params, num_params);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, apap_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, class_version, BS);
  CHK_ENTITY_3RD (_obj, ASSOCTRIMMINGPATHACTIONPARAM, proj_vector);
  CHK_ENTITY_TYPE (_obj, ASSOCTRIMMINGPATHACTIONPARAM, relation, RC);
}
