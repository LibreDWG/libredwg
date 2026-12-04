// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_DWG_DOCUMENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_DWG_DOCUMENT *_obj = dwg_object_to_AM_DWG_DOCUMENT (obj);
  Dwg_AcDmDwgDocumentImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
