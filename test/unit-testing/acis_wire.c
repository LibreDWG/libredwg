/* The SAB magics, and the wireframe (isolines) of the ACIS entities, as
   AutoCAD writes it: test/test-data/2000/{Cylinder,Cone,sphere,Torus}.dwg
   have 4 lines, 4 lines, 4 arcs and 3 circles, 4 arcs and 4 circles. */
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#ifdef HAVE_UNISTD_H
#  include <unistd.h>
#endif
#include "dwg.h"
#include "dwg_api.h"
#include "acis.h"
#include "tests_common.h"

#ifndef M_PI
#  define M_PI 3.14159265358979323846
#endif

// the add API resets the loglevel
static unsigned int lvl;
#define ok(...) (loglevel = lvl, ok (__VA_ARGS__))
#define fail(...) (loglevel = lvl, fail (__VA_ARGS__))

static int
count_type (const Dwg_Entity_3DSOLID *s, int type)
{
  int n = 0;
  for (BITCODE_BL i = 0; i < s->num_wires; i++)
    if (s->wires[i].type == type)
      n++;
  return n;
}

static double
dist2 (const BITCODE_3BD *p, double x, double y)
{
  return hypot (p->x - x, p->y - y);
}

/* all wire points on the surface, as given by on() */
static int
points_on (const Dwg_Entity_3DSOLID *s,
           int (*on) (const BITCODE_3BD *p, const double *a), const double *a)
{
  for (BITCODE_BL i = 0; i < s->num_wires; i++)
    for (BITCODE_BL k = 0; k < s->wires[i].num_points; k++)
      if (!on (&s->wires[i].points[k], a))
        return 0;
  return 1;
}

/* a: cx cy r z0 z1 */
static int
on_cylinder (const BITCODE_3BD *p, const double *a)
{
  return fabs (dist2 (p, a[0], a[1]) - a[2]) < 1e-9 && p->z > a[3] - 1e-9
         && p->z < a[4] + 1e-9;
}

/* a: cx cy cz r */
static int
on_sphere (const BITCODE_3BD *p, const double *a)
{
  return fabs (sqrt ((p->x - a[0]) * (p->x - a[0])
                     + (p->y - a[1]) * (p->y - a[1])
                     + (p->z - a[2]) * (p->z - a[2]))
               - a[3])
         < 1e-9;
}

/* a: cx cy cz R r */
static int
on_torus (const BITCODE_3BD *p, const double *a)
{
  const double q = dist2 (p, a[0], a[1]) - a[3];
  return fabs (hypot (q, p->z - a[2]) - a[4]) < 1e-9;
}

static int
markers_ok (const Dwg_Entity_3DSOLID *s)
{
  for (BITCODE_BL i = 0; i < s->num_wires; i++)
    if (s->wires[i].selection_marker >= 0 || s->wires[i].acis_index != -1
        || (s->wires[i].type == 1 && s->wires[i].num_points != 2)
        || (s->wires[i].type != 1 && s->wires[i].num_points != 3))
      return 0;
  return 1;
}

static void
check_solid (const char *name, const Dwg_Entity_3DSOLID *s, int lines,
             int circles, int arcs)
{
  if (!s)
    {
      fail ("%s: not created", name);
      return;
    }
  if (s->wireframe_data_present && s->isoline_present
      && s->num_wires == (BITCODE_BL)(lines + circles + arcs)
      && count_type (s, 1) == lines && count_type (s, 2) == circles
      && count_type (s, 3) == arcs && markers_ok (s))
    ok ("%s: %u wires", name, (unsigned)s->num_wires);
  else
    fail ("%s: %u wires (%d lines %d circles %d arcs), present %d", name,
          (unsigned)s->num_wires, count_type (s, 1), count_type (s, 2),
          count_type (s, 3), s->wireframe_data_present);
}

/* A REGION of a rectangle 1-4 x 0-2 with a circular hole of radius 0.5,
   as in add_test */
