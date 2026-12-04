// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK *_obj
      = dwg_object_to_AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK (obj);
  Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFixedParabolaHLPtPatsPeakInfos,
                     c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFixedParabolaHLPtPatsPeakInfos,
                    c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFixedParabolaHLPtPatsPeakInfos,
                     num_infos, BL);
#endif
}
