// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMCENTERLINESTANDARDANSI
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMCENTERLINESTANDARDANSI *_obj
      = dwg_object_to_ACMCENTERLINESTANDARDANSI (obj);
  Dwg_AmdtCenterLineStdANSIImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arrow_type, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, text_height_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, text_color_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arrow_type_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arw_scale_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl,
                     leader_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, center_mark_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, center_mark_size, BD);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, fixed_factor, BD);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, overshoot_type, BS);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, parametric, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, proportional_factor,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, is_special_center_mark,
                     B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, scale_with_view, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtCenterLineStdImpl, overshoot_scale_not, B);
#endif
}
