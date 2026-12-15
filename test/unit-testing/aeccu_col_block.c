// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_BLOCK
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECCU_COL_BLOCK *_obj = dwg_object_to_AECCU_COL_BLOCK (obj);
  Dwg_AECCUDbColBlock *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCUDbColObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCUDbColObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColBlock, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColBlock, version, BS, 80);
#endif
}