static const char profile_sat[]
    = "400 32 1 0 \n"
      "8 LibreDWG 19 ASM 223.0.1.1930 NT 24 Sun Dec 13 10:00:00 2026 \n"
      "25.39999999999999858 9.999999999999999547e-07 "
      "1.000000000000000036e-10\n"
      "body $-1 $1 $-1 $-1 #\n"
      "lump $-1 $-1 $2 $0 #\n"
      "shell $-1 $-1 $-1 $3 $-1 $1 #\n"
      "face $-1 $-1 $4 $2 $-1 $5 forward double out #\n"
      "loop $-1 $6 $7 $3 #\n"
      "plane-surface $-1 0 0 0 0 0 1 1 0 0 forward_v I I I I #\n"
      "loop $-1 $-1 $8 $3 #\n"
      "coedge $-1 $9 $11 $-1 $12 forward $4 $-1 #\n"
      "coedge $-1 $8 $8 $-1 $16 reversed $6 $-1 #\n"
      "coedge $-1 $10 $7 $-1 $13 forward $4 $-1 #\n"
      "coedge $-1 $11 $9 $-1 $14 forward $4 $-1 #\n"
      "coedge $-1 $7 $10 $-1 $15 forward $4 $-1 #\n"
      "edge $-1 $17 $18 $7 $21 forward #\n"
      "edge $-1 $18 $19 $9 $22 forward #\n"
      "edge $-1 $19 $20 $10 $23 forward #\n"
      "edge $-1 $20 $17 $11 $24 forward #\n"
      "edge $-1 $25 $25 $8 $26 forward #\n"
      "vertex $-1 $12 $27 #\n"
      "vertex $-1 $12 $28 #\n"
      "vertex $-1 $13 $29 #\n"
      "vertex $-1 $14 $30 #\n"
      "straight-curve $-1 1 0 0 1 0 0 I I #\n"
      "straight-curve $-1 4 0 0 0 1 0 I I #\n"
      "straight-curve $-1 4 2 0 -1 0 0 I I #\n"
      "straight-curve $-1 1 2 0 0 -1 0 I I #\n"
      "vertex $-1 $16 $31 #\n"
      "ellipse-curve $-1 2.5 1 0 0 0 1 0.5 0 0 1 I I #\n"
      "point $-1 1 0 0 #\n"
      "point $-1 4 0 0 #\n"
      "point $-1 4 2 0 #\n"
      "point $-1 1 2 0 #\n"
      "point $-1 3 1 0 #\n";

static void
test_magics (void)
{
  static const struct
  {
    const char *s;
    size_t size, len;
    int is_asm;
  } t[] = { { "ACIS BinaryFile\x01", 16, 15, 0 },
            { "ACIS BinaryFile\0\x01", 17, 16, 0 },
            { "ASM BinaryFile4\x01", 16, 15, 1 },
            { "ASM BinaryFile4\0\x01", 17, 16, 1 },
            { "ASM BinaryFile\x01", 15, 14, 1 },
            { "ASM BinaryFile\0\x01", 16, 15, 1 },
            { "ACIS BinaryFil", 14, 0, 0 },
            { "400 7 1 0", 9, 0, 0 } };
  for (unsigned i = 0; i < sizeof (t) / sizeof (t[0]); i++)
    {
      int is_asm = -1;
      const size_t len = dwg_sab_magic_len ((const unsigned char *)t[i].s,
                                            t[i].size, &is_asm);
      if (len == t[i].len && (!len || is_asm == t[i].is_asm))
        ok ("dwg_sab_magic_len %u: %u", i, (unsigned)len);
      else
        fail ("dwg_sab_magic_len %u: %u, is_asm %d", i, (unsigned)len, is_asm);
    }
}

/* The area and volume of the triangulated faces of the solid, against
   the expected ones, within the relative tolerance. num: the number of
   triangles, ntris, if not 0. volume 0: not closed. */
