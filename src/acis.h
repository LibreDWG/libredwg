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
 * acis.h: internal ACIS helpers, shared by the SAT/SAB converters and the
 * ACIS builders of the add API.
 */

#ifndef ACIS_H
#define ACIS_H

#include "config.h"
#include <stddef.h>
#include "dwg.h"
#include "dwg_api.h"

/* A planar profile, read from the SAT of a REGION: the loops of straight and
   elliptical edges. */
typedef struct
{
  int ell;              /* 0: straight, 1: elliptical */
  int fwd;              /* along the parameter direction of the ellipse */
  int closed;           /* a full ellipse, the only edge of its loop */
  dwg_point_3d p0, p1;  /* start and end point */
  dwg_point_3d c, n, m; /* ellipse center, normal and major axis */
  double ratio;
} Acis_Pedge;
typedef struct
{
  unsigned num;
  Acis_Pedge *e;
} Acis_Ploop;
typedef struct
{
  dwg_point_3d root, n; /* the plane */
  unsigned num;
  Acis_Ploop *loops;
} Acis_Profile;

typedef struct
{
  char name[40];
  int np, nn, nw;
  int p[12];
  double n[16];
  char w[8][12];
} Acis_Rec;

typedef struct
{
  int set;
  double a[9], t[3], scale;
} Acis_Xform;

/* The ACIS date string, as "Thu Mar 26 22:02:42 2009" */
size_t dwg_acis_date (char *date, size_t size);

/* vector helpers */
dwg_point_3d acis_v (const double x, const double y, const double z);
dwg_point_3d acis_add_v (const dwg_point_3d a, const dwg_point_3d b);
dwg_point_3d acis_sub_v (const dwg_point_3d a, const dwg_point_3d b);
dwg_point_3d acis_mul_v (const dwg_point_3d a, const double f);
double acis_dot_v (const dwg_point_3d a, const dwg_point_3d b);
dwg_point_3d acis_cross_v (const dwg_point_3d a, const dwg_point_3d b);
double acis_len_v (const dwg_point_3d a);
dwg_point_3d acis_unit_v (const dwg_point_3d a);

/* Read the SAT text with acis_model_read, keeping the pointers, numbers and
   the first words of the payload of each record, indexed by the record
   number. */
int acis_parse (const char *sat, Acis_Rec **recsp, int *nump, int *versionp);
dwg_point_3d acis_xform (const Acis_Xform *xf, const dwg_point_3d p,
                         const int is_point);

/* the ellipse helpers */
dwg_point_3d acis_ell_minor (const Acis_Pedge *e);
double acis_ell_param (const Acis_Pedge *e, const dwg_point_3d p);

#include <stdint.h>

typedef enum
{
  ACIS_TOK_INT,
  ACIS_TOK_DOUBLE,
  ACIS_TOK_STR,  /* a SAT word or SAB string */
  ACIS_TOK_ID,   /* a SAB (sub)identifier inside a record */
  ACIS_TOK_REF,  /* $n */
  ACIS_TOK_TRUE, /* SAB only */
  ACIS_TOK_FALSE,
  ACIS_TOK_OPEN, /* { */
  ACIS_TOK_CLOSE,
  ACIS_TOK_POS, /* SAB only: 3 doubles */
  ACIS_TOK_VEC,
  ACIS_TOK_VEC2,
  ACIS_TOK_ENUM,
  ACIS_TOK_VERBATIM
} Acis_Token_Type;

typedef struct _acis_token
{
  Acis_Token_Type type;
  unsigned len;    /* of str */
  const char *str; /* not NUL-terminated, points into the source data */
  int64_t i;       /* INT, REF, ENUM. STR: 1 for a SAT @len string */
  double v[3];     /* DOUBLE (also INT) v[0], POS, VEC, VEC2 */
} Acis_Token;

typedef struct _acis_record
{
  char *type;        /* lowercase, the SAB parts joined by '-'. NULL: gap */
  unsigned tok;      /* the first token in model->toks */
  unsigned num_toks; /* after the type */
  unsigned payload;  /* tokens after the entity header, relative to tok */
} Acis_Record;

