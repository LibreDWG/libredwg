// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_GREF_PLANE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_GREF_PLANE *_obj = dwg_object_to_AM_GREF_PLANE (obj);
  Dwg_AcDmGrefPlnDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDmPlaneDefImpl, plane_a, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcDmPlaneDefImpl, plane_b, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcDmPlaneDefImpl, plane_c, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcDmPlaneDefImpl, plane_d, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmGrefPlnDefImpl, unknown_48, B);
#endif
}
