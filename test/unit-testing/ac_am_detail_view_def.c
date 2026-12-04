// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_DETAIL_VIEW_DEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_DETAIL_VIEW_DEF *_obj
      = dwg_object_to_AC_AM_DETAIL_VIEW_DEF (obj);
  Dwg_AcAmDetailViewDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeDGrNodeImpl, unknown_58, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeDGrNodeImpl, unknown_5a, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcMeDGrNodeImpl, node_flags, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcAm2dStructureNodeImpl, has_name, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmBasicViewDefImpl, unknown_80, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmBasicViewDefImpl, unknown_84, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmBasicViewDefImpl, has_guid, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_150, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_168, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_16c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_170, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_174, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_178, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_17c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_180, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_184, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_188, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_18c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_190, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmDetailViewDefImpl, unknown_194, BL);
#endif
}
