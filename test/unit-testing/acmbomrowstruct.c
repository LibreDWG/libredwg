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
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, rank, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, no_item, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, calc_num_item, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, is_expanded, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_parts, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_balloons, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_unknown_58, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_struct_rows, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, is_hidden, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, is_phantomed, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_nm_rows, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmBomRowImpl, num_nm_owner_rows, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowStructImpl, num_unknown_d0, BS);
#endif
}
