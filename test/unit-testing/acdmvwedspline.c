// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDMVWEDSPLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACDMVWEDSPLINE *_obj = dwg_object_to_ACDMVWEDSPLINE (obj);
  Dwg_AcDmViewEdgeSplineImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_30, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_34, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_3a, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_3c, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_40, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcDmViewEdgeSplineImpl, unknown_42, B);
#endif
}
