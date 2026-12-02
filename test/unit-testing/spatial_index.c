// unstable
#define DWG_TYPE DWG_TYPE_SPATIAL_INDEX
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_TIMEBLL last_updated;
  BITCODE_2BD maxx_minx, maxy_miny, maxz_minz;
  BITCODE_BL tree_size;
  BITCODE_TF tree_data;
  BITCODE_BL num_hdls;
  BITCODE_RC binary_size;
  BITCODE_TF binary_data;
  BITCODE_H *hdls;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_spatial_index *_obj = dwg_object_to_SPATIAL_INDEX (obj);

  CHK_ENTITY_TIMEBLL (_obj, SPATIAL_INDEX, last_updated);
  CHK_ENTITY_2RD (_obj, SPATIAL_INDEX, maxx_minx);
  CHK_ENTITY_2RD (_obj, SPATIAL_INDEX, maxy_miny);
  CHK_ENTITY_2RD (_obj, SPATIAL_INDEX, maxz_minz);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, tree_size, BL);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, tree_data, TF);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, num_hdls, BL);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, binary_size, RC);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, binary_data, TF);
  CHK_ENTITY_HV (_obj, SPATIAL_INDEX, hdls, num_hdls);
}
