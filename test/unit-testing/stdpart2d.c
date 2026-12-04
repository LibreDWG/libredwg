// DEBUGGING
#define DWG_TYPE DWG_TYPE_STDPART2D
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_STDPART2D *_obj = dwg_object_to_STDPART2D (obj);
  Dwg_AmgStdPart *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AmgBhBgEntity, major_version, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AmgBhBgEntity, minor_version, BL);
#endif
}
