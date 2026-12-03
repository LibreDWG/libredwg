// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_MVBLOCK_REF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_MVBLOCK_REF *_obj = dwg_object_to_AEC_MVBLOCK_REF (obj);
  Dwg_AECDbMvBlockRef *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbBlockRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbBlockRef, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbMvBlockRef, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbMvBlockRef, version, BS, 80);
#endif
}
