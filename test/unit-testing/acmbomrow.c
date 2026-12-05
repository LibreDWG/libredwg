// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMBOMROW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMBOMROW *_obj = dwg_object_to_ACMBOMROW (obj);
  Dwg_AcmBomRowImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, class_version, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, rank, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, no_item, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, calc_num_item, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, is_expanded, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_parts, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_unknown_50, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_unknown_58, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_unknown_48, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, unknown_60, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, unknown_61, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_unknown_68, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_unknown_90, BS);
#endif
}
