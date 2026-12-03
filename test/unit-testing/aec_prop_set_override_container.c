// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_PROP_SET_OVERRIDE_CONTAINER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_PROP_SET_OVERRIDE_CONTAINER *_obj
      = dwg_object_to_AEC_PROP_SET_OVERRIDE_CONTAINER (obj);
  Dwg_AECDbPropSetOverrideContainer *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbPropSetOverrideContainer, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbPropSetOverrideContainer, version, BS, 80);
#endif
}
