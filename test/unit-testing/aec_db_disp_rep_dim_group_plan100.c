// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DB_DISP_REP_DIM_GROUP_PLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DB_DISP_REP_DIM_GROUP_PLAN100 *_obj
      = dwg_object_to_AEC_DB_DISP_REP_DIM_GROUP_PLAN100 (obj);
  Dwg_AECDbDispRepDimGroupPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepDimGroup, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepDimGroup, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepDimGroupPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepDimGroupPlan100, version, BS, 80);
#endif
}
