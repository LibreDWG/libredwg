// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_TABLE_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_TABLE_STYLE *_obj = dwg_object_to_AECC_TABLE_STYLE (obj);
  Dwg_AECCDbScheduleTableStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_unknown_refs,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, type, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, num_columns, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, data_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, header_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, title_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, title_justification,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, sorting_column, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, is_sorting_ascending,
                     B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle, is_wrap_text, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle,
                     is_maintain_view_orientation, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbScheduleTableStyle,
                     is_repeat_title_in_split_tables, B);
#endif
}
