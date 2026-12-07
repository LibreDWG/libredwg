// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  BITCODE_BS class_version;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_associmpliedsurfaceorsolidactionbody *_obj
      = dwg_object_to_ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY, aab_version,
                   BL);
  CHK_ENTITY_TYPE (_obj, ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY, class_version,
                   BS);
}
