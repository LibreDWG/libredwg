// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_POINT_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_POINT_STYLE *_obj = dwg_object_to_AECC_POINT_STYLE (obj);
  Dwg_AECCDbPointStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode, c3d_version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode, num_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode,
                     num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECCDbTreeNode,
                     num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, unknown_148, BS);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, rotation_angle, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, size, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, scaling_method, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, marker_mode, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, unknown_168, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, unknown_170, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, unknown_178, BD);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, orientation_reference, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbMarkerStyle, block, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointStyle, display_mode, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointStyle, elevation, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbPointStyle, scale_factor, BD);
#endif
}
