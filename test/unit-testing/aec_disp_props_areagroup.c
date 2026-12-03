// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_AREAGROUP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_AREAGROUP *_obj
      = dwg_object_to_AEC_DISP_PROPS_AREAGROUP (obj);
  Dwg_AECDbDispPropsAreaGroup *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaGroup, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsAreaGroup, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaGroup, text_height, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsAreaGroup, draw_all_areas, B);
#endif
}
