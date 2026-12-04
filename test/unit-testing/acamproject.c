// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMPROJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMPROJECT *_obj = dwg_object_to_ACAMPROJECT (obj);
  Dwg_AcAmProjectImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcAmProjectImpl, major, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmProjectImpl, minor, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmProjectImpl, release, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmProjectImpl, build, BS);
#endif
}
