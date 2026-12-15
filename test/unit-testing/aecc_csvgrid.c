// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_CSVGRID
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECC_CSVGRID *_obj = dwg_object_to_AECC_CSVGRID (obj);
  Dwg_AECCDbCSVGrid *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbCSVGrid, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbCSVGrid, c3d_version, BS, 0x4be);
#endif
}
