// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGBOMSTANDARDCSN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMGBOMSTANDARDCSN *_obj
      = dwg_object_to_ACAMGBOMSTANDARDCSN (obj);
  Dwg_AcmBOMStdCSNImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl, arrow_type, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl,
                     text_height_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl,
                     text_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl,
                     arrow_type_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl,
                     arw_scale_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolStdImpl,
                     leader_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, num_columns, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, unknown_a0, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_line_1, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_line_2, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_line_3, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_line_4, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_line_5, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_page_prop_c4, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_is_header_used, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_height_1, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_height_2, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_height_3, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_title_font_size, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_title_font_bold, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_title_font_italic, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_heading_font_size, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_heading_font_bold, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_heading_font_italic,
                     BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_item_font_size, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_item_font_bold, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_item_font_italic, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_page_prop_106, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_margin_1, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_margin_2, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_margin_3, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, prn_margin_4, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, item_number_step, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, num_unknown_150, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, default_bom_view_type, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmBOMStdImpl, default_bom_view_flag, B);
#endif
}
