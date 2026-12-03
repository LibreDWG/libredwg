// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_MASS_ELEM_RCP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_MASS_ELEM_RCP *_obj
      = dwg_object_to_AEC_DISP_REP_MASS_ELEM_RCP (obj);
  Dwg_AECDbDispRepMassElemRcp *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepMassElem, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepMassElem, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepMassElemSchem, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepMassElemSchem, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepMassElemRcp, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepMassElemRcp, version, BS, 80);
#endif
}
