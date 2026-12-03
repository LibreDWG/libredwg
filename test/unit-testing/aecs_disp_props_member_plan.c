// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_DISP_PROPS_MEMBER_PLAN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_DISP_PROPS_MEMBER_PLAN *_obj
      = dwg_object_to_AECS_DISP_PROPS_MEMBER_PLAN (obj);
  Dwg_AECSDbDispPropsMemberPlan *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECSDbDispPropsMember, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECSDbDispPropsMember, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECSDbDispPropsMember,
                     is_disable_cusom_blocks, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispPropsMemberProjected, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECSDbDispPropsMemberProjected, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlan, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbDispPropsMemberPlan, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlan, cut_plane, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberPlan, rc72, RC);
#endif
}
