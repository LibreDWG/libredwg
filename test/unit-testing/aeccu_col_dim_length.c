// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_DIM_LENGTH
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECCU_COL_DIM_LENGTH *_obj
      = dwg_object_to_AECCU_COL_DIM_LENGTH (obj);
  Dwg_AECCUDbColDimLength *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbEntity, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCUDbColObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCUDbColObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCUDbColModelLimit, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCUDbColModelLimit, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCUDbColModelDimension, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCUDbColModelDimension, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColDimLength, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColDimLength, version, BS, 80);
#endif
}
