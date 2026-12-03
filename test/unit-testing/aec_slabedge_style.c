// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_SLABEDGE_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_SLABEDGE_STYLE *_obj = dwg_object_to_AEC_SLABEDGE_STYLE (obj);
  Dwg_AECDbSlabEdgeStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbSlabEdgeStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbSlabEdgeStyle, version, BS, 80);
#endif
}
