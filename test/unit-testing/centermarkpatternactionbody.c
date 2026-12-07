// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_CENTERMARKPATTERNACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  SMARTCENTERACTIONBODY_fields;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_centermarkpatternactionbody *_obj
      = dwg_object_to_CENTERMARKPATTERNACTIONBODY (obj);

  // ASSOCACTIONBODY
  CHK_ENTITY_TYPE (_obj, CENTERMARKPATTERNACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, CENTERMARKPATTERNACTIONBODY, class_version, BS);
  CHK_ENTITY_MAX (_obj, CENTERMARKPATTERNACTIONBODY, class_version, BS, 0);
#endif
}
