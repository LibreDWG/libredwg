// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDMBODYINSTANCEDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDMBODYINSTANCEDATA *_obj
      = dwg_object_to_ACDMBODYINSTANCEDATA (obj);
  Dwg_AcDmBodyInstanceDataImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmBodyInstanceDataImpl, unknown_50, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmBodyInstanceDataImpl, unknown_68, B);
#endif
}
