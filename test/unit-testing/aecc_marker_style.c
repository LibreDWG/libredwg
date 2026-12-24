// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_MARKER_STYLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_MARKER_STYLE *_obj = dwg_object_to_AECC_MARKER_STYLE (obj);
  Dwg_AECCDbMarkerStyle *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECCDbTreeNode, c3d_version, BS,
                    0x4be);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode, num_ref_children,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECCDbTreeNode,
                     num_property_dependents, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, symbol, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, rotation_angle, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, size, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, scaling_method, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, marker_mode, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, fixed_scale, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, unknown_170, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, unknown_178, BD);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, orientation_reference, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbMarkerStyle, block, BL);
#endif
}
