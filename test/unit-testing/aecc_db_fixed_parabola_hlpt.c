// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_FIXED_PARABOLA_HLPT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_FIXED_PARABOLA_HLPT *_obj
      = dwg_object_to_AECC_DB_FIXED_PARABOLA_HLPT (obj);
  Dwg_AECCDbVAlignFixedParabolaHLPtInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFixedParabolaHLPtInfos, c3d_version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFixedParabolaHLPtInfos, c3d_version,
                    BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFixedParabolaHLPtInfos, num_entities,
                     BL);
#endif
}
