// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ASSOC_ACTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  // ASSOCACTION
  BITCODE_BS class_version;
  BITCODE_BL geometry_status;
  BITCODE_H owningnetwork;
  BITCODE_H actionbody;
  BITCODE_BL action_index;
  BITCODE_BL max_assoc_dep_index;
  BITCODE_BL num_deps;
  BITCODE_BL num_owned_params;
  BITCODE_H *owned_params;
  BITCODE_BL num_values;
  Dwg_VALUEPARAM *values;
  // AeccDbAssocAction
  BITCODE_BS c3d_version;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_aecc_assoc_action *_obj = dwg_object_to_AECC_ASSOC_ACTION (obj);

  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, class_version, BS);
  CHK_ENTITY_MAX (_obj, AECC_ASSOC_ACTION, class_version, BS, 2);
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, geometry_status, BL);
  CHK_ENTITY_MAX (_obj, AECC_ASSOC_ACTION, geometry_status, BL, 10);
  CHK_ENTITY_H (_obj, AECC_ASSOC_ACTION, owningnetwork);
  CHK_ENTITY_H (_obj, AECC_ASSOC_ACTION, actionbody);
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, action_index, BL);
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, max_assoc_dep_index, BL);
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, num_deps, BL);
  for (unsigned i = 0; i < num_deps; i++)
    {
      CHK_SUBCLASS_TYPE (_obj->deps[i], ASSOCACTION_Deps, is_owned, B);
      CHK_SUBCLASS_H (_obj->deps[i], ASSOCACTION_Deps, dep);
    }
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, num_owned_params, BL);
  CHK_ENTITY_HV (_obj, AECC_ASSOC_ACTION, owned_params, num_owned_params);
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, num_values, BL);
  CHK_VALUEPARAM (num_values, values);
  // the version of the vertical: at least 127
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_ACTION, c3d_version, BS);
  if (c3d_version < 127)
    fail ("AECC_ASSOC_ACTION.c3d_version %u", (unsigned)c3d_version);
#endif
}
