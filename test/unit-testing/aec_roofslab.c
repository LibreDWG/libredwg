// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ROOFSLAB
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_ROOFSLAB *_obj = dwg_object_to_AEC_ROOFSLAB (obj);
  Dwg_AECDbRoofSlab *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbSlabBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbSlabBase, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbRoofSlab, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbRoofSlab, version, BS, 80);
#endif
}
