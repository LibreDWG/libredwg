// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_EDGEEXTENSIONACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  SMARTCENTERACTIONBODY_fields;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_edgeextensionactionbody *_obj
      = dwg_object_to_EDGEEXTENSIONACTIONBODY (obj);

  // ASSOCACTIONBODY
  CHK_ENTITY_TYPE (_obj, EDGEEXTENSIONACTIONBODY, aab_version, BL);
  CHK_ENTITY_TYPE (_obj, EDGEEXTENSIONACTIONBODY, class_version, BS);
  CHK_ENTITY_MAX (_obj, EDGEEXTENSIONACTIONBODY, class_version, BS, 0);
#endif
}
