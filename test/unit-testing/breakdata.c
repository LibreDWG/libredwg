// unstable
#define DWG_TYPE DWG_TYPE_BREAKDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS flag;
  BITCODE_BL num_pointrefs;
  Dwg_BREAKDATA_pointref *pointrefs;
  BITCODE_H dimref;
  BITCODE_H *ids;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_breakdata *_obj = dwg_object_to_BREAKDATA (obj);

  CHK_ENTITY_TYPE (_obj, BREAKDATA, flag, BS);
  CHK_ENTITY_TYPE (_obj, BREAKDATA, num_pointrefs, BL);
  CHK_ENTITY_H (_obj, BREAKDATA, dimref);
  if (!dwg_dynapi_entity_value (_obj, "BREAKDATA", "pointrefs", &pointrefs,
                                NULL))
    fail ("BREAKDATA.pointrefs");
  for (BITCODE_BL i = 0; i < num_pointrefs; i++)
    {
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, class_version, BL);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, minor_version, BL);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, point_type, BS);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, unknown72, BS);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, line_index, BLd);
      CHK_SUBCLASS_3RD (pointrefs[i], BREAKDATA_pointref, break_point);
      CHK_SUBCLASS_3RD (pointrefs[i], BREAKDATA_pointref, break_point2);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, num_ids, BL);
      CHK_SUBCLASS_HV (pointrefs[i], BREAKDATA_pointref, ids,
                       pointrefs[i].num_ids);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, subent_type, BL);
      CHK_SUBCLASS_TYPE (pointrefs[i], BREAKDATA_pointref, subent_index, BL);
    }
}
