// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_ENT_TO_LAYOUT_CELL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_ENT_TO_LAYOUT_CELL *_obj
      = dwg_object_to_AEC_ANCHOR_ENT_TO_LAYOUT_CELL (obj);
  Dwg_AECDbAnchorEntToLayoutCell *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorEntToLayoutNode, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorEntToLayoutNode, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorEntToLayoutCell, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorEntToLayoutCell, version, BS, 80);
#endif
}
