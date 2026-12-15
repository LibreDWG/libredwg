// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_GEOMETRY_ELLIPARC2D
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECCU_COL_GEOMETRY_ELLIPARC2D *_obj
      = dwg_object_to_AECCU_COL_GEOMETRY_ELLIPARC2D (obj);
  Dwg_AECCUDbColEllipArc2d *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCUDbColObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCUDbColObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCUDbColGeometry, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCUDbColGeometry, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColEllipArc2d, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColEllipArc2d, version, BS, 80);
#endif
}
