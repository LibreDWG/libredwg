// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDATADICTIONARY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMDATADICTIONARY *_obj = dwg_object_to_ACMDATADICTIONARY (obj);
  Dwg_AcmDataDictionary *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, OdDbDictionary, numitems, BL);
  CHK_SUBCLASS_TYPE (aec->base, OdDbDictionary, cloning, BS);
  CHK_SUBCLASS_TYPE (aec->base, OdDbDictionary, is_hardowner, RC);
#endif
}