static void
check_mesh (const char *name, const Dwg_Entity_3DSOLID *s, unsigned ntris,
            double area, double volume, double tol)
{
  Acis_Model m;
  Acis_Mesh mesh;
  double a = 0.0, v6 = 0.0;
  if (!s || !s->acis_data
      || acis_model_read (&m, s->acis_data,
                          strlen ((const char *)s->acis_data)))
    {
      fail ("%s: no ACIS model", name);
      return;
    }
  acis_tessellate_faces (&m, 64, &mesh);
  for (unsigned i = 0; i < mesh.num_triangles; i++)
    {
      const BITCODE_3BD *p = &mesh.vertices[mesh.triangles[i * 3]];
      const BITCODE_3BD *q = &mesh.vertices[mesh.triangles[i * 3 + 1]];
      const BITCODE_3BD *r = &mesh.vertices[mesh.triangles[i * 3 + 2]];
      const double e1[3] = { q->x - p->x, q->y - p->y, q->z - p->z };
      const double e2[3] = { r->x - p->x, r->y - p->y, r->z - p->z };
      const double c[3]
          = { e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2],
              e1[0] * e2[1] - e1[1] * e2[0] };
      a += 0.5 * sqrt (c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
      // the outward normals give a positive volume
      v6 += p->x * (q->y * r->z - q->z * r->y)
            + p->y * (q->z * r->x - q->x * r->z)
            + p->z * (q->x * r->y - q->y * r->x);
    }
  if (!mesh.num_skipped && (!ntris || mesh.num_triangles == ntris)
      && fabs (a - area) <= tol * area
      && (volume == 0.0 || fabs (v6 / 6 - volume) <= tol * volume))
    ok ("%s: %u triangles, area %g, volume %g", name, mesh.num_triangles, a,
        v6 / 6);
  else
    fail ("%s: %u triangles (%u), area %g (%g), volume %g (%g), %u faces "
          "skipped",
          name, mesh.num_triangles, ntris, a, area, v6 / 6, volume,
          mesh.num_skipped);
  acis_mesh_free (&mesh);
  acis_model_free (&m);
}

/* The SAT of a plate 0-w x 0-h with circular holes of radius r at
   (x[i], 1) */
static char *
plate_sat (double w, double h, unsigned n, const double *x, double r)
{
  const size_t size = 2048 + n * 512;
  char *s = (char *)malloc (size);
  const double px[4] = { 0.0, w, w, 0.0 }, py[4] = { 0.0, 0.0, h, h };
  size_t l;
  if (!s)
    return NULL;
  // 0 body 1 lump 2 shell 3 face 4 plane 5 loop, the outer coedges 6-9,
  // edges 10-13, vertices 14-17, points 18-21, curves 22-25. Each hole
  // from 26 + 6 i: loop coedge edge vertex point ellipse.
  l = (size_t)snprintf (
      s, size,
      "400 %u 1 0 \n"
      "8 LibreDWG 19 ASM 223.0.1.1930 NT 24 Sun Dec 13 10:00:00 2026 \n"
      "1 9.999999999999999547e-07 1.000000000000000036e-10\n"
      "body $-1 $1 $-1 $-1 #\nlump $-1 $-1 $2 $0 #\n"
      "shell $-1 $-1 $-1 $3 $-1 $1 #\n"
      "face $-1 $-1 $5 $2 $-1 $4 forward double out #\n"
      "plane-surface $-1 0 0 0 0 0 1 1 0 0 forward_v I I I I #\n"
      "loop $-1 $%d $6 $3 #\n",
      26 + 6 * n, n ? 26 : -1);
  for (int i = 0; i < 4; i++)
    l += (size_t)snprintf (s + l, size - l,
                           "coedge $-1 $%d $%d $-1 $%d forward $5 $-1 #\n",
                           6 + (i + 1) % 4, 6 + (i + 3) % 4, 10 + i);
  for (int i = 0; i < 4; i++)
    l += (size_t)snprintf (s + l, size - l,
                           "edge $-1 $%d $%d $%d $%d forward #\n", 14 + i,
                           14 + (i + 1) % 4, 6 + i, 22 + i);
  for (int i = 0; i < 4; i++)
    l += (size_t)snprintf (s + l, size - l, "vertex $-1 $%d $%d #\n", 10 + i,
                           18 + i);
  for (int i = 0; i < 4; i++)
    l += (size_t)snprintf (s + l, size - l, "point $-1 %g %g 0 #\n", px[i],
                           py[i]);
  for (int i = 0; i < 4; i++)
    l += (size_t)snprintf (s + l, size - l,
                           "straight-curve $-1 %g %g 0 %g %g 0 I I #\n", px[i],
                           py[i], (px[(i + 1) % 4] - px[i]) / (i % 2 ? h : w),
                           (py[(i + 1) % 4] - py[i]) / (i % 2 ? h : w));
  for (unsigned i = 0; i < n; i++)
    {
      const int b = 26 + 6 * (int)i;
      l += (size_t)snprintf (s + l, size - l,
                             "loop $-1 $%d $%d $3 #\n"
                             "coedge $-1 $%d $%d $-1 $%d reversed $%d $-1 #\n"
                             "edge $-1 $%d $%d $%d $%d forward #\n"
                             "vertex $-1 $%d $%d #\n"
                             "point $-1 %g 1 0 #\n"
                             "ellipse-curve $-1 %g 1 0 0 0 1 %g 0 0 1 I I #\n",
                             i + 1 < n ? b + 6 : -1, b + 1, b + 1, b + 1,
                             b + 2, b, b + 3, b + 3, b + 1, b + 5, b + 2,
                             b + 4, x[i] + r, x[i], r);
    }
  return s;
}

