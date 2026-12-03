// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPCOLUMNGRIDPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPCOLUMNGRIDPLAN100 *_obj
      = dwg_object_to_AEC_AECDBDISPREPCOLUMNGRIDPLAN100 (obj);
  Dwg_AECDbDispRepColumnGridPlan100 *aec = &_obj->aec;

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
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepColumnGrid, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepColumnGrid, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepColumnGridPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepColumnGridPlan100, version, BS, 80);
#endif
}
