// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_EXTENDED_TAG_TO_ENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_EXTENDED_TAG_TO_ENT *_obj
      = dwg_object_to_AEC_ANCHOR_EXTENDED_TAG_TO_ENT (obj);
  Dwg_AECDbAnchorExtendedTagToEnt *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorTagToEnt, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorTagToEnt, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorExtendedTagToEnt, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorExtendedTagToEnt, version, BS, 80);
#endif
}