/* The number of wires of the face, of the type, with all points at the
   coordinate c (0 x, 2 z) = val, and if c2 >= 0 also c2 = val2 */
static unsigned
count_at (const Dwg_Entity_3DSOLID *s, int marker, int type, int c, double val,
          int c2, double val2)
{
  unsigned n = 0;
  for (BITCODE_BL i = 0; i < s->num_wires; i++)
    {
      const Dwg_3DSOLID_wire *w = &s->wires[i];
      int at = w->selection_marker == marker && w->type == type;
      for (BITCODE_BL k = 0; k < w->num_points && at; k++)
        {
          const BITCODE_3BD *p = &w->points[k];
          at = fabs ((c ? p->z : p->x) - val) < 1e-6
               && (c2 < 0 || fabs ((c2 ? p->z : p->x) - val2) < 1e-6);
        }
      n += at;
    }
  return n;
}

/* ASM 2009-2018 isolines of partial faces, regenerated, at the positions
   of AutoCAD's wires in test/test-data/2007/ATMOS-DC22S.dwg (ASM 21200) */
static void
test_old_asm (void)
{
  const char *srcdir = getenv ("top_srcdir");
  char path[1024];
  Dwg_Data dwg;
  // 3DSOLID b2, face -5: a cylinder of 49.6 degree around y, its lines
  // at x z
  static const double cyl[3][2]
      = { { 1332.9781485582118, 1179.2895408522081 },
          { 1331.8836874603676, 1179.5002323059064 },
          { 1330.7697450625699, 1179.4632415267217 } };
  unsigned found = 0;
  if (!srcdir)
    srcdir = "../..";
  snprintf (path, sizeof (path), "%s/test/test-data/2007/ATMOS-DC22S.dwg",
            srcdir);
  memset (&dwg, 0, sizeof (dwg));
  if (dwg_read_file (path, &dwg) >= DWG_ERR_CRITICAL)
    {
      ok ("old ASM isolines skipped, no %s", path);
      return;
    }
  for (BITCODE_BL i = 0; i < dwg.num_objects; i++)
    {
      Dwg_Object *obj = &dwg.object[i];
      const Dwg_Entity_3DSOLID *s;
      if (obj->fixedtype != DWG_TYPE__3DSOLID
          || (obj->handle.value != 0xb2 && obj->handle.value != 0x518))
        continue;
      found++;
      s = obj->tio.entity->tio._3DSOLID;
      if (dwg_acis_wireframe (obj))
        {
          fail ("old ASM %s %lX: no wireframe", obj->name,
                (unsigned long)obj->handle.value);
          continue;
        }
      if (obj->handle.value == 0xb2)
        {
          // less than 360 / ISOLINES: the span / 4 steps of the box
          unsigned n = 0, all = 0;
          for (int k = 0; k < 3; k++)
            n += count_at (s, -5, 1, 0, cyl[k][0], 2, cyl[k][1]);
          for (BITCODE_BL k = 0; k < s->num_wires; k++)
            all += s->wires[k].selection_marker == -5;
          if (n == 3 && all == 3)
            ok ("old ASM partial cylinder: 3 lines as AutoCAD");
          else
            fail ("old ASM partial cylinder: %u of %u lines as AutoCAD", n,
                  all);
        }
      else
        {
          // 3DSOLID 518, face -2: a quarter torus tube around x, its circle
          // at 45 degree at x = 780.069
          if (count_at (s, -2, 2, 0, 780.06922273089378, -1, 0.0) == 1)
            ok ("old ASM torus tube: the circle as AutoCAD");
          else
            fail ("old ASM torus tube: no circle at x = 780.069");
        }
    }
  if (found != 2)
    fail ("old ASM: %u of 2 3DSOLIDs found", found);
  dwg_free (&dwg);
}

