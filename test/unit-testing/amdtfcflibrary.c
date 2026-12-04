// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTFCFLIBRARY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTFCFLIBRARY *_obj = dwg_object_to_AMDTFCFLIBRARY (obj);
  Dwg_AmdtFCFLibrary *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, numitems, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, cloning, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, is_hardowner, RC);
#endif
}
