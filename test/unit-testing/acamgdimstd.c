// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGDIMSTD
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMGDIMSTD *_obj = dwg_object_to_ACAMGDIMSTD (obj);
  Dwg_AcAmgDimStdImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arrow_type, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, text_height_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, text_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arrow_type_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, arw_scale_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolStdImpl, leader_color_by_standard, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgDimStdImpl, dimstd_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgDimStdImpl, distance_snap, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgDimStdImpl, unknown_a8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgDimStdImpl, unknown_c8, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgDimStdImpl, unknown_ca, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgDimStdImpl, unknown_d8, B);
#endif
}
