// unstable, no coverage
#define DWG_TYPE DWG_TYPE_GEOMAPDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_H geomap;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_geomapdef *_obj = dwg_object_to_GEOMAPDEF (obj);

  CHK_ENTITY_TYPE (_obj, GEOMAPDEF, class_version, BS);
  CHK_ENTITY_H (_obj, GEOMAPDEF, geomap);
}
