#define DWG_TYPE DWG_TYPE_LOFTEDSURFACE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  _3DSOLID_FIELDS;

  BITCODE_BL i;
  BITCODE_BS u_isolines;
  BITCODE_BS v_isolines;
  BITCODE_BD *loft_entity_transmatrix;
  BITCODE_BS num_cross_sections;
  BITCODE_BS num_guide_curves;
  BITCODE_B has_path_entity;
  BITCODE_BL plane_normal_lofting_type;
  BITCODE_BD start_draft_angle;
  BITCODE_BD end_draft_angle;
  BITCODE_BD start_draft_magnitude;
  BITCODE_BD end_draft_magnitude;
  BITCODE_B arc_length_parameterization;
  BITCODE_B no_twist;
  BITCODE_B align_direction;
  BITCODE_B simple_surfaces;
  BITCODE_B closed_surfaces;
  BITCODE_B solid;
  BITCODE_B ruled_surface;
  BITCODE_B virtual_guide;
  Dwg_LOFTEDSURFACE_Profile *cross_sections;
  Dwg_LOFTEDSURFACE_Profile *guide_curves;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_loftedsurface *_obj = dwg_object_to_LOFTEDSURFACE (obj);

  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, acis_empty, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, version, BS);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, acis_data, TF);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, wireframe_data_present, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, point_present, B);
  CHK_ENTITY_3RD (_obj, LOFTEDSURFACE, point);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, isoline_present, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, isolines, BL);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, num_wires, BL);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, num_silhouettes, BL);
  if (!dwg_dynapi_entity_value (_obj, "LOFTEDSURFACE", "wires", &wires, NULL))
    fail ("LOFTEDSURFACE.wires");
  else
    {
      for (i = 0; i < num_wires; i++)
        printf ("LOFTEDSURFACE.wires[%u]: " FORMAT_BLd "\n", i,
                wires[i].selection_marker);
    }
  if (!dwg_dynapi_entity_value (_obj, "LOFTEDSURFACE", "silhouettes",
                                &silhouettes, NULL))
    fail ("LOFTEDSURFACE.silhouettes");
  else
    {
      for (i = 0; i < num_silhouettes; i++)
        printf ("LOFTEDSURFACE.silhouettes[%u]: " FORMAT_BLL "\n", i,
                silhouettes[i].vp_id);
    }
  if (dwg_version >= R_2007 && _obj->history_id) // if it did not fail before
    {
      CHK_ENTITY_H (_obj, LOFTEDSURFACE, history_id);
    }

  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, u_isolines, BS);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, v_isolines, BS);

  if (!dwg_dynapi_entity_value (_obj, "LOFTEDSURFACE",
                                "loft_entity_transmatrix",
                                &loft_entity_transmatrix, NULL)
      || !loft_entity_transmatrix)
    fail ("LOFTEDSURFACE.loft_entity_transmatrix");
  else
    for (i = 0; i < 16; i++)
      {
        ok ("LOFTEDSURFACE.loft_entity_transmatrix[%d]: %f", i,
            loft_entity_transmatrix[i]);
      }
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, num_cross_sections, BS);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, num_guide_curves, BS);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, has_path_entity, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, start_draft_angle, BD);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, end_draft_angle, BD);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, start_draft_magnitude, BD);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, end_draft_magnitude, BD);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, arc_length_parameterization, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, no_twist, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, align_direction, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, simple_surfaces, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, closed_surfaces, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, solid, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, ruled_surface, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, virtual_guide, B);
  CHK_ENTITY_TYPE (_obj, LOFTEDSURFACE, plane_normal_lofting_type, BL);
  num_cross_sections = _obj->num_cross_sections;
  num_guide_curves = _obj->num_guide_curves;
  if (!dwg_dynapi_entity_value (_obj, "LOFTEDSURFACE", "cross_sections",
                                &cross_sections, NULL))
    fail ("LOFTEDSURFACE.cross_sections");
  else
    for (i = 0; i < num_cross_sections; i++)
      {
        CHK_SUBCLASS_TYPE (cross_sections[i], LOFTEDSURFACE_Profile,
                           class_version, BL);
        CHK_SUBCLASS_TYPE (cross_sections[i], LOFTEDSURFACE_Profile, data_size,
                           BL);
      }
  if (!dwg_dynapi_entity_value (_obj, "LOFTEDSURFACE", "guide_curves",
                                &guide_curves, NULL))
    fail ("LOFTEDSURFACE.guide_curves");
  else
    for (i = 0; i < num_guide_curves; i++)
      {
        CHK_SUBCLASS_TYPE (guide_curves[i], LOFTEDSURFACE_Profile,
                           class_version, BL);
        CHK_SUBCLASS_TYPE (guide_curves[i], LOFTEDSURFACE_Profile, data_size,
                           BL);
      }
}
