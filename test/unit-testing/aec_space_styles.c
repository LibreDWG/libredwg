// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_SPACE_STYLES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_SPACE_STYLES *_obj = dwg_object_to_AEC_SPACE_STYLES (obj);
  Dwg_AECDbSpaceStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbSpaceStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbSpaceStyle, version, BS, 80);
#endif
}
