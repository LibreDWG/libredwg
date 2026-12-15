// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECCU_COL_MODIFIER_TRANSITION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECCU_COL_MODIFIER_TRANSITION *_obj
      = dwg_object_to_AECCU_COL_MODIFIER_TRANSITION (obj);
  Dwg_AECCUDbColModTransition *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCUDbColObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCUDbColObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCUDbColModifier, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCUDbColModifier, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECCUDbColModTransition, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCUDbColModTransition, version, BS, 80);
#endif
}
