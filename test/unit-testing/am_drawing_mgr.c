// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_DRAWING_MGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_DRAWING_MGR *_obj = dwg_object_to_AM_DRAWING_MGR (obj);
  Dwg_AcDmDwgMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrImpl, unknown_a0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrImpl, unknown_a4, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrImpl, unknown_f0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrImpl, unknown_f8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrImpl, unknown_100, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDwgMgrImpl, unknown_108, BL);
#endif
}
