#define DWG_TYPE DWG_TYPE_DETAILBOUNDARY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i;
  VIEWSYMBOL_fields;
  BITCODE_BS class_version;
  BITCODE_RC model_edge_type, boundary_type;
  dwg_point_3d origin, model_edge_origin, unknown_50, model_edge_direction;
  dwg_point_2d boundary_size;
  BITCODE_T identifier;
  BITCODE_BL overridden_properties, num_vertices;
  BITCODE_BD detail_view_scale, owning_view_scale;
  Dwg_DETAILBOUNDARY_vertex *vertices;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_detailboundary *_obj = dwg_object_to_DETAILBOUNDARY (obj);

  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, vs_class_version, BS);
  CHK_ENTITY_H (_obj, DETAILBOUNDARY, symbol_style_id);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, scale, BD);
  CHK_ENTITY_H (_obj, DETAILBOUNDARY, owning_view_rep);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, sketch_tag, BS);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, class_version, BS);
  CHK_ENTITY_MAX (_obj, DETAILBOUNDARY, class_version, BS, 1);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, model_edge_type, RC);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, boundary_type, RC);
  CHK_ENTITY_3RD (_obj, DETAILBOUNDARY, origin);
  CHK_ENTITY_2RD (_obj, DETAILBOUNDARY, boundary_size);
  CHK_ENTITY_UTF8TEXT (_obj, DETAILBOUNDARY, identifier);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, overridden_properties, BL);
  CHK_ENTITY_3RD (_obj, DETAILBOUNDARY, model_edge_origin);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, detail_view_scale, BD);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, owning_view_scale, BD);
  CHK_ENTITY_3RD (_obj, DETAILBOUNDARY, unknown_50);
  CHK_ENTITY_3RD (_obj, DETAILBOUNDARY, model_edge_direction);
  CHK_ENTITY_TYPE (_obj, DETAILBOUNDARY, num_vertices, BL);
  if (!dwg_dynapi_entity_value (_obj, "DETAILBOUNDARY", "vertices", &vertices,
                                NULL))
    fail ("DETAILBOUNDARY.vertices");
  for (i = 0; i < num_vertices; i++)
    {
      if (vertices[i].parent != _obj)
        fail ("vertices[%u].parent", i);
      ok ("vertices[%u]: (%f, %f, %f) bulge %f", i, vertices[i].position.x,
          vertices[i].position.y, vertices[i].position.z, vertices[i].bulge);
    }
}
