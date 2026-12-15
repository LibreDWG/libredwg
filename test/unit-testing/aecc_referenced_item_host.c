// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REFERENCED_ITEM_HOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REFERENCED_ITEM_HOST *_obj
      = dwg_object_to_AECC_REFERENCED_ITEM_HOST (obj);
  Dwg_AECCDbReferencedItemHost *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedItemHost, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbReferencedItemHost, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedItemHost, num_unknown_40, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedItemHost, num_unknown_30, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedItemHost, unknown_18, BS);
#endif
}
