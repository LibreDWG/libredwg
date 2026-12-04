// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMNOTESTANDARDGOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMNOTESTANDARDGOST *_obj
      = dwg_object_to_ACMNOTESTANDARDGOST (obj);
  Dwg_AmdtNoteStdGOSTImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AmdtNoteStdImpl, num_categories, BL);
  CHK_SUBCLASS_TYPE (aec->base, AmdtNoteStdImpl, unknown_a0, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtNoteStdImpl, unknown_b0, BS);
  CHK_SUBCLASS_TYPE (aec->base, AmdtNoteStdImpl, most_recent_attach_point, BS);
  CHK_SUBCLASS_TYPE (aec->base, AmdtNoteStdImpl, landing, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtNoteStdImpl, leader_attach_point, BS);
#endif
}
