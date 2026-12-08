/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2019,2026 Free Software Foundation, Inc. */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * geom.h: geometric projections from OCS
 * written by Reini Urban
 */

#ifndef _GEOM_H_
#define _GEOM_H_

#include "config.h"
#include <dwg.h>

#ifndef M_PI
#  define M_PI 3.14159265358979323846264338327950288
#endif

// avoid double linkage on windows with unit-testing
#ifdef GEOM_TEST_C
#  undef EXPORT
#  define EXPORT
#endif

// void normalize (BITCODE_3DPOINT *out, BITCODE_3DPOINT pt);
// void cross (BITCODE_3DPOINT *out, BITCODE_3DPOINT pt1, BITCODE_3DPOINT pt2);
//  transform a 2D point via its OCS (extrusion) to 2D
EXPORT void transform_OCS_2d (BITCODE_2DPOINT *out, BITCODE_2DPOINT pt,
                              BITCODE_BE ext) __nonnull ((1));
// transform a 3D point via its OCS (extrusion) to 2D
EXPORT void transform_OCS (BITCODE_3DPOINT *out, BITCODE_3DPOINT pt,
                           BITCODE_BE ext) __nonnull ((1));
// true if transform_OCS_2d mirrors, which reverses the sense of arcs
EXPORT int transform_OCS_2d_is_mirrored (BITCODE_BE ext);
// The semi-axes rx >= ry and the angle of the major axis of the ellipse
// c + cos t p + sin t q, of the conjugate semi-diameters p and q.
EXPORT void ellipse_axes (const BITCODE_2DPOINT p, const BITCODE_2DPOINT q,
                          double *rx, double *ry, double *angle)
    __nonnull ((3, 4, 5));
// The most curves of ellipse_arc_to_bezier: a full turn in quarters
#define ELLIPSE_ARC_MAX_CURVES 4
// The arc of the ellipse c + cos t p + sin t q from t0 by the signed sweep
// as k <= ELLIPSE_ARC_MAX_CURVES cubic Beziers, 3k+1 points.  Returns k.
EXPORT int ellipse_arc_to_bezier (const BITCODE_2DPOINT c,
                                  const BITCODE_2DPOINT p,
                                  const BITCODE_2DPOINT q, const double t0,
                                  double sweep, BITCODE_2DPOINT *pts)
    __nonnull ((6));

void angle_vector_2d (BITCODE_2DPOINT *out, BITCODE_2DPOINT ctr,
                      BITCODE_BD angle, BITCODE_BD len) __nonnull ((1));
EXPORT void arc_split (BITCODE_2BD *pts, const int num_pts,
                       const BITCODE_2BD center_2d, BITCODE_BD start_angle,
                       BITCODE_BD end_angle, const BITCODE_BD radius)
    __nonnull ((1));

// Normalize an angle to [0, 2*PI).  Handles inf, nan and denormals.
double angle_normalize (double angle);

// The arc of the polyline segment p1 -> p2 with bulge, tan(sweep / 4).
// Returns 0 for a straight segment, else 1 with the center, radius,
// start angle and signed sweep (positive is counter-clockwise).
EXPORT int bulge_to_arc (const BITCODE_2BD p1, const BITCODE_2BD p2,
                         const double bulge, BITCODE_2BD *center,
                         double *radius, double *start_angle, double *sweep)
    __nonnull ((4, 5, 6, 7));
// Split a bulged polyline segment into num_pts points, from p1 up to but
// excluding p2.  Returns the number of points written (1 if straight).
EXPORT int bulge_split (BITCODE_2BD *pts, const int num_pts,
                        const BITCODE_2BD p1, const BITCODE_2BD p2,
                        const double bulge) __nonnull ((1));

// A band of a wide polyline, in its OCS: a straight segment is the
// quadrilateral q of its corners, left start, left end, right end and right
// start; a bulged segment the band of its arc around the center, from the
// start angle by the signed sweep, between its left and its right edge of
// the radii radius -+ width/2 at its start [0] and at its end [1], linear
// in the angle.  A radius below 0 is on the other side of the center.
typedef struct _dwg_polyline_band
{
  int is_arc;
  BITCODE_2DPOINT q[4];
  BITCODE_2DPOINT dir; // the unit direction of a straight segment
  BITCODE_2DPOINT center;
  double left_radius[2], right_radius[2], start_angle, sweep;
} Dwg_Polyline_Band;
// The bands of a wide polyline, of the start and end widths of its
// vertices, or of the constant width w if widths is NULL, straight bands
// joined by their miter up to the limit 4, as AutoCAD.  Returns their
// number, in a malloc'ed array, or 0.
EXPORT int polyline_width_bands (const BITCODE_2DPOINT *pts,
                                 const double *bulges,
                                 const Dwg_LWPOLYLINE_width *widths,
                                 const BITCODE_BL n, const int closed,
                                 const double w, Dwg_Polyline_Band **bands)
    __nonnull ((1, 7));
// The most curves of spiral_arc_to_bezier: a full turn in 30 degrees
#define SPIRAL_MAX_CURVES 12
// The arc of the spiral c + r(t) (cos t, sin t), r linear in t from r0 at
// t0 to r1 at t0 + sweep, as k <= SPIRAL_MAX_CURVES cubic Beziers, 3k+1
// points.  Returns k.
EXPORT int spiral_arc_to_bezier (const BITCODE_2DPOINT c, const double r0,
                                 const double r1, const double t0,
                                 double sweep, BITCODE_2DPOINT *pts)
    __nonnull ((6));

