// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_OPENING
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_OPENING *_obj = dwg_object_to_AEC_OPENING (obj);
  Dwg_AECDbOpening *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbOpeningBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbOpeningBase, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbOpening, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbOpening, version, BS, 80);
#endif
}
