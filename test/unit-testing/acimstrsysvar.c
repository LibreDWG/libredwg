// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMSTRSYSVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMSTRSYSVAR *_obj = dwg_object_to_ACIMSTRSYSVAR (obj);
  Dwg_AcImStrSysVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
#endif
}
