// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTJOINTLIBRARY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTJOINTLIBRARY *_obj = dwg_object_to_AMDTJOINTLIBRARY (obj);
  Dwg_AmdtJointLibrary *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, numitems, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, cloning, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, is_hardowner, RC);
#endif
}
