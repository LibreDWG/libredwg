// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DOOR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_DOOR *_obj = dwg_object_to_AEC_DOOR (obj);
  Dwg_AECDbDoor *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbOpeningBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbOpeningBase, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbOpenFiller, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbOpenFiller, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDoor, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDoor, version, BS, 80);
#endif
}