/* The face triangulation, by 64 segments of a circle */
static void
test_tessellate (Dwg_Object_BLOCK_HEADER *hdr)
{
  const dwg_point_3d o = { 10.0, 10.0, 0.0 };
  const double r = 5.0, h = 15.0;
  const double hole = 6.0 - M_PI * 0.25;
  Dwg_Entity_REGION *region;
  int error;
  // a box: 2 triangles a face, exact
  check_mesh ("BOX mesh", dwg_add_BOX (hdr, &o, NULL, 5.0, 4.0, 3.0), 12,
              2 * (20.0 + 12.0 + 15.0), 60.0, 1e-9);
  // the 64 segments of a circle are within 1 %
  check_mesh ("CYLINDER mesh", dwg_add_CYLINDER (hdr, &o, NULL, h, r, r, r), 0,
              2 * M_PI * r * (r + h), M_PI * r * r * h, 1e-2);
  check_mesh ("CONE mesh", dwg_add_CONE (hdr, &o, NULL, h, r, r, 0.0), 0,
              M_PI * r * (r + hypot (r, h)), M_PI * r * r * h / 3, 1e-2);
  check_mesh ("SPHERE mesh", dwg_add_SPHERE (hdr, &o, NULL, r), 0,
              4 * M_PI * r * r, 4 * M_PI * r * r * r / 3, 1e-2);
  check_mesh ("TORUS mesh", dwg_add_TORUS (hdr, &o, NULL, 10.0, 2.0), 0,
              4 * M_PI * M_PI * 10.0 * 2.0, 2 * M_PI * M_PI * 10.0 * 2.0 * 2.0,
              1e-2);
  // a face with a hole, bridged into one polygon of 4 + 64 + 2 points
  region = dwg_add_REGION (hdr, profile_sat);
  check_mesh ("REGION with a hole", region, 68, hole, 0.0, 1e-3);
  check_mesh (
      "EXTRUDED_SOLID with a hole",
      region ? dwg_add_EXTRUDED_SOLID (
                   hdr, dwg_obj_generic_to_object (region, &error), 3.0, 0.0)
             : NULL,
      0, 2 * hole + 3.0 * (10.0 + M_PI), 3.0 * hole, 1e-2);
  // the nearest corner to the first hole, on the left, has no bridge: 4 +
  // 2 * 64 + 2 * 2 points
  {
    const double x[2] = { 1.5, 3.0 };
    char *sat = plate_sat (10.0, 2.0, 2, x, 0.5);
    check_mesh ("REGION with 2 holes", sat ? dwg_add_REGION (hdr, sat) : NULL,
                134, 20.0 - M_PI * 0.5, 0.0, 1e-3);
    free (sat);
  }
}

/* The points of an edge are limited, with any parameter range */
static void
test_edge_range (void)
{
  static const char edge[] = "edge $-1 $25 0 $25 4.2e8 $8 $26 forward #\n";
  char sat[sizeof (profile_sat) + sizeof (edge)];
  const char *full = strstr (profile_sat, "edge $-1 $25 $25");
  Acis_Model m;
  BITCODE_3BD *pts = NULL;
  unsigned n = 0;
  snprintf (sat, sizeof (sat), "%.*s%s%s", (int)(full - profile_sat),
            profile_sat, edge, strchr (full, '\n') + 1);
  if (!acis_model_read (&m, (unsigned char *)sat, strlen (sat))
      && !acis_edge_points (&m, 16, 64, &pts, &n) && n == 65)
    ok ("edge with a huge range");
  else
    fail ("edge with a huge range: %u points", n);
  free (pts);
  acis_model_free (&m);
}

