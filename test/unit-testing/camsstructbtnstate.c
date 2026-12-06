// unstable
#define DWG_TYPE DWG_TYPE_CAMSSTRUCTBTNSTATE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  Dwg_Object_CAMSSTRUCTBTNSTATE *_obj = dwg_object_to_CAMSSTRUCTBTNSTATE (obj);
  Dwg_StructBtnStateImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), StructBtnStateImpl, state, B);
}
