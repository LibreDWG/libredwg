// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_TEXT_NOTE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_TEXT_NOTE *_obj = dwg_object_to_AEC_TEXT_NOTE (obj);
  Dwg_AECDbTextNote *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbTextNote, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbTextNote, version, BS, 80);
#endif
}
