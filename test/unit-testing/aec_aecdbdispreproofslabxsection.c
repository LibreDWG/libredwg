// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPROOFSLABXSECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPROOFSLABXSECTION *_obj
      = dwg_object_to_AEC_AECDBDISPREPROOFSLABXSECTION (obj);
  Dwg_AECDbDispRepRoofSlabXSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepSlab, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepSlab, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepRoofSlab, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepRoofSlab, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepRoofSlabXSection, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepRoofSlabXSection, version, BS, 80);
#endif
}
