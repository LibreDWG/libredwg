// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTSYSATTR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTSYSATTR *_obj = dwg_object_to_AMDTSYSATTR (obj);
  Dwg_AmdtSystemAttributeImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmdtSystemAttributeImpl, num_chars, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtSystemAttributeImpl, num_pairs, RC);
#endif
}
