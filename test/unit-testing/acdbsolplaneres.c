// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBSOLPLANERES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBSOLPLANERES *_obj = dwg_object_to_ACDBSOLPLANERES (obj);
  Dwg_AcDbSolPlaneResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDbSurfaceResImpl, unknown_88, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDbSurfaceResImpl, unknown_8c, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDbSurfaceResImpl, unknown_90, BL);
#endif
}
