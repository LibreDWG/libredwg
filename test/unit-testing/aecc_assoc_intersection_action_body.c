// unstable
#define DWG_TYPE DWG_TYPE_AECC_ASSOC_INTERSECTION_ACTION_BODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_BL aab_version;
  BITCODE_BS c3d_version;
  // AeccDbAssocIntersection
  BITCODE_H intersection;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_aecc_assoc_intersection_action_body *_obj
      = dwg_object_to_AECC_ASSOC_INTERSECTION_ACTION_BODY (obj);

  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_INTERSECTION_ACTION_BODY, aab_version, BL);
  CHK_ENTITY_MAX (_obj, AECC_ASSOC_INTERSECTION_ACTION_BODY, aab_version, BL,
                  2);
  // the version of the vertical: at least 127
  CHK_ENTITY_TYPE (_obj, AECC_ASSOC_INTERSECTION_ACTION_BODY, c3d_version, BS);
  if (c3d_version < 127)
    fail ("AECC_ASSOC_INTERSECTION_ACTION_BODY.c3d_version %u",
          (unsigned)c3d_version);
  CHK_ENTITY_H (_obj, AECC_ASSOC_INTERSECTION_ACTION_BODY, intersection);
  if (!intersection)
    fail ("AECC_ASSOC_INTERSECTION_ACTION_BODY.intersection");
}
