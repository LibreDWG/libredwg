// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_COL_CONSYMMETRIC
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_COL_CONSYMMETRIC *_obj
      = dwg_object_to_AEC_DISP_REP_COL_CONSYMMETRIC (obj);
  Dwg_AECCUDbDispRepColConSymmetric *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbDispRepColConSymmetric, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbDispRepColConSymmetric, version, BS, 80);
#endif
}
