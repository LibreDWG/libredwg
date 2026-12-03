// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_CONTOURVIEW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_CONTOURVIEW *_obj = dwg_object_to_AECC_CONTOURVIEW (obj);
  Dwg_AECCDbViewContour *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbViewContour, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbViewContour, version, BS, 80);
#endif
}
