// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NETWORK_PART_DEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NETWORK_PART_DEF *_obj
      = dwg_object_to_AECC_NETWORK_PART_DEF (obj);
  Dwg_AECCDbNetworkPartDef *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbDictRecord, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbDictRecord, c3d_version, BS, 0x4be);
#endif
}
