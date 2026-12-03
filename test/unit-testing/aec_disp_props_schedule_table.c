// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_SCHEDULE_TABLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_SCHEDULE_TABLE *_obj
      = dwg_object_to_AEC_DISP_PROPS_SCHEDULE_TABLE (obj);
  Dwg_AECDbDispPropsScheduleTable *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsScheduleTable, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsScheduleTable, version, BS, 80);
#endif
}
