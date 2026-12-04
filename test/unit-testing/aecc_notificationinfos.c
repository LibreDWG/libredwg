// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NOTIFICATIONINFOS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NOTIFICATIONINFOS *_obj
      = dwg_object_to_AECC_NOTIFICATIONINFOS (obj);
  Dwg_AECCDbVAlignNotificationInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignNotificationInfos, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignNotificationInfos, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignNotificationInfos, unknown_38, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignNotificationInfos, unknown_39, B);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignNotificationInfos, unknown_3a, B);
#endif
}
