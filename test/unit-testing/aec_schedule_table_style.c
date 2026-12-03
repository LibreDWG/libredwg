// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_SCHEDULE_TABLE_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_SCHEDULE_TABLE_STYLE *_obj
      = dwg_object_to_AEC_SCHEDULE_TABLE_STYLE (obj);
  Dwg_AECDbScheduleTableStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbScheduleTableStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbScheduleTableStyle, version, BS, 80);
#endif
}
