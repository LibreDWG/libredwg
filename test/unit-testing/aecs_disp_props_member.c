// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_DISP_PROPS_MEMBER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_DISP_PROPS_MEMBER *_obj
      = dwg_object_to_AECS_DISP_PROPS_MEMBER (obj);
  Dwg_AECSDbDispPropsMember *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMember, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbDispPropsMember, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbDispPropsMember, is_disable_cusom_blocks,
                     RC);
#endif
}
