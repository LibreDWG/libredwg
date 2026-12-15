// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NETWORK_TRUESECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NETWORK_TRUESECTION *_obj
      = dwg_object_to_AECC_NETWORK_TRUESECTION (obj);
  Dwg_AECCDbTrueSectionPipeNetwork *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbTrueSectionPipeNetwork, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbTrueSectionPipeNetwork, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbTrueSectionPipeNetwork, num_items, BL);
#endif
}
