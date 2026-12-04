// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMINTSTATICVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMINTSTATICVAR *_obj = dwg_object_to_ACIMINTSTATICVAR (obj);
  Dwg_AcImIntStaticVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcImStaticVarImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcImStaticVarImpl, unknown_3a, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcImIntStaticVarImpl, unknown_48, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcImIntStaticVarImpl, unknown_4c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcImIntStaticVarImpl, unknown_50, BL);
#endif
}
