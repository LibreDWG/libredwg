// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDATAENTRY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMDATAENTRY *_obj = dwg_object_to_ACMDATAENTRY (obj);
  Dwg_AcmDataEntryImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, class_version, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_10, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_attributes, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_assocs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_unknown_28, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_unknown_30, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_40, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_44, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_45, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_50, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, unknown_51, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_unknown_58, BL);
#endif
}
