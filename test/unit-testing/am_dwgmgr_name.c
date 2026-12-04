// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_DWGMGR_NAME
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_DWGMGR_NAME *_obj = dwg_object_to_AM_DWGMGR_NAME (obj);
  Dwg_AcDmDwgMgrNameImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrNameImpl, major, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrNameImpl, minor, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrNameImpl, release, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrNameImpl, build, BS);
#endif
}
