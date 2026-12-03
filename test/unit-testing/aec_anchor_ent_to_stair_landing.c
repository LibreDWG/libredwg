// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_ENT_TO_STAIR_LANDING
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_ENT_TO_STAIR_LANDING *_obj
      = dwg_object_to_AEC_ANCHOR_ENT_TO_STAIR_LANDING (obj);
  Dwg_AECDbAnchorEntToStairLanding *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorEntToCurve, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorEntToCurve, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorEntToStairLanding, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorEntToStairLanding, version, BS, 80);
#endif
}
