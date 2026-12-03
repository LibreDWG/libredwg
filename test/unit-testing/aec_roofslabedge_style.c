// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ROOFSLABEDGE_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ROOFSLABEDGE_STYLE *_obj
      = dwg_object_to_AEC_ROOFSLABEDGE_STYLE (obj);
  Dwg_AECDbRoofSlabEdgeStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbSlabEdgeStyle, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbSlabEdgeStyle, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbRoofSlabEdgeStyle, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbRoofSlabEdgeStyle, version, BS, 80);
#endif
}
