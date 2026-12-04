// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBSTDPARTRES_LINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBSTDPARTRES_LINE *_obj
      = dwg_object_to_ACDBSTDPARTRES_LINE (obj);
  Dwg_AcDbStdPartRes_LineImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDbStdPartRes_LineImpl, unknown_8a, BS);
#endif
}
