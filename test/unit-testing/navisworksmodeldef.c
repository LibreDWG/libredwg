#define DWG_TYPE DWG_TYPE_NAVISWORKSMODELDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_T source_file_name;
  BITCODE_BS class_version;
  BITCODE_B loaded;
  BITCODE_3BD min_extent;
  BITCODE_3BD max_extent;
  BITCODE_B dwg_model_item_visible;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_navisworksmodeldef *_obj = dwg_object_to_NAVISWORKSMODELDEF (obj);

  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODELDEF, class_version, BS);
  CHK_ENTITY_UTF8TEXT (_obj, NAVISWORKSMODELDEF, source_file_name);
  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODELDEF, loaded, B);
  CHK_ENTITY_3RD (_obj, NAVISWORKSMODELDEF, min_extent);
  CHK_ENTITY_3RD (_obj, NAVISWORKSMODELDEF, max_extent);
  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODELDEF, dwg_model_item_visible, B);
#endif
}
