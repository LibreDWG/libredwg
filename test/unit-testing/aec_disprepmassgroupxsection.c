// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPREPMASSGROUPXSECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPREPMASSGROUPXSECTION *_obj
      = dwg_object_to_AEC_DISPREPMASSGROUPXSECTION (obj);
  Dwg_AECDbDispRepMassGroupXSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepMassGroup, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepMassGroup, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepMassGroupXSection, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepMassGroupXSection, version, BS, 80);
#endif
}
