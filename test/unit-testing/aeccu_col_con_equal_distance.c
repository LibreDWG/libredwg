// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_CON_EQUAL_DISTANCE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECCU_COL_CON_EQUAL_DISTANCE *_obj
      = dwg_object_to_AECCU_COL_CON_EQUAL_DISTANCE (obj);
  Dwg_AECCUDbColConEqualDistance *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbEntity, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCUDbColObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCUDbColObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCUDbColWorkPlaneLimit, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCUDbColWorkPlaneLimit, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCUDbColConstraint, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCUDbColConstraint, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColConEqualDistance, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColConEqualDistance, version, BS, 80);
#endif
}
