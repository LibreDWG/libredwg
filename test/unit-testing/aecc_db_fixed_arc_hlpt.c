// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_FIXED_ARC_HLPT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_FIXED_ARC_HLPT *_obj
      = dwg_object_to_AECC_DB_FIXED_ARC_HLPT (obj);
  Dwg_AECCDbVAlignFixedArcHLPtInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFixedArcHLPtInfos, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFixedArcHLPtInfos, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFixedArcHLPtInfos, num_entities, BL);
#endif
}
