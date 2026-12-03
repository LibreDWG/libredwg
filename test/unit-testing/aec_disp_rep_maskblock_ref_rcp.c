// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_MASKBLOCK_REF_RCP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_MASKBLOCK_REF_RCP *_obj
      = dwg_object_to_AEC_DISP_REP_MASKBLOCK_REF_RCP (obj);
  Dwg_AECDbDispRepMaskBlockRefRcp *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepMaskBlockRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepMaskBlockRef, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepMaskBlockRefRcp, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepMaskBlockRefRcp, version, BS, 80);
#endif
}
