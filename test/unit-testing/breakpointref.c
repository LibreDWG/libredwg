// unstable
#define DWG_TYPE DWG_TYPE_BREAKPOINTREF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS point_type;
  BITCODE_BS unknown72;
  BITCODE_BLd line_index;
  BITCODE_3BD break_point;
  BITCODE_3BD break_point2;
  BITCODE_BL num_ids;
  BITCODE_H *ids;
  BITCODE_BL subent_type;
  BITCODE_BL subent_index;
  BITCODE_BL unknown3;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_breakpointref *_obj = dwg_object_to_BREAKPOINTREF (obj);

  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, point_type, BS);
  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, unknown72, BS);
  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, line_index, BLd);
  CHK_ENTITY_3RD (_obj, BREAKPOINTREF, break_point);
  CHK_ENTITY_3RD (_obj, BREAKPOINTREF, break_point2);
  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, num_ids, BL);
  CHK_ENTITY_HV (_obj, BREAKPOINTREF, ids, num_ids);
  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, subent_type, BL);
  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, subent_index, BL);
  CHK_ENTITY_TYPE (_obj, BREAKPOINTREF, unknown3, BL);
}
