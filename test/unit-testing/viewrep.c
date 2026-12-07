// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version, last_sketch_tag;
  BITCODE_BL view_type, inherit_view_style, reference_edge_line_type,
      automatic_scale, dpi_resolution_type, projection_type;
  BITCODE_T label, design_view;
  BITCODE_BLL inventor_drawing_view_id;
  BITCODE_B has_logical, has_sketch_manager, has_body_manager;
  BITCODE_BL i, j, k, l, num_body_instance_reps, num_sketches,
      num_cut_definitions, num_bodies, num_body_overrides;
  Dwg_VIEWREP_bodyinstancerep *body_instance_reps;
  Dwg_VIEWREP_featurerep *feature_reps;
  Dwg_VIEWREP_edgerep *edge_reps;
  Dwg_VIEWREP_edgeentity *view_entities;
  Dwg_VIEWREP_threadpair *thread_pairs;
  Dwg_VIEWREP_sketch *sketches;
  Dwg_VIEWREP_bodyref *bodies;
  Dwg_VIEWREP_bodyoverride *body_overrides;
  BITCODE_H view_block_reference, view_border_id, source_id, orientation_id,
      orientation_def_id, image_entity_id, image_viewport_id, sel_set_obj_id,
      sketch_owning_view_rep, sketch_block_reference, *cut_definitions,
      body_manager_id, view_style_id;
  dwg_point_2d local_view_base_point;
  BITCODE_BD local_rotation_angle;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrep *_obj = dwg_object_to_VIEWREP (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREP, class_version, BS);
  CHK_ENTITY_MAX (_obj, VIEWREP, class_version, BS, 1);
  CHK_ENTITY_TYPE (_obj, VIEWREP, view_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREP, inherit_view_style, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREP, reference_edge_line_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREP, automatic_scale, BL);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREP, label);
  CHK_ENTITY_TYPE (_obj, VIEWREP, dpi_resolution_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREP, projection_type, BL);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREP, design_view);
  CHK_ENTITY_TYPE (_obj, VIEWREP, inventor_drawing_view_id, BLL);
  CHK_ENTITY_TYPE (_obj, VIEWREP, has_logical, B);
  CHK_ENTITY_TYPE (_obj, VIEWREP, num_body_instance_reps, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREP", "body_instance_reps",
                                &body_instance_reps, NULL))
    fail ("VIEWREP.body_instance_reps");
  else
    for (i = 0; i < num_body_instance_reps; i++)
      {
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep, id,
                           BLL);
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep,
                           guid_data1, BL);
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep,
                           guid_data2, BS);
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep,
                           guid_data3, BS);
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep,
                           flags, RC);
        CHK_SUBCLASS_VECTOR_TYPE (body_instance_reps[i],
                                  VIEWREP_bodyinstancerep, transform, 16, BD);
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep,
                           num_occ_path, BL);
        CHK_SUBCLASS_VECTOR_TYPE (body_instance_reps[i],
                                  VIEWREP_bodyinstancerep, occ_path,
                                  body_instance_reps[i].num_occ_path, BLL);
        CHK_SUBCLASS_TYPE (body_instance_reps[i], VIEWREP_bodyinstancerep,
                           num_feature_reps, BL);
        feature_reps = body_instance_reps[i].feature_reps;
        for (j = 0; feature_reps && j < body_instance_reps[i].num_feature_reps;
             j++)
          {
            CHK_SUBCLASS_TYPE (feature_reps[j], VIEWREP_featurerep, id, BL);
            CHK_SUBCLASS_TYPE (feature_reps[j], VIEWREP_featurerep,
                               num_edge_reps, BL);
            edge_reps = feature_reps[j].edge_reps;
            for (k = 0; edge_reps && k < feature_reps[j].num_edge_reps; k++)
              {
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep, id, BL);
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep, edge_type,
                                   BL);
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep,
                                   num_view_entities, BL);
                view_entities = edge_reps[k].view_entities;
                for (l = 0;
                     view_entities && l < edge_reps[k].num_view_entities; l++)
                  {
                    CHK_SUBCLASS_H (view_entities[l], VIEWREP_edgeentity,
                                    entity);
                    CHK_SUBCLASS_TYPE (view_entities[l], VIEWREP_edgeentity,
                                       flag, B);
                  }
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep,
                                   edge_feature_type, BL);
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep,
                                   has_full_edge_curve, B);
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep,
                                   has_thread_info, B);
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep, thread_id,
                                   BL);
                CHK_SUBCLASS_TYPE (edge_reps[k], VIEWREP_edgerep,
                                   num_thread_pairs, BL);
                thread_pairs = edge_reps[k].thread_pairs;
                for (l = 0; thread_pairs && l < edge_reps[k].num_thread_pairs;
                     l++)
                  {
                    CHK_SUBCLASS_TYPE (thread_pairs[l], VIEWREP_threadpair,
                                       first, BL);
                    CHK_SUBCLASS_TYPE (thread_pairs[l], VIEWREP_threadpair,
                                       second, BL);
                  }
                CHK_SUBCLASS_3RD (edge_reps[k], VIEWREP_edgerep, thread_point);
                CHK_SUBCLASS_3RD (edge_reps[k], VIEWREP_edgerep,
                                  thread_direction);
              }
          }
      }
  CHK_ENTITY_H (_obj, VIEWREP, view_block_reference);
  CHK_ENTITY_H (_obj, VIEWREP, view_border_id);
  CHK_ENTITY_H (_obj, VIEWREP, source_id);
  CHK_ENTITY_H (_obj, VIEWREP, orientation_id);
  CHK_ENTITY_H (_obj, VIEWREP, orientation_def_id);
  CHK_ENTITY_H (_obj, VIEWREP, image_entity_id);
  CHK_ENTITY_H (_obj, VIEWREP, image_viewport_id);
  CHK_ENTITY_2RD (_obj, VIEWREP, local_view_base_point);
  CHK_ENTITY_TYPE (_obj, VIEWREP, local_rotation_angle, BD);
  CHK_ENTITY_H (_obj, VIEWREP, sel_set_obj_id);
  CHK_ENTITY_TYPE (_obj, VIEWREP, has_sketch_manager, B);
  CHK_ENTITY_TYPE (_obj, VIEWREP, last_sketch_tag, BS);
  CHK_ENTITY_H (_obj, VIEWREP, sketch_owning_view_rep);
  CHK_ENTITY_H (_obj, VIEWREP, sketch_block_reference);
  CHK_ENTITY_TYPE (_obj, VIEWREP, num_sketches, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREP", "sketches", &sketches, NULL))
    fail ("VIEWREP.sketches");
  else
    for (i = 0; i < num_sketches; i++)
      {
        CHK_SUBCLASS_UTF8TEXT (sketches[i], VIEWREP_sketch, classname);
        CHK_SUBCLASS_TYPE (sketches[i], VIEWREP_sketch, sketch_tag, BS);
        CHK_SUBCLASS_H (sketches[i], VIEWREP_sketch, symbol_obj_id);
        CHK_SUBCLASS_H (sketches[i], VIEWREP_sketch, child_view_id);
        CHK_SUBCLASS_H (sketches[i], VIEWREP_sketch, definition_entity_id);
      }
  CHK_ENTITY_TYPE (_obj, VIEWREP, num_cut_definitions, BL);
  CHK_ENTITY_HV (_obj, VIEWREP, cut_definitions, num_cut_definitions);
  CHK_ENTITY_TYPE (_obj, VIEWREP, has_body_manager, B);
  CHK_ENTITY_H (_obj, VIEWREP, body_manager_id);
  CHK_ENTITY_TYPE (_obj, VIEWREP, num_bodies, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREP", "bodies", &bodies, NULL))
    fail ("VIEWREP.bodies");
  else
    for (i = 0; i < num_bodies; i++)
      {
        CHK_SUBCLASS_TYPE (bodies[i], VIEWREP_bodyref, id, BLL);
        CHK_SUBCLASS_H (bodies[i], VIEWREP_bodyref, ref);
      }
  CHK_ENTITY_TYPE (_obj, VIEWREP, num_body_overrides, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREP", "body_overrides",
                                &body_overrides, NULL))
    fail ("VIEWREP.body_overrides");
  else
    for (i = 0; i < num_body_overrides; i++)
      {
        CHK_SUBCLASS_TYPE (body_overrides[i], VIEWREP_bodyoverride, id, BLL);
        CHK_SUBCLASS_TYPE (body_overrides[i], VIEWREP_bodyoverride, flags, BL);
        CHK_SUBCLASS_TYPE (body_overrides[i], VIEWREP_bodyoverride,
                           num_occ_path, BL);
        CHK_SUBCLASS_VECTOR_TYPE (body_overrides[i], VIEWREP_bodyoverride,
                                  occ_path, body_overrides[i].num_occ_path,
                                  BLL);
        CHK_SUBCLASS_TYPE (body_overrides[i], VIEWREP_bodyoverride, has_object,
                           B);
      }
  CHK_ENTITY_H (_obj, VIEWREP, view_style_id);
#endif
}
