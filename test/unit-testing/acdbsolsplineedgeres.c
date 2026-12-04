// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBSOLSPLINEEDGERES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBSOLSPLINEEDGERES *_obj
      = dwg_object_to_ACDBSOLSPLINEEDGERES (obj);
  Dwg_AcDbSolSplineEdgeResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDbSolCurveResImpl, subent_type, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDbSolCurveResImpl, subent_index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDbSolCurveResImpl, unknown_90, BL);
#endif
}
