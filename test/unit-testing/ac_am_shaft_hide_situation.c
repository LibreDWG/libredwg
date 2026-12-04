// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_SHAFT_HIDE_SITUATION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_SHAFT_HIDE_SITUATION *_obj
      = dwg_object_to_AC_AM_SHAFT_HIDE_SITUATION (obj);
  Dwg_AcAmShaftHideSituationImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_38, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_40, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_48, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_50, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, chain_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, unknown_b8, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, unknown_bc, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_58, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_path_groups, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_140, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_148, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmHideSituationImpl, num_paths_150, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_19c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1a0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1a4, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1b0, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1b4, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1b5, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1b8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1bc, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1c8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1cc, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, unknown_1cd, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmShaftHideSituationImpl, num_internals, BL);
#endif
}
