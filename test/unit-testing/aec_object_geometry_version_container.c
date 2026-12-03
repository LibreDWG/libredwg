// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_OBJECT_GEOMETRY_VERSION_CONTAINER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_OBJECT_GEOMETRY_VERSION_CONTAINER *_obj
      = dwg_object_to_AEC_OBJECT_GEOMETRY_VERSION_CONTAINER (obj);
  Dwg_AECDbObjectGeometryVersionContainer *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbObjectGeometryVersionContainer, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbObjectGeometryVersionContainer, version, BS,
                    80);
#endif
}
