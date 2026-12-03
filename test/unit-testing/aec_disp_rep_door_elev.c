// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_DOOR_ELEV
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_DOOR_ELEV *_obj
      = dwg_object_to_AEC_DISP_REP_DOOR_ELEV (obj);
  Dwg_AECDbDispRepDoorElev *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepOpeningBase, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepOpeningBase, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepDoor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepDoor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepDoorModel, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepDoorModel, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepDoorElev, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepDoorElev, version, BS, 80);
#endif
}
