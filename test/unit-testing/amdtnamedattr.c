// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTNAMEDATTR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTNAMEDATTR *_obj = dwg_object_to_AMDTNAMEDATTR (obj);
  Dwg_AmdtNamedAttributeImpl *aec = &_obj->am;

#endif
}
