// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDMPARTVIEWDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDMPARTVIEWDATA *_obj = dwg_object_to_ACDMPARTVIEWDATA (obj);
  Dwg_AcDmPartViewData *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
