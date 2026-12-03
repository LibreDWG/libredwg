// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ROOFSLAB_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ROOFSLAB_STYLE *_obj = dwg_object_to_AEC_ROOFSLAB_STYLE (obj);
  Dwg_AECDbRoofSlabStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbSlabStyle, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbSlabStyle, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbRoofSlabStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbRoofSlabStyle, version, BS, 80);
#endif
}
