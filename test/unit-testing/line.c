#define DWG_TYPE DWG_TYPE_LINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  double thickness;
  dwg_point_3d pt3d, extrusion, start, end;
  BITCODE_B z_is_zero;

  dwg_ent_line *line = dwg_object_to_LINE (obj);

  CHK_ENTITY_3RD (line, LINE, start);

  CHK_ENTITY_3RD (line, LINE, end);

  CHK_ENTITY_TYPE_W_OLD (line, LINE, thickness, RD);
  CHK_ENTITY_3RD_W_OLD (line, LINE, extrusion);

  CHK_ENTITY_TYPE (line, LINE, z_is_zero, B);
}
