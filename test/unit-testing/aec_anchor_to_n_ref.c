// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_TO_N_REF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_TO_N_REF *_obj
      = dwg_object_to_AEC_ANCHOR_TO_N_REF (obj);
  Dwg_AECDbAnchorToNRef *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToNRef, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorToNRef, version, BS, 80);
#endif
}
