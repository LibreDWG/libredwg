// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCCOORDSYSTEMACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONPARAM_fields;
  ASSOCCOMPOUNDACTIONPARAM_fields;
  BITCODE_BS class_version;
  BITCODE_BL i;
  BITCODE_B has_coord_system, has_evaluated_coord_system,
      has_object_coord_system;
  BITCODE_BD *coord_system, *evaluated_coord_system, *object_coord_system;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assoccoordsystemactionparam *_obj
      = dwg_object_to_ASSOCCOORDSYSTEMACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCCOORDSYSTEMACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, acap_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, bs1, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, num_params, BL);
  CHK_ENTITY_HV (_obj, ASSOCCOORDSYSTEMACTIONPARAM, params, num_params);
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, has_coord_system, B);
  if (has_coord_system)
    {
      CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, coord_system,
                              16, BD);
    }
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM,
                   has_evaluated_coord_system, B);
  if (has_evaluated_coord_system)
    {
      CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM,
                              evaluated_coord_system, 16, BD);
    }
  CHK_ENTITY_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM, has_object_coord_system,
                   B);
  if (has_object_coord_system)
    {
      CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCCOORDSYSTEMACTIONPARAM,
                              object_coord_system, 16, BD);
    }
}
