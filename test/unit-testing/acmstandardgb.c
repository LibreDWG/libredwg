// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMSTANDARDGB
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMSTANDARDGB *_obj = dwg_object_to_ACMSTANDARDGB (obj);
  Dwg_AcmStandardGBImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, is_metric, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, ref_count, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, unknown_d0, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, num_elements, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, projection_type, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, list_insert_point, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, dim_style_mode, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, unknown_108, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmStandardImpl, unknown_118, BS);
#endif
}
