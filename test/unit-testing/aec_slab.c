// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_SLAB
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_SLAB *_obj = dwg_object_to_AEC_SLAB (obj);
  Dwg_AECDbSlab *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbSlabBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbSlabBase, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbSlab, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbSlab, version, BS, 80);
#endif
}
