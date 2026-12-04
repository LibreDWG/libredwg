// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACRFINSADJUSTERMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACRFINSADJUSTERMGR *_obj = dwg_object_to_ACRFINSADJUSTERMGR (obj);
  Dwg_AcRfInsAdjusterMgr *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
