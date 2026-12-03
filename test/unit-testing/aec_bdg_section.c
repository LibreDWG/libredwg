// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_BDG_SECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_BDG_SECTION *_obj = dwg_object_to_AEC_BDG_SECTION (obj);
  Dwg_AECDbBdgSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbClipVolRes, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbClipVolRes, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbBdgSection, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbBdgSection, version, BS, 80);
#endif
}
