// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTRANGEFLTR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTRANGEFLTR *_obj = dwg_object_to_AMDTRANGEFLTR (obj);
  Dwg_AmdtItemFilterRangeImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtItemFilterImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AmdtItemFilterImpl, is_on, B);
#endif
}
