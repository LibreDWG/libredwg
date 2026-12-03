#define DWG_TYPE DWG_TYPE_POLYLINE_R11
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_B has_vertex;
  BITCODE_RS flag;
  BITCODE_RD start_width;
  BITCODE_RD end_width;
  BITCODE_3RD extrusion;
  BITCODE_RS curve_type;
  BITCODE_RS num_m_verts;
  BITCODE_RS num_n_verts;

  dwg_ent_polyline_r11 *polyline_r11 = dwg_object_to_POLYLINE_R11 (obj);

  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, has_vertex, B);
  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, flag, RS);
  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, start_width, RD);
  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, end_width, RD);
  CHK_ENTITY_3RD (polyline_r11, POLYLINE_R11, extrusion);
  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, curve_type, RS);
  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, num_m_verts, RS);
  CHK_ENTITY_TYPE (polyline_r11, POLYLINE_R11, num_n_verts, RS);
}
