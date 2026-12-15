// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_DIM_MINOR_RADIUS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECCU_COL_DIM_MINOR_RADIUS *_obj
      = dwg_object_to_AECCU_COL_DIM_MINOR_RADIUS (obj);
  Dwg_AECCUDbColDimMinorRadius *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbEntity, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbEntity, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCUDbColObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECCUDbColObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCUDbColWorkPlaneLimit, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCUDbColWorkPlaneLimit, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCUDbColDimension, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCUDbColDimension, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCUDbColDimRadius, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCUDbColDimRadius, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColDimMinorRadius, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColDimMinorRadius, version, BS, 80);
#endif
}
