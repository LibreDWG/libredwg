// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPLAYTHEME
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_DISPLAYTHEME *_obj = dwg_object_to_AEC_DISPLAYTHEME (obj);
  Dwg_AECDbDisplayTheme *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDisplayTheme, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDisplayTheme, version, BS, 80);
#endif
}
