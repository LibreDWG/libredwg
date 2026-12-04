// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTWELDINGLIBOBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTWELDINGLIBOBJECT *_obj
      = dwg_object_to_AMDTWELDINGLIBOBJECT (obj);
  Dwg_AmdtWeldingLibObjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtSymbolLibObjectImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtWeldingLibObjectImpl, is_default, B);
#endif
}
