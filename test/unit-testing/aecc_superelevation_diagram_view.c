// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_SUPERELEVATION_DIAGRAM_VIEW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECC_SUPERELEVATION_DIAGRAM_VIEW *_obj
      = dwg_object_to_AECC_SUPERELEVATION_DIAGRAM_VIEW (obj);
  Dwg_AECCDbSuperelevationDiagram *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbEntity, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbEntity, c3d_version, BS, 0x4be);
#endif
}
