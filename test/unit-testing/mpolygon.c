// unstable
#define DWG_TYPE DWG_TYPE_MPOLYGON
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i;
  BITCODE_BL is_gradient_fill;
  BITCODE_BL reserved;
  BITCODE_BD gradient_angle;
  BITCODE_BD gradient_shift;
  BITCODE_BL single_color_gradient;
  BITCODE_BD gradient_tint;
  BITCODE_BL num_colors;
  BITCODE_T gradient_name;
  BITCODE_BD elevation;
  BITCODE_BE extrusion;
  BITCODE_TV name;
  BITCODE_B is_solid_fill;
  BITCODE_BL num_loops;
  BITCODE_BS class_version;
  BITCODE_BS pattern_type;
  BITCODE_BD angle;
  BITCODE_BD scale_spacing;
  BITCODE_B double_flag;
  BITCODE_BS num_deflines;
  BITCODE_BL num_degenerate_loops;
  Dwg_HATCH_Color *colors;
  Dwg_MPOLYGON_Loop *loops;
  Dwg_MPOLYGON_Loop *degenerate_loops;
  Dwg_HATCH_DefLine *deflines;

  BITCODE_CMC pattern_color;
  BITCODE_2RD offset_vector;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_ent_mpolygon *_obj = dwg_object_to_MPOLYGON (obj);

  CHK_ENTITY_TYPE (_obj, MPOLYGON, is_gradient_fill, BL);
  if (is_gradient_fill)
    {
      CHK_ENTITY_TYPE (_obj, MPOLYGON, reserved, BL);
      CHK_ENTITY_TYPE (_obj, MPOLYGON, gradient_angle, BD);
      CHK_ENTITY_MAX (_obj, MPOLYGON, gradient_angle, BD, MAX_ANGLE);
      CHK_ENTITY_TYPE (_obj, MPOLYGON, gradient_shift, BD);
      CHK_ENTITY_TYPE (_obj, MPOLYGON, single_color_gradient, BL);
      CHK_ENTITY_TYPE (_obj, MPOLYGON, gradient_tint, BD);
      CHK_ENTITY_UTF8TEXT (_obj, MPOLYGON, gradient_name);
    }
  CHK_ENTITY_TYPE (_obj, MPOLYGON, num_colors, BL);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, elevation, BD);
  CHK_ENTITY_3RD (_obj, MPOLYGON, extrusion);
  CHK_ENTITY_UTF8TEXT (_obj, MPOLYGON, name);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, is_solid_fill, B);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, num_loops, BL);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, class_version, BS);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, pattern_type, BS);
  if (_obj->pattern_type > 2)
    fail ("Invalid MPOLYGON.pattern_type " FORMAT_BS " > 2",
          _obj->pattern_type);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, angle, BD);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, scale_spacing, BD);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, double_flag, B);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, num_deflines, BS);

  if (!dwg_dynapi_entity_value (_obj, "MPOLYGON", "colors", &colors, NULL))
    fail ("MPOLYGON.colors");
  if (num_colors)
    {
      if (!is_gradient_fill)
        fail ("MPOLYGON.num_colors without is_gradient_fill");
      if (!colors)
        fail ("MPOLYGON.colors");
      else
        for (i = 0; i < num_colors; i++)
          {
            CHK_SUBCLASS_TYPE (colors[i], HATCH_Color, shift_value, BD);
            CHK_SUBCLASS_CMC (colors[i], HATCH_Color, color);
          }
    }

    // clang-format off
#define CHK_LOOPS(loops, num_loops)                                           \
  if (!dwg_dynapi_entity_value (_obj, "MPOLYGON", #loops, &loops, NULL))       \
    fail ("MPOLYGON." #loops);                                                \
  if (num_loops)                                                              \
    {                                                                         \
      if (!loops)                                                             \
        fail ("MPOLYGON." #loops);                                            \
      else                                                                    \
        for (i = 0; i < num_loops; i++)                                       \
          {                                                                   \
            CHK_SUBCLASS_TYPE (loops[i], MPOLYGON_Loop, closed, B);           \
            CHK_SUBCLASS_TYPE (loops[i], MPOLYGON_Loop, unknown_b74, B);      \
            CHK_SUBCLASS_TYPE (loops[i], MPOLYGON_Loop, bulges_present, B);   \
            CHK_SUBCLASS_TYPE (loops[i], MPOLYGON_Loop, num_verts, BL);       \
            for (BITCODE_BL j = 0; j < loops[i].num_verts; j++)               \
              {                                                               \
                CHK_SUBCLASS_2RD (loops[i].verts[j], MPOLYGON_Vertex, point); \
                CHK_SUBCLASS_TYPE (loops[i].verts[j], MPOLYGON_Vertex, bulge, \
                                   BD);                                       \
              }                                                               \
          }                                                                   \
    }
  // clang-format on

  CHK_LOOPS (loops, num_loops);

  if (!dwg_dynapi_entity_value (_obj, "MPOLYGON", "deflines", &deflines, NULL))
    fail ("MPOLYGON.deflines");
  // only with !solid_fill
  if (num_deflines)
    {
      if (is_solid_fill)
        fail ("MPOLYGON.num_deflines with solid_fill");
      if (!deflines)
        fail ("MPOLYGON.deflines");
      else
        {
          for (i = 0; i < num_deflines; i++)
            {
              CHK_SUBCLASS_TYPE (deflines[i], HATCH_DefLine, angle, BD);
              CHK_SUBCLASS_2RD (deflines[i], HATCH_DefLine, pt0);
              CHK_SUBCLASS_2RD (deflines[i], HATCH_DefLine, offset);
              CHK_SUBCLASS_TYPE (deflines[i], HATCH_DefLine, num_dashes, BS);
              for (BITCODE_BS j = 0; j < deflines[i].num_dashes; j++)
                {
                  ok ("MPOLYGON.deflines[%d].dashes[%d]: %f", i, j,
                      deflines[i].dashes[j]);
                }
            }
        }
    }

  CHK_ENTITY_CMC (_obj, MPOLYGON, pattern_color);
  CHK_ENTITY_2RD (_obj, MPOLYGON, offset_vector);
  CHK_ENTITY_TYPE (_obj, MPOLYGON, num_degenerate_loops, BL);
  CHK_LOOPS (degenerate_loops, num_degenerate_loops);
}
