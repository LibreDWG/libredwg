// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTSURFPROCESS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTSURFPROCESS *_obj = dwg_object_to_AMDTSURFPROCESS (obj);
  Dwg_AmdtSurfProcessImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmdtSurfProcessImpl, class_version, BL);
  CHK_SUBCLASS_TYPE ((*aec), AmdtSurfProcessImpl, num_processes, BL);
#endif
}
