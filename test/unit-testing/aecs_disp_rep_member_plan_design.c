// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_DISP_REP_MEMBER_PLAN_DESIGN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_DISP_REP_MEMBER_PLAN_DESIGN *_obj
      = dwg_object_to_AECS_DISP_REP_MEMBER_PLAN_DESIGN (obj);
  Dwg_AECSDbDispRepMemberPlanDesign *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECSDbDispRepMember, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECSDbDispRepMember, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECSDbDispRepMemberProjected, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECSDbDispRepMemberProjected, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispRepMemberPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECSDbDispRepMemberPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispRepMemberPlanDesign, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbDispRepMemberPlanDesign, version, BS, 80);
#endif
}
