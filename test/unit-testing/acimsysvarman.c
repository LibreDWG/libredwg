// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMSYSVARMAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMSYSVARMAN *_obj = dwg_object_to_ACIMSYSVARMAN (obj);
  Dwg_AcImSysVarManagerImpl *aec = &_obj->am;

#endif
}
