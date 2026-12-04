// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMSTRSTATICVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMSTRSTATICVAR *_obj = dwg_object_to_ACIMSTRSTATICVAR (obj);
  Dwg_AcImStrStaticVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcImStaticVarImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcImStaticVarImpl, unknown_3a, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcImStrStaticVarImpl, unknown_48, RC);
#endif
}
