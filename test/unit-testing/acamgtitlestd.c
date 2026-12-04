// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGTITLESTD
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMGTITLESTD *_obj = dwg_object_to_ACAMGTITLESTD (obj);
  Dwg_AcAmgTitleStdImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arrow_type, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, text_height_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, text_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arrow_type_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arw_scale_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, leader_color_by_standard, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgTitleStdImpl, titlestd_version, BS);
#endif
}
