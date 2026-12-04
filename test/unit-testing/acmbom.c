// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMBOM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMBOM *_obj = dwg_object_to_ACMBOM (obj);
  Dwg_AcmBom *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, OdDbDictionary, numitems, BL);
  CHK_SUBCLASS_TYPE (aec->base, OdDbDictionary, cloning, BS);
  CHK_SUBCLASS_TYPE (aec->base, OdDbDictionary, is_hardowner, RC);
#endif
}
