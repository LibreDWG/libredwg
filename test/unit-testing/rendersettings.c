#define DWG_TYPE DWG_TYPE_RENDERSETTINGS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL class_version;
  BITCODE_T name;
  BITCODE_B materials_enabled;
  BITCODE_B texture_sampling;
  BITCODE_B backfaces_enabled;
  BITCODE_B shadows_enabled;
  BITCODE_T preview_image_file_name;
  BITCODE_T description;
  BITCODE_BL display_index;
  BITCODE_B is_predefined; /*!< DXF 290, r2013 only */

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_rendersettings *_obj = dwg_object_to_RENDERSETTINGS (obj);

  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, class_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, RENDERSETTINGS, name);
  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, materials_enabled, B);
  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, texture_sampling, B);
  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, backfaces_enabled, B);
  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, shadows_enabled, B);
  CHK_ENTITY_UTF8TEXT (_obj, RENDERSETTINGS, preview_image_file_name);
  CHK_ENTITY_UTF8TEXT (_obj, RENDERSETTINGS, description);
  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, display_index, BL);
  CHK_ENTITY_TYPE (_obj, RENDERSETTINGS, is_predefined, B);
}