/* The SAB of a sphere with each magic converts to SAT, and has the same
   wireframe */
static void
test_sab (Dwg_Data *dwg, Dwg_Object_BLOCK_HEADER *hdr)
{
  static const char *magics[]
      = { "ACIS BinaryFile", "ASM BinaryFile4", "ASM BinaryFile" };
  const dwg_point_3d c = { 1.0, 2.0, 3.0 };
  for (int m = 0; m < 3; m++)
    for (int nul = 0; nul < 2; nul++)
      {
        Dwg_Entity_3DSOLID *s = dwg_add_SPHERE (hdr, &c, NULL, 5.0);
        Dwg_Object *obj;
        BITCODE_RC *sab, *data;
        BITCODE_BL size;
        size_t mlen = strlen (magics[m]), size2;
        int error;
        if (!s || dwg_convert_SAT_to_SAB ((char *)s->acis_data, &sab, &size)
            || size < 16)
          {
            fail ("SAT to SAB");
            continue;
          }
        // replace the "ASM BinaryFile4" of the converted SAB
        size2 = size - 15 + mlen + (size_t)nul;
        data = (BITCODE_RC *)calloc (size2, 1);
        memcpy (data, magics[m], mlen);
        memcpy (&data[mlen + (size_t)nul], &sab[15], size - 15);
        free (sab);
        obj = dwg_obj_generic_to_object (s, &error);
        if (!obj || dwg_obj_set_sab (obj, data, (BITCODE_BL)size2))
          {
            free (data);
            fail ("dwg_obj_set_sab");
            continue;
          }
        if (dwg_acis_wireframe (obj))
          fail ("SAB %s%s: wireframe", magics[m], nul ? "\\0" : "");
        else
          check_solid ("SAB sphere", s, 0, 3, 4);
        if (!dwg_convert_SAB_to_SAT1 (s) && s->num_blocks && s->encr_sat_data
            && s->encr_sat_data[0]
            && strstr (s->encr_sat_data[0], "asmheader $-1 -1 ")
            && strstr (s->encr_sat_data[0], " forward_v I I I I #"))
          ok ("SAB %s%s to SAT", magics[m], nul ? "\\0" : "");
        else
          {
            // the sphere surface may be in a later block
            int found = 0;
            for (BITCODE_BL b = 0; s->encr_sat_data && b < s->num_blocks; b++)
              if (s->encr_sat_data[b]
                  && strstr (s->encr_sat_data[b], " forward_v I I I I #"))
                found = 1;
            if (found)
              ok ("SAB %s%s to SAT", magics[m], nul ? "\\0" : "");
            else
              fail ("SAB %s%s to SAT", magics[m], nul ? "\\0" : "");
          }
      }
  (void)dwg;
}

