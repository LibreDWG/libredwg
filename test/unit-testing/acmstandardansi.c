// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMSTANDARDANSI
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMSTANDARDANSI *_obj = dwg_object_to_ACMSTANDARDANSI (obj);
  Dwg_AcmStandardANSIImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, is_metric, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, ref_count, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, unknown_d0, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, num_elements, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, projection_type, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, list_insert_point, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, dim_style_mode, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, unknown_108, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmStandardImpl, unknown_118, BS);
#endif
}
