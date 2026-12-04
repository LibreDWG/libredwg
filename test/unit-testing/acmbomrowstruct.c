// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMBOMROWSTRUCT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMBOMROWSTRUCT *_obj = dwg_object_to_ACMBOMROWSTRUCT (obj);
  Dwg_AcmBomRowStructImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, class_version, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, unknown_c, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, unknown_28, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, unknown_38, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, unknown_39, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_parts, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_unknown_50, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_unknown_58, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_unknown_48, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, unknown_60, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, unknown_61, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_unknown_68, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_unknown_90, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowStructImpl, num_unknown_d0, BS);
#endif
}
