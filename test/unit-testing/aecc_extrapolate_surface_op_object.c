// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_EXTRAPOLATE_SURFACE_OP_OBJECT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_EXTRAPOLATE_SURFACE_OP_OBJECT *_obj
      = dwg_object_to_AECC_EXTRAPOLATE_SURFACE_OP_OBJECT (obj);
  Dwg_AECCSurfaceOpExtrapolateObject *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCSurfaceOpExtrapolateObject, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCSurfaceOpExtrapolateObject, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE ((*aec), AECCSurfaceOpExtrapolateObject, num_ops, BL);
#endif
}
