// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_LSDEFINITION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_BD unit_def;
  BITCODE_BD unit_scale;
  BITCODE_BS units_type;
  BITCODE_B is_physical;
  BITCODE_BLd style_number;
  BITCODE_B is_snappable;
  BITCODE_B is_continuous;
  BITCODE_B is_element;
  BITCODE_B is_sc_scale_independent;
  BITCODE_H component;
  BITCODE_T name;
  BITCODE_TF component_uid;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_lsdefinition *_obj = dwg_object_to_LSDEFINITION (obj);

  CHK_ENTITY_TYPE (_obj, LSDEFINITION, class_version, BS);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, unit_def, BD);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, unit_scale, BD);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, units_type, BS);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, is_physical, B);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, style_number, BLd);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, is_snappable, B);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, is_continuous, B);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, is_element, B);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, is_sc_scale_independent, B);
  CHK_ENTITY_H (_obj, LSDEFINITION, component);
  CHK_ENTITY_UTF8TEXT (_obj, LSDEFINITION, name);
  CHK_ENTITY_TYPE (_obj, LSDEFINITION, component_uid, TF);
#endif
}
