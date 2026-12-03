// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_ZONE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_ZONE *_obj
      = dwg_object_to_AEC_DISP_PROPS_ZONE (obj);
  Dwg_AECDbDispPropsZone *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsZone, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsZone, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsZone, is_user_defined_scaling, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsZone, name_text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsZone, is_draw_all_zones, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsZone, arrow_size, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsZone, unknown_c8, BD);
#endif
}
