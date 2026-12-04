// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACRFOBJATTMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACRFOBJATTMGR *_obj = dwg_object_to_ACRFOBJATTMGR (obj);
  Dwg_AcRfObjAttGroupMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
#endif
}
