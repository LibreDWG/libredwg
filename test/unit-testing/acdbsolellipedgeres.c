// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDBSOLELLIPEDGERES
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDBSOLELLIPEDGERES *_obj
      = dwg_object_to_ACDBSOLELLIPEDGERES (obj);
  Dwg_AcDbSolEllipEdgeResImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcDbSolCurveResImpl, subent_type, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDbSolCurveResImpl, subent_index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDbSolCurveResImpl, unknown_90, BL);
#endif
}
