// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBDATTGTRES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBDATTGTRES *_obj = dwg_object_to_ACDBDATTGTRES (obj);
  Dwg_AcDbDatTgtResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
#endif
}
