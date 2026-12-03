// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHORTOREFFREETRANS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHORTOREFFREETRANS *_obj
      = dwg_object_to_AEC_ANCHORTOREFFREETRANS (obj);
  Dwg_AECDbAnchorToRefFreeTrans *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchor, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorToRef, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTrans, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorToRefFreeTrans, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTrans, b280, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorToRefFreeTrans, b280_2, B);
#endif
}
