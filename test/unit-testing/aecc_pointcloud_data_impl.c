// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_POINTCLOUD_DATA_IMPL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_POINTCLOUD_DATA_IMPL *_obj
      = dwg_object_to_AECC_POINTCLOUD_DATA_IMPL (obj);
  Dwg_AECCDbPointCloudDataImpl *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, num_elevation_ranges,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_50, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_58, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_60, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_68, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_6c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_70, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_74, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, num_source_files, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_90, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_91, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_92, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_93, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_94, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_98, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_a0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_a8, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointCloudDataImpl, unknown_ac, BL);
#endif
}
