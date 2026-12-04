// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMWELDSTANDARDJIS2016
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMWELDSTANDARDJIS2016 *_obj
      = dwg_object_to_ACMWELDSTANDARDJIS2016 (obj);
  Dwg_AcmWeldingStdJIS2016Impl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base.base, AcmWeldingStdImpl, allowed_ident_line, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmWeldingStdImpl, unknown_a8, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmWeldingStdImpl, ident_line_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmWeldingStdImpl, symbol_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmWeldingStdImpl, allowed_closed_tail,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmWeldingStdImpl, allowed_iso_symbols,
                     B);
#endif
}
