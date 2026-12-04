// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBCYLINDERRES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBCYLINDERRES *_obj = dwg_object_to_ACDBCYLINDERRES (obj);
  Dwg_AcDbCylinderResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDbSurfaceResImpl, unknown_88, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDbSurfaceResImpl, unknown_8c, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDbSurfaceResImpl, unknown_90, BL);
#endif
}
