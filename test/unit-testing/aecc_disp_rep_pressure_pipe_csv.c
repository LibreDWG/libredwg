// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DISP_REP_PRESSURE_PIPE_CSV
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DISP_REP_PRESSURE_PIPE_CSV *_obj
      = dwg_object_to_AECC_DISP_REP_PRESSURE_PIPE_CSV (obj);
  Dwg_AECCDbDispRepPressurePipeCSV *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbDispRep, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCDbDispRep, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbDispRepPressurePipeCSV, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbDispRepPressurePipeCSV, c3d_version, BS,
                    0x4be);
#endif
}
