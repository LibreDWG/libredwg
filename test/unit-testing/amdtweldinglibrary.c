// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTWELDINGLIBRARY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTWELDINGLIBRARY *_obj = dwg_object_to_AMDTWELDINGLIBRARY (obj);
  Dwg_AmdtWeldingLibrary *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, numitems, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, cloning, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, OdDbDictionary, is_hardowner, RC);
#endif
}
