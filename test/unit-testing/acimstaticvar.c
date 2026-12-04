// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMSTATICVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMSTATICVAR *_obj = dwg_object_to_ACIMSTATICVAR (obj);
  Dwg_AcImStaticVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcImStaticVarImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcImStaticVarImpl, unknown_3a, RC);
#endif
}
