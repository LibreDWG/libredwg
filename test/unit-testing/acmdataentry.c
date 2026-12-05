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
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, index, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_attributes, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_assocs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_row_ids, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, num_part_references, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, external_index, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, external_flag, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, is_dependant, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, is_hidden, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl, exclude_from_part_list, B);
  CHK_SUBCLASS_TYPE ((*aec), AcmDataEntryImpl,
                     num_standard_part_attribute_tags, BL);
#endif
}
