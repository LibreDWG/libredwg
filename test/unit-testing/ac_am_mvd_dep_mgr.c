// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_MVD_DEP_MGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_MVD_DEP_MGR *_obj = dwg_object_to_AC_AM_MVD_DEP_MGR (obj);
  Dwg_AcAmMVDdepMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
#endif
}