// The highest SPLINE degree the spline functions handle.
#define SPLINE_MAX_DEGREE 15
// True if the SPLINE has usable control points and knots.
EXPORT int spline_is_valid (const Dwg_Entity_SPLINE *spline);
// De Boor: the point of the SPLINE at parameter t, clamped to its range.
// Returns 0 if the SPLINE is not valid.
EXPORT int spline_eval (BITCODE_3DPOINT *out, const Dwg_Entity_SPLINE *spline,
                        double t) __nonnull ((1, 2));
// The SPLINE as a chain of Bezier curves of its degree, by knot insertion.
// Returns the number k of curves and a malloc'ed array of k*degree+1 points,
// or 0 if the SPLINE is not valid, clamped and non-rational.
EXPORT int spline_to_bezier (const Dwg_Entity_SPLINE *spline,
                             BITCODE_3DPOINT **pts) __nonnull ((1, 2));
// The curve of a spline-fit POLYLINE, flag 4, from its frame vertices,
// flag 16, as Bezier curves of degree 2 or 3 like spline_to_bezier.
EXPORT int polyline_spline_to_bezier (const BITCODE_3DPOINT *frame,
                                      const BITCODE_BL num_frame,
                                      const int degree, const int closed,
                                      BITCODE_3DPOINT **pts)
    __nonnull ((1, 5));
// AutoCAD's cubic interpolation of the fit points of a SPLINE.  Sets *out
// to a copy with the computed control points and knots, to be freed by the
// caller.  Returns 0 if the fit points cannot be interpolated.
EXPORT int spline_from_fit_points (const Dwg_Entity_SPLINE *spline,
                                   Dwg_Entity_SPLINE *out) __nonnull ((1, 2));
// The limits of spline_flatten: halvings per Bezier curve, points, and
// evaluated points per knot span when there are no Bezier curves.
#define BEZIER_MAX_DEPTH 16
#define SPLINE_MAX_POINTS 1000000
#define SPLINE_EVAL_STEPS 16
// Points on the chain of k Bezier curves of degree p, bez[0 .. k*p], within
// rel_tol times its size, as a malloc'ed array.  Returns their number, or 0.
EXPORT int bezier_chain_flatten (const BITCODE_3DPOINT *bez, const int k,
                                 const int p, const double rel_tol,
                                 BITCODE_3DPOINT **pts) __nonnull ((1, 5));
// Points on the curve of a SPLINE, within rel_tol times its size, as a
// malloc'ed array.  Returns their number, or 0.
EXPORT int spline_flatten (const Dwg_Entity_SPLINE *spline,
                           const double rel_tol, BITCODE_3DPOINT **pts)
    __nonnull ((1, 3));
// The signed area of a polygon: positive if counter-clockwise.
EXPORT double polygon_area (const BITCODE_2BD *pts, const BITCODE_BL num)
    __nonnull ((1));
// True if (x,y) is inside the polygon, by the even-odd rule.
EXPORT int point_in_polygon (const double x, const double y,
                             const BITCODE_2BD *pts, const BITCODE_BL num)
    __nonnull ((3));
// True if polygon a lies inside polygon b, for polygons that do not cross,
// also where a touches b.
EXPORT int polygon_in_polygon (const BITCODE_2BD *a, const BITCODE_BL na,
                               const BITCODE_2BD *b, const BITCODE_BL nb)
    __nonnull ((1, 3));
// The parameter of the point of an ellipse at the polar angle from its
// major axis, of minor to major ratio, in the same turn: DXF stores the
// angle of an elliptic arc HATCH edge, DWG the parameter.  And the inverse.
EXPORT double ellipse_param_of_angle (const double angle, const double ratio);
EXPORT double ellipse_angle_of_param (const double param, const double ratio);
// The SPLINE of a HATCH spline edge, in the OCS of the HATCH, with
// malloc'ed ctrl_pts and fit_pts and the knots of the edge.  Returns 0 if
// out of memory.
EXPORT int hatch_edge_spline (const Dwg_HATCH_PathSeg *seg,
                              Dwg_Entity_SPLINE *s) __nonnull ((1, 2));
// The boundary of a HATCH path as a closed ring of points, curves within
// rel_tol times its size.  Returns the number of points, or 0.
EXPORT int hatch_path_points (const Dwg_HATCH_Path *path, const double rel_tol,
                              BITCODE_2BD **pts) __nonnull ((1, 3));
// The most segments of the pattern lines of a HATCH, by default
#define HATCH_PATTERN_MAX_SEGMENTS 1000000
// The segments of a pattern line of a HATCH inside its rings, closed
// polygons by the even-odd rule, in its OCS, with the dashes of the line.
// Returns their number, two points each in a malloc'ed array, 0 for none,
// or -1 for more than max.
EXPORT int hatch_pattern_segments (const Dwg_HATCH_DefLine *line,
                                   BITCODE_2BD *const *rings,
                                   const BITCODE_BL *nums,
                                   const BITCODE_BL num_rings,
                                   const BITCODE_BL max,
                                   BITCODE_2DPOINT **segs) __nonnull ((1, 6));

/* Fast V4 Spatial Geometry Transformations (Klein Four-Group V4 ≅ Z2 x Z2)
 * Note: V4 refers to the Klein 4-group integer matrix over the S12 lattice,
 * not some Version 4 or 4D vectors.
 */
EXPORT uint32_t dwg_transform_v4 (Dwg_Data *dwg);
EXPORT void dwg_geom_v4_transform_2d (double *x, double *y);

#endif /* _GEOM_H_ */
