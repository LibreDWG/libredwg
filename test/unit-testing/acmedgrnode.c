// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMEDGRNODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMEDGRNODE *_obj = dwg_object_to_ACMEDGRNODE (obj);
  Dwg_AcMeDGrNodeImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcMeDGrNodeImpl, unknown_58, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcMeDGrNodeImpl, unknown_5a, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcMeDGrNodeImpl, node_flags, BL);
#endif
}
