// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPROOFSLABPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPROOFSLABPLAN100 *_obj
      = dwg_object_to_AEC_AECDBDISPREPROOFSLABPLAN100 (obj);
  Dwg_AECDbDispRepRoofSlabPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepSlab, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepSlab, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepSlabPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepSlabPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepRoofSlabPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepRoofSlabPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepRoofSlabPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepRoofSlabPlan100, version, BS, 80);
#endif
}
