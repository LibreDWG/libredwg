// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_BASIC_VIEW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_BASIC_VIEW *_obj = dwg_object_to_AC_AM_BASIC_VIEW (obj);
  Dwg_AcAmBasicViewImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AcMeDGrNodeImpl, unknown_58, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcMeDGrNodeImpl, unknown_5a, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcMeDGrNodeImpl, node_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAm2dStructureNodeImpl, has_name, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmBasicViewImpl, has_guid, B);
#endif
}
