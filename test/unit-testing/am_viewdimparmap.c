// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_VIEWDIMPARMAP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_VIEWDIMPARMAP *_obj = dwg_object_to_AM_VIEWDIMPARMAP (obj);
  Dwg_AcDmViewDimParMapImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
