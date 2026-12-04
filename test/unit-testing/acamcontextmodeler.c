// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCONTEXTMODELER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMCONTEXTMODELER *_obj = dwg_object_to_ACAMCONTEXTMODELER (obj);
  Dwg_AcAmContextModelerImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmContextImpl, has_data, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmContextModelerImpl, unknown_1f8, B);
#endif
}
