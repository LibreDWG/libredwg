#define DWG_TYPE DWG_TYPE_LWPOLYLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_BS flag;
  BITCODE_BL num_points, num_bulges, num_widths;
  dwg_point_3d extrusion, pt3d;
  char flags;
  double const_width, elevation, thickness;
  double *bulges;
  dwg_point_2d *points;
  dwg_lwpline_widths *width;
  BITCODE_BL *vertexids;
  BITCODE_BL num_vertexids, i;

  dwg_ent_lwpline *lwpline = dwg_object_to_LWPOLYLINE (obj);

  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, flag, BS);
  CHK_ENTITY_3RD (lwpline, LWPOLYLINE, extrusion);

  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, const_width, BD);
  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, thickness, BD);
  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, elevation, BD);
  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, num_widths, BL);
  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, num_bulges, BL);
  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, num_points, BL);

  // CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, bulges, BD*, bulges);
  bulges = lwpline->bulges;
  error = 0;
  if (!error)
    {
      for (i = 0; i < lwpline->num_bulges; i++)
        (void)bulges[i];
      // printf ("bulge[%d] of lwpline : %f\n", (int)i, bulges[i]);
    }
  else
    fail ("bulges");

  points = (dwg_point_2d *)lwpline->points;
  if (!error)
    {
      for (i = 0; i < lwpline->num_points; i++)
        (void)points[i].x;
      // printf ("point[%d] of lwpline : x = %f\ty = %f\n", (int)i,
      // points[i].x,
      //        points[i].y);
    }
  else
    fail ("points");

  width = (dwg_lwpline_widths *)lwpline->widths;
  if (!error)
    {
      for (i = 0; i < lwpline->num_widths; i++)
        (void)width[i].start;
      // printf ("widths[%d] of lwpline : x = %f\ty = %f\n", (int)i,
      //        width[i].start, width[i].end);
    }
  else
    fail ("widths");

  CHK_ENTITY_TYPE (lwpline, LWPOLYLINE, num_vertexids, BL);
}
