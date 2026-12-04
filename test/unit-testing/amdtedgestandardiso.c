// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTEDGESTANDARDISO
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTEDGESTANDARDISO *_obj
      = dwg_object_to_AMDTEDGESTANDARDISO (obj);
  Dwg_AmdtEdgeStdISOImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AmdtEdgeStdImpl, majority_allowed, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtEdgeStdImpl, full_list, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtEdgeStdImpl, all_around_allowed, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtEdgeStdImpl, std_num_allowed, B);
#endif
}
