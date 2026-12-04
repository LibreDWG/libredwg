// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW *_obj
      = dwg_object_to_AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW (obj);
  Dwg_AECCDbDispRepSuperelevationDiagram *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbDispRep, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbDispRep, c3d_version, BS, 0x4be);
#endif
}
