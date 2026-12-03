// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_VARS_DWG_SETUP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_VARS_DWG_SETUP *_obj = dwg_object_to_AEC_VARS_DWG_SETUP (obj);
  Dwg_AECDbVarsDwgSetup *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbVars, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbVars, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbVarsDwgSetup, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, is_scale_on_insert_enabled, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, linear_unit, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, elevation_precision, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, coordinate_precision, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, north_rotation_degrees, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, drawing_scale, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, vertical_scale, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, area_display_unit, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, area_precision, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, volume_display_unit, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, volume_precision, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_state_flag1, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_state_flag2, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_state_flag3, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_dimaltd, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_dimexo, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_dimscale, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, civil_dimaltf, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbVarsDwgSetup, facet_deviation, BD);
#endif
}
