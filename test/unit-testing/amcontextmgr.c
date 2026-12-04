// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMCONTEXTMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMCONTEXTMGR *_obj = dwg_object_to_AMCONTEXTMGR (obj);
  Dwg_AcAmContextMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
