// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWSYMBOLACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCOBJECTACTIONPARAM_fields;
  BITCODE_BS class_version;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewsymbolactionparam *_obj
      = dwg_object_to_ASSOCVIEWSYMBOLACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSYMBOLACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSYMBOLACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCVIEWSYMBOLACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSYMBOLACTIONPARAM, asdap_class_version, BL);
  CHK_ENTITY_H (_obj, ASSOCVIEWSYMBOLACTIONPARAM, dep);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSYMBOLACTIONPARAM, oap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWSYMBOLACTIONPARAM, class_version, BS);

#endif
}
