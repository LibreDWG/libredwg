// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_VARS_ARCHBASE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_VARS_ARCHBASE *_obj = dwg_object_to_AEC_VARS_ARCHBASE (obj);
  Dwg_AECDbVarsArchBase *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbVars, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbVars, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbVarsArchBase, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_dimension_mode, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, default_door_measure_to, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, default_window_measure_to, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_display_flags_a8, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_display_flags_a9, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_display_flags_aa, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_display_flags_ab, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_display_flags_ac, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, wall_display_flags_ad, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, default_roof_thickness, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase,
                     default_space_height_above_ceiling, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase,
                     default_floor_boundary_thickness, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase,
                     default_ceiling_boundary_thickness, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, railing_handrail_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, railing_guardrail_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, railing_bottomrail_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, max_slope_riser_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, min_slope_riser_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, min_slope_tread_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, max_slope_tread_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, default_cleanup_radius, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, opt_slope_tread_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, opt_slope_riser_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, is_stair_presentation_format,
                     B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_node_osnap, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_min_flight_limit_type,
                     BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_min_treads_per_flight,
                     BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_min_height_per_flight,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, u_shape_stair_alignment, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, u_shape_stair_offset, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_spiral_arc_constraint,
                     BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_spiral_arc_total, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_spiral_arc_per_tread,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_spiral_radius, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, headroom_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, side_clearance, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, stair_height_measure, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, autosnap_radius, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase,
                     is_use_center_line_as_graph_line, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase, is_autosnap_wall_baselines, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsArchBase,
                     is_autosnap_grid_edited_baselines, B);
#endif
}
