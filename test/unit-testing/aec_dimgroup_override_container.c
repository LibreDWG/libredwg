// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DIMGROUP_OVERRIDE_CONTAINER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DIMGROUP_OVERRIDE_CONTAINER *_obj
      = dwg_object_to_AEC_DIMGROUP_OVERRIDE_CONTAINER (obj);
  Dwg_AECDbDimensionGroupOverride *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDimensionGroupOverride, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDimensionGroupOverride, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDimensionGroupOverride, num_chains, BL);
#endif
}
