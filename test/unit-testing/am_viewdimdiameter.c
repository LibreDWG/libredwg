// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_VIEWDIMDIAMETER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_VIEWDIMDIAMETER *_obj = dwg_object_to_AM_VIEWDIMDIAMETER (obj);
  Dwg_AcDmViewDimDiameterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewDimImpl, unknown_50, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewDimImpl, unknown_51, B);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewDimImpl, unknown_70, B);
  CHK_SUBCLASS_TYPE ((*aec), AcDmViewDimDiameterImpl, unknown_130, BD);
#endif
}
