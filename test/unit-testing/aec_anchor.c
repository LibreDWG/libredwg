// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR *_obj = dwg_object_to_AEC_ANCHOR (obj);
  Dwg_AECDbAnchor *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchor, version, BS, 80);
#endif
}
