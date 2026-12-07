// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWLABELACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCOBJECTACTIONPARAM_fields;
  BITCODE_BS class_version;
  BITCODE_BS attachment_point_override;
  BITCODE_2RD label_offset;
  BITCODE_RC attachment_point;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewlabelactionparam *_obj
      = dwg_object_to_ASSOCVIEWLABELACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCVIEWLABELACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, asdap_class_version, BL);
  CHK_ENTITY_H (_obj, ASSOCVIEWLABELACTIONPARAM, dep);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, oap_class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, attachment_point_override,
                   BS);
  CHK_ENTITY_2RD (_obj, ASSOCVIEWLABELACTIONPARAM, label_offset);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWLABELACTIONPARAM, attachment_point, RC);

#endif
}
