/* The SAB magics, and the wireframe (isolines) of the ACIS entities, as
   AutoCAD writes it: test/test-data/2000/{Cylinder,Cone,sphere,Torus}.dwg
   have 4 lines, 4 lines, 4 arcs and 3 circles, 4 arcs and 4 circles. */
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include "dwg.h"
#include "dwg_api.h"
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
            && strstr (s->encr_sat_data[0], "sphere-surface"))
          ok ("SAB %s%s to SAT", magics[m], nul ? "\\0" : "");
        else
          {
            // the sphere surface may be in a later block
            int found = 0;
            for (BITCODE_BL b = 0; s->encr_sat_data && b < s->num_blocks; b++)
              if (s->encr_sat_data[b]
                  && strstr (s->encr_sat_data[b], "sphere-surface"))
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

  // DXF import: the DXF has no wires, they are generated
  {
    const char *dxf = "acis_wire.dxf";
    Dwg_Data dwg2;
    int found = 0;
    dwg_add_SPHERE (hdr, &o, NULL, 5.0);
    memset (&dwg2, 0, sizeof (dwg2));
    if (dxf_write_file (dxf, dwg, 0) == 0
        && dxf_read_file (dxf, &dwg2) < DWG_ERR_CRITICAL)
      {
        for (BITCODE_BL i = 0; i < dwg2.num_objects; i++)
          if (dwg2.object[i].fixedtype == DWG_TYPE__3DSOLID)
            {
              const Dwg_Entity_3DSOLID *t
                  = dwg2.object[i].tio.entity->tio._3DSOLID;
              if (t->num_wires == 7 && count_type (t, 2) == 3)
                found++;
            }
        if (found)
          ok ("DXF import: %d spheres with 7 wires", found);
        else
          fail ("DXF import: no sphere with 7 wires");
        dwg_free (&dwg2);
      }
    else
      fail ("DXF write/read");
    unlink (dxf);
  }
  dwg_free (dwg);
  return numfailed () ? 1 : 0;
}
