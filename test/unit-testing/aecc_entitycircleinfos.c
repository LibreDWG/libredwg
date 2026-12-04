// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ENTITYCIRCLEINFOS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_ENTITYCIRCLEINFOS *_obj
      = dwg_object_to_AECC_ENTITYCIRCLEINFOS (obj);
  Dwg_AECCDbVAlignFreeCircleInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFreeCircleInfos, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFreeCircleInfos, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFreeCircleInfos, num_entities, BL);
#endif
}
