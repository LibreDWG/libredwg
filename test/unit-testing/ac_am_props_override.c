// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_PROPS_OVERRIDE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_PROPS_OVERRIDE *_obj
      = dwg_object_to_AC_AM_PROPS_OVERRIDE (obj);
  Dwg_AcAmPropertiesOverrideImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_38, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_3c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, num_ids_48, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_40, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_44, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_50, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, num_ids_60, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_54, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmPropertiesOverrideImpl, unknown_58, BL);
#endif
}
