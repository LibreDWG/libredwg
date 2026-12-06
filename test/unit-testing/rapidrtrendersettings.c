#define DWG_TYPE DWG_TYPE_RAPIDRTRENDERSETTINGS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  // AcDbRenderSettings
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
  // AcDbRapidRTRenderSettings
  BITCODE_BL rapidrt_version; /*!< DXF 90 */
  BITCODE_BL render_target;   /*!< DXF 70, 0-2 */
  BITCODE_BL render_level;    /*!< DXF 90 */
  BITCODE_BL render_time;     /*!< DXF 90 */
  BITCODE_BL lighting_model;  /*!< DXF 70 */
  BITCODE_BL filter_type;     /*!< DXF 70 */
  BITCODE_BD filter_width;    /*!< DXF 40 */
  BITCODE_BD filter_height;   /*!< DXF 40 */

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_rapidrtrendersettings *_obj
      = dwg_object_to_RAPIDRTRENDERSETTINGS (obj);

  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, class_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, RAPIDRTRENDERSETTINGS, name);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, materials_enabled, B);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, texture_sampling, B);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, backfaces_enabled, B);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, shadows_enabled, B);
  CHK_ENTITY_UTF8TEXT (_obj, RAPIDRTRENDERSETTINGS, preview_image_file_name);
  CHK_ENTITY_UTF8TEXT (_obj, RAPIDRTRENDERSETTINGS, description);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, display_index, BL);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, is_predefined, B);

  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, rapidrt_version, BL);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, render_target, BL);
  CHK_ENTITY_MAX (_obj, RAPIDRTRENDERSETTINGS, render_target, BL, 2);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, render_level, BL);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, render_time, BL);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, lighting_model, BL);
  CHK_ENTITY_MAX (_obj, RAPIDRTRENDERSETTINGS, lighting_model, BL, 2);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, filter_type, BL);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, filter_width, BD);
  CHK_ENTITY_TYPE (_obj, RAPIDRTRENDERSETTINGS, filter_height, BD);
}
