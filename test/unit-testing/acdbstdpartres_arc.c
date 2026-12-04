// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBSTDPARTRES_ARC
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBSTDPARTRES_ARC *_obj = dwg_object_to_ACDBSTDPARTRES_ARC (obj);
  Dwg_AcDbStdPartRes_ArcImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDbStdPartRes_ArcImpl, unknown_8a, BS);
#endif
}
