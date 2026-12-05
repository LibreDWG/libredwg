// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_POINT_DESCRIPTION_KEY2
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_POINT_DESCRIPTION_KEY2 *_obj
      = dwg_object_to_AECC_POINT_DESCRIPTION_KEY2 (obj);
  Dwg_AECCDbPointDescKey2 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbObject, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbObject, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointDescKey2, marker_fixed_rotation, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointDescKey2, fixed_scale_factor, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointDescKey2, marker_rotate_parameter, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointDescKey2, scale_parameter, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointDescKey2, applied_flags, BS);
#endif
}
