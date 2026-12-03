// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPROPSXSECTIONWALL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPROPSXSECTIONWALL *_obj
      = dwg_object_to_AEC_DISPROPSXSECTIONWALL (obj);
  Dwg_AECDbDispPropsWallXSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsXSectionCmn, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsXSectionCmn, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWallXSection, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWallXSection, version, BS, 80);
#endif
}
