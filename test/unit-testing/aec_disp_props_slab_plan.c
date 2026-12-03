// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_SLAB_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_SLAB_PLAN *_obj
      = dwg_object_to_AEC_DISP_PROPS_SLAB_PLAN (obj);
  Dwg_AECDbDispPropsSlabPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsSlab, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsSlab, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsSlabPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsSlabPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsSlabPlan, cut_plane, BD);
#endif
}
