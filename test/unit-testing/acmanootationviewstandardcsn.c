// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMANOOTATIONVIEWSTANDARDCSN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMANOOTATIONVIEWSTANDARDCSN *_obj
      = dwg_object_to_ACMANOOTATIONVIEWSTANDARDCSN (obj);
  Dwg_AmdtAnViewStdCSNImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AmdtAnViewStdImpl, label_position, BS);
  CHK_SUBCLASS_TYPE (aec->base, AmdtAnViewStdImpl, margin, BD);
  CHK_SUBCLASS_TYPE (aec->base, AmdtAnViewStdImpl, text_style_by_standard, B);
#endif
}
