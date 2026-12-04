// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMDBLSTATICVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMDBLSTATICVAR *_obj = dwg_object_to_ACIMDBLSTATICVAR (obj);
  Dwg_AcImDblStaticVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcImStaticVarImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcImStaticVarImpl, unknown_3a, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcImDblStaticVarImpl, unknown_48, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcImDblStaticVarImpl, unknown_50, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcImDblStaticVarImpl, unknown_58, BD);
#endif
}
