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
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_balloons, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_unknown_58, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_struct_rows, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, is_hidden, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, is_phantomed, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_nm_rows, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmBomRowImpl, num_nm_owner_rows, BS);
#endif
}
