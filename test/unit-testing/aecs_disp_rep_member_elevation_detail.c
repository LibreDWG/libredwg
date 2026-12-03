// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_DISP_REP_MEMBER_ELEVATION_DETAIL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_DISP_REP_MEMBER_ELEVATION_DETAIL *_obj
      = dwg_object_to_AECS_DISP_REP_MEMBER_ELEVATION_DETAIL (obj);
  Dwg_AECSDbDispRepMemberElevationDetail *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AECSDbDispRepMember, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECSDbDispRepMember, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispRepMemberProjected, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECSDbDispRepMemberProjected, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispRepMemberElevationDetail, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbDispRepMemberElevationDetail, version, BS,
                    80);
#endif
}
