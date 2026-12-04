// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDATUMSTANDARDANSI
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMDATUMSTANDARDANSI *_obj
      = dwg_object_to_ACMDATUMSTANDARDANSI (obj);
  Dwg_AcmDatumStdANSIImpl *aec = &_obj->am;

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
  CHK_SUBCLASS_TYPE (aec->base, AcmDatumStdImpl, draw_leader_arrow, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmDatumStdImpl, hatch_angle, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmDatumStdImpl, hatch_dist, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmDatumStdImpl, unknown_e0, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmDatumStdImpl, unknown_e8, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmDatumStdImpl, point_size, BD);
#endif
}
