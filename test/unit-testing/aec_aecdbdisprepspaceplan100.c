// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPSPACEPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPSPACEPLAN100 *_obj
      = dwg_object_to_AEC_AECDBDISPREPSPACEPLAN100 (obj);
  Dwg_AECDbDispRepSpacePlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepSpace, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepSpace, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepSpacePlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepSpacePlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepSpacePlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepSpacePlan100, version, BS, 80);
#endif
}
