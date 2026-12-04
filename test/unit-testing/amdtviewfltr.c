// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTVIEWFLTR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTVIEWFLTR *_obj = dwg_object_to_AMDTVIEWFLTR (obj);
  Dwg_AmdtItemFilterViewImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AmdtItemFilterImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AmdtItemFilterImpl, is_on, B);
#endif
}
