// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMFCFSTANDARDISO2012
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMFCFSTANDARDISO2012 *_obj
      = dwg_object_to_ACMFCFSTANDARDISO2012 (obj);
  Dwg_AcmFCFStdISO2012Impl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl, class_version,
                     BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl, text_height,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl, arw_scale,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl, arrow_type,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl,
                     text_height_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl,
                     text_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl,
                     arrow_type_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl,
                     arw_scale_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcmSymbolStdImpl,
                     leader_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, separate_projected,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, separate_datum_id, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, merge_symbol, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, merge_tolerance, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, merge_datum, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, end_padding, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmFCFStdImpl, frame_gap, BD);
#endif
}
