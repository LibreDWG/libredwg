// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REFERENCED_STYLE_CACHE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REFERENCED_STYLE_CACHE *_obj
      = dwg_object_to_AECC_REFERENCED_STYLE_CACHE (obj);
  Dwg_AECCDbReferencedStyleCache *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedStyleCache, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbReferencedStyleCache, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedStyleCache, num_styles, BL);
#endif
}
