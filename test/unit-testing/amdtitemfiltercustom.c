// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTITEMFILTERCUSTOM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTITEMFILTERCUSTOM *_obj
      = dwg_object_to_AMDTITEMFILTERCUSTOM (obj);
  Dwg_AmdtItemFilterCustomImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AmdtItemFilterImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AmdtItemFilterImpl, is_on, B);
  CHK_SUBCLASS_TYPE ((*aec), AmdtItemFilterCustomImpl, oper, BL);
  CHK_SUBCLASS_TYPE ((*aec), AmdtItemFilterCustomImpl, unknown_58, BL);
#endif
}
