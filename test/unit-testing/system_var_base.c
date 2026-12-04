// DEBUGGING
#define DWG_TYPE DWG_TYPE_SYSTEM_VAR_BASE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_SYSTEM_VAR_BASE *_obj = dwg_object_to_SYSTEM_VAR_BASE (obj);
  Dwg_AcImSysVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
