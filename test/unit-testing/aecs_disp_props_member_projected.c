// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_DISP_PROPS_MEMBER_PROJECTED
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_DISP_PROPS_MEMBER_PROJECTED *_obj
      = dwg_object_to_AECS_DISP_PROPS_MEMBER_PROJECTED (obj);
  Dwg_AECSDbDispPropsMemberProjected *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispPropsMember, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECSDbDispPropsMember, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECSDbDispPropsMember, is_disable_cusom_blocks,
                     RC);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMemberProjected, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbDispPropsMemberProjected, version, BS, 80);
#endif
}
