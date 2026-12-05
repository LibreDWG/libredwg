// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTDETAILSYMLABEL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AMDTDETAILSYMLABEL *_obj = dwg_object_to_AMDTDETAILSYMLABEL (obj);
  Dwg_AmdtDetailSymLabelImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtDetailSymLabelImpl, label_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtDetailSymLabelImpl, label_above, BL);
#endif
}
