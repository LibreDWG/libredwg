// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDMDISPLAYATTRIBS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACDMDISPLAYATTRIBS *_obj = dwg_object_to_ACDMDISPLAYATTRIBS (obj);
  Dwg_AcDmDisplayAttribsImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_a0, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_a8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_b0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_b8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_c0, B);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_c1, B);
  CHK_SUBCLASS_TYPE ((*aec), AcDmDisplayAttribsImpl, unknown_c2, B);
#endif
}
