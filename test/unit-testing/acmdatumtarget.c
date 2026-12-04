// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMDATUMTARGET
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACMDATUMTARGET *_obj = dwg_object_to_ACMDATUMTARGET (obj);
  Dwg_AcmDatumTargetImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcmDatumTargetImpl, target_type, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcmDatumTargetImpl, unknown_148, B);
#endif
}
