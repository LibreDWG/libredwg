// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTFCFLIBOBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTFCFLIBOBJECT *_obj = dwg_object_to_AMDTFCFLIBOBJECT (obj);
  Dwg_AmdtFCFLibObjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtSymbolLibObjectImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtFCFLibObjectImpl, is_default, B);
#endif
}
