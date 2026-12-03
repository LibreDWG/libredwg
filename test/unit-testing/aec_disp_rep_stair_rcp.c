// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_STAIR_RCP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_STAIR_RCP *_obj
      = dwg_object_to_AEC_DISP_REP_STAIR_RCP (obj);
  Dwg_AECDbDispRepStairRcp *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepStair, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepStair, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepStairPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepStairPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepStairRcp, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepStairRcp, version, BS, 80);
#endif
}
