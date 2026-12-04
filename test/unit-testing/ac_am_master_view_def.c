// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_MASTER_VIEW_DEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_MASTER_VIEW_DEF *_obj
      = dwg_object_to_AC_AM_MASTER_VIEW_DEF (obj);
  Dwg_AcAmMasterViewDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeDGrNodeImpl, unknown_58, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeDGrNodeImpl, unknown_5a, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeDGrNodeImpl, node_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcAm2dStructureNodeImpl, has_name, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmBasicViewDefImpl, unknown_80, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmBasicViewDefImpl, unknown_84, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmBasicViewDefImpl, has_guid, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmMasterViewDefImpl, num_structs, BL);
#endif
}
