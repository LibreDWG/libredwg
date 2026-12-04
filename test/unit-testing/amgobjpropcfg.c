// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMGOBJPROPCFG
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMGOBJPROPCFG *_obj = dwg_object_to_AMGOBJPROPCFG (obj);
  Dwg_AmgObjPropCfgImpl *aec = &_obj->am;

#endif
}
