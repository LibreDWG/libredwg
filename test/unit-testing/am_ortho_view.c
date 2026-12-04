// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_ORTHO_VIEW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_ORTHO_VIEW *_obj = dwg_object_to_AM_ORTHO_VIEW (obj);
  Dwg_AcDmOrthoViewImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDmDwgViewImpl, unknown_38, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcDmDwgViewImpl, unknown_100, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmDwgViewImpl, unknown_101, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmDwgViewImpl, unknown_102, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmDwgViewImpl, unknown_104, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmDwgViewImpl, unknown_108, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmOrthoViewImpl, unknown_331, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmOrthoViewImpl, unknown_332, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmOrthoViewImpl, unknown_338, BD);
#endif
}
