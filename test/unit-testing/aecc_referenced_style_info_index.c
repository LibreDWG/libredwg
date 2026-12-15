// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REFERENCED_STYLE_INFO_INDEX
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REFERENCED_STYLE_INFO_INDEX *_obj
      = dwg_object_to_AECC_REFERENCED_STYLE_INFO_INDEX (obj);
  Dwg_AECCDbReferencedStyleInfoIndex *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedStyleInfoIndex, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbReferencedStyleInfoIndex, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedStyleInfoIndex, num_items, BL);
#endif
}
