// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTACMWBLOCKBOMENTITY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AMDTACMWBLOCKBOMENTITY *_obj
      = dwg_object_to_AMDTACMWBLOCKBOMENTITY (obj);
  Dwg_AmdtAcmWblockBomEntityImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmdtAcmWblockBomEntityImpl, unknown_8, BL);
#endif
}
