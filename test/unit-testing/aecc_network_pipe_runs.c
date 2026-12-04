// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NETWORK_PIPE_RUNS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NETWORK_PIPE_RUNS *_obj
      = dwg_object_to_AECC_NETWORK_PIPE_RUNS (obj);
  Dwg_AECCDbNetworkPipeRunsDataObject *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbNetworkPipeRunsDataObject, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbNetworkPipeRunsDataObject, c3d_version, BS,
                    0x4be);
#endif
}
