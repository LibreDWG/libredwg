// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDIMBREAKPERSREACTOR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMDIMBREAKPERSREACTOR *_obj
      = dwg_object_to_ACMDIMBREAKPERSREACTOR (obj);
  Dwg_AcmDimBreakPersReactorImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcmDimBreakPersReactorImpl, unknown_0, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmDimBreakPersReactorImpl, unknown_2, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmDimBreakPersReactorImpl, num_breaks, BL);
#endif
}
