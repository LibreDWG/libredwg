// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_COL_CONNECTOR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_COL_CONNECTOR *_obj
      = dwg_object_to_AEC_DISP_REP_COL_CONNECTOR (obj);
  Dwg_AECCUDbDispRepColConnector *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbDispRepColConnector, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbDispRepColConnector, version, BS, 80);
#endif
}
