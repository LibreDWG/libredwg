// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_OPENINGBASE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_OPENINGBASE *_obj = dwg_object_to_AEC_OPENINGBASE (obj);
  Dwg_AECDbOpeningBase *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbOpeningBase, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbOpeningBase, version, BS, 80);
#endif
}
