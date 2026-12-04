// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTITEMFILTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTITEMFILTER *_obj = dwg_object_to_AMDTITEMFILTER (obj);
  Dwg_AmdtItemFilterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmdtItemFilterImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtItemFilterImpl, is_on, B);
#endif
}
