// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHORTOREFFREETRANSOPENING
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHORTOREFFREETRANSOPENING *_obj
      = dwg_object_to_AEC_ANCHORTOREFFREETRANSOPENING (obj);
  Dwg_AECDbAnchorToRefFreeTransOpening *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorToRefFreeTrans, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorToRefFreeTrans, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorToRefFreeTrans, b280, B);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorToRefFreeTrans, b280_2, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTransOpening, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorToRefFreeTransOpening, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTransOpening, b280, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTransOpening, b281, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTransOpening, b282, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTransOpening, b283, B);
#endif
}
