// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMPPTEMPLATEMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMPPTEMPLATEMGR *_obj = dwg_object_to_ACMPPTEMPLATEMGR (obj);
  Dwg_AcmPPTemplateMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcmPPTemplateMgrImpl, mgr_version, BL);
#endif
}
