// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_LAYOUT_GRID3D
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_LAYOUT_GRID3D *_obj
      = dwg_object_to_AEC_DISP_PROPS_LAYOUT_GRID3D (obj);
  Dwg_AECDbDispPropsLayoutGrid3d *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsLayoutGrid2d, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsLayoutGrid2d, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsLayoutGrid2d, node_radius, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsLayoutGrid3d, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsLayoutGrid3d, version, BS, 80);
#endif
}
