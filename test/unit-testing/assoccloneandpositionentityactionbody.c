// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCCLONEANDPOSITIONENTITYACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  BITCODE_BS position_version, class_version;
  BITCODE_BL num_positioned_entity_deps, num_source_entity_deps;
  BITCODE_H *positioned_entity_deps, *source_entity_deps;
  BITCODE_B is_mirror;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assoccloneandpositionentityactionbody *_obj
      = dwg_object_to_ASSOCCLONEANDPOSITIONENTITYACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY, aab_version,
                   BL);
  CHK_ENTITY_TYPE (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY,
                   position_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY,
                   num_positioned_entity_deps, BL);
  CHK_ENTITY_HV (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY,
                 positioned_entity_deps, num_positioned_entity_deps);
  CHK_ENTITY_TYPE (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY, is_mirror, B);
  CHK_ENTITY_TYPE (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY, class_version,
                   BS);
  CHK_ENTITY_TYPE (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY,
                   num_source_entity_deps, BL);
  CHK_ENTITY_HV (_obj, ASSOCCLONEANDPOSITIONENTITYACTIONBODY,
                 source_entity_deps, num_source_entity_deps);
}
