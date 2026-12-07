#define DWG_TYPE DWG_TYPE_ACSH_EXTRUSION_CLASS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  // Dwg_EvalExpr evalexpr;
  // Dwg_ACSH_HistoryNode history_node;
  BITCODE_BD *trans;
  // AcDbShSweepBase
  BITCODE_BL major;                                   /*!< DXF 90 */
  BITCODE_BL minor;                                   /*!< DXF 91 */
  BITCODE_3BD direction;                              /*!< DXF 10 */
  BITCODE_BL method;                                  /*!< DXF 92 */
  BITCODE_BL sweep_entity_size;                       /*!< DXF 90 */
  BITCODE_TF sweep_entity;                            /*!< DXF 310 */
  BITCODE_BL path_entity_type;                        /*!< DXF 93 */
  BITCODE_BL path_entity_size;                        /*!< DXF 90 */
  BITCODE_TF path_entity;                             /*!< DXF 310 */
  BITCODE_BD draft_angle;                             /*!< DXF 42 0.0 */
  BITCODE_BD start_draft_dist;                        /*!< DXF 43 0.0 */
  BITCODE_BD end_draft_dist;                          /*!< DXF 44 0.0 */
  BITCODE_BD scale_factor;                            /*!< DXF 45 1.0 */
  BITCODE_BD twist_angle;                             /*!< DXF 48 0.0 */
  BITCODE_BD align_angle;                             /*!< DXF 49 0.0 */
  BITCODE_BD *sweepentity_transform;                  /*!< DXF 46 16x */
  BITCODE_BD *pathentity_transform;                   /*!< DXF 47 16x */
  BITCODE_BS align_option;                            /*!< DXF 70 2 */
  BITCODE_BS miter_option;                            /*!< DXF 71 2 */
  BITCODE_B is_solid;                                 /*!< DXF 290 1 */
  BITCODE_B align_start;                              /*!< DXF 292 1 */
  BITCODE_B bank;                                     /*!< DXF 293 0 */
  BITCODE_B base_point_set;                           /*!< DXF 294  1 */
  BITCODE_B sweep_entity_transform_computed;          /*!< DXF 295  1 */
  BITCODE_B path_entity_transform_computed;           /*!< DXF 296  1 */
  BITCODE_3BD reference_vector_for_controlling_twist; /*!< DXF 11 0,0,0 */
  // AcDbShExtrusion

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_acsh_extrusion_class *_obj
      = dwg_object_to_ACSH_EXTRUSION_CLASS (obj);

  CHK_EVALEXPR (ACSH_EXTRUSION_CLASS);
  CHK_ACSH_HISTORYNODE ();

  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, major, BL);  /*!< DXF 90 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, minor, BL);  /*!< DXF 91 */
  CHK_ENTITY_3RD (_obj, ACSH_EXTRUSION_CLASS, direction);   /*!< DXF 10 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, method, BL); /*!< DXF 92 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, sweep_entity_size,
                   BL); /*!< DXF 90 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, sweep_entity,
                   TF); /*!< DXF 310 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, path_entity_type,
                   BL); /*!< DXF 93 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, path_entity_size,
                   BL); /*!< DXF 90 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, path_entity,
                   TF); /*!< DXF 310 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, draft_angle,
                   BD); /*!< DXF 42 0.0 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, start_draft_dist,
                   BD); /*!< DXF 43 0.0 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, end_draft_dist,
                   BD); /*!< DXF 44 0.0 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, scale_factor,
                   BD); /*!< DXF 45 1.0 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, twist_angle,
                   BD); /*!< DXF 48 0.0 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, align_angle,
                   BD); /*!< DXF 49 0.0 */
  if (!dwg_dynapi_entity_value (_obj, "ACSH_EXTRUSION_CLASS",
                                "sweepentity_transform",
                                &sweepentity_transform, NULL))
    fail ("ACSH_EXTRUSION_CLASS.sweepentity_transform");
  if (!sweepentity_transform)
    ok ("ACSH_EXTRUSION_CLASS.sweepentity_transform: NULL");
  else
    for (int i = 0; i < 16; i++)
      {
        if (sweepentity_transform[i] == _obj->sweepentity_transform[i])
          ok ("ACSH_EXTRUSION_CLASS.sweepentity_transform[%d]: %f", i,
              sweepentity_transform[i]);
        else
          fail ("ACSH_EXTRUSION_CLASS.sweepentity_transform[%d]: %f", i,
                sweepentity_transform[i]);
      }
  if (!dwg_dynapi_entity_value (_obj, "ACSH_EXTRUSION_CLASS",
                                "pathentity_transform", &pathentity_transform,
                                NULL))
    fail ("ACSH_EXTRUSION_CLASS.pathentity_transform");
  else if (!pathentity_transform)
    ok ("ACSH_EXTRUSION_CLASS.pathentity_transform: NULL");
  else
    for (int i = 0; i < 16; i++)
      {
        if (pathentity_transform[i] == _obj->pathentity_transform[i])
          ok ("ACSH_EXTRUSION_CLASS.pathentity_transform[%d]: %f", i,
              pathentity_transform[i]);
        else
          fail ("ACSH_EXTRUSION_CLASS.pathentity_transform[%d]: %f", i,
                pathentity_transform[i]);
      }
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, align_option,
                   BS); /*!< DXF 70 2 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, miter_option,
                   BS);                                      /*!< DXF 71 2 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, is_solid, B); /*!< DXF 290 1 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, align_start,
                   B);                                   /*!< DXF 292 1 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, bank, B); /*!< DXF 293 0 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, base_point_set,
                   B); /*!< DXF 294  1 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, sweep_entity_transform_computed,
                   B); /*!< DXF 295  1 */
  CHK_ENTITY_TYPE (_obj, ACSH_EXTRUSION_CLASS, path_entity_transform_computed,
                   B); /*!< DXF 296  1 */
  CHK_ENTITY_3RD (_obj, ACSH_EXTRUSION_CLASS,
                  reference_vector_for_controlling_twist); /*!< DXF 11 0,0,0 */
}
