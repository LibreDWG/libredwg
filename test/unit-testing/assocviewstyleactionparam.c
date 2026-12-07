// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWSTYLEACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCOBJECTACTIONPARAM_fields;
  BITCODE_BS class_version;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewstyleactionparam *_obj
      = dwg_object_to_ASSOCVIEWSTYLEACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSTYLEACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSTYLEACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCVIEWSTYLEACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSTYLEACTIONPARAM, asdap_class_version, BL);
  CHK_ENTITY_H (_obj, ASSOCVIEWSTYLEACTIONPARAM, dep);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSTYLEACTIONPARAM, oap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSTYLEACTIONPARAM, class_version, BS);

#endif
}
