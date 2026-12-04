// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTITEMFILTERSTDPARTS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTITEMFILTERSTDPARTS *_obj
      = dwg_object_to_AMDTITEMFILTERSTDPARTS (obj);
  Dwg_AmdtItemFilterStdPartsImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AmdtItemFilterImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AmdtItemFilterImpl, is_on, B);
  CHK_SUBCLASS_TYPE (aec->base, AmdtItemFilterCustomImpl, oper, BL);
  CHK_SUBCLASS_TYPE (aec->base, AmdtItemFilterCustomImpl, unknown_58, BL);
#endif
}
