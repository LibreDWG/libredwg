// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMINTSYSVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMINTSYSVAR *_obj = dwg_object_to_ACIMINTSYSVAR (obj);
  Dwg_AcImIntSysVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcImIntSysVarImpl, value, BL);
#endif
}
