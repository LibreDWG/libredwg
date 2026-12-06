#define DWG_TYPE DWG_TYPE_MENTALRAYRENDERSETTINGS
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
  // AcDbMentalRayRenderSettings
  BITCODE_BL mr_version;                 /*!< DXF 90, always 2 */
  BITCODE_BL sampling_min;               /*!< DXF 90 */
  BITCODE_BL sampling_max;               /*!< DXF 90 */
  BITCODE_BL sampling_mr_filter;         /*!< DXF 70 */
  BITCODE_BD sampling_filter1;           /*!< DXF 40 */
  BITCODE_BD sampling_filter2;           /*!< DXF 40 */
  BITCODE_BD sampling_contrast_color1;   /*!< DXF 40 */
  BITCODE_BD sampling_contrast_color2;   /*!< DXF 40 */
  BITCODE_BD sampling_contrast_color3;   /*!< DXF 40 */
  BITCODE_BD sampling_contrast_color4;   /*!< DXF 40 */
  BITCODE_BL shadow_mode;                /*!< DXF 70 */
  BITCODE_B shadow_maps_enabled;         /*!< DXF 290 */
  BITCODE_B ray_tracing_enabled;         /*!< DXF 290 */
  BITCODE_BL ray_trace_depth1;           /*!< DXF 90 */
  BITCODE_BL ray_trace_depth2;           /*!< DXF 90 */
  BITCODE_BL ray_trace_depth3;           /*!< DXF 90 */
  BITCODE_B global_illumination_enabled; /*!< DXF 290 */
  BITCODE_BL gi_sample_count;            /*!< DXF 90 */
  BITCODE_B gi_sample_radius_enabled;    /*!< DXF 290 */
  BITCODE_BD gi_sample_radius;           /*!< DXF 40 */
  BITCODE_BL gi_photons_per_light;       /*!< DXF 90 */
  BITCODE_BL photon_trace_depth1;        /*!< DXF 90 */
  BITCODE_BL photon_trace_depth2;        /*!< DXF 90 */
  BITCODE_BL photon_trace_depth3;        /*!< DXF 90 */
  BITCODE_B final_gathering_enabled;     /*!< DXF 290 */
  BITCODE_BL fg_ray_count;               /*!< DXF 90 */
  BITCODE_B fg_sample_radius_state1;     /*!< DXF 290 */
  BITCODE_B fg_sample_radius_state2;     /*!< DXF 290 */
  BITCODE_B fg_sample_radius_state3;     /*!< DXF 290 */
  BITCODE_BD fg_sample_radius1;          /*!< DXF 40 */
  BITCODE_BD fg_sample_radius2;          /*!< DXF 40 */
  BITCODE_BD light_luminance_scale;      /*!< DXF 40 */
  BITCODE_BL diagnostics_mode;           /*!< DXF 70 */
  BITCODE_BL diagnostics_grid_mode;      /*!< DXF 70 */
  BITCODE_BD diagnostics_grid_float;     /*!< DXF 40 */
  BITCODE_BL diagnostics_photon_mode;    /*!< DXF 70 */
  BITCODE_BL diagnostics_bsp_mode;       /*!< DXF 70 */
  BITCODE_B export_mi_enabled;           /*!< DXF 290 */
  BITCODE_T export_mi_file_name;         /*!< DXF 1 */
  BITCODE_BL tile_size;                  /*!< DXF 90 */
  BITCODE_BL tile_order;                 /*!< DXF 70 */
  BITCODE_BL memory_limit;               /*!< DXF 90 */
  BITCODE_B diagnostics_samples_mode;    /*!< DXF 290 */
  BITCODE_BD energy_multiplier;          /*!< DXF 40 */

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_mentalrayrendersettings *_obj
      = dwg_object_to_MENTALRAYRENDERSETTINGS (obj);

  // AcDbRenderSettings
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, class_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, MENTALRAYRENDERSETTINGS, name);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, materials_enabled, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, texture_sampling, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, backfaces_enabled, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, shadows_enabled, B);
  CHK_ENTITY_UTF8TEXT (_obj, MENTALRAYRENDERSETTINGS, preview_image_file_name);
  CHK_ENTITY_UTF8TEXT (_obj, MENTALRAYRENDERSETTINGS, description);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, display_index, BL);

  // AcDbMentalRayRenderSettings
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, mr_version, BL);
  // currently 2
  CHK_ENTITY_MAX (_obj, MENTALRAYRENDERSETTINGS, mr_version, BL, 3);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_min, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_max, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_mr_filter, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_filter1, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_filter2, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_contrast_color1,
                   BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_contrast_color2,
                   BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_contrast_color3,
                   BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, sampling_contrast_color4,
                   BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, shadow_mode, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, shadow_maps_enabled, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, ray_tracing_enabled, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, ray_trace_depth1, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, ray_trace_depth2, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, ray_trace_depth3, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, global_illumination_enabled,
                   B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, gi_sample_count, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, gi_sample_radius_enabled, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, gi_sample_radius, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, gi_photons_per_light, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, photon_trace_depth1, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, photon_trace_depth2, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, photon_trace_depth3, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, final_gathering_enabled, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, fg_ray_count, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, fg_sample_radius_state1, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, fg_sample_radius_state2, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, fg_sample_radius_state3, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, fg_sample_radius1, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, fg_sample_radius2, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, light_luminance_scale, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, diagnostics_mode, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, diagnostics_grid_mode, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, diagnostics_grid_float, BD);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, diagnostics_photon_mode, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, diagnostics_bsp_mode, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, export_mi_enabled, B);
  CHK_ENTITY_UTF8TEXT (_obj, MENTALRAYRENDERSETTINGS, export_mi_file_name);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, tile_size, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, tile_order, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, memory_limit, BL);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, diagnostics_samples_mode, B);
  CHK_ENTITY_TYPE (_obj, MENTALRAYRENDERSETTINGS, energy_multiplier, BD);
}
