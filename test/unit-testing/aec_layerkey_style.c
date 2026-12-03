// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_LAYERKEY_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_LAYERKEY_STYLE *_obj = dwg_object_to_AEC_LAYERKEY_STYLE (obj);
  Dwg_AECDbLayerKeyStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbLayerKeyStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbLayerKeyStyle, version, BS, 80);
#endif
}
