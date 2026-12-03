#define DWG_TYPE DWG_TYPE_VERTEX_R11
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_RC flag;
  BITCODE_2RD point;
  BITCODE_RD start_width;
  BITCODE_RD end_width;
  BITCODE_RD bulge;
  BITCODE_RD tangent_dir;

  dwg_ent_vertex_r11 *vertex_r11 = dwg_object_to_VERTEX_R11 (obj);

  CHK_ENTITY_TYPE (vertex_r11, VERTEX_R11, flag, RC);
  CHK_ENTITY_2RD (vertex_r11, VERTEX_R11, point);
  CHK_ENTITY_TYPE (vertex_r11, VERTEX_R11, start_width, RD);
  CHK_ENTITY_TYPE (vertex_r11, VERTEX_R11, end_width, RD);
  CHK_ENTITY_TYPE (vertex_r11, VERTEX_R11, bulge, RD);
  CHK_ENTITY_TYPE (vertex_r11, VERTEX_R11, tangent_dir, RD);
}