typedef struct _acis_model
{
  int version;
  int is_sab;
  double units; /* mm per model unit */
  double resabs;
  double resnor;
  Acis_Record *recs; /* indexed by the record number */
  unsigned num_recs;
  Acis_Token *toks;
  unsigned num_toks;
  /* the subtype definition table, for the { ref N } references */
  unsigned *sub_tok; /* first token after the '{' */
  unsigned *sub_num; /* number of tokens until the matching '}' */
  unsigned num_subs;
} Acis_Model;

/* Reads the SAT text (version 1 acis_data) or a SAB (version 2). The tokens
   refer to data, which must stay valid until acis_model_free. Returns 0 on
   success. */
int acis_model_read (Acis_Model *restrict m, const unsigned char *data,
                     size_t size);
void acis_model_free (Acis_Model *m);

/* NURBS */
typedef struct _acis_bspline
{
  int degree;
  int rational;
  int dim;  /* 2 (pcurve) or 3 */
  int form; /* 0 open, 1 closed, 2 periodic */
  unsigned num_poles;
  double *poles;      /* dim + 1 values per pole, the last is the weight */
  unsigned num_knots; /* num_poles + degree + 1 */
  double *knots;      /* the full clamped knot vector */
  unsigned num_distinct;
  double umin;
  double umax;
} Acis_BSpline;

typedef struct _acis_bssurface
{
  int udegree;
  int vdegree;
  int rational;
  int uform;
  int vform;
  unsigned nu; /* poles in u, varying fastest */
  unsigned nv;
  double *poles; /* 4 values per pole: x y z w */
  unsigned num_uknots;
  double *uknots;
  unsigned num_vknots;
  double *vknots;
  unsigned num_udistinct;
  unsigned num_vdistinct;
  double umin, umax, vmin, vmax;
} Acis_BSSurface;

unsigned acis_find_span (const unsigned num_poles, const int degree,
                         const double u, const double *knots);
void acis_basis_funs (const unsigned span, const double u, const int degree,
                      const double *knots, double *N);
/* The bs3_curve of an intcurve record, or the 2D B-spline of a pcurve
   record. Returns 0 on success. */
int acis_bspline_curve (const Acis_Model *m, unsigned rec, Acis_BSpline *c);
int acis_bspline_pcurve (const Acis_Model *m, unsigned rec, Acis_BSpline *c);
int acis_bspline_surface (const Acis_Model *m, unsigned rec,
                          Acis_BSSurface *s);
/* out has c->dim values */
void acis_bspline_eval (const Acis_BSpline *c, double u, double *out);
void acis_bssurface_eval (const Acis_BSSurface *s, double u, double v,
                          double out[3]);
void acis_bspline_free (Acis_BSpline *c);
void acis_bssurface_free (Acis_BSSurface *s);

/* Edge tessellation in model coordinates, from the start to the end vertex.
   segments is the number of segments of a full circle, the B-splines get
   at least 8. The caller frees *pts. Returns 0 on success. */
int acis_edge_points (const Acis_Model *m, unsigned edge, unsigned segments,
                      BITCODE_3BD **pts, unsigned *num_pts);

typedef struct _acis_polyline
{
  unsigned edge; /* the record number */
  unsigned num_points;
  BITCODE_3BD *points;
} Acis_Polyline;

/* All edges of all bodies, with the body transform applied (in drawing
   units). */
int acis_tessellate_edges (const Acis_Model *m, unsigned segments,
                           Acis_Polyline **lines, unsigned *num_lines);
void acis_polylines_free (Acis_Polyline *lines, unsigned num_lines);

typedef struct _acis_mesh
{
  unsigned num_vertices;
  BITCODE_3BD *vertices;
  unsigned num_triangles;
  unsigned *triangles;  /* 3 vertex indices each, counterclockwise seen
                           along the face normal */
  unsigned num_skipped; /* faces on unsupported surfaces */
  unsigned alloc_vertices, alloc_triangles;
} Acis_Mesh;

/* Triangulates the faces of all bodies, on planes, cones, spheres, tori
   and B-spline surfaces, with the body transform applied. segments: of a
   full circle. The faces have their own vertices. */
int acis_tessellate_faces (const Acis_Model *m, unsigned segments,
                           Acis_Mesh *mesh);
void acis_mesh_free (Acis_Mesh *mesh);

#endif
