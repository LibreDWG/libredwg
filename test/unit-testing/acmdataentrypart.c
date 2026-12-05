// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDATAENTRYPART
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMDATAENTRYPART *_obj = dwg_object_to_ACMDATAENTRYPART (obj);
  Dwg_AcmDataEntryPartImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, unknown_c, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, class_version, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, num_attributes, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, num_assocs, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, num_row_ids, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, num_part_references, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, external_index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, external_flag, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, is_dependant, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, is_hidden, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl, exclude_from_part_list, B);
  CHK_SUBCLASS_TYPE (aec->base, AcmDataEntryImpl,
                     num_standard_part_attribute_tags, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryPartImpl, part_version, BS);
#endif
}
