// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMIMASTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMIMASTER *_obj = dwg_object_to_AMIMASTER (obj);
  Dwg_AmiMasterImpl *aec = &_obj->am;

#endif
}
