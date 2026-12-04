// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMPARAMPROPMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMPARAMPROPMGR *_obj = dwg_object_to_ACMPARAMPROPMGR (obj);
  Dwg_AcmParamPropMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcmParamPropMgrImpl, num_properties, BL);
#endif
}
