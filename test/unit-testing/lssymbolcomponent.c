// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_LSSYMBOLCOMPONENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS component_version;
  BITCODE_BS component_type;
  BITCODE_T description;
  BITCODE_TF component_uid;
  BITCODE_BS class_version;
  BITCODE_H block_table_record;
  BITCODE_BD stored_unit_scale;
  BITCODE_BD unit_scale;
  BITCODE_B has_unit_scale;
  BITCODE_B is3d;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_lssymbolcomponent *_obj = dwg_object_to_LSSYMBOLCOMPONENT (obj);

  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, component_version, BS);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, component_type, BS);
  CHK_ENTITY_UTF8TEXT (_obj, LSSYMBOLCOMPONENT, description);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, component_uid, TF);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, class_version, BS);
  CHK_ENTITY_H (_obj, LSSYMBOLCOMPONENT, block_table_record);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, stored_unit_scale, BD);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, unit_scale, BD);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, has_unit_scale, B);
  CHK_ENTITY_TYPE (_obj, LSSYMBOLCOMPONENT, is3d, B);
#endif
}
