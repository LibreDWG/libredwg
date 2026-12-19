/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2026 Free Software Foundation, Inc.                        */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * acis.c: the ACIS SAT/SAB converters and the SAT parser
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#include "dwg.h"
#include "common.h"
#define DWG_LOGLEVEL loglevel
#include "logging.h"
#include "dwg_api.h"
#include "bits.h"
#include "acis.h"

/* The length of the SAB magic */
EXPORT size_t
dwg_sab_magic_len (const unsigned char *restrict data, size_t size,
                   int *restrict is_asm)
{
  static const struct
  {
    const char *s;
    size_t len;
    int is_asm;
  } magics[] = { { "ACIS BinaryFile", 15, 0 },
                 { "ASM BinaryFile4", 15, 1 },
                 { "ASM BinaryFile", 14, 1 } };
  if (is_asm)
    *is_asm = 0;
  if (!data)
    return 0;
  for (int i = 0; i < ARRAY_SIZE (magics); i++)
    {
      const size_t len = magics[i].len;
      if (size >= len && !memcmp (data, magics[i].s, len))
        {
          if (is_asm)
            *is_asm = magics[i].is_asm;
          // an optional NUL after the magic
          return (size > len && data[len] == '\0') ? len + 1 : len;
        }
    }
  return 0;
}

size_t
dwg_acis_date (char *date, size_t size)
{
  time_t rawtime;
  struct tm *tm;

  time (&rawtime);
  tm = localtime (&rawtime);
  // "Thu Mar 26 22:02:42 2009"
  return strftime (date, size, "%a %b %d %H:%M:%S %Y", tm);
}

