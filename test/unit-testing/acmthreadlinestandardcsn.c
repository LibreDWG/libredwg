// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMTHREADLINESTANDARDCSN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMTHREADLINESTANDARDCSN *_obj
      = dwg_object_to_ACMTHREADLINESTANDARDCSN (obj);
  Dwg_AmdtThreadLineStdCSNImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AmdtThreadLineStdImpl, thickness, BD);
  CHK_SUBCLASS_TYPE (aec->base, AmdtThreadLineStdImpl, unknown_a0, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtThreadLineStdImpl, is_vanish_enabled, B);
#endif
}
