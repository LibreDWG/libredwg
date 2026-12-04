// DEBUGGING
#define DWG_TYPE DWG_TYPE_IM_STATIC_MAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_IM_STATIC_MAN *_obj = dwg_object_to_IM_STATIC_MAN (obj);
  Dwg_AcImStaticVarManagerImpl *aec = &_obj->am;

#endif
}
