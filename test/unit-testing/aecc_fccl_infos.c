// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_FCCL_INFOS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_FCCL_INFOS *_obj = dwg_object_to_AECC_FCCL_INFOS (obj);
  Dwg_AECCDbVAlignFreeCurveConstraintLockInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFreeCurveConstraintLockInfos,
                     c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFreeCurveConstraintLockInfos,
                    c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFreeCurveConstraintLockInfos,
                     num_infos, BL);
#endif
}
