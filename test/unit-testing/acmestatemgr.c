// unstable
#define DWG_TYPE DWG_TYPE_ACMESTATEMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_RC major_version;
  BITCODE_RC minor_version;
  BITCODE_RC corrective_version;
  BITCODE_BS schema_version;
  BITCODE_BS state;
  BITCODE_BS unknown_1a;
  BITCODE_BS part_count;
  BITCODE_BS comp_count;

  dwg_obj_acmestatemgr *_obj = dwg_object_to_ACMESTATEMGR (obj);

  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, major_version, RC);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, minor_version, RC);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, corrective_version, RC);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, schema_version, BS);
  // AutoCAD Mechanical 2004 has major version 5
  if (major_version < 5)
    fail ("ACMESTATEMGR.major_version %u", (unsigned)major_version);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, state, BS);
  CHK_ENTITY_MAX (_obj, ACMESTATEMGR, state, BS, 2);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, unknown_1a, BS);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, part_count, BS);
  CHK_ENTITY_TYPE (_obj, ACMESTATEMGR, comp_count, BS);
}
