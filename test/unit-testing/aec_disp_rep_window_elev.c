// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_REP_WINDOW_ELEV
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_REP_WINDOW_ELEV *_obj
      = dwg_object_to_AEC_DISP_REP_WINDOW_ELEV (obj);
  Dwg_AECDbDispRepWindowElev *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepOpeningBase, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepOpeningBase, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepWindow, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepWindow, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepWindowModel, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepWindowModel, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepWindowElev, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepWindowElev, version, BS, 80);
#endif
}
