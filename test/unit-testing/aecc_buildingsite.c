// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_BUILDINGSITE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECC_BUILDINGSITE *_obj = dwg_object_to_AECC_BUILDINGSITE (obj);
  Dwg_AECCDbBuildingSite *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbBlockRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbBlockRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbMvBlockRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbMvBlockRef, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingSite, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbBuildingSite, c3d_version, BS, 0x4be);
#endif
}
