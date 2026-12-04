// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_MAPPER_CACHE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_MAPPER_CACHE *_obj = dwg_object_to_AC_AM_MAPPER_CACHE (obj);
  Dwg_AcAmMapperCacheImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmMapperCacheImpl, num_mappers, BL);
#endif
}
