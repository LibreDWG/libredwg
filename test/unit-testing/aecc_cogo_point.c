// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_COGO_POINT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECC_COGO_POINT *_obj = dwg_object_to_AECC_COGO_POINT (obj);
  Dwg_AECCDbCogoPoint *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbCogoPoint, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbCogoPoint, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCogoPoint, unknown_20, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCogoPoint, unknown_24, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbCogoPoint, has_properties, B);
#endif
}
