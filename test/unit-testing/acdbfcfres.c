// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBFCFRES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBFCFRES *_obj = dwg_object_to_ACDBFCFRES (obj);
  Dwg_AcDbFCFResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDbFCFResImpl, class_version, BS);
#endif
}
