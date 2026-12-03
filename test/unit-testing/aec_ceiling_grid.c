// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_CEILING_GRID
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AEC_CEILING_GRID *_obj = dwg_object_to_AEC_CEILING_GRID (obj);
  Dwg_AECDbCeilingGrid *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbEntity, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbGeo, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbGeo, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbCellLayoutTool, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbCellLayoutTool, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbLayoutGrid2d, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbLayoutGrid2d, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbCeilingGrid, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbCeilingGrid, version, BS, 80);
#endif
}
