// unstable
#define DWG_TYPE DWG_TYPE_SPATIAL_INDEX
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_TIMEBLL last_updated;
  BITCODE_BD x_scale, x_origin, y_scale, y_origin, z_scale, z_origin;
  BITCODE_BL tree_size;
  BITCODE_TF tree_data;
  BITCODE_BL num_nodes;
  Dwg_SPATIAL_INDEX_node *nodes;
  BITCODE_BL num_hdls;
  BITCODE_RC binary_size;
  BITCODE_TF binary_data;
  BITCODE_H *hdls;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_spatial_index *_obj = dwg_object_to_SPATIAL_INDEX (obj);

  CHK_ENTITY_TIMEBLL (_obj, SPATIAL_INDEX, last_updated);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, x_scale, BD);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, x_origin, BD);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, y_scale, BD);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, y_origin, BD);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, z_scale, BD);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, z_origin, BD);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, tree_size, BL);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, tree_data, TF);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, num_nodes, BL);
  if (!dwg_dynapi_entity_value (_obj, "SPATIAL_INDEX", "nodes", &nodes, NULL))
    fail ("SPATIAL_INDEX.nodes");
  // pre-order: the root first, a child one deeper than its parent
  for (BITCODE_BL i = 0; i < num_nodes; i++)
    {
      if (i ? nodes[i].depth > nodes[i - 1].depth + 1 : nodes[i].depth != 0)
        fail ("SPATIAL_INDEX.nodes[%u].depth %u", (unsigned)i,
              (unsigned)nodes[i].depth);
      if (!i && !nodes[i].has_range)
        fail ("SPATIAL_INDEX.nodes[0].has_range");
      for (BITCODE_BL j = 0; j < nodes[i].num_hdls; j++)
        if (!nodes[i].hdls[j]
            || (j
                && nodes[i].hdls[j]->absolute_ref
                       <= nodes[i].hdls[j - 1]->absolute_ref))
          fail ("SPATIAL_INDEX.nodes[%u].hdls[%u]", (unsigned)i, (unsigned)j);
    }
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, num_hdls, BL);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, binary_size, RC);
  CHK_ENTITY_TYPE (_obj, SPATIAL_INDEX, binary_data, TF);
  CHK_ENTITY_HV (_obj, SPATIAL_INDEX, hdls, num_hdls);
}
