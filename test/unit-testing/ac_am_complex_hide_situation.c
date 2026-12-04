// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_COMPLEX_HIDE_SITUATION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_COMPLEX_HIDE_SITUATION *_obj
      = dwg_object_to_AC_AM_COMPLEX_HIDE_SITUATION (obj);
  Dwg_AcAmComplexHideSituationImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, has_unknown_48, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, has_unknown_58, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_60, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_70, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_74, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_75, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_78, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, num_ids, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_7c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_80, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmComplexHideSituationImpl, unknown_90, BL);
#endif
}
