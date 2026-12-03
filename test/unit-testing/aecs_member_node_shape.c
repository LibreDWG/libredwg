// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECS_MEMBER_NODE_SHAPE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECS_MEMBER_NODE_SHAPE *_obj
      = dwg_object_to_AECS_MEMBER_NODE_SHAPE (obj);
  Dwg_AECSDbMemberNodeShape *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbMemberNodeShape, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbMemberNodeShape, version, BS, 80);
#endif
}
