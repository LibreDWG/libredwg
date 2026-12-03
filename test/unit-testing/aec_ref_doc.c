// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_REF_DOC
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_REF_DOC *_obj = dwg_object_to_AEC_REF_DOC (obj);
  Dwg_AECDbRefDoc *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbRefDoc, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbRefDoc, version, BS, 80);
#endif
}
