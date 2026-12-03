// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_FREE_RAILING_TO_STAIR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_FREE_RAILING_TO_STAIR *_obj
      = dwg_object_to_AEC_ANCHOR_FREE_RAILING_TO_STAIR (obj);
  Dwg_AECDbAnchorFreeRailingToStair *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorRailing, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorRailing, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorFreeRailingToStair, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorFreeRailingToStair, version, BS, 80);
#endif
}
