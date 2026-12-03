// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_LEAD_ENT_TO_NODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_LEAD_ENT_TO_NODE *_obj
      = dwg_object_to_AEC_ANCHOR_LEAD_ENT_TO_NODE (obj);
  Dwg_AECDbAnchorLeadEntToNode *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorEntToLayoutNode, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorEntToLayoutNode, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorLeadEntToNode, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorLeadEntToNode, version, BS, 80);
#endif
}
