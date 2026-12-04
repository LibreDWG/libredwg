// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ENTITYEXTENDPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_ENTITYEXTENDPARAM *_obj
      = dwg_object_to_AECC_ENTITYEXTENDPARAM (obj);
  Dwg_AECCDbVAlignFreeParabolaPassPtInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFreeParabolaPassPtInfos, c3d_version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFreeParabolaPassPtInfos, c3d_version,
                    BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFreeParabolaPassPtInfos, num_entities,
                     BL);
#endif
}
