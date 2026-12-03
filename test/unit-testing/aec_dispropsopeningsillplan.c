// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPROPSOPENINGSILLPLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPROPSOPENINGSILLPLAN *_obj
      = dwg_object_to_AEC_DISPROPSOPENINGSILLPLAN (obj);
  Dwg_AECDbDispPropsOpeningSillPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningSillPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsOpeningSillPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningSillPlan, sill_a_extension,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningSillPlan, sill_b_extension,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningSillPlan, sill_a_depth, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningSillPlan, sill_b_depth, BD);
#endif
}
