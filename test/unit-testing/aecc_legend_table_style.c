// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_LEGEND_TABLE_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_LEGEND_TABLE_STYLE *_obj
      = dwg_object_to_AECC_LEGEND_TABLE_STYLE (obj);
  Dwg_AECCDbLegendScheduleTableStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_unknown_refs,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, type, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, num_columns, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, data_text_height,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     header_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, title_text_height,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     title_justification, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, sorting_column,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     is_sorting_ascending, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, is_wrap_text, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     is_maintain_view_orientation, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     is_repeat_title_in_split_tables, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, unknown_1c8, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, unknown_1cc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_num_columns, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_data_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_header_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_title_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_title_justification, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_sorting_column, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_is_sorting_ascending, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_is_wrap_text, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_is_maintain_view_orientation, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle,
                     legend_is_repeat_title_in_split_tables, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, unknown_238, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbLegendScheduleTableStyle, num_unknown_258,
                     RC);
#endif
}
