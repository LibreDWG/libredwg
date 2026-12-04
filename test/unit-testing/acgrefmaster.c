// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACGREFMASTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACGREFMASTER *_obj = dwg_object_to_ACGREFMASTER (obj);
  Dwg_AcGrefMasterImpl *aec = &_obj->am;

#endif
}
