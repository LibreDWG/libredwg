// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_SMARTCENTERACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  SMARTCENTERACTIONBODY_fields;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_smartcenteractionbody *_obj
      = dwg_object_to_SMARTCENTERACTIONBODY (obj);

  // ASSOCACTIONBODY
  CHK_ENTITY_TYPE (_obj, SMARTCENTERACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, SMARTCENTERACTIONBODY, class_version, BS);
  CHK_ENTITY_MAX (_obj, SMARTCENTERACTIONBODY, class_version, BS, 0);
#endif
}
