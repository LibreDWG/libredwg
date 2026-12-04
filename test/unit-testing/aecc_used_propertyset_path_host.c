// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_USED_PROPERTYSET_PATH_HOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_USED_PROPERTYSET_PATH_HOST *_obj
      = dwg_object_to_AECC_USED_PROPERTYSET_PATH_HOST (obj);
  Dwg_AECCDbUsedPropertySetPathHost *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbUsedPropertySetPathHost, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbUsedPropertySetPathHost, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbUsedPropertySetPathHost, num_mappings, BL);
#endif
}
