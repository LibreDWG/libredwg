// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_ANCHOR_ENT_TO_NODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_ANCHOR_ENT_TO_NODE *_obj
      = dwg_object_to_AEC_DISP_REP_ANCHOR_ENT_TO_NODE (obj);
  Dwg_AECDbDispRepAnchorEntToNode *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepAnchorEntToNode, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepAnchorEntToNode, version, BS, 80);
#endif
}
