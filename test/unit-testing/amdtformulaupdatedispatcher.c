// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTFORMULAUPDATEDISPATCHER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTFORMULAUPDATEDISPATCHER *_obj
      = dwg_object_to_AMDTFORMULAUPDATEDISPATCHER (obj);
  Dwg_AmdtFormulaUpdateDispatcherImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AmdtFormulaUpdateDispatcherImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtFormulaUpdateDispatcherImpl, num_groups, BL);
#endif
}
