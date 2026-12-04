// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMGCAMSYMDIAGRAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AMGCAMSYMDIAGRAM *_obj = dwg_object_to_AMGCAMSYMDIAGRAM (obj);
  Dwg_AmgCamSymDiagramImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AmgCalcSymbolImpl, unknown_d0, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AmgCalcSymbolImpl, unknown_d2, B);
  CHK_SUBCLASS_TYPE (aec->base.base, AmgCalcSymbolImpl, unknown_e0, BL);
  CHK_SUBCLASS_TYPE (aec->base, AmgCamSymBaseImpl, unknown_e4, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmgCamSymDiagramImpl, unknown_148, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmgCamSymDiagramImpl, num_strings, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmgCamSymDiagramImpl, cam_type, BS);
#endif
}
