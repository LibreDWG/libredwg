// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWREPHATCHACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCOBJECTACTIONPARAM_fields;
  BITCODE_BS class_version;
  BITCODE_3BD normal;
  BITCODE_BL property_overrides;
  BITCODE_BL hatch_index;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewrephatchactionparam *_obj
      = dwg_object_to_ASSOCVIEWREPHATCHACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCVIEWREPHATCHACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, asdap_class_version,
                   BL);
  CHK_ENTITY_H (_obj, ASSOCVIEWREPHATCHACTIONPARAM, dep);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, oap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, class_version, BS);
  CHK_ENTITY_3RD (_obj, ASSOCVIEWREPHATCHACTIONPARAM, normal);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, property_overrides, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHACTIONPARAM, hatch_index, BL);

#endif
}
