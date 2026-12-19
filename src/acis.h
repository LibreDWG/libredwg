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

/* Split the SAT text into its records, keeping the pointers, numbers and
   the first words of each. */
int acis_parse (const char *sat, Acis_Rec **recsp, int *nump, int *versionp);
dwg_point_3d acis_xform (const Acis_Xform *xf, const dwg_point_3d p,
                         const int is_point);

/* the ellipse helpers */
dwg_point_3d acis_ell_minor (const Acis_Pedge *e);
double acis_ell_param (const Acis_Pedge *e, const dwg_point_3d p);

#endif
