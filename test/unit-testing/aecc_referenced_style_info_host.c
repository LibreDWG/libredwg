// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REFERENCED_STYLE_INFO_HOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REFERENCED_STYLE_INFO_HOST *_obj
      = dwg_object_to_AECC_REFERENCED_STYLE_INFO_HOST (obj);
  Dwg_AECCDbReferencedStyleInfoHost *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedStyleInfoHost, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbReferencedStyleInfoHost, c3d_version, BS,
                    0x4be);
#endif
}
