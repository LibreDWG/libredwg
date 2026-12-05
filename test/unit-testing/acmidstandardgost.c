// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMIDSTANDARDGOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMIDSTANDARDGOST *_obj = dwg_object_to_ACMIDSTANDARDGOST (obj);
  Dwg_AcmIdStdGOSTImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AcmIdStdImpl, surf_ind_leader_arw_type, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmIdStdImpl,
                     surf_ind_leader_arw_type_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmIdStdImpl, surf_ind_leader_arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmIdStdImpl,
                     surf_ind_leader_arw_scale_by_standard, B);
#endif
}
