// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWBORDERACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCOBJECTACTIONPARAM_fields;
  BITCODE_BS class_version;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewborderactionparam *_obj
      = dwg_object_to_ASSOCVIEWBORDERACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWBORDERACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWBORDERACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCVIEWBORDERACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWBORDERACTIONPARAM, asdap_class_version, BL);
  CHK_ENTITY_H (_obj, ASSOCVIEWBORDERACTIONPARAM, dep);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWBORDERACTIONPARAM, oap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWBORDERACTIONPARAM, class_version, BS);

#endif
}
