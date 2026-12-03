// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_ANCHOR_WINASSEMBLY_TO_WALL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_ANCHOR_WINASSEMBLY_TO_WALL *_obj
      = dwg_object_to_AEC_ANCHOR_WINASSEMBLY_TO_WALL (obj);
  Dwg_AECDbAnchorWinAssemblyToWall *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbAnchor, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbAnchor, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbAnchorToRef, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbAnchorToRef, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbAnchorEntToCurve, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbAnchorEntToCurve, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbAnchorEntToWall, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbAnchorEntToWall, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbAnchorOpeningBaseToWall, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbAnchorOpeningBaseToWall, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbAnchorWinAssemblyToWall, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbAnchorWinAssemblyToWall, version, BS, 80);
#endif
}
