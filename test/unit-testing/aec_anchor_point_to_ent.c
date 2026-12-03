// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_POINT_TO_ENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_POINT_TO_ENT *_obj
      = dwg_object_to_AEC_ANCHOR_POINT_TO_ENT (obj);
  Dwg_AECDbAnchorPointToEnt *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorEntToEnt, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorEntToEnt, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorPointToEnt, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorPointToEnt, version, BS, 80);
#endif
}
