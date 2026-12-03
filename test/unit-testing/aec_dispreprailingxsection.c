// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPREPRAILINGXSECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPREPRAILINGXSECTION *_obj
      = dwg_object_to_AEC_DISPREPRAILINGXSECTION (obj);
  Dwg_AECDbDispRepRailingXSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepRailing, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepRailing, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepRailingXSection, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepRailingXSection, version, BS, 80);
#endif
}
