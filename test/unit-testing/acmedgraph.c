// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMEDGRAPH
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMEDGRAPH *_obj = dwg_object_to_ACMEDGRAPH (obj);
  Dwg_AcMeDGraphImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
