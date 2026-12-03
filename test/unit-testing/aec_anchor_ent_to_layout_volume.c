// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME *_obj
      = dwg_object_to_AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME (obj);
  Dwg_AECDbAnchorEntToLayoutVolume *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorEntToLayoutNode, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorEntToLayoutNode, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorEntToLayoutCell, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorEntToLayoutCell, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorEntToLayoutVolume, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorEntToLayoutVolume, version, BS, 80);
#endif
}
