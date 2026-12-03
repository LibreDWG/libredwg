// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_DISP_PROPS_MEMBER_PLAN_SKETCH
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_DISP_PROPS_MEMBER_PLAN_SKETCH *_obj
      = dwg_object_to_AECS_DISP_PROPS_MEMBER_PLAN_SKETCH (obj);
  Dwg_AECSDbDispPropsMemberPlanSketch *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECSDbDispPropsMember, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECSDbDispPropsMember, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECSDbDispPropsMember,
                     is_disable_cusom_blocks, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AECSDbDispPropsMemberProjected, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECSDbDispPropsMemberProjected, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispPropsMemberPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECSDbDispPropsMemberPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispPropsMemberPlan, cut_plane, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispPropsMemberPlan, rc72, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlanSketch, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbDispPropsMemberPlanSketch, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlanSketch, start_offset,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlanSketch, end_offset, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlanSketch, offset, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlanSketch, rc73, RC);
#endif
}
