// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCOMPDEFMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMCOMPDEFMGR *_obj = dwg_object_to_ACAMCOMPDEFMGR (obj);
  Dwg_AcAmCompDefMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
