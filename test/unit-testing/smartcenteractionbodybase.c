// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_SMARTCENTERACTIONBODYBASE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  SMARTCENTERACTIONBODY_fields;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_smartcenteractionbodybase *_obj
      = dwg_object_to_SMARTCENTERACTIONBODYBASE (obj);

  // ASSOCACTIONBODY
  CHK_ENTITY_TYPE (_obj, SMARTCENTERACTIONBODYBASE, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, SMARTCENTERACTIONBODYBASE, class_version, BS);
  CHK_ENTITY_MAX (_obj, SMARTCENTERACTIONBODYBASE, class_version, BS, 0);
#endif
}
