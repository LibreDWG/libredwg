// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDMVIEWGEOM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACDMVIEWGEOM *_obj = dwg_object_to_ACDMVIEWGEOM (obj);
  Dwg_AcDmViewGeometryImpl *aec = &_obj->am;

#endif
}
