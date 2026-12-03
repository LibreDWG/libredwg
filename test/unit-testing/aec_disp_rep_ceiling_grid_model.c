// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_CEILING_GRID_MODEL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_CEILING_GRID_MODEL *_obj
      = dwg_object_to_AEC_DISP_REP_CEILING_GRID_MODEL (obj);
  Dwg_AECDbDispRepCeilingGridModel *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepLayoutGrid2d, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepLayoutGrid2d, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepCeilingGrid, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepCeilingGrid, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepCeilingGridModel, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepCeilingGridModel, version, BS, 80);
#endif
}
