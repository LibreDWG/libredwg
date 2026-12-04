// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_NETWORK_PART_CATALOG_DEF_NODE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_NETWORK_PART_CATALOG_DEF_NODE *_obj
      = dwg_object_to_AECC_NETWORK_PART_CATALOG_DEF_NODE (obj);
  Dwg_AECCDbNetworkCatalogDef *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECCDbTreeNode, c3d_version, BS, 0x4be);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_ref_children, BL);
  CHK_SUBCLASS_TYPE (aec->base, AECCDbTreeNode, num_unknown_refs, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbNetworkCatalogDef, num_unknown_c0, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbNetworkCatalogDef, num_unknown_d8, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbNetworkCatalogDef, unknown_f0, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECCDbNetworkCatalogDef, unknown_f2, BS);
#endif
}
