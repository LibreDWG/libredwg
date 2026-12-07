// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCPOSITIONENTITYACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  BITCODE_BS class_version;
  BITCODE_BL num_positioned_entity_deps;
  BITCODE_H *positioned_entity_deps;
  BITCODE_B is_mirror;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assocpositionentityactionbody *_obj
      = dwg_object_to_ASSOCPOSITIONENTITYACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCPOSITIONENTITYACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCPOSITIONENTITYACTIONBODY, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCPOSITIONENTITYACTIONBODY,
                   num_positioned_entity_deps, BL);
  CHK_ENTITY_HV (_obj, ASSOCPOSITIONENTITYACTIONBODY, positioned_entity_deps,
                 num_positioned_entity_deps);
  CHK_ENTITY_TYPE (_obj, ASSOCPOSITIONENTITYACTIONBODY, is_mirror, B);
}
