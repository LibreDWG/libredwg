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

/* Read the SAT text with acis_model_read, keeping the pointers, numbers and
   the first words of the payload of each record. */
int
acis_parse (const char *sat, Acis_Rec **recsp, int *nump, int *versionp)
{
  Acis_Model m;
  Acis_Rec *recs;
  unsigned i;

  if (acis_model_read (&m, (const unsigned char *)sat, strlen (sat)))
    return 1;
  if (m.is_sab)
    {
      acis_model_free (&m);
      return 1;
    }
  recs = (Acis_Rec *)calloc (m.num_recs ? m.num_recs : 1, sizeof (Acis_Rec));
  if (!recs)
    {
      acis_model_free (&m);
      return 1;
    }
  for (i = 0; i < m.num_recs; i++)
    {
      const Acis_Record *mr = &m.recs[i];
      Acis_Rec *r = &recs[i];
      unsigned k;
      if (!mr->type) // a gap in the numbering
        continue;
      snprintf (r->name, sizeof (r->name), "%s", mr->type);
      for (k = mr->tok + mr->payload; k < mr->tok + mr->num_toks; k++)
        {
          const Acis_Token *t = &m.toks[k];
          const char *w;
          size_t l;
          switch (t->type)
            {
            case ACIS_TOK_REF:
              if (r->np < 12)
                r->p[r->np] = (int)t->i;
              r->np++;
              break;
            case ACIS_TOK_INT:
            case ACIS_TOK_DOUBLE:
              if (r->nn < 16)
                r->n[r->nn] = t->v[0];
              r->nn++;
              break;
            case ACIS_TOK_STR:
            case ACIS_TOK_OPEN:
            case ACIS_TOK_CLOSE:
              if (t->type == ACIS_TOK_STR && t->i) // a @len string
                break;
              w = t->type == ACIS_TOK_STR    ? t->str
                  : t->type == ACIS_TOK_OPEN ? "{"
                                             : "}";
              l = t->type == ACIS_TOK_STR ? t->len : 1;
              if (r->nw < 8)
                memcpy (r->w[r->nw], w,
                        l < sizeof (r->w[0]) ? l : sizeof (r->w[0]) - 1);
              r->nw++;
              break;
            default: // SAB only
              break;
            }
        }
    }
  *versionp = m.version;
  *nump = (int)m.num_recs;
  *recsp = recs;
  acis_model_free (&m);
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

// logical values are class-specific, and must be strings. act_record is the
// first identifier of the record name, as plane in plane-surface, or the last
// one in a subtype. argc is the index of the value after it.
static const char *
SAT_boolean (const char *act_record, const unsigned argc, bool value)
{
  // the senses. The other logicals of curves and surfaces are ranges
  if (!argc
      && (strEQc (act_record, "sphere") || strEQc (act_record, "plane")
          || strEQc (act_record, "stripc") || strEQc (act_record, "torus")))
    return !value ? "forward_v" : "reverse_v";
  else if ((!argc
            && (strEQc (act_record, "spline") || strEQc (act_record, "edge")
                || strEQc (act_record, "tedge")
                || strEQc (act_record, "coedge")
                || strEQc (act_record, "tcoedge")
                || strEQc (act_record, "meshsurf")
                || strEQc (act_record, "pcurve")
                || strEQc (act_record, "intcurve")))
           || (argc == 2 && strEQc (act_record, "cone")))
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
        return !value ? "forward" : "reversed";
      else if (argc == 1)
        return !value ? "single" : "double";
      else
        return !value ? "out" : "in";
    }
  else if (strEQc (act_record, "varblendsplsur"))
    {
      if (!argc)
        return !value ? "concave" : "convex";
      else
        return !value ? "rb_snapshot" : "rb_envelope";
    }
  else if (strEQc (act_record, "attrib_var_blend"))
    {
      if (!argc)
        return value ? "uncalibrated" : "calibrated";
      else if (argc == 1)
        return !value ? "one_radius" : "two_radii";
      else
        return !value ? "forward" : "reversed";
    }
  else if (strEQc (act_record, "bdy_geom"))
    {
      if (!argc)
        return value ? "non_cross" : "cross";
      else
        return !value ? "non_smooth" : "smooth";
    }
  else // a finite or infinite range
    return value ? "F" : "I";
}

