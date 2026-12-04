// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMSURFTEXTSTANDARDGOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMSURFTEXTSTANDARDGOST *_obj
      = dwg_object_to_ACMSURFTEXTSTANDARDGOST (obj);
  Dwg_AcmSurfTextStdGOSTImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AcmSurfTextStdImpl, all_around_allowed, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSurfTextStdImpl, force_tail, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSurfTextStdImpl, fit_circle, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSurfTextStdImpl, majority_allowed, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSurfTextStdImpl, production_multiline, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmSurfTextStdImpl, full_list, B);
#endif
}
