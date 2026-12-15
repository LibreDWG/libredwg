// unstable, no coverage
#define DWG_TYPE DWG_TYPE_SURFACE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  _3DSOLID_FIELDS;

  BITCODE_BS u_isolines;
  BITCODE_BS v_isolines;
  BITCODE_BL i;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_surface *_obj = dwg_object_to_SURFACE (obj);

  CHK_ENTITY_TYPE (_obj, SURFACE, acis_empty, B);
  CHK_ENTITY_TYPE (_obj, SURFACE, version, BS);
  CHK_ENTITY_TYPE (_obj, SURFACE, acis_data, TF);
  CHK_ENTITY_TYPE (_obj, SURFACE, wireframe_data_present, B);
  CHK_ENTITY_TYPE (_obj, SURFACE, point_present, B);
  CHK_ENTITY_3RD (_obj, SURFACE, point);
  CHK_ENTITY_TYPE (_obj, SURFACE, isoline_present, B);
  CHK_ENTITY_TYPE (_obj, SURFACE, isolines, BL);
  CHK_ENTITY_TYPE (_obj, SURFACE, num_wires, BL);
  CHK_ENTITY_TYPE (_obj, SURFACE, num_silhouettes, BL);
  if (!dwg_dynapi_entity_value (_obj, "SURFACE", "wires", &wires, NULL))
    fail ("SURFACE.wires");
  else
    {
      for (i = 0; i < num_wires; i++)
        printf ("SURFACE.wires[%u]: " FORMAT_BLd "\n", i,
                wires[i].selection_marker);
    }
  if (!dwg_dynapi_entity_value (_obj, "SURFACE", "silhouettes", &silhouettes,
                                NULL))
    fail ("SURFACE.silhouettes");
  else
    {
      for (i = 0; i < num_silhouettes; i++)
        printf ("SURFACE.silhouettes[%u]: " FORMAT_BLL "\n", i,
                silhouettes[i].vp_id);
    }
  if (dwg_version >= R_2007 && _obj->history_id) // if it did not fail before
    {
      CHK_ENTITY_H (_obj, SURFACE, history_id);
    }

  CHK_ENTITY_TYPE (_obj, SURFACE, u_isolines, BS);
  CHK_ENTITY_TYPE (_obj, SURFACE, v_isolines, BS);
}
