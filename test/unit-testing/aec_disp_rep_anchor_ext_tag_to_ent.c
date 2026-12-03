// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT *_obj
      = dwg_object_to_AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT (obj);
  Dwg_AECDbDispRepAnchorExtendedTagToEnt *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepAnchorTagToEnt, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepAnchorTagToEnt, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepAnchorExtendedTagToEnt, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepAnchorExtendedTagToEnt, version, BS,
                    80);
#endif
}
