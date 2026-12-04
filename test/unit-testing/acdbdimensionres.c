// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBDIMENSIONRES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBDIMENSIONRES *_obj = dwg_object_to_ACDBDIMENSIONRES (obj);
  Dwg_AcDbDimensionResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDbDimensionResImpl, unknown_88, BS);
#endif
}