int
main (int argc, char *argv[])
{
  Dwg_Data *dwg = dwg_new_Document (R_2000, 0, 0);
  Dwg_Object *mspace = dwg ? dwg_model_space_object (dwg) : NULL;
  Dwg_Object_BLOCK_HEADER *hdr;
  const dwg_point_3d o = { 10.0, 10.0, 0.0 };
  Dwg_Entity_3DSOLID *s;
  double a[5];
  (void)argc;
  (void)argv;
  lvl = is_make_silent () ? 0 : 2; // print ok
  if (!mspace)
    {
      fail ("dwg_new_Document");
      return 1;
    }
  hdr = mspace->tio.object->tio.BLOCK_HEADER;
  dwg->header_vars.ISOLINES = 4;

  test_magics ();

  // a cylinder: 4 generator lines, no circles along the axis
  s = dwg_add_CYLINDER (hdr, &o, NULL, 15.0, 5.0, 5.0, 5.0);
  check_solid ("CYLINDER", s, 4, 0, 0);
  a[0] = 10.0;
  a[1] = 10.0;
  a[2] = 5.0;
  a[3] = -7.5;
  a[4] = 22.5;
  if (s && points_on (s, on_cylinder, a))
    ok ("CYLINDER wires on the surface");
  else
    fail ("CYLINDER wires on the surface");
  // a cone: 4 lines from the base to the apex
  s = dwg_add_CONE (hdr, &o, NULL, 15.0, 5.0, 5.0, 0.0);
  check_solid ("CONE", s, 4, 0, 0);
  // a sphere: 4 meridian arcs, 3 circles at -45, 0, 45 degree
  s = dwg_add_SPHERE (hdr, &o, NULL, 5.0);
  check_solid ("SPHERE", s, 0, 3, 4);
  a[0] = 10.0;
  a[1] = 10.0;
  a[2] = 0.0;
  a[3] = 5.0;
  if (s && points_on (s, on_sphere, a))
    ok ("SPHERE wires on the surface");
  else
    fail ("SPHERE wires on the surface");
  if (s && fabs (s->point.x - 10.0) < 1e-9 && fabs (s->point.y - 10.0) < 1e-9
      && fabs (s->point.z) < 1e-9)
    ok ("SPHERE point (%g, %g, %g)", s->point.x, s->point.y, s->point.z);
  else if (s)
    fail ("SPHERE point (%g, %g, %g)", s->point.x, s->point.y, s->point.z);
  // a ring torus without edges: 4 circles around the tube, 4 around the
  // axis
  s = dwg_add_TORUS (hdr, &o, NULL, 10.0, 2.0);
  check_solid ("TORUS", s, 0, 8, 0);
  a[0] = 10.0;
  a[1] = 10.0;
  a[2] = 0.0;
  a[3] = 10.0;
  a[4] = 2.0;
  if (s && points_on (s, on_torus, a))
    ok ("TORUS wires on the surface");
  else
    fail ("TORUS wires on the surface");
  // planar faces have no isolines
  s = dwg_add_BOX (hdr, &o, NULL, 5.0, 4.0, 3.0);
  check_solid ("BOX", s, 0, 0, 0);
  s = dwg_add_WEDGE (hdr, &o, NULL, 5.0, 4.0, 3.0);
  check_solid ("WEDGE", s, 0, 0, 0);

  test_sab (dwg, hdr);
  test_tessellate (hdr);
  test_edge_range ();
  test_old_asm ();

  // DXF import: the DXF has no wires, they are generated
  {
    const char *dxf = "acis_wire.dxf";
    double x[40];
    char *sat;
    size_t len;
    dwg_add_SPHERE (hdr, &o, NULL, 5.0);
    // a SAT with 3 blocks of 4096 bytes, the first ends within a number, and
    // no newline at the end
    for (int i = 0; i < 40; i++)
      x[i] = 2.0 * i + 1.0;
    sat = plate_sat (80.0, 2.0, 40, x, 0.5);
    strcat (sat, "End-of-ACIS-data");
    len = strlen (sat);
    s = dwg_add_3DSOLID (hdr, sat);
    if (!s || s->num_blocks != 3 || !isdigit (sat[4095])
        || !isdigit (sat[4096]))
      fail ("3DSOLID with %u blocks", s ? s->num_blocks : 0);
    for (int binary = 0; binary < 2; binary++)
      {
        Dwg_Data dwg2;
        int found = 0, blocks = 0;
        memset (&dwg2, 0, sizeof (dwg2));
        if (dxf_write_file (dxf, dwg, binary) == 0
            && dxf_read_file (dxf, &dwg2) < DWG_ERR_CRITICAL)
          {
            for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
              if (dwg2.object[i].fixedtype == DWG_TYPE__3DSOLID)
                {
                  const Dwg_Entity_3DSOLID *t
                      = dwg2.object[i].tio.entity->tio._3DSOLID;
                  if (t->num_wires == 7 && count_type (t, 2) == 3)
                    found++;
                  if (t->acis_data
                      && !strncmp ((char *)t->acis_data, sat, len))
                    blocks++;
                }
            if (found)
              ok ("DXF import: %d spheres with 7 wires", found);
            else
              fail ("DXF import: no sphere with 7 wires");
            if (blocks == 1)
              ok ("DXF import: SAT with 3 blocks, binary=%d", binary);
            else
              fail ("DXF import: SAT with 3 blocks, binary=%d", binary);
            dwg_free (&dwg2);
          }
        else
          fail ("DXF write/read");
        unlink (dxf);
      }
    free (sat);
  }
  dwg_free (dwg);
  free (dwg);
  return numfailed () ? 1 : 0;
}
