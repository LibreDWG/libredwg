// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_POINTCLOUD_DATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_POINTCLOUD_DATA *_obj
      = dwg_object_to_AECC_POINTCLOUD_DATA (obj);
  Dwg_AECCDbPointCloudData *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudData, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbPointCloudData, c3d_version, BS, 0x4be);
#endif
}
