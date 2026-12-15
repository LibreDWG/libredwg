// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_BUILDINGELEMENTCOL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_BUILDINGELEMENTCOL *_obj
      = dwg_object_to_AECC_BUILDINGELEMENTCOL (obj);
  Dwg_AECCDbBuildingElementCol *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbBuildingElementCol, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_58, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_60, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_48, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_50, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, num_doors, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, num_floors, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, num_roofs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, num_utility_connections,
                     BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_e8, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_44, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbBuildingElementCol, unknown_40, BL);
#endif
}