// the name of an enum value, or NULL if only the number is known.
static const char *
SAT_enum (const char *act_record, const unsigned argc, const BITCODE_RL value)
{
  static const char *const closures[] = { "open", "closed", "periodic" };
  if (strEQc (act_record, "nubs"))
    {
      if (argc < 2 && value < 3)
        return closures[value];
      if ((argc == 2 || argc == 3) && !value) // the singularities
        return "none";
    }
  else if (strEQc (act_record, "exactsur") && !argc && !value)
    return "full";
  return NULL;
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
  // the names of the record and its nested subtypes, and their logicals
  char act_record[8][80] = { { 0 } };
  unsigned argc[8] = { 0 };
  unsigned depth = 0;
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
// the length of a string in a record, since ACIS 7.0 as @len
#  define SAB_STRLEN(len)                                                     \
    {                                                                         \
      int s = sprintf ((char *)&dest.chain[dest.byte],                        \
                       version >= 700 ? "@%u " : "%u ", (unsigned)len);       \
      dest.byte += s;                                                         \
      l += s;                                                                 \
      LOG_TRACE ("@%u ", (unsigned)len);                                      \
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
  if (dwg_version < R_2007)
    has_history = 0;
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
          // The pointers are record indices, so all records must be kept
          dest.byte += sprintf ((char *)&dest.chain[dest.byte], "#\n");
          LOG_TRACE ("#\n");
          // i = new_encr_sat_data_line (_obj, &dest, i);
          l = 0;
          depth = 0;
          act_record[0][0] = '\0';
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
            if (dest.byte + len + 8 >= dest.size)
              bit_chain_alloc (&dest);
            if (c == 7)
              SAB_STRLEN (len);
            LOG_TRACE ("%.*s%s", len, &src.chain[src.byte],
                       c == 14 ? "-" : " ");
#  ifndef CAN_ACIS_IN_DS_DATA
            // fixup End-of-ASM-data => End-of-ACIS-data if >= r2013
            // downconvert ASM (AcDs) to ACIS for DXF
            if (len == 3 && c == 14
                && !memcmp (&src.chain[src.byte], "ASM", 3))
              {
                LOG_TRACE ("=>ACIS-");
                bit_write_TF (&dest, (BITCODE_TF) "ACIS", 4);
              }
            else
#  endif
              bit_write_TF (&dest, &src.chain[src.byte], len);
            if (c != 7 && len < 80 && (depth || !act_record[0][0]))
              {
                // to find identifier-specific true/false strings
                memcpy (act_record[depth], &src.chain[src.byte], len);
                act_record[depth][len] = '\0';
                argc[depth] = 0;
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
            if (dest.byte + len + 8 >= dest.size)
              bit_chain_alloc (&dest);
            SAB_STRLEN (len);
            LOG_TRACE ("%.*s%s", (int)len, &src.chain[src.byte], " ");
            bit_write_TF (&dest, &src.chain[src.byte], len);
            src.byte += len;
            bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l += len + 1;
            break;
          }
        case 9:  // long len
        case 18: // literal, as the matrix of a transform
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
            if (dest.byte + len + 14 >= dest.size)
              bit_chain_alloc (&dest);
            if (l + len > 255)
              {
                bit_write_TF (&dest, (BITCODE_TF) "\n", 1);
                LOG_TRACE ("Split overlong SAT line\n");
                l = 0;
              }
            if (c == 9)
              SAB_STRLEN (len);
            LOG_TRACE ("%.*s%s", (int)len, &src.chain[src.byte], " ");
            bit_write_TF (&dest, &src.chain[src.byte], len);
            src.byte += len;
            bit_write_TF (&dest, (BITCODE_TF) " ", 1);
            l += len + 1;
            break;
          }
        case 10: // 0 byte TRUE
          {
            const char *s = SAT_boolean (act_record[depth], argc[depth]++, 1);
            SAB_TV (s);
          }
          break;
        case 11: // 0 byte FALSE
          {
            const char *s = SAT_boolean (act_record[depth], argc[depth]++, 0);
            SAB_TV (s);
          }
          break;
        case 15: // 0 byte subtype start
          SAB_TF ("{");
          if (depth < 7)
            depth++;
          act_record[depth][0] = '\0';
          argc[depth] = 0;
          break;
        case 16: // 1 byte subtype end
          SAB_TF ("}");
          if (depth)
            depth--;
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
        case 21: // enum value. See GH jmplonka/InventorLoader:Acis.py
          {
            const char *s = SAT_enum (act_record[depth], argc[depth]++,
                                      bit_read_RL (&src));
            if (s)
              {
                SAB_TV (s);
                break;
              }
            src.byte -= 4;
          }
          // fallthru
        case 4: // long constant
          {
            int s;
            BITCODE_RLd ll = (BITCODE_RLd)bit_read_RL (&src);
            if (dest.byte + 16 >= dest.size)
              bit_chain_alloc (&dest);
            s = sprintf ((char *)&dest.chain[dest.byte], "%" PRId32 " ", ll);
            dest.byte += s;
            l += s;
            LOG_TRACE ("%" PRId32 " ", ll);
          }
          break;
        case 5: // float constant
          {
            int s;
            float f;
            const BITCODE_RL rl = bit_read_RL (&src);
            memcpy (&f, &rl, sizeof (f));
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
          // fallthru
        case 22: // 2x double-float U-V-vector
          SAB_RD1 ();
          // fallthru
        case 6: // 8 byte double-float, e.g. in the 2nd header line
          SAB_RD1 ();
          break;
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
                          dest.size - dest.byte, "%" PRId64 " ", i64);
            if (dest.size - dest.byte == (long unsigned)s)
              {
                LOG_WARN ("Buffer overflow in dwg_convert_SAB_to_SAT1");
                bit_chain_alloc (&dest);
                goto again_23;
              }
            dest.byte += s;
            l += s;
            LOG_TRACE ("%" PRId64 " ", i64);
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

#ifndef M_PI
#  define M_PI 3.14159265358979323846
#endif
#define TWO_PI (2.0 * M_PI)

/*--------------------------------------------------------------------------*/
/* Model reader */

static int
acis_add_token (Acis_Model *restrict m, unsigned *restrict alloc,
                const Acis_Token *restrict t)
{
  if (m->num_toks >= *alloc)
    {
      unsigned n = *alloc ? *alloc * 2 : 256;
      Acis_Token *toks
          = (Acis_Token *)realloc (m->toks, n * sizeof (Acis_Token));
      if (!toks)
        return 1;
      m->toks = toks;
      *alloc = n;
    }
  m->toks[m->num_toks++] = *t;
  return 0;
}

static int
acis_add_record (Acis_Model *restrict m, unsigned *restrict alloc,
                 unsigned idx, char *type, unsigned tok, unsigned num)
{
  if (idx >= 0x1000000)
    {
      free (type);
      return 1;
    }
  if (idx >= *alloc)
    {
      unsigned n = *alloc ? *alloc : 64;
      Acis_Record *recs;
      while (n <= idx)
        n *= 2;
      recs = (Acis_Record *)realloc (m->recs, n * sizeof (Acis_Record));
      if (!recs)
        {
          free (type);
          return 1;
        }
      memset (&recs[*alloc], 0, (n - *alloc) * sizeof (Acis_Record));
      m->recs = recs;
      *alloc = n;
    }
  free (m->recs[idx].type);
  m->recs[idx].type = type;
  m->recs[idx].tok = tok;
  m->recs[idx].num_toks = num;
  m->recs[idx].payload = 0;
  if (idx >= m->num_recs)
    m->num_recs = idx + 1;
  return 0;
}

static char *
acis_lower_dup (const char *s, size_t len)
{
  char *d = (char *)malloc (len + 1);
  if (!d)
    return NULL;
  for (size_t i = 0; i < len; i++)
    d[i] = (char)tolower ((unsigned char)s[i]);
  d[len] = '\0';
  return d;
}

static int
acis_is_space (int c)
{
  return c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\f'
         || c == '\v';
}

/* Parses a SAT number word. Returns 0 if not a number, 1 int, 2 double */
static int
acis_sat_number (const char *s, size_t len, double *d, int64_t *ip)
{
  char buf[64];
  char *end;
  size_t i = 0;
  int digits = 0, isfloat = 0;
  if (!len || len >= sizeof (buf))
    return 0;
  if (s[i] == '+' || s[i] == '-')
    i++;
  for (; i < len; i++)
    {
      const char c = s[i];
      if (c >= '0' && c <= '9')
        digits++;
      else if (c == '.' || c == 'e' || c == 'E'
               || ((c == '+' || c == '-')
                   && (s[i - 1] == 'e' || s[i - 1] == 'E')))
        isfloat = 1;
      else
        return 0;
    }
  if (!digits)
    return 0;
  memcpy (buf, s, len);
  buf[len] = '\0';
  *d = strtod (buf, &end);
  if (*end)
    return 0;
  if (!isfloat)
    {
      *ip = (int64_t)strtoll (buf, &end, 10);
      return 1;
    }
  return 2;
}

/* Tokenizes one SAT record until the '#' terminator.
   Returns the position after the terminator. */
static size_t
acis_sat_record (Acis_Model *restrict m, unsigned *restrict alloc_toks,
                 const char *s, size_t pos, const size_t end, int *error)
{
  while (pos < end)
    {
      Acis_Token t;
      const char c = s[pos];
      size_t j;
      memset (&t, 0, sizeof (t));
      if (acis_is_space (c))
        {
          pos++;
          continue;
        }
      if (c == '#')
        return pos + 1;
      if (c == '{' || c == '}')
        {
          t.type = c == '{' ? ACIS_TOK_OPEN : ACIS_TOK_CLOSE;
          if (acis_add_token (m, alloc_toks, &t))
            {
              *error = 1;
              return end;
            }
          pos++;
          continue;
        }
      if (c == '@')
        {
          // @len string
          size_t len = 0;
          j = pos + 1;
          while (j < end && s[j] >= '0' && s[j] <= '9' && len < 0x1000000)
            len = len * 10 + (size_t)(s[j++] - '0');
          if (j > pos + 1 && j < end && s[j] == ' ')
            {
              j++;
              if (len > end - j)
                len = end - j;
              t.type = ACIS_TOK_STR;
              t.str = &s[j];
              t.len = (unsigned)len;
              t.i = 1;
              if (acis_add_token (m, alloc_toks, &t))
                {
                  *error = 1;
                  return end;
                }
              pos = j + len;
              continue;
            }
        }
      j = pos;
      while (j < end && !acis_is_space (s[j]) && s[j] != '{' && s[j] != '}'
             && s[j] != '#')
        j++;
      if (c == '$' && j > pos + 1)
        {
          double d;
          int64_t iv = 0;
          if (acis_sat_number (&s[pos + 1], j - pos - 1, &d, &iv) == 1)
            {
              t.type = ACIS_TOK_REF;
              t.i = iv;
            }
        }
      if (t.type != ACIS_TOK_REF)
        {
          int64_t iv = 0;
          const int num = acis_sat_number (&s[pos], j - pos, &t.v[0], &iv);
          if (num == 1)
            {
              t.type = ACIS_TOK_INT;
              t.i = iv;
            }
          else if (num == 2)
            t.type = ACIS_TOK_DOUBLE;
          else
            {
              t.type = ACIS_TOK_STR;
              t.str = &s[pos];
              t.len = (unsigned)(j - pos);
            }
        }
      if (acis_add_token (m, alloc_toks, &t))
        {
          *error = 1;
          return end;
        }
      pos = j;
    }
  return pos;
}

static size_t
acis_next_line (const char *s, size_t pos, const size_t end)
{
  while (pos < end && s[pos] != '\n')
    pos++;
  return pos < end ? pos + 1 : end;
}

static int
acis_sat_read (Acis_Model *restrict m, const char *s, const size_t size)
{
  unsigned alloc_toks = 0, alloc_recs = 0, idx = 0;
  size_t pos = 0, eol;
  int error = 0;
  char *p;
  // header line 1: version num_records num_entities has_history
  m->version = (int)strtol (s, NULL, 10);
  pos = acis_next_line (s, pos, size);
  // line 2: product, acis version, date. line 3: units resabs resnor.
  // Not in the old versions (106 of r14).
  while (pos < size && acis_is_space (s[pos]))
    pos++;
  if (pos >= size)
    return 1;
  if (s[pos] < '0' || s[pos] > '9')
    goto records;
  pos = acis_next_line (s, pos, size);
  m->units = strtod (&s[pos], &p);
  if (p > &s[pos] && p < s + size)
    m->resabs = strtod (p, &p);
  if (p < s + size)
    m->resnor = strtod (p, NULL);
  if (m->units == 0.0)
    m->units = 1.0;
  pos = acis_next_line (s, pos, size);
  // the optional checksum line of v2800+: T or F, without a record
  eol = acis_next_line (s, pos, size);
  {
    size_t k = pos;
    while (k < eol && acis_is_space (s[k]))
      k++;
    if (k < eol && (s[k] == 'T' || s[k] == 'F')
        && (k + 1 == eol || acis_is_space (s[k + 1]))
        && !memchr (&s[k], '#', eol - k))
      pos = eol;
  }
records:
  while (pos < size && !error)
    {
      const unsigned first = m->num_toks;
      unsigned rec_idx = idx;
      unsigned start;
      char *type;
      pos = acis_sat_record (m, &alloc_toks, s, pos, size, &error);
      if (error)
        break;
      if (m->num_toks == first)
        continue;
      start = first;
      // explicit record number: -N
      if (m->toks[start].type == ACIS_TOK_INT && m->toks[start].i <= 0
          && m->num_toks > start + 1
          && m->toks[start + 1].type == ACIS_TOK_STR)
        {
          rec_idx = (unsigned)(-m->toks[start].i);
          start++;
        }
      if (m->toks[start].type != ACIS_TOK_STR)
        continue;
      if (m->toks[start].len >= 11
          && (!memcmp (m->toks[start].str, "End-of-ACIS", 11)
              || !memcmp (m->toks[start].str, "End-of-ASM-", 11)))
        {
          m->num_toks = first;
          break;
        }
      type = acis_lower_dup (m->toks[start].str, m->toks[start].len);
      if (!type
          || acis_add_record (m, &alloc_recs, rec_idx, type, start + 1,
                              m->num_toks - start - 1))
        return 1;
      idx = (rec_idx + 1 > idx + 1) ? rec_idx + 1 : idx + 1;
    }
  return error;
}

enum
{
  SAB_CHAR = 0x02,
  SAB_SHORT = 0x03,
  SAB_INT = 0x04,
  SAB_FLOAT = 0x05,
  SAB_DOUBLE = 0x06,
  SAB_STR1 = 0x07,
  SAB_STR2 = 0x08,
  SAB_STR4 = 0x09,
  SAB_TRUE = 0x0A,
  SAB_FALSE = 0x0B,
  SAB_REF = 0x0C,
  SAB_IDENT = 0x0D,
  SAB_SUBIDENT = 0x0E,
  SAB_OPEN = 0x0F,
  SAB_CLOSE = 0x10,
  SAB_TERM = 0x11,
  SAB_VERBATIM = 0x12,
  SAB_POS = 0x13,
  SAB_VEC = 0x14,
  SAB_ENUM = 0x15,
  SAB_VEC2 = 0x16,
  SAB_INT64 = 0x17
};

static uint32_t
sab_rl (const unsigned char *p)
{
  return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

static double
sab_rd (const unsigned char *p)
{
  double d;
  uint64_t u = 0;
  for (int i = 7; i >= 0; i--)
    u = (u << 8) | p[i];
  memcpy (&d, &u, sizeof (d));
  return d;
}

static int
acis_sab_read (Acis_Model *restrict m, const unsigned char *s,
               const size_t size, size_t pos)
{
  unsigned alloc_toks = 0, alloc_recs = 0, idx = 0;
  char name[256];
  size_t name_len = 0;
  unsigned first = 0;
  int depth = 0;
  if (pos + 16 > size)
    return 1;
  m->version = (int)sab_rl (&s[pos]);
  pos += 16;
  // product, acis version, date strings
  for (int i = 0; i < 3 && pos < size; i++)
    {
      size_t len;
      if (s[pos] == SAB_STR1 && pos + 2 <= size)
        {
          len = s[pos + 1];
          pos += 2;
        }
      else if (s[pos] == SAB_STR2 && pos + 3 <= size)
        {
          len = (size_t)s[pos + 1] | ((size_t)s[pos + 2] << 8);
          pos += 3;
        }
      else if (s[pos] == SAB_STR4 && pos + 5 <= size)
        {
          len = sab_rl (&s[pos + 1]);
          pos += 5;
        }
      else
        break;
      if (len > size - pos)
        return 1;
      pos += len;
    }
  // units resabs resnor, tagged doubles (or raw in legacy streams)
  if (pos < size && s[pos] == SAB_DOUBLE)
    {
      double d[3] = { 1.0, 1e-6, 1e-10 };
      for (int i = 0; i < 3 && pos + 9 <= size && s[pos] == SAB_DOUBLE; i++)
        {
          d[i] = sab_rd (&s[pos + 1]);
          pos += 9;
        }
      m->units = d[0];
      m->resabs = d[1];
      m->resnor = d[2];
    }
  else if (pos + 24 <= size)
    {
      m->units = sab_rd (&s[pos]);
      m->resabs = sab_rd (&s[pos + 8]);
      m->resnor = sab_rd (&s[pos + 16]);
      pos += 24;
    }
  if (m->units == 0.0 || m->units != m->units)
    m->units = 1.0;

  first = m->num_toks;
  while (pos < size)
    {
      Acis_Token t;
      const unsigned char tag = s[pos++];
      size_t need = 0, len = 0;
      memset (&t, 0, sizeof (t));
      switch (tag)
        {
        case SAB_IDENT:
        case SAB_SUBIDENT:
          if (pos >= size)
            return 1;
          len = s[pos++];
          if (len > size - pos)
            return 1;
          if (depth == 0 && m->num_toks == first)
            {
              // a part of the record type name
              if (name_len + len + 2 >= sizeof (name))
                return 1;
              if (name_len)
                name[name_len++] = '-';
              memcpy (&name[name_len], &s[pos], len);
              name_len += len;
              name[name_len] = '\0';
              pos += len;
              if (tag == SAB_IDENT
                  && (!strncmp (name, "End-of-ACIS", 11)
                      || !strncmp (name, "End-of-ASM", 10)))
                return 0;
              continue;
            }
          t.type = ACIS_TOK_ID;
          t.str = (const char *)&s[pos];
          t.len = (unsigned)len;
          pos += len;
          break;
        case SAB_TERM:
          if (name_len)
            {
              char *type = acis_lower_dup (name, name_len);
              if (!type
                  || acis_add_record (m, &alloc_recs, idx, type, first,
                                      m->num_toks - first))
                return 1;
              idx++;
            }
          name_len = 0;
          depth = 0;
          first = m->num_toks;
          continue;
        case SAB_CHAR:
          need = 1;
          break;
        case SAB_SHORT:
          need = 2;
          break;
        case SAB_INT:
        case SAB_FLOAT:
        case SAB_REF:
        case SAB_ENUM:
          need = 4;
          break;
        case SAB_DOUBLE:
        case SAB_INT64:
          need = 8;
          break;
        case SAB_POS:
        case SAB_VEC:
          need = 24;
          break;
        case SAB_VEC2:
          need = 16;
          break;
        case SAB_STR1:
          if (pos >= size)
            return 1;
          len = s[pos++];
          break;
        case SAB_STR2:
          if (pos + 2 > size)
            return 1;
          len = (size_t)s[pos] | ((size_t)s[pos + 1] << 8);
          pos += 2;
          break;
        case SAB_STR4:
        case SAB_VERBATIM:
          if (pos + 4 > size)
            return 1;
          len = sab_rl (&s[pos]);
          pos += 4;
          break;
        case SAB_TRUE:
          t.type = ACIS_TOK_TRUE;
          break;
        case SAB_FALSE:
          t.type = ACIS_TOK_FALSE;
          break;
        case SAB_OPEN:
          depth++;
          t.type = ACIS_TOK_OPEN;
          break;
        case SAB_CLOSE:
          if (depth > 0)
            depth--;
          t.type = ACIS_TOK_CLOSE;
          break;
        default:
          LOG_TRACE ("Unknown SAB tag 0x%02x at %" PRIuSIZE "\n", tag,
                     pos - 1);
          return 1;
        }
      if (need > size - pos || len > size - pos)
        return 1;
      switch (tag)
        {
        case SAB_CHAR:
          t.type = ACIS_TOK_INT;
          t.i = s[pos];
          break;
        case SAB_SHORT:
          t.type = ACIS_TOK_INT;
          t.i = (int16_t)(s[pos] | (s[pos + 1] << 8));
          break;
        case SAB_INT:
          t.type = ACIS_TOK_INT;
          t.i = (int32_t)sab_rl (&s[pos]);
          break;
        case SAB_ENUM:
          t.type = ACIS_TOK_ENUM;
          t.i = (int32_t)sab_rl (&s[pos]);
          break;
        case SAB_REF:
          t.type = ACIS_TOK_REF;
          t.i = (int32_t)sab_rl (&s[pos]);
          break;
        case SAB_FLOAT:
          {
            float f;
            uint32_t u = sab_rl (&s[pos]);
            memcpy (&f, &u, sizeof (f));
            t.type = ACIS_TOK_DOUBLE;
            t.v[0] = (double)f;
          }
          break;
        case SAB_DOUBLE:
          t.type = ACIS_TOK_DOUBLE;
          t.v[0] = sab_rd (&s[pos]);
          break;
        case SAB_INT64:
          t.type = ACIS_TOK_INT;
          t.i = (int64_t)((uint64_t)sab_rl (&s[pos])
                          | ((uint64_t)sab_rl (&s[pos + 4]) << 32));
          break;
        case SAB_POS:
        case SAB_VEC:
          t.type = tag == SAB_POS ? ACIS_TOK_POS : ACIS_TOK_VEC;
          t.v[0] = sab_rd (&s[pos]);
          t.v[1] = sab_rd (&s[pos + 8]);
          t.v[2] = sab_rd (&s[pos + 16]);
          break;
        case SAB_VEC2:
          t.type = ACIS_TOK_VEC2;
          t.v[0] = sab_rd (&s[pos]);
          t.v[1] = sab_rd (&s[pos + 8]);
          break;
        case SAB_STR1:
        case SAB_STR2:
        case SAB_STR4:
        case SAB_VERBATIM:
          t.type = tag == SAB_VERBATIM ? ACIS_TOK_VERBATIM : ACIS_TOK_STR;
          t.str = (const char *)&s[pos];
          t.len = (unsigned)len;
          need = len;
          break;
        default:
          break;
        }
      if (t.type == ACIS_TOK_INT)
        t.v[0] = (double)t.i;
      pos += need;
      if (acis_add_token (m, &alloc_toks, &t))
        return 1;
    }
  return 0;
}

static int
tok_is (const Acis_Token *t, const char *s)
{
  const size_t len = strlen (s);
  if ((t->type != ACIS_TOK_STR && t->type != ACIS_TOK_ID) || t->len != len)
    return 0;
  for (size_t i = 0; i < len; i++)
    if (tolower ((unsigned char)t->str[i]) != s[i])
      return 0;
  return 1;
}

static int
tok_is_num (const Acis_Token *t)
{
  return t->type == ACIS_TOK_INT || t->type == ACIS_TOK_DOUBLE;
}

/* The start of the payload after the ENTITY header:
   v400: [$attrib, ...], v700+/ASM: [$attrib, -1, $hist, ...],
   v2800: [$attrib, -1, -1, $hist, ...],
   transform: [$attrib, (-1), <numbers>]. */
static void
acis_set_payload (Acis_Model *m, Acis_Record *r)
{
  const Acis_Token *t = &m->toks[r->tok];
  const unsigned n = r->num_toks;
  unsigned idx = 0, j, ints = 0;
  if (n && t[0].type == ACIS_TOK_REF)
    idx = 1;
  if (!strcmp (r->type, "transform"))
    {
      if (idx < n && t[idx].type == ACIS_TOK_INT && t[idx].i == -1)
        {
          unsigned nums = 0;
          for (j = idx + 1; j < n; j++)
            if (tok_is_num (&t[j]))
              nums++;
          if ((idx + 1 < n
               && (t[idx + 1].type == ACIS_TOK_VEC
                   || t[idx + 1].type == ACIS_TOK_POS
                   || t[idx + 1].type == ACIS_TOK_VERBATIM))
              || nums >= 12)
            idx++;
        }
      r->payload = idx;
      return;
    }
  j = idx;
  while (j < n && t[j].type == ACIS_TOK_INT && ints < 2)
    {
      j++;
      ints++;
    }
  if (ints > 0 && j < n && t[j].type == ACIS_TOK_REF)
    r->payload = j + 1;
  else
    r->payload = idx;
}

/* The table of the subtype definitions, in the order of their appearance,
   for the { ref N } references. */
static int
acis_subtypes (Acis_Model *m)
{
  unsigned alloc = 0;
  for (unsigned r = 0; r < m->num_recs; r++)
    {
      const Acis_Record *rec = &m->recs[r];
      if (!rec->type)
        continue;
      for (unsigned i = rec->tok; i < rec->tok + rec->num_toks; i++)
        {
          unsigned j, depth = 1;
          if (m->toks[i].type != ACIS_TOK_OPEN)
            continue;
          for (j = i + 1; j < rec->tok + rec->num_toks && depth; j++)
            {
              if (m->toks[j].type == ACIS_TOK_OPEN)
                depth++;
              else if (m->toks[j].type == ACIS_TOK_CLOSE)
                depth--;
            }
          // inner tokens: i+1 .. j-1 (or j if unterminated)
          if (i + 1 < j && tok_is (&m->toks[i + 1], "ref"))
            continue;
          if (m->num_subs >= alloc)
            {
              unsigned n = alloc ? alloc * 2 : 32;
              unsigned *a
                  = (unsigned *)realloc (m->sub_tok, n * sizeof (unsigned));
              unsigned *b;
              if (!a)
                return 1;
              m->sub_tok = a;
              b = (unsigned *)realloc (m->sub_num, n * sizeof (unsigned));
              if (!b)
                return 1;
              m->sub_num = b;
              alloc = n;
            }
          m->sub_tok[m->num_subs] = i + 1;
          m->sub_num[m->num_subs] = (depth == 0 ? j - 1 : j) - (i + 1);
          m->num_subs++;
          // nested blocks follow in the scan
        }
    }
  return 0;
}

int
acis_model_read (Acis_Model *restrict m, const unsigned char *data,
                 size_t size)
{
  size_t magic;
  int error;
  memset (m, 0, sizeof (*m));
  if (!data || !size)
    return 1;
  m->units = 1.0;
  m->resabs = 1e-6;
  m->resnor = 1e-10;
  magic = dwg_sab_magic_len (data, size, NULL);
  if (magic)
    {
      m->is_sab = 1;
      error = acis_sab_read (m, data, size, magic);
    }
  else
    {
      // the SAT text may have a trailing NUL
      size_t len = size;
      const char *nul = (const char *)memchr (data, '\0', size);
      if (nul)
        len = (size_t)(nul - (const char *)data);
      error = acis_sat_read (m, (const char *)data, len);
    }
  if (!error)
    {
      for (unsigned r = 0; r < m->num_recs; r++)
        if (m->recs[r].type)
          acis_set_payload (m, &m->recs[r]);
      error = acis_subtypes (m);
    }
  if (error)
    {
      acis_model_free (m);
      return 1;
    }
  return 0;
}

void
acis_model_free (Acis_Model *m)
{
  if (!m)
    return;
  for (unsigned r = 0; r < m->num_recs; r++)
    free (m->recs[r].type);
  free (m->recs);
  free (m->toks);
  free (m->sub_tok);
  free (m->sub_num);
  memset (m, 0, sizeof (*m));
}

/*--------------------------------------------------------------------------*/
/* Record accessors */

static const Acis_Record *
acis_rec (const Acis_Model *m, int64_t idx)
{
  if (idx < 0 || idx >= (int64_t)m->num_recs || !m->recs[idx].type)
    return NULL;
  return &m->recs[idx];
}

static const char *
acis_type (const Acis_Model *m, int64_t idx)
{
  const Acis_Record *r = acis_rec (m, idx);
  return r ? r->type : "";
}

static int
str_endswith (const char *s, const char *suffix)
{
  const size_t l = strlen (s), k = strlen (suffix);
  return l >= k && !strcmp (&s[l - k], suffix);
}

/* edge, coedge, vertex also as tedge, tcoedge, tvertex */
static int
acis_type_is (const char *type, const char *what)
{
  char suffix[32];
  if (!strcmp (type, what))
    return 1;
  if (!strcmp (what, "edge") || !strcmp (what, "coedge")
      || !strcmp (what, "vertex"))
    {
      snprintf (suffix, sizeof (suffix), "-%s", what);
      return str_endswith (type, suffix);
    }
  if (!strcmp (what, "curve") || !strcmp (what, "surface")
      || !strcmp (what, "pcurve"))
    {
      snprintf (suffix, sizeof (suffix), "-%s", what);
      return str_endswith (type, suffix) || !strcmp (type, what);
    }
  return 0;
}

#define PAYLOAD(m, r) (&(m)->toks[(r)->tok + (r)->payload])
#define NUM_PAYLOAD(r) ((r)->num_toks - (r)->payload)

/* The n-th reference of the payload, or -1 */
static int64_t
acis_ref (const Acis_Model *m, const Acis_Record *r, unsigned n)
{
  const Acis_Token *t = PAYLOAD (m, r);
  for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
    if (t[i].type == ACIS_TOK_REF && n-- == 0)
      return t[i].i;
  return -1;
}

/* The first payload reference to a record of that type, or -1 */
static int64_t
acis_ref_type (const Acis_Model *m, const Acis_Record *r, const char *what)
{
  const Acis_Token *t = PAYLOAD (m, r);
  for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
    if (t[i].type == ACIS_TOK_REF && t[i].i >= 0
        && acis_type_is (acis_type (m, t[i].i), what))
      return t[i].i;
  return -1;
}

/* Flattens the payload numbers and the SAB positions and vectors */
static unsigned
acis_nums (const Acis_Model *m, const Acis_Record *r, double *out,
           unsigned max)
{
  const Acis_Token *t = PAYLOAD (m, r);
  unsigned n = 0;
  for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
    {
      if (t[i].type == ACIS_TOK_POS || t[i].type == ACIS_TOK_VEC)
        {
          for (int k = 0; k < 3; k++)
            if (n < max)
              out[n++] = t[i].v[k];
        }
      else if (tok_is_num (&t[i]) && n < max)
        out[n++] = t[i].v[0];
    }
  return n;
}

/* forward (1) or reversed (0): the SAT strings, or the first SAB bool,
   which is the reversed bit. */
static int
acis_forward (const Acis_Model *m, const Acis_Record *r)
{
  const Acis_Token *t = PAYLOAD (m, r);
  for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
    {
      if (tok_is (&t[i], "forward"))
        return 1;
      if (tok_is (&t[i], "reversed"))
        return 0;
    }
  for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
    {
      if (t[i].type == ACIS_TOK_FALSE)
        return 1;
      if (t[i].type == ACIS_TOK_TRUE)
        return 0;
    }
  // SAT 106: the sense of a coedge, edge or face (in the DXF) is the first
  // int
  if (acis_type_is (r->type, "coedge") || acis_type_is (r->type, "edge")
      || !strcmp (r->type, "face"))
    for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
      if (t[i].type == ACIS_TOK_INT)
        return t[i].i == 0;
  return 1;
}

/*--------------------------------------------------------------------------*/
/* Vectors */

static void
v_set (double *r, const double *a)
{
  r[0] = a[0];
  r[1] = a[1];
  r[2] = a[2];
}
static double
v_dot (const double *a, const double *b)
{
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
static void
v_cross (const double *a, const double *b, double *r)
{
  double t[3];
  t[0] = a[1] * b[2] - a[2] * b[1];
  t[1] = a[2] * b[0] - a[0] * b[2];
  t[2] = a[0] * b[1] - a[1] * b[0];
  v_set (r, t);
}
static double
v_len (const double *a)
{
  return sqrt (v_dot (a, a));
}
static void
v_norm (double *a)
{
  const double l = v_len (a);
  if (l > 1e-300)
    {
      a[0] /= l;
      a[1] /= l;
      a[2] /= l;
    }
  else
    {
      a[0] = a[1] = 0.0;
      a[2] = 1.0;
    }
}
static double
v_dist (const double *a, const double *b)
{
  const double d[3] = { a[0] - b[0], a[1] - b[1], a[2] - b[2] };
  return v_len (d);
}
/* an orthonormal u axis for a normal */
static void
v_perp (const double *n, double *u)
{
  const double ax[3] = { 1.0, 0.0, 0.0 }, ay[3] = { 0.0, 1.0, 0.0 };
  v_cross (fabs (n[0]) < 0.9 ? ax : ay, n, u);
  v_norm (u);
}

/*--------------------------------------------------------------------------*/
/* NURBS, ported from dxf-acis nurbs.py */

/* The inner tokens of the first top-level subtype of a record, resolving
   a { ref N } */
static int
acis_top_subtype (const Acis_Model *m, const Acis_Record *r, unsigned *start,
                  unsigned *num)
{
  const unsigned end = r->tok + r->num_toks;
  for (unsigned i = r->tok; i < end; i++)
    {
      unsigned j, depth = 1;
      if (m->toks[i].type != ACIS_TOK_OPEN)
        continue;
      for (j = i + 1; j < end && depth; j++)
        {
          if (m->toks[j].type == ACIS_TOK_OPEN)
            depth++;
          else if (m->toks[j].type == ACIS_TOK_CLOSE)
            depth--;
        }
      if (i + 2 < end && tok_is (&m->toks[i + 1], "ref")
          && m->toks[i + 2].type == ACIS_TOK_INT)
        {
          const int64_t ref = m->toks[i + 2].i;
          if (ref < 0 || ref >= (int64_t)m->num_subs)
            return 1;
          *start = m->sub_tok[ref];
          *num = m->sub_num[ref];
          return 0;
        }
      *start = i + 1;
      *num = (depth == 0 ? j - 1 : j) - (i + 1);
      return 0;
    }
  return 1;
}

/* The depth-0 nubs or nurbs keyword in a subtype */
static int
acis_bs_keyword (const Acis_Model *m, unsigned start, unsigned num,
                 unsigned *pos, int *rational)
{
  int depth = 0;
  for (unsigned i = start; i < start + num; i++)
    {
      const Acis_Token *t = &m->toks[i];
      if (t->type == ACIS_TOK_OPEN)
        depth++;
      else if (t->type == ACIS_TOK_CLOSE)
        depth = depth > 0 ? depth - 1 : 0;
      else if (depth == 0 && (tok_is (t, "nubs") || tok_is (t, "nurbs")))
        {
          *pos = i;
          *rational = tok_is (t, "nurbs");
          return 0;
        }
    }
  return 1;
}

static int
acis_form (const Acis_Token *t)
{
  if (t->type == ACIS_TOK_ENUM)
    return (t->i == 1 || t->i == 2) ? (int)t->i : 0;
  if (tok_is (t, "closed"))
    return 1;
  if (tok_is (t, "periodic"))
    return 2;
  return 0;
}

/* Expands the ACIS knot multiplicities (sum = n_ctrl + deg - 1) to the full
   clamped knot vector of n_ctrl + deg + 1 knots */
static double *
acis_expand_knots (const double *distinct, const int *mults, unsigned nd,
                   int degree, unsigned n_ctrl, unsigned *num_knots)
{
  const unsigned target = n_ctrl + (unsigned)degree + 1;
  unsigned total = 0, k = 0;
  int first, last;
  double *full;
  for (unsigned i = 0; i < nd; i++)
    total += (unsigned)mults[i];
  first = mults[0];
  last = mults[nd - 1];
  if (total + 2 == target && nd >= 2)
    {
      first++;
      last++;
    }
  else if (total < target)
    {
      const unsigned diff = target - total;
      if (nd == 1)
        first += (int)diff;
      else
        {
          first += (int)(diff / 2);
          last += (int)(diff - diff / 2);
        }
    }
  full = (double *)malloc (target * sizeof (double));
  if (!full)
    return NULL;
  for (unsigned i = 0; i < nd && k < target; i++)
    {
      int mult = mults[i];
      if (i == 0)
        mult = first;
      else if (i == nd - 1)
        mult = last;
      for (int j = 0; j < mult && k < target; j++)
        full[k++] = distinct[i];
    }
  while (k < target) // inconsistent multiplicities
    {
      full[k] = full[k - 1];
      k++;
    }
  *num_knots = target;
  return full;
}

/* Reads the distinct knots with their multiplicities */
static int
acis_read_knots (const Acis_Model *m, unsigned *pos, unsigned end, unsigned nk,
                 double **distinct, int **mults)
{
  if (!nk || nk > 0x100000 || *pos + 2 * nk > end)
    return 1;
  *distinct = (double *)malloc (nk * sizeof (double));
  *mults = (int *)malloc (nk * sizeof (int));
  if (!*distinct || !*mults)
    return 1;
  for (unsigned i = 0; i < nk; i++)
    {
      const Acis_Token *k = &m->toks[*pos];
      const Acis_Token *mu = &m->toks[*pos + 1];
      if (!tok_is_num (k) || mu->type != ACIS_TOK_INT || mu->i < 0
          || mu->i > 64)
        return 1;
      (*distinct)[i] = k->v[0];
      (*mults)[i] = (int)mu->i;
      *pos += 2;
    }
  return 0;
}

/* Reads count numbers (the SAB positions flattened) */
static int
acis_read_values (const Acis_Model *m, unsigned pos, unsigned end,
                  double *vals, unsigned count)
{
  unsigned n = 0;
  while (n < count && pos < end)
    {
      const Acis_Token *t = &m->toks[pos++];
      if (t->type == ACIS_TOK_POS || t->type == ACIS_TOK_VEC)
        {
          for (int k = 0; k < 3 && n < count; k++)
            vals[n++] = t->v[k];
        }
      else if (t->type == ACIS_TOK_VEC2)
        {
          for (int k = 0; k < 2 && n < count; k++)
            vals[n++] = t->v[k];
        }
      else if (tok_is_num (t))
        vals[n++] = t->v[0];
      else
        break;
    }
  return n < count;
}

static int
acis_bspline_read (const Acis_Model *m, unsigned rec, Acis_BSpline *c, int dim)
{
  const Acis_Record *r = acis_rec (m, rec);
  unsigned start, num, pos, end, nk, n_ctrl, total = 0;
  double *distinct = NULL, *vals = NULL;
  int *mults = NULL;
  int rational, stride;
  memset (c, 0, sizeof (*c));
  if (!r || acis_top_subtype (m, r, &start, &num)
      || acis_bs_keyword (m, start, num, &pos, &rational))
    return 1;
  end = start + num;
  pos++;
  if (pos + 3 > end || m->toks[pos].type != ACIS_TOK_INT)
    return 1;
  c->degree = (int)m->toks[pos].i;
  c->form = acis_form (&m->toks[pos + 1]);
  pos += 2;
  if (c->degree < 1 || c->degree > 32 || m->toks[pos].type != ACIS_TOK_INT
      || m->toks[pos].i <= 0)
    return 1;
  nk = (unsigned)m->toks[pos].i;
  pos++;
  if (acis_read_knots (m, &pos, end, nk, &distinct, &mults))
    goto fail;
  for (unsigned i = 0; i < nk; i++)
    total += (unsigned)mults[i];
  if (total + 1 < (unsigned)c->degree + (unsigned)c->degree + 1)
    goto fail;
  n_ctrl = total + 1 - (unsigned)c->degree;
  stride = dim + (rational ? 1 : 0);
  vals = (double *)malloc (n_ctrl * (unsigned)stride * sizeof (double));
  c->poles = (double *)malloc (n_ctrl * (unsigned)(dim + 1) * sizeof (double));
  if (!vals || !c->poles
      || acis_read_values (m, pos, end, vals, n_ctrl * (unsigned)stride))
    goto fail;
  for (unsigned i = 0; i < n_ctrl; i++)
    {
      for (int k = 0; k < dim; k++)
        c->poles[i * (unsigned)(dim + 1) + (unsigned)k]
            = vals[i * (unsigned)stride + (unsigned)k];
      c->poles[i * (unsigned)(dim + 1) + (unsigned)dim]
          = rational ? vals[i * (unsigned)stride + (unsigned)dim] : 1.0;
    }
  c->knots = acis_expand_knots (distinct, mults, nk, c->degree, n_ctrl,
                                &c->num_knots);
  if (!c->knots)
    goto fail;
  c->rational = rational;
  c->dim = dim;
  c->num_poles = n_ctrl;
  c->num_distinct = nk;
  c->umin = distinct[0];
  c->umax = distinct[nk - 1];
  free (vals);
  free (distinct);
  free (mults);
  return 0;
fail:
  free (vals);
  free (distinct);
  free (mults);
  acis_bspline_free (c);
  return 1;
}

int
acis_bspline_curve (const Acis_Model *m, unsigned rec, Acis_BSpline *c)
{
  return acis_bspline_read (m, rec, c, 3);
}

int
acis_bspline_pcurve (const Acis_Model *m, unsigned rec, Acis_BSpline *c)
{
  return acis_bspline_read (m, rec, c, 2);
}

int
acis_bspline_surface (const Acis_Model *m, unsigned rec, Acis_BSSurface *s)
{
  const Acis_Record *r = acis_rec (m, rec);
  unsigned start, num, pos, end, nuk, nvk, ut = 0, vt = 0, nu, nv, need;
  double *ud = NULL, *vd = NULL, *vals = NULL;
  int *um = NULL, *vm = NULL;
  int rational, stride;
  memset (s, 0, sizeof (*s));
  if (!r || acis_top_subtype (m, r, &start, &num)
      || acis_bs_keyword (m, start, num, &pos, &rational))
    return 1;
  end = start + num;
  pos++;
  if (pos + 8 > end || m->toks[pos].type != ACIS_TOK_INT
      || m->toks[pos + 1].type != ACIS_TOK_INT)
    return 1;
  s->udegree = (int)m->toks[pos].i;
  s->vdegree = (int)m->toks[pos + 1].i;
  pos += 2;
  // rational surfaces have the rational-axis flag (both, u, v) first
  if (rational)
    pos++;
  if (pos + 6 > end)
    return 1;
  s->uform = acis_form (&m->toks[pos]);
  s->vform = acis_form (&m->toks[pos + 1]);
  pos += 4; // and the u and v singularities
  if (m->toks[pos].type != ACIS_TOK_INT
      || m->toks[pos + 1].type != ACIS_TOK_INT || m->toks[pos].i <= 0
      || m->toks[pos + 1].i <= 0 || s->udegree < 1 || s->vdegree < 1
      || s->udegree > 32 || s->vdegree > 32)
    return 1;
  nuk = (unsigned)m->toks[pos].i;
  nvk = (unsigned)m->toks[pos + 1].i;
  pos += 2;
  if (acis_read_knots (m, &pos, end, nuk, &ud, &um)
      || acis_read_knots (m, &pos, end, nvk, &vd, &vm))
    goto fail;
  for (unsigned i = 0; i < nuk; i++)
    ut += (unsigned)um[i];
  for (unsigned i = 0; i < nvk; i++)
    vt += (unsigned)vm[i];
  if (ut + 1 < 2 * (unsigned)s->udegree + 1
      || vt + 1 < 2 * (unsigned)s->vdegree + 1)
    goto fail;
  nu = ut + 1 - (unsigned)s->udegree;
  nv = vt + 1 - (unsigned)s->vdegree;
  if ((size_t)nu * nv > 0x1000000)
    goto fail;
  stride = rational ? 4 : 3;
  need = nu * nv * (unsigned)stride;
  vals = (double *)malloc (need * sizeof (double));
  s->poles = (double *)malloc (nu * nv * 4 * sizeof (double));
  if (!vals || !s->poles || acis_read_values (m, pos, end, vals, need))
    goto fail;
  // u varies fastest
  for (unsigned i = 0; i < nu * nv; i++)
    {
      for (int k = 0; k < 3; k++)
        s->poles[i * 4 + (unsigned)k]
            = vals[i * (unsigned)stride + (unsigned)k];
      s->poles[i * 4 + 3] = rational ? vals[i * (unsigned)stride + 3] : 1.0;
    }
  s->uknots = acis_expand_knots (ud, um, nuk, s->udegree, nu, &s->num_uknots);
  s->vknots = acis_expand_knots (vd, vm, nvk, s->vdegree, nv, &s->num_vknots);
  if (!s->uknots || !s->vknots)
    goto fail;
  s->rational = rational;
  s->nu = nu;
  s->nv = nv;
  s->num_udistinct = nuk;
  s->num_vdistinct = nvk;
  s->umin = ud[0];
  s->umax = ud[nuk - 1];
  s->vmin = vd[0];
  s->vmax = vd[nvk - 1];
  free (vals);
  free (ud);
  free (vd);
  free (um);
  free (vm);
  return 0;
fail:
  free (vals);
  free (ud);
  free (vd);
  free (um);
  free (vm);
  acis_bssurface_free (s);
  return 1;
}

void
acis_bspline_free (Acis_BSpline *c)
{
  free (c->poles);
  free (c->knots);
  memset (c, 0, sizeof (*c));
}

void
acis_bssurface_free (Acis_BSSurface *s)
{
  free (s->poles);
  free (s->uknots);
  free (s->vknots);
  memset (s, 0, sizeof (*s));
}

/* The knot span index i with knots[i] <= u < knots[i+1] */
unsigned
acis_find_span (const unsigned n_ctrl, const int degree, const double u,
                const double *knots)
{
  const unsigned p = (unsigned)degree;
  const double u_max = knots[n_ctrl];
  unsigned lo, hi, mid;
  if (u >= u_max)
    {
      // step back to the last non-empty span
      unsigned span = n_ctrl - 1;
      while (span > p && knots[span] >= u_max)
        span--;
      return span;
    }
  if (u <= knots[p])
    {
      unsigned span = p;
      while (span < n_ctrl - 1 && knots[span + 1] <= knots[p])
        span++;
      return span;
    }
  lo = p;
  hi = n_ctrl;
  mid = (lo + hi) / 2;
  while (u < knots[mid] || u >= knots[mid + 1])
    {
      if (u < knots[mid])
        hi = mid;
      else
        lo = mid;
      mid = (lo + hi) / 2;
      if (hi - lo <= 1 && (u < knots[mid] || u >= knots[mid + 1]))
        break;
    }
  return mid;
}

/* N has degree + 1 entries */
void
acis_basis_funs (const unsigned span, const double u, const int degree,
                 const double *knots, double *N)
{
  double left[33], right[33];
  N[0] = 1.0;
  for (int j = 1; j <= degree; j++)
    {
      double saved = 0.0;
      left[j] = u - knots[span + 1 - (unsigned)j];
      right[j] = knots[span + (unsigned)j] - u;
      for (int r = 0; r < j; r++)
        {
          const double denom = right[r + 1] + left[j - r];
          const double temp = fabs (denom) < 1e-15 ? 0.0 : N[r] / denom;
          N[r] = saved + right[r + 1] * temp;
          saved = left[j - r] * temp;
        }
      N[j] = saved;
    }
}

void
acis_bspline_eval (const Acis_BSpline *c, double u, double *out)
{
  double N[33], sum[4] = { 0.0, 0.0, 0.0, 0.0 };
  const unsigned st = (unsigned)c->dim + 1;
  unsigned span;
  if (u < c->umin)
    u = c->umin;
  if (u > c->umax)
    u = c->umax;
  span = acis_find_span (c->num_poles, c->degree, u, c->knots);
  acis_basis_funs (span, u, c->degree, c->knots, N);
  for (int i = 0; i <= c->degree; i++)
    {
      const unsigned idx = span - (unsigned)c->degree + (unsigned)i;
      const double *p = &c->poles[idx * st];
      const double bw = N[i] * p[c->dim];
      for (int k = 0; k < c->dim; k++)
        sum[k] += bw * p[k];
      sum[3] += bw;
    }
  for (int k = 0; k < c->dim; k++)
    out[k] = fabs (sum[3]) < 1e-15 ? c->poles[span * st + (unsigned)k]
                                   : sum[k] / sum[3];
}

void
acis_bssurface_eval (const Acis_BSSurface *s, double u, double v,
                     double out[3])
{
  double Nu[33], Nv[33], sx = 0.0, sy = 0.0, sz = 0.0, sw = 0.0;
  unsigned su, sv;
  if (u < s->umin)
    u = s->umin;
  if (u > s->umax)
    u = s->umax;
  if (v < s->vmin)
    v = s->vmin;
  if (v > s->vmax)
    v = s->vmax;
  su = acis_find_span (s->nu, s->udegree, u, s->uknots);
  sv = acis_find_span (s->nv, s->vdegree, v, s->vknots);
  acis_basis_funs (su, u, s->udegree, s->uknots, Nu);
  acis_basis_funs (sv, v, s->vdegree, s->vknots, Nv);
  for (int j = 0; j <= s->vdegree; j++)
    {
      const unsigned iv = sv - (unsigned)s->vdegree + (unsigned)j;
      for (int i = 0; i <= s->udegree; i++)
        {
          const unsigned iu = su - (unsigned)s->udegree + (unsigned)i;
          const double *p = &s->poles[(iv * s->nu + iu) * 4];
          const double bw = Nu[i] * Nv[j] * p[3];
          sx += bw * p[0];
          sy += bw * p[1];
          sz += bw * p[2];
          sw += bw;
        }
    }
  if (fabs (sw) < 1e-15)
    {
      out[0] = s->poles[0];
      out[1] = s->poles[1];
      out[2] = s->poles[2];
      return;
    }
  out[0] = sx / sw;
  out[1] = sy / sw;
  out[2] = sz / sw;
}

// kept for the face triangulation
#if 0
static void
acis_bssurface_normal (const Acis_BSSurface *s, double u, double v,
                       double n[3])
{
  const double du = fmax (1e-6, (s->umax - s->umin) * 1e-4);
  const double dv = fmax (1e-6, (s->vmax - s->vmin) * 1e-4);
  double a[3], b[3], su[3], sv[3];
  acis_bssurface_eval (s, fmin (s->umax, u + du), v, a);
  acis_bssurface_eval (s, fmax (s->umin, u - du), v, b);
  for (int k = 0; k < 3; k++)
    su[k] = a[k] - b[k];
  acis_bssurface_eval (s, u, fmin (s->vmax, v + dv), a);
  acis_bssurface_eval (s, u, fmax (s->vmin, v - dv), b);
  for (int k = 0; k < 3; k++)
    sv[k] = a[k] - b[k];
  v_cross (su, sv, n);
  if (v_len (n) < 1e-12)
    {
      // nudge away from a degenerate pole
      const double un
          = u + (u < 0.5 * (s->umin + s->umax) ? du * 5.0 : -du * 5.0);
      const double vn
          = v + (v < 0.5 * (s->vmin + s->vmax) ? dv * 5.0 : -dv * 5.0);
      acis_bssurface_eval (s, fmin (s->umax, un + du), vn, a);
      acis_bssurface_eval (s, fmax (s->umin, un - du), vn, b);
      for (int k = 0; k < 3; k++)
        su[k] = a[k] - b[k];
      acis_bssurface_eval (s, un, fmin (s->vmax, vn + dv), a);
      acis_bssurface_eval (s, un, fmax (s->vmin, vn - dv), b);
      for (int k = 0; k < 3; k++)
        sv[k] = a[k] - b[k];
      v_cross (su, sv, n);
    }
  v_norm (n);
}
#endif

/*--------------------------------------------------------------------------*/
/* Topology */

typedef struct _acis_list
{
  unsigned *a;
  unsigned n, alloc;
} Acis_List;

static int
list_add (Acis_List *l, unsigned v)
{
  if (l->n >= l->alloc)
    {
      unsigned n = l->alloc ? l->alloc * 2 : 16;
      unsigned *a = (unsigned *)realloc (l->a, n * sizeof (unsigned));
      if (!a)
        return 1;
      l->a = a;
      l->alloc = n;
    }
  l->a[l->n++] = v;
  return 0;
}

static int
list_has (const Acis_List *l, unsigned v)
{
  for (unsigned i = 0; i < l->n; i++)
    if (l->a[i] == v)
      return 1;
  return 0;
}

/* Walks a linked list by the next reference (payload ref 0) */
static void
acis_walk (const Acis_Model *m, int64_t start, const char *what,
           Acis_List *out)
{
  const unsigned first = out->n;
  int64_t cur = start;
  while (cur >= 0 && cur < (int64_t)m->num_recs
         && acis_type_is (acis_type (m, cur), what))
    {
      for (unsigned i = first; i < out->n; i++)
        if (out->a[i] == (unsigned)cur)
          return;
      if (list_add (out, (unsigned)cur))
        return;
      cur = acis_ref (m, &m->recs[cur], 0);
    }
}

/* The faces of a shell, also in its subshells */
static void
acis_shell_faces (const Acis_Model *m, unsigned shell, Acis_List *faces)
{
  Acis_List subs = { NULL, 0, 0 };
  const Acis_Record *r = &m->recs[shell];
  int64_t sub = acis_ref_type (m, r, "subshell");
  acis_walk (m, acis_ref_type (m, r, "face"), "face", faces);
  if (sub >= 0)
    list_add (&subs, (unsigned)sub);
  for (unsigned i = 0; i < subs.n && i < 4096; i++)
    {
      const Acis_Record *s = &m->recs[subs.a[i]];
      const Acis_Token *t = PAYLOAD (m, s);
      acis_walk (m, acis_ref_type (m, s, "face"), "face", faces);
      for (unsigned k = 0; k < NUM_PAYLOAD (s); k++)
        if (t[k].type == ACIS_TOK_REF && t[k].i >= 0
            && !strcmp (acis_type (m, t[k].i), "subshell")
            && !list_has (&subs, (unsigned)t[k].i))
          list_add (&subs, (unsigned)t[k].i);
    }
  free (subs.a);
}

/* The faces of a body, in the order of the AutoCAD selection markers */
static void
acis_body_faces (const Acis_Model *m, unsigned body, Acis_List *faces)
{
  Acis_List lumps = { NULL, 0, 0 };
  acis_walk (m, acis_ref_type (m, &m->recs[body], "lump"), "lump", &lumps);
  for (unsigned i = 0; i < lumps.n; i++)
    {
      Acis_List shells = { NULL, 0, 0 };
      acis_walk (m, acis_ref_type (m, &m->recs[lumps.a[i]], "shell"), "shell",
                 &shells);
      for (unsigned k = 0; k < shells.n; k++)
        acis_shell_faces (m, shells.a[k], faces);
      free (shells.a);
    }
  free (lumps.a);
}

/* The coedges of a loop, in order */
static void
acis_loop_coedges (const Acis_Model *m, unsigned loop, Acis_List *coedges)
{
  acis_walk (m, acis_ref_type (m, &m->recs[loop], "coedge"), "coedge",
             coedges);
}

typedef struct _acis_xform
{
  double r[3][3]; /* rows: the images of the x, y, z axes */
  double t[3];
  double scale;
  int reflect;
} Acis_Body_Xform;

static void
acis_xform_ident (Acis_Body_Xform *x)
{
  memset (x, 0, sizeof (*x));
  x->r[0][0] = x->r[1][1] = x->r[2][2] = 1.0;
  x->scale = 1.0;
}

static void
acis_xform_set (Acis_Body_Xform *x, const double *nums, unsigned n)
{
  double c[3];
  if (n < 12)
    return;
  for (int i = 0; i < 3; i++)
    for (int k = 0; k < 3; k++)
      x->r[i][k] = nums[i * 3 + k];
  for (int k = 0; k < 3; k++)
    x->t[k] = nums[9 + k];
  x->scale = (n >= 13 && nums[12] != 0.0) ? nums[12] : 1.0;
  v_cross (x->r[1], x->r[2], c);
  x->reflect = v_dot (x->r[0], c) * x->scale < 0.0;
}

static void
acis_body_xform (const Acis_Model *m, unsigned body, Acis_Body_Xform *x)
{
  int64_t tr = acis_ref_type (m, &m->recs[body], "transform");
  const Acis_Record *r;
  double nums[16];
  unsigned n;
  acis_xform_ident (x);
  r = acis_rec (m, tr);
  if (!r)
    return;
  // SAB verbatim ASCII transform
  for (unsigned i = 0; i < NUM_PAYLOAD (r); i++)
    {
      const Acis_Token *t = &PAYLOAD (m, r)[i];
      if (t->type == ACIS_TOK_VERBATIM)
        {
          const char *s = t->str, *e = t->str + t->len;
          n = 0;
          while (s < e && n < 13)
            {
              const char *w;
              double d;
              int64_t iv;
              while (s < e && acis_is_space (*s))
                s++;
              w = s;
              while (s < e && !acis_is_space (*s))
                s++;
              if (s > w && acis_sat_number (w, (size_t)(s - w), &d, &iv))
                nums[n++] = d;
            }
          acis_xform_set (x, nums, n);
          return;
        }
    }
  n = acis_nums (m, r, nums, 13);
  acis_xform_set (x, nums, n);
}

static void
acis_xform_apply (const Acis_Body_Xform *x, const double *p, double *out)
{
  double o[3];
  for (int k = 0; k < 3; k++)
    o[k] = (x->r[0][k] * p[0] + x->r[1][k] * p[1] + x->r[2][k] * p[2])
               * x->scale
           + x->t[k];
  v_set (out, o);
}

/*--------------------------------------------------------------------------*/
/* Edges */

static int
acis_vertex_point (const Acis_Model *m, int64_t vertex, double p[3])
{
  const Acis_Record *v = acis_rec (m, vertex);
  const Acis_Record *pt;
  double nums[3];
  if (!v)
    return 1;
  pt = acis_rec (m, acis_ref_type (m, v, "point"));
  if (!pt || acis_nums (m, pt, nums, 3) < 3)
    return 1;
  v_set (p, nums);
  return 0;
}

typedef struct _acis_edge_info
{
  int64_t v0, v1, curve;
  int has_t0, has_t1, forward;
  double t0, t1;
  double p0[3], p1[3];
} Acis_Edge_Info;

static int
acis_edge_info (const Acis_Model *m, unsigned edge, Acis_Edge_Info *e)
{
  const Acis_Record *r = acis_rec (m, edge);
  const Acis_Token *t;
  unsigned n, nv = 0;
  memset (e, 0, sizeof (*e));
  e->v0 = e->v1 = e->curve = -1;
  if (!r)
    return 1;
  t = PAYLOAD (m, r);
  n = NUM_PAYLOAD (r);
  for (unsigned i = 0; i < n && nv < 2; i++)
    if (t[i].type == ACIS_TOK_REF && t[i].i >= 0
        && acis_type_is (acis_type (m, t[i].i), "vertex"))
      {
        const int has = i + 1 < n && tok_is_num (&t[i + 1]);
        if (nv++ == 0)
          {
            e->v0 = t[i].i;
            e->has_t0 = has;
            e->t0 = has ? t[i + 1].v[0] : 0.0;
          }
        else
          {
            e->v1 = t[i].i;
            e->has_t1 = has;
            e->t1 = has ? t[i + 1].v[0] : 0.0;
          }
      }
  if (nv == 0)
    return 1;
  if (nv == 1)
    e->v1 = e->v0;
  for (unsigned i = 0; i < n; i++)
    if (t[i].type == ACIS_TOK_REF && t[i].i >= 0
        && str_endswith (acis_type (m, t[i].i), "-curve"))
      {
        e->curve = t[i].i;
        break;
      }
  e->forward = acis_forward (m, r);
  if (acis_vertex_point (m, e->v0, e->p0)
      || acis_vertex_point (m, e->v1, e->p1))
    return 1;
  return 0;
}

typedef struct _acis_ellipse
{
  double c[3], n[3], major[3], minor[3], ratio;
} Acis_Ellipse;

static int
acis_ellipse (const Acis_Model *m, int64_t curve, Acis_Ellipse *el)
{
  const Acis_Record *r = acis_rec (m, curve);
  double nums[10];
  if (!r || acis_nums (m, r, nums, 10) < 10)
    return 1;
  v_set (el->c, nums);
  v_set (el->n, &nums[3]);
  v_norm (el->n);
  v_set (el->major, &nums[6]);
  el->ratio = nums[9];
  v_cross (el->n, el->major, el->minor);
  for (int k = 0; k < 3; k++)
    el->minor[k] *= el->ratio;
  return 0;
}

static void
acis_ellipse_eval (const Acis_Ellipse *el, double a, double *p)
{
  const double c = cos (a), s = sin (a);
  for (int k = 0; k < 3; k++)
    p[k] = el->c[k] + el->major[k] * c + el->minor[k] * s;
}

static double
acis_ellipse_param (const Acis_Ellipse *el, const double *p)
{
  const double rel[3] = { p[0] - el->c[0], p[1] - el->c[1], p[2] - el->c[2] };
  const double ml = v_dot (el->major, el->major);
  const double nl = v_dot (el->minor, el->minor);
  if (ml < 1e-300 || nl < 1e-300)
    return 0.0;
  return atan2 (v_dot (rel, el->minor) / nl, v_dot (rel, el->major) / ml);
}

static int
pts_alloc (BITCODE_3BD **pts, unsigned n)
{
  *pts = (BITCODE_3BD *)calloc (n ? n : 1, sizeof (BITCODE_3BD));
  return *pts == NULL;
}

static void
pt_set (BITCODE_3BD *d, const double *p)
{
  d->x = p[0];
  d->y = p[1];
  d->z = p[2];
}

static double
pt_dist (const BITCODE_3BD *a, const double *b)
{
  const double d[3] = { a->x - b[0], a->y - b[1], a->z - b[2] };
  return v_len (d);
}

static void
pts_reverse (BITCODE_3BD *pts, unsigned n)
{
  for (unsigned i = 0; i < n / 2; i++)
    {
      BITCODE_3BD t = pts[i];
      pts[i] = pts[n - 1 - i];
      pts[n - 1 - i] = t;
    }
}

int
acis_edge_points (const Acis_Model *m, unsigned edge, unsigned segments,
                  BITCODE_3BD **pts, unsigned *num_pts)
{
  Acis_Edge_Info e;
  const char *ctype;
  *pts = NULL;
  *num_pts = 0;
  if (!segments)
    segments = 32;
  if (acis_edge_info (m, edge, &e))
    return 1;
  ctype = e.curve >= 0 ? acis_type (m, e.curve) : "";
  // a degenerate apex edge without curve
  if (e.curve < 0)
    {
      unsigned n = e.v0 == e.v1 ? 1 : 2;
      if (pts_alloc (pts, n))
        return 1;
      pt_set (&(*pts)[0], e.p0);
      if (n == 2)
        pt_set (&(*pts)[1], e.p1);
      *num_pts = n;
      return 0;
    }
  if (!strcmp (ctype, "ellipse-curve"))
    {
      Acis_Ellipse el;
      double a0 = 0.0, a1 = 0.0, p[3];
      unsigned n;
      int is_full, have = 0;
      if (acis_ellipse (m, e.curve, &el))
        goto chord;
      // the curve parameters of the start and end vertex. The edge
      // parameters are negated for a reversed edge.
      if (e.has_t0 && e.has_t1 && fabs (e.t1 - e.t0) > 1e-12)
        {
          a0 = e.forward ? e.t0 : -e.t0;
          a1 = e.forward ? e.t1 : -e.t1;
          acis_ellipse_eval (&el, a0, p);
          have = v_dist (p, e.p0) <= 1e-6 * (1.0 + v_len (el.major));
        }
      if (!have)
        {
          // from the vertex points, along the curve direction
          a0 = acis_ellipse_param (&el, e.p0);
          a1 = acis_ellipse_param (&el, e.p1);
          if (e.forward)
            {
              if (e.v0 == e.v1)
                a1 = a0 + TWO_PI;
              else if (a1 <= a0 + 1e-12)
                a1 += TWO_PI;
            }
          else
            {
              if (e.v0 == e.v1)
                a1 = a0 - TWO_PI;
              else if (a1 >= a0 - 1e-12)
                a1 -= TWO_PI;
            }
        }
      is_full = e.v0 == e.v1 && fabs (fabs (a1 - a0) - TWO_PI) < 1e-3;
      // an invalid range may be longer than the full ellipse
      n = is_full
              ? segments
              : (unsigned)fmax (
                    4.0,
                    round (segments * fmin (1.0, fabs (a1 - a0) / TWO_PI)));
      if (pts_alloc (pts, n + 1))
        return 1;
      for (unsigned i = 0; i <= n; i++)
        {
          acis_ellipse_eval (&el, a0 + (a1 - a0) * i / n, p);
          pt_set (&(*pts)[i], p);
        }
      // exact vertices
      pt_set (&(*pts)[0], e.p0);
      pt_set (&(*pts)[n], is_full ? e.p0 : e.p1);
      *num_pts = n + 1;
      return 0;
    }
  if (!strcmp (ctype, "intcurve-curve"))
    {
      Acis_BSpline c;
      double t0, t1, p[3];
      unsigned n;
      if (acis_bspline_curve (m, (unsigned)e.curve, &c))
        goto chord;
      if (c.degree <= 1 && c.num_poles <= 2 && e.v0 != e.v1)
        {
          acis_bspline_free (&c);
          goto chord;
        }
      if (e.has_t0 && e.has_t1 && fabs (e.t1 - e.t0) > 1e-12)
        {
          t0 = e.forward ? e.t0 : -e.t0;
          t1 = e.forward ? e.t1 : -e.t1;
        }
      else
        {
          t0 = c.umin;
          t1 = c.umax;
        }
      if (c.degree <= 1 && e.v0 != e.v1)
        {
          // piecewise linear: at the knots inside the range
          const double lo = fmin (t0, t1), hi = fmax (t0, t1);
          unsigned k = 1;
          if (pts_alloc (pts, c.num_knots + 2))
            {
              acis_bspline_free (&c);
              return 1;
            }
          pt_set (&(*pts)[0], e.p0);
          for (unsigned i = 0; i < c.num_knots; i++)
            {
              const double kn
                  = t0 < t1 ? c.knots[i] : c.knots[c.num_knots - 1 - i];
              if (kn > lo + 1e-7 && kn < hi - 1e-7)
                {
                  acis_bspline_eval (&c, kn, p);
                  if (pt_dist (&(*pts)[k - 1], p) > 1e-12)
                    pt_set (&(*pts)[k++], p);
                }
            }
          pt_set (&(*pts)[k++], e.p1);
          *num_pts = k;
        }
      else
        {
          // an invalid range is longer than the curve
          const double frac
              = fmin (1.0, fabs (t1 - t0) / fmax (1e-9, c.umax - c.umin));
          const unsigned base = (unsigned)fmax (
              8.0, fmin ((double)segments, c.num_distinct * 4.0));
          n = (unsigned)fmax (6.0, round (base * fmax (0.35, frac)));
          if (pts_alloc (pts, n + 1))
            {
              acis_bspline_free (&c);
              return 1;
            }
          for (unsigned i = 0; i <= n; i++)
            {
              acis_bspline_eval (&c, t0 + (t1 - t0) * i / n, p);
              pt_set (&(*pts)[i], p);
            }
          // orient from the start vertex
          if (pt_dist (&(*pts)[0], e.p0) > pt_dist (&(*pts)[n], e.p0) + 1e-9)
            pts_reverse (*pts, n + 1);
          pt_set (&(*pts)[0], e.p0);
          pt_set (&(*pts)[n], e.v0 == e.v1 ? e.p0 : e.p1);
          *num_pts = n + 1;
        }
      acis_bspline_free (&c);
      return 0;
    }
  if (strcmp (ctype, "straight-curve"))
    LOG_TRACE ("ACIS: unsupported curve %s of edge %u, as chord\n", ctype,
               edge);
chord:
  if (pts_alloc (pts, 2))
    return 1;
  pt_set (&(*pts)[0], e.p0);
  pt_set (&(*pts)[1], e.p1);
  *num_pts = e.v0 == e.v1 ? 1 : 2;
  return 0;
}

static unsigned
acis_bodies (const Acis_Model *m, Acis_List *bodies)
{
  for (unsigned r = 0; r < m->num_recs; r++)
    if (m->recs[r].type && !strcmp (m->recs[r].type, "body"))
      list_add (bodies, r);
  return bodies->n;
}

int
acis_tessellate_edges (const Acis_Model *m, unsigned segments,
                       Acis_Polyline **lines, unsigned *num_lines)
{
  Acis_List bodies = { NULL, 0, 0 }, seen = { NULL, 0, 0 };
  unsigned alloc = 0;
  int error = 0;
  *lines = NULL;
  *num_lines = 0;
  acis_bodies (m, &bodies);
  for (unsigned b = 0; b < bodies.n && !error; b++)
    {
      Acis_List faces = { NULL, 0, 0 };
      Acis_Body_Xform x;
      acis_body_xform (m, bodies.a[b], &x);
      acis_body_faces (m, bodies.a[b], &faces);
      for (unsigned f = 0; f < faces.n && !error; f++)
        {
          Acis_List loops = { NULL, 0, 0 };
          acis_walk (m, acis_ref_type (m, &m->recs[faces.a[f]], "loop"),
                     "loop", &loops);
          for (unsigned l = 0; l < loops.n && !error; l++)
            {
              Acis_List co = { NULL, 0, 0 };
              acis_loop_coedges (m, loops.a[l], &co);
              for (unsigned c = 0; c < co.n && !error; c++)
                {
                  const int64_t e
                      = acis_ref_type (m, &m->recs[co.a[c]], "edge");
                  Acis_Polyline *pl;
                  if (e < 0 || list_has (&seen, (unsigned)e))
                    continue;
                  list_add (&seen, (unsigned)e);
                  if (*num_lines >= alloc)
                    {
                      unsigned n = alloc ? alloc * 2 : 16;
                      Acis_Polyline *a = (Acis_Polyline *)realloc (
                          *lines, n * sizeof (Acis_Polyline));
                      if (!a)
                        {
                          error = 1;
                          break;
                        }
                      *lines = a;
                      alloc = n;
                    }
                  pl = &(*lines)[*num_lines];
                  pl->edge = (unsigned)e;
                  if (acis_edge_points (m, (unsigned)e, segments, &pl->points,
                                        &pl->num_points))
                    continue;
                  for (unsigned i = 0; i < pl->num_points; i++)
                    {
                      double p[3] = { pl->points[i].x, pl->points[i].y,
                                      pl->points[i].z };
                      acis_xform_apply (&x, p, p);
                      pt_set (&pl->points[i], p);
                    }
                  (*num_lines)++;
                }
              free (co.a);
            }
          free (loops.a);
        }
      free (faces.a);
    }
  free (bodies.a);
  free (seen.a);
  return error;
}

void
acis_polylines_free (Acis_Polyline *lines, unsigned num_lines)
{
  for (unsigned i = 0; i < num_lines; i++)
    free (lines[i].points);
  free (lines);
}

/*--------------------------------------------------------------------------*/
/* Analytic surfaces, with the (u,v) parameterization of the isolines:
   u is the angle around the axis (periodic), v the height along the axis
   (cone), the latitude (sphere) or the angle around the tube (torus).
   (Su x Sv) is the outward normal. */

enum
{
  SURF_NONE,
  SURF_PLANE,
  SURF_CONE,
  SURF_SPHERE,
  SURF_TORUS
};

typedef struct _acis_surf
{
  int type;
  double root[3], axis[3], ux[3], vx[3];
  double r, ratio, tana; /* cone, sphere radius */
  double R;              /* torus major radius, r the minor */
  double lim;            /* spindle torus: the v range [-lim, lim] */
  int uper, vper;
  int outward; /* the sign of the surface normal against Su x Sv */
} Acis_Surf;

static int
acis_surf (const Acis_Model *m, int64_t rec, Acis_Surf *s)
{
  const Acis_Record *r = acis_rec (m, rec);
  double n[16];
  unsigned nn;
  memset (s, 0, sizeof (*s));
  if (!r)
    return 1;
  nn = acis_nums (m, r, n, 16);
  if (!strcmp (r->type, "plane-surface") && nn >= 6)
    {
      s->type = SURF_PLANE;
      v_set (s->root, n);
      v_set (s->axis, &n[3]);
      v_norm (s->axis);
      if (nn >= 9 && v_len (&n[6]) > 1e-12)
        {
          v_set (s->ux, &n[6]);
          v_norm (s->ux);
        }
      else
        v_perp (s->axis, s->ux);
      v_cross (s->axis, s->ux, s->vx);
      v_norm (s->vx);
      s->outward = 1;
      return 0;
    }
  if (!strcmp (r->type, "cone-surface") && nn >= 12)
    {
      s->type = SURF_CONE;
      v_set (s->root, n);
      v_set (s->axis, &n[3]);
      v_norm (s->axis);
      v_set (s->ux, &n[6]);
      s->r = v_len (s->ux);
      v_norm (s->ux);
      v_cross (s->axis, s->ux, s->vx);
      v_norm (s->vx);
      s->ratio = n[9] != 0.0 ? n[9] : 1.0;
      s->tana = fabs (n[11]) > 1e-12 ? n[10] / n[11] : 0.0;
      s->uper = 1;
      s->outward = n[11] >= 0.0 ? 1 : -1;
      return s->r <= 0.0;
    }
  if (!strcmp (r->type, "sphere-surface") && nn >= 4)
    {
      s->type = SURF_SPHERE;
      v_set (s->root, n);
      s->r = fabs (n[3]);
      if (nn >= 10)
        {
          v_set (s->ux, &n[4]);
          v_set (s->axis, &n[7]);
          v_norm (s->ux);
          v_norm (s->axis);
        }
      else
        {
          s->ux[0] = 1.0;
          s->axis[2] = 1.0;
        }
      v_cross (s->axis, s->ux, s->vx);
      v_norm (s->vx);
      s->uper = 1;
      s->outward = n[3] >= 0.0 ? 1 : -1;
      return s->r <= 0.0;
    }
  if (!strcmp (r->type, "torus-surface") && nn >= 8)
    {
      s->type = SURF_TORUS;
      v_set (s->root, n);
      v_set (s->axis, &n[3]);
      v_norm (s->axis);
      s->R = n[6];
      s->r = fabs (n[7]);
      if (nn >= 11 && v_len (&n[8]) > 1e-12)
        {
          v_set (s->ux, &n[8]);
          v_norm (s->ux);
        }
      else
        v_perp (s->axis, s->ux);
      v_cross (s->axis, s->ux, s->vx);
      v_norm (s->vx);
      s->uper = 1;
      if (s->r > fabs (s->R))
        s->lim = M_PI - acos (fabs (s->R) / s->r); // spindle (lemon) torus
      else
        s->vper = 1;
      s->outward = n[7] >= 0.0 ? 1 : -1;
      return s->r <= 0.0;
    }
  return 1;
}

static void
surf_par (const Acis_Surf *s, const double *p, double *u, double *v)
{
  const double rel[3]
      = { p[0] - s->root[0], p[1] - s->root[1], p[2] - s->root[2] };
  const double x = v_dot (rel, s->ux), y = v_dot (rel, s->vx),
               z = v_dot (rel, s->axis);
  switch (s->type)
    {
    case SURF_PLANE:
      *u = x;
      *v = y;
      break;
    case SURF_CONE:
      *u = atan2 (y / s->ratio, x);
      *v = z;
      break;
    case SURF_SPHERE:
      {
        const double l = v_len (rel);
        double sv = l > 0.0 ? z / l : 0.0;
        *u = atan2 (y, x);
        *v = asin (sv > 1.0 ? 1.0 : sv < -1.0 ? -1.0 : sv);
      }
      break;
    case SURF_TORUS:
      *u = atan2 (y, x);
      *v = atan2 (z, hypot (x, y) - s->R);
      break;
    default:
      *u = *v = 0.0;
    }
}

static void
surf_eval (const Acis_Surf *s, double u, double v, double *p)
{
  double a, b, c;
  switch (s->type)
    {
    case SURF_PLANE:
      a = u;
      b = v;
      c = 0.0;
      break;
    case SURF_CONE:
      {
        const double k = s->r + v * s->tana;
        a = k * cos (u);
        b = k * s->ratio * sin (u);
        c = v;
      }
      break;
    case SURF_SPHERE:
      a = s->r * cos (v) * cos (u);
      b = s->r * cos (v) * sin (u);
      c = s->r * sin (v);
      break;
    case SURF_TORUS:
      a = (s->R + s->r * cos (v)) * cos (u);
      b = (s->R + s->r * cos (v)) * sin (u);
      c = s->r * sin (v);
      break;
    default:
      a = b = c = 0.0;
    }
  for (int k = 0; k < 3; k++)
    p[k] = s->root[k] + s->ux[k] * a + s->vx[k] * b + s->axis[k] * c;
}

/* The parameter u is undefined at a sphere pole, a cone apex and the
   spindle torus apex */
static int
surf_singular (const Acis_Surf *s, const double *p, double v)
{
  switch (s->type)
    {
    case SURF_SPHERE:
      return fabs (fabs (v) - M_PI / 2) < 1e-7;
    case SURF_CONE:
      return fabs (s->r + v * s->tana) < 1e-9 * (1.0 + s->r);
    case SURF_TORUS:
      return s->lim > 0.0 && fabs (fabs (v) - s->lim) < 1e-7;
    default:
      (void)p;
      return 0;
    }
}

/*--------------------------------------------------------------------------*/
/* The face boundary in the (u,v) parameter space */

typedef struct _uv_pt
{
  double u, v;
  int sing;
} Uv_Pt;

typedef struct _uv_loop
{
  Uv_Pt *p;
  unsigned n;
} Uv_Loop;

typedef struct _uv_seg
{
  double u0, v0, u1, v1;
} Uv_Seg;

typedef struct _acis_face_uv
{
  Uv_Loop *loops;
  unsigned num_loops;
  Uv_Seg *segs;
  unsigned num_segs;
  int seam; /* an edge used twice */
  int uper, vper;
  double bmin[3], bmax[3]; /* the model box of the boundary */
  int has_box;
} Acis_Face_Uv;

static double
wrap_pi (double a)
{
  a = fmod (a + M_PI, TWO_PI);
  if (a < 0.0)
    a += TWO_PI;
  return a - M_PI;
}

static void
face_uv_free (Acis_Face_Uv *f)
{
  for (unsigned i = 0; i < f->num_loops; i++)
    free (f->loops[i].p);
  free (f->loops);
  free (f->segs);
  memset (f, 0, sizeof (*f));
}

/* The model points of a loop, along the coedges */
static int
acis_loop_points (const Acis_Model *m, unsigned loop, unsigned segments,
                  Acis_List *edges, double **out, unsigned *num)
{
  Acis_List co = { NULL, 0, 0 };
  unsigned alloc = 0, n = 0;
  double *pts = NULL;
  acis_loop_coedges (m, loop, &co);
  for (unsigned c = 0; c < co.n; c++)
    {
      const Acis_Record *cr = &m->recs[co.a[c]];
      const int64_t e = acis_ref_type (m, cr, "edge");
      const int fwd = acis_forward (m, cr);
      BITCODE_3BD *ep;
      unsigned en;
      if (e < 0 || acis_edge_points (m, (unsigned)e, segments, &ep, &en))
        continue;
      list_add (edges, (unsigned)e);
      if (n + en > alloc)
        {
          unsigned a = alloc ? alloc * 2 : 64;
          double *np;
          while (a < n + en)
            a *= 2;
          np = (double *)realloc (pts, a * 3 * sizeof (double));
          if (!np)
            {
              free (ep);
              break;
            }
          pts = np;
          alloc = a;
        }
      for (unsigned i = 0; i < en; i++)
        {
          const BITCODE_3BD *q = &ep[fwd ? i : en - 1 - i];
          const double d[3] = { q->x, q->y, q->z };
          // skip the joint
          if (n && v_dist (&pts[(n - 1) * 3], d) < 1e-9)
            continue;
          v_set (&pts[n * 3], d);
          n++;
        }
      free (ep);
    }
  if (n > 1 && v_dist (&pts[0], &pts[(n - 1) * 3]) < 1e-9)
    n--;
  free (co.a);
  *out = pts;
  *num = n;
  return 0;
}

/* The (u,v) parameters come from the SAT, so they may be huge or NaN,
   and the conversion of such a double to int is undefined. Clamps d to
   [-lim, lim], and NaN to 0. */
static int
acis_dbl2int (double d, int lim)
{
  if (!(d == d))
    return 0;
  return d < -lim ? -lim : d > lim ? lim : (int)d;
}
// no face winds or spans more periods
#define ACIS_MAX_PERIODS 1024

static int
winding (const Uv_Loop *l, int v)
{
  double tot = 0.0;
  if (l->n < 2)
    return 0;
  for (unsigned i = 0; i + 1 < l->n; i++)
    tot += v ? l->p[i + 1].v - l->p[i].v : l->p[i + 1].u - l->p[i].u;
  tot += wrap_pi (v ? l->p[0].v - l->p[l->n - 1].v
                    : l->p[0].u - l->p[l->n - 1].u);
  return acis_dbl2int (round (tot / TWO_PI), ACIS_MAX_PERIODS);
}

/* segments: of a full circle edge */
static int
acis_face_uv (const Acis_Model *m, unsigned face, const Acis_Surf *s,
              unsigned segments, Acis_Face_Uv *f)
{
  Acis_List loops = { NULL, 0, 0 }, edges = { NULL, 0, 0 };
  double ref_mean = 0.0;
  int have_ref = 0;
  unsigned nseg = 0;
  memset (f, 0, sizeof (*f));
  f->uper = s->uper;
  f->vper = s->vper;
  acis_walk (m, acis_ref_type (m, &m->recs[face], "loop"), "loop", &loops);
  f->loops = (Uv_Loop *)calloc (loops.n ? loops.n : 1, sizeof (Uv_Loop));
  if (!f->loops)
    {
      free (loops.a);
      return 1;
    }
  for (unsigned l = 0; l < loops.n; l++)
    {
      double *pts;
      unsigned n;
      Uv_Loop *ul = &f->loops[f->num_loops];
      double prevu = 0.0, prevv = 0.0, mean = 0.0;
      int have_u = 0, have_v = 0;
      unsigned cnt = 0;
      if (acis_loop_points (m, loops.a[l], segments, &edges, &pts, &n) || !n)
        {
          free (pts);
          continue;
        }
      ul->p = (Uv_Pt *)calloc (n, sizeof (Uv_Pt));
      if (!ul->p)
        {
          free (pts);
          continue;
        }
      ul->n = n;
      f->num_loops++;
      for (unsigned i = 0; i < n; i++)
        {
          double u, v;
          for (int k = 0; k < 3; k++)
            {
              const double c = pts[i * 3 + k];
              f->bmin[k] = f->has_box ? fmin (f->bmin[k], c) : c;
              f->bmax[k] = f->has_box ? fmax (f->bmax[k], c) : c;
            }
          f->has_box = 1;
          surf_par (s, &pts[i * 3], &u, &v);
          ul->p[i].sing = surf_singular (s, &pts[i * 3], v);
          if (s->uper && have_u && !ul->p[i].sing)
            u = prevu + wrap_pi (u - prevu);
          if (s->vper && have_v)
            v = prevv + wrap_pi (v - prevv);
          ul->p[i].u = u;
          ul->p[i].v = v;
          if (!ul->p[i].sing)
            {
              prevu = u;
              have_u = 1;
              mean += u;
              cnt++;
            }
          prevv = v;
          have_v = 1;
        }
      // the singular points take the u of their predecessor
      for (unsigned i = 0; i < n; i++)
        if (ul->p[i].sing)
          {
            ul->p[i].u = 0.0;
            for (unsigned d = 1; d < n; d++)
              {
                const unsigned j = (i + n - d) % n;
                if (!ul->p[j].sing)
                  {
                    ul->p[i].u = ul->p[j].u;
                    break;
                  }
              }
          }
      // align the loops into the same period
      if (s->uper && cnt)
        {
          mean /= cnt;
          if (!have_ref)
            {
              ref_mean = mean;
              have_ref = 1;
            }
          else
            {
              const double k = round ((ref_mean - mean) / TWO_PI);
              for (unsigned i = 0; i < n; i++)
                ul->p[i].u += k * TWO_PI;
            }
        }
      free (pts);
      nseg += n;
    }
  // a seam: an edge used twice
  for (unsigned i = 0; i < edges.n && !f->seam; i++)
    for (unsigned k = i + 1; k < edges.n; k++)
      if (edges.a[i] == edges.a[k])
        {
          f->seam = 1;
          break;
        }
  free (loops.a);
  free (edges.a);
  // the boundary segments. The closing segment of a loop is wrapped into
  // the period.
  f->segs = (Uv_Seg *)calloc (nseg ? nseg : 1, sizeof (Uv_Seg));
  if (!f->segs)
    return 1;
  for (unsigned l = 0; l < f->num_loops; l++)
    {
      const Uv_Loop *ul = &f->loops[l];
      if (ul->n < 2)
        continue;
      for (unsigned i = 0; i < ul->n; i++)
        {
          Uv_Seg *sg = &f->segs[f->num_segs++];
          const Uv_Pt *a = &ul->p[i];
          const Uv_Pt *b = &ul->p[(i + 1) % ul->n];
          sg->u0 = a->u;
          sg->v0 = a->v;
          sg->u1 = b->u;
          sg->v1 = b->v;
          if (i + 1 == ul->n)
            {
              if (s->uper)
                sg->u1 = b->u
                         + TWO_PI
                               * round ((a->u + wrap_pi (b->u - a->u) - b->u)
                                        / TWO_PI);
              if (s->vper)
                sg->v1 = b->v
                         + TWO_PI
                               * round ((a->v + wrap_pi (b->v - a->v) - b->v)
                                        / TWO_PI);
            }
        }
    }
  return 0;
}

static void
shift_range (int per, double lo, double hi, double qmin, double qmax, int *k0,
             int *k1)
{
  if (!per)
    {
      *k0 = *k1 = 0;
      return;
    }
  *k0 = acis_dbl2int (floor ((qmin - hi) / TWO_PI), ACIS_MAX_PERIODS) - 1;
  *k1 = acis_dbl2int (ceil ((qmax - lo) / TWO_PI), ACIS_MAX_PERIODS) + 1;
}

/* The signed boundary crossings along the path from R to P: first along u,
   then along v. The face is left of its boundary in (u,v) for sgn 1. */
static int
path_count (const Acis_Face_Uv *f, int sgn, const double *R, const double *P)
{
  const double pts[3][2] = { { R[0], R[1] }, { P[0], R[1] }, { P[0], P[1] } };
  int cnt = 0;
  for (int k = 0; k < 2; k++)
    {
      const double *a = pts[k], *b = pts[k + 1];
      const double pd[2] = { b[0] - a[0], b[1] - a[1] };
      if (fabs (pd[0]) < 1e-15 && fabs (pd[1]) < 1e-15)
        continue;
      for (unsigned i = 0; i < f->num_segs; i++)
        {
          const Uv_Seg *sg = &f->segs[i];
          int ku0, ku1, kv0, kv1;
          shift_range (f->uper, fmin (sg->u0, sg->u1), fmax (sg->u0, sg->u1),
                       fmin (a[0], b[0]), fmax (a[0], b[0]), &ku0, &ku1);
          shift_range (f->vper, fmin (sg->v0, sg->v1), fmax (sg->v0, sg->v1),
                       fmin (a[1], b[1]), fmax (a[1], b[1]), &kv0, &kv1);
          for (int ku = ku0; ku <= ku1; ku++)
            for (int kv = kv0; kv <= kv1; kv++)
              {
                const double q0[2]
                    = { sg->u0 + ku * TWO_PI, sg->v0 + kv * TWO_PI };
                const double t[2] = { sg->u1 - sg->u0, sg->v1 - sg->v0 };
                const double den = t[0] * pd[1] - t[1] * pd[0];
                double ts, ss;
                if (fabs (den) < 1e-300)
                  continue;
                ts = ((a[0] - q0[0]) * pd[1] - (a[1] - q0[1]) * pd[0]) / den;
                ss = ((a[0] - q0[0]) * t[1] - (a[1] - q0[1]) * t[0]) / den;
                if (ts >= 0.0 && ts < 1.0 && ss >= 0.0 && ss < 1.0)
                  cnt += (den > 0.0 ? 1 : -1) * sgn;
              }
        }
    }
  return cnt;
}

/* The coordinates along the other axis, where the line {axis == c}
   crosses the boundary */
static unsigned
line_crossings (const Acis_Face_Uv *f, int axis, double c, double **out)
{
  unsigned n = 0, alloc = 0;
  const int per = axis ? f->vper : f->uper;
  *out = NULL;
  for (unsigned i = 0; i < f->num_segs; i++)
    {
      const Uv_Seg *sg = &f->segs[i];
      const double a0 = axis ? sg->v0 : sg->u0, a1 = axis ? sg->v1 : sg->u1;
      const double b0 = axis ? sg->u0 : sg->v0, b1 = axis ? sg->u1 : sg->v1;
      int k0, k1;
      shift_range (per, fmin (a0, a1), fmax (a0, a1), c, c, &k0, &k1);
      for (int k = k0; k <= k1; k++)
        {
          const double A0 = a0 + k * TWO_PI, A1 = a1 + k * TWO_PI;
          if ((A0 <= c && c < A1) || (A1 <= c && c < A0))
            {
              const double t = (c - A0) / (A1 - A0);
              if (n >= alloc)
                {
                  unsigned na = alloc ? alloc * 2 : 16;
                  double *d = (double *)realloc (*out, na * sizeof (double));
                  if (!d)
                    return n;
                  *out = d;
                  alloc = na;
                }
              (*out)[n++] = b0 + (b1 - b0) * t;
            }
        }
    }
  return n;
}

static int
cmp_double (const void *a, const void *b)
{
  const double x = *(const double *)a, y = *(const double *)b;
  return x < y ? -1 : x > y ? 1 : 0;
}

/* A point just inside the face, next to its longest boundary segment */
static int
ref_point (const Acis_Face_Uv *f, int sgn, double eps, double R[2])
{
  double best = 0.0;
  const Uv_Seg *bs = NULL;
  for (unsigned i = 0; i < f->num_segs; i++)
    {
      const Uv_Seg *sg = &f->segs[i];
      const double d = hypot (sg->u1 - sg->u0, sg->v1 - sg->v0);
      if (d > 1e-9 && d > best)
        {
          best = d;
          bs = sg;
        }
    }
  if (!bs)
    return 1;
  R[0] = (bs->u0 + bs->u1) / 2 - (bs->v1 - bs->v0) / best * sgn * eps;
  R[1] = (bs->v0 + bs->v1) / 2 + (bs->u1 - bs->u0) / best * sgn * eps;
  return 0;
}

typedef struct _face_ctx
{
  const Acis_Face_Uv *f;
  int sgn;
  int has_ref;
  double R[2];
} Face_Ctx;

static int
face_inside (const Face_Ctx *fc, double u, double v)
{
  const double P[2] = { u, v };
  if (!fc->has_ref)
    return 1;
  return 1 + path_count (fc->f, fc->sgn, fc->R, P) >= 1;
}

/*--------------------------------------------------------------------------*/
/* The wires: the isolines of the faces, as AutoCAD writes them */

typedef struct _wire_list
{
  Dwg_3DSOLID_wire *w;
  unsigned n, alloc;
  double bmin[3], bmax[3];
  int has_box;
} Wire_List;

static void
box_add (Wire_List *wl, const double *p)
{
  if (!wl->has_box)
    {
      v_set (wl->bmin, p);
      v_set (wl->bmax, p);
      wl->has_box = 1;
      return;
    }
  for (int k = 0; k < 3; k++)
    {
      if (p[k] < wl->bmin[k])
        wl->bmin[k] = p[k];
      if (p[k] > wl->bmax[k])
        wl->bmax[k] = p[k];
    }
}

static int
wire_add (Wire_List *wl, int type, int marker, BITCODE_BL color,
          const double (*pts)[3], unsigned n, const Acis_Body_Xform *x)
{
  Dwg_3DSOLID_wire *w;
  if (wl->n >= wl->alloc)
    {
      unsigned na = wl->alloc ? wl->alloc * 2 : 16;
      Dwg_3DSOLID_wire *a = (Dwg_3DSOLID_wire *)realloc (
          wl->w, na * sizeof (Dwg_3DSOLID_wire));
      if (!a)
        return 1;
      wl->w = a;
      wl->alloc = na;
    }
  w = &wl->w[wl->n];
  memset (w, 0, sizeof (*w));
  w->points = (BITCODE_3BD *)calloc (n, sizeof (BITCODE_3BD));
  if (!w->points)
    return 1;
  w->type = (BITCODE_RC)type;
  w->selection_marker = marker;
  w->color = color;
  w->acis_index = -1;
  w->num_points = n;
  for (unsigned i = 0; i < n; i++)
    {
      double p[3];
      acis_xform_apply (x, pts[i], p);
      w->points[i].x = p[0];
      w->points[i].y = p[1];
      w->points[i].z = p[2];
    }
  wl->n++;
  return 0;
}

/* The isoline positions in [a, b]: on a face closed in a periodic
   direction n at the period / n multiples, else m within the box, with m
   scaled by the span of a periodic direction. At a sphere without
   boundary n - 1 between the poles.
   old 1, ASM 2009-2018 around the axis of a partial face: the period / n
   multiples within [a, b], if it spans one, else n at span / n steps from
   a on. old 2, along the tube of a partial torus: n / 2 at their steps. */
static unsigned
iso_params (int n, double a, double b, int closed, double period, int singular,
            int scaled, int old, double *out)
{
  unsigned m, k = 0;
  const double span = b - a;
  if (n <= 0 || span <= 1e-12)
    return 0;
  if (n > 256)
    n = 256;
  if (old == 1 && scaled && !closed && !singular)
    {
      const double step = period / n;
      if (span >= step - 1e-9)
        {
          // n steps per period
          const int lim = ACIS_MAX_PERIODS * 256;
          const int k0 = acis_dbl2int (ceil ((a - 1e-9) / step), lim),
                    k1 = acis_dbl2int (floor ((b + 1e-9) / step), lim);
          for (int i = k0; i <= k1 && k < 256; i++)
            out[k++] = i * step;
          return k;
        }
      for (int i = 1; i <= n; i++)
        out[k++] = a + span * i / n;
      return k;
    }
  if (old == 2 && scaled && !closed && !singular)
    {
      const int h = n / 2 > 0 ? n / 2 : 1;
      for (int i = 1; i <= h; i++)
        out[k++] = a + span * i / h;
      return k;
    }
  if (closed)
    {
      for (int i = 1; i <= n; i++)
        out[k++] = a + period * i / n;
      return k;
    }
  if (singular)
    {
      for (int i = 1; i < n; i++)
        out[k++] = a + span * i / n;
      return k;
    }
  m = scaled
          ? (unsigned)acis_dbl2int (fmax (1.0, round (n * span / period)), 256)
          : (unsigned)n;
  for (unsigned i = 1; i <= m; i++)
    out[k++] = a + span * i / (m + 1);
  return k;
}

typedef struct _iso_ival
{
  double a, b;
  int full;
} Iso_Ival;

/* The intervals of the line {axis == c} inside the face, along [lo, hi],
   cyclic for a periodic varying direction. */
static unsigned
iso_clip (const Face_Ctx *fc, int axis, double c, double lo, double hi,
          int cyclic, double scale, Iso_Ival *out, unsigned max)
{
  double *xs = NULL;
  unsigned nx = fc->f->num_segs ? line_crossings (fc->f, axis, c, &xs) : 0;
  unsigned n = 0;
  if (cyclic)
    {
      for (unsigned i = 0; i < nx; i++)
        {
          double d = fmod (xs[i] - lo, TWO_PI);
          if (d < 0.0)
            d += TWO_PI;
          xs[i] = lo + d;
        }
      qsort (xs, nx, sizeof (double), cmp_double);
      if (!nx)
        {
          const double mid = lo + M_PI;
          if (axis ? face_inside (fc, mid, c) : face_inside (fc, c, mid))
            {
              out[0].a = lo;
              out[0].b = lo + TWO_PI;
              out[0].full = 1;
              n = 1;
            }
          return n;
        }
      for (unsigned i = 0; i < nx && n < max; i++)
        {
          const double a = xs[i], b = i + 1 < nx ? xs[i + 1] : xs[0] + TWO_PI;
          const double mid = (a + b) / 2;
          if (b - a < 1e-9)
            continue;
          if (axis ? face_inside (fc, mid, c) : face_inside (fc, c, mid))
            {
              out[n].a = a;
              out[n].b = b;
              out[n].full = 0;
              n++;
            }
        }
      free (xs);
      return n;
    }
  qsort (xs, nx, sizeof (double), cmp_double);
  {
    double prev = lo;
    for (unsigned i = 0; i <= nx && n < max; i++)
      {
        const double b = i < nx ? xs[i] : hi;
        double mid;
        if (i < nx && (b <= lo + 1e-12 || b >= hi - 1e-12))
          continue;
        if (b - prev < 1e-9 * scale)
          {
            prev = b > prev ? b : prev;
            continue;
          }
        mid = (prev + b) / 2;
        if (axis ? face_inside (fc, mid, c) : face_inside (fc, c, mid))
          {
            if (n && fabs (out[n - 1].b - prev) < 1e-12)
              out[n - 1].b = b;
            else
              {
                out[n].a = prev;
                out[n].b = b;
                out[n].full = 0;
                n++;
              }
          }
        prev = b;
      }
  }
  free (xs);
  return n;
}

/* Emits one isoline interval: a line (type 1), a circle by 3 points (type
   2) or an arc by its start, middle and end (type 3). */
static int
iso_emit (Wire_List *wl, const Acis_Surf *s, int axis, double c,
          const Iso_Ival *iv, int straight, int marker, BITCODE_BL color,
          const Acis_Body_Xform *x)
{
  double pts[3][3];
  double t[3];
  unsigned n;
  int type;
  if (straight)
    {
      t[0] = iv->a;
      t[1] = iv->b;
      n = 2;
      type = 1;
    }
  else if (iv->full)
    {
      t[0] = M_PI;
      t[1] = 2.0 * M_PI / 3.0;
      t[2] = -2.0 * M_PI / 3.0;
      n = 3;
      type = 2;
    }
  else
    {
      t[0] = iv->a;
      t[1] = (iv->a + iv->b) / 2;
      t[2] = iv->b;
      n = 3;
      type = 3;
    }
  for (unsigned i = 0; i < n; i++)
    {
      if (axis == 0)
        surf_eval (s, c, t[i], pts[i]);
      else
        surf_eval (s, t[i], c, pts[i]);
    }
  if (wire_add (wl, type, marker, color, (const double (*)[3])pts, n, x))
    return 1;
  // the bounding box
  {
    const unsigned ns = straight ? 1 : 16;
    for (unsigned i = 0; i <= ns; i++)
      {
        const double tt = iv->a + (iv->b - iv->a) * i / ns;
        double p[3];
        if (axis == 0)
          surf_eval (s, c, tt, p);
        else
          surf_eval (s, tt, c, p);
        acis_xform_apply (x, p, p);
        box_add (wl, p);
      }
  }
  return 0;
}

/* The isolines of a face */
static int
acis_face_isolines (const Acis_Model *m, unsigned face, int marker,
                    BITCODE_BL color, int nu, int nv, int is_surface,
                    int old_asm, const Acis_Body_Xform *x, Wire_List *wl)
{
  const Acis_Record *fr = &m->recs[face];
  Acis_Surf s;
  Acis_Face_Uv f;
  Face_Ctx fc;
  double ua = 0.0, ub = 0.0, va = 0.0, vb = 0.0, scale;
  double us[256], vs[256];
  unsigned nus, nvs;
  int uclosed = 0, vclosed = 0, vsing = 0, wu = 0, wv = 0;
  int have = 0, error = 0;
  if (acis_surf (m, acis_ref_type (m, fr, "surface"), &s))
    return 0; // spline and other surfaces: no isolines
  if (s.type == SURF_PLANE && !is_surface)
    return 0;
  if (acis_face_uv (m, face, &s, 64, &f))
    {
      face_uv_free (&f);
      return 1;
    }
  for (unsigned l = 0; l < f.num_loops; l++)
    {
      const Uv_Loop *ul = &f.loops[l];
      if (s.uper && winding (ul, 0))
        wu = 1;
      if (s.vper && winding (ul, 1))
        wv = 1;
      for (unsigned i = 0; i < ul->n; i++)
        {
          const Uv_Pt *p = &ul->p[i];
          if (!have)
            {
              va = vb = p->v;
              if (!p->sing)
                ua = ub = p->u;
              have = p->sing ? 1 : 2;
              continue;
            }
          if (!p->sing)
            {
              if (have == 1)
                {
                  ua = ub = p->u;
                  have = 2;
                }
              ua = fmin (ua, p->u);
              ub = fmax (ub, p->u);
            }
          va = fmin (va, p->v);
          vb = fmax (vb, p->v);
        }
    }
  // u
  if (s.uper)
    {
      const double u0 = s.type == SURF_CONE ? 0.0 : -M_PI;
      if (!f.num_segs || wu || (ub - ua >= TWO_PI - 1e-6 && !f.seam))
        {
          uclosed = 1;
          ua = u0;
          ub = u0 + TWO_PI;
        }
    }
  // v
  if (s.type == SURF_SPHERE && !f.num_segs)
    {
      va = -M_PI / 2;
      vb = M_PI / 2;
      vsing = 1;
    }
  else if (s.type == SURF_TORUS && s.lim > 0.0 && !f.num_segs)
    {
      va = -s.lim;
      vb = s.lim;
    }
  else if (s.vper
           && (!f.num_segs || wv || (vb - va >= TWO_PI - 1e-6 && !f.seam)))
    {
      vclosed = 1;
      va = -M_PI;
      vb = M_PI;
    }
  scale = fmax (1e-9, fmax (ub - ua, vb - va));
  fc.f = &f;
  fc.sgn = (acis_forward (m, fr) ? 1 : -1) * s.outward;
  fc.has_ref = f.num_segs && !ref_point (&f, fc.sgn, 1e-7 * scale, fc.R);
  // a sphere face may reach a pole without a boundary there
  if (s.type == SURF_SPHERE && f.num_segs)
    {
      const double up = uclosed ? 0.3 : (ua + ub) / 2;
      if (face_inside (&fc, up, -M_PI / 2 + 1e-9))
        va = -M_PI / 2;
      if (face_inside (&fc, up, M_PI / 2 - 1e-9))
        vb = M_PI / 2;
    }
  {
    if (old_asm && f.has_box && s.uper && !uclosed)
      {
        // ASM 2009-2018: the angle around the axis of a partial face spans
        // the corners of its model box
        const double um = (ua + ub) / 2;
        for (int c = 0; c < 8; c++)
          {
            const double p[3] = { c & 1 ? f.bmax[0] : f.bmin[0],
                                  c & 2 ? f.bmax[1] : f.bmin[1],
                                  c & 4 ? f.bmax[2] : f.bmin[2] };
            double u, v;
            surf_par (&s, p, &u, &v);
            u = um + wrap_pi (u - um);
            ua = fmin (ua, u);
            ub = fmax (ub, u);
          }
      }
    nus = iso_params (nu, ua, ub, uclosed, s.uper ? TWO_PI : ub - ua, 0,
                      s.uper, old_asm ? 1 : 0, us);
    nvs = iso_params (nv, va, vb, vclosed, s.vper ? TWO_PI : vb - va, vsing,
                      s.vper, old_asm ? (s.type == SURF_TORUS ? 2 : 1) : 0,
                      vs);
  }
  // the circles of a cone only on surfaces, AutoCAD writes no isolines
  // along the axis of a solid. An elliptic one is a curve (type 4) in the
  // SAB: not written.
  if (s.type == SURF_CONE && (!is_surface || fabs (s.ratio - 1.0) > 1e-9))
    nvs = 0;
  for (unsigned i = 0; i < nus && !error; i++)
    {
      Iso_Ival iv[64];
      const unsigned n
          = s.vper ? iso_clip (&fc, 0, us[i], -M_PI, M_PI, 1, scale, iv, 64)
                   : iso_clip (&fc, 0, us[i], va, vb, 0, scale, iv, 64);
      for (unsigned k = 0; k < n && !error; k++)
        error = iso_emit (wl, &s, 0, us[i], &iv[k],
                          s.type == SURF_CONE || s.type == SURF_PLANE, marker,
                          color, x);
    }
  for (unsigned i = 0; i < nvs && !error; i++)
    {
      Iso_Ival iv[64];
      const unsigned n
          = s.uper ? iso_clip (&fc, 1, vs[i], -M_PI, M_PI, 1, scale, iv, 64)
                   : iso_clip (&fc, 1, vs[i], ua, ub, 0, scale, iv, 64);
      for (unsigned k = 0; k < n && !error; k++)
        error = iso_emit (wl, &s, 1, vs[i], &iv[k], s.type == SURF_PLANE,
                          marker, color, x);
    }
  // the extent of the curved faces inside their edges
  if (s.type == SURF_SPHERE || s.type == SURF_TORUS)
    {
      const double a0 = s.uper ? -M_PI : ua, a1 = s.uper ? M_PI : ub;
      const double b0 = s.vper ? -M_PI : va, b1 = s.vper ? M_PI : vb;
      for (int i = 0; i <= 16; i++)
        for (int k = 0; k <= 16; k++)
          {
            const double u = a0 + (a1 - a0) * i / 16,
                         v = b0 + (b1 - b0) * k / 16;
            double p[3];
            if (!face_inside (&fc, u, v))
              continue;
            surf_eval (&s, u, v, p);
            acis_xform_apply (x, p, p);
            box_add (wl, p);
          }
    }
  face_uv_free (&f);
  return error;
}

/* The color of a face: its color-adesk-attrib, or the entity color */
static BITCODE_BL
acis_face_color (const Acis_Model *m, unsigned face, BITCODE_BL dflt)
{
  for (unsigned r = 0; r < m->num_recs; r++)
    {
      const Acis_Record *a = &m->recs[r];
      const Acis_Token *t;
      int owned = 0;
      int64_t color = -1;
      if (!a->type || strcmp (a->type, "color-adesk-attrib"))
        continue;
      t = PAYLOAD (m, a);
      for (unsigned i = 0; i < NUM_PAYLOAD (a); i++)
        {
          if (t[i].type == ACIS_TOK_REF && t[i].i == (int64_t)face)
            owned = 1;
          else if (t[i].type == ACIS_TOK_INT)
            color = t[i].i;
        }
      if (owned && color >= 0 && color <= 257)
        return (BITCODE_BL)color;
    }
  return dflt;
}

/* All isolines of the model. nu/nv: the number of isolines in u and v.
   old_asm: spaced as ASM 2009-2018 (21000-22299) on partial faces */
static int
acis_model_isolines (const Acis_Model *m, int nu, int nv, int is_surface,
                     int old_asm, BITCODE_BL color, Wire_List *wl)
{
  Acis_List bodies = { NULL, 0, 0 };
  int marker = 0, error = 0;
  acis_bodies (m, &bodies);
  for (unsigned b = 0; b < bodies.n && !error; b++)
    {
      Acis_List faces = { NULL, 0, 0 };
      Acis_Body_Xform x;
      acis_body_xform (m, bodies.a[b], &x);
      acis_body_faces (m, bodies.a[b], &faces);
      for (unsigned f = 0; f < faces.n && !error; f++)
        error = acis_face_isolines (m, faces.a[f], --marker,
                                    acis_face_color (m, faces.a[f], color), nu,
                                    nv, is_surface, old_asm, &x, wl);
      free (faces.a);
    }
  free (bodies.a);
  // the edges for the bounding box
  if (!error)
    {
      Acis_Polyline *lines;
      unsigned nl;
      if (!acis_tessellate_edges (m, 64, &lines, &nl))
        {
          for (unsigned i = 0; i < nl; i++)
            for (unsigned k = 0; k < lines[i].num_points; k++)
              {
                const double p[3]
                    = { lines[i].points[k].x, lines[i].points[k].y,
                        lines[i].points[k].z };
                box_add (wl, p);
              }
          acis_polylines_free (lines, nl);
        }
    }
  return error;
}

static int
acis_is_surface (const Dwg_Object *obj)
{
  switch (obj->fixedtype)
    {
    case DWG_TYPE_EXTRUDEDSURFACE:
    case DWG_TYPE_LOFTEDSURFACE:
    case DWG_TYPE_NURBSURFACE:
    case DWG_TYPE_PLANESURFACE:
    case DWG_TYPE_REVOLVEDSURFACE:
    case DWG_TYPE_SURFACE:
    case DWG_TYPE_SWEPTSURFACE:
      return 1;
    default:
      return 0;
    }
}

static void
acis_free_wires (Dwg_Entity_3DSOLID *_obj)
{
  if (_obj->wires)
    for (BITCODE_BL i = 0; i < _obj->num_wires; i++)
      free (_obj->wires[i].points);
  free (_obj->wires);
  _obj->wires = NULL;
  _obj->num_wires = 0;
}

EXPORT int
dwg_acis_wireframe (Dwg_Object *restrict obj)
{
  Dwg_Entity_3DSOLID *_obj;
  Dwg_Data *dwg;
  Acis_Model m;
  Wire_List wl;
  size_t size;
  int nu, nv, is_surface, old_asm, error;
  BITCODE_BL color;
  if (!obj || obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity
      || !dwg_obj_is_3dsolid (obj) || !obj->tio.entity->tio._3DSOLID)
    return DWG_ERR_INVALIDTYPE;
  _obj = obj->tio.entity->tio._3DSOLID;
  dwg = obj->parent;
  if (_obj->acis_empty || !_obj->acis_data)
    return DWG_ERR_INVALIDDWG;
  size = (_obj->version >= 2 && _obj->sab_size)
             ? _obj->sab_size
             : strlen ((const char *)_obj->acis_data);
  if (acis_model_read (&m, _obj->acis_data, size))
    {
      LOG_WARN ("%s: cannot read the ACIS data for the wireframe", obj->name);
      return DWG_ERR_INVALIDDWG;
    }
  is_surface = acis_is_surface (obj);
  nu = nv = dwg ? dwg->header_vars.ISOLINES : 4;
  if (is_surface)
    {
      BITCODE_BS u = 0, v = 0;
      if (dwg_dynapi_entity_value (_obj, obj->name, "u_isolines", &u, NULL)
          && dwg_dynapi_entity_value (_obj, obj->name, "v_isolines", &v, NULL))
        {
          nu = u;
          nv = v;
        }
    }
  color = obj->tio.entity->color.index;
  // ASM 2009-2018 spaces the isolines of partial faces differently, but
  // not in r2004 drawings
  old_asm = m.version >= 21000 && m.version < 22300
            && !(dwg
                 && (dwg->header.version == R_2004
                     || dwg->header.from_version == R_2004));
  memset (&wl, 0, sizeof (wl));
  error = acis_model_isolines (&m, nu, nv, is_surface, old_asm, color, &wl);
  acis_model_free (&m);
  if (error)
    {
      for (unsigned i = 0; i < wl.n; i++)
        free (wl.w[i].points);
      free (wl.w);
      return DWG_ERR_OUTOFMEM;
    }
  acis_free_wires (_obj);
  for (unsigned i = 0; i < wl.n; i++)
    wl.w[i].parent = _obj;
  _obj->wires = wl.w;
  _obj->num_wires = wl.n;
  _obj->wireframe_data_present = 1;
  _obj->isoline_present = 1;
  _obj->isolines = is_surface ? (BITCODE_BL)(nu + nv) : (BITCODE_BL)nu;
  _obj->point_present = 1;
  if (wl.has_box)
    {
      _obj->point.x = (wl.bmin[0] + wl.bmax[0]) / 2;
      _obj->point.y = (wl.bmin[1] + wl.bmax[1]) / 2;
      _obj->point.z = (wl.bmin[2] + wl.bmax[2]) / 2;
    }
  LOG_TRACE ("%s: %u wires generated\n", obj->name, wl.n);
  return 0;
}

EXPORT void
dwg_acis_wireframe_fixup (Dwg_Data *restrict dwg)
{
  for (BITCODE_BL i = 0; i < dwg->num_objects; i++)
    {
      Dwg_Object *obj = &dwg->object[i];
      const Dwg_Entity_3DSOLID *_obj;
      if (obj->supertype != DWG_SUPERTYPE_ENTITY || !obj->tio.entity
          || !dwg_obj_is_3dsolid (obj))
        continue;
      _obj = obj->tio.entity->tio._3DSOLID;
      if (_obj && !_obj->wireframe_data_present && !_obj->acis_empty
          && _obj->acis_data)
        dwg_acis_wireframe (obj);
    }
}

/*--------------------------------------------------------------------------*/
/* Face triangulation, ported from tessellate_acis_model of dxf-acis
   mesh.py: the face boundary in (u,v), with its holes bridged into one
   polygon, ear clipped, on curved faces refined by interior points and
   Delaunay flips, and mapped onto the surface. A face on a periodic
   surface, bounded by loops around the period, is cut open into bands. */

typedef struct _uv_nodes
{
  double *uv; /* u v */
  unsigned n, alloc;
} Uv_Nodes;

#define UV(t, i) (&(t)->uv[2 * (size_t)(i)])

static int
uv_add (Uv_Nodes *t, double u, double v)
{
  if (t->n >= t->alloc)
    {
      const unsigned na = t->alloc ? t->alloc * 2 : 256;
      double *a = (double *)realloc (t->uv, na * 2 * sizeof (double));
      if (!a)
        return 1;
      t->uv = a;
      t->alloc = na;
    }
  t->uv[2 * (size_t)t->n] = u;
  t->uv[2 * (size_t)t->n + 1] = v;
  t->n++;
  return 0;
}

static void
ids_reverse (unsigned *a, unsigned n)
{
  for (unsigned i = 0; i < n / 2; i++)
    {
      const unsigned x = a[i];
      a[i] = a[n - 1 - i];
      a[n - 1 - i] = x;
    }
}

static double
cross_2d (const double *a, const double *b, const double *c)
{
  return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
}

static int
pt_eq (const double *a, const double *b)
{
  return a[0] == b[0] && a[1] == b[1];
}

static double
signed_area_2d (const Uv_Nodes *t, const unsigned *ids, unsigned n)
{
  double area = 0.0;
  for (unsigned i = 0; i < n; i++)
    {
      const double *a = UV (t, ids[i]), *b = UV (t, ids[(i + 1) % n]);
      area += a[0] * b[1] - b[0] * a[1];
    }
  return 0.5 * area;
}

static int
point_in_tri_2d (const double *p, const double *a, const double *b,
                 const double *c)
{
  const double eps = -1e-11;
  return cross_2d (a, b, p) >= eps && cross_2d (b, c, p) >= eps
         && cross_2d (c, a, p) >= eps;
}

static int
point_in_polygon_2d (const Uv_Nodes *t, const Acis_List *poly, const double *p)
{
  int inside = 0;
  for (unsigned i = 0; i < poly->n; i++)
    {
      const double *a = UV (t, poly->a[i]);
      const double *b = UV (t, poly->a[(i + 1) % poly->n]);
      if ((a[1] > p[1]) != (b[1] > p[1])
          && p[0] < a[0] + (p[1] - a[1]) * (b[0] - a[0]) / (b[1] - a[1]))
        inside = !inside;
    }
  return inside;
}

static int
on_seg_2d (const double *a, const double *b, const double *p)
{
  return fabs (cross_2d (a, b, p)) <= 1e-10
         && fmin (a[0], b[0]) - 1e-10 <= p[0]
         && p[0] <= fmax (a[0], b[0]) + 1e-10
         && fmin (a[1], b[1]) - 1e-10 <= p[1]
         && p[1] <= fmax (a[1], b[1]) + 1e-10;
}

/* If the segment (c, d) intersects or touches the open segment (a, b) */
static int
seg_blocks_bridge (const double *a, const double *b, const double *c,
                   const double *d)
{
  double d1, d2, d3, d4;
  if (pt_eq (a, c) || pt_eq (a, d) || pt_eq (b, c) || pt_eq (b, d))
    {
      if (!pt_eq (a, c) && !pt_eq (b, c) && on_seg_2d (a, b, c))
        return 1;
      return !pt_eq (a, d) && !pt_eq (b, d) && on_seg_2d (a, b, d);
    }
  d1 = cross_2d (c, d, a);
  d2 = cross_2d (c, d, b);
  d3 = cross_2d (a, b, c);
  d4 = cross_2d (a, b, d);
  if (((d1 > 1e-10 && d2 < -1e-10) || (d1 < -1e-10 && d2 > 1e-10))
      && ((d3 > 1e-10 && d4 < -1e-10) || (d3 < -1e-10 && d4 > 1e-10)))
    return 1;
  return on_seg_2d (a, b, c) || on_seg_2d (a, b, d);
}

static double
mod_2pi (double a)
{
  a = fmod (a, TWO_PI);
  return a < 0.0 ? a + TWO_PI : a;
}

/* If the ray from cur to target is strictly inside the CCW interior wedge
   at cur */
static int
in_ccw_wedge (const double *prev, const double *cur, const double *next,
              const double *target)
{
  const double a_start = mod_2pi (atan2 (next[1] - cur[1], next[0] - cur[0]));
  const double a_end = mod_2pi (atan2 (prev[1] - cur[1], prev[0] - cur[0]));
  const double a_t = mod_2pi (atan2 (target[1] - cur[1], target[0] - cur[0]));
  double span = mod_2pi (a_end - a_start);
  double rel;
  if (span < 1e-11)
    span = TWO_PI;
  rel = mod_2pi (a_t - a_start);
  return 1e-9 < rel && rel < span - 1e-9;
}

static int
edges_block (const Uv_Nodes *t, const Acis_List *l, const double *m,
             const double *p)
{
  // the box of the bridge, to skip the far edges
  const double x0 = fmin (m[0], p[0]) - 1e-9, x1 = fmax (m[0], p[0]) + 1e-9;
  const double y0 = fmin (m[1], p[1]) - 1e-9, y1 = fmax (m[1], p[1]) + 1e-9;
  for (unsigned j = 0; j < l->n; j++)
    {
      const double *c = UV (t, l->a[j]), *d = UV (t, l->a[(j + 1) % l->n]);
      if ((c[0] < x0 && d[0] < x0) || (c[0] > x1 && d[0] > x1)
          || (c[1] < y0 && d[1] < y0) || (c[1] > y1 && d[1] > y1))
        continue;
      if (seg_blocks_bridge (m, p, c, d))
        return 1;
    }
  return 0;
}

typedef struct _bridge_cand
{
  double d2;
  unsigned pi;
} Bridge_Cand;

static int
cmp_bridge_cand (const void *a, const void *b)
{
  const Bridge_Cand *x = (const Bridge_Cand *)a, *y = (const Bridge_Cand *)b;
  if (x->d2 != y->d2)
    return x->d2 < y->d2 ? -1 : 1;
  return x->pi < y->pi ? -1 : x->pi > y->pi;
}

/* Bridges the holes into the outer polygon, made CCW, with the holes CW,
   by the shortest unobstructed bridges, from the hole with the largest u
   on. */
static int
bridge_holes_2d (const Uv_Nodes *t, const Acis_List *outer, Acis_List *holes,
                 unsigned num_holes, Acis_List *ring)
{
  unsigned *order, *maxi;
  double *maxu;
  int error = 0;
  ring->n = 0;
  for (unsigned i = 0; i < outer->n; i++)
    if (list_add (ring, outer->a[i]))
      return 1;
  if (signed_area_2d (t, ring->a, ring->n) < 0.0)
    ids_reverse (ring->a, ring->n);
  if (!num_holes)
    return 0;
  order = (unsigned *)calloc (num_holes, sizeof (unsigned));
  maxi = (unsigned *)calloc (num_holes, sizeof (unsigned));
  maxu = (double *)calloc (num_holes, sizeof (double));
  if (!order || !maxi || !maxu)
    {
      error = 1;
      goto done;
    }
  for (unsigned h = 0; h < num_holes; h++)
    {
      Acis_List *hl = &holes[h];
      unsigned k = h;
      if (signed_area_2d (t, hl->a, hl->n) > 0.0)
        ids_reverse (hl->a, hl->n);
      for (unsigned i = 1; i < hl->n; i++)
        if (UV (t, hl->a[i])[0] > UV (t, hl->a[maxi[h]])[0])
          maxi[h] = i;
      maxu[h] = hl->n ? UV (t, hl->a[maxi[h]])[0] : 0.0;
      // stable, by the max u descending
      while (k > 0 && maxu[order[k - 1]] < maxu[h])
        {
          order[k] = order[k - 1];
          k--;
        }
      order[k] = h;
    }
  for (unsigned hp = 0; hp < num_holes && !error; hp++)
    {
      const Acis_List *hole = &holes[order[hp]];
      const unsigned nh = hole->n, nr = ring->n, mx = maxi[order[hp]];
      Acis_List nring = { NULL, 0, 0 };
      Bridge_Cand *bc;
      unsigned bm = mx, bp = 0;
      double best = 0.0;
      int found = 0;
      if (nh < 3 || nr < 3)
        continue;
      bc = (Bridge_Cand *)malloc (nr * sizeof (Bridge_Cand));
      if (!bc)
        {
          error = 1;
          break;
        }
      for (unsigned c = 0; c < nh; c++)
        {
          const unsigned mi = c == 0 ? mx : (c <= mx ? c - 1 : c);
          const double *mp = UV (t, hole->a[mi]);
          const double *hprev = UV (t, hole->a[(mi + nh - 1) % nh]);
          const double *hnext = UV (t, hole->a[(mi + 1) % nh]);
          unsigned nc = 0;
          // inside the polygon at both ends: left of the CCW ring and of
          // the CW hole. (mesh.py swaps the hole neighbors, the wedge
          // inside the hole rejects all bridges.)
          for (unsigned pi = 0; pi < nr; pi++)
            {
              const double *pp = UV (t, ring->a[pi]);
              const double *rprev = UV (t, ring->a[(pi + nr - 1) % nr]);
              const double *rnext = UV (t, ring->a[(pi + 1) % nr]);
              if (pt_eq (pp, mp) || !in_ccw_wedge (rprev, pp, rnext, mp)
                  || !in_ccw_wedge (hprev, mp, hnext, pp))
                continue;
              bc[nc].d2 = (pp[0] - mp[0]) * (pp[0] - mp[0])
                          + (pp[1] - mp[1]) * (pp[1] - mp[1]);
              bc[nc].pi = pi;
              nc++;
            }
          // the nearest unobstructed one, if nearer than the best
          qsort (bc, nc, sizeof (Bridge_Cand), cmp_bridge_cand);
          for (unsigned k = 0; k < nc && !(found && bc[k].d2 >= best); k++)
            {
              const double *pp = UV (t, ring->a[bc[k].pi]);
              int blocked = edges_block (t, ring, mp, pp)
                            || edges_block (t, hole, mp, pp);
              for (unsigned o = hp + 1; o < num_holes && !blocked; o++)
                blocked = edges_block (t, &holes[order[o]], mp, pp);
              if (blocked)
                continue;
              found = 1;
              best = bc[k].d2;
              bm = mi;
              bp = bc[k].pi;
              break;
            }
          if (found && mi == mx)
            break;
        }
      free (bc);
      if (!found)
        {
          // the nearest point of the ring
          const double *mp = UV (t, hole->a[mx]);
          bm = mx;
          for (unsigned pi = 0; pi < nr; pi++)
            {
              const double *pp = UV (t, ring->a[pi]);
              const double d2 = (pp[0] - mp[0]) * (pp[0] - mp[0])
                                + (pp[1] - mp[1]) * (pp[1] - mp[1]);
              if (!pi || d2 < best)
                {
                  best = d2;
                  bp = pi;
                }
            }
        }
      // ring[..bp] hole[bm..] hole[..bm] ring[bp..]
      for (unsigned i = 0; i <= bp && !error; i++)
        error = list_add (&nring, ring->a[i]);
      for (unsigned i = 0; i <= nh && !error; i++)
        error = list_add (&nring, hole->a[(bm + i) % nh]);
      for (unsigned i = bp; i < nr && !error; i++)
        error = list_add (&nring, ring->a[i]);
      free (ring->a);
      *ring = nring;
    }
done:
  free (order);
  free (maxi);
  free (maxu);
  return error;
}

static void
ids_remove (Acis_List *l, unsigned i)
{
  memmove (&l->a[i], &l->a[i + 1], (l->n - i - 1) * sizeof (unsigned));
  l->n--;
}

/* Triangulates a simple polygon, also with the coincident edges of the
   hole bridges, by ear clipping. Adds 3 node ids per triangle. */
static int
ear_clip_2d (const Uv_Nodes *t, const Acis_List *ring, Acis_List *tris)
{
  Acis_List poly = { NULL, 0, 0 };
  size_t guard = 0, max_iters;
  int error = 0;
  for (unsigned i = 0; i < ring->n && !error; i++)
    if (!poly.n || poly.a[poly.n - 1] != ring->a[i])
      error = list_add (&poly, ring->a[i]);
  if (poly.n >= 2 && poly.a[0] == poly.a[poly.n - 1])
    poly.n--;
  if (error || poly.n < 3)
    {
      free (poly.a);
      return error;
    }
  if (signed_area_2d (t, poly.a, poly.n) < 0.0)
    ids_reverse (poly.a, poly.n);
  max_iters = (size_t)poly.n * poly.n * 2;
  if (max_iters < 64)
    max_iters = 64;
  while (poly.n > 3 && guard < max_iters && !error)
    {
      const unsigned n = poly.n;
      int clipped = 0;
      guard++;
      for (unsigned i = 0; i < n && !clipped; i++)
        {
          const unsigned ip = poly.a[(i + n - 1) % n], ic = poly.a[i],
                         in = poly.a[(i + 1) % n];
          const double *a = UV (t, ip), *b = UV (t, ic), *c = UV (t, in);
          int blocked = 0;
          if (ip == ic || ic == in || ip == in || cross_2d (a, b, c) <= 1e-11)
            continue;
          for (unsigned j = 0; j < n && !blocked; j++)
            {
              const unsigned vj = poly.a[j];
              const double *pj = UV (t, vj);
              if (vj == ip || vj == ic || vj == in || pt_eq (pj, a)
                  || pt_eq (pj, b) || pt_eq (pj, c))
                continue;
              blocked = point_in_tri_2d (pj, a, b, c);
            }
          if (blocked)
            continue;
          error = list_add (tris, ip) || list_add (tris, ic)
                  || list_add (tris, in);
          ids_remove (&poly, i);
          clipped = 1;
        }
      if (!clipped)
        {
          // drop a collinear or repeated vertex
          int removed = 0;
          for (unsigned i = 0; i < n && !removed; i++)
            {
              const unsigned ip = poly.a[(i + n - 1) % n], ic = poly.a[i],
                             in = poly.a[(i + 1) % n];
              if (ip == ic || ic == in || ip == in
                  || fabs (cross_2d (UV (t, ip), UV (t, ic), UV (t, in)))
                         <= 1e-11)
                {
                  ids_remove (&poly, i);
                  removed = 1;
                }
            }
          if (!removed)
            break;
        }
    }
  if (!error && poly.n == 3 && poly.a[0] != poly.a[1] && poly.a[1] != poly.a[2]
      && poly.a[0] != poly.a[2]
      && fabs (cross_2d (UV (t, poly.a[0]), UV (t, poly.a[1]),
                         UV (t, poly.a[2])))
             > 1e-11)
    error = list_add (tris, poly.a[0]) || list_add (tris, poly.a[1])
            || list_add (tris, poly.a[2]);
  free (poly.a);
  return error;
}

static double
dist_point_seg_2d (const double *p, const double *a, const double *b)
{
  const double dx = b[0] - a[0], dy = b[1] - a[1];
  const double l2 = dx * dx + dy * dy;
  double s;
  if (l2 <= 1e-18)
    return hypot (p[0] - a[0], p[1] - a[1]);
  s = ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / l2;
  s = s < 0.0 ? 0.0 : s > 1.0 ? 1.0 : s;
  return hypot (p[0] - a[0] - s * dx, p[1] - a[1] - s * dy);
}

/* If d is strictly inside the circumcircle of the CCW triangle a b c */
static int
in_circumcircle (const double *a, const double *b, const double *c,
                 const double *d)
{
  const double ax = a[0] - d[0], ay = a[1] - d[1];
  const double bx = b[0] - d[0], by = b[1] - d[1];
  const double cx = c[0] - d[0], cy = c[1] - d[1];
  return (ax * ax + ay * ay) * (bx * cy - by * cx)
             - (bx * bx + by * by) * (ax * cy - ay * cx)
             + (cx * cx + cy * cy) * (ax * by - ay * bx)
         > 1e-12;
}

typedef struct _edge_ref
{
  uint64_t key;
  unsigned tri; /* the half-edge */
} Edge_Ref;

#define NO_EDGE 0xffffffffU

static uint64_t
edge_key (unsigned a, unsigned b)
{
  return a < b ? ((uint64_t)a << 32) | b : ((uint64_t)b << 32) | a;
}

static int
cmp_edge_ref (const void *a, const void *b)
{
  const Edge_Ref *x = (const Edge_Ref *)a, *y = (const Edge_Ref *)b;
  if (x->key != y->key)
    return x->key < y->key ? -1 : 1;
  return x->tri < y->tri ? -1 : x->tri > y->tri;
}

static int
cmp_u64 (const void *a, const void *b)
{
  const uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
  return x < y ? -1 : x > y;
}

/* Inserts the interior candidates (u v pairs) into the triangulation, away
   from the boundary loops, and flips the interior edges to Delaunay, in
   the (u,v) box normalized to [0,1]. The boundary edges are kept. */
static int
refine_uv_triangulation (Uv_Nodes *t, Acis_List *tris, const Acis_List *loops,
                         unsigned num_loops, const double *cand,
                         unsigned num_cand, double min_boundary_dist)
{
  double u0, u1, v0, v1, su, sv;
  double *nuv = NULL;
  uint64_t *locked = NULL;
  Edge_Ref *refs = NULL;
  unsigned *nbr = NULL;
  Acis_List stack = { NULL, 0, 0 };
  unsigned num_locked = 0;
  int error = 0;
  if (!tris->n || !t->n)
    return 0;
  u0 = u1 = t->uv[0];
  v0 = v1 = t->uv[1];
  for (unsigned i = 1; i < t->n; i++)
    {
      u0 = fmin (u0, UV (t, i)[0]);
      u1 = fmax (u1, UV (t, i)[0]);
      v0 = fmin (v0, UV (t, i)[1]);
      v1 = fmax (v1, UV (t, i)[1]);
    }
  su = fmax (1e-9, u1 - u0);
  sv = fmax (1e-9, v1 - v0);
  nuv = (double *)malloc (((size_t)t->n + num_cand) * 2 * sizeof (double));
  for (unsigned l = 0; l < num_loops; l++)
    num_locked += loops[l].n;
  locked
      = (uint64_t *)malloc ((num_locked ? num_locked : 1) * sizeof (uint64_t));
  if (!nuv || !locked)
    {
      error = 1;
      goto done;
    }
  for (unsigned i = 0; i < t->n; i++)
    {
      nuv[2 * i] = (UV (t, i)[0] - u0) / su;
      nuv[2 * i + 1] = (UV (t, i)[1] - v0) / sv;
    }
  num_locked = 0;
  for (unsigned l = 0; l < num_loops; l++)
    for (unsigned i = 0; i < loops[l].n; i++)
      locked[num_locked++]
          = edge_key (loops[l].a[i], loops[l].a[(i + 1) % loops[l].n]);
  qsort (locked, num_locked, sizeof (uint64_t), cmp_u64);
  // all triangles CCW
  for (unsigned k = 0; k + 2 < tris->n; k += 3)
    if (cross_2d (&nuv[2 * tris->a[k]], &nuv[2 * tris->a[k + 1]],
                  &nuv[2 * tris->a[k + 2]])
        < 0.0)
      {
        const unsigned x = tris->a[k + 1];
        tris->a[k + 1] = tris->a[k + 2];
        tris->a[k + 2] = x;
      }
  // insert each candidate strictly inside a triangle, clear of the
  // boundary
  for (unsigned c = 0; c < num_cand && !error; c++)
    {
      const double np[2]
          = { (cand[2 * c] - u0) / su, (cand[2 * c + 1] - v0) / sv };
      unsigned hit = tris->n, id, e = 3, nb = 0;
      int close_by = 0;
      for (unsigned l = 0; l < num_loops && !close_by; l++)
        for (unsigned i = 0; i < loops[l].n && !close_by; i++)
          close_by
              = dist_point_seg_2d (np, &nuv[2 * loops[l].a[i]],
                                   &nuv[2 * loops[l].a[(i + 1) % loops[l].n]])
                < min_boundary_dist;
      if (close_by)
        continue;
      // the triangle containing it, or with it on the edge e. The last
      // ones first, next to the previous candidate.
      for (unsigned k = tris->n - 3; hit == tris->n && k < tris->n; k -= 3)
        {
          unsigned on = 0;
          int in = 1;
          for (unsigned i = 0; i < 3 && in; i++)
            {
              const double *a = &nuv[2 * tris->a[k + i]],
                           *b = &nuv[2 * tris->a[k + (i + 1) % 3]];
              const double cr = cross_2d (a, b, np);
              const double eps = 1e-9 * hypot (b[0] - a[0], b[1] - a[1]);
              if (cr < -eps)
                in = 0;
              else if (cr <= eps)
                {
                  e = i;
                  on++;
                }
            }
          if (in && on <= 1)
            {
              hit = k;
              if (!on)
                e = 3;
            }
        }
      if (hit == tris->n)
        continue;
      if (e < 3)
        {
          // on the edge p q of the triangle p q r: split it and its
          // neighbor q p s, unless a boundary edge
          const unsigned p = tris->a[hit + e], q = tris->a[hit + (e + 1) % 3];
          if (bsearch (&(uint64_t){ edge_key (p, q) }, locked, num_locked,
                       sizeof (uint64_t), cmp_u64))
            continue;
          for (nb = 0; nb + 2 < tris->n; nb += 3)
            if (nb != hit
                && ((tris->a[nb] == q && tris->a[nb + 1] == p)
                    || (tris->a[nb + 1] == q && tris->a[nb + 2] == p)
                    || (tris->a[nb + 2] == q && tris->a[nb] == p)))
              break;
          if (nb + 2 >= tris->n)
            continue;
        }
      id = t->n;
      if (uv_add (t, cand[2 * c], cand[2 * c + 1]))
        {
          error = 1;
          break;
        }
      nuv[2 * id] = np[0];
      nuv[2 * id + 1] = np[1];
      if (e == 3)
        {
          const unsigned a = tris->a[hit], b = tris->a[hit + 1],
                         cc = tris->a[hit + 2];
          tris->a[hit + 2] = id;
          error = list_add (tris, b) || list_add (tris, cc)
                  || list_add (tris, id) || list_add (tris, cc)
                  || list_add (tris, a) || list_add (tris, id);
        }
      else
        {
          // p q r -> p id r, id q r. q p s -> q id s, id p s
          const unsigned q = tris->a[hit + (e + 1) % 3];
          const unsigned r = tris->a[hit + (e + 2) % 3];
          unsigned f = 0, s, p;
          while (tris->a[nb + f] != q)
            f++;
          p = tris->a[nb + (f + 1) % 3];
          s = tris->a[nb + (f + 2) % 3];
          tris->a[hit + (e + 1) % 3] = id;
          tris->a[nb + (f + 1) % 3] = id;
          error = list_add (tris, id) || list_add (tris, q)
                  || list_add (tris, r) || list_add (tris, id)
                  || list_add (tris, p) || list_add (tris, s);
        }
    }
  // Lawson flips of the unlocked interior edges, with the neighbors by
  // the half-edges t * 3 + e of the edge e of triangle t
  {
    const unsigned ne = tris->n - tris->n % 3;
    const size_t max_flips = (size_t)ne * 64 + 64;
    size_t flips = 0;
    refs = (Edge_Ref *)malloc ((ne ? ne : 1) * sizeof (Edge_Ref));
    nbr = (unsigned *)malloc ((ne ? ne : 1) * sizeof (unsigned));
    if (!refs || !nbr)
      {
        error = 1;
        goto done;
      }
    for (unsigned h = 0; h < ne; h++)
      {
        refs[h].key = edge_key (tris->a[h], tris->a[h - h % 3 + (h + 1) % 3]);
        refs[h].tri = h;
        nbr[h] = NO_EDGE;
      }
    qsort (refs, ne, sizeof (Edge_Ref), cmp_edge_ref);
    for (unsigned i = 0; i + 1 < ne; i++)
      if (refs[i].key == refs[i + 1].key
          && (i + 2 >= ne || refs[i + 2].key != refs[i].key)
          && (!i || refs[i - 1].key != refs[i].key))
        {
          nbr[refs[i].tri] = refs[i + 1].tri;
          nbr[refs[i + 1].tri] = refs[i].tri;
        }
    for (unsigned h = 0; h < ne && !error; h++)
      if (nbr[h] != NO_EDGE && h < nbr[h])
        error = list_add (&stack, h);
    while (stack.n && !error && flips < max_flips)
      {
        const unsigned h = stack.a[--stack.n];
        const unsigned g = nbr[h];
        unsigned ta, tb, e, f, a, b, c, d, hbc, hca, had, hdb;
        uint64_t key;
        if (g == NO_EDGE)
          continue;
        ta = h - h % 3;
        e = h % 3;
        tb = g - g % 3;
        f = g % 3;
        a = tris->a[ta + e];
        b = tris->a[ta + (e + 1) % 3];
        c = tris->a[ta + (e + 2) % 3];
        d = tris->a[tb + (f + 2) % 3];
        key = edge_key (a, b);
        if (bsearch (&key, locked, num_locked, sizeof (uint64_t), cmp_u64)
            || cross_2d (&nuv[2 * c], &nuv[2 * a], &nuv[2 * d]) <= 1e-9
            || cross_2d (&nuv[2 * d], &nuv[2 * b], &nuv[2 * c]) <= 1e-9
            || !in_circumcircle (&nuv[2 * a], &nuv[2 * b], &nuv[2 * c],
                                 &nuv[2 * d]))
          continue;
        hbc = nbr[ta + (e + 1) % 3];
        hca = nbr[ta + (e + 2) % 3];
        had = nbr[tb + (f + 1) % 3];
        hdb = nbr[tb + (f + 2) % 3];
        // a b c, b a d -> c a d, d b c
        tris->a[ta] = c;
        tris->a[ta + 1] = a;
        tris->a[ta + 2] = d;
        tris->a[tb] = d;
        tris->a[tb + 1] = b;
        tris->a[tb + 2] = c;
        nbr[ta] = hca;
        nbr[ta + 1] = had;
        nbr[ta + 2] = tb + 2;
        nbr[tb] = hdb;
        nbr[tb + 1] = hbc;
        nbr[tb + 2] = ta + 2;
        if (hca != NO_EDGE)
          nbr[hca] = ta;
        if (had != NO_EDGE)
          nbr[had] = ta + 1;
        if (hdb != NO_EDGE)
          nbr[hdb] = tb;
        if (hbc != NO_EDGE)
          nbr[hbc] = tb + 1;
        error = list_add (&stack, ta) || list_add (&stack, ta + 1)
                || list_add (&stack, tb) || list_add (&stack, tb + 1);
        flips++;
      }
  }
done:
  free (nuv);
  free (locked);
  free (refs);
  free (nbr);
  free (stack.a);
  return error;
}

typedef struct _tess_surf
{
  Acis_Surf a;
  Acis_BSSurface b;
  int is_spline;
  int sgn;         /* the face normal against Su x Sv */
  double *samples; /* the projector grid: u v x y z */
  unsigned num_samples;
} Tess_Surf;

static void
tsurf_eval (const Tess_Surf *ts, double u, double v, double *p)
{
  if (ts->is_spline)
    acis_bssurface_eval (&ts->b, u, v, p);
  else
    surf_eval (&ts->a, u, v, p);
}

/* The unit normal Su x Sv by central differences, inside the B-spline
   domain, nudged away from a degenerate pole */
static void
tsurf_normal (const Tess_Surf *ts, double u, double v, double n[3])
{
  double umin = -HUGE_VAL, umax = HUGE_VAL, vmin = -HUGE_VAL, vmax = HUGE_VAL;
  double du = 1e-5, dv = 1e-5;
  if (ts->is_spline)
    {
      umin = ts->b.umin;
      umax = ts->b.umax;
      vmin = ts->b.vmin;
      vmax = ts->b.vmax;
      du = fmax (1e-6, (umax - umin) * 1e-4);
      dv = fmax (1e-6, (vmax - vmin) * 1e-4);
    }
  for (int pass = 0; pass < 2; pass++)
    {
      double a[3], b[3], su[3], sv[3];
      tsurf_eval (ts, fmin (umax, u + du), v, a);
      tsurf_eval (ts, fmax (umin, u - du), v, b);
      for (int k = 0; k < 3; k++)
        su[k] = a[k] - b[k];
      tsurf_eval (ts, u, fmin (vmax, v + dv), a);
      tsurf_eval (ts, u, fmax (vmin, v - dv), b);
      for (int k = 0; k < 3; k++)
        sv[k] = a[k] - b[k];
      v_cross (su, sv, n);
      if (v_len (n) >= 1e-12)
        break;
      u += (!ts->is_spline || u < 0.5 * (umin + umax)) ? du * 5.0 : -du * 5.0;
      v += (!ts->is_spline || v < 0.5 * (vmin + vmax)) ? dv * 5.0 : -dv * 5.0;
    }
  v_norm (n);
}

/* The coarse grid of the point to (u,v) projector of a B-spline surface */
static int
tsurf_samples (Tess_Surf *ts)
{
  const unsigned g = 13;
  const Acis_BSSurface *b = &ts->b;
  ts->samples = (double *)malloc (g * g * 5 * sizeof (double));
  if (!ts->samples)
    return 1;
  for (unsigned iv = 0; iv < g; iv++)
    for (unsigned iu = 0; iu < g; iu++)
      {
        double *s = &ts->samples[(iv * g + iu) * 5];
        s[0] = b->umin + (b->umax - b->umin) * iu / (g - 1);
        s[1] = b->vmin + (b->vmax - b->vmin) * iv / (g - 1);
        acis_bssurface_eval (b, s[0], s[1], &s[2]);
      }
  ts->num_samples = g * g;
  return 0;
}

static double
dist2_3d (const double *a, const double *b)
{
  return (a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1])
         + (a[2] - b[2]) * (a[2] - b[2]);
}

/* The (u,v) of a model point on a B-spline surface: the nearest grid
   sample or the hint, refined by Gauss-Newton steps */
static void
tsurf_project (const Tess_Surf *ts, const double *pt, const double *hint,
               double uv[2])
{
  const Acis_BSSurface *b = &ts->b;
  const double du_span = fmax (1e-9, b->umax - b->umin);
  const double dv_span = fmax (1e-9, b->vmax - b->vmin);
  const double eps_u = du_span * 1e-5, eps_v = dv_span * 1e-5;
  double u = 0.5 * (b->umin + b->umax), v = 0.5 * (b->vmin + b->vmax);
  double best = HUGE_VAL;
  if (hint)
    {
      double hp[3];
      acis_bssurface_eval (b, hint[0], hint[1], hp);
      best = dist2_3d (hp, pt);
      u = hint[0];
      v = hint[1];
    }
  for (unsigned i = 0; i < ts->num_samples; i++)
    {
      const double *s = &ts->samples[i * 5];
      const double d2 = dist2_3d (&s[2], pt);
      if (d2 < best)
        {
          best = d2;
          u = s[0];
          v = s[1];
        }
    }
  for (int it = 0; it < 10; it++)
    {
      double p[3], pu[3], mu[3], pv[3], mv[3], r[3], su[3], sv[3], q[3];
      double err2, a11, a12, a22, b1, b2, det, step_u, step_v, nu, nv;
      const double u_hi = fmin (b->umax, u + eps_u),
                   u_lo = fmax (b->umin, u - eps_u);
      const double v_hi = fmin (b->vmax, v + eps_v),
                   v_lo = fmax (b->vmin, v - eps_v);
      const double inv_du = 1.0 / fmax (1e-15, u_hi - u_lo);
      const double inv_dv = 1.0 / fmax (1e-15, v_hi - v_lo);
      acis_bssurface_eval (b, u, v, p);
      for (int k = 0; k < 3; k++)
        r[k] = p[k] - pt[k];
      err2 = v_dot (r, r);
      if (err2 < 1e-14)
        break;
      acis_bssurface_eval (b, u_hi, v, pu);
      acis_bssurface_eval (b, u_lo, v, mu);
      acis_bssurface_eval (b, u, v_hi, pv);
      acis_bssurface_eval (b, u, v_lo, mv);
      for (int k = 0; k < 3; k++)
        {
          su[k] = (pu[k] - mu[k]) * inv_du;
          sv[k] = (pv[k] - mv[k]) * inv_dv;
        }
      a11 = v_dot (su, su) + 1e-12;
      a12 = v_dot (su, sv);
      a22 = v_dot (sv, sv) + 1e-12;
      b1 = -v_dot (su, r);
      b2 = -v_dot (sv, r);
      det = a11 * a22 - a12 * a12;
      if (fabs (det) < 1e-18)
        break;
      step_u = (a22 * b1 - a12 * b2) / det;
      step_v = (a11 * b2 - a12 * b1) / det;
      step_u = fmax (-0.25 * du_span, fmin (0.25 * du_span, step_u));
      step_v = fmax (-0.25 * dv_span, fmin (0.25 * dv_span, step_v));
      nu = fmin (fmax (u + step_u, b->umin), b->umax);
      nv = fmin (fmax (v + step_v, b->vmin), b->vmax);
      acis_bssurface_eval (b, nu, nv, q);
      if (dist2_3d (q, pt) < err2)
        {
          u = nu;
          v = nv;
          continue;
        }
      nu = fmin (fmax (u + 0.5 * step_u, b->umin), b->umax);
      nv = fmin (fmax (v + 0.5 * step_v, b->vmin), b->vmax);
      acis_bssurface_eval (b, nu, nv, q);
      if (dist2_3d (q, pt) >= err2)
        break;
      u = nu;
      v = nv;
    }
  uv[0] = u;
  uv[1] = v;
}

/* Snaps (u,v) across the seam of a closed B-spline surface, when it
   jumped by more than 0.45 of the span from prev */
static void
tsurf_seam (const Tess_Surf *ts, int uclosed, int vclosed, const double *pt,
            const double *prev, double uv[2])
{
  const Acis_BSSurface *b = &ts->b;
  double q[3];
  if (uclosed && fabs (uv[0] - prev[0]) > 0.45 * (b->umax - b->umin))
    {
      const double c = fabs (uv[0] - b->umin) < fabs (uv[0] - b->umax)
                           ? b->umax
                           : b->umin;
      acis_bssurface_eval (b, c, uv[1], q);
      if (sqrt (dist2_3d (q, pt)) < 1e-2)
        uv[0] = c;
    }
  if (vclosed && fabs (uv[1] - prev[1]) > 0.45 * (b->vmax - b->vmin))
    {
      const double c = fabs (uv[1] - b->vmin) < fabs (uv[1] - b->vmax)
                           ? b->vmax
                           : b->vmin;
      acis_bssurface_eval (b, uv[0], c, q);
      if (sqrt (dist2_3d (q, pt)) < 1e-2)
        uv[1] = c;
    }
}

/* The face to triangulate: its boundary loops as node ids, and its regions
   of an outer loop and its holes */
typedef struct _tess_region
{
  unsigned outer;
  Acis_List holes;
} Tess_Region;

typedef struct _tess_face
{
  Uv_Nodes t;
  Acis_List *loops;
  unsigned num_loops, alloc_loops;
  Tess_Region *regions;
  unsigned num_regions, alloc_regions;
  /* the model points of the first nodes, on the edges of a B-spline
     face, which its (u,v) only approximate */
  double *xyz;
  unsigned num_xyz;
} Tess_Face;

static void
tess_face_free (Tess_Face *tf)
{
  for (unsigned i = 0; i < tf->num_loops; i++)
    free (tf->loops[i].a);
  for (unsigned i = 0; i < tf->num_regions; i++)
    free (tf->regions[i].holes.a);
  free (tf->loops);
  free (tf->regions);
  free (tf->t.uv);
  free (tf->xyz);
  memset (tf, 0, sizeof (*tf));
}

/* A new empty loop. Returns its index, or -1 */
static int
tess_loop_new (Tess_Face *tf)
{
  if (tf->num_loops >= tf->alloc_loops)
    {
      const unsigned na = tf->alloc_loops ? tf->alloc_loops * 2 : 8;
      Acis_List *a = (Acis_List *)realloc (tf->loops, na * sizeof (Acis_List));
      if (!a)
        return -1;
      tf->loops = a;
      tf->alloc_loops = na;
    }
  memset (&tf->loops[tf->num_loops], 0, sizeof (Acis_List));
  return (int)tf->num_loops++;
}

/* Adds the node to the loop */
static int
tess_loop_add (Tess_Face *tf, int loop, double u, double v)
{
  return uv_add (&tf->t, u, v) || list_add (&tf->loops[loop], tf->t.n - 1);
}

static int
tess_region_new (Tess_Face *tf, unsigned outer)
{
  if (tf->num_regions >= tf->alloc_regions)
    {
      const unsigned na = tf->alloc_regions ? tf->alloc_regions * 2 : 4;
      Tess_Region *a
          = (Tess_Region *)realloc (tf->regions, na * sizeof (Tess_Region));
      if (!a)
        return -1;
      tf->regions = a;
      tf->alloc_regions = na;
    }
  memset (&tf->regions[tf->num_regions], 0, sizeof (Tess_Region));
  tf->regions[tf->num_regions].outer = outer;
  return (int)tf->num_regions++;
}

/* The steps of an angle span */
static unsigned
arc_steps (double span, unsigned segments)
{
  const double n = ceil (fabs (span) * segments / TWO_PI - 1e-9);
  return n < 1.0 ? 1 : n > 4096.0 ? 4096 : (unsigned)n;
}

/* A loop around the period of axis a, as open chain in (a, b) from
   a = cut to cut + 2 pi, a increasing */
static int
wrap_chain (const Uv_Loop *l, int axis, int w, double cut, Uv_Nodes *ch)
{
  const unsigned n = l->n;
  double *q = (double *)malloc ((size_t)n * 2 * sizeof (double));
  double shift, lev, X[2];
  unsigned j;
  int error = 0;
  ch->n = 0;
  if (!q)
    return 1;
  // reversed: continuous after the start, one period on
  for (unsigned i = 0; i < n; i++)
    {
      const Uv_Pt *p = &l->p[w > 0 ? i : (n - i) % n];
      q[2 * i] = (axis ? p->v : p->u) + (w < 0 && i ? TWO_PI : 0.0);
      q[2 * i + 1] = axis ? p->u : p->v;
    }
  shift = floor ((q[0] - cut) / TWO_PI) * TWO_PI;
  lev = cut + TWO_PI;
#define CH_A(k) (q[2 * ((k) % n)] - shift + TWO_PI * (double)((k) / n))
#define CH_B(k) (q[2 * ((k) % n) + 1])
  for (j = 0; j < 2 * n; j++)
    if (CH_A (j) < lev && lev <= CH_A (j + 1))
      break;
  if (j == 2 * n)
    {
      free (q);
      return 1;
    }
  {
    const double a0 = CH_A (j), a1 = CH_A (j + 1);
    const double s = (lev - a0) / (a1 - a0);
    X[0] = cut;
    X[1] = CH_B (j) + s * (CH_B (j + 1) - CH_B (j));
  }
  error = uv_add (ch, X[0], X[1]);
  for (unsigned k = j + 1; k <= j + n && !error; k++)
    {
      const double a = CH_A (k) - TWO_PI, b = CH_B (k);
      const double *last = UV (ch, ch->n - 1);
      if (a >= lev - 1e-12
          || (fabs (a - last[0]) < 1e-12 && fabs (b - last[1]) < 1e-12))
        continue;
      error = uv_add (ch, a, b);
    }
  if (!error)
    error = uv_add (ch, lev, X[1]);
#undef CH_A
#undef CH_B
  free (q);
  return error;
}

/* A chain along a bound of the domain, at b from a = cut on, subdivided
   unless at a singular bound */
static int
bound_chain (double cut, double b, int singular, unsigned segments,
             Uv_Nodes *ch)
{
  const unsigned n = singular ? 1 : arc_steps (TWO_PI, segments);
  int error = 0;
  ch->n = 0;
  for (unsigned i = 0; i <= n && !error; i++)
    error = uv_add (ch, cut + TWO_PI * i / n, b);
  return error;
}

/* The band between the lower and upper chain, in (a, b), as new loop and
   region. Its sides at a = cut and cut + 2 pi are subdivided along a
   curved b. */
static int
tess_band (Tess_Face *tf, int axis, const Uv_Nodes *lo, double lo_shift,
           const Uv_Nodes *hi, double hi_shift, int bcurved, unsigned segments)
{
  const int l = tess_loop_new (tf);
  int error = l < 0;
  const double *le = UV (lo, lo->n - 1), *he = UV (hi, hi->n - 1);
  const double *ls = UV (lo, 0), *hs = UV (hi, 0);
  unsigned ns;
#define ADD(a, b)                                                             \
  (axis ? tess_loop_add (tf, l, b, a) : tess_loop_add (tf, l, a, b))
  for (unsigned i = 0; i < lo->n && !error; i++)
    error = ADD (UV (lo, i)[0], UV (lo, i)[1] + lo_shift);
  ns = bcurved ? arc_steps ((he[1] + hi_shift) - (le[1] + lo_shift), segments)
               : 1;
  for (unsigned i = 1; i < ns && !error; i++)
    error = ADD (le[0],
                 le[1] + lo_shift
                     + ((he[1] + hi_shift) - (le[1] + lo_shift)) * i / ns);
  for (unsigned i = hi->n; i-- > 0 && !error;)
    error = ADD (UV (hi, i)[0], UV (hi, i)[1] + hi_shift);
  ns = bcurved ? arc_steps ((hs[1] + hi_shift) - (ls[1] + lo_shift), segments)
               : 1;
  for (unsigned i = 1; i < ns && !error; i++)
    error = ADD (ls[0],
                 hs[1] + hi_shift
                     - ((hs[1] + hi_shift) - (ls[1] + lo_shift)) * i / ns);
#undef ADD
  if (!error && tess_region_new (tf, (unsigned)l) < 0)
    error = 1;
  return error;
}

/* A point of the a axis outside the loops, the farthest from their
   ranges, of the given loops (or all) */
static double
free_cut (const Acis_Face_Uv *f, int axis, const int *use, double dflt)
{
  double best = dflt, bestd = -1.0;
  int any = 0;
  for (unsigned l = 0; l < f->num_loops; l++)
    any |= use[l];
  if (!any)
    return dflt;
  for (int k = 0; k < 360; k++)
    {
      const double c = -M_PI + TWO_PI * k / 360;
      double d = HUGE_VAL;
      for (unsigned l = 0; l < f->num_loops; l++)
        {
          const Uv_Loop *ul = &f->loops[l];
          double lo = HUGE_VAL, hi = -HUGE_VAL;
          if (!use[l])
            continue;
          for (unsigned i = 0; i < ul->n; i++)
            {
              const double a = axis ? ul->p[i].v : ul->p[i].u;
              lo = fmin (lo, a);
              hi = fmax (hi, a);
            }
          if (hi - lo >= TWO_PI)
            return dflt;
          {
            // c in [lo, hi] modulo the period, else the distance
            const double x = mod_2pi (c - lo);
            const double dd
                = x <= hi - lo ? 0.0 : fmin (x - (hi - lo), TWO_PI - x);
            d = fmin (d, dd);
          }
        }
      if (d > bestd)
        {
          bestd = d;
          best = c;
        }
    }
  return best;
}

/* Adds the loop as hole of the region containing it, shifted by
   periods */
static int
tess_hole (Tess_Face *tf, const Uv_Loop *ul, int uper, int vper)
{
  for (unsigned r = 0; r < tf->num_regions; r++)
    {
      const Acis_List *outer = &tf->loops[tf->regions[r].outer];
      for (int ku = uper ? -2 : 0; ku <= (uper ? 2 : 0); ku++)
        for (int kv = vper ? -2 : 0; kv <= (vper ? 2 : 0); kv++)
          {
            const double p[2]
                = { ul->p[0].u + ku * TWO_PI, ul->p[0].v + kv * TWO_PI };
            int l;
            if (!point_in_polygon_2d (&tf->t, outer, p))
              continue;
            l = tess_loop_new (tf);
            if (l < 0)
              return 1;
            for (unsigned i = 0; i < ul->n; i++)
              if (tess_loop_add (tf, l, ul->p[i].u + ku * TWO_PI,
                                 ul->p[i].v + kv * TWO_PI))
                return 1;
            return list_add (&tf->regions[r].holes, (unsigned)l);
          }
    }
  return 0; // not inside: dropped
}

/* The loops and regions of a face on an analytic surface. Returns 1 if
   unsupported. */
static int
tess_analytic_face (const Acis_Model *m, unsigned face, const Tess_Surf *ts,
                    unsigned segments, Tess_Face *tf)
{
  const Acis_Surf *s = &ts->a;
  Acis_Face_Uv f;
  int *wind = NULL, *use = NULL;
  int axis = -1, error = 0;
  double lo = 0.0, hi = 0.0;
  int has_lo = 0, has_hi = 0, sing_lo = 0, sing_hi = 0;
  if (acis_face_uv (m, face, s, segments, &f))
    {
      face_uv_free (&f);
      return 1;
    }
  wind = (int *)calloc (f.num_loops ? f.num_loops : 1, sizeof (int));
  use = (int *)calloc (f.num_loops ? f.num_loops : 1, sizeof (int));
  if (!wind || !use)
    {
      error = 1;
      goto done;
    }
  for (unsigned l = 0; l < f.num_loops && !error; l++)
    {
      const Uv_Loop *ul = &f.loops[l];
      const int wu = s->uper ? winding (ul, 0) : 0;
      const int wv = s->vper ? winding (ul, 1) : 0;
      if (ul->n < 3) // the apex of a cone
        continue;
      if ((wu && wv) || abs (wu) > 1 || abs (wv) > 1 || (wu && axis == 1)
          || (wv && axis == 0))
        error = 1;
      else if (wu || wv)
        {
          axis = wu ? 0 : 1;
          wind[l] = wu ? wu : wv;
        }
    }
  if (error)
    goto done;
  // the bounds in v
  if (s->type == SURF_SPHERE)
    {
      has_lo = has_hi = sing_lo = sing_hi = 1;
      lo = -M_PI / 2;
      hi = M_PI / 2;
    }
  else if (s->type == SURF_TORUS && s->lim > 0.0)
    {
      has_lo = has_hi = sing_lo = sing_hi = 1;
      lo = -s->lim;
      hi = s->lim;
    }
  else if (s->type == SURF_CONE && fabs (s->tana) > 1e-12)
    {
      if (s->tana > 0.0)
        {
          has_lo = sing_lo = 1;
          lo = -s->r / s->tana;
        }
      else
        {
          has_hi = sing_hi = 1;
          hi = -s->r / s->tana;
        }
    }
  if (axis < 0)
    {
      // closed loops in (u,v): the outer loop and its holes, or the whole
      // closed domain with holes
      const int closed = s->uper && (s->vper || (has_lo && has_hi));
      unsigned outer = f.num_loops, npos = 0;
      double best = -1.0;
      for (unsigned l = 0; l < f.num_loops; l++)
        {
          const Uv_Loop *ul = &f.loops[l];
          double area = 0.0;
          if (ul->n < 3)
            continue;
          for (unsigned i = 0; i < ul->n; i++)
            {
              const Uv_Pt *a = &ul->p[i], *b = &ul->p[(i + 1) % ul->n];
              area += a->u * b->v - b->u * a->v;
            }
          area *= 0.5;
          if (closed ? area * ts->sgn > 0.0 : fabs (area) > best)
            {
              outer = l;
              best = fabs (area);
              npos++;
            }
        }
      if (closed && npos > 1)
        {
          error = 1;
          goto done;
        }
      if (outer < f.num_loops)
        {
          const Uv_Loop *ul = &f.loops[outer];
          const int l = tess_loop_new (tf);
          if (l < 0)
            {
              error = 1;
              goto done;
            }
          for (unsigned i = 0; i < ul->n && !error; i++)
            error = tess_loop_add (tf, l, ul->p[i].u, ul->p[i].v);
          if (!error && tess_region_new (tf, (unsigned)l) < 0)
            error = 1;
        }
      else if (closed)
        {
          // the domain, cut outside the holes
          Uv_Nodes clo = { NULL, 0, 0 }, chi = { NULL, 0, 0 };
          double cut_u, cut_v = -M_PI;
          for (unsigned l = 0; l < f.num_loops; l++)
            use[l] = f.loops[l].n >= 3;
          cut_u = free_cut (&f, 0, use, -M_PI);
          if (s->vper)
            {
              cut_v = free_cut (&f, 1, use, -M_PI);
              error
                  = bound_chain (cut_u, cut_v, 0, segments, &clo)
                    || bound_chain (cut_u, cut_v + TWO_PI, 0, segments, &chi);
            }
          else
            error = bound_chain (cut_u, lo, sing_lo, segments, &clo)
                    || bound_chain (cut_u, hi, sing_hi, segments, &chi);
          if (!error)
            error = tess_band (tf, 0, &clo, 0.0, &chi, 0.0, 1, segments);
          free (clo.uv);
          free (chi.uv);
        }
      else
        error = 1; // unbounded
      for (unsigned l = 0; l < f.num_loops && !error; l++)
        if (l != outer && f.loops[l].n >= 3)
          {
            if (!s->uper && !s->vper && tf->num_regions)
              {
                // a plane: no periods
                const Uv_Loop *ul = &f.loops[l];
                const int h = tess_loop_new (tf);
                error = h < 0;
                for (unsigned i = 0; i < ul->n && !error; i++)
                  error = tess_loop_add (tf, h, ul->p[i].u, ul->p[i].v);
                if (!error)
                  error = list_add (&tf->regions[0].holes, (unsigned)h);
              }
            else
              error = tess_hole (tf, &f.loops[l], s->uper, s->vper);
          }
    }
  else
    {
      // the loops around the period of axis a: bands between them in b,
      // cut at a = cut outside the holes
      const int bper = axis ? s->uper : s->vper;
      const int bcurved = axis || s->type != SURF_CONE;
      Uv_Nodes *ch;
      unsigned *ord, nch = 0;
      double cut;
      int *above;
      for (unsigned l = 0; l < f.num_loops; l++)
        use[l] = f.loops[l].n >= 3 && !wind[l];
      cut = free_cut (&f, axis, use, -M_PI);
      ch = (Uv_Nodes *)calloc (f.num_loops, sizeof (Uv_Nodes));
      ord = (unsigned *)calloc (f.num_loops, sizeof (unsigned));
      above = (int *)calloc (f.num_loops, sizeof (int));
      if (!ch || !ord || !above)
        error = 1;
      for (unsigned l = 0; l < f.num_loops && !error; l++)
        {
          unsigned k;
          if (!wind[l])
            continue;
          if (wrap_chain (&f.loops[l], axis, wind[l], cut, &ch[nch]))
            {
              error = 1;
              break;
            }
          // the face is left of its boundary in (u,v) for sgn 1
          above[nch] = axis ? wind[l] * ts->sgn < 0 : wind[l] * ts->sgn > 0;
          if (bper && nch)
            {
              // into the period of the first chain
              const double d = UV (&ch[nch], 0)[1] - UV (&ch[0], 0)[1];
              const double k2 = floor (d / TWO_PI) * TWO_PI;
              for (unsigned i = 0; i < ch[nch].n; i++)
                ch[nch].uv[2 * i + 1] -= k2;
            }
          // sorted by b at the cut
          k = nch;
          while (k > 0 && UV (&ch[ord[k - 1]], 0)[1] > UV (&ch[nch], 0)[1])
            {
              ord[k] = ord[k - 1];
              k--;
            }
          ord[k] = nch;
          nch++;
        }
      for (unsigned i = 0; i <= nch && !error && nch; i++)
        {
          Uv_Nodes bnd = { NULL, 0, 0 };
          if (bper)
            {
              // cyclic: chain i to chain i + 1, the last to the first.
              // One chain: the face is on both sides.
              if (i < nch
                  && (nch == 1
                      || (above[ord[i]] && !above[ord[(i + 1) % nch]])))
                error = tess_band (
                    tf, axis, &ch[ord[i]], 0.0, &ch[ord[(i + 1) % nch]],
                    i + 1 < nch ? 0.0 : TWO_PI, bcurved, segments);
            }
          else if (i == 0)
            {
              if (!above[ord[0]] && has_lo)
                error = bound_chain (cut, lo, sing_lo, segments, &bnd)
                        || tess_band (tf, axis, &bnd, 0.0, &ch[ord[0]], 0.0,
                                      bcurved, segments);
            }
          else if (i == nch)
            {
              if (above[ord[nch - 1]] && has_hi)
                error = bound_chain (cut, hi, sing_hi, segments, &bnd)
                        || tess_band (tf, axis, &ch[ord[nch - 1]], 0.0, &bnd,
                                      0.0, bcurved, segments);
            }
          else if (above[ord[i - 1]] && !above[ord[i]])
            error = tess_band (tf, axis, &ch[ord[i - 1]], 0.0, &ch[ord[i]],
                               0.0, bcurved, segments);
          free (bnd.uv);
        }
      for (unsigned l = 0; l < f.num_loops && !error; l++)
        if (use[l])
          error = tess_hole (tf, &f.loops[l], s->uper, s->vper);
      for (unsigned i = 0; ch && i < nch; i++)
        free (ch[i].uv);
      free (ch);
      free (ord);
      free (above);
    }
done:
  free (wind);
  free (use);
  face_uv_free (&f);
  return error;
}

/* The loops and region of a face on a B-spline surface, projected into
   (u,v). Without loops the whole domain. */
static int
tess_spline_face (const Acis_Model *m, unsigned face, const Tess_Surf *ts,
                  unsigned segments, unsigned nu, unsigned nv, Tess_Face *tf)
{
  const Acis_BSSurface *b = &ts->b;
  Acis_List loops = { NULL, 0, 0 }, edges = { NULL, 0, 0 };
  double pa[3], pb[3];
  int uclosed, vclosed, error = 0;
  unsigned outer = 0;
  double best = -1.0;
  acis_bssurface_eval (b, b->umin, 0.5 * (b->vmin + b->vmax), pa);
  acis_bssurface_eval (b, b->umax, 0.5 * (b->vmin + b->vmax), pb);
  uclosed = b->uform != 0 || sqrt (dist2_3d (pa, pb)) < 1e-4;
  acis_bssurface_eval (b, 0.5 * (b->umin + b->umax), b->vmin, pa);
  acis_bssurface_eval (b, 0.5 * (b->umin + b->umax), b->vmax, pb);
  vclosed = b->vform != 0 || sqrt (dist2_3d (pa, pb)) < 1e-4;
  acis_walk (m, acis_ref_type (m, &m->recs[face], "loop"), "loop", &loops);
  for (unsigned l = 0; l < loops.n && !error; l++)
    {
      double *pts = NULL;
      unsigned n = 0, first;
      int tl;
      if (acis_loop_points (m, loops.a[l], segments, &edges, &pts, &n)
          || n < 3)
        {
          free (pts);
          continue;
        }
      tl = tess_loop_new (tf);
      error = tl < 0;
      first = tf->t.n;
      if (!error)
        {
          double *xyz = (double *)realloc (tf->xyz, ((size_t)first + n) * 3
                                                        * sizeof (double));
          if (xyz)
            {
              tf->xyz = xyz;
              memcpy (&xyz[first * 3], pts, (size_t)n * 3 * sizeof (double));
              tf->num_xyz = first + n;
            }
          else
            error = 1;
        }
      for (unsigned i = 0; i < n && !error; i++)
        {
          double uv[2];
          tsurf_project (ts, &pts[i * 3], i ? UV (&tf->t, tf->t.n - 1) : NULL,
                         uv);
          if (i)
            tsurf_seam (ts, uclosed, vclosed, &pts[i * 3],
                        UV (&tf->t, tf->t.n - 1), uv);
          error = tess_loop_add (tf, tl, uv[0], uv[1]);
        }
      if (!error && (uclosed || vclosed))
        {
          // the first point, against the second
          double uv[2];
          uv[0] = UV (&tf->t, first)[0];
          uv[1] = UV (&tf->t, first)[1];
          tsurf_seam (ts, uclosed, vclosed, pts, UV (&tf->t, first + 1), uv);
          tf->t.uv[2 * first] = uv[0];
          tf->t.uv[2 * first + 1] = uv[1];
        }
      if (!error)
        {
          const double area = fabs (
              signed_area_2d (&tf->t, tf->loops[tl].a, tf->loops[tl].n));
          if (area > best)
            {
              best = area;
              outer = (unsigned)tl;
            }
        }
      free (pts);
    }
  free (loops.a);
  free (edges.a);
  if (error)
    return 1;
  if (!tf->num_loops)
    {
      // the whole domain, subdivided on the sides
      const int l = tess_loop_new (tf);
      error = l < 0;
      for (unsigned i = 0; i < nu && !error; i++)
        error = tess_loop_add (tf, l, b->umin + (b->umax - b->umin) * i / nu,
                               b->vmin);
      for (unsigned i = 0; i < nv && !error; i++)
        error = tess_loop_add (tf, l, b->umax,
                               b->vmin + (b->vmax - b->vmin) * i / nv);
      for (unsigned i = nu; i > 0 && !error; i--)
        error = tess_loop_add (tf, l, b->umin + (b->umax - b->umin) * i / nu,
                               b->vmax);
      for (unsigned i = nv; i > 0 && !error; i--)
        error = tess_loop_add (tf, l, b->umin,
                               b->vmin + (b->vmax - b->vmin) * i / nv);
      outer = (unsigned)l;
    }
  if (!error && tess_region_new (tf, outer) < 0)
    error = 1;
  for (unsigned l = 0; l < tf->num_loops && !error; l++)
    if (l != outer)
      error = list_add (&tf->regions[0].holes, l);
  return error;
}

static int
mesh_add_vertex (Acis_Mesh *mesh, const double *p)
{
  if (mesh->num_vertices >= mesh->alloc_vertices)
    {
      const unsigned na
          = mesh->alloc_vertices ? mesh->alloc_vertices * 2 : 256;
      BITCODE_3BD *a
          = (BITCODE_3BD *)realloc (mesh->vertices, na * sizeof (BITCODE_3BD));
      if (!a)
        return 1;
      mesh->vertices = a;
      mesh->alloc_vertices = na;
    }
  mesh->vertices[mesh->num_vertices].x = p[0];
  mesh->vertices[mesh->num_vertices].y = p[1];
  mesh->vertices[mesh->num_vertices].z = p[2];
  mesh->num_vertices++;
  return 0;
}

static int
mesh_add_triangle (Acis_Mesh *mesh, unsigned a, unsigned b, unsigned c)
{
  if (mesh->num_triangles >= mesh->alloc_triangles)
    {
      const unsigned na
          = mesh->alloc_triangles ? mesh->alloc_triangles * 2 : 256;
      unsigned *t
          = (unsigned *)realloc (mesh->triangles, na * 3 * sizeof (unsigned));
      if (!t)
        return 1;
      mesh->triangles = t;
      mesh->alloc_triangles = na;
    }
  mesh->triangles[mesh->num_triangles * 3] = a;
  mesh->triangles[mesh->num_triangles * 3 + 1] = b;
  mesh->triangles[mesh->num_triangles * 3 + 2] = c;
  mesh->num_triangles++;
  return 0;
}

/* Triangulates the regions of the face, and adds them to the mesh */
static int
tess_regions (Tess_Face *tf, const Tess_Surf *ts, int curved, unsigned nu,
              unsigned nv, double min_dist, const Acis_Body_Xform *x,
              Acis_Mesh *mesh)
{
  Acis_List tris = { NULL, 0, 0 }, ring = { NULL, 0, 0 };
  Acis_List rtris = { NULL, 0, 0 };
  Acis_List *holes = NULL, *bnd = NULL;
  double *cand = NULL, *pts = NULL;
  unsigned base;
  double vote = 0.0;
  int flip;
  int error = 0;
  for (unsigned r = 0; r < tf->num_regions && !error; r++)
    {
      const Tess_Region *rg = &tf->regions[r];
      const unsigned nh = rg->holes.n;
      Acis_List *h
          = (Acis_List *)realloc (holes, (nh + 1) * sizeof (Acis_List));
      Acis_List *bl
          = (Acis_List *)realloc (bnd, (nh + 1) * sizeof (Acis_List));
      if (h)
        holes = h;
      if (bl)
        bnd = bl;
      if (!h || !bl)
        {
          error = 1;
          break;
        }
      for (unsigned i = 0; i < nh; i++)
        holes[i] = tf->loops[rg->holes.a[i]];
      rtris.n = 0;
      error = bridge_holes_2d (&tf->t, &tf->loops[rg->outer], holes, nh, &ring)
              || ear_clip_2d (&tf->t, &ring, &rtris);
      if (!error && curved && rtris.n)
        {
          // interior grid points in the box of the region
          const Acis_List *ol = &tf->loops[rg->outer];
          double u0 = UV (&tf->t, ol->a[0])[0], u1 = u0;
          double v0 = UV (&tf->t, ol->a[0])[1], v1 = v0;
          unsigned nc = 0;
          for (unsigned i = 1; i < ol->n; i++)
            {
              u0 = fmin (u0, UV (&tf->t, ol->a[i])[0]);
              u1 = fmax (u1, UV (&tf->t, ol->a[i])[0]);
              v0 = fmin (v0, UV (&tf->t, ol->a[i])[1]);
              v1 = fmax (v1, UV (&tf->t, ol->a[i])[1]);
            }
          free (cand);
          cand = (double *)malloc ((size_t)nu * nv * 2 * sizeof (double));
          if (!cand)
            error = 1;
          for (unsigned iv = 1; iv < nv && !error; iv++)
            for (unsigned iu = 1; iu < nu; iu++)
              {
                cand[2 * nc] = u0 + (u1 - u0) * iu / nu;
                cand[2 * nc + 1] = v0 + (v1 - v0) * iv / nv;
                nc++;
              }
          bnd[0] = *ol;
          for (unsigned i = 0; i < nh; i++)
            bnd[i + 1] = holes[i];
          if (!error)
            error = refine_uv_triangulation (&tf->t, &rtris, bnd, nh + 1, cand,
                                             nc, min_dist);
        }
      for (unsigned i = 0; i < rtris.n && !error; i++)
        error = list_add (&tris, rtris.a[i]);
      ring.n = 0;
    }
  // the nodes on the surface
  base = mesh->num_vertices;
  if (!error && tf->t.n)
    {
      pts = (double *)malloc ((size_t)tf->t.n * 3 * sizeof (double));
      if (!pts)
        error = 1;
    }
  for (unsigned i = 0; i < tf->t.n && !error; i++)
    {
      double p[3];
      if (i < tf->num_xyz)
        v_set (&pts[i * 3], &tf->xyz[i * 3]);
      else
        tsurf_eval (ts, UV (&tf->t, i)[0], UV (&tf->t, i)[1], &pts[i * 3]);
      acis_xform_apply (x, &pts[i * 3], p);
      error = mesh_add_vertex (mesh, p);
    }
  // The triangles counterclockwise in (u,v), without the degenerate ones,
  // as at a pole. The surface normal at their centers votes on the
  // orientation of all: mesh.py checks each one, but a skinny triangle
  // across a curved face may point away from it.
  for (unsigned k = 0; k + 2 < tris.n && !error; k += 3)
    {
      const unsigned a = tris.a[k];
      unsigned b = tris.a[k + 1], c = tris.a[k + 2];
      double e1[3], e2[3], tn[3], n[3];
      double uv[2];
      if (a == b || b == c || a == c)
        {
          tris.a[k] = tris.a[k + 1] = tris.a[k + 2] = 0;
          continue;
        }
      if (cross_2d (UV (&tf->t, a), UV (&tf->t, b), UV (&tf->t, c)) < 0.0)
        {
          tris.a[k + 1] = c;
          tris.a[k + 2] = b;
          b = tris.a[k + 1];
          c = tris.a[k + 2];
        }
      for (int i = 0; i < 3; i++)
        {
          e1[i] = pts[b * 3 + i] - pts[a * 3 + i];
          e2[i] = pts[c * 3 + i] - pts[a * 3 + i];
        }
      v_cross (e1, e2, tn);
      if (v_len (tn) <= 1e-12 * v_len (e1) * v_len (e2))
        {
          tris.a[k] = tris.a[k + 1] = tris.a[k + 2] = 0;
          continue;
        }
      uv[0] = (UV (&tf->t, a)[0] + UV (&tf->t, b)[0] + UV (&tf->t, c)[0]) / 3;
      uv[1] = (UV (&tf->t, a)[1] + UV (&tf->t, b)[1] + UV (&tf->t, c)[1]) / 3;
      tsurf_normal (ts, uv[0], uv[1], n);
      vote += v_dot (tn, n);
    }
  // along the face normal, then the body reflection
  flip = (vote * ts->sgn < 0.0) != (x->reflect != 0);
  for (unsigned k = 0; k + 2 < tris.n && !error; k += 3)
    if (tris.a[k] != tris.a[k + 1])
      error = mesh_add_triangle (mesh, base + tris.a[k],
                                 base + tris.a[k + (flip ? 2 : 1)],
                                 base + tris.a[k + (flip ? 1 : 2)]);
  free (tris.a);
  free (rtris.a);
  free (ring.a);
  free (holes);
  free (bnd);
  free (cand);
  free (pts);
  return error;
}

static int
tess_face (const Acis_Model *m, unsigned face, unsigned segments,
           const Acis_Body_Xform *x, Acis_Mesh *mesh)
{
  const Acis_Record *fr = &m->recs[face];
  const int64_t sr = acis_ref_type (m, fr, "surface");
  const Acis_Record *srec = acis_rec (m, sr);
  Tess_Surf ts;
  Tess_Face tf;
  unsigned nu = 4, nv = 4;
  int curved = 0, error = 0;
  memset (&ts, 0, sizeof (ts));
  memset (&tf, 0, sizeof (tf));
  if (!srec)
    return 1;
  if (!strcmp (srec->type, "spline-surface"))
    {
      if (acis_bspline_surface (m, (unsigned)sr, &ts.b) || tsurf_samples (&ts))
        {
          acis_bssurface_free (&ts.b);
          free (ts.samples);
          return 1;
        }
      ts.is_spline = 1;
      ts.sgn = acis_forward (m, fr) == acis_forward (m, srec) ? 1 : -1;
      curved = ts.b.udegree >= 2 || ts.b.vdegree >= 2;
      nu = ts.b.udegree >= 2
               ? (ts.b.num_udistinct * 4 < 9    ? 9
                  : ts.b.num_udistinct * 4 > 16 ? 16
                                                : ts.b.num_udistinct * 4)
               : 4;
      nv = ts.b.vdegree >= 2
               ? (ts.b.num_vdistinct * 4 < 9    ? 9
                  : ts.b.num_vdistinct * 4 > 16 ? 16
                                                : ts.b.num_vdistinct * 4)
               : 4;
      error = tess_spline_face (m, face, &ts, segments, nu, nv, &tf);
    }
  else if (acis_surf (m, sr, &ts.a))
    return 1;
  else
    {
      ts.sgn = (acis_forward (m, fr) ? 1 : -1) * ts.a.outward;
      curved = ts.a.type != SURF_PLANE;
      error = tess_analytic_face (m, face, &ts, segments, &tf);
    }
  if (!error && curved && !ts.is_spline)
    {
      // the interior grid of the face box: by the segments along the
      // angles, 4 along a straight direction
      double u0 = 0.0, u1 = 0.0, v0 = 0.0, v1 = 0.0;
      for (unsigned i = 0; i < tf.t.n; i++)
        {
          const double *p = UV (&tf.t, i);
          u0 = i ? fmin (u0, p[0]) : p[0];
          u1 = i ? fmax (u1, p[0]) : p[0];
          v0 = i ? fmin (v0, p[1]) : p[1];
          v1 = i ? fmax (v1, p[1]) : p[1];
        }
      nu = arc_steps (u1 - u0, segments);
      nu = nu < 4 ? 4 : nu;
      nv = ts.a.type == SURF_CONE ? 4 : arc_steps (v1 - v0, segments);
      nv = nv < 4 ? 4 : nv;
    }
  if (!error)
    error = tess_regions (&tf, &ts, curved, nu, nv,
                          ts.is_spline ? 0.035 : 0.04, x, mesh);
  tess_face_free (&tf);
  if (ts.is_spline)
    {
      acis_bssurface_free (&ts.b);
      free (ts.samples);
    }
  return error;
}

int
acis_tessellate_faces (const Acis_Model *m, unsigned segments, Acis_Mesh *mesh)
{
  Acis_List bodies = { NULL, 0, 0 };
  memset (mesh, 0, sizeof (*mesh));
  if (segments < 4)
    segments = 4;
  acis_bodies (m, &bodies);
  for (unsigned b = 0; b < bodies.n; b++)
    {
      Acis_List faces = { NULL, 0, 0 };
      Acis_Body_Xform x;
      acis_body_xform (m, bodies.a[b], &x);
      acis_body_faces (m, bodies.a[b], &faces);
      for (unsigned f = 0; f < faces.n; f++)
        if (tess_face (m, faces.a[f], segments, &x, mesh))
          mesh->num_skipped++;
      free (faces.a);
    }
  free (bodies.a);
  return 0;
}

void
acis_mesh_free (Acis_Mesh *mesh)
{
  if (!mesh)
    return;
  free (mesh->vertices);
  free (mesh->triangles);
  memset (mesh, 0, sizeof (*mesh));
}