/* vector helpers */
dwg_point_3d
acis_v (const double x, const double y, const double z)
{
  dwg_point_3d v;
  v.x = x;
  v.y = y;
  v.z = z;
  return v;
}
dwg_point_3d
acis_add_v (const dwg_point_3d a, const dwg_point_3d b)
{
  return acis_v (a.x + b.x, a.y + b.y, a.z + b.z);
}
dwg_point_3d
acis_sub_v (const dwg_point_3d a, const dwg_point_3d b)
{
  return acis_v (a.x - b.x, a.y - b.y, a.z - b.z);
}
dwg_point_3d
acis_mul_v (const dwg_point_3d a, const double f)
{
  return acis_v (a.x * f, a.y * f, a.z * f);
}
double
acis_dot_v (const dwg_point_3d a, const dwg_point_3d b)
{
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
dwg_point_3d
acis_cross_v (const dwg_point_3d a, const dwg_point_3d b)
{
  return acis_v (a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                 a.x * b.y - a.y * b.x);
}
double
acis_len_v (const dwg_point_3d a)
{
  return sqrt (acis_dot_v (a, a));
}
dwg_point_3d
acis_unit_v (const dwg_point_3d a)
{
  const double l = acis_len_v (a);
  return l > 0.0 ? acis_mul_v (a, 1.0 / l) : a;
}

/* Split the SAT text into its records, keeping the pointers, numbers and
   the first words of each. */
int
acis_parse (const char *sat, Acis_Rec **recsp, int *nump, int *versionp)
{
  const char *p = sat;
  Acis_Rec *recs = NULL;
  int num = 0, alloc = 0, i;

  *versionp = (int)strtol (sat, NULL, 10);
  for (i = 0; i < 3; i++)
    {
      p = strchr (p, '\n');
      if (!p)
        return 1;
      p++;
    }
  while (1)
    {
      Acis_Rec *r;
      size_t l;
      // the attribute, and since ACIS 7.0 the history id and pointer
      int skip = *versionp >= 700 ? 3 : 1;
      while (*p && isspace ((unsigned char)*p))
        p++;
      if (!*p || !strncmp (p, "End-of-", 7))
        break;
      if (num >= alloc)
        {
          Acis_Rec *n;
          alloc = alloc ? alloc * 2 : 64;
          n = (Acis_Rec *)realloc (recs, alloc * sizeof (Acis_Rec));
          if (!n)
            {
              free (recs);
              return 1;
            }
          recs = n;
        }
      r = &recs[num++];
      memset (r, 0, sizeof (*r));
      l = strcspn (p, " \t\r\n#");
      memcpy (r->name, p, l < sizeof (r->name) ? l : sizeof (r->name) - 1);
      p += l;
      while (1)
        {
          char *end;
          double d;
          while (*p && isspace ((unsigned char)*p))
            p++;
          if (!*p)
            {
              free (recs);
              return 1; // unterminated record
            }
          if (*p == '#')
            {
              p++;
              break;
            }
          if (skip > 0)
            {
              skip--;
              p += strcspn (p, " \t\r\n#");
              continue;
            }
          if (*p == '$')
            {
              const long v = strtol (p + 1, &end, 10);
              if (r->np < 12)
                r->p[r->np] = (int)v;
              r->np++;
              p = end > p + 1 ? end : p + 1;
              continue;
            }
          if (*p == '@') // a string with its length
            {
              long len = strtol (p + 1, &end, 10);
              p = end > p + 1 ? end : p + 1;
              if (*p == ' ')
                p++;
              while (len-- > 0 && *p)
                p++;
              continue;
            }
          d = strtod (p, &end);
          if (end != p
              && (!*end || isspace ((unsigned char)*end) || *end == '#'))
            {
              if (r->nn < 16)
                r->n[r->nn] = d;
              r->nn++;
              p = end;
              continue;
            }
          l = strcspn (p, " \t\r\n#");
          if (r->nw < 8)
            memcpy (r->w[r->nw], p,
                    l < sizeof (r->w[0]) ? l : sizeof (r->w[0]) - 1);
          r->nw++;
          p += l;
        }
    }
  *recsp = recs;
  *nump = num;
  return 0;
}

dwg_point_3d
acis_xform (const Acis_Xform *xf, const dwg_point_3d p, const int is_point)
{
  dwg_point_3d r;
  if (!xf->set)
    return p;
  r.x = (p.x * xf->a[0] + p.y * xf->a[3] + p.z * xf->a[6]) * xf->scale;
  r.y = (p.x * xf->a[1] + p.y * xf->a[4] + p.z * xf->a[7]) * xf->scale;
  r.z = (p.x * xf->a[2] + p.y * xf->a[5] + p.z * xf->a[8]) * xf->scale;
  if (is_point)
    {
      r.x += xf->t[0];
      r.y += xf->t[1];
      r.z += xf->t[2];
    }
  return r;
}

/* the ellipse helpers */
dwg_point_3d
acis_ell_minor (const Acis_Pedge *e)
{
  return acis_mul_v (acis_unit_v (acis_cross_v (e->n, e->m)),
                     e->ratio * acis_len_v (e->m));
}
double
acis_ell_param (const Acis_Pedge *e, const dwg_point_3d p)
{
  const dwg_point_3d d = acis_sub_v (p, e->c);
  const dwg_point_3d mi = acis_ell_minor (e);
  return atan2 (acis_dot_v (d, mi) / acis_dot_v (mi, mi),
                acis_dot_v (d, e->m) / acis_dot_v (e->m, e->m));
}

/* The SAB tags */
static void
sab_tag_str (Bit_Chain *dat, const BITCODE_RC tag, const char *s,
             const size_t len)
{
  bit_write_RC (dat, tag);
  bit_write_RC (dat, (BITCODE_RC)len);
  bit_write_TF (dat, (BITCODE_TF)s, len);
}
/* subidents and the ident, e.g. plane-surface */
static void
sab_name (Bit_Chain *dat, const char *name)
{
  const char *p = name, *dash;
  while ((dash = strchr (p, '-')) && dash[1])
    {
      sab_tag_str (dat, 14, p, (size_t)(dash - p));
      p = dash + 1;
    }
  sab_tag_str (dat, 13, p, strlen (p));
}
static void
sab_ptr (Bit_Chain *dat, const int idx)
{
  bit_write_RC (dat, 12);
  bit_write_RL (dat, (BITCODE_RL)idx);
}
static void
sab_long (Bit_Chain *dat, const int v)
{
  bit_write_RC (dat, 4);
  bit_write_RL (dat, (BITCODE_RL)v);
}
static void
sab_double (Bit_Chain *dat, const double v)
{
  bit_write_RC (dat, 6);
  bit_write_RD (dat, v);
}
/* 19 position, 20 vector */
static void
sab_3d (Bit_Chain *dat, const BITCODE_RC tag, const dwg_point_3d p)
{
  bit_write_RC (dat, tag);
  bit_write_RD (dat, p.x);
  bit_write_RD (dat, p.y);
  bit_write_RD (dat, p.z);
}
static void
sab_bool (Bit_Chain *dat, const int b)
{
  bit_write_RC (dat, b ? 10 : 11);
}
static void
sab_bools (Bit_Chain *dat, const int b, const int num)
{
  int i;
  for (i = 0; i < num; i++)
    sab_bool (dat, b);
}

/* Convert the ACIS SAT text (any version) to the ASM SAB, as AutoCAD r2018
   writes it into the AcDs section. Only the records of the geometry the add
   API creates: the topology, points, straight and elliptical curves, plane,
   cone, sphere and torus surfaces. Attributes are dropped, a body transform
   applied to the geometry. Returns 0 on success, with the malloced data. */
EXPORT int
dwg_convert_SAT_to_SAB (const char *restrict sat, BITCODE_RC **restrict sabp,
                        BITCODE_BL *restrict sizep)
{
  Acis_Rec *recs = NULL;
  Acis_Xform xf;
  Bit_Chain dat = { 0 };
  int num = 0, version, i, n, error = 1;
  int *map = NULL;
  char date[48];
  double units = 1.0, scale = 1.0;
  const char *p;

  *sabp = NULL;
  *sizep = 0;
  memset (&xf, 0, sizeof (xf));
  if (!sat || acis_parse (sat, &recs, &num, &version))
    {
      LOG_ERROR ("Invalid SAT data");
      return 1;
    }
  // the header: the date in the 2nd line, the units in the 3rd
  date[0] = '\0';
  p = strchr (sat, '\n');
  if (p)
    {
      int k;
      p++;
      for (k = 0; k < 3 && p; k++)
        {
          char *end;
          const long len = strtol (p, &end, 10);
          if (end == p || len < 0 || *end != ' '
              || strlen (end + 1) < (size_t)len)
            {
              p = NULL;
              break;
            }
          if (k == 2 && len < (long)sizeof (date))
            {
              memcpy (date, end + 1, len);
              date[len] = '\0';
            }
          p = end + 1 + len;
        }
      p = p ? strchr (p, '\n') : NULL;
      if (p)
        units = strtod (p + 1, NULL);
    }
  if (!date[0])
    dwg_acis_date (date, sizeof (date));
  if (!(units > 0.0))
    units = 1.0;

  map = (int *)calloc (num ? num : 1, sizeof (int));
  if (!map)
    goto done;
#define SAB_IS(i, nm) (!strcmp (recs[i].name, nm))
#define SAB_PTR(i, k) ((k) < recs[i].np && (k) < 12 ? recs[i].p[k] : -1)
#define SAB_MAP(ptr) ((ptr) >= 0 && (ptr) < num ? map[ptr] : -1)
#define SAB_NUM(i, k) recs[i].n[k]
#define SAB_PT(i, k)                                                          \
  acis_v (SAB_NUM (i, k), SAB_NUM (i, (k) + 1), SAB_NUM (i, (k) + 2))
#define SAB_POS(i, k) acis_xform (&xf, SAB_PT (i, k), 1)
#define SAB_DIR(i, k) acis_unit_v (acis_xform (&xf, SAB_PT (i, k), 0))
#define SAB_VEC(i, k) acis_xform (&xf, SAB_PT (i, k), 0)
#define SAB_WORD(i, k) ((k) < recs[i].nw && (k) < 8 ? recs[i].w[k] : "")
#define SAB_REVERSED(w) (!strcmp (w, "reversed") || !strcmp (w, "I"))
  // the new record index, after the asmheader. Drop the attributes.
  n = 1;
  for (i = 0; i < num; i++)
    {
      const char *nm = recs[i].name;
      const size_t l = strlen (nm);
      map[i] = -1;
      if (SAB_IS (i, "transform"))
        {
          if (recs[i].nn < 13)
            {
              LOG_ERROR ("Invalid SAT transform");
              goto done;
            }
          if (!xf.set)
            {
              int k;
              xf.set = 1;
              for (k = 0; k < 9; k++)
                xf.a[k] = SAB_NUM (i, k);
              for (k = 0; k < 3; k++)
                xf.t[k] = SAB_NUM (i, 9 + k);
              xf.scale = scale = SAB_NUM (i, 12);
            }
          continue;
        }
      if ((l >= 6 && !strcmp (&nm[l - 6], "attrib"))
          || SAB_IS (i, "asmheader"))
        continue;
      if (!(SAB_IS (i, "body") || SAB_IS (i, "lump") || SAB_IS (i, "shell")
            || SAB_IS (i, "face") || SAB_IS (i, "loop") || SAB_IS (i, "coedge")
            || SAB_IS (i, "edge") || SAB_IS (i, "vertex")
            || SAB_IS (i, "point") || SAB_IS (i, "straight-curve")
            || SAB_IS (i, "ellipse-curve") || SAB_IS (i, "plane-surface")
            || SAB_IS (i, "cone-surface") || SAB_IS (i, "sphere-surface")
            || SAB_IS (i, "torus-surface")))
        {
          LOG_WARN ("Unsupported SAT record %s for SAB", nm);
          goto done;
        }
      map[i] = n++;
    }

  bit_chain_alloc (&dat);
  bit_write_TF (&dat, (BITCODE_TF) "ASM BinaryFile4", 15);
  bit_write_RL (&dat, 22300); // version
  bit_write_RL (&dat, 0);     // num_records: until the end marker
  bit_write_RL (&dat, 2);     // num_entities: the asmheader and the body
  bit_write_RL (&dat, 4);     // flags
  sab_tag_str (&dat, 7, "LibreDWG", 8);
  sab_tag_str (&dat, 7, "ASM 223.0.1.1930 NT", 19);
  sab_tag_str (&dat, 7, date, strlen (date));
  sab_double (&dat, units);
  sab_double (&dat, 9.999999999999999547e-07); // resabs
  sab_double (&dat, 1.000000000000000036e-10); // resnor
  sab_name (&dat, "asmheader");
  sab_ptr (&dat, -1);
  sab_long (&dat, -1);
  sab_tag_str (&dat, 7, "223.0.1.1930", 12);
  bit_write_RC (&dat, 17);

  for (i = 0; i < num; i++)
    {
      if (map[i] < 0)
        continue;
      sab_name (&dat, recs[i].name);
      // the attribute, history id and pointer
      sab_ptr (&dat, -1);
      sab_long (&dat, -1);
      sab_ptr (&dat, -1);
      if (SAB_IS (i, "body"))
        {
          sab_ptr (&dat, SAB_MAP (SAB_PTR (i, 0)));
          sab_ptr (&dat, SAB_MAP (SAB_PTR (i, 1)));
          sab_ptr (&dat, -1); // the transform is applied
        }
      else if (SAB_IS (i, "lump") || SAB_IS (i, "loop"))
        {
          int k;
          for (k = 0; k < 3; k++)
            sab_ptr (&dat, SAB_MAP (SAB_PTR (i, k)));
        }
      else if (SAB_IS (i, "shell"))
        {
          int k;
          for (k = 0; k < 5; k++)
            sab_ptr (&dat, SAB_MAP (SAB_PTR (i, k)));
        }
      else if (SAB_IS (i, "face"))
        {
          int k;
          const int dbl = !strcmp (SAB_WORD (i, 1), "double");
          for (k = 0; k < 5; k++)
            sab_ptr (&dat, SAB_MAP (SAB_PTR (i, k)));
          sab_bool (&dat, SAB_REVERSED (SAB_WORD (i, 0)));
          sab_bool (&dat, dbl);
          if (dbl)
            sab_bool (&dat, !strcmp (SAB_WORD (i, 2), "in"));
        }
      else if (SAB_IS (i, "coedge"))
        {
          int k;
          for (k = 0; k < 4; k++)
            sab_ptr (&dat, SAB_MAP (SAB_PTR (i, k)));
          sab_bool (&dat, SAB_REVERSED (SAB_WORD (i, 0)));
          sab_ptr (&dat, SAB_MAP (SAB_PTR (i, 4)));
          sab_long (&dat, 0);
          sab_ptr (&dat, SAB_MAP (SAB_PTR (i, 5)));
        }
      else if (SAB_IS (i, "edge"))
        {
          // the parameters of the vertices on the curve, in the sense of
          // the edge
          const int v1 = SAB_PTR (i, 0), v2 = SAB_PTR (i, 1);
          const int c = SAB_PTR (i, 3);
          const int rev = SAB_REVERSED (SAB_WORD (i, 0));
          double t[2] = { 1.0, 0.0 }; // a degenerate edge, as AutoCAD
          int k;
          for (k = 0; k < 2 && c >= 0 && c < num; k++)
            {
              const int v = k ? v2 : v1;
              const int pt
                  = v >= 0 && v < num && recs[v].np >= 1 && recs[v].np <= 12
                        ? recs[v].p[recs[v].np - 1]
                        : -1;
              dwg_point_3d pp;
              if (pt < 0 || pt >= num || !SAB_IS (pt, "point")
                  || recs[pt].nn < 3)
                {
                  LOG_ERROR ("Invalid SAT edge vertex");
                  goto done;
                }
              pp = SAB_POS (pt, 0);
              if (SAB_IS (c, "straight-curve") && recs[c].nn >= 6)
                t[k] = acis_dot_v (acis_sub_v (pp, SAB_POS (c, 0)),
                                   SAB_DIR (c, 3));
              else if (SAB_IS (c, "ellipse-curve") && recs[c].nn >= 10)
                {
                  Acis_Pedge e;
                  memset (&e, 0, sizeof (e));
                  e.c = SAB_POS (c, 0);
                  e.n = SAB_DIR (c, 3);
                  e.m = SAB_VEC (c, 6);
                  e.ratio = SAB_NUM (c, 9);
                  t[k] = acis_ell_param (&e, pp);
                }
              else
                {
                  LOG_WARN ("Unsupported SAT edge curve for SAB");
                  goto done;
                }
              if (rev)
                t[k] = -t[k];
            }
          // c is checked against num in the loop above only
          if (c >= 0 && c < num && SAB_IS (c, "ellipse-curve"))
            {
              if (v1 == v2)
                t[1] = t[0] + 2.0 * M_PI;
              else
                while (t[1] <= t[0] + 1e-12)
                  t[1] += 2.0 * M_PI;
            }
          sab_ptr (&dat, SAB_MAP (v1));
          sab_double (&dat, t[0]);
          sab_ptr (&dat, SAB_MAP (v2));
          sab_double (&dat, t[1]);
          sab_ptr (&dat, SAB_MAP (SAB_PTR (i, 2)));
          sab_ptr (&dat, SAB_MAP (c));
          sab_bool (&dat, rev);
          sab_tag_str (&dat, 7, "unknown", 7);
        }
      else if (SAB_IS (i, "vertex"))
        {
          // the edge, if the vertex is its start (0) or end (1), the point
          const int e = SAB_PTR (i, 0);
          const int end = e >= 0 && e < num && SAB_IS (e, "edge")
                          && SAB_PTR (e, 0) != i && SAB_PTR (e, 1) == i;
          sab_ptr (&dat, SAB_MAP (e));
          sab_long (&dat, end);
          sab_ptr (&dat, recs[i].np >= 1 && recs[i].np <= 12
                             ? SAB_MAP (recs[i].p[recs[i].np - 1])
                             : -1);
        }
      else if (SAB_IS (i, "point"))
        {
          if (recs[i].nn < 3)
            goto invalid;
          sab_3d (&dat, 19, SAB_POS (i, 0));
        }
      else if (SAB_IS (i, "straight-curve"))
        {
          if (recs[i].nn < 6)
            goto invalid;
          sab_3d (&dat, 19, SAB_POS (i, 0));
          sab_3d (&dat, 20, SAB_DIR (i, 3));
          sab_bools (&dat, 0, 2); // unbounded
        }
      else if (SAB_IS (i, "ellipse-curve"))
        {
          if (recs[i].nn < 10)
            goto invalid;
          sab_3d (&dat, 19, SAB_POS (i, 0));
          sab_3d (&dat, 20, SAB_DIR (i, 3));
          sab_3d (&dat, 20, SAB_VEC (i, 6));
          sab_double (&dat, SAB_NUM (i, 9));
          sab_bools (&dat, 0, 2);
        }
      else if (SAB_IS (i, "plane-surface"))
        {
          if (recs[i].nn < 9)
            goto invalid;
          sab_3d (&dat, 19, SAB_POS (i, 0));
          sab_3d (&dat, 20, SAB_DIR (i, 3));
          sab_3d (&dat, 20, SAB_DIR (i, 6));
          sab_bool (&dat, !strcmp (SAB_WORD (i, 0), "reverse_v"));
          sab_bools (&dat, 0, 4);
        }
      else if (SAB_IS (i, "cone-surface"))
        {
          int k, rev = 0;
          if (recs[i].nn < 13)
            goto invalid;
          for (k = 0; k < recs[i].nw && k < 8; k++)
            if (!strcmp (recs[i].w[k], "reversed"))
              rev = 1;
          sab_3d (&dat, 19, SAB_POS (i, 0));
          sab_3d (&dat, 20, SAB_DIR (i, 3));
          sab_3d (&dat, 20, SAB_VEC (i, 6));
          sab_double (&dat, SAB_NUM (i, 9));
          sab_bools (&dat, 0, 2);
          sab_double (&dat, SAB_NUM (i, 10));
          sab_double (&dat, SAB_NUM (i, 11));
          sab_double (&dat, SAB_NUM (i, 12) * scale);
          sab_bool (&dat, rev);
          sab_bools (&dat, 0, 4);
        }
      else if (SAB_IS (i, "sphere-surface"))
        {
          if (recs[i].nn < 10)
            goto invalid;
          sab_3d (&dat, 19, SAB_POS (i, 0));
          sab_double (&dat, SAB_NUM (i, 3) * scale);
          sab_3d (&dat, 20, SAB_DIR (i, 4));
          sab_3d (&dat, 20, SAB_DIR (i, 7));
          sab_bool (&dat, !strcmp (SAB_WORD (i, 0), "reverse_v"));
          sab_bools (&dat, 0, 4);
        }
      else if (SAB_IS (i, "torus-surface"))
        {
          if (recs[i].nn < 11)
            goto invalid;
          sab_3d (&dat, 19, SAB_POS (i, 0));
          sab_3d (&dat, 20, SAB_DIR (i, 3));
          sab_double (&dat, SAB_NUM (i, 6) * scale);
          sab_double (&dat, SAB_NUM (i, 7) * scale);
          sab_3d (&dat, 20, SAB_DIR (i, 8));
          sab_bool (&dat, !strcmp (SAB_WORD (i, 0), "reverse_v"));
          sab_bools (&dat, 0, 4);
        }
      bit_write_RC (&dat, 17); // end of record
    }
  sab_tag_str (&dat, 14, "End", 3);
  sab_tag_str (&dat, 14, "of", 2);
  sab_tag_str (&dat, 14, "ASM", 3);
  sab_tag_str (&dat, 13, "data", 4);
  if (dat.byte < 15 || !dat.chain)
    goto done;
  *sabp = (BITCODE_RC *)malloc (dat.byte);
  if (!*sabp)
    goto done;
  memcpy (*sabp, dat.chain, dat.byte);
  *sizep = (BITCODE_BL)dat.byte;
  error = 0;
  goto done;
invalid:
  LOG_ERROR ("Invalid SAT record %s", recs[i].name);
done:
#undef SAB_IS
#undef SAB_PTR
#undef SAB_MAP
#undef SAB_NUM
#undef SAB_PT
#undef SAB_POS
#undef SAB_DIR
#undef SAB_VEC
#undef SAB_WORD
#undef SAB_REVERSED
  if (dat.chain)
    bit_chain_free (&dat);
  free (map);
  free (recs);
  return error;
}

#ifndef DISABLE_DXF

static int
new_encr_sat_data_line (Dwg_Entity_3DSOLID *restrict _obj, Bit_Chain *dest,
                        unsigned int i)
{
#  if 0
  if (i + 1 >= _obj->num_blocks)
  {
    _obj->encr_sat_data
        = realloc (_obj->encr_sat_data, (i + 2) * sizeof (char *));
    _obj->block_size
        = realloc (_obj->block_size, (i + 2) * sizeof (BITCODE_BL));
    _obj->num_blocks = i + 1;
  }
  // fresh, the dest buf is too large
  _obj->encr_sat_data[i] = calloc (dest->byte + 2, 1);
  // ensure proper eol, dxf out relies on that.
  bit_write_TF (dest, (BITCODE_TF) "\n\000", 2);
  memcpy (_obj->encr_sat_data[i], dest->chain, dest->byte);
  _obj->block_size[i] = dest->byte - 1; // dont count the final 0
  bit_set_position (dest, 0);
  i++;
#  endif
  // ensure proper eol, dxf out relies on that
  bit_write_TF (dest, (BITCODE_TF) "\n", 1);
  return i;
}

// TODO SAT_enum

// logical values are class-specific, and must be strings.
static const char *
SAT_boolean (const char *act_record, bool value)
{
  static int argc = 0;
  if (!strEQc (act_record, "varblendsplsur") && !strEQc (act_record, "face")
      && !strEQc (act_record, "bdy_geom"))
    argc = 0;

  if (strEQc (act_record, "sphere") || strEQc (act_record, "plane")
      || strEQc (act_record, "stripc") || strEQc (act_record, "torus"))
    return !value ? "forward_v" : "reverse_v";
  else if (strEQc (act_record, "spline") || strEQc (act_record, "edge")
           || strEQc (act_record, "meshsurf") || strEQc (act_record, "pcurve")
           || strEQc (act_record, "intcurve"))
    return !value ? "forward" : "reversed";
  else if (strEQc (act_record, "surfcur") || strEQc (act_record, "bldcur")
           || strEQc (act_record, "parcur") || strEQc (act_record, "projcur")
           || strEQc (act_record, "perspsil"))
    return !value ? "surf2" : "surf1";
  else if (strEQc (act_record, "sweepsur"))
    return !value ? "normal" : "angled";
  else if (strEQc (act_record, "var_cross_section"))
    return value ? "radius" : "no_radius";
  else if (strEQc (act_record, "var_radius"))
    return value ? "uncalibrated" : "calibrated";
  else if (strEQc (act_record, "wire"))
    return value ? "in" : "out";
  else if (strEQc (act_record, "adv_var_blend"))
    return !value ? "sharp" : "smooth";
  else if (strEQc (act_record, "attrib_fhlhead"))
    return !value ? "invalid" : "valid";
  else if (strEQc (act_record, "attrib_fhlplist")
           || strEQc (act_record, "attrib_fhl_slist"))
    return !value ? "invisible" : "visible";
  else if (strEQc (act_record, "bl_ent_ent") || strEQc (act_record, "bl_inst"))
    return !value ? "unset" : "set";

  // TODO orthosur undocumented
  // now the few classes with mult. locical args
  else if (strEQc (act_record, "face"))
    {
      if (!argc)
        {
          argc++;
          return !value ? "forward" : "reversed";
        }
      else if (argc == 1)
        {
          argc++;
          return !value ? "single" : "double";
        }
      else
        {
          argc = 0;
          return !value ? "out" : "in";
        }
    }
  else if (strEQc (act_record, "varblendsplsur"))
    {
      if (!argc)
        {
          argc++;
          return !value ? "concave" : "convex";
        }
      else
        {
          argc = 0;
          return !value ? "rb_snapshot" : "rb_envelope";
        }
    }
  else if (strEQc (act_record, "attrib_var_blend"))
    {
      if (!argc)
        {
          argc++;
          return value ? "uncalibrated" : "calibrated";
        }
      else if (argc == 1)
        {
          argc++;
          return !value ? "one_radius" : "two_radii";
        }
      else
        {
          argc = 0;
          return !value ? "forward" : "reversed";
        }
    }
  else if (strEQc (act_record, "bdy_geom"))
    {
      if (!argc)
        {
          argc++;
          return value ? "non_cross" : "cross";
        }
      else
        {
          argc++;
          return !value ? "non_smooth" : "smooth";
        }
    }
  else
    return value ? "I" : "F";
}

/* Converts v2 SAB acis_data in-place to SAT v1 encr_sat_data[].
   Sets dxf_sab_converted to 1, denoting that encr_sat_data is NOT the
   encrypted acis_data anymore, rather the converted from SAB for DXF.
*/
EXPORT int
dwg_convert_SAB_to_SAT1 (Dwg_Entity_3DSOLID *restrict _obj)
{
  Bit_Chain dest = { 0 };
  Bit_Chain src = { 0 };
  unsigned int i = 0, num_blocks = 2;
  BITCODE_RC c;
  size_t magic;
  // char *end, *dest, *enddest;
  int64_t size;
  BITCODE_RL version, num_records, num_entities, has_history;
  // char *product_string, *acis_version, *date;
  BITCODE_RD num_mm_units, resabs, resnor;
  // Note that r2013+ has ASM data instead.
  // const char enddata[] = "\016\003End\016\002of\016\004ACIS\r\004data";
  // const char enddata1[] = "\016\003End\016\002of\016\003ASM\r\004data";
  int l = 0;
  int skip_hist = 0;
  char act_record[80] = { 0 };
  int error;
  // We need dwg->header.version for the target ACIS version.
  const Dwg_Object *obj = dwg_obj_generic_to_object (_obj, &error);
  const Dwg_Data *dwg = obj ? obj->parent : NULL;
  Dwg_Version_Type dwg_version = dwg ? dwg->header.version : R_2000;
  // Hack: For DXF dont write n the AcDs vs format. No history, no ASM, early
  // versions.
#  ifndef CAN_ACIS_IN_DS_DATA
  if (dwg_version >= R_2013)
    dwg_version = R_2004;
#  endif

  if (_obj->num_blocks)
    num_blocks = _obj->num_blocks;
  if (!_obj->block_size)
    _obj->block_size = (BITCODE_BL *)calloc (num_blocks, sizeof (BITCODE_BL));
  if (!_obj->encr_sat_data)
    _obj->encr_sat_data = (char **)calloc (num_blocks, sizeof (char *));

  _obj->_dxf_sab_converted = 1;
  if (!_obj->sab_size)
    _obj->sab_size = _obj->block_size[0];
  // end = &p[_obj->sab_size];

  magic = dwg_sab_magic_len (_obj->acis_data, _obj->sab_size, NULL);
  if (!magic)
    {
      LOG_ERROR ("acis_data is not a SAB 2 'ACIS BinaryFile'");
      _obj->num_blocks = 0;
      _obj->encr_sat_data[0] = NULL;
      return 1;
    }
  // dest = &_obj->encr_sat_data[0][0];
  // enddest = &dest[size];
  bit_chain_alloc (&dest);
  src.chain = &_obj->acis_data[magic];
  src.size = _obj->sab_size - magic;

// header only
#  define SAB_RD(key)                                                         \
    c = bit_read_RC (&src); /* 6 */                                           \
    LOG_HANDLE (#key " [%d] ", c);                                            \
    key = bit_read_RD (&src);                                                 \
    dest.byte += sprintf ((char *)&dest.chain[dest.byte], "%.17g ", key);     \
    LOG_TRACE ("%.17g ", key)
// record variant
#  define SAB_RD1()                                                           \
    {                                                                         \
      double f = bit_read_RD (&src);                                          \
      int s;                                                                  \
      if (dest.byte + 32 >= dest.size)                                        \
        bit_chain_alloc (&dest);                                              \
      if (l + 26 > 255)                                                       \
        {                                                                     \
          bit_write_TF (&dest, (BITCODE_TF) "\n", 1);                         \
          LOG_TRACE ("Split overlong SAT line\n");                            \
          l = 0;                                                              \
        }                                                                     \
      s = sprintf ((char *)&dest.chain[dest.byte], "%.17g ", f);                 \
      dest.byte += s;                                                         \
      l += s;                                                                 \
      LOG_TRACE ("%.17g ", f);                                                   \
    }
// key is ignored here. header only
#  define SAB_T(key)                                                          \
    {                                                                         \
      unsigned len;                                                           \
      int s;                                                                  \
      c = bit_read_RC (&src);                                                 \
      LOG_HANDLE (#key " [%d] ", c);                                          \
      len = bit_read_RC (&src);                                               \
      if (src.byte + len > src.size)                                          \
        {                                                                     \
          LOG_ERROR ("Invalid SAB " #key " len=%u", len);                     \
          bit_chain_free (&dest);                                             \
          _obj->num_blocks = 0;                                               \
          _obj->encr_sat_data[0] = NULL;                                      \
          return 1;                                                           \
        }                                                                     \
      s = sprintf ((char *)&dest.chain[dest.byte], "%u ", len & 0xFF);        \
      dest.byte += s;                                                         \
      l += s;                                                                 \
      LOG_TRACE ("%u %.*s ", len, (int)len, &src.chain[src.byte]);            \
      bit_write_TF (&dest, &src.chain[src.byte], len);                        \
      bit_write_TF (&dest, (BITCODE_TF) " ", 1);                              \
      l += len + 1;                                                           \
      src.byte += len;                                                        \
    }
#  define SAB_TF(x)                                                           \
    if (l + sizeof (x) > 255)                                                 \
      {                                                                       \
        bit_write_TF (&dest, (BITCODE_TF) "\n", 1);                           \
        LOG_TRACE ("Split overlong SAT line\n");                              \
        l = 0;                                                                \
      }                                                                       \
    bit_write_TF (&dest, (BITCODE_TF)x, sizeof (x) - 1);                      \
    bit_write_TF (&dest, (BITCODE_TF) " ", 1);                                \
    l += sizeof (x);                                                          \
    LOG_TRACE ("%s ", x)
#  define SAB_TV(x)                                                           \
    if (l + strlen (x) > 255)                                                 \
      {                                                                       \
        bit_write_TF (&dest, (BITCODE_TF) "\n", 1);                           \
        LOG_TRACE ("Split overlong SAT line\n");                              \
        l = 0;                                                                \
      }                                                                       \
    bit_write_TF (&dest, (BITCODE_TF)x, strlen (x));                          \
    bit_write_TF (&dest, (BITCODE_TF) " ", 1);                                \
    l += ((strlen (x) + 1) & 0xFFFFFFFF);                                     \
    LOG_TRACE ("%s ", x)

  // create the two vectors encr_sat_data[] and block_size[] on the fly from
  // the SAB http://paulbourke.net/dataformats/sat/sat.pdf
  /* ACIS BinaryFile [64 81 6x0[ [2 7x0]
     "\a\020Autodesk AutoCAD\a\024ASM 223.0.1.1930 OSX\a\030Mon Jun 18 11:09:32
     2018\006" 6x0 16 63 "\006\215\355\265\240\367ư>"
     "\006\273\275\327\331\337|\333= "\r\tasmheader"
     \f\377\377\377\377\004\377\377\377\377\a\f223.0.1.1930\021 \r\004body
     \f\377\377\377\377\004\377\377\377\377\f\377\377\377\377\f\002"
   */
  version = bit_read_RL (&src);
  num_records = bit_read_RL (&src);  // if 0 until end marker. total
  num_entities = bit_read_RL (&src); // named top in the ACIS docs
  has_history = bit_read_RL (&src);  // named as flags in the ACIS docs
  LOG_TRACE ("%d %d %d %d \n", version, num_records, num_entities,
             has_history);
#  ifndef CAN_ACIS_HISTORY
  if (dwg_version < R_2010)
    has_history = 0; // FIXME: need to delete all
                     // persubent-acadSolidHistory-attrib lines then.
#  endif
  if (dwg_version >= R_2013)
    version = 21800;
  else if (dwg_version >= R_2010)
    version = 21500;
  else if (dwg_version >= R_2007)
    version = 21200;
  else if (dwg_version >= R_2004)
    version = 20800;
  else if (dwg_version >= R_2000)
    version = 400;
  else if (dwg_version < R_2000)
    version = 106;
  dest.byte += sprintf ((char *)dest.chain, "%d %d %d %d ", version,
                        num_records, num_entities, has_history);
  LOG_TRACE ("=> %d %d %d %d \n", version, num_records, num_entities,
             has_history);
  i = new_encr_sat_data_line (_obj, &dest, i);

  SAB_T (product_string)
  SAB_T (acis_version)
  SAB_T (date)
  i = new_encr_sat_data_line (_obj, &dest, i);
  LOG_TRACE ("\n");

  SAB_RD (num_mm_units);
  SAB_RD (resabs);
  SAB_RD (resnor);
  i = new_encr_sat_data_line (_obj, &dest, i);
  LOG_TRACE ("\n");

  c = bit_read_RC (&src); // type tag
  while (src.byte < src.size)
    {
      LOG_HANDLE ("[%d] ", c);
      switch (c)
        {
        // check size, realloc encr_sat_data[i], set dest
        case 17: //  # end of record
          if (dest.byte + 2 >= dest.size)
            bit_chain_alloc (&dest);
          if (skip_hist && !has_history)
            {
              // delete any persubent-acadSolidHistory-attrib line
              char *s = strrchr ((char *)dest.chain, '#');
              int diff = s ? (char *)&dest.chain[dest.byte] - s : 0;
              if (diff > 0 && dest.chain[dest.byte - diff + 1] == '\n')
                {
                  dest.byte -= (diff - 2);
                }
              LOG_TRACE ("# --deleted--\n");
            }
          else
            {
              int s = sprintf ((char *)&dest.chain[dest.byte], "#\n");
              dest.byte += s;
              l += s;
              LOG_TRACE ("#\n");
            }
          // i = new_encr_sat_data_line (_obj, &dest, i);
          l = 0;
          skip_hist = 0;
          break;
        case 13: // ident
          _obj->encr_sat_data[i] = (char *)dest.chain;
          // fallthru
        case 7:  // char len
        case 14: // subident
          {
            int len = bit_read_RC (&src);
            if (len == 0 || src.byte + len > src.size)
              {
                LOG_ERROR ("Invalid SAB len=%d [RC]", len);
                bit_chain_free (&dest);
                _obj->num_blocks = 0;
                _obj->encr_sat_data[0] = NULL;
                return 1;
              }
            if (dest.byte + len + 4 >= dest.size)
              bit_chain_alloc (&dest);
            if (c == 7 && i < 3)
              {
                int s = sprintf ((char *)&dest.chain[dest.byte], "%d ", len);
                dest.byte += s;
                l += s;
                LOG_TRACE ("%d ", len);
              }
            LOG_TRACE ("%.*s%s", len, &src.chain[src.byte],
                       c == 14 ? "-" : " ");
#  ifndef CAN_ACIS_IN_DS_DATA
            // fixup End-of-ASM-data => End-of-ACIS-data if >= r2013
            // downconvert ASM (AcDs) to ACIS for DXF
            if (len == 3 && c == 14
                && !memcmp (&src.chain[src.byte], "ASM", 3))
              {
                LOG_TRACE ("=>ACIS-");
                skip_hist = 1;
                bit_write_TF (&dest, (BITCODE_TF) "ACIS", 4);
              }
            else
#  endif
              bit_write_TF (&dest, &src.chain[src.byte], len);
#  ifndef CAN_ACIS_HISTORY
            if (c == 14 && len == strlen ("acadSolidHistory")
                && !memcmp (&src.chain[src.byte], "acadSolidHistory", len))
              {
                skip_hist = 1; // skip the whole line
              }
#  endif
            if (c == 13 && len < 80)
              {
                memcpy (act_record, &src.chain[src.byte], len);
                // to find identifier-specific true/false strings
                act_record[len] = '\0';
              }
            // TODO Begin-of-ACIS-History-Data => new line
            // TODO End-of-ACIS-History-Section => new line
            // if (has_history && c == 13 && len = 4 && memBEGINc
            // (&src.chain[src.byte], "Data"))
            //  i = new_encr_sat_data_line (_obj, &dest, i);
            src.byte += len;
            if (c == 14)
              bit_write_TF (&dest, (BITCODE_TF) "-", 1);
            else
              bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l++;
            break;
          }
        case 8: // short len
          {
            BITCODE_RS len = bit_read_RS (&src);
            if (src.byte + len > src.size)
              {
                LOG_ERROR ("Invalid SAB");
                bit_chain_free (&dest);
                _obj->num_blocks = 0;
                _obj->encr_sat_data[0] = NULL;
                return 1;
              }
            if (dest.byte + len + 1 >= dest.size)
              bit_chain_alloc (&dest);
            LOG_TRACE ("%.*s%s", (int)len, &src.chain[src.byte], " ");
            bit_write_TF (&dest, &src.chain[src.byte], len);
            src.byte += len;
            bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l += len + 1;
            break;
          }
        case 9: // long len
          {
            BITCODE_RL len = bit_read_RL (&src);
            if (src.byte + len > src.size)
              {
                LOG_ERROR ("Invalid SAB");
                bit_chain_free (&dest);
                _obj->num_blocks = 0;
                _obj->encr_sat_data[0] = NULL;
                return 1;
              }
            if (dest.byte + len + 2 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + len > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            LOG_TRACE ("%.*s%s", (int)len, &src.chain[src.byte], " ");
            bit_write_TF (&dest, &src.chain[src.byte], len);
            src.byte += len;
            bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l += len + 1;
            break;
          }
        case 10: // 0 byte TRUE
          {
            const char *s = SAT_boolean (act_record, 1);
            SAB_TV (s);
          }
          break;
        case 11: // 0 byte FALSE
          {
            const char *s = SAT_boolean (act_record, 0);
            SAB_TV (s);
          }
          break;
        case 15: // 0 byte subtype start
          SAB_TF ("{");
          break;
        case 16: // 1 byte subtype end
          SAB_TF ("}");
          LOG_HANDLE ("[%c] ", src.chain[src.byte]);
          // src.byte++;
          break;
        case 2: // char constant
          {
            int s;
            int8_t ll = (int8_t)bit_read_RC (&src);
            if (l + 3 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            // "-128 " and the NUL
            if (dest.byte + 8 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "%" PRId8 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%" PRId8 " ", ll);
          }
          break;
        case 3: // short constant
          {
            int s;
            int16_t ll = (int16_t)bit_read_RS (&src);
            if (dest.byte + 8 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "%" PRId16 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%" PRId16 " ", ll);
          }
          break;
        case 4:  // long constant
        case 21: // enum value. See GH jmplonka/InventorLoader:Acis.py
          {
            int s;
            BITCODE_RLd ll = (BITCODE_RLd)bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "$%" PRId32 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("$%" PRId32 " ", ll);
          }
          break;
        case 5: // float constant
          {
            int s;
            float f = bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + 16 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            s = sprintf ((char *)&dest.chain[dest.byte], "%g ", (double)f);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%g ", (double)f);
          }
          break;
        case 12: // 4 byte pointer index
          {
            int s;
            BITCODE_RLd ll = (BITCODE_RLd)bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + 6 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            s = sprintf ((char *)&dest.chain[dest.byte], "$%" PRId32 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("$%" PRId32 " ", ll);
          }
          break;
        case 19: // 3x double-float position
        case 20: // 3x double-float vector
          SAB_RD1 ();
          SAB_RD1 ();
          // fallthru
        case 6: // 8 byte double-float, e.g. in the 2nd header line
          SAB_RD1 ();
          break;
        // case 22:  // U-V-Vector
        //   break;
        case 23: // int64
          {
            int s;
            int64_t i64 = (int64_t)bit_read_RLL (&src);
            if (dest.byte + 21 >= dest.size)
              bit_chain_alloc (&dest);
          again_23:
            if (l + 20 > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            s = snprintf ((char *)&dest.chain[dest.byte],
                          dest.size - dest.byte, "$%" PRId64 " ", i64);
            if (dest.size - dest.byte == (long unsigned)s)
              {
                LOG_WARN ("Buffer overflow in dwg_convert_SAB_to_SAT1");
                bit_chain_alloc (&dest);
                goto again_23;
              }
            dest.byte += s;
            l += s;
            LOG_TRACE ("$%" PRId64 " ", i64);
          }
          break;
        default:
          LOG_ERROR ("Unknown SAB tag %d", c);
        }
      c = bit_read_RC (&src);
    }

  // if (c != 17) // last line didn't end with #, but End-of-ACIS-data or
  // End-of-ASM-data
  //   i = new_encr_sat_data_line (_obj, &dest, i);
  num_blocks = _obj->num_blocks = 1;
  // Nope, keep it. Teigha always adds it, ASM not.
  // if (strEQc((char*)&dest.chain[dest.byte-17], "End-of-ACIS-data "))
  //  dest.byte -= 17;
  bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
  size = (int64_t)dest.byte; // total size
  {
    size_t off = 0;
    while (size > 4096)
      { // chunks of 4096
        if (i >= num_blocks)
          {
            _obj->block_size = (BITCODE_BL *)realloc (
                _obj->block_size, (i + 2) * sizeof (BITCODE_BL));
            _obj->encr_sat_data = (char **)realloc (
                _obj->encr_sat_data, (i + 1) * sizeof (char **));
            num_blocks = i + 1;
          }
        _obj->encr_sat_data[i] = (char *)calloc (4096, 1);
        memcpy (_obj->encr_sat_data[i], &dest.chain[off], 4096);
        _obj->block_size[i] = 4096;
        LOG_TRACE ("block_size[%d] = 4096\n", i);
        i++;
        size -= 4096;
        off += 4096;
      }
    // and the smaller rest
    if (i >= num_blocks)
      {
        _obj->block_size = (BITCODE_BL *)realloc (
            _obj->block_size, (i + 2) * sizeof (BITCODE_BL));
        _obj->encr_sat_data = (char **)realloc (_obj->encr_sat_data,
                                                (i + 1) * sizeof (char **));
        num_blocks = i + 1;
      }
    _obj->encr_sat_data[i] = (char *)calloc (size + 1, 1); // shrink it
    memcpy (_obj->encr_sat_data[i], &dest.chain[off], size);
    _obj->block_size[i] = (BITCODE_BL)(size & 0xFFFFFFFF);
    LOG_TRACE ("block_size[%d] = %" PRId64 "\n", i, size);
  }
  bit_chain_free (&dest);
  LOG_TRACE ("\n");
  _obj->acis_empty = 0;
  _obj->version = 1; // conversion complete

  if (i + 2 >= num_blocks)
    _obj->block_size = (BITCODE_BL *)realloc (_obj->block_size,
                                              (i + 2) * sizeof (BITCODE_BL));
  // the final "smaller rest" block was written at index i without
  // incrementing i, so the count is i + 1 (block_size[num_blocks] == 0
  // terminator). Without the +1 the last block is dropped; for a small
  // single-block SAT that drops all data (num_blocks == 0) and produces an
  // empty, invalid ACIS body (ODA "General modeling failure").
  _obj->num_blocks = i + 1;
  _obj->block_size[i + 1] = 0;
  // free_3dsolid iterates i <= num_blocks (inclusive) and dereferences
  // encr_sat_data[num_blocks], so give it a matching NULL-terminated slot
  // (block_size[] above already has its 0 terminator at the same index).
  _obj->encr_sat_data
      = (char **)realloc (_obj->encr_sat_data, (i + 2) * sizeof (char *));
  if (_obj->encr_sat_data)
    _obj->encr_sat_data[i + 1] = NULL;
  return 0;
}

#endif /* DISABLE_DXF */
