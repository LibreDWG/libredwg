// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACDMVWEDARC
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACDMVWEDARC *_obj = dwg_object_to_ACDMVWEDARC (obj);
  Dwg_AcDmViewEdgeArcImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_30, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_34, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_38, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_3a, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_3c, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcDmViewEntityImpl, unknown_40, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcDmViewEdgeArcImpl, unknown_78, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmViewEdgeArcImpl, unknown_80, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmViewEdgeArcImpl, unknown_88, BD);
#endif
}
