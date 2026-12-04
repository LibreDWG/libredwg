// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMSURFTEXTSTANDARDDIN2002
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMSURFTEXTSTANDARDDIN2002 *_obj
      = dwg_object_to_ACMSURFTEXTSTANDARDDIN2002 (obj);
  Dwg_AcmSurfTextStdDIN2002Impl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSurfTextStdImpl,
                     all_around_allowed, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSurfTextStdImpl, force_tail, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSurfTextStdImpl, fit_circle, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSurfTextStdImpl, majority_allowed,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSurfTextStdImpl,
                     production_multiline, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSurfTextStdImpl, full_list, B);
#endif
}
