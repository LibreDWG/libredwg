// DEBUGGING
#define DWG_TYPE DWG_TYPE_MAPIAMMODULE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_MAPIAMMODULE *_obj = dwg_object_to_MAPIAMMODULE (obj);
  Dwg_MApiAmModuleImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), MApiAmModuleImpl, unknown_8, RC);
#endif
}
